#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
"""Offline integrity checks for Flower Client's import archive and locked mods."""
import hashlib, io, json, pathlib, re, urllib.parse, zipfile
from xml.etree import ElementTree
root=pathlib.Path(__file__).resolve().parents[2]
res=root/"launcher/resources/sakura"
lock=json.loads((res/"packs/flower-bloom-lock.json").read_text(encoding="utf-8"))
archive=res/"packs/Flower-Client-1.21.11.zip"
client="overrides/mods/Flower-Client-0.3.0-1.21.11.jar"
with zipfile.ZipFile(archive) as z:
    assert z.testzip() is None
    assert set(z.namelist())=={"modrinth.index.json","icon.png",client}, "Only original Flower assets and manifest may be embedded."
    idx=json.loads(z.read("modrinth.index.json"))
    assert z.read("icon.png")== (root/"program_info/io.flowerlauncher.FlowerLauncher_256.png").read_bytes()
    jar=z.read(client)
with zipfile.ZipFile(res/"packs/Flower-Client-Benchmark-1.21.11.zip") as z:
    assert z.testzip() is None
    assert set(z.namelist())=={"modrinth.index.json","icon.png",client,"overrides/config/flower-client.properties"}
    benchmark_idx=json.loads(z.read("modrinth.index.json"))
    assert benchmark_idx["name"]=="Flower Client 1.21.11 - Benchmark"
    assert benchmark_idx["files"]==idx["files"] and benchmark_idx["dependencies"]==idx["dependencies"]
    assert z.read(client)==jar
    assert z.read("icon.png")== (root/"program_info/io.flowerlauncher.FlowerLauncher_256.png").read_bytes()
    assert z.read("overrides/config/flower-client.properties")==b"branding.windowTitle=true\nbenchmark.logFrameStats=true\n"
expected=(res/"packs/flower-client-sha256.txt").read_text().strip()
assert hashlib.sha256(jar).hexdigest()==expected
with zipfile.ZipFile(io.BytesIO(jar)) as z:
    assert z.testzip() is None
    md=json.loads(z.read("fabric.mod.json"))
    assert md["id"]=="flower_client" and md["name"]=="Flower Client"
    assert md["depends"]["minecraft"]=="1.21.11"
    assert md["environment"]=="client"
    cls=z.read("io/flower/client/mixin/MinecraftClientMixin.class")
    assert cls[:4]==b"\xca\xfe\xba\xbe"
    assert int.from_bytes(cls[6:8],"big")==65 # Java 21
    assert b"method_24287" in cls and b"method_1523" in cls
    texture=z.read("assets/minecraft/textures/gui/title/minecraft.png")
    assert texture[:8]==b"\x89PNG\r\n\x1a\n"
    assert (int.from_bytes(texture[16:20],"big"),int.from_bytes(texture[20:24],"big"))==(1024,256)
    assert all("lunar" not in n.lower() for n in z.namelist())
assert idx["name"] == "Flower Client 1.21.11" and "lunar" not in json.dumps(idx).lower()
assert idx["formatVersion"] == 1 and idx["game"] == "minecraft"
assert idx["dependencies"] == {"minecraft":lock["minecraft"],"fabric-loader":lock["fabric_loader"]}
assert idx["files"] == [m["manifest_file"] for m in lock["mods"]]
assert len(idx["files"])==9
ids={m["project_id"]:m for m in lock["mods"]}
versions={m["version_id"]:m for m in lock["mods"]}
paths=set()
for m in lock["mods"]:
    f=m["manifest_file"]
    assert re.fullmatch(r"mods/[A-Za-z0-9_.+() -]+\.jar",f["path"]) and len(pathlib.PurePosixPath(f["path"]).parts)==2
    assert f["path"].casefold() not in paths
    paths.add(f["path"].casefold())
    assert re.fullmatch(r"[0-9a-f]{40}",f["hashes"]["sha1"])
    assert re.fullmatch(r"[0-9a-f]{128}",f["hashes"]["sha512"])
    assert f["fileSize"]>0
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
assert "packs/Flower-Client-1.21.11.zip" in refs
assert "packs/Flower-Client-Benchmark-1.21.11.zip" in refs
assert all((res/r).is_file() for r in refs)
print("PASS: original Flower Client JAR and icon, 9 hash-pinned releases, dependency closure, safe resource paths, and no Lunar dependencies.")
