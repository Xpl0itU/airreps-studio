#!/usr/bin/env python3
"""cq_driver — run the Task CQ recovery worker (cp_recovery.py
with the stk seed family + channel-sharing propagation) over a
list of functions, merging verdicts into an output JSON after
every function so an interrupted run loses nothing.

Like cp_driver, but passes the CQ search caps through and takes
an explicit address list (sharding = run several drivers on
disjoint lists). Functions already present with a verdict in
the output file are skipped, so a restart resumes."""
import json
import os
import subprocess
import sys
from pathlib import Path

D = Path("/home/hatch/workspace/airreps/work/decomp")
PY = "/home/hatch/workspace/airreps/decomp-tools/venv/bin/python"
# The worker's search order depends on set iteration over
# abstract values, which Python hash randomisation shuffles
# per process; pin the seed so CQ runs are reproducible
# (Task CQ finding, 0x08274a30 re-tests).
ENV = dict(os.environ, PYTHONHASHSEED="0")


def main():
    merged, baseline, addrs_file, out_file = sys.argv[1:5]
    caps = sys.argv[5:]  # e.g. --paths 6 --pathlen 30 ...
    addrs = json.loads(Path(addrs_file).read_text())
    out = {}
    if Path(out_file).exists():
        out = json.loads(Path(out_file).read_text())
    for a in addrs:
        if a in out and "verdict" in out[a]:
            continue
        try:
            r = subprocess.run(
                [PY, "cwork/tools/cp_recovery.py", a,
                 "--merged", merged,
                 "--baseline-uncovered", baseline, *caps],
                cwd=D, capture_output=True, text=True,
                timeout=3600, env=ENV)
            line = (r.stdout or "").strip().splitlines()
            if line:
                rec = json.loads(line[-1])
                out[a] = rec
                print(a, rec["verdict"],
                      "unc:", len(rec["uncovered_after"]),
                      "runs:", rec["coverage_runs"],
                      "cq:", rec.get("cq_stats"), flush=True)
            else:
                out[a] = {"address": a, "verdict": "worker error",
                          "stderr": (r.stderr or "")[-800:]}
                print(a, "WORKER ERROR", (r.stderr or "")[-300:],
                      flush=True)
        except subprocess.TimeoutExpired:
            out[a] = {"address": a, "verdict": "worker timeout"}
            print(a, "TIMEOUT", flush=True)
        Path(out_file).write_text(json.dumps(out, indent=1))
    print("done", len(out))


if __name__ == "__main__":
    main()
