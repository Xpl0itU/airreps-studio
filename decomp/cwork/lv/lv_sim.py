#!/usr/bin/env python3
"""Task LV simulation, against the FIXED generator/simulator
pair (Task LK: it2/simulate.py now calls gen_name_registry's
own derive_base/assign_clean_names with the shipped registry
as carried-name state).

Runs simulate() single-shot on: the full 51-record set, the
49 stageable alone (control — must reproduce LK), the pair
alone, and each pair member alone (controls — each must
refuse, reproducing LK's finding; the pair migrates together
or not at all). Plus the greedy pass over the 49 in address
order as a second cross-check. Results to lv-sim.json.
"""
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(DECOMP / "cwork" / "it2"))
import simulate as sim  # noqa: E402

cands = json.loads((HERE / "lv-candidates.json").read_text())
pair = {"0x0831bbaa": cands["0x0831bbaa"],
        "0x0831bc3e": cands["0x0831bc3e"]}
only49 = {a: c for a, c in cands.items() if a not in pair}

out = {}
for name, s in (("all51", cands), ("only49", only49),
                ("pair", pair),
                ("head_only", {"0x0831bbaa": pair["0x0831bbaa"]}),
                ("sibling_only",
                 {"0x0831bc3e": pair["0x0831bc3e"]})):
    v = sim.simulate(s)
    out[name] = {k: [list(t) for t in v[k]] for k in v}
    print(f"{name}: duplicates={len(v['duplicates'])} "
          f"not_landing={len(v['not_landing'])} "
          f"renamed_others={len(v['renamed_others'])}",
          flush=True)

staged, refused = sim.greedy_stageable(
    dict(sorted(only49.items())))
out["greedy49"] = {"stageable": staged, "refused":
                   {a: {k: [list(t) for t in r[k]] for k in r}
                    for a, r in refused.items()}}
print(f"greedy49: stageable={len(staged)} refused={len(refused)}")

(HERE / "lv-sim.json").write_text(
    json.dumps(out, indent=1, sort_keys=True))
