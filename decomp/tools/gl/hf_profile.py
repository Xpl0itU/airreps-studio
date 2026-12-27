#!/usr/bin/env python3
"""HF profile: where the wired chain's per-record seconds sit.

Std stage (verify_band's per-record work): build_cand compile,
semantic_check_vma_rs (1 daemon job, 128 cases), block_coverage_rs
(1 daemon job, 128 cases). Probe stage: ae2run_probe.probe_fn_rs.
Formed stage: gi_formed.adjudicate_sized on 2 GI records with
run_case_rs call counting.

Every daemon job is wrapped: wall time, daemon-reported
elapsed_ms, wire bytes out (JSON) — Python overhead = wall -
daemon elapsed. Run with the decomp-tools venv python.
AE2RUN_BIN pins the daemon binary (live PGO binary for the
baseline; the hf-scratch build for A/B).
"""
import json
import os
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

os.environ.setdefault("AE2RUN_HOST_OFF", "1")

import parity as P  # noqa: E402
import gen_band  # noqa: E402
import verify_band as vb  # noqa: E402
import ae2run_client  # noqa: E402
import ae2run_cover  # noqa: E402
import ae2run_formed  # noqa: E402
import ae2run_probe  # noqa: E402
from ae2run_client import semantic_check_vma_rs  # noqa: E402
from ae2run_cover import block_coverage_rs  # noqa: E402
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS  # noqa: E402

JOBS = []  # (kind, wall, daemon_elapsed_ms, wire_out, wire_in)


def wrap(mod, name="run_job"):
    orig = getattr(mod, name)

    def timed(job, *a, **kw):
        t0 = time.perf_counter()
        r = orig(job, *a, **kw)
        wall = time.perf_counter() - t0
        JOBS.append((job.get("kind", "semantic"), wall,
                     r.get("elapsed_ms", 0.0) / 1000.0,
                     len(json.dumps(job)), len(json.dumps(r))))
        return r
    setattr(mod, name, timed)


wrap(ae2run_client)
wrap(ae2run_cover)
wrap(ae2run_formed)


def med(xs):
    return round(statistics.median(xs), 3) if xs else None


def main():
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    sample = P.build_sample(3)
    print(f"sample: {len(sample)} records "
          f"({[r['cls'] for r in sample]})", flush=True)
    rows = []
    for rec in sample:
        addr = int(rec["address"], 16)
        per = {"build": [], "sem_wall": [], "cov_wall": []}
        for rep in range(2):
            t0 = time.perf_counter()
            orig, cand, rv, fp = P.build_cand(rec, md)
            per["build"].append(time.perf_counter() - t0)
            fn = gen_band.Func(addr, rec["size"], md)
            JOBS.clear()
            t0 = time.perf_counter()
            v, d = semantic_check_vma_rs(orig, cand, addr, cases=128,
                                         returns_value=rv,
                                         observe_s0=fp)
            per["sem_wall"].append(time.perf_counter() - t0)
            sem_jobs = list(JOBS)
            JOBS.clear()
            t0 = time.perf_counter()
            cov = block_coverage_rs(fn, orig)
            per["cov_wall"].append(time.perf_counter() - t0)
            cov_jobs = list(JOBS)
            if rep == 0:
                per["sem_jobs"] = [(k, round(w, 3), round(e, 3), wo)
                                   for k, w, e, wo, _ in sem_jobs]
                per["cov_jobs"] = [(k, round(w, 3), round(e, 3), wo)
                                   for k, w, e, wo, _ in cov_jobs]
                per["verdict"] = v
                per["cov"] = (len(cov[0]), len(cov[1]), cov[2])
        rows.append((rec["address"], rec["cls"], per))
        print(f"{rec['address']} {rec['cls']}: build={med(per['build'])} "
              f"sem={med(per['sem_wall'])} cov={med(per['cov_wall'])} "
              f"sem_jobs={per['sem_jobs']} cov_jobs={per['cov_jobs']}",
              flush=True)
    print("\nmedians across sample:")
    for k in ("build", "sem_wall", "cov_wall"):
        print(f"  {k}: {med([r[2][k] if False else statistics.median(r[2][k]) for r in rows])} s")
    tot = [statistics.median(r[2]['build']) + statistics.median(r[2]['sem_wall'])
           + statistics.median(r[2]['cov_wall']) for r in rows]
    print(f"  verify-stage total/record: {med(tot)} s")

    # ---- probe stage ----
    print("\nprobe stage (probe_fn_rs, cases=32, ladder_par=4):",
          flush=True)
    import probe_parity as pp
    probe_rows = []
    for fn in pp.build_fns(2)[:6]:
        ts = []
        res = {}
        for rep in range(2):
            t0 = time.perf_counter()
            res, orig_b, store = ae2run_probe.probe_fn_rs(
                fn, 32, ladder_par=4)
            ts.append(time.perf_counter() - t0)
        probe_rows.append((fn["address"], med(ts)))
        print(f"  {fn['address']}: {med(ts)} s tier={res.get('tier')}",
              flush=True)
    print(f"  probe median/record: {med([t for _, t in probe_rows])} s")

    # ---- formed stage ----
    print("\nformed stage (gi_formed, run_case_rs per case):",
          flush=True)
    import ft_formed as ft
    import gi_formed
    calls = {"n": 0, "t": 0.0, "daemon": 0.0, "wire": 0}
    orig_rc = ft.run_case

    def timed_rc(*a, **kw):
        t0 = time.perf_counter()
        before = len(JOBS)
        try:
            return orig_rc(*a, **kw)
        finally:
            calls["n"] += 1
            calls["t"] += time.perf_counter() - t0
            for k, w, e, wo, wi in JOBS[before:]:
                calls["daemon"] += e
                calls["wire"] += wo
    ft.run_case = timed_rc
    gi_formed.ft.run_case = timed_rc
    img = P.IMG
    pay = json.loads((CWORK / "adjudication-gi.json").read_text())
    led = json.loads((DECOMP / "ledger.json").read_text())
    for addr_s in ("0x081cb512", "0x081cba16"):
        e = pay[addr_s]
        JOBS.clear()
        calls.update(n=0, t=0.0, daemon=0.0, wire=0)
        t0 = time.perf_counter()
        res = gi_formed.adjudicate_sized(addr_s, e, img, md,
                                         led[addr_s]["size"])
        dt = time.perf_counter() - t0
        n = max(calls["n"], 1)
        print(f"  {addr_s}: total={dt:.2f}s derive+other="
              f"{dt - calls['t']:.2f}s run_case={calls['t']:.2f}s "
              f"({calls['n']} calls, {calls['t']/n*1000:.1f} ms/call, "
              f"daemon {calls['daemon']/n*1000:.1f} ms/call, "
              f"wire {calls['wire']/n/1024:.0f} KB/call) "
              f"verdict={str(res.get('verdict', res))[:40]}", flush=True)


if __name__ == "__main__":
    main()
