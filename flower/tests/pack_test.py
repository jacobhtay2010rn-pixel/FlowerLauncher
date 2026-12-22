#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
"""Offline checks of the exact bundled pack, independent of the network."""
import json, pathlib, re, urllib.parse, zipfile
from xml.etree import ElementTree
root=pathlib.Path(__file__).resolve().parents[2]
res=root/"launcher/resources/sakura"
lock=json.loads((res/"packs/flower-bloom-lock.json").read_text(encoding="utf-8"))
archive=res/"packs/Flower-Bloom-1.21.11.mrpack"
with zipfile.ZipFile(archive) as z:
    assert z.testzip() is None
    assert z.namelist()==["modrinth.index.json"], "Do not redistribute mod JARs."
    idx=json.loads(z.read("modrinth.index.json"))
assert idx["formatVersion"] == 1 and idx["game"] == "minecraft"
assert idx["dependencies"] == {"minecraft":lock["minecraft"],"fabric-loader":lock["fabric_loader"]}
assert idx["dependencies"]["minecraft"] == "1.21.11"
assert idx["files"] == [m["manifest_file"] for m in lock["mods"]]
assert len(idx["files"])==9
ids = {m["project_id"]:m for m in lock["mods"]}
versions = {m["version_id"]:m for m in lock["mods"]}
paths = set()
for m in lock["mods"]:
    f=m["manifest_file"]
    assert re.fullmatch(r"mods/[A-Za-z0-9_.+() -]+\.jar",f["path"]) and len(pathlib.PurePosixPath(f["path"]).parts)==2
    assert f["path"].casefold() not in paths
    paths.add(f["path"].casefold())
    assert re.fullmatch(r"[0-9a-f]{40}",f["hashes"]["sha1"])
    assert re.fullmatch(r"[0-9a-f]{128}",f["hashes"]["sha512"])
    assert f["fileSize"]>0
    assert f["env"]=={"client":"required","server":"unsupported"}
    for u in f["downloads"]:
        url=urllib.parse.urlparse(u)
        assert url.scheme=="https" and url.hostname=="cdn.modrinth.com"
        assert m["version_id"] in url.path.split("/")
    for d in m["declared_dependencies"]:
        if d["dependency_type"]=="required":
            candidate=ids.get(d["project_id"]) if d.get("project_id") else versions.get(d["version_id"])
            assert candidate is not None
            if d.get("version_id"):
                assert candidate["version_id"]==d["version_id"]
qrc=ElementTree.parse(res/"sakura.qrc")
refs=[f.text for f in qrc.findall(".//file")]
assert "packs/Flower-Bloom-1.21.11.mrpack" in refs
assert all((res/r).is_file() for r in refs)
print("PASS: 9 exact releases, required dependency closure, both hash fields, safe manifest paths, CDN hosts and resource embedding.")
