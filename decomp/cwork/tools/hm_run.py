#!/usr/bin/env python3
"""hm_run — Task HM sweep driver (hb_run's shape).

Re-adjudicates a population file through
gi_formed.adjudicate_sized in the GU/HB configuration
with HA_EXT on and the per-record ha_produce analysis,
plus the HM additions wired in ft_formed / ha_produce
/ the daemon:
  * item 1: candidates regenerated with the fixed
    gen_band (the population's probe_source points at
    the regenerated source);
  * item 2: ft.S_FRAME_SHIFT loaded from the
    calibration file (frame-base alignment for
    S-carrying joint cases);
  * item 3: HA tables recomputed per record by the
    extended ha_produce (coupled gates; getter
    modelling in _joint_case);
  * item 4: _callees_for derives the declaration from
    gen_band's block map (guarded resync scan).

Daemon rules per RESULTS-GV: adjudication runs on the
ae2run daemon via the chain's default wiring; the
Python chain is never the adjudicator here.

Usage: hm_run.py <population.json> <raw-out.json>
       [--shifts hm-frame-shift.json] [--addrs a,b,c]
Checkpointed per record into the raw file.
"""
import json
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CW = DECOMP / "cwork"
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


def verdict_of(res):
    if res["fail_detail"]:
        return "FAIL"
    if res["comparable"] == 0:
        return "no-comparable"
    if res["blocks_covered"] >= res["blocks_total"]:
        return "C-semantic"
    return "coverage-partial"


def main():
    pop_path, raw_path = sys.argv[1], sys.argv[2]
    shifts = None
    addrs_want = None
    if "--shifts" in sys.argv:
        shifts = sys.argv[sys.argv.index("--shifts") + 1]
    if "--addrs" in sys.argv:
        addrs_want = {f"0x{int(a, 16):08x}" for a in
                      sys.argv[sys.argv.index("--addrs") + 1]
                      .split(",")}
    if shifts:
        ft.S_FRAME_SHIFT = {
            int(a, 16): int(d) for a, d in
            json.loads(Path(shifts).read_text()).items()
            if d}
    pop = json.loads(Path(pop_path).read_text())
    rows = pop["functions"] if isinstance(pop, dict) \
        else pop
    raw = {}
    if Path(raw_path).exists():
        raw = json.loads(Path(raw_path).read_text())
    img = ft.IMAGE.read_bytes()
    ft.HA_EXT = True
    for row in rows:
        addr_s = row["address"]
        if addr_s in raw or (addrs_want and
                             addr_s not in addrs_want):
            continue
        prior = row.get("prior") or row
        size = row["size"]
        sc = prior.get("size_correction")
        adj_size = size
        if sc:
            adj_size = sc.get("adjudicated_span") or size
        ha_paths = {}
        t0 = time.time()
        try:
            table, paths, _ex = ha_produce.analyse(
                int(addr_s, 16), adj_size, img)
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
                addr_s, prior, img, MD, size)
            entry = {
                "address": addr_s, "size": size,
                "census_row": row.get("census_row", True),
                "origin": row.get("origin"),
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
        except Exception as e:  # keep the sweep moving
            entry = {"address": addr_s, "size": size,
                     "census_row":
                         row.get("census_row", True),
                     "origin": row.get("origin"),
                     "verdict": "ERROR",
                     "ha_paths": ha_paths,
                     "error": f"{type(e).__name__}: {e}"}
        entry["secs"] = round(time.time() - t0, 1)
        raw[addr_s] = entry
        Path(raw_path).write_text(json.dumps(raw, indent=1))
        print(addr_s, entry["verdict"],
              f"cmp={entry.get('comparable')} "
              f"cov={entry.get('blocks_covered')}/"
              f"{entry.get('blocks_total')} "
              f"({entry['secs']}s)", flush=True)


if __name__ == "__main__":
    main()
