#!/usr/bin/env python3
"""Task HG item 2: re-adjudicate population-hg.json with
HE's corrected callees declaration. Every record runs
under the formed-chain configuration of the tranche that
produced its prior (the shared post-GI flag set from
gx_run/gu_run; gw adds M1, hb adds HA_EXT + the per-record
ha_produce entry table) so the callees declaration is the
only changed variable.

Each record is adjudicated in a subprocess (hg_one.py)
with a hard wall-clock budget enforced from outside:
in-process signal budgets fail here — the formed chain
is exception-tolerant per case (it swallows timer
exceptions and keeps steering) and ae2run_client retries
a dropped daemon once. First specimen of the pathological
class: 0x0826f72c, >700 s without a verdict, CPU-bound in
the steering loop. A timeout is recorded as such — the
standing verdict is NOT re-classed on a non-result.

Resumable: results append to hg-sweep-results.json keyed
by address; records already present are skipped. The
population file is ordered critical-first (current C
forms, then coverage-partial, then stays).
Usage: hg_sweep.py [workers]
"""
import json
import os
import signal
import subprocess
import sys
import time
from multiprocessing import Pool
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parents[1]
CWORK = DECOMP / "cwork"
sys.path.insert(0, str(HERE))

OUT = CWORK / "hg-sweep-results.json"
RECORD_BUDGET_S = 300


def one(task):
    addr, prior, cfg, size = task
    p = subprocess.Popen(
        [sys.executable, str(HERE / "hg_one.py"), addr,
         json.dumps(prior), cfg, str(size)],
        stdout=subprocess.PIPE, stderr=subprocess.PIPE,
        text=True, start_new_session=True)
    try:
        out, err = p.communicate(timeout=RECORD_BUDGET_S)
    except subprocess.TimeoutExpired:
        os.killpg(p.pid, signal.SIGKILL)
        p.wait()
        return addr, {"verdict": "timeout",
                      "budget_s": RECORD_BUDGET_S}
    if p.returncode != 0:
        return addr, {"error":
                      (err or "").strip().splitlines()[-1]
                      if (err or "").strip() else
                      f"exit {p.returncode}"}
    try:
        return addr, json.loads(out.strip().splitlines()[-1])
    except Exception as e:
        return addr, {"error": f"bad child output: {e}"}


def main():
    workers = int(sys.argv[1]) if len(sys.argv) > 1 else 3
    pop = json.loads((CWORK / "population-hg.json").read_text())
    done = {}
    if OUT.exists():
        done = json.loads(OUT.read_text())
    tasks = [(r["address"], r["prior"], r["config"], r["size"])
             for r in pop["functions"]
             if r["address"] not in done]
    print(f"sweep: {len(tasks)} to run, {len(done)} done",
          flush=True)
    t0 = time.time()
    n = 0
    with Pool(workers) as pool:
        for addr, res in pool.imap_unordered(one, tasks,
                                             chunksize=2):
            done[addr] = res
            n += 1
            if n % 10 == 0:
                OUT.write_text(json.dumps(done, indent=1))
                print(f"{n}/{len(tasks)} "
                      f"({(time.time()-t0)/n:.1f}s/rec)",
                      flush=True)
    OUT.write_text(json.dumps(done, indent=1))
    print(f"sweep done: {n} records in {time.time()-t0:.0f}s",
          flush=True)


if __name__ == "__main__":
    main()
