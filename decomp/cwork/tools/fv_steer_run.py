#!/usr/bin/env python3
"""Task FV steering driver: fq_steer.py per coverage-partial
record against the merged FV probe file (fs_steer_run pattern).

Usage: fv_steer_run.py --addrs addrs.json --out steer.json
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
             str(DECOMP / "cwork/fv/results-fv-probe.json"),
             "--addr", addr, "--out", args.out],
            cwd=DECOMP, capture_output=True, text=True)
        tail = (r.stdout.strip().splitlines() or [""])[-1]
        print(f"{addr}: rc={r.returncode} {tail[:120]}",
              flush=True)
        if r.returncode != 0:
            print("  stderr:", r.stderr[-300:], flush=True)


if __name__ == "__main__":
    main()
