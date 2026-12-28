#!/usr/bin/env python3
"""GH diagnosis round 3: per-record traces for the individually
diagnosed records 0x082f81a0 and 0x082355bc — regenerate the failing
std case, run original and linked candidate under _run_vma, and
print exit states plus the original's in-span PC trace.

Usage: gh_diag3.py <addr> <case>
"""
import importlib.util
import json
import random
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))


def _load(name, fname):
    spec = importlib.util.spec_from_file_location(name, HERE / fname)
    m = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(m)
    return m


ae2 = _load("ae2_probe", "ae2_probe.py")
cprobe = _load("cprobe", "cprobe.py")
ftf = _load("ft_formed", "ft_formed.py")

ADDR = int(sys.argv[1], 16)
CASE = int(sys.argv[2]) if len(sys.argv) > 2 else 0
cls = json.loads((HERE.parent / "gh-classify.json").read_text())
ge = json.loads((HERE.parent / "adjudication-ge.json").read_text())
size = cls[f"0x{ADDR:08x}"]["size"]
src = DECOMP / ge[f"0x{ADDR:08x}"]["probe_source"]
symbol = f"fn_{ADDR:08x}"
img = cprobe.IMAGE.read_bytes()
orig = img[ADDR - cprobe.FLASH_OF_RAW0: ADDR - cprobe.FLASH_OF_RAW0 + size]
cfg = dict(cprobe.COMPILERS["gcc13"])
cfg["extra"] = list(cfg.get("extra", [])) + \
    ["-include", str(HERE / "ghidra_types.h")]
obj = cprobe.compile_obj(cfg, src, "-Os", f"gh3_{symbol}")
lnk = ftf._link_extract(cfg, obj, symbol, ADDR, size, f"gh3_{symbol}",
                        ADDR)

rng_master = random.Random(ADDR)
for ci in range(CASE + 1):
    rng = random.Random(rng_master.randrange(1 << 30) + ci)
    zero_ram = (ci % 4 == 3)
    scratch = b"\x00" * 0x10000 if zero_ram else \
        bytes(rng.randrange(256) for _ in range(4096)) + \
        b"\x00" * (0x10000 - 4096)
    family = ci % 3
    if family == 0:
        regs = [rng.randrange(0, 256) for _ in range(13)]
    elif family == 1:
        base = ae2.VMA_SCRATCH + 0x100
        offs = sorted(rng.randrange(0, 0x40) * 4 for _ in range(4))
        regs = [base + o for o in offs] + \
            [rng.randrange(0, 256) for _ in range(9)]
    else:
        regs = []
        for _ in range(13):
            kind = rng.randrange(4)
            if kind == 0:
                regs.append(rng.randrange(0, 64))
            elif kind == 1:
                regs.append(ae2.VMA_SCRATCH + rng.randrange(0, 0x800) * 4)
            elif kind == 2:
                regs.append(rng.randrange(0, 2 ** 32))
            else:
                regs.append(ae2.VMA_SCRATCH + rng.randrange(0, 0x1000))
print("case", CASE, "regs:", [hex(r) for r in regs])
o, oerr, _ = ae2._run_vma(orig, ADDR, regs, scratch, CASE,
                          zero_ram=zero_ram, cap=40000)
c, cerr, _ = ae2._run_vma(lnk, ADDR, regs, scratch, CASE,
                          zero_ram=zero_ram, cap=40000)
print("orig:", "completed" if o else oerr,
      "r0..r3:", [hex(x) for x in o[0][:4]] if o else None)
print("cand:", "completed" if c else cerr,
      "r0..r3:", [hex(x) for x in c[0][:4]] if c else None)
if o and c:
    om = {k: v for k, v in o[2].items() if k != "stack"}
    cm = {k: v for k, v in c[2].items() if k != "stack"}
    for k in sorted(set(om) | set(cm)):
        if om.get(k) != cm.get(k):
            a, b = om.get(k), cm.get(k)
            if a and b:
                diffs = [i for i in range(min(len(a), len(b)))
                         if a[i] != b[i]][:12]
                print(f"mem {k}: first diffs at "
                      f"{[hex(i) for i in diffs]}: "
                      f"orig {[hex(a[i]) for i in diffs]} "
                      f"cand {[hex(b[i]) for i in diffs]}")
            else:
                print(f"mem {k}: present on one side only")
