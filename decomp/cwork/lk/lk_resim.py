#!/usr/bin/env python3
"""Task LK re-simulation driver.

Two measurements over IT2's simulator (stability.build_model
+ simulate.simulate), now running the fixed generator's
own assignment code with the shipped registry as
carried-name state:

1. Model-vs-generator validation: build_model's clean
   names must equal the fixed generator's own output
   (lk/registry-fixed-run1.json, produced by running
   gen_name_registry.py on this tree) for every address —
   0 mismatches — and the shipped-registry faithfulness
   classification must show 0 bystander mismatches
   (entries whose symbol is unchanged but whose model
   name differs from the shipped name).
2. The 50 stability-refused migrations of IT2/LJ
   (stageable-chunk{1,2,3}.json "refused") re-simulated
   under the fixed model: greedy in chunk order, plus a
   single-shot simulation of the whole set. Candidates
   carry the name the shipped registry assigns them
   today.
"""
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(DECOMP / "cwork" / "it2"))
sys.path.insert(0, str(DECOMP / "cleanup"))
import simulate  # noqa: E402

OUT = HERE / "lk-resim.json"


def main():
    rows, sym_info, shipped = simulate.model()
    reg = json.loads(
        (DECOMP / "cleanup" / "name-registry.json").read_text())
    fixed = json.loads(
        (HERE / "registry-fixed-run1.json").read_text())

    # 1a. model == fixed generator output, whole population
    mism = []
    for addr, ent in fixed["entries"].items():
        r = rows.get(addr)
        got = None if r is None else \
            sym_info[r["symbol"]]["clean_name"]
        if got != ent["clean_name"]:
            mism.append((addr, ent["clean_name"], got))
    # 1b. faithfulness vs the shipped registry, classified
    bystander, first_party, missing_src = [], [], 0
    for a, e in reg["entries"].items():
        if not (DECOMP / e["source"]).exists():
            missing_src += 1
            continue
        info = sym_info.get(e["symbol"])
        if info is not None and \
                info["clean_name"] == e["clean_name"]:
            continue
        cur = rows.get(a, {}).get("symbol")
        (bystander if cur == e["symbol"]
         else first_party).append(a)
    print(f"model vs fixed generator: {len(mism)} mismatches "
          f"over {len(fixed['entries'])} entries")
    print(f"faithfulness vs shipped: {len(bystander)} "
          f"bystander, {len(first_party)} first-party, "
          f"{missing_src} missing-source skipped")

    # 2. the 50 stability-refused, re-simulated
    cand, not_in_registry = {}, []
    per_chunk = {}
    for n in (1, 2, 3):
        d = json.loads((DECOMP / "cwork" / "it2" /
                        f"stageable-chunk{n}.json")
                       .read_text())
        addrs = list(d["refused"])
        per_chunk[n] = {"refused_then": len(addrs)}
        for a in addrs:
            ent = reg["entries"].get(a)
            if ent is None:
                not_in_registry.append(a)
            else:
                cand[a] = ent["clean_name"]
    print(f"candidates: {len(cand)} of 50 in the shipped "
          f"registry; {len(not_in_registry)} no longer in "
          f"it: {not_in_registry}")
    staged, refused = simulate.greedy_stageable(cand)
    for n in (1, 2, 3):
        d = json.loads((DECOMP / "cwork" / "it2" /
                        f"stageable-chunk{n}.json")
                       .read_text())
        addrs = list(d["refused"])
        per_chunk[n]["stageable_now"] = sum(
            1 for a in addrs if a in staged)
    single = simulate.simulate(cand)
    single_counts = {k: len(v) for k, v in single.items()}
    print(f"greedy: {len(staged)} stageable, "
          f"{len(refused)} refused")
    print(f"single-shot all-50: {single_counts}")
    OUT.write_text(json.dumps({
        "model_vs_generator_mismatches": mism,
        "faithfulness": {
            "bystander": bystander,
            "first_party": first_party,
            "missing_source_skipped": missing_src},
        "candidates": cand,
        "not_in_registry": not_in_registry,
        "greedy_stageable": staged,
        "greedy_refused": refused,
        "per_chunk": per_chunk,
        "single_shot_counts": single_counts,
    }, indent=1, sort_keys=True))
    print(f"wrote {OUT}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
