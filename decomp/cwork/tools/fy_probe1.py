#!/usr/bin/env python3
"""fy_probe1 — Task FY minimisation step 0: run the all-zero
formed case on both sides under the FIXED build (FW hooks)
for given records and print full exit registers + the
original/candidate r0 values. Diagnosis only."""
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

ft.BUILD_EXTRA_FLAGS = ["-fno-isolate-erroneous-paths-dereference",
                        "-fno-delete-null-pointer-checks"]
ft.PREFIX_MOD4_2 = True
ft.VMA_LINK = True

FLASH = cprobe.FLASH_OF_RAW0


def run(addr_s, case_name="all-zero"):
    fv = json.loads((HERE.parent / "adjudication-fv.json").read_text())
    led = json.loads((DECOMP / "ledger.json").read_text())
    prior = dict(fv[addr_s])
    if not prior.get("probe_semantic_build"):
        prior["probe_semantic_build"] = "gcc13@-Os"
    addr = int(addr_s, 16)
    size = led[addr_s]["size"]
    sc = prior.get("size_correction")
    if sc:
        size = sc.get("adjudicated_span") or size
    img = cprobe.IMAGE.read_bytes()
    orig = img[addr - FLASH: addr - FLASH + size]
    src = DECOMP / prior["probe_source"]
    cname, opt = prior["probe_semantic_build"].split("@")
    cfg = dict(cprobe.COMPILERS[cname])
    cfg["extra"] = list(cfg.get("extra", [])) + \
        ["-include", str(HERE / "ghidra_types.h")] + \
        list(ft.BUILD_EXTRA_FLAGS)
    symbol = f"fn_{addr:08x}"
    cand = ft.compile_candidate(cfg, src, opt, symbol, addr, size,
                                f"fy_{symbol}_{cname}")
    struct = ft.derive(addr, size, img)
    regs0 = ft.base_regs(struct)
    prof = dict(ft.PROFILES)[case_name]
    image, pokes = ft.build_case(struct, case_name, prof, img)
    o, oerr, _ = ae2._run_vma(orig, addr, regs0, image, 1000,
                              cap=40000, pokes=pokes or None)
    c, cerr, _ = ae2._run_vma(cand, addr, regs0, image, 1000,
                              cap=40000, pokes=pokes or None)
    print(f"== {addr_s} size={size} case={case_name}")
    if o is None:
        print(f"  orig: skip {oerr}")
        return
    if c is None:
        print(f"  cand: nonreturn {cerr}")
        return
    print(f"  orig regs: {[hex(v) for v in o[0]]} sp={o[1]:#x}")
    print(f"  cand regs: {[hex(v) for v in c[0]]} sp={c[1]:#x}")
    print(f"  entry regs: {[hex(v) for v in regs0]}")
    print(f"  cand len: {len(cand)} orig len: {len(orig)}")


if __name__ == "__main__":
    for a in sys.argv[1:]:
        run(a)
