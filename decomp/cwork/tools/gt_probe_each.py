#!/usr/bin/env python3
"""gt_probe_each — Task GT per-record probe driver.

The gc_probe_each pattern: fp_probe has no per-record
timeout, so this driver runs fp_probe per record as a
subprocess with a timeout, checkpointing each record's
result file into cwork/gt-probe/ and merging them into the
shard's results file (verify_band format). Timed-out
records are retried once at --timeout2; a record that times
out twice gets an explicit asm entry naming the probe
timeout as its ceiling (the FS pattern).

Usage: gt_probe_each.py --shard k --of n
       [--population population-gt.json] [--timeout 600]
       [--timeout2 1500] [--workers 3]
Run with the decomp-tools venv python; TMPDIR must be the
workspace (FS /tmp incident).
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


def run_one(addr, row, timeout, workdir):
    tag = addr[2:]
    pop = {"programme": "Task GT per-record probe",
           "rule": "single row", "count": 1, "functions": [row]}
    popp = workdir / f"pop-{tag}.json"
    outp = workdir / f"res-{tag}.json"
    workdir.mkdir(parents=True, exist_ok=True)
    if outp.exists():
        return addr, json.loads(outp.read_text())["functions"][addr]
    popp.write_text(json.dumps(pop))
    env = {"PATH": "/usr/lib/llvm-23/bin:/usr/bin:/bin:/usr/local/bin"}
    env.update({k: v for k, v in os.environ.items() if k not in env})
    try:
        subprocess.run(
            [PY, str(HERE / "fp_probe.py"), "--population",
             f"cwork/gt-probe/pop-{tag}.json", "--out",
             f"cwork/gt-probe/res-{tag}.json"],
            cwd=DECOMP, env=env, timeout=timeout,
            stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    except subprocess.TimeoutExpired:
        return addr, None
    if outp.exists():
        return addr, json.loads(outp.read_text())["functions"][addr]
    return addr, None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--shard", type=int, default=0)
    ap.add_argument("--of", type=int, default=1)
    ap.add_argument("--population", default="population-gt.json")
    ap.add_argument("--out-name", default=None)
    ap.add_argument("--timeout", type=int, default=600)
    ap.add_argument("--timeout2", type=int, default=1500)
    ap.add_argument("--workers", type=int, default=3)
    args = ap.parse_args()
    pop = {r["address"]: r for r in
           json.loads((CW / args.population).read_text())["functions"]}
    addrs = sorted(pop)
    mine = [a for i, a in enumerate(addrs) if i % args.of == args.shard]
    outp = CW / (args.out_name or f"results-gt-probe-{args.shard}.json")
    merged = {"functions": {}}
    if outp.exists():
        merged = json.loads(outp.read_text())
    todo = [a for a in mine if a not in merged["functions"]]
    print(f"shard {args.shard}: todo {len(todo)} of {len(mine)}",
          flush=True)
    workdir = CW / "gt-probe"
    retry = []
    with ThreadPoolExecutor(max_workers=args.workers) as ex:
        for addr, ent in ex.map(
                lambda a: run_one(a, pop[a], args.timeout, workdir),
                todo):
            if ent is None:
                retry.append(addr)
            else:
                merged["functions"][addr] = ent
            outp.write_text(json.dumps(merged, indent=1))
    print(f"shard {args.shard}: first pass done, timeouts: "
          f"{len(retry)}", flush=True)
    for addr in retry:
        _, ent = run_one(addr, pop[addr], args.timeout2, workdir)
        if ent is None:
            ent = {"address": addr, "symbol": pop[addr]["symbol"],
                   "size": pop[addr]["size"], "leaf": True,
                   "tier": "asm",
                   "tier_detail": (
                       f"probe-timeout — the ae2 ladder did not "
                       f"finish this record in {args.timeout2} s "
                       f"(cap-bound execution on the seeded cases "
                       f"in the original and/or the candidate); "
                       f"unconvicted at GT"),
                   "source": None}
        merged["functions"][addr] = ent
        outp.write_text(json.dumps(merged, indent=1))
    from collections import Counter
    print(f"shard {args.shard} tiers:",
          Counter(v["tier"] for v in merged["functions"].values()))


if __name__ == "__main__":
    main()
