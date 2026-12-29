#!/usr/bin/env python3
"""Task MK simulation, against the FIXED generator/simulator
pair (Task LK: it2/simulate.py calls gen_name_registry's own
derive_base/assign_clean_names with the shipped registry as
carried-name state).

Usage: mk_sim.py [all|gated]

  all   — every batch candidate (mk-candidates.json);
  gated — only records whose gate row is "done".

Runs simulate() single-shot on the set, then the greedy
pass in batch order as a cross-check. A set is stageable
iff duplicates, not_landing and renamed_others are all
empty. Results to mk-sim-<mode>.json.
"""
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(DECOMP / "cwork" / "it2"))
import simulate as sim  # noqa: E402

mode = sys.argv[1] if len(sys.argv) > 1 else "all"
cands = json.loads((HERE / "mk-candidates.json").read_text())
batch = json.loads((HERE / "mk-batch.json").read_text())
order = [r["address"] for r in batch["records"]]
if mode == "gated":
    done = set()
    for ln in (HERE / "mk-rows.jsonl").read_text().splitlines():
        if ln.strip():
            r = json.loads(ln)
            if r.get("status") == "done":
                done.add(r["address"])
    cands = {a: c for a, c in cands.items() if a in done}
    print(f"gated-done candidates: {len(cands)}")

out = {}
v = sim.simulate(cands)
out["single_shot"] = {k: [list(t) for t in v[k]] for k in v}
print(f"single-shot: duplicates={len(v['duplicates'])} "
      f"not_landing={len(v['not_landing'])} "
      f"renamed_others={len(v['renamed_others'])}", flush=True)

ordered = {a: cands[a] for a in order if a in cands}
staged, refused = sim.greedy_stageable(ordered)
out["greedy"] = {"stageable": staged,
                 "refused": {a: {k: [list(t) for t in r[k]]
                                 for k in r}
                             for a, r in refused.items()}}
print(f"greedy: stageable={len(staged)} refused={len(refused)}")

(HERE / f"mk-sim-{mode}.json").write_text(
    json.dumps(out, indent=1, sort_keys=True))
