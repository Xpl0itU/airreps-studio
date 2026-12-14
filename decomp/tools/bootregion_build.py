#!/usr/bin/env python3
"""Boot-region build (THE GATE).

Builds flash phys [0, 0x14000) from checked-in source only:

  * the registry extent from the data asset
    decomp/src/data/bootregion-registry.json (records emitted at
    stride 0x30: id @+0x00, base @+0x0C, size @+0x14, all other
    fields zero; then the DUMMYEND terminator slot);
  * the code extent by assembling decomp/src/boot/boot_*.S with
    the pinned Arm GNU toolchain and linking every section at
    its VMA with a generated linker script; functions promoted
    to C at tier C-byte (decomp/src/boot/cbuild.json, Task BY)
    are compiled from their .c sources with the recorded
    compiler/optimisation instead — their band-file bodies were
    removed, and the build asserts each compiled section's size
    against the census size recorded in cbuild.json;
  * the erased extents as 0xFF fill —
  all composed per decomp/src/boot/extents.json.

The build reads NOTHING from the capture or the corpus: the
dump's only consumers are the intake/recovery/retirement tools
(bootregion_parse.py / bootregion_recover.py /
bootregion_retire.py), which are not part of this path.
--verify is the gate, and since the corrected re-capture
(2026-12-13) it compares the output against the RE-CAPTURE
ITSELF (the true byte image of the region, read by this
verification only, never by the build — the capture stays
outside the repo and out of the build path), and also against
the reconstruction, which the retirement folded to be identical
to the re-capture. Both comparisons must pass. History: the
gate originally compared against the reconstruction alone,
because the first capture was frame-shifted (the dumper lost
byte 255 of every page; 211 of the 320 lost bytes were proven
recoveries, 109 carried candidate sets — see
decomp/build/bootregion/holes.json). The re-capture confirmed
all 211 proven bytes and retired the 109 (83 inside their
candidate sets; 26 outside, for the two generator flaws the
retirement recorded — no proven recovery was wrong). The
gate's claim is now the strong one: source reproduces the
hardware-read region byte-for-byte.

RECONSTRUCTION-ONLY: the output exists so the emulator can map
the region from source. It is never a flash target.

Usage:
    bootregion_build.py [--out decomp/build/bootregion/bootregion.bin]
    bootregion_build.py --verify [--capture PATH]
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


CBUILD_CPU_FLAGS = ["-mcpu=cortex-m4", "-mthumb", "-mfloat-abi=soft",
                    "-ffreestanding", "-nostdlib", "-fno-builtin"]


def cbuild_compiler(name):
    """Resolve a cbuild.json compiler name to its cc path, the way
    tools/bootregion_probe.py resolves its ladder."""
    if name == "gcc13":
        return tc_bin() / "arm-none-eabi-gcc"
    if name == "gcc15":
        return (Path.home() / "workspace/airreps/mp-build/toolchains"
                / "gcc15/bin/arm-none-eabi-gcc")
    if name == "llvm-et":
        return (Path.home() / "workspace/airreps/decomp-tools"
                / "llvm-et-arm-19.1.5/bin/clang")
    raise SystemExit(f"cbuild.json: unknown compiler {name!r}")


def build_code_extent(workdir):
    tc = tc_bin()
    gcc = tc / "arm-none-eabi-gcc"
    ld = tc / "arm-none-eabi-ld"
    objcopy = tc / "arm-none-eabi-objcopy"
    objdump = tc / "arm-none-eabi-objdump"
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
    # Functions promoted to C at tier C-byte (Task BY): compile the
    # recorded sources; each contributes its .text.func_<vma>
    # section, which must not also exist in the band files, and
    # whose size must equal the census size in cbuild.json (the
    # byte proof compared the full section against the extent).
    cbuild_path = SRC / "boot" / "cbuild.json"
    if cbuild_path.exists():
        cbuild = json.loads(cbuild_path.read_text())
        seen = {name for name, _ in sections}
        for entry in cbuild["functions"]:
            cc = cbuild_compiler(entry["compiler"])
            src = SRC / "boot" / entry["file"]
            obj = workdir / (src.stem + ".c.o")
            run([cc, *CBUILD_CPU_FLAGS, entry["opt"], "-c", src,
                 "-o", obj])
            objs.append(obj)
            name = f".text.func_{entry['symbol'][len('boot_'):]}"
            if name in seen:
                raise SystemExit(
                    f"cbuild: section {name} also present in a band "
                    "file; the .byte body must be removed when a "
                    "function is promoted to C-byte")
            seen.add(name)
            vma = int(entry["symbol"][len("boot_"):], 16)
            sections.append((name, vma))
            out = run([objdump, "-h", obj])
            m = re.search(rf"^\s*\d+\s+{re.escape(name)}\s+"
                          r"([0-9a-f]+)\s", out, re.M)
            if not m:
                raise SystemExit(f"cbuild: {obj} has no section {name}")
            if int(m.group(1), 16) != entry["size"]:
                raise SystemExit(
                    f"cbuild: {name} compiled to "
                    f"{int(m.group(1), 16)} bytes, census size is "
                    f"{entry['size']} — the C-byte proof does not "
                    "transfer to this build")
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


DEFAULT_CAPTURE = (Path.home() / "workspace/airreps/firmware"
                   / "bootregion_s865_V310.1.865.10_fixed.bin")


def compare(region, target, label):
    if region == target:
        print(f"VERIFY PASS: build output is byte-identical to {label} "
              "(0x14000 bytes)")
        return True
    diffs = [i for i in range(REGION_LEN) if region[i] != target[i]]
    print(f"VERIFY FAIL vs {label}: {len(diffs)} differing bytes, "
          f"first at 0x{diffs[0]:05x}")
    return False


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", type=Path,
                    default=DECOMP / "build/bootregion/bootregion.bin")
    ap.add_argument("--verify", action="store_true",
                    help="gate: compare against the corrected re-capture "
                         "and the reconstruction (evidence only; neither "
                         "is a build input)")
    ap.add_argument("--capture", type=Path, default=DEFAULT_CAPTURE,
                    help="the corrected re-capture (evidence side)")
    args = ap.parse_args()

    region = build(args.out)
    print(f"built {args.out} ({len(region)} bytes)")
    if args.verify:
        if not args.capture.exists():
            print(f"VERIFY FAIL: re-capture not found at {args.capture} "
                  "— the gate needs the evidence file (it lives in the "
                  "local corpus, outside the repo)")
            return 1
        capture = args.capture.read_bytes()
        recon = (DECOMP / "build/bootregion/reconstruction.bin").read_bytes()
        ok = compare(region, capture,
                     f"the corrected re-capture ({args.capture.name})")
        ok = compare(region, recon, "the reconstruction") and ok
        return 0 if ok else 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
