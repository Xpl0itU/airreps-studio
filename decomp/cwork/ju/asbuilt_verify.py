#!/usr/bin/env python3
"""Task JU as-built verification for placed Rust records
(adapted from JC's asbuilt_verify.py, legs 1-2):
 1. segment.bin slice == segment.elf section bytes
    (extraction integrity of the binary leg);
 2. segment slice differs from the build object's raw
    .text only inside that object's relocation sites
    (the link patched exactly the declared bindings).
Run with JU_TREE=<tree root> (the prototype tree)."""
import json, os, re, subprocess, sys
from pathlib import Path

TC = ("/home/hatch/workspace/airreps/decomp-tools/"
      "arm-gnu-toolchain-13.2.Rel1-x86_64-arm-none-eabi/bin")
OBJDUMP = f"{TC}/arm-none-eabi-objdump"
OBJCOPY = f"{TC}/arm-none-eabi-objcopy"
READELF = f"{TC}/arm-none-eabi-readelf"
ROOT = Path(os.environ["JU_TREE"])
DECOMP = ROOT / "decomp"
OUT = DECOMP / "build/segment/865-custom"
BASE = 0x081CA000

report = json.load(open(OUT / "report.json"))
seg = (OUT / "segment.bin").read_bytes()
cen = json.loads((DECOMP / "census-s865.json").read_text())
sizes = {f["address"]: f["size"] for f in cen["functions"]}
adj = {int(a, 16): new
       for a, old, new in report["span_adjustments_census_to_section"]}
placed = [r for r in report["rust_ports"]["placed"]
          if "not_placed" not in r]

def run(cmd):
    return subprocess.run(cmd, capture_output=True, text=True).stdout

ok = bad = 0
fails = []
for r in placed:
    addr = int(r["addr"], 16)
    entry = r["entry"]
    span = adj.get(addr, sizes[addr])
    sl = seg[addr - BASE: addr - BASE + span]
    # leg 1: ELF section bytes
    elf_sec = subprocess.run(
        [OBJCOPY, "-O", "binary", f"--only-section=.text.{entry}",
         str(OUT / "segment.elf"), "/dev/stdout"],
        capture_output=True).stdout
    if sl != elf_sec:
        bad += 1; fails.append((r["addr"], "leg1 elf mismatch"))
        continue
    # leg 2: object bytes vs slice outside relocation sites
    obj = OUT / "obj" / (re.sub(r"[^A-Za-z0-9]+", "_",
                                 r["source"]) + ".o")
    if not obj.exists():
        bad += 1; fails.append((r["addr"], "object not found"))
        continue
    raw = subprocess.run(
        [OBJCOPY, "-O", "binary", f"--only-section=.text.{entry}",
         str(obj), "/dev/stdout"], capture_output=True).stdout
    if len(raw) != span:
        bad += 1; fails.append((r["addr"],
                                f"object size {len(raw)} != span {span}"))
        continue
    relocs = set()
    for line in run([READELF, "-r", str(obj)]).splitlines():
        m = re.match(r"^([0-9a-f]{8})\s", line)
        if m:
            off = int(m.group(1), 16)
            relocs.update(range(off, off + 4))
    diffs = [i for i in range(span) if sl[i] != raw[i]]
    outside = [i for i in diffs if i not in relocs]
    if outside:
        bad += 1
        fails.append((r["addr"],
                      f"leg2 diffs outside relocs at {outside[:6]}"))
        continue
    ok += 1
print(json.dumps({"placed": len(placed), "asbuilt_ok": ok,
                  "asbuilt_bad": bad, "fails": fails[:12]}, indent=1))
