#!/usr/bin/env python3
"""gw_run — Task GW formed-chain re-adjudication driver:
the gu_run configuration (FW build fixes,
FRAME_RELATIVIZE, ENTRY_APSR = 0, JOINT_STEERING, GI_EXT
on, JOINT_MAX_DEPTH 12, JOINT_BUDGET 48) plus Task GW's
M1 (ft_formed.M1 = True: per-callsite call_model).

Before any record runs, the driver probes the serving
daemon with gw_m1_check.py (no AE2RUN_BIN pin: the check
exercises the canonically resolved binary, native or v2
— both speak the M1 contract after the GW rebuild; an
old-contract binary fails the check loudly and the shard
refuses to adjudicate).

Checkpointed per record; rerunning a shard skips records
already checkpointed. The chain runs on the ae2run
daemon; there is NO Python fallback for adjudication
(maintainer directive 2026-12-25).

Usage: gw_run.py --pop population-gw.json
       [--shard k --of n] [--addrs a,b,c] [--out name]
Run with the decomp-tools venv python.
"""
import argparse
import json
import os
import subprocess
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))

import fw_readjudicate as fwr  # noqa: E402  (FW fix config)
import gi_formed  # noqa: E402

ft = gi_formed.ft
ft.BUILD_EXTRA_FLAGS = [
    "-fno-isolate-erroneous-paths-dereference",
    "-fno-delete-null-pointer-checks"]
ft.PREFIX_MOD4_2 = True
ft.VMA_LINK = True
ft.FRAME_RELATIVIZE = True
ft.ENTRY_APSR = 0
ft.JOINT_STEERING = True
ft.JOINT_MAX_DEPTH = 12
ft.JOINT_BUDGET = 48
ft.M1 = True

MD = fwr.MD
CW = DECOMP / "cwork"


def verdict_of(res):
    if res["fail_detail"]:
        return "FAIL"
    if res["comparable"] == 0:
        return "no-comparable"
    if res["blocks_covered"] >= res["blocks_total"]:
        return "C-semantic"
    return "coverage-partial"


def probe_daemon():
    env = dict(os.environ)
    env.pop("AE2RUN_BIN", None)
    env["AE2RUN_GROUND_TRUTH"] = "1"
    r = subprocess.run(
        [sys.executable, str(HERE / "gw_m1_check.py")],
        env=env, capture_output=True, text=True)
    tail = (r.stdout or "").strip().splitlines()
    print("m1 probe:", tail[-1] if tail else "(no output)",
          flush=True)
    if r.returncode != 0:
        print(r.stdout)
        print(r.stderr[-2000:])
        raise SystemExit(
            "gw_run: the serving daemon failed the M1 "
            "semantics check — refusing to adjudicate")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--pop", required=True)
    ap.add_argument("--shard", type=int, default=0)
    ap.add_argument("--of", type=int, default=1)
    ap.add_argument("--addrs", default=None)
    ap.add_argument("--gi-ext", type=int, default=1)
    ap.add_argument("--out", default=None)
    ap.add_argument("--no-probe", action="store_true")
    args = ap.parse_args()
    ft.GI_EXT = bool(args.gi_ext)
    if not args.no_probe:
        probe_daemon()
    pop = json.loads((CW / args.pop).read_text())["functions"]
    pop = {r["address"]: r for r in pop}
    addrs = sorted(pop)
    if args.addrs:
        want = {f"0x{int(a, 16):08x}" for a in
                args.addrs.split(",")}
        addrs = [a for a in addrs if a in want]
    else:
        addrs = [a for i, a in enumerate(addrs)
                 if i % args.of == args.shard]
    out_name = args.out or f"gw-formed-raw-{args.shard}.json"
    out_path = CW / out_name
    done = {}
    if out_path.exists():
        done = json.loads(out_path.read_text())
    img = ft.IMAGE.read_bytes()
    todo = [a for a in addrs if a not in done]
    print(f"shard {args.shard}/{args.of}: {len(todo)} records "
          f"(GI_EXT={ft.GI_EXT}, M1={ft.M1})", flush=True)
    for n, addr_s in enumerate(todo, 1):
        rec = pop[addr_s]
        prior = rec["prior"]
        t0 = time.time()
        try:
            res = gi_formed.adjudicate_sized(
                addr_s, prior, img, MD, rec["size"])
            entry = {
                "address": addr_s, "size": rec["size"],
                "census_row": rec.get("census_row", True),
                "origin": rec.get("origin"),
                "probe_source": prior["probe_source"],
                "probe_semantic_build":
                    prior["probe_semantic_build"],
                "verdict": verdict_of(res),
                "comparable": res["comparable"],
                "fail_detail": res["fail_detail"],
                "blocks_total": res["blocks_total"],
                "blocks_covered": res["blocks_covered"],
                "blocks_uncovered": res["blocks_uncovered"],
                "joint_diag": res["joint_diag"],
                "joint_tries": res["joint_tries"],
                "steering_tries": res["steering_tries"],
                "cases": [
                    {k: c.get(k) for k in
                     ("case", "status", "detail", "joint",
                      "target", "assignments")}
                    for c in res["cases"]],
            }
        except Exception as e:  # keep the shard moving
            entry = {"address": addr_s, "size": rec["size"],
                     "census_row": rec.get("census_row", True),
                     "origin": rec.get("origin"),
                     "verdict": "ERROR",
                     "error": f"{type(e).__name__}: {e}"}
        entry["secs"] = round(time.time() - t0, 1)
        done[addr_s] = entry
        out_path.write_text(json.dumps(done, indent=1))
        print(f"[{n}/{len(todo)}] {addr_s} "
              f"{entry['verdict']} "
              f"cov={entry.get('blocks_covered')}/"
              f"{entry.get('blocks_total')} "
              f"joint={entry.get('joint_tries')} "
              f"({entry['secs']}s)", flush=True)
    print("shard done", flush=True)


if __name__ == "__main__":
    main()
