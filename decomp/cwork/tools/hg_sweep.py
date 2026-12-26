#!/usr/bin/env python3
"""Task HG item 2: re-adjudicate population-hg.json with
HE's corrected callees declaration. Every record runs
under the formed-chain configuration of the tranche that
produced its prior (the shared post-GI flag set from
gx_run/gu_run; gw adds M1, hb adds HA_EXT + the per-record
ha_produce entry table) so the callees declaration is the
only changed variable.

Resumable: results append to hg-sweep-results.json keyed
by address; records already present are skipped. The
population file is ordered critical-first (current C
forms, then coverage-partial, then stays).
Usage: hg_sweep.py [workers]
"""
import json
import sys
import time
from multiprocessing import Pool
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parents[1]
CWORK = DECOMP / "cwork"
sys.path.insert(0, str(HERE))

OUT = CWORK / "hg-sweep-results.json"
_W = {}


def _setup():
    if "gi" not in _W:
        import fw_readjudicate as fwr
        import gi_formed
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
        _W["gi"] = gi_formed
        _W["ft"] = ft
        _W["md"] = fwr.MD
        _W["img"] = ft.IMAGE.read_bytes()
    return _W["gi"], _W["ft"], _W["md"], _W["img"]


def verdict_of(res):
    if res["fail_detail"]:
        return "FAIL"
    if res["comparable"] == 0:
        return "no-comparable"
    if res["blocks_covered"] >= res["blocks_total"]:
        return "C-semantic"
    return "coverage-partial"


def one(task):
    addr, prior, cfg, size = task
    gi_formed, ft, md, img = _setup()
    ft.M1 = cfg == "gw"
    ft.HA_EXT = cfg == "hb"
    if cfg == "hb":
        import ha_produce
        sc = prior.get("size_correction")
        sz = (sc.get("adjudicated_span") or size) if sc else size
        try:
            table, _p, _e = ha_produce.analyse(
                int(addr, 16), sz, img)
        except Exception:
            table = {}
        ft.HA_ENTRY = table
    try:
        res = gi_formed.adjudicate_sized(addr, prior, img, md,
                                          size)
    except Exception as e:  # keep the sweep moving
        return addr, {"error": f"{type(e).__name__}: {e}"}
    return addr, {"verdict": verdict_of(res),
                  "comparable": res["comparable"],
                  "blocks_covered": res["blocks_covered"],
                  "blocks_total": res["blocks_total"],
                  "fail_detail": res["fail_detail"],
                  "size": res["size"]}


def main():
    workers = int(sys.argv[1]) if len(sys.argv) > 1 else 3
    pop = json.loads((CWORK / "population-hg.json").read_text())
    done = {}
    if OUT.exists():
        done = json.loads(OUT.read_text())
    tasks = [(r["address"], r["prior"], r["config"], r["size"])
             for r in pop["functions"]
             if r["address"] not in done]
    print(f"sweep: {len(tasks)} to run, {len(done)} done",
          flush=True)
    t0 = time.time()
    n = 0
    with Pool(workers) as pool:
        for addr, res in pool.imap_unordered(one, tasks,
                                             chunksize=4):
            done[addr] = res
            n += 1
            if n % 25 == 0:
                OUT.write_text(json.dumps(done, indent=1))
                print(f"{n}/{len(tasks)} "
                      f"({(time.time()-t0)/n:.1f}s/rec)",
                      flush=True)
    OUT.write_text(json.dumps(done, indent=1))
    print(f"sweep done: {n} records in {time.time()-t0:.0f}s",
          flush=True)


if __name__ == "__main__":
    main()
