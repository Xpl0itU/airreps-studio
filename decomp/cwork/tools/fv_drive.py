#!/usr/bin/env python3
"""Task FV probe driver: fv_probe.py per record as a subprocess
with a timeout (fs_probe_each pattern — one cap-bound record
must not hold a shard), 2-way parallel (the box is shared with
Task FT), checkpointed per record into cwork/fv/probe-res/.
Timed-out records retry once at --timeout2; a record that
times out twice gets an explicit probe-timeout entry.

Usage: fv_drive.py --pop population-fv-band4.json
       [--timeout 600] [--timeout2 1500] [--jobs 2]
Run with the decomp-tools venv python.
"""
import argparse
import json
import os
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CW = DECOMP / "cwork"
PY = sys.executable
RES = CW / "fv" / "probe-res"


def run_one(addr, timeout):
    outp = RES / f"{addr[2:]}.json"
    if outp.exists():
        return addr, "done"
    env = {"PATH": "/usr/lib/llvm-23/bin:/usr/bin:/bin:"
                   "/usr/local/bin:" + os.environ.get("PATH", "")}
    env.update({k: v for k, v in os.environ.items() if k not in env})
    env["TMPDIR"] = str(CW / "fv" / "tmp")
    (CW / "fv" / "tmp").mkdir(parents=True, exist_ok=True)
    try:
        subprocess.run(
            [PY, str(HERE / "fv_probe.py"), "--addr", addr],
            cwd=DECOMP, env=env, timeout=timeout,
            stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    except subprocess.TimeoutExpired:
        return addr, "timeout"
    return addr, "done" if outp.exists() else "failed"


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--pop", default="population-fv-band4.json")
    ap.add_argument("--timeout", type=int, default=600)
    ap.add_argument("--timeout2", type=int, default=1500)
    ap.add_argument("--jobs", type=int, default=2)
    args = ap.parse_args()
    pop = json.loads((CW / args.pop).read_text())
    addrs = [r["address"] for r in pop["functions"]]
    RES.mkdir(parents=True, exist_ok=True)
    todo = [a for a in addrs if not (RES / f"{a[2:]}.json").exists()]
    print(f"{len(addrs)} records, {len(todo)} to probe", flush=True)
    timed_out = []
    with ThreadPoolExecutor(max_workers=args.jobs) as ex:
        for addr, st in ex.map(
                lambda a: run_one(a, args.timeout), todo):
            if st == "timeout":
                timed_out.append(addr)
            print(f"{addr}: {st} "
                  f"({len(list(RES.glob('*.json')))}/{len(addrs)})",
                  flush=True)
    for addr in timed_out:
        st = run_one(addr, args.timeout2)
        print(f"{addr}: retry {st}", flush=True)
        if st == "timeout":
            (RES / f"{addr[2:]}.json").write_text(json.dumps({
                "address": addr, "symbol": f"fn_{addr[2:]}",
                "tier": "asm", "won_by": None,
                "tier_detail": "probe-timeout — the dual-source "
                               "probe did not finish in "
                               f"{args.timeout2} s on the retry "
                               "(cap-bound execution, not "
                               "candidate size); unconvicted "
                               "either way",
                "sources": {
                    "gen_band": {"tier": "none", "source": None,
                                 "tier_detail": "probe-timeout"},
                    "ghidra": {"tier": "none", "source": None,
                               "tier_detail": "probe-timeout"}},
                "compilers": {}, "byte_passes": []}, indent=1))


if __name__ == "__main__":
    main()
