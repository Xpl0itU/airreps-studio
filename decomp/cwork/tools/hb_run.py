#!/usr/bin/env python3
"""hb_run — Task HB stage-2 pool driver.

Runs the 1,026-record provenance pool
(population-hb.json) through gi_formed.adjudicate_sized
in the GU configuration with HA_EXT on and the HB
production analysis (ha_produce depth-1 + depth-2/3
callee-store chasing) per record.

Daemon rules per RESULTS-GV: adjudication runs on the
ae2run daemon via the chain's default wiring; the
Python chain is never the adjudicator here.

Usage: hb_run.py [--addrs a,b,c] [--out name.json]
Checkpointed per record into decomp/cwork/.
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

import fw_readjudicate as fwr  # noqa: E402  (FW fix config)
import gi_formed  # noqa: E402
import ha_produce  # noqa: E402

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
ft.M1 = False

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


def pool_population():
    pop = json.loads((CW / "population-hb.json")
                     .read_text())["functions"]
    return {r["address"]: r for r in pop}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--addrs", default=None)
    ap.add_argument("--out", default=None)
    args = ap.parse_args()
    pop = pool_population()
    addrs = sorted(pop)
    if args.addrs:
        want = {f"0x{int(a, 16):08x}"
                for a in args.addrs.split(",")}
        addrs = [a for a in addrs if a in want]
    out_path = CW / (args.out or "hb-pool-raw.json")
    done = {}
    if out_path.exists():
        done = json.loads(out_path.read_text())
    img = ft.IMAGE.read_bytes()
    ft.HA_EXT = True
    todo = [a for a in addrs if a not in done]
    print(f"HB pool: {len(todo)} records", flush=True)
    for n, addr_s in enumerate(todo, 1):
        rec = pop[addr_s]
        prior = rec["prior"]
        size = rec["size"]
        sc = prior.get("size_correction")
        if sc:
            size = sc.get("adjudicated_span") or size
        ha_paths = {}
        t0 = time.time()
        try:
            table, paths, _ex = ha_produce.analyse(
                int(addr_s, 16), size, img)
        except Exception as e:
            table, paths = {}, {}
            ha_paths = {"__error__":
                        f"{type(e).__name__}: {e}"}
        ft.HA_ENTRY = table
        ha_paths.update(
            {f"{k[0]}:{k[1]}": v for k, v in
             paths.items()})
        ha_paths["__analyse_secs__"] = round(
            time.time() - t0, 1)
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
                "blocks_uncovered":
                    res["blocks_uncovered"],
                "joint_diag": res["joint_diag"],
                "joint_tries": res["joint_tries"],
                "steering_tries": res["steering_tries"],
                "ha_paths": ha_paths,
                "cases": [
                    {k: c.get(k) for k in
                     ("case", "status", "detail", "joint",
                      "target", "assignments")}
                    for c in res["cases"]],
            }
        except Exception as e:  # keep the run moving
            entry = {"address": addr_s,
                     "size": rec["size"],
                     "census_row":
                         rec.get("census_row", True),
                     "origin": rec.get("origin"),
                     "verdict": "ERROR",
                     "ha_paths": ha_paths,
                     "error": f"{type(e).__name__}: {e}"}
        entry["secs"] = round(time.time() - t0, 1)
        done[addr_s] = entry
        out_path.write_text(json.dumps(done, indent=1))
        print(f"[{n}/{len(todo)}] {addr_s} "
              f"{entry['verdict']} "
              f"cov={entry.get('blocks_covered')}/"
              f"{entry.get('blocks_total')} "
              f"({entry['secs']}s)", flush=True)
    ft.HA_ENTRY = {}
    print("pool run done", flush=True)


if __name__ == "__main__":
    main()
