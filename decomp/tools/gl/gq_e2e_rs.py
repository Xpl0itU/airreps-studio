#!/usr/bin/env python3
"""GQ rs-only repeat measure: the gn_e2e verify stage
(semantic_check_vma_rs cases=128 + block_coverage_rs) on the
same 6 records gn_e2e uses, REPS repeats, per-record medians.
Verdicts/details/coverage printed per rep so a run can be
diffed against the Python ground truth in gn_e2e's output.
Run with the decomp-tools venv python."""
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
import gen_band  # noqa: E402
from ae2run_client import semantic_check_vma_rs  # noqa: E402
from ae2run_cover import block_coverage_rs  # noqa: E402
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS  # noqa: E402

REPS = int(sys.argv[1]) if len(sys.argv) > 1 else 3


def main():
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    sample = P.build_sample(14)[:6]
    times = {}
    for rep in range(REPS):
        for rec in sample:
            addr = int(rec["address"], 16)
            orig, cand, rv, fp = P.build_cand(rec, md)
            fn = gen_band.Func(addr, rec["size"], md)
            t0 = time.perf_counter()
            v, d = semantic_check_vma_rs(orig, cand, addr, cases=128,
                                         returns_value=rv, observe_s0=fp)
            cov = block_coverage_rs(fn, orig)
            dt = time.perf_counter() - t0
            times.setdefault(rec["address"], []).append(dt)
            print(f"rep{rep} {rec['address']}: {dt:.1f}s verdict={v} "
                  f"cov=({len(cov[0])},{len(cov[1])},{cov[2]})", flush=True)
    print("== medians ==")
    tot = 0.0
    for addr, ts in times.items():
        med = sorted(ts)[len(ts) // 2]
        tot += med
        print(f"{addr}: median {med:.1f}s of {[round(t, 1) for t in ts]}")
    print(f"median-sum per record set: {tot:.1f}s; mean/record {tot / len(times):.1f}s")


if __name__ == "__main__":
    main()
