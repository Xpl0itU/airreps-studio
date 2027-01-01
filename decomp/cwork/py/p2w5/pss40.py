#!/usr/bin/env python3
"""P2-W5: session40 with PSS sampling (smaps_rollup at 5 ms poll;
reports PSS at the RSS ceiling plateau)."""
import json, os, subprocess, sys, time
from pathlib import Path

PYWT = Path(__file__).resolve().parents[4]
VENV = Path.home() / "workspace/airreps/decomp-tools/venv/bin/python"
CAP = PYWT / "decomp/cwork/py/p0w2/capture.py"
GLIST = PYWT / "decomp/cwork/py/p0w2/growth-list.txt"
HZ = os.sysconf("SC_CLK_TCK")


def poll(driver_pid):
    peak = cpu = pss_at_peak = 0.0
    for p in Path("/proc").glob("[0-9]*"):
        try:
            parts = (p / "stat").read_text().split()
            if int(parts[3]) != driver_pid:
                continue
            if "ae2run" not in os.readlink(p / "exe"):
                continue
            rss = int((p / "status").read_text().split("VmRSS:")[1].split()[0])
            if rss >= peak:
                peak = rss
                try:
                    pss_at_peak = int((p / "smaps_rollup").read_text()
                                      .split("Pss:")[1].split()[0])
                except Exception:
                    pass
            cpu = max(cpu, (int(parts[13]) + int(parts[14])) / HZ)
        except Exception:
            pass
    return peak, cpu, pss_at_peak


def main():
    outdir = Path(sys.argv[1]).resolve()
    outdir.mkdir(parents=True, exist_ok=True)
    env = dict(os.environ)
    t0 = time.perf_counter()
    p = subprocess.Popen([str(VENV), str(CAP), "--list", str(GLIST),
                          "--corpora", "a", "--p0w2-out", str(outdir)],
                         stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                         text=True, env=env, cwd=str(PYWT / "decomp"))
    peak = cpu = pss = 0.0
    while p.poll() is None:
        pk, dc, ps = poll(p.pid)
        peak, cpu = max(peak, pk), max(cpu, dc)
        if pk >= peak - 1 and ps:
            pss = ps
        time.sleep(0.005)
    p.stdout.read()
    print(json.dumps({"wall_s": round(time.perf_counter() - t0, 2),
                      "daemon_cpu_s": round(cpu, 2),
                      "daemon_peak_rss_kb": int(peak),
                      "daemon_pss_at_peak_kb": int(pss),
                      "exit": p.returncode}))


if __name__ == "__main__":
    main()
