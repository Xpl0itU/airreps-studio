#!/usr/bin/env python3
"""fq_reprobe — Task FQ class re-probe driver.

Re-runs ae2_probe.probe_fn for an explicit address list taken
from an existing merged results file, writing a fresh merged
results file with only those records. Used to re-probe the FP
band-1 pool-relocation classes under the fixed probe path
(pipeline FAIL + pool-outside-span -> VMA decides; FP_HARD
records -> hard-float build + s0 observation).

Usage: fq_reprobe.py --merged results-fp-band1-merged.json
       --addrs addrs.json --out results-fq-classes.json
Run with the decomp-tools venv python.
"""
import argparse
import importlib.util
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))

_spec = importlib.util.spec_from_file_location("ae2_probe",
                                               HERE / "ae2_probe.py")
ae2 = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(ae2)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--merged", required=True)
    ap.add_argument("--addrs", required=True)
    ap.add_argument("--out", required=True)
    ap.add_argument("--cases", type=int, default=32)
    ap.add_argument("--generate", action="store_true",
                    help="generate candidates first (fp_probe path)")
    ap.add_argument("--population",
                    default="cwork/population-fp-band1.json")
    args = ap.parse_args()
    merged = json.loads((DECOMP / args.merged).read_text())
    addrs = json.loads(Path(args.addrs).read_text())
    outp = DECOMP / args.out
    out = {"functions": {}}
    if outp.exists():
        out = json.loads(outp.read_text())
    gen = None
    if args.generate:
        _spec_fp = importlib.util.spec_from_file_location(
            "fp_probe", HERE / "fp_probe.py")
        gen = importlib.util.module_from_spec(_spec_fp)
        _spec_fp.loader.exec_module(gen)
        from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, \
            CS_MODE_MCLASS
        md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
        md.detail = True
        pop = {r["address"]: r for r in
               json.loads((DECOMP / args.population)
                          .read_text())["functions"]}
    for addr_s in addrs:
        if addr_s in out["functions"]:
            continue
        if gen is not None:
            cands, err = gen.gen_candidates(
                pop[addr_s], DECOMP / "cwork/fp-band1", md)
            if err or not cands:
                out["functions"][addr_s] = {
                    "address": addr_s,
                    "symbol": pop[addr_s]["symbol"],
                    "size": pop[addr_s]["size"], "leaf": True,
                    "tier": "asm",
                    "tier_detail": f"no candidate generated ({err})",
                    "source": None}
                outp.write_text(json.dumps(out, indent=1))
                print(f"{addr_s}: no candidate ({err})", flush=True)
                continue
            fn = None
            best = None
            for cand in cands:
                res, _, _ = ae2.probe_fn(cand, args.cases)
                if best is None or gen.TIER_RANK.get(
                        res["tier"], 0) > gen.TIER_RANK.get(
                        best["tier"], 0):
                    best = res
                if best["tier"] == "C-byte":
                    break
            res = best
            out["functions"][addr_s] = res
            outp.write_text(json.dumps(out, indent=1))
            print(f"{addr_s} {res['symbol']}: {res['tier']} "
                  f"({res.get('semantic_build', '')})", flush=True)
            continue
        fn = merged["functions"][addr_s]
        res, _, _ = ae2.probe_fn(fn, args.cases)
        out["functions"][addr_s] = res
        outp.write_text(json.dumps(out, indent=1))
        print(f"{addr_s} {fn['symbol']}: {res['tier']} "
              f"({res.get('semantic_build', res.get('tier_detail', ''))})",
              flush=True)
    from collections import Counter
    print("tiers:", Counter(v["tier"]
                            for v in out["functions"].values()))


if __name__ == "__main__":
    main()
