#!/usr/bin/env python3
"""Run fn_diff_test in-process with ae2run_client.run_job wrapped:
records per-job round-trip wall times + dumps job JSONs, and the
spawn (init) time via a wrapped _spawn. Chain code untouched."""
import json, runpy, sys, time
from pathlib import Path

PYWT = Path(__file__).resolve().parents[4]
sys.path.insert(0, str(PYWT / "decomp/tools/gl"))
sys.argv = ["fn_diff_test.py"] + sys.argv[1:]
outdir = Path(sys.argv[sys.argv.index("--p0w2-out") + 1])
del sys.argv[sys.argv.index("--p0w2-out"):sys.argv.index("--p0w2-out") + 2]

import ae2run_client as ac

rec = {"spawn_s": None, "jobs": []}
orig_spawn = ac._spawn
orig_run = ac.run_job


def spawn_wrap():
    t = time.perf_counter()
    p = orig_spawn()
    rec["spawn_s"] = time.perf_counter() - t
    return p


def run_wrap(job):
    t = time.perf_counter()
    r = orig_run(job)
    rec["jobs"].append({"wall": time.perf_counter() - t,
                        "verdict": r.get("verdict")})
    with open(outdir / "jobs.jsonl", "a") as f:
        f.write(json.dumps(job) + "\n")
    return r


ac._spawn = spawn_wrap
ac.run_job = run_wrap
t0 = time.perf_counter()
try:
    runpy.run_path(str(PYWT / "decomp/cwork/tools/fn_diff_test.py"),
                   run_name="__main__")
except SystemExit as e:
    rec["exit"] = e.code
rec["total_wall"] = time.perf_counter() - t0
(outdir / "capture.json").write_text(json.dumps(rec, indent=1))
print(json.dumps({"jobs": len(rec["jobs"]), "spawn_s": rec["spawn_s"],
                  "total_wall": rec["total_wall"]}))
