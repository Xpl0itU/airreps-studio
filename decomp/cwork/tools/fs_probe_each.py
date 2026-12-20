#!/usr/bin/env python3
"""Task FS: per-record probe driver for shard-a's remainder.

fp_probe has no per-record timeout; one cap-bound record can
hold a whole shard (0x082e8bb6 ran >240 s solo). This driver
runs fp_probe per record as a subprocess with a timeout,
3-way parallel, checkpointing each record's result file into
cwork/fs-a-rem/ and merging them into the --out results file
(verify_band format). Timed-out records are retried once at
--timeout2; a record that times out twice gets an explicit
asm entry naming the probe timeout as its ceiling.

Usage: fs_probe_each.py --addrs fs-probe-a-rem.json
       --population population-fs-band3.json
       --out results-fs-a1.json [--timeout 300]
       [--timeout2 900]
Run with the decomp-tools venv python.
"""
import argparse
import json
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CW = DECOMP / "cwork"
PY = sys.executable


def run_one(addr, row, timeout):
    tag = addr[2:]
    pop = {"programme": "Task FS per-record probe",
           "rule": "single row", "count": 1, "functions": [row]}
    popp = CW / f"fs-a-rem/pop-{tag}.json"
    outp = CW / f"fs-a-rem/res-{tag}.json"
    popp.parent.mkdir(parents=True, exist_ok=True)
    if outp.exists():
        return addr, json.loads(outp.read_text())["functions"][addr]
    popp.write_text(json.dumps(pop))
    env = {"PATH": "/usr/lib/llvm-23/bin:/usr/bin:/bin:/usr/local/bin"}
    import os
    env.update({k: v for k, v in os.environ.items() if k not in env})
    try:
        subprocess.run(
            [PY, str(HERE / "fp_probe.py"), "--population",
             f"cwork/fs-a-rem/pop-{tag}.json", "--out",
             f"cwork/fs-a-rem/res-{tag}.json"],
            cwd=DECOMP, env=env, timeout=timeout,
            stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    except subprocess.TimeoutExpired:
        return addr, None
    if outp.exists():
        return addr, json.loads(outp.read_text())["functions"][addr]
    return addr, None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--addrs", required=True)
    ap.add_argument("--population", required=True)
    ap.add_argument("--out", required=True)
    ap.add_argument("--timeout", type=int, default=300)
    ap.add_argument("--timeout2", type=int, default=900)
    args = ap.parse_args()
    addrs = json.loads((CW / args.addrs).read_text())
    pop = {r["address"]: r for r in
           json.loads((CW / args.population).read_text())["functions"]}
    outp = CW / args.out
    merged = {"functions": {}}
    if outp.exists():
        merged = json.loads(outp.read_text())
    todo = [a for a in addrs if a not in merged["functions"]]
    print(f"todo: {len(todo)}", flush=True)
    retry = []
    with ThreadPoolExecutor(max_workers=3) as ex:
        for addr, ent in ex.map(
                lambda a: run_one(a, pop[a], args.timeout), todo):
            if ent is None:
                retry.append(addr)
            else:
                merged["functions"][addr] = ent
            outp.write_text(json.dumps(merged, indent=1))
    print(f"first pass done, timeouts: {len(retry)}", flush=True)
    for addr in retry:
        ent = None
        _, ent = run_one(addr, pop[addr], args.timeout2)
        if ent is None:
            ent = {"address": addr, "symbol": pop[addr]["symbol"],
                   "size": pop[addr]["size"], "leaf": True,
                   "tier": "asm",
                   "tier_detail": (
                       f"probe-timeout — the ae2 ladder did not "
                       f"finish this record in {args.timeout2} s "
                       f"(cap-bound execution on the seeded cases "
                       f"in the original and/or the candidate); "
                       f"unconvicted at FS"),
                   "source": None}
        merged["functions"][addr] = ent
        outp.write_text(json.dumps(merged, indent=1))
    from collections import Counter
    print("tiers:", Counter(v["tier"] for v in
                            merged["functions"].values()))


if __name__ == "__main__":
    main()
