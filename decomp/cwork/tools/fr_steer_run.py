#!/usr/bin/env python3
"""fr_steer_run — Task FR steering driver: run fq_steer.py per
coverage-partial record, choosing the merged results file that
carries the record's winning candidate (D1 re-probe winners ->
results-fr-d1.json, FP hand records -> results-fr-hand.json,
else results-fr-grand.json). fq_steer checkpoints into its own
out file; this driver appends into one shared steer file per
shard via fq_steer's own --out (it merges existing content).

Usage: fr_steer_run.py --addrs addrs.json --out steer.json
Run with the decomp-tools venv python.
"""
import argparse
import json
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
PY = sys.executable


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--addrs", required=True)
    ap.add_argument("--out", required=True)
    args = ap.parse_args()
    addrs = json.loads(Path(args.addrs).read_text())
    d1 = set(json.loads((DECOMP / "cwork/results-fr-d1.json")
                        .read_text())["functions"])
    hand = set(json.loads((DECOMP / "cwork/results-fr-hand.json")
                          .read_text())["functions"])
    done = set()
    outp = DECOMP / args.out
    if outp.exists():
        done = set(json.loads(outp.read_text())
                   .get("adjudications", {}))
    for addr in addrs:
        if addr in done:
            continue
        if addr in hand:
            merged = "cwork/results-fr-hand.json"
        elif addr in d1:
            merged = "cwork/results-fr-d1.json"
        else:
            merged = "cwork/results-fr-grand.json"
        r = subprocess.run(
            [PY, str(HERE / "fq_steer.py"), "--merged",
             str(DECOMP / merged), "--addr", addr,
             "--out", args.out],
            cwd=DECOMP, capture_output=True, text=True)
        tail = (r.stdout.strip().splitlines() or [""])[-1]
        print(f"{addr}: rc={r.returncode} {tail[:120]}",
              flush=True)
        if r.returncode != 0:
            print("  stderr:", r.stderr[-300:], flush=True)


if __name__ == "__main__":
    main()
