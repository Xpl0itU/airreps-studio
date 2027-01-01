#!/usr/bin/env python3
"""P2-W5: warm daemon idle exposure. Run the 40-record list through
the warm path (AE2RUN_WARM_IDLE_S=20), sample the warm daemon's RSS
right after the driver exits, again mid-idle, then confirm release
after the idle timeout fires."""
import json, os, subprocess, time
from pathlib import Path

PYWT = Path(__file__).resolve().parents[4]
VENV = Path.home() / "workspace/airreps/decomp-tools/venv/bin/python"
FDT = PYWT / "decomp/cwork/tools/fn_diff_test.py"
GLIST = PYWT / "decomp/cwork/py/p0w2/growth-list.txt"
BIN = Path.home() / "workspace/airreps/py-scratch/ae2run-v2-py-final"
HZ = os.sysconf("SC_CLK_TCK")


def warm_daemon():
    for p in Path("/proc").glob("[0-9]*"):
        try:
            if os.readlink(p / "exe") == str(BIN):
                parts = (p / "stat").read_text().split()
                rss = int((p / "status").read_text().split(
                    "VmRSS:")[1].split()[0])
                return int(p.name), (int(parts[13]) + int(parts[14])) / HZ, rss
        except Exception:
            pass
    return None, 0.0, 0


def main():
    env = dict(os.environ, AE2RUN_BIN=str(BIN), AE2RUN_HOST_OFF="1",
               AE2RUN_WARM="1", AE2RUN_WARM_IDLE_S="20")
    t0 = time.perf_counter()
    p = subprocess.run([str(VENV), str(FDT), "--list", str(GLIST),
                        "--corpora", "a"], capture_output=True, text=True,
                       env=env, cwd=str(PYWT / "decomp"))
    wall = time.perf_counter() - t0
    out = Path(PYWT / "decomp/cwork/py/p2w5/log40-warm-final.txt")
    out.write_text(p.stdout)
    pid, cpu, rss = warm_daemon()
    print(json.dumps({"phase": "after-list", "wall": round(wall, 2),
                      "exit": p.returncode, "daemon": [pid, round(cpu, 2), rss]}),
          flush=True)
    time.sleep(10)
    pid, cpu, rss = warm_daemon()
    print(json.dumps({"phase": "idle+10s", "daemon": [pid, round(cpu, 2), rss]}),
          flush=True)
    time.sleep(25)
    pid, cpu, rss = warm_daemon()
    print(json.dumps({"phase": "idle+35s (timeout 20s)",
                      "daemon": [pid, round(cpu, 2), rss]}), flush=True)


if __name__ == "__main__":
    main()
