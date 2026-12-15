#!/usr/bin/env python3
"""dq_explore — per-record uncovered-block analysis for Task DQ.

For each target: Func at adjudication span, hit set from std
coverage + generic directed corpora (verify_do.generic_cases +
generic_cases2) at the raised 300k cap, then print uncovered
blocks and write a full listing to cwork/dq/listings/.
"""
import importlib.util
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))


def _load(name, fn):
    spec = importlib.util.spec_from_file_location(name, HERE / fn)
    m = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(m)
    return m


import cprobe  # noqa: E402
import gen_band  # noqa: E402
vdn = _load("verify_dn", "verify_dn.py")
vdo = _load("verify_do", "verify_do.py")
vdp = _load("verify_dp", "verify_dp.py")

SPANS = json.loads((DECOMP / "cwork/spans-do.json").read_text())
OUTDIR = DECOMP / "cwork/dq/listings"
OUTDIR.mkdir(parents=True, exist_ok=True)


def span_of(addr_s):
    if addr_s in SPANS:
        return SPANS[addr_s]["span"]
    led = json.loads((DECOMP / "ledger.json").read_text())
    return led[addr_s]["size"]


def listing(fn, path):
    lines = []
    for a in sorted(fn.insns):
        i = fn.insns[a]
        blk = " <= BLOCK" if a in fn.blocks else ""
        lines.append(f"0x{a:08x}: {i.mnemonic:10s} {i.op_str}{blk}")
    path.write_text("\n".join(lines) + "\n")


def explore(addr_s):
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
    addr = int(addr_s, 16)
    span = span_of(addr_s)
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    fn = gen_band.Func(addr, span, md)
    img = cprobe.IMAGE.read_bytes()
    orig = img[addr - cprobe.FLASH_OF_RAW0:
               addr - cprobe.FLASH_OF_RAW0 + span]
    cand = vdn.build_cand(f"func_{addr:08x}",
                          f"cwork/band3/band-sim/func_{addr:08x}__{addr:08x}.c",
                          addr, span, False)
    shit, _ = vdn.std_coverage_hit(fn, orig)
    hit = set(shit)
    res = {}
    for name, cases in (("gen", vdo.generic_cases(addr, span)),
                        ("gen2", vdo.generic_cases2(addr, span))):
        comp, fail, h = vdp.directed_run_cap(orig, cand, addr, cases,
                                             cap=300000)
        res[name] = (comp, fail)
        hit |= h
    covered, uncovered = vdn.blocks_of(fn, hit)
    listing(fn, OUTDIR / f"{addr_s}.txt")
    print(json.dumps({
        "address": addr_s, "span": span, "blocks": len(fn.blocks),
        "covered": len(covered),
        "uncovered": [f"0x{b:08x}" for b in uncovered],
        "corpora": {k: v for k, v in res.items()},
        "ext_calls": [f"0x{c:08x}" for c in sorted(fn.ext_calls)],
        "tbh": {f"0x{k:08x}": [f"0x{t:08x}" for t in v]
                for k, v in fn.tbb_targets.items()},
    }))


if __name__ == "__main__":
    for a in sys.argv[1:]:
        explore(a)
