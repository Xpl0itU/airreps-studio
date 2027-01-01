#!/usr/bin/env python3
"""P2-W5: fresh-daemon CPU per single control invocation.
/proc poll (5 ms) of ae2run children of the driver, W2/W3 method."""
import json, os, subprocess, sys, time
from pathlib import Path

PYWT = Path(__file__).resolve().parents[4]
VENV = Path.home() / "workspace/airreps/decomp-tools/venv/bin/python"
FDT = PYWT / "decomp/cwork/tools/fn_diff_test.py"
BIN = Path.home() / "workspace/airreps/py-scratch/ae2run-v2-py-final"
HZ = os.sysconf("SC_CLK_TCK")


def poll(driver_pid):
    peak = cpu = 0.0
    pss = 0
    for p in Path("/proc").glob("[0-9]*"):
        try:
            parts = (p / "stat").read_text().split()
            if int(parts[3]) != driver_pid:
                continue
            if "ae2run" not in os.readlink(p / "exe"):
                continue
            st = (p / "status").read_text()
            rss = int(st.split("VmRSS:")[1].split()[0])
            peak = max(peak, rss)
            cpu = max(cpu, (int(parts[13]) + int(parts[14])) / HZ)
            try:
                sm = (p / "smaps_rollup").read_text()
                pss = max(pss, int(sm.split("Pss:")[1].split()[0]))
            except Exception:
                pass
        except Exception:
            pass
    return peak, cpu, pss


def main():
    reps = int(sys.argv[1]) if len(sys.argv) > 1 else 3
    env = dict(os.environ, AE2RUN_BIN=str(BIN), AE2RUN_HOST_OFF="1")
    for i in range(reps):
        t0 = time.perf_counter()
        p = subprocess.Popen([str(VENV), str(FDT), "0x0834615c",
                              "--corpora", "a"],
                             stdout=subprocess.PIPE, stderr=subprocess.PIPE,
                             text=True, env=env, cwd=str(PYWT / "decomp"))
        peak = cpu = pss = 0.0
        while p.poll() is None:
            pk, dc, ps = poll(p.pid)
            peak, cpu, pss = max(peak, pk), max(cpu, dc), max(pss, ps)
            time.sleep(0.005)
        out, _ = p.communicate()
        print(json.dumps({
            "rep": i, "wall": round(time.perf_counter() - t0, 2),
            "daemon_cpu_s": round(cpu, 2), "daemon_peak_rss_kb": int(peak),
            "daemon_peak_pss_kb": int(pss), "exit": p.returncode,
            "tail": out.strip().splitlines()[-1] if out.strip() else "",
        }), flush=True)


if __name__ == "__main__":
    main()
