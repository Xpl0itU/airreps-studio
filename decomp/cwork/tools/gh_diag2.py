#!/usr/bin/env python3
"""GH diagnosis round 2: the 11 records the linked build did not pass
in gh_classify. Frame-FAILs re-run with relativize_frame=True; the FP
record retried via the FP_HARD hard-float build with s0 observed; the
still-nonreturning linked candidates traced at their failing case.

Usage: gh_diag2.py
"""
import importlib.util
import json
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
gen_band = ae2.gen_band

from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS  # noqa: E402
md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
md.detail = True

cls = json.loads((HERE.parent / "gh-classify.json").read_text())
ge = json.loads((HERE.parent / "adjudication-ge.json").read_text())
img = cprobe.IMAGE.read_bytes()
cfg = dict(cprobe.COMPILERS["gcc13"])
cfg["extra"] = list(cfg.get("extra", [])) + \
    ["-include", str(HERE / "ghidra_types.h")]

FRAME = ["0x081f6502", "0x081f6566", "0x081f6a04", "0x081f6b00",
         "0x082ffde8"]
ODD = ["0x082355bc", "0x082f81a0"]
NONRET = ["0x081d9b34", "0x081f6eb4", "0x08284584"]
FPREC = "0x0833fa94"


def build(addr_s):
    e = ge[addr_s]
    addr = int(addr_s, 16)
    size = cls[addr_s]["size"]
    src = DECOMP / e["probe_source"]
    symbol = f"fn_{addr:08x}"
    obj = cprobe.compile_obj(cfg, src, "-Os", f"gh2_{symbol}")
    lnk = ftf._link_extract(cfg, obj, symbol, addr, size,
                            f"gh2_{symbol}", addr)
    orig = img[addr - cprobe.FLASH_OF_RAW0:
               addr - cprobe.FLASH_OF_RAW0 + size]
    return addr, size, orig, lnk


for addr_s in FRAME + ODD:
    addr, size, orig, lnk = build(addr_s)
    rv = cls[addr_s]["returns_value"]
    v, d = ae2.semantic_check_vma(orig, lnk, addr, cases=32,
                                  returns_value=rv,
                                  relativize_frame=True)
    print(f"{addr_s} linked+relativize: {v}: {d[:220]}", flush=True)

# FP record: declare FP_HARD, hard-float build, s0 observed
addr_s = FPREC
e = ge[addr_s]
addr = int(addr_s, 16)
size = cls[addr_s]["size"]
src = DECOMP / e["probe_source"]
symbol = f"fn_{addr:08x}"
gen_band.FP_HARD.add(addr)
cfgh = dict(cfg)
obj = cprobe.compile_obj(
    cfgh, src, "-Os", f"gh2_{symbol}_hf",
    flags=["-mfloat-abi=hard" if f == "-mfloat-abi=soft" else f
           for f in cprobe.CPU_FLAGS])
try:
    lnk = ftf._link_extract(cfgh, obj, symbol, addr, size,
                            f"gh2_{symbol}_hf", addr)
    orig = img[addr - cprobe.FLASH_OF_RAW0:
               addr - cprobe.FLASH_OF_RAW0 + size]
    v, d = ae2.semantic_check_vma(orig, lnk, addr, cases=32,
                                  returns_value=True, observe_s0=True)
    print(f"{addr_s} FP_HARD linked: {v}: {d[:220]}", flush=True)
except Exception as ex:
    print(f"{addr_s} FP_HARD linked build error: {ex}", flush=True)

# nonreturning linked candidates: cap-escalation probe on failing case
for addr_s in NONRET:
    addr, size, orig, lnk = build(addr_s)
    det = cls[addr_s]["linked_detail"]
    import re
    m = re.search(r"case (\d+)", det)
    case = int(m.group(1)) if m else 0
    # regenerate the case exactly as semantic_check_vma does
    import random
    rng_master = random.Random(addr)
    for ci in range(case + 1):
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
    for cap in (40000, 300000, 2000000):
        c, cerr, _ = ae2._run_vma(lnk, addr, regs, scratch, case,
                                  zero_ram=zero_ram, cap=cap)
        print(f"{addr_s} case {case} cap {cap}: "
              f"{'completed' if c is not None else cerr}", flush=True)
        if c is not None:
            break
