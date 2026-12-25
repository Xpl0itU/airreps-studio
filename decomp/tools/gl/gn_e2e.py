#!/usr/bin/env python3
"""GN item 3 end-to-end measure: the std chain's verify
stage exactly as verify_band.main runs it per record --
semantic_check_vma(cases=128) + block_coverage -- once on
the Python primitives, once with the ae2run shims
(semantic_check_vma_rs + block_coverage_rs) substituted.
Same records, same candidates (parity.build_cand), wall
times per record; verdicts, details and coverage must
agree. Run with the decomp-tools venv python.
"""
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CWORK = DECOMP / "cwork"
sys.path.insert(0, str(CWORK / "tools"))
sys.path.insert(0, str(DECOMP / "tools"))
sys.path.insert(0, str(HERE))

import parity as P  # noqa: E402
import ae2_probe as ae2  # noqa: E402
import gen_band  # noqa: E402
import verify_band as vb  # noqa: E402
from ae2run_client import semantic_check_vma_rs  # noqa: E402
from ae2run_cover import block_coverage_rs  # noqa: E402
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS  # noqa: E402

import os as _os
# Gate harness (Task GV): the Python runners are the
# ground-truth reference for this harness's comparisons,
# so it self-declares ground-truth mode -- the only mode
# in which the chain modules will run Python (adjudication
# on them is banned; see verify_band._rs_enabled).
_os.environ.setdefault("AE2RUN_CHAIN", "0")
_os.environ.setdefault("AE2RUN_GROUND_TRUTH", "1")



def main():
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    sample = P.build_sample(14)[:6]
    for rec in sample:
        addr = int(rec["address"], 16)
        orig, cand, rv, fp = P.build_cand(rec, md)
        fn = gen_band.Func(addr, rec["size"], md)
        out = {}
        for mode in ("py", "rs"):
            t0 = time.perf_counter()
            if mode == "py":
                v, d = ae2.semantic_check_vma(orig, cand, addr, cases=128,
                                              returns_value=rv,
                                              observe_s0=fp)
                cov = vb.block_coverage(fn, orig)
            else:
                v, d = semantic_check_vma_rs(orig, cand, addr, cases=128,
                                             returns_value=rv,
                                             observe_s0=fp)
                cov = block_coverage_rs(fn, orig)
            out[mode] = (time.perf_counter() - t0, v, d,
                         (len(cov[0]), len(cov[1]), cov[2]))
            print(f"{rec['address']} {mode}: {out[mode][0]:.1f}s "
                  f"verdict={v} cov={out[mode][3]}", flush=True)
        agree = out["py"][1:] == out["rs"][1:]
        print(f"{rec['address']}: py {out['py'][0]:.1f}s rs "
              f"{out['rs'][0]:.1f}s agree={agree}", flush=True)


if __name__ == "__main__":
    main()
