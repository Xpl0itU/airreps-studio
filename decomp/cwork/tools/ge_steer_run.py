#!/usr/bin/env python3
"""ge_steer_run — Task GE steering driver: fq_steer.py
per coverage-partial record against a GE merged probe
file (the gc_steer_run pattern, merged file passed in).

Usage: ge_steer_run.py --merged cwork/results-ge-probe-a-all.json
       --addrs ge-steer-addrs-a.json
       --out cwork/adjudication-ge-steer-a.json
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
    ap.add_argument("--merged", required=True)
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
             str(DECOMP / args.merged),
             "--addr", addr, "--out", args.out],
            cwd=DECOMP, capture_output=True, text=True)
        tail = (r.stdout.strip().splitlines() or [""])[-1]
        print(f"{addr}: rc={r.returncode} {tail[:120]}",
              flush=True)
        if r.returncode != 0:
            print("  stderr:", r.stderr[-300:], flush=True)


if __name__ == "__main__":
    main()
