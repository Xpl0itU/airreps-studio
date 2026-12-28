#!/usr/bin/env python3
"""gc_steer_run — Task GC steering driver: run fq_steer.py
per coverage-partial record against the merged GC probe
file. fq_steer checkpoints into its own out file; this
driver appends into one shared steer file via fq_steer's
own --out (it merges existing content). The fs_steer_run
pattern, parameterized on the GC merged file.

Usage: gc_steer_run.py --addrs gc-steer-addrs.json
       --out cwork/adjudication-gc-steer.json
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
             str(DECOMP / "cwork/results-gc-probe-all.json"),
             "--addr", addr, "--out", args.out],
            cwd=DECOMP, capture_output=True, text=True)
        tail = (r.stdout.strip().splitlines() or [""])[-1]
        print(f"{addr}: rc={r.returncode} {tail[:120]}",
              flush=True)
        if r.returncode != 0:
            print("  stderr:", r.stderr[-300:], flush=True)


if __name__ == "__main__":
    main()
