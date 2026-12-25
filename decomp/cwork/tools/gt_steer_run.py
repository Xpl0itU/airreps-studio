#!/usr/bin/env python3
"""gt_steer_run — Task GT steering driver: run fq_steer.py
per coverage-partial record against the merged GT probe
file. fq_steer checkpoints into its own out file; this
driver appends into one shared steer file via fq_steer's
own --out (it merges existing content). The gc_steer_run
pattern, parameterized on the GT merged file.

Usage: gt_steer_run.py --addrs gt-steer-addrs.json
       --out cwork/adjudication-gt-steer.json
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
    addrs = json.loads((DECOMP / args.addrs).read_text())
    done = set()
    outp = DECOMP / args.out
    if outp.exists():
        done = set(json.loads(outp.read_text())
                   .get("adjudications", {}))
    for addr in addrs:
        if addr in done:
            continue
        r = subprocess.run(
            [PY, str(HERE / "fq_steer.py"), "--merged",
             str(DECOMP / "cwork/results-gt-probe.json"),
             "--addr", addr, "--out", args.out],
            cwd=DECOMP, capture_output=True, text=True)
        tail = (r.stdout.strip().splitlines() or [""])[-1]
        print(f"{addr}: rc={r.returncode} {tail[:120]}",
              flush=True)
        if r.returncode != 0:
            print("  stderr:", r.stderr[-300:], flush=True)


if __name__ == "__main__":
    main()
