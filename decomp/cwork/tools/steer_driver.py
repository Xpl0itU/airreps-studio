#!/usr/bin/env python3
"""steer_driver — Task CA orchestration for steer_recovery.py.

Runs each target function in its own subprocess (a native crash in
one function can never take the batch down), merging results into
the output JSON after every function. Usage:
  steer_driver.py <list.json> <out.json> [timeout_s]
Run from the decomp/ directory with the venv python.
"""
import json
import subprocess
import sys
from pathlib import Path

D = Path("/home/hatch/workspace/airreps/work/decomp")
PY = "/home/hatch/workspace/airreps/decomp-tools/venv/bin/python"


def main():
    lst = json.loads((D / sys.argv[1]).read_text())
    out_path = D / sys.argv[2]
    timeout = int(sys.argv[3]) if len(sys.argv) > 3 else 1200
    baseline = sys.argv[4] if len(sys.argv) > 4 else \
        "cwork/baseline-uncovered-ca.json"
    merged = sys.argv[5] if len(sys.argv) > 5 else \
        "cwork/results-band2.json"
    res = json.loads(out_path.read_text()) if out_path.exists() else {}
    for a in lst:
        if a in res and "verdict" in res[a]:
            continue
        try:
            r = subprocess.run(
                [PY, str(D / "cwork/tools/steer_recovery.py"), a,
                 "--baseline-uncovered", str(D / baseline),
                 "--merged", merged],
                capture_output=True, text=True, timeout=timeout,
                cwd=str(D))
            if r.returncode == 0:
                res[a] = json.loads(r.stdout.strip().splitlines()[-1])
            else:
                res[a] = {"address": a,
                          "error": f"exit {r.returncode}: "
                                   f"{r.stderr[-400:]}"}
        except subprocess.TimeoutExpired:
            res[a] = {"address": a, "error": f"timeout {timeout}s"}
        out_path.write_text(json.dumps(res, indent=1))
        v = res[a].get("verdict", res[a].get("error", "?"))
        print(a, v, flush=True)
    print("steer driver done")


if __name__ == "__main__":
    main()
