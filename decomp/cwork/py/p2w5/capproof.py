#!/usr/bin/env python3
"""P2-W5 cap proof, PX method: launch 2N concurrent control drivers
through the production client path (default cap), sample live
daemons + summed RSS (daemons + drivers), kill -9 a slot-holding
driver mid-run, confirm a queued driver proceeds unaided."""
import json, os, signal, subprocess, sys, time
from pathlib import Path

PYWT = Path(__file__).resolve().parents[4]
VENV = Path.home() / "workspace/airreps/decomp-tools/venv/bin/python"
FDT = PYWT / "decomp/cwork/tools/fn_diff_test.py"
BIN = Path.home() / "workspace/airreps/py-scratch/ae2run-v2-py-final"
OUT = PYWT / "decomp/cwork/py/p2w5"
N_DRIVERS = 4


def snap(driver_pids):
    daemons = 0
    total = 0
    for p in Path("/proc").glob("[0-9]*"):
        try:
            pid = int(p.name)
            st = (p / "status").read_text()
            rss = int(st.split("VmRSS:")[1].split()[0])
            if pid in driver_pids:
                total += rss
                continue
            if os.readlink(p / "exe") == str(BIN):
                daemons += 1
                total += rss
        except Exception:
            pass
    return daemons, total


def main():
    env = dict(os.environ, AE2RUN_BIN=str(BIN), AE2RUN_HOST_OFF="1")
    env.pop("AE2RUN_MAX_DAEMONS", None)  # production default rules
    procs = []
    for i in range(N_DRIVERS):
        f = open(OUT / f"cap-driver-{i}.txt", "w")
        p = subprocess.Popen([str(VENV), str(FDT), "0x0834615c",
                              "--corpora", "a"], stdout=f,
                             stderr=subprocess.STDOUT, env=env,
                             cwd=str(PYWT / "decomp"))
        procs.append((i, p, f))
    pids = {p.pid for _, p, _ in procs}
    max_daemons = max_sum = 0
    killed = None
    t0 = time.time()
    while time.time() - t0 < 600:
        d, s = snap(pids)
        max_daemons = max(max_daemons, d)
        max_sum = max(max_sum, s)
        if killed is None and d >= 2:
            # kill -9 the first still-running driver (slot holder)
            for i, p, _ in procs:
                if p.poll() is None:
                    os.kill(p.pid, signal.SIGKILL)
                    killed = i
                    break
        if all(p.poll() is not None for _, p, _ in procs):
            break
        time.sleep(0.2)
    results = {}
    for i, p, f in procs:
        f.close()
        txt = (OUT / f"cap-driver-{i}.txt").read_text()
        results[i] = {"exit": p.returncode,
                      "verdict": "IDENTICAL [a:35]" in txt}
    print(json.dumps({"max_live_daemons": max_daemons,
                      "max_summed_rss_kb": max_sum,
                      "killed_driver": killed,
                      "drivers": results}, indent=1))


if __name__ == "__main__":
    main()
