#!/usr/bin/env python3
"""Task FV dual-source probe: gen_band AND Ghidra candidates for
one band-4 record through the standard ae2 ladder.

Single-record mode (checkpoint = the record's own result file):
  fv_probe.py --addr 0x........ --pop population-fv-band4.json
      --ghidra-manifest cwork/fv/ghidra-manifest.json
      --res-dir cwork/fv/probe-res
Merge mode:
  fv_probe.py --merge --res-dir cwork/fv/probe-res
      --out cwork/fv/results-fv-probe.json

Per record: gen_band candidates (fp_probe.gen_candidates, sim
then nat, stop at C-byte) and the adapted Ghidra candidate
(fv_adapt) are each probed with ae2_probe.probe_fn at 32 cases.
The merged entry is the better tier (ties -> gen_band, the
programme's own generator), annotated with "won_by" and a
per-source "sources" summary — the route-yield accounting.
Run with the decomp-tools venv python.
"""
import argparse
import importlib.util
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CW = DECOMP / "cwork"
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))

import gen_band  # noqa: E402
import fp_probe  # noqa: E402

_spec = importlib.util.spec_from_file_location(
    "ae2_probe", HERE / "ae2_probe.py")
ae2 = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(ae2)

TIER_RANK = {"C-byte": 3, "C-semantic": 2, "asm": 1, "unproven": 0}
CAND_ROOT = CW / "fv" / "cand"


def probe_entry(ent, cases=32):
    try:
        res, _, _ = ae2.probe_fn(ent, cases)
        return res
    except Exception as e:  # one bad record must not kill a shard
        return {"address": ent["address"], "symbol": ent["symbol"],
                "size": ent["size"], "leaf": True,
                "source": ent.get("source"), "group": ent.get("group"),
                "tier": "asm",
                "tier_detail": f"probe error: {type(e).__name__}: "
                               f"{str(e)[:200]}",
                "compilers": {}, "byte_passes": []}


def summarise(res):
    if res is None:
        return None
    return {"tier": res["tier"], "source": res.get("source"),
            "tier_detail": res.get("tier_detail")}


def run_one(addr, pop, gman, md):
    row = pop[addr]
    sources = {}
    best = None
    best_src = None
    # --- gen_band source
    cands, err = fp_probe.gen_candidates(row, CAND_ROOT, md)
    gen_best = None
    for cand in cands:
        cand = dict(cand)
        cand["source"] = cand["source"].replace(
            "cwork/fp-band1/", "cwork/fv/cand/")
        cand["group"] = "fv-" + cand["group"].replace(
            "fp-band1-", "")
        res = probe_entry(cand)
        if (gen_best is None or TIER_RANK.get(res["tier"], 0)
                > TIER_RANK.get(gen_best["tier"], 0)):
            gen_best = res
        if gen_best["tier"] == "C-byte":
            break
    if gen_best is None:
        sources["gen_band"] = {
            "tier": "none", "source": None,
            "tier_detail": f"no candidate generated ({err})"}
    else:
        sources["gen_band"] = summarise(gen_best)
        best, best_src = gen_best, "gen_band"
    # --- ghidra source
    gent = gman.get("functions", {}).get(addr)
    gh_best = None
    if gent is None:
        sources["ghidra"] = {
            "tier": "none", "source": None,
            "tier_detail": "no adapted candidate: "
                           + gman.get("refused", {}).get(
                               addr, "not in manifest")}
    else:
        ent = dict(gent)
        rv = None
        if gen_best is not None:
            rv = None  # probe_fn falls back to RETURNS_VALUE/gen
        try:
            fn = gen_band.Func(int(addr, 16), row["size"], md)
            ent["returns_value"] = not gen_band.r0_dead_at_exits(fn)
        except Exception:
            ent["returns_value"] = True
        gh_best = probe_entry(ent)
        sources["ghidra"] = summarise(gh_best)
        if (best is None or TIER_RANK.get(gh_best["tier"], 0)
                > TIER_RANK.get(best["tier"], 0)):
            best, best_src = gh_best, "ghidra"
    if best is None:
        best = {"address": addr, "symbol": row["symbol"],
                "size": row["size"], "leaf": True, "source": None,
                "tier": "asm",
                "tier_detail": "no candidate from either source",
                "compilers": {}, "byte_passes": []}
    best = dict(best)
    best["won_by"] = best_src
    best["sources"] = sources
    return best


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--addr")
    ap.add_argument("--pop", default="population-fv-band4.json")
    ap.add_argument("--ghidra-manifest",
                    default="cwork/fv/ghidra-manifest.json")
    ap.add_argument("--res-dir", default="cwork/fv/probe-res")
    ap.add_argument("--merge", action="store_true")
    ap.add_argument("--out", default="cwork/fv/results-fv-probe.json")
    args = ap.parse_args()
    res_dir = DECOMP / args.res_dir
    if args.merge:
        merged = {"functions": {}}
        for p in sorted(res_dir.glob("*.json")):
            e = json.loads(p.read_text())
            merged["functions"][e["address"]] = e
        (DECOMP / args.out).write_text(json.dumps(merged, indent=1))
        from collections import Counter
        print(len(merged["functions"]), "records;",
              Counter(v["tier"] for v in merged["functions"].values()))
        return
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    pop = {r["address"]: r for r in
           json.loads((CW / args.pop).read_text())["functions"]}
    gman = json.loads((DECOMP / args.ghidra_manifest).read_text())
    res_dir.mkdir(parents=True, exist_ok=True)
    outp = res_dir / f"{args.addr[2:]}.json"
    if outp.exists():
        print(f"{args.addr}: already probed")
        return
    best = run_one(args.addr, pop, gman, md)
    outp.write_text(json.dumps(best, indent=1))
    print(f"{args.addr}: {best['tier']} won_by={best['won_by']} "
          f"(gen={best['sources']['gen_band']['tier']}, "
          f"ghidra={best['sources']['ghidra']['tier']})", flush=True)


if __name__ == "__main__":
    main()
