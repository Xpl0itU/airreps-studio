#!/usr/bin/env python3
"""fy_trace2 — Task FY spot traces:
(1) 0x082c08c0 original, all-zero case, full in-span trace
    (where does exit r0=0x3c00 come from?).
(2) 0x082af7fc orig vs cand on case arg1=0x0 at its true
    index 1031: r4 and the loaded byte at the ldrsb
    0x082af822 on both sides.
Diagnosis only."""
import importlib.util
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))

import cprobe  # noqa: E402


def _load(name, fn):
    spec = importlib.util.spec_from_file_location(name, HERE / fn)
    m = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(m)
    return m


ae2 = _load("ae2_probe", "ae2_probe.py")
ft = _load("ft_formed", "ft_formed.py")
fwt = _load("fw_trace", "fw_trace.py")

ft.BUILD_EXTRA_FLAGS = ["-fno-isolate-erroneous-paths-dereference",
                        "-fno-delete-null-pointer-checks"]
ft.PREFIX_MOD4_2 = True
ft.VMA_LINK = True

FLASH = cprobe.FLASH_OF_RAW0

fv = json.loads((HERE.parent / "adjudication-fv.json").read_text())
led = json.loads((DECOMP / "ledger.json").read_text())
img = cprobe.IMAGE.read_bytes()


def build_cand(addr_s):
    prior = dict(fv[addr_s])
    if not prior.get("probe_semantic_build"):
        prior["probe_semantic_build"] = "gcc13@-Os"
    addr = int(addr_s, 16)
    size = led[addr_s]["size"]
    sc = prior.get("size_correction")
    if sc:
        size = sc.get("adjudicated_span") or size
    src = DECOMP / prior["probe_source"]
    cname, opt = prior["probe_semantic_build"].split("@")
    cfg = dict(cprobe.COMPILERS[cname])
    cfg["extra"] = list(cfg.get("extra", [])) + \
        ["-include", str(HERE / "ghidra_types.h")] + \
        list(ft.BUILD_EXTRA_FLAGS)
    symbol = f"fn_{addr:08x}"
    cand = ft.compile_candidate(cfg, src, opt, symbol, addr, size,
                                f"fy_{symbol}_{cname}")
    return addr, size, cand


# (1) 0x082c08c0 full trace of the original
addr_s = "0x082c08c0"
addr, size, cand = build_cand(addr_s)
orig = img[addr - FLASH: addr - FLASH + size]
struct = ft.derive(addr, size, img)
regs0 = ft.base_regs(struct)
image, pokes = ft.build_case(struct, "all-zero",
                             dict(ft.PROFILES)["all-zero"], img)
print(f"== {addr_s} orig trace (entry r0={regs0[0]:#x} r1={regs0[1]:#x})")
print(fwt.disas(orig, addr, 60))
o = fwt.run_traced(orig, addr, regs0, image, 1000, pokes=pokes)
print("  trace:", [hex(a) for a in o["trace"]])
print(f"  exit r0={o['regs'][0]:#x}")

# (2) 0x082af7fc at the ldrsb
addr_s = "0x082af7fc"
addr, size, cand = build_cand(addr_s)
orig = img[addr - FLASH: addr - FLASH + size]
struct = ft.derive(addr, size, img)
regs0 = ft.base_regs(struct)
regs = list(regs0)
regs[1] = 0
image, pokes = ft.build_case(struct, "count2",
                             dict(ft.PROFILES)["count2"], img)
from unicorn import UC_HOOK_CODE
from unicorn.arm_const import UC_ARM_REG_R4

for label, code in (("orig", orig), ("cand", cand)):
    seen = {}
    r = fwt.run_traced(code, addr, regs, image, 1031, pokes=pokes)
    # rerun with a probe hook on the ldrsb address: patch by
    # tracing via a second run using _run_vma is not traced;
    # use the trace list: find last visit to 0x082af81e/822
    print(f"== {addr_s} {label}: exit r0={r['regs'][0]:#x} "
          f"r4={r['regs'][4]:#x} trace_tail="
          f"{[hex(a) for a in r['trace'][-8:]]}")
