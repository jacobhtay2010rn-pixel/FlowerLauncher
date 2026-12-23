#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
"""Create the Flower-native branded instance import ZIP; only our own mod is embedded."""
import argparse, hashlib, json, pathlib, zipfile
ROOT=pathlib.Path(__file__).resolve().parents[2]
OUT=ROOT/"launcher/resources/sakura/packs"
def write_entry(z,n,b):
    i=zipfile.ZipInfo(n,(2026,12,22,0,0,0))
    i.compress_type=zipfile.ZIP_DEFLATED
    z.writestr(i,b)
def main():
    p=argparse.ArgumentParser()
    p.add_argument("client_jar",type=pathlib.Path)
    args=p.parse_args()
    jar=args.client_jar.read_bytes()
    with zipfile.ZipFile(args.client_jar) as z:
        md=json.loads(z.read("fabric.mod.json"))
        assert md["id"]=="flower_client" and md["depends"]["minecraft"]=="1.21.11"
    lock=json.loads((OUT/"flower-bloom-lock.json").read_text())
    index={"formatVersion":1,"game":"minecraft","versionId":"0.3.0","name":"Flower Client 1.21.11",
           "summary":"Independent Flower Client — original branding and Bloom performance configuration.",
           "files":[m["manifest_file"] for m in lock["mods"]],"dependencies":{"minecraft":"1.21.11","fabric-loader":lock["fabric_loader"]}}
    icon=(ROOT/"program_info/io.flowerlauncher.FlowerLauncher_256.png").read_bytes()
    for benchmark in (False, True):
        name="Flower-Client-Benchmark-1.21.11.zip" if benchmark else "Flower-Client-1.21.11.zip"
        manifest=dict(index)
        if benchmark:
            manifest["name"]="Flower Client 1.21.11 - Benchmark"
            manifest["summary"]="Flower Client with local frame-time logging explicitly enabled."
        with zipfile.ZipFile(OUT/name,"w") as z:
            write_entry(z,"modrinth.index.json",json.dumps(manifest,indent=2).encode()+b"\n")
            write_entry(z,"icon.png",icon)
            write_entry(z,"overrides/mods/Flower-Client-0.3.0-1.21.11.jar",jar)
            if benchmark:
                write_entry(z,"overrides/config/flower-client.properties",b"branding.windowTitle=true\nbenchmark.logFrameStats=true\n")
    (OUT/"flower-client-sha256.txt").write_text(hashlib.sha256(jar).hexdigest()+"\n",encoding="ascii")
    print("Built branded Flower Client import ZIP.")
if __name__=="__main__": main()
