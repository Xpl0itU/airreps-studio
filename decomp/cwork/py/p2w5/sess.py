#!/usr/bin/env python3
"""PY W3 session40 runner: capture.py as subprocess (per-job walls)
+ /proc poll of the ae2run daemon child for peak RSS."""
import json, os, subprocess, sys, time
from pathlib import Path

PYWT = Path(__file__).resolve().parents[4]
VENV = Path.home() / "workspace/airreps/decomp-tools/venv/bin/python"
CAP = PYWT / "decomp/cwork/py/p0w2/capture.py"
GLIST = PYWT / "decomp/cwork/py/p0w2/growth-list.txt"
HZ = os.sysconf("SC_CLK_TCK")


def daemon_peak(driver_pid):
    peak = 0
    cpu = 0.0
    for p in Path("/proc").glob("[0-9]*"):
        try:
            parts = (p / "stat").read_text().split()
            if int(parts[3]) != driver_pid:
                continue
            if "ae2run" not in os.readlink(p / "exe"):
                continue
            rss = int((p / "status").read_text().split("VmRSS:")[1].split()[0])
            peak = max(peak, rss)
            cpu = max(cpu, (int(parts[13]) + int(parts[14])) / HZ)
        except Exception:
            pass
    return peak, cpu


def main():
    label, outdir = sys.argv[1], Path(sys.argv[2]).resolve()
    outdir.mkdir(parents=True, exist_ok=True)
    env = dict(os.environ)
    t0 = time.perf_counter()
    p = subprocess.Popen(
        [str(VENV), str(CAP), "--list", str(GLIST), "--corpora", "a",
         "--p0w2-out", str(outdir)],
        stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True,
        env=env, cwd=str(PYWT / "decomp"))
    peak = 0
    dcpu = 0.0
    while p.poll() is None:
        pk, dc = daemon_peak(p.pid)
        peak = max(peak, pk)
        dcpu = max(dcpu, dc)
        time.sleep(0.005)
    out = p.stdout.read()
    wall = time.perf_counter() - t0
    cap = json.loads((outdir / "capture.json").read_text())
    walls = sorted(j["wall"] for j in cap["jobs"])
    res = {
        "label": label, "wall_s": round(wall, 2),
        "jobs": len(walls),
        "job_sum_s": round(sum(walls), 2),
        "job_median_ms": round(walls[len(walls) // 2] * 1000, 2),
        "daemon_peak_rss_kb": peak,
        "daemon_cpu_s": round(dcpu, 2),
        "exit": p.returncode,
        "capture_total_wall": round(cap["total_wall"], 2),
        "env": {k: v for k, v in env.items() if k.startswith("AE2RUN_")},
        "tail": out.strip().splitlines()[-2:] if out.strip() else [],
    }
    print(json.dumps(res), flush=True)
    (outdir / "sess.json").write_text(json.dumps(res, indent=1)); (outdir / "raw.txt").write_text(out)


if __name__ == "__main__":
    main()
