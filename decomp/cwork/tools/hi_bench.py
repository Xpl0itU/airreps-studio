#!/usr/bin/env python3
"""hi_bench — Task HI composition + pool benchmarks.

Runs pool_run configurations over identical record sets and
reports wall totals + per-record medians (from the drivers'
own per-record checkpoint files where available; totals are
the paired claim). Also samples ae2run daemon RSS during
each config. Usage: hi_bench.py [probe|verify|formed|all]
"""
import json
import os
import subprocess
import sys
import threading
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
PY = sys.executable
OUT = Path("/tmp/hi")
OUT.mkdir(exist_ok=True)

RSS = {"peak_mb": 0, "peak_n": 0, "stop": False}


def rss_poller():
    while not RSS["stop"]:
        tot, n = 0, 0
        for p in Path("/proc").glob("[0-9]*/status"):
            try:
                name = (p.parent / "comm").read_text().strip()
                if name != "ae2run":
                    continue
                for line in p.read_text().splitlines():
                    if line.startswith("VmRSS:"):
                        tot += int(line.split()[1])
                        n += 1
            except Exception:
                pass
        RSS["peak_mb"] = max(RSS["peak_mb"], tot / 1024)
        RSS["peak_n"] = max(RSS["peak_n"], n)
        time.sleep(0.5)


def run_cfg(tag, argv, env_extra):
    env = dict(os.environ)
    env.update(env_extra)
    RSS["peak_mb"] = 0
    RSS["peak_n"] = 0
    RSS["stop"] = False
    th = threading.Thread(target=rss_poller, daemon=True)
    th.start()
    t0 = time.time()
    rc = subprocess.run(argv, env=env,
                        stdout=open(OUT / f"{tag}.log", "wb"),
                        stderr=subprocess.STDOUT).returncode
    wall = time.time() - t0
    RSS["stop"] = True
    th.join(timeout=2)
    print(f"{tag}: rc={rc} wall={wall:.1f}s "
          f"daemonRSSpeak={RSS['peak_mb']:.0f}MB "
          f"daemons={RSS['peak_n']}", flush=True)
    return wall


def pool(driver, lanes, out, extra, env_extra=None):
    argv = [PY, str(HERE / "pool_run.py"), "--driver", driver,
            "--lanes", str(lanes), "--"] + extra
    return run_cfg(out.replace("/", "_"), argv, env_extra or {})


def probe():
    base = ["--population", "cwork/population-fp-band1.json",
            "--cand-root", "cwork/.hi-cand", "--limit", "100"]
    cfgs = [
        ("probe-L1-P4", 1, "cwork/.hi-b-probe-L1.json",
         {"AE2RUN_PROBE_PAR": "4"}),
        ("probe-L2-P2", 2, "cwork/.hi-b-probe-L2P2.json",
         {"AE2RUN_PROBE_PAR": "2"}),
        ("probe-L2-P4", 2, "cwork/.hi-b-probe-L2P4.json",
         {"AE2RUN_PROBE_PAR": "4"}),
        ("probe-L4-P1", 4, "cwork/.hi-b-probe-L4P1.json",
         {"AE2RUN_PROBE_PAR": "1"}),
    ]
    walls = {}
    for tag, lanes, out, env in cfgs:
        walls[tag] = pool("fp_probe", lanes, out,
                          base + ["--out", out], env)
    ref = json.load(open(DECOMP / "cwork/.hi-b-probe-L1.json"))
    for tag, _, out, _ in cfgs[1:]:
        got = json.load(open(DECOMP / out))
        print(f"parity {tag} vs serial: {got == ref}", flush=True)
    return walls


def verify():
    merged = "cwork/.hi-b-probe-L1.json"
    cfgs = [
        ("verify-L1", 1, "cwork/.hi-b-verify-L1.json", {}),
        ("verify-L2", 2, "cwork/.hi-b-verify-L2.json", {}),
        ("verify-L2-J1", 2, "cwork/.hi-b-verify-L2J1.json",
         {"AE2RUN_JOBS_PAR": "1"}),
        ("verify-L4-J1", 4, "cwork/.hi-b-verify-L4J1.json",
         {"AE2RUN_JOBS_PAR": "1"}),
    ]
    walls = {}
    for tag, lanes, out, env in cfgs:
        walls[tag] = pool("verify_band", lanes, out,
                          ["--merged", merged, "--out", out], env)
    ref = json.load(open(DECOMP / "cwork/.hi-b-verify-L1.json"))
    for tag, _, out, _ in cfgs[1:]:
        got = json.load(open(DECOMP / out))
        print(f"parity {tag} vs serial: {got == ref}", flush=True)
    return walls


def formed():
    pop = json.loads((DECOMP / "cwork" /
                      "population-fs-band4-formed.json")
                     .read_text())["functions"]
    addrs = ",".join(f["address"] for f in pop[:24])
    cfgs = [
        ("formed-L1", 1, ".hi-b-formed-L1.json", {}),
        ("formed-L2", 2, ".hi-b-formed-L2.json", {}),
        ("formed-L4", 4, ".hi-b-formed-L4.json", {}),
    ]
    walls = {}
    for tag, lanes, out, env in cfgs:
        walls[tag] = pool("ft_formed", lanes, out,
                          ["--addrs", addrs, "--out", out], env)
    ref = json.load(open(DECOMP / "cwork/.hi-b-formed-L1.json"))
    for tag, _, out, _ in cfgs[1:]:
        got = json.load(open(DECOMP / "cwork" / out))
        same = got == ref
        if not same:
            diff = [a for a in ref if ref[a] != got.get(a)]
            print(f"parity {tag}: DIFFERS on {diff}", flush=True)
        else:
            print(f"parity {tag} vs serial: True", flush=True)
    return walls


if __name__ == "__main__":
    which = sys.argv[1] if len(sys.argv) > 1 else "all"
    if which in ("probe", "all"):
        print(probe(), flush=True)
    if which in ("verify", "all"):
        print(verify(), flush=True)
    if which in ("formed", "all"):
        print(formed(), flush=True)
