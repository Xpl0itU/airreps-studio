#!/usr/bin/env python3
"""P1-W4 bench: sequential control invocations, fresh vs warm.

Usage: bench.py <fresh|warm> <reps> [extra fn_diff_test args...]
Prints one JSON per rep: wall, driver user/sys (RUSAGE_CHILDREN
delta), verdict tail, exit. In warm mode also prints the warm
daemon's /proc CPU delta + RSS at start/end (daemon pid found by
scanning /proc for the PX binary not parented by this bench).
"""
import json, os, resource, subprocess, sys, time
from pathlib import Path

PYWT = Path(__file__).resolve().parents[4]
VENV = Path.home() / "workspace/airreps/decomp-tools/venv/bin/python"
FDT = PYWT / "decomp/cwork/tools/fn_diff_test.py"
PX = Path.home() / "workspace/airreps/py-scratch/ae2run-v2-py-final"
HZ = os.sysconf("SC_CLK_TCK")


def daemon_stat():
    for p in Path("/proc").glob("[0-9]*"):
        try:
            if os.readlink(p / "exe") == str(PX):
                parts = (p / "stat").read_text().split()
                rss = int((p / "status").read_text().split(
                    "VmRSS:")[1].split()[0])
                return int(p.name), (int(parts[13]) + int(parts[14])) / HZ, rss
        except Exception:
            pass
    return None, 0.0, 0


def main():
    mode, reps = sys.argv[1], int(sys.argv[2])
    args = sys.argv[3:] or ["0x0834615c", "--corpora", "a"]
    env = dict(os.environ, AE2RUN_BIN=str(PX), AE2RUN_HOST_OFF="1")
    if mode == "warm":
        env["AE2RUN_WARM"] = "1"
    pid0, cpu0, rss0 = daemon_stat()
    print(json.dumps({"mode": mode, "daemon_start": [pid0, cpu0, rss0]}))
    for i in range(reps):
        t0 = time.perf_counter()
        ru0 = resource.getrusage(resource.RUSAGE_CHILDREN)
        p = subprocess.run([str(VENV), str(FDT), *args],
                           capture_output=True, text=True, env=env,
                           cwd=str(PYWT / "decomp"))
        wall = time.perf_counter() - t0
        ru1 = resource.getrusage(resource.RUSAGE_CHILDREN)
        pid1, cpu1, rss1 = daemon_stat()
        tail = p.stdout.strip().splitlines()[-1] if p.stdout.strip() else ""
        print(json.dumps({
            "rep": i, "wall": round(wall, 3),
            "driver_user": round(ru1.ru_utime - ru0.ru_utime, 3),
            "driver_sys": round(ru1.ru_stime - ru0.ru_stime, 3),
            "exit": p.returncode, "tail": tail,
            "warm_daemon": [pid1, round(cpu1, 2), rss1],
            "stderr_tail": p.stderr.strip().splitlines()[-1][:160]
            if p.stderr.strip() else "",
        }), flush=True)


if __name__ == "__main__":
    main()
