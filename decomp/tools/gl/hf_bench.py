#!/usr/bin/env python3
"""HF bench: per-record stage times under one daemon config.

Config comes from the environment of THIS process (the shim
spawns the daemon as a child): AE2RUN_BIN pins the binary,
AE2RUN_JOBS_PAR is inherited by the daemon.

Modes:
  std    — the 12-record GL sample: build_cand, semantic
           (128 cases), coverage (128 cases), per record,
           2 reps, medians.
  formed — the 2 GI formed_time records: gi_formed
           adjudicate_sized wall time. With --serial-formed
           ft_formed.run_case is wrapped (identity) first,
           which forces _run_cases onto the serial loop —
           the A/B control for the pair_batch path.
"""
import argparse
import json
import statistics
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CWORK = DECOMP / "cwork"
sys.path.insert(0, str(CWORK / "tools"))
sys.path.insert(0, str(DECOMP / "tools"))
sys.path.insert(0, str(HERE))

import os
os.environ.setdefault("AE2RUN_HOST_OFF", "1")

import parity as P  # noqa: E402
import gen_band  # noqa: E402
from ae2run_client import semantic_check_vma_rs  # noqa: E402
from ae2run_cover import block_coverage_rs  # noqa: E402
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS  # noqa: E402


def med(xs):
    return round(statistics.median(xs), 3)


def std():
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    sample = P.build_sample(3)
    tot = []
    for rec in sample:
        addr = int(rec["address"], 16)
        b, s, c = [], [], []
        verdict = None
        for rep in range(2):
            t0 = time.perf_counter()
            orig, cand, rv, fp = P.build_cand(rec, md)
            b.append(time.perf_counter() - t0)
            fn = gen_band.Func(addr, rec["size"], md)
            t0 = time.perf_counter()
            v, d = semantic_check_vma_rs(orig, cand, addr, cases=128,
                                         returns_value=rv,
                                         observe_s0=fp)
            s.append(time.perf_counter() - t0)
            verdict = v
            t0 = time.perf_counter()
            cov = block_coverage_rs(fn, orig)
            c.append(time.perf_counter() - t0)
        tot.append(med(b) + med(s) + med(c))
        print(f"{rec['address']} {rec['cls']}: build={med(b)} "
              f"sem={med(s)} cov={med(c)} verdict={verdict}",
              flush=True)
    print(f"STD total/record median: {med(tot)} s "
          f"(build+sem+cov medians: "
          f"{med([0]) if False else ''}see rows)")


def formed(serial):
    import ft_formed as ft
    import gi_formed
    if serial:
        orig_rc = ft.run_case

        def wrapped(*a, **kw):
            return orig_rc(*a, **kw)
        ft.run_case = wrapped
        gi_formed.run_case = wrapped
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    img = P.IMG
    pay = json.loads((CWORK / "adjudication-gi.json").read_text())
    led = json.loads((DECOMP / "ledger.json").read_text())
    for addr_s in ("0x081cb512", "0x081cba16"):
        e = pay[addr_s]
        t0 = time.perf_counter()
        res = gi_formed.adjudicate_sized(addr_s, e, img, md,
                                         led[addr_s]["size"])
        dt = time.perf_counter() - t0
        print(f"formed {addr_s}: {dt:.2f} s "
              f"verdict={str(res.get('verdict', res))[:60]}",
              flush=True)


if __name__ == "__main__":
    ap = argparse.ArgumentParser()
    ap.add_argument("mode", choices=["std", "formed"])
    ap.add_argument("--serial-formed", action="store_true")
    args = ap.parse_args()
    if args.mode == "std":
        std()
    else:
        formed(args.serial_formed)
