#!/usr/bin/env python3
"""P0-W2 black-box timing harness (no source changes to the chain).

Modes:
  run    : spawn fn_diff_test.py as a subprocess, time wall +
           driver rusage (wait4), poll /proc for the ae2run daemon
           child (first-seen, utime+stime, peak RSS).
  phases : drive the daemon protocol directly: spawn->init-reply
           time, then replay a captured job cold, then warm repeats.
"""
import json, os, resource, subprocess, sys, time
from pathlib import Path

PYWT = Path(__file__).resolve().parents[4]
VENV = Path.home() / "workspace/airreps/decomp-tools/venv/bin/python"
FDT = PYWT / "decomp/cwork/tools/fn_diff_test.py"
HZ = os.sysconf("SC_CLK_TCK")


def proc_stat(pid):
    try:
        parts = Path(f"/proc/{pid}/stat").read_text().split()
        rss = int(Path(f"/proc/{pid}/status").read_text().split(
            "VmRSS:")[1].split()[0])
        return (int(parts[13]) + int(parts[14])) / HZ, rss
    except Exception:
        return None


def find_daemon(driver_pid, binpath):
    out = []
    for p in Path("/proc").glob("[0-9]*"):
        try:
            if int((p / "stat").read_text().split()[3]) == driver_pid:
                exe = os.readlink(p / "exe")
                if "ae2run" in exe:
                    out.append(int(p.name))
        except Exception:
            pass
    return out


def run_once(binpath, fdt_args, cwd):
    env = dict(os.environ, AE2RUN_BIN=str(binpath), AE2RUN_HOST_OFF="1")
    t0 = time.perf_counter()
    ru0 = resource.getrusage(resource.RUSAGE_CHILDREN)
    p = subprocess.Popen([str(VENV), str(FDT), *fdt_args],
                         stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                         text=True, env=env, cwd=str(cwd))
    daemon_first = None
    daemon_cpu = 0.0
    daemon_peak = 0
    while p.poll() is None:
        for dpid in find_daemon(p.pid, binpath):
            if daemon_first is None:
                daemon_first = time.perf_counter() - t0
            s = proc_stat(dpid)
            if s:
                daemon_cpu = max(daemon_cpu, s[0])
                daemon_peak = max(daemon_peak, s[1])
        time.sleep(0.005)
    out = p.stdout.read()
    wall = time.perf_counter() - t0
    ru1 = resource.getrusage(resource.RUSAGE_CHILDREN)
    return {
        "wall": wall,
        "driver_user": ru1.ru_utime - ru0.ru_utime,
        "driver_sys": ru1.ru_stime - ru0.ru_stime,
        "daemon_cpu_total": daemon_cpu,
        "daemon_peak_rss_kb": daemon_peak,
        "daemon_first_seen_s": daemon_first,
        "exit": p.returncode,
        "tail": out.strip().splitlines()[-1] if out.strip() else "",
    }


def mode_run(argv):
    binpath, label, reps = argv[0], argv[1], int(argv[2])
    fdt_args = argv[3:]
    rows = []
    for i in range(reps):
        r = run_once(binpath, fdt_args, PYWT / "decomp")
        r["label"] = label
        rows.append(r)
        print(json.dumps(r), flush=True)
    return rows


def mode_phases(argv):
    binpath, jobfile = argv[0], Path(argv[1])
    sys.path.insert(0, str(PYWT / "decomp/tools/gl"))
    sys.path.insert(0, str(PYWT / "decomp/cwork/tools"))
    import cprobe
    job = json.loads(jobfile.read_text().splitlines()[0])
    res = {}
    t0 = time.perf_counter()
    p = subprocess.Popen([binpath], stdin=subprocess.PIPE,
                         stdout=subprocess.PIPE, text=True)
    res["spawn_to_proc_s"] = time.perf_counter() - t0
    t1 = time.perf_counter()
    p.stdin.write(json.dumps({"init_image_path": str(cprobe.IMAGE)}) + "\n")
    p.stdin.flush()
    line = p.stdout.readline()
    res["init_reply_s"] = time.perf_counter() - t1
    res["init_reply"] = line.strip()[:120]
    times = []
    for i in range(6):
        t = time.perf_counter()
        p.stdin.write(json.dumps(job) + "\n")
        p.stdin.flush()
        r = p.stdout.readline()
        times.append(time.perf_counter() - t)
        res.setdefault("daemon_elapsed_ms", []).append(json.loads(r).get("elapsed_ms"))
        if i == 0:
            res["reply0"] = json.loads(r)
    res["job_times_s"] = times
    res["cold_job_s"] = times[0]
    res["warm_median_s"] = sorted(times[1:])[len(times[1:]) // 2]
    s = proc_stat(p.pid)
    res["daemon_cpu_at_end"] = s[0] if s else None
    p.kill()
    print(json.dumps(res, indent=1))
    return res


if __name__ == "__main__":
    mode = sys.argv[1]
    if mode == "run":
        mode_run(sys.argv[2:])
    elif mode == "phases":
        mode_phases(sys.argv[2:])
