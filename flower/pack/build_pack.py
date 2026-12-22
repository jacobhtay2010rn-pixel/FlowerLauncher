#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
"""Build a locked .mrpack from exact Modrinth versions. JARs are not redistributed."""
import hashlib, io, json, pathlib, re, urllib.parse, urllib.request, zipfile
from concurrent.futures import ThreadPoolExecutor

MC = "1.21.11"
LOADER = "0.20.1"
RELEASES = {
    "Sodium": "YDluZZCl",
    "Lithium": "Ow7wA0kG",
    "FerriteCore": "Ii0gP3D8",
    "ImmediatelyFast": "H6kGSQ5g",
    "Entity Culling": "TEVSrwME",
    "More Culling": "wOzykoLV",
    "Dynamic FPS": "Fab7e5Th",
    "Fabric API": "aBAd8A8F",
    "Cloth Config API": "H5PKdRcX",
}
ROOT = pathlib.Path(__file__).resolve().parents[2]
OUT = ROOT / "launcher/resources/sakura/packs"
UA = "FlowerLauncher/0.2 (source-development compatibility verification)"
def fetch(url, limit):
    with urllib.request.urlopen(urllib.request.Request(url, headers={"User-Agent": UA}), timeout=60) as reply:
        if urllib.parse.urlparse(reply.geturl()).scheme != "https":
            raise ValueError("Non-HTTPS response")
        data = reply.read(limit + 1)
    if len(data) > limit:
        raise ValueError("File larger than expected limit")
    return data
def fetch_one(item):
    name, vid = item
    v = json.loads(fetch(f"https://api.modrinth.com/v2/version/{vid}", 2_000_000))
    if not (v["id"] == vid and v["version_type"] == "release" and "fabric" in v["loaders"] and MC in v["game_versions"]):
        raise ValueError(f"{name}: incompatible metadata")
    files = [f for f in v["files"] if f["primary"] and f["filename"].endswith(".jar")]
    if len(files) != 1:
        raise ValueError(f"{name}: no unambiguous primary JAR")
    f = files[0]
    filename, url = f["filename"], f["url"]
    if not re.fullmatch(r"[A-Za-z0-9_.+() -]+\.jar", filename) or filename.startswith("."):
        raise ValueError(f"Unsafe filename: {filename}")
    parsed = urllib.parse.urlparse(url)
    if parsed.scheme != "https" or parsed.hostname != "cdn.modrinth.com":
        raise ValueError("Unapproved file host")
    hashes = {k: f["hashes"][k] for k in ("sha1", "sha512")}
    data = fetch(url, f["size"])
    if len(data) != f["size"] or any(hashlib.new(k, data).hexdigest() != h for k,h in hashes.items()):
        raise ValueError(f"{name}: integrity check failed")
    with zipfile.ZipFile(io.BytesIO(data)) as z:
        md = json.loads(z.read("fabric.mod.json"))
    project = json.loads(fetch(f"https://api.modrinth.com/v2/project/{v['project_id']}", 3_000_000))
    print(f"Verified {name} {v['version_number']} ({len(data):,} bytes)", flush=True)
    return {
        "name": name, "version": v["version_number"], "version_id": vid, "project_id": v["project_id"],
        "project_url": "https://modrinth.com/mod/" + project["slug"], "license": project["license"]["id"],
        "declared_dependencies": v["dependencies"], "fabric_mod_id": md["id"],
        "fabric_depends": md.get("depends", {}), "fabric_breaks": md.get("breaks", {}),
        "manifest_file": {"path":"mods/"+filename,"hashes":hashes,"downloads":[url],"fileSize":f["size"],
                          "env":{"client":"required","server":"unsupported"}},
    }
def main():
    OUT.mkdir(parents=True, exist_ok=True)
    with ThreadPoolExecutor(max_workers=4) as pool:
        rows = list(pool.map(fetch_one, RELEASES.items()))
    projects = {r["project_id"]:r for r in rows}
    for r in rows:
        for d in r["declared_dependencies"]:
            if d["dependency_type"] == "required":
                match = projects.get(d["project_id"]) if d.get("project_id") else next((x for x in rows if x["version_id"] == d.get("version_id")), None)
                if not match or (d.get("version_id") and match["version_id"] != d["version_id"]):
                    raise ValueError(f"Unresolved required dependency: {r['name']}: {d}")
            elif d["dependency_type"] == "incompatible" and (d.get("project_id") in projects or d.get("version_id") in RELEASES.values()):
                raise ValueError(f"Incompatible project: {r['name']}: {d}")
    loaders = json.loads(fetch(f"https://meta.fabricmc.net/v2/versions/loader/{MC}", 3_000_000))
    if not any(x["loader"]["version"] == LOADER and x["loader"]["stable"] for x in loaders):
        raise ValueError("Fabric loader not listed as stable")
    lock = {"minecraft": MC, "fabric_loader": LOADER, "mods": rows}
    (OUT/"flower-bloom-lock.json").write_text(json.dumps(lock, indent=2)+"\n", encoding="utf-8")
    index = {"formatVersion":1,"game":"minecraft","versionId":"0.2.0","name":"Flower Bloom 1.21.11",
             "summary":"Flower Launcher performance pack — compatible releases pinned by hash; no game files included.",
             "files":[r["manifest_file"] for r in rows],"dependencies":{"minecraft":MC,"fabric-loader":LOADER}}
    with zipfile.ZipFile(OUT/"Flower-Bloom-1.21.11.mrpack","w",zipfile.ZIP_DEFLATED) as z:
        # Deterministic archive with only index, no third-party JARs.
        info=zipfile.ZipInfo("modrinth.index.json",(2026,12,22,0,0,0))
        info.compress_type=zipfile.ZIP_DEFLATED
        z.writestr(info,json.dumps(index,indent=2)+"\n")
    print("Created locked, importable mrpack.")
if __name__ == "__main__":
    main()
