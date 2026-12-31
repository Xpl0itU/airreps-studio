#!/usr/bin/env python3
"""JV4 Phase 3c cave assignment for the 66 guard-refused records.
OA Phase-0 style: candidate caves from oa-caves.json, minus ranges
already used (rescue-44 allocations, tier-2 row), even-address
placement, largest-blob-first greedy best-fit. Blob estimate =
Phase 3b audited span at the recipes-3b recipe; standing estimate
as fallback marker. Thunk eligibility: no other census entry
strictly inside [entry, entry+4)."""
import json
from pathlib import Path
WT = Path(__file__).resolve().parents[4]
D = WT/"decomp"
caves = [r for r in json.loads((D/"cwork/oa/oa-caves.json").read_text())["runs"] if r["candidate_cave"]]
used = []
for f in ("oa-rescue-44.json", "oa-rescue-45.json"):
    seen = set()
    for e in json.loads((D/f"tools/jv4/{f}").read_text()):
        key = (e["cave"], e["cave_len"])
        if key in seen: continue
        seen.add(key)
        used.append((int(e["cave"],16), int(e["cave"],16)+e["cave_len"], f, e["entry"]))
# fragments = candidate runs minus used ranges
frags = []
for r in caves:
    s, e = int(r["start"],16), int(r["start"],16)+r["length"]
    parts = [(s,e)]
    for us, ue, *_ in used:
        nxt = []
        for a,b in parts:
            if ue <= a or us >= b: nxt.append((a,b)); continue
            if us > a: nxt.append((a,us))
            if ue < b: nxt.append((ue,b))
        parts = nxt
    for a,b in parts:
        if a % 2: a += 1  # even-address placement: odd start loses 1 B
        if b-a >= 4: frags.append([a,b])
census = json.loads((D/"census-s865.json").read_text())
caddrs = sorted(f["address"] if isinstance(f,dict) else f for f in (census if isinstance(census,list) else census.get("functions",[])))
cset = [int(a,16) if isinstance(a,str) else a for a in caddrs]
import bisect
refused = json.loads((D/"cwork/jv4/segment/guard-refused-recipe.json").read_text())
recs = []
for r in refused:
    entry = int(r["addr"],16)
    i = bisect.bisect_right(cset, entry)
    inside = [a for a in cset[i:i+3] if entry < a < entry+4]
    recs.append({**r, "entry_int": entry, "thunk_blockers": [hex(a) for a in inside]})
recs.sort(key=lambda r: -r["recipe_audited"])
out = []
for r in recs:
    row = {"addr": r["addr"], "mech": r["mech"], "recipe_audited": r["recipe_audited"],
           "standing_audited": r["standing_audited"], "census": r["census"],
           "thunk_blockers": r["thunk_blockers"]}
    if r["thunk_blockers"]:
        row["assign"] = "excluded-thunk-footprint"; out.append(row); continue
    for est_key, tag in (("recipe_audited","recipe"), ("standing_audited","standing")):
        est = r[est_key]
        fit = [(b-a, idx) for idx,(a,b) in enumerate(frags) if b-a >= est]
        if fit:
            _, idx = min(fit); a,b = frags.pop(idx)
            row["assign"] = tag; row["cave"] = hex(a); row["cave_len"] = est
            row["frag_len"] = b-a
            na = a + est
            if na % 2: na += 1  # keep even frontier
            if b-na >= 4: frags.append([na,b])
            break
    else:
        row["assign"] = "no-cave-fits"
    out.append(row)
res = {"total_candidate_bytes": sum(r["length"] for r in caves),
       "used_ranges": [[hex(a),hex(b),f,e] for a,b,f,e in used],
       "fragments_initial_bytes": None, "records": out}
(D/"cwork/jv4/reloc/assignment.json").write_text(json.dumps(res,indent=1))
import collections
print(collections.Counter(r["assign"] for r in out))
for r in out: print(r["addr"], r["assign"], r.get("cave"), r.get("cave_len"), r["thunk_blockers"] or "")
