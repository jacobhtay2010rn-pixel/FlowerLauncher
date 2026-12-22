#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
"""Compile original Flower Client with a Java 21 runtime and pinned ECJ/dependencies."""
import argparse, hashlib, pathlib, subprocess, tempfile, urllib.request, zipfile
HERE = pathlib.Path(__file__).resolve().parent
ROOT = HERE.parents[1]
DEPS = {
    "ecj.jar": ("https://repo.maven.apache.org/maven2/org/eclipse/jdt/ecj/3.42.0/ecj-3.42.0.jar", "29f6d3918ee02db4400c103bc25dd90a22491c3a395867d9393070cb96a7dd29"),
    "loader.jar": ("https://maven.fabricmc.net/net/fabricmc/fabric-loader/0.20.1/fabric-loader-0.20.1.jar", "d0c5a082e07410aaff9de7ab196aa6b4236002870f9ba3ad5c1260fcce5110ad"),
    "mixin.jar": ("https://maven.fabricmc.net/net/fabricmc/sponge-mixin/0.17.5+mixin.0.8.7/sponge-mixin-0.17.5+mixin.0.8.7.jar", "03f0065023bfc3045d71bfb99872451d9ad5a0800a5a0dac34ab8c7d5c134f5d"),
}
def dependency(cache, name):
    url, hash_expected = DEPS[name]
    file = cache / name
    if not file.is_file():
        with urllib.request.urlopen(urllib.request.Request(url, headers={"User-Agent":"FlowerLauncher/0.3 build"}), timeout=60) as r:
            b = r.read(10_000_001)
        if len(b) > 10_000_000 or hashlib.sha256(b).hexdigest() != hash_expected:
            raise RuntimeError("Dependency hash invalid: " + name)
        file.write_bytes(b)
    if hashlib.sha256(file.read_bytes()).hexdigest() != hash_expected:
        raise RuntimeError("Cached dependency hash invalid: " + name)
    return file

def write_entry(z, name, data):
    i=zipfile.ZipInfo(name,(2026,12,22,0,0,0))
    i.compress_type=zipfile.ZIP_DEFLATED
    z.writestr(i,data)

def main():
    import os
    parser=argparse.ArgumentParser()
    parser.add_argument("--cache", type=pathlib.Path, default=HERE/".cache")
    parser.add_argument("--output", type=pathlib.Path, default=HERE/"Flower-Client-0.3.0-1.21.11.jar")
    args=parser.parse_args()
    args.cache.mkdir(parents=True, exist_ok=True)
    cp=os.pathsep.join(str(dependency(args.cache, n)) for n in ("loader.jar","mixin.jar"))
    ecj=dependency(args.cache,"ecj.jar")
    with tempfile.TemporaryDirectory(prefix="flower-client-") as tmp:
        classes=pathlib.Path(tmp)/"classes"; tests=pathlib.Path(tmp)/"tests"
        classes.mkdir(); tests.mkdir()
        sources=sorted((HERE/"src/main/java").rglob("*.java"))
        subprocess.run(["java","-jar",str(ecj),"-21","-proc:none","-encoding","UTF-8","-cp",cp,"-d",str(classes),*map(str,sources)],check=True)
        subprocess.run(["java","-jar",str(ecj),"-21","-proc:none","-cp",str(classes),"-d",str(tests),str(HERE/"tests/FrameStatsTest.java")],check=True)
        subprocess.run(["java","-cp",os.pathsep.join([str(classes),str(tests)]),"io.flower.client.FrameStatsTest"],check=True)
        args.output.parent.mkdir(parents=True, exist_ok=True)
        with zipfile.ZipFile(args.output,"w") as z:
            write_entry(z,"META-INF/MANIFEST.MF",b"Manifest-Version: 1.0\r\nImplementation-Title: Flower Client\r\nImplementation-Version: 0.3.0\r\n\r\n")
            write_entry(z,"LICENSE", (ROOT/"LICENSE").read_bytes())
            for directory in (classes,HERE/"src/main/resources"):
                for f in sorted(directory.rglob("*")):
                    if f.is_file():
                        write_entry(z, f.relative_to(directory).as_posix(), f.read_bytes())
        with zipfile.ZipFile(args.output) as z:
            assert z.testzip() is None
            assert "io/flower/client/mixin/MinecraftClientMixin.class" in z.namelist()
        print("Compiled and verified",args.output,"SHA256",hashlib.sha256(args.output.read_bytes()).hexdigest())
if __name__=="__main__": main()
