#!/usr/bin/env python3
"""Boot-region build (THE GATE).

Builds flash phys [0, 0x14000) from checked-in source only:

  * the registry extent from the data asset
    decomp/src/data/bootregion-registry.json (records emitted at
    stride 0x30: id @+0x00, base @+0x0C, size @+0x14, all other
    fields zero; then the DUMMYEND terminator slot);
  * the code extent by assembling decomp/src/boot/boot_*.S with
    the pinned Arm GNU toolchain and linking every section at
    its VMA with a generated linker script;
  * the erased extents as 0xFF fill —
  all composed per decomp/src/boot/extents.json.

The build reads NOTHING from the capture or the corpus: the
dump's only consumers are the intake/recovery tools
(bootregion_parse.py / bootregion_recover.py), which are not
part of this path. --verify compares the output against the
recovered reconstruction (decomp/build/bootregion/
reconstruction.bin) — itself an evidence artifact, read only by
this verification, never by the build — and fails on any
difference. The reconstruction differs from the raw capture at
exactly the 320 page-tail bytes the dumper lost; of those, 211
are proven recoveries and 109 carry enumerated candidate sets
(decomp/build/bootregion/holes.json), so the gate's claim is:
source reproduces the reconstruction byte-for-byte, and the
reconstruction's provenance is fully documented.

RECONSTRUCTION-ONLY: the output exists so the emulator can map
the region from source. It is never a flash target.

Usage:
    bootregion_build.py [--out decomp/build/bootregion/bootregion.bin]
    bootregion_build.py --verify
"""
import argparse
import json
import os
import shutil
import struct
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent
SRC = DECOMP / "src"
XIP = 0x08000000
REGION_LEN = 0x14000


def tc_bin():
    env = os.environ.get("AIRREPS_TC13_BIN")
    if env:
        return Path(env)
    local = (Path.home() / "workspace/airreps/decomp-tools"
             / "arm-gnu-toolchain-13.2.Rel1-x86_64-arm-none-eabi/bin")
    if local.exists():
        return local
    found = shutil.which("arm-none-eabi-gcc")
    return Path(found).parent if found else local


def run(cmd):
    r = subprocess.run([str(c) for c in cmd], capture_output=True, text=True)
    if r.returncode != 0:
        raise SystemExit(f"FAILED: {' '.join(map(str, cmd))}\n{r.stderr}")
    return r.stdout


def emit_registry(asset):
    out = bytearray()
    rec_size = asset["record_size"]
    for rec in asset["records"]:
        slot = bytearray(rec_size)
        struct.pack_into("<I", slot, 0x00, int(rec["id"]))
        struct.pack_into("<I", slot, 0x0C, int(rec["base"], 16))
        struct.pack_into("<I", slot, 0x14, int(rec["size"], 16))
        out += slot
    term = bytearray(rec_size)
    term[0:8] = asset["terminator"]["magic"].encode("ascii")
    out += term
    return bytes(out)


def build_code_extent(workdir):
    tc = tc_bin()
    gcc = tc / "arm-none-eabi-gcc"
    ld = tc / "arm-none-eabi-ld"
    objcopy = tc / "arm-none-eabi-objcopy"
    objs = []
    sections = []  # (name, vma)
    import re
    for s in sorted((SRC / "boot").glob("boot_*.S")):
        obj = workdir / (s.stem + ".o")
        run([gcc, "-mcpu=cortex-m4", "-mthumb", "-mfloat-abi=soft",
             "-ffreestanding", "-nostdlib", "-c", s, "-o", obj])
        objs.append(obj)
        for m in re.finditer(r"\.section\s+(\S+?)[,\s]", s.read_text()):
            name = m.group(1)
            if name.startswith(".text.func_"):
                vma = int(name[len(".text.func_"):], 16)
            elif name.startswith(".rodata.boot_"):
                vma = XIP + int(name[len(".rodata.boot_"):], 16)
            else:
                continue
            sections.append((name, vma))
    lines = ["SECTIONS", "{"]
    for name, vma in sorted(sections, key=lambda t: t[1]):
        lines.append(f"  {name} 0x{vma:08x} : {{ *({name}) }}")
    lines.append("}")
    script = workdir / "bootregion.ld"
    script.write_text("\n".join(lines) + "\n")
    elf = workdir / "bootregion.elf"
    run([ld, "-T", script, "-o", elf] + objs)
    binpath = workdir / "code.bin"
    run([objcopy, "-O", "binary", elf, binpath])
    return binpath.read_bytes()


def build(out_path):
    extents = json.loads((SRC / "boot/extents.json").read_text())
    asset = json.loads((SRC / "data/bootregion-registry.json").read_text())
    region = bytearray()
    workdir = out_path.parent / "obj"
    workdir.mkdir(parents=True, exist_ok=True)
    code = None
    for ext in extents["extents"]:
        start, end = ext["start"], ext["end"]
        assert len(region) == start, f"extent gap at 0x{start:x}"
        if ext["kind"] == "registry":
            data = emit_registry(asset)
            assert len(data) == end - start, "registry asset size mismatch"
            region += data
        elif ext["kind"] == "erased":
            region += bytes([ext["fill"]]) * (end - start)
        elif ext["kind"] == "code":
            if code is None:
                code = build_code_extent(workdir)
            assert len(code) == end - start, \
                f"code extent size mismatch: 0x{len(code):x} != 0x{end - start:x}"
            region += code
        else:
            raise SystemExit(f"unknown extent kind {ext['kind']}")
    assert len(region) == REGION_LEN
    out_path.parent.mkdir(parents=True, exist_ok=True)
    out_path.write_bytes(bytes(region))
    return bytes(region)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", type=Path,
                    default=DECOMP / "build/bootregion/bootregion.bin")
    ap.add_argument("--verify", action="store_true",
                    help="also compare against the recovered reconstruction")
    args = ap.parse_args()

    region = build(args.out)
    print(f"built {args.out} ({len(region)} bytes)")
    if args.verify:
        recon = (DECOMP / "build/bootregion/reconstruction.bin").read_bytes()
        if region == recon:
            print("VERIFY PASS: build output is byte-identical to the "
                  "recovered reconstruction (0x14000 bytes)")
            return 0
        diffs = [i for i in range(REGION_LEN) if region[i] != recon[i]]
        print(f"VERIFY FAIL: {len(diffs)} differing bytes, first at "
              f"0x{diffs[0]:05x}")
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
