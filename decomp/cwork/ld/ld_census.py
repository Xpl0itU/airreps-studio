#!/usr/bin/env python3
"""Task LD Part 2 — feasibility census for a daemon-route boot
sweep. DOCUMENTARY ONLY: classifies each of the 125 post-LC
C-semantic boot standings by what its recorded proof consumed.
Nothing here re-adjudicates a standing, and no standing is
impugned by its class: a coverage shortfall under a different
case corpus measures the corpus, not the candidate (KV §3).

Population: decomp/ledger-bootregion.json rows with
c_conversion.form == "C-semantic", excluding 0x08004a00 (the
caveat row KV convicted and LC demoted; the on-disk ledger
still shows the pre-LC 126 — this census follows the brief's
post-LC population of 125).

Classes:
  A-seeded   the governing proof reached full block coverage
             on the seeded differential alone (non-leaf runner,
             no steering plans, no directed cases).
  A-leaf     leaf-runner standing: the leaf differential has
             no steering/directed machinery at all; the proof
             rests on seeded cases alone by construction.
  B-steer    full coverage needed callee steering plans
             (by_target / by_key / default value plans).
  B-directed full coverage needed directed cases
             (provenance-derived register/poke tuples).
  B-both     both corpora contributed.
  B-corpora-unsplit
             corpora contributed, but the governing record
             (HO/HV-era, no coverage dict) lumps both under
             "steering contributed via N plan(s)"; the split
             is indeterminate from the record.
  C-*        mechanisms beyond case corpora: assembled proof,
             dead-arm landing, bespoke entry model, MMIO poll
             model, dual-slot stack-argument steering,
             interior-entry invariants, shared-body unit
             membership (feasibility = the unit head's, and the
             row is not an independently callable span).

Evidence per row: the ledger proof text (standing of record)
plus the governing results-bootregion-*.json record (latest
tranche file carrying a semantic PASS for the address; its
coverage.steered_plans labels split directed vs steering
contributions exactly).
"""
import importlib.util
import json
import re
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CWORK = DECOMP / "cwork"

spec = importlib.util.spec_from_file_location(
    "bootregion_probe", DECOMP / "tools" / "bootregion_probe.py")
bp = importlib.util.module_from_spec(spec)
spec.loader.exec_module(bp)

ORDER = ["by", "ce", "cn", "hn", "ho", "hp", "hr", "hs", "hu", "hv"]
results = {}
for t in ORDER:
    p = CWORK / f"results-bootregion-{t}.json"
    if not p.exists():
        continue
    doc = json.loads(p.read_text())
    for r in doc.get("results", []):
        sem = r.get("semantic") or {}
        if sem.get("verdict") == "PASS":
            results[r["address"].lower()] = (t, r)

led = json.loads((DECOMP / "ledger-bootregion.json").read_text())
fns = led["functions"]
pop = {a: r for a, r in fns.items()
       if (r.get("c_conversion") or {}).get("form") == "C-semantic"}
pop.pop("0x08004a00", None)
assert len(pop) == 125, len(pop)

ENTRY_POKES = {f"{k:#010x}" for k in bp.ENTRY_POKES}
MMIO = {f"{k:#010x}" for k in bp.MMIO_POLL_MODELS}
DIRECTED = {f"{k:#010x}" for k in bp.DIRECTED_CASES}


def classify(addr, row):
    cc = row["c_conversion"]
    proof = cc.get("proof") or ""
    low = proof.lower()
    t, rec = results.get(addr, (None, None))
    cov = ((rec or {}).get("semantic") or {}).get("coverage") or {}
    plans = cov.get("steered_plans") or []
    # Label taxonomy (measured across all results files):
    # directed cases are labelled "directed: ..." or
    # "directed HU: ..."; steering plans "steer ...". Where a
    # record carries no coverage dict (HO/HV-era files), the
    # era detail text lumps both corpora under "steering
    # contributed via N plan(s)" and the split is indeterminate
    # from the record — those rows land in B-corpora-unsplit.
    has_dir = any(p.startswith("directed") for p in plans)
    has_steer = any(p.startswith("steer ") for p in plans)
    ev = []
    if t:
        ev.append(f"results-{t}: plans={len(plans)} "
                  f"(directed={sum(p.startswith('directed:') for p in plans)}, "
                  f"steer={sum(p.startswith('steer ') for p in plans)}), "
                  f"cov={cov.get('blocks_covered')}/{cov.get('blocks_total')}")
    # --- C classes: mechanisms beyond case corpora ---
    if "assembled proof" in low:
        return "C-assembled", ev + ["proof: assembled proof"]
    if "member of the shared-body unit" in low:
        m = re.search(r"head (0x[0-9a-f]+)", low)
        return "C-unit", ev + [f"proof: unit member of {m.group(1) if m else '?'}"]
    if "dead-arm" in low or "dead arm" in low:
        return "C-deadarm", ev + ["proof: dead-arm landing"]
    if "entry model recorded here" in low:
        return "C-entrymodel", ev + ["proof: bespoke entry model"]
    if addr in MMIO or "mmio" in low:
        return "C-mmio", ev + ["MMIO poll model declared"]
    if "dual-slot stack-argument" in low:
        return "C-dualstack", ev + ["proof: dual-slot stack-arg steering"]
    if ("coverage is over the union body" in low
            or "unreachable from this entry" in low):
        return "C-interior", ev + [
            "proof: interior entry, partial own coverage carried "
            "by entry-state invariants + head proof"]
    # --- B classes: corpora beyond the seeded generator ---
    if cov:
        if has_dir and has_steer:
            return "B-both", ev + ["labels: directed + steering"]
        if has_dir:
            return "B-directed", ev + ["labels: directed only"]
        if has_steer:
            return "B-steer", ev + ["labels: steering only"]
    elif "steering contributed" in low:
        if "directed" in low:
            return "B-both", ev + [
                "no coverage record; proof names both steering "
                "plans and a directed family"]
        return "B-corpora-unsplit", ev + [
            "no coverage record; era text lumps the corpora "
            "under 'steering contributed'"]
    # --- A classes: seeded differential alone ---
    # A row counts as leaf-runner only when its governing
    # record is leaf-flagged AND its detail is not the
    # call-stubbing runner's (HO ran some leaf-flagged unit
    # heads through the nonleaf runner directly; 0x080031a0
    # is the instance — seeded-only either way).
    detail = ((rec or {}).get("semantic") or {}).get("detail") or ""
    leaf = (rec or {}).get("leaf")
    if leaf is True and "call-stub" not in detail:
        return "A-leaf", ev + ["leaf runner (seeded only)"]
    if leaf is not True and "call-stub" not in low and not detail:
        return "A-leaf", ev + ["no record; proof is the leaf "
                               "agreement form (seeded only)"]
    return "A-seeded", ev + ["full coverage, no corpora"]


rows = []
for addr in sorted(pop):
    cls, ev = classify(addr, pop[addr])
    rows.append({"address": addr, "class": cls,
                 "by": pop[addr]["c_conversion"].get("by"),
                 "evidence": ev})

from collections import Counter
counts = Counter(r["class"] for r in rows)
out = {"task": "LD part 2 census", "population": len(rows),
       "counts": dict(sorted(counts.items())), "rows": rows}
(HERE / "ld-census.json").write_text(json.dumps(out, indent=1))
for r in rows:
    print(f"{r['address']}  {r['class']:<12} {r['by']:<9} "
          f"{' | '.join(r['evidence'])}")
print("\ncounts:", dict(sorted(counts.items())),
      "total:", len(rows))
