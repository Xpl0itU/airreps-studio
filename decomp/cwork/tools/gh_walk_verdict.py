#!/usr/bin/env python3
"""gh_walk_verdict — Task GH: full 128-case verdicts at cap
3,000,000 for the two walk records whose linked candidates
complete only above the Task DW 300,000 cap (diagnosed per
case by tools/gh_walk.py: 0x081d9b34 case 29 and 0x081f6eb4
case 9 both complete at 1,000,000 with the original completing
inside 300,000). Same case set and comparison as the standard
verdict; only the instruction budget changes. Writes
adjudication-gh-x2.json.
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
vb = _load("verify_band", "verify_band.py")
gen_band = ae2.gen_band
import gh_walk as gw
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS

md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
md.detail = True
out = {}
for addr_s in ("0x081d9b34", "0x081f6eb4"):
    orig, cand, size = gw.linked_cand(addr_s)
    addr = int(addr_s, 16)
    verdict, detail = ae2.semantic_check_vma(
        orig, cand, addr, cases=128,
        returns_value=gw.CLS[addr_s]["returns_value"],
        cap=3000000)
    fn = gen_band.Func(addr, size, md)
    covered, uncovered, completed = vb.block_coverage(fn, orig)
    out[addr_s] = {
        "address": addr_s, "extended_verdict": verdict,
        "extended_detail": detail, "cap": 3000000,
        "blocks_total": len(fn.blocks),
        "blocks_covered": len(covered),
        "blocks_uncovered": [f"0x{b:08x}" for b in uncovered],
        "coverage_cases_completed": completed}
    print(addr_s, verdict, f"blocks {len(covered)}/{len(fn.blocks)}",
          flush=True)
(HERE.parent / "adjudication-gh-x2.json").write_text(
    json.dumps(out, indent=1))
print("wrote adjudication-gh-x2.json")
