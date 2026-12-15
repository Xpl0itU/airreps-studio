#!/usr/bin/env python3
"""adjudicate_dq — Task DQ item 3: adjudicate prologue-scan
units (whole function = enclosing start + fragment) with the
standard ladder + generic directed corpora at the 300k cap.
A unit promotes only at full block coverage with zero failures.
Usage: adjudicate_dq.py <start_hex> <span> [<start_hex> <span>...]
Writes/updates cwork/adjudication-dq-frag.json.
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
ae2 = _load("ae2_probe", "ae2_probe.py")
vdn = _load("verify_dn", "verify_dn.py")
vdo = _load("verify_do", "verify_do.py")
vdp = _load("verify_dp", "verify_dp.py")
gdp = _load("gen_dp", "gen_dp.py")

OUT = DECOMP / "cwork/adjudication-dq-frag.json"


def adjudicate(addr, span):
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
    img = cprobe.IMAGE.read_bytes()
    orig = img[addr - cprobe.FLASH_OF_RAW0:
               addr - cprobe.FLASH_OF_RAW0 + span]
    gdp.gen(addr, span)
    cand = vdn.build_cand(
        f"func_{addr:08x}",
        f"cwork/dp/func_{addr:08x}__{addr:08x}.c", addr, span, False)
    verdict, detail = ae2.semantic_check_vma(
        orig, cand, addr, cases=128, returns_value=True)
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    fn = gen_band.Func(addr, span, md)
    shit, _ = vdn.std_coverage_hit(fn, orig)
    hit = set(shit)
    res = {"address": f"0x{addr:08x}", "span": span,
           "std": verdict, "std_detail": str(detail)[:200]}
    if verdict != "PASS":
        res["blocks"] = None
        return res
    for name, cases in (("gen", vdo.generic_cases(addr, span)),
                        ("gen2", vdo.generic_cases2(addr, span))):
        comp, fail, h = vdp.directed_run_cap(orig, cand, addr, cases,
                                             cap=300000)
        res[name] = {"compared": comp, "fail": fail}
        hit |= h
        if fail:
            break
    covered, uncovered = vdn.blocks_of(fn, hit)
    res["blocks"] = f"{len(covered)}/{len(fn.blocks)}"
    res["uncovered"] = [f"0x{b:08x}" for b in uncovered]
    return res


def main():
    args = sys.argv[1:]
    out = {}
    if OUT.exists():
        out = json.loads(OUT.read_text())
    for i in range(0, len(args), 2):
        addr = int(args[i], 16)
        span = int(args[i + 1])
        try:
            res = adjudicate(addr, span)
        except Exception as e:
            res = {"address": f"0x{addr:08x}", "span": span,
                   "error": f"{type(e).__name__}: {e}"}
        out[res["address"]] = res
        OUT.write_text(json.dumps(out, indent=1))
        print(json.dumps(res), flush=True)


if __name__ == "__main__":
    main()
