#!/usr/bin/env python3
"""gt_formed_run — Task GT formed-chain adjudication for
probe-pool records the std chain leaves coverage-partial
or no-comparable: formed inputs (ft_formed via
gi_formed.adjudicate_sized) with the full standing fix
set — FW build fixes, FY compare fixes (FRAME_RELATIVIZE
on, ENTRY_APSR = 0), FZ joint steering, and the GI
steering-vocabulary extensions (GI_EXT on, depth 12,
budget 48) in gi_formed's loop.

Work set (the gc_formed_run pattern, from the GT stage
files):
  * probe tier C-semantic, not confirmed by verify/steer:
    verify extended PASS (coverage-partial), or verify
    completed 0 coverage cases (no-comparable at the
    verify stage);
  * probe tier asm with a usable candidate whose probe
    detail records 0 comparable cases.
C-byte probe records are byte-proven at probe and never
enter the formed set.

Checkpointed per record into
adjudication-gt-formed-raw-<shard>.json.
Usage: gt_formed_run.py [--shard k --of n] [--addrs a,b,c]
Run with the decomp-tools venv python; TMPDIR must be the
workspace.
"""
import argparse
import json
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))

import fw_readjudicate as fwr  # noqa: E402  (FW fix config / MD)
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
ft.GI_EXT = True

MD = fwr.MD
CW = DECOMP / "cwork"
CONFIG = {"frame_relativize": True, "entry_apsr": 0,
          "joint_steering": True, "fw_build_fixes": True,
          "gi_ext": True, "joint_max_depth": 12,
          "joint_budget": 48}


def verdict_of(res):
    if res["fail_detail"]:
        return "FAIL"
    if res["comparable"] == 0:
        return "no-comparable"
    if res["blocks_covered"] >= res["blocks_total"]:
        return "C-semantic"
    return "coverage-partial"


def work_set(only=None):
    """-> {addr: {size, prior, census_row}} for records the
    std chain left coverage-partial / no-comparable."""
    probe = json.loads((CW / "results-gt-probe.json")
                       .read_text())["functions"]
    pop = {r["address"]: r for r in
           json.loads((CW / "population-gt.json")
                      .read_text())["functions"]}
    verify = {}
    p = CW / "adjudication-gt-raw.json"
    if p.exists():
        verify = json.loads(p.read_text())["adjudications"]
    steer = {}
    p = CW / "adjudication-gt-steer.json"
    if p.exists():
        steer = json.loads(p.read_text())["adjudications"]
    led = json.loads((DECOMP / "ledger.json").read_text())
    out = {}
    for addr_s, e in probe.items():
        if only is not None and addr_s not in only:
            continue
        if e.get("tier") == "C-byte":
            continue
        if e.get("tier") in ("C-semantic",):
            s = steer.get(addr_s)
            v = verify.get(addr_s)
            if s:
                disp = ("confirmed" if s["adjudication"].startswith(
                    "confirmed") else "partial")
            elif v:
                if v["adjudication"].startswith("confirmed"):
                    disp = "confirmed"
                elif v["extended_verdict"] == "PASS":
                    disp = "partial"
                elif v.get("coverage_cases_completed", 1) == 0:
                    disp = "no-comparable"
                else:
                    disp = "extended-fail"
            else:
                disp = "partial"
            if disp not in ("partial", "no-comparable"):
                continue
        elif e.get("tier") == "asm":
            if not (e.get("source") and e.get("semantic_build")):
                continue
            if "0 comparable" not in (e.get("tier_detail") or ""):
                continue
        else:
            continue
        prior = {"probe_source": e.get("source"),
                 "probe_semantic_build": e.get("semantic_build")
                 or "gcc13@-Os"}
        out[addr_s] = {"size": pop[addr_s]["size"],
                       "prior": prior,
                       "census_row": addr_s in led}
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--shard", type=int, default=0)
    ap.add_argument("--of", type=int, default=1)
    ap.add_argument("--addrs", default=None)
    ap.add_argument("--out", default=None)
    args = ap.parse_args()
    only = None
    if args.addrs:
        only = {f"0x{int(a, 16):08x}"
                for a in args.addrs.split(",")}
    ws = work_set(only)
    addrs = sorted(ws)
    if only is None:
        addrs = [a for i, a in enumerate(addrs)
                 if i % args.of == args.shard]
    out_name = args.out or f"adjudication-gt-formed-raw-{args.shard}.json"
    out_path = CW / out_name
    done = {}
    if out_path.exists():
        done = json.loads(out_path.read_text())
    img = ft.IMAGE.read_bytes()
    todo = [a for a in addrs if a not in done]
    print(f"shard {args.shard}/{args.of}: {len(todo)} records",
          flush=True)
    for n, addr_s in enumerate(todo, 1):
        rec = ws[addr_s]
        prior = rec["prior"]
        t0 = time.time()
        try:
            res = gi_formed.adjudicate_sized(
                addr_s, prior, img, MD, rec["size"])
            entry = {
                "address": addr_s, "size": rec["size"],
                "census_row": rec["census_row"],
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
                "structure": res.get("structure"),
                "gt_config": CONFIG,
                "gt_formed_via": "gi_formed.adjudicate_sized",
                "cases": [
                    {k: c.get(k) for k in
                     ("case", "status", "detail", "joint",
                      "target", "assignments")}
                    for c in res["cases"]],
            }
        except Exception as e:  # keep the shard moving
            entry = {"address": addr_s, "size": rec["size"],
                     "census_row": rec["census_row"],
                     "verdict": "ERROR",
                     "error": f"{type(e).__name__}: {e}"}
        entry["secs"] = round(time.time() - t0, 1)
        done[addr_s] = entry
        out_path.write_text(json.dumps(done, indent=1))
        print(f"[{n}/{len(todo)}] {addr_s} {entry['verdict']} "
              f"cov={entry.get('blocks_covered')}/"
              f"{entry.get('blocks_total')} "
              f"joint={entry.get('joint_tries')} "
              f"({entry['secs']}s)", flush=True)
    print("shard done", flush=True)


if __name__ == "__main__":
    main()
