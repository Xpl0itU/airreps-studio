#!/usr/bin/env python3
"""GR flag-matrix benchmark for one ae2run binary variant.

Usage: gr_bench.py <binary> <label>

One pass over the gn_e2e 6 records (semantic_check_vma_rs
cases=128 + block_coverage_rs), per-phase times; record 1
carries daemon cold start + first fill generation, so the
steady figure sums records 2-6. Then a formed pair micro-
bench: gi_formed.adjudicate_sized on one GI record with
run_case_rs counted/timed -> per-case ms.
Verdicts/coverage printed for agreement checking.
Run 3x per variant; take medians of the steady sums.
"""
import json
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CWORK = DECOMP / "cwork"
sys.path.insert(0, str(CWORK / "tools"))
sys.path.insert(0, str(DECOMP / "tools"))
sys.path.insert(0, str(HERE))

BIN = sys.argv[1]
LABEL = sys.argv[2]

import ae2run_client  # noqa: E402
ae2run_client.BIN = Path(BIN)
import parity as P  # noqa: E402
import gen_band  # noqa: E402
from ae2run_client import semantic_check_vma_rs  # noqa: E402
from ae2run_cover import block_coverage_rs  # noqa: E402
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS  # noqa: E402

md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
md.detail = True
sample = P.build_sample(14)[:6]
sem_t, cov_t = [], []
for rec in sample:
    addr = int(rec["address"], 16)
    orig, cand, rv, fp = P.build_cand(rec, md)
    fn = gen_band.Func(addr, rec["size"], md)
    t0 = time.perf_counter()
    v, d = semantic_check_vma_rs(orig, cand, addr, cases=128,
                                 returns_value=rv, observe_s0=fp)
    t1 = time.perf_counter()
    cov = block_coverage_rs(fn, orig)
    t2 = time.perf_counter()
    sem_t.append(t1 - t0)
    cov_t.append(t2 - t1)
    print(f"{LABEL} {rec['address']}: sem {t1 - t0:.2f}s "
          f"cov {t2 - t1:.2f}s verdict={v} "
          f"cov=({len(cov[0])},{len(cov[1])},{cov[2]})", flush=True)
steady_sem = sum(sem_t[1:])
steady_cov = sum(cov_t[1:])
print(f"{LABEL} STEADY sem_sum {steady_sem:.2f}s cov_sum "
      f"{steady_cov:.2f}s total {(steady_sem + steady_cov):.2f}s "
      f"sem_ms_per_run {1000 * steady_sem / (5 * 256):.2f}", flush=True)

# ---- formed pair micro-bench ----
import cprobe  # noqa: E402
import ft_formed as ft  # noqa: E402
import gi_formed  # noqa: E402
from ae2run_formed import run_case_rs  # noqa: E402

calls = {"n": 0, "t": 0.0}


def rc_rs(*a, **kw):
    t0 = time.perf_counter()
    try:
        return run_case_rs(*a, cap=kw.get("cap", 40000),
                           call_model=kw.get("call_model"),
                           entry_apsr=ft.ENTRY_APSR,
                           frame_relativize=ft.FRAME_RELATIVIZE)
    finally:
        calls["n"] += 1
        calls["t"] += time.perf_counter() - t0


ft.run_case = rc_rs
gi_formed.run_case = rc_rs
gi_formed.ft.run_case = rc_rs
pay = json.loads((CWORK / "adjudication-gi.json").read_text())
led = json.loads((DECOMP / "ledger.json").read_text())
img = cprobe.IMAGE.read_bytes()
addr_s = "0x081cba16"
res = gi_formed.adjudicate_sized(addr_s, pay[addr_s], img, md,
                                 led[addr_s]["size"])
print(f"{LABEL} PAIR {addr_s}: calls {calls['n']} "
      f"run_case_sum {calls['t']:.2f}s "
      f"ms_per_case {1000 * calls['t'] / max(calls['n'], 1):.2f} "
      f"verdict={str(res.get('verdict', res))[:60]}", flush=True)
print(f"{LABEL} DONE", flush=True)
