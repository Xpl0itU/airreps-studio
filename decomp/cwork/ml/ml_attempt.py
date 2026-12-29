#!/usr/bin/env python3
"""Task ML step 2: formal atomic-unit attempts, direction 1.

For each attempted unit (hub + complete caller closure, size
<= 60, largest direct-blocked yield first, plus the tree's
strongest candidate 0x082f58d8), run the full pre-staging
discipline that does not require the daemon:

  (a) variant construction via it2/make_variants2.transform
      (the callee-closure drift guard) for every migratable
      member of the unit and for the hub itself when it is a
      converted record with a source;
  (b) the fixed-generator simulation (it2/simulate.py) over
      the unit's migratable member set.

A unit stages only if BOTH pass for the WHOLE unit. Refusals
are recorded verbatim. Nothing in src/ is touched.
"""
import importlib.util, json, sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(DECOMP / "cwork" / "it2"))

spec = importlib.util.spec_from_file_location(
    "make_variants2", DECOMP / "cwork" / "it2" / "make_variants2.py")
mv = importlib.util.module_from_spec(spec); spec.loader.exec_module(mv)
import simulate as sim  # noqa: E402

census2 = json.loads((HERE / "ml-census2.json").read_text())
reg = json.loads((DECOMP / "cleanup/name-registry.json").read_text())
entries = reg["entries"]
led = json.loads((DECOMP / "ledger.json").read_text())
CONVERTED = {"C-byte", "C-semantic", "C-semantic (out-of-census)"}

units = [r for r in census2["closures_le_60"]]
units.sort(key=lambda r: -r["direct_blocked"])
attempt_order = units[:5]
best = [r for r in census2["closures_le_60"] if r["hub"] == "0x082f58d8"]
attempt_order += [r for r in best if r not in attempt_order]
closure_of = {r["hub"]: r["closure_members"]
              for r in census2["closures_le_60"] + census2["top_hubs"]}

def migratable(a):
    e = entries.get(a); row = led.get(a) or led.get(a.upper())
    if not e or not row: return None
    cc = row.get("c_conversion")
    if not isinstance(cc, dict) or cc.get("form") not in CONVERTED: return None
    if str(cc.get("source") or "").endswith(".rs"): return None
    if not e["named"] or e["symbol"] == e["clean_name"]: return None
    return {"address": a, "symbol_base": e["symbol"],
            "symbol_var": e["clean_name"], "src": cc["source"]}

results = []
for u in attempt_order:
    hub = u["hub"]; cl = closure_of[hub]
    members = [m for a in cl if (m := migratable(a))]
    hub_row = None
    e = entries.get(hub)
    if e and hub in led:
        cc = led[hub].get("c_conversion") or {}
        if cc.get("source") and not str(cc["source"]).endswith(".rs"):
            hub_row = {"address": hub, "symbol_base": e["symbol"],
                       "symbol_var": e["clean_name"], "src": cc["source"]}
    refusals, passed = [], []
    for row in members + ([hub_row] if hub_row else []):
        src = (DECOMP / row["src"]).read_text()
        try:
            text = mv.transform(src, row)
            left = sorted(set(mv.ADDRTOK.findall(text))) + \
                   sorted(set(mv.EXTTOK.findall(text)))
            if left: refusals.append({"record": row["address"],
                                      "stage": "variant-leftovers",
                                      "detail": left})
            else: passed.append(row["address"])
        except ValueError as ex:
            refusals.append({"record": row["address"],
                             "stage": "variant-transform",
                             "detail": str(ex)})
    simres = None
    if members:
        simres = sim.simulate({m["address"]: m["symbol_var"]
                               for m in members})
    results.append({
        "hub": hub, "closure_size": u["closure"],
        "direct_blocked": u["direct_blocked"], "alone": u["alone"],
        "hub_state": ("unconverted (no registry entry)" if hub not in entries
                      else "in-registry unnamed placeholder"),
        "migratable_members": [m["address"] for m in members],
        "variant_passed": passed, "variant_refusals": refusals,
        "simulation": simres,
        "unit_verdict": "REFUSED WHOLE" if refusals or not members
                        else "WOULD STAGE"})

(HERE / "ml-attempts.json").write_text(json.dumps(results, indent=1, sort_keys=True))
for r in results:
    print(f'{r["hub"]}: closure={r["closure_size"]} direct={r["direct_blocked"]} '
          f'alone={r["alone"]} members={len(r["migratable_members"])} '
          f'variant_pass={len(r["variant_passed"])} refusals={len(r["variant_refusals"])} '
          f'-> {r["unit_verdict"]}')
    for rf in r["variant_refusals"][:3]:
        print(f'    {rf["record"]}: {rf["detail"][:130]}')
