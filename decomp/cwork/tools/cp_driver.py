#!/usr/bin/env python3
"""cp_driver — Task CP orchestration for cp_recovery.py.

Runs each target function in its own subprocess (a native crash
in one function can never take the batch down), merging results
into the output JSON after every function. Usage:
  cp_driver.py <list.json> <out.json> <merged.json>
               <baseline.json> [timeout_s]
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
    merged = sys.argv[3]
    baseline = sys.argv[4]
    timeout = int(sys.argv[5]) if len(sys.argv) > 5 else 2400
    res = json.loads(out_path.read_text()) if out_path.exists() \
        else {}
    for a in lst:
        if a in res and "verdict" in res[a]:
            continue
        try:
            r = subprocess.run(
                [PY, str(D / "cwork/tools/cp_recovery.py"), a,
                 "--merged", merged,
                 "--baseline-uncovered", baseline],
                capture_output=True, text=True, timeout=timeout,
                cwd=str(D))
            if r.returncode == 0:
                res[a] = json.loads(r.stdout.strip()
                                    .splitlines()[-1])
            else:
                res[a] = {"address": a,
                          "error": f"exit {r.returncode}: "
                                   f"{r.stderr[-600:]}"}
        except subprocess.TimeoutExpired:
            res[a] = {"address": a, "error": f"timeout {timeout}s"}
        out_path.write_text(json.dumps(res, indent=1))
        v = res[a].get("verdict", res[a].get("error", "?"))
        print(a, v, flush=True)
    print("cp driver done")


if __name__ == "__main__":
    main()
