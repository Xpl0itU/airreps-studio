#!/usr/bin/env python3
"""Peak-then-idle page-return test: replay p0w2's 140 captured
control jobs directly over the daemon protocol, sample RSS,
idle 2 s, sample again, then send 1 repeat job (triggers a
trim when AE2RUN_TRIM_EVERY=1) and sample RSS after + idle."""
import json, os, subprocess, sys, time
from pathlib import Path

PYWT = Path(__file__).resolve().parents[4]
sys.path.insert(0, str(PYWT / "decomp/cwork/tools"))
import cprobe

BIN = sys.argv[1]


def rss(pid):
    return int(Path(f"/proc/{pid}/status").read_text().split("VmRSS:")[1].split()[0])


def main():
    jobs = [json.loads(l) for l in
            (PYWT / "decomp/cwork/py/p0w2/jobs.jsonl").read_text().splitlines()]
    p = subprocess.Popen([BIN], stdin=subprocess.PIPE, stdout=subprocess.PIPE,
                         text=True, env=dict(os.environ))
    p.stdin.write(json.dumps({"init_image_path": str(cprobe.IMAGE)}) + "\n")
    p.stdin.flush()
    p.stdout.readline()
    peak = 0
    for j in jobs:
        p.stdin.write(json.dumps(j) + "\n")
        p.stdin.flush()
        p.stdout.readline()
        peak = max(peak, rss(p.pid))
    after_jobs = rss(p.pid)
    time.sleep(2)
    after_idle = rss(p.pid)
    # one repeat job: with TRIM_EVERY=1 this job's boundary trims
    p.stdin.write(json.dumps(jobs[0]) + "\n")
    p.stdin.flush()
    p.stdout.readline()
    after_trigger = rss(p.pid)
    time.sleep(2)
    after_trigger_idle = rss(p.pid)
    p.kill()
    print(json.dumps({"peak_kb": peak, "after_jobs_kb": after_jobs,
                      "after_idle_kb": after_idle,
                      "after_trigger_kb": after_trigger,
                      "after_trigger_idle_kb": after_trigger_idle,
                      "trim_env": os.environ.get("AE2RUN_TRIM_EVERY", "0"),
                      "win_env": os.environ.get("AE2RUN_WINCACHE_MIB", "def")}))


if __name__ == "__main__":
    main()
