#!/usr/bin/env python3
"""Task LJ (IT2 finish): renumber-safety simulation for
chunk 3, baseline-relative.

The shipped registry on current main carries ONE
pre-existing model divergence, measured with the empty
migration set: 0x0825ef5c computes to
update_cached_byte_if_changed while the registry says
update_cached_byte_if_changed_2. Cause: 0x0820ebcc, the
record holding the base name, was Rust-ported by a later
tranche (its C source is gone; the registry predates the
port). IT2's own faithfulness protocol excluded other
tranches' transient states the same way.

Admission rule (the IT2 invariant, stated relative to the
measured baseline): a candidate stages iff its trial adds
NO violation beyond the baseline set -- no new duplicates,
no not_landing, no renamed_others outside the baseline.
Absolute refusal reasons are recorded per candidate."""
import json
from pathlib import Path
import simulate

HERE = Path(__file__).resolve().parent
base = simulate.simulate({})
base_ro = {tuple(x) for x in base["renamed_others"]}
assert not base["duplicates"] and not base["not_landing"]
print(f"baseline renamed_others: {sorted(base_ro)}", flush=True)

cand = json.loads((HERE / "cand-chunk3.json").read_text())
staged, refused = {}, {}
for addr, clean in cand.items():
    trial = dict(staged)
    trial[addr] = clean
    v = simulate.simulate(trial)
    new_ro = {tuple(x) for x in v["renamed_others"]} - base_ro
    if not v["duplicates"] and not v["not_landing"] \
            and not new_ro:
        staged = trial
        verdict = "staged"
    else:
        refused[addr] = {k: v[k] for k in v if v[k]}
        verdict = "refused"
    print(f"greedy {addr}: {verdict} "
          f"({len(staged)}/{len(cand)})", flush=True)
out = {"stageable": staged, "refused": refused,
       "baseline_renamed_others":
           [list(x) for x in sorted(base_ro)]}
(HERE / "stageable-chunk3.json").write_text(
    json.dumps(out, indent=1, sort_keys=True))
print(f"stageable {len(staged)} / {len(cand)}; "
      f"refused {len(refused)}")
