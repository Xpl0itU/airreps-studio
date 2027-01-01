#!/usr/bin/env python3
"""OZ P3-B2S step 5 build inputs:
- rescue-b2s.json: p3b2/rescue-final.json with
  (a) step-2 relocated FAILers removed (their caves revert
      to stock),
  (b) the 190 recovery entries' caves REPLACED by the fresh
      recovery-assignment caves (only for records whose
      step-3 re-gate PASSed; FAILers' entries removed),
  (c) step-4 records: none added (both out, named).
- allowlist-b2s.json: JV4 in-span allowlist minus step-2
  in-span FAILers.
- EXT for ext_build: computed from the highest placed cave
  end vs the standing segment end, printed for the caller.
Run after regate_build.py and regate190.py complete."""
import json
from pathlib import Path

OZ = Path(__file__).resolve().parents[1]
OUT = OZ / "p3b2s"
rescue = json.loads((OZ / "p3b2/rescue-final.json").read_text())
asg = {a["entry"]: a for a in
       json.loads((OUT / "recovery-assignment.json").read_text())}


def verdicts(prefix):
    out = {}
    for f in sorted(OUT.glob(prefix + "-*.json")):
        d = json.loads(f.read_text())
        out[d["addr"]] = d["verdict"]
    return out


reg = verdicts("regate")
rec = verdicts("rec190")
fail_relocated = {a for a, v in reg.items()
                  if v == "FAIL" and a in
                  {x["entry"] for x in rescue}}
# in-span failers: regate accounts with route in-span
inspan_fail = set()
for f in sorted(OUT.glob("regate-*.json")):
    d = json.loads(f.read_text())
    if d.get("route") == "in-span" and d["verdict"] == "FAIL":
        inspan_fail.add(d["addr"])

new = []
placed_caves_end = 0
for x in rescue:
    a = x["entry"]
    if a in fail_relocated:
        continue
    if a in asg:
        if rec.get(a) == "PASS":
            new.append({"entry": a, "cave": asg[a]["cave"],
                        "cave_len": asg[a]["cave_len"]})
            end = int(asg[a]["cave"], 16) + asg[a]["cave_len"]
            placed_caves_end = max(placed_caves_end, end)
        # FAIL or ungated: entry dropped (stays out)
        continue
    new.append(x)
    placed_caves_end = max(placed_caves_end,
                            int(x["cave"], 16) + x["cave_len"])
# recovery records that were not in rescue-final (none expected)
have = {x["entry"] for x in new}
for a, v in rec.items():
    if v == "PASS" and a not in have and a not in asg:
        raise SystemExit("recovery passer not in assignment: " + a)
json.dump(new, open(OUT / "rescue-b2s.json", "w"), indent=1)

allow = json.loads((OZ / ".." / ".." / "tools/jv4/"
                    "inspan-allowlist.json").read_text())
new_allow = [a for a in allow if a not in inspan_fail]
json.dump(new_allow, open(OUT / "allowlist-b2s.json", "w"),
          indent=1)
ext = placed_caves_end - (0x81CA000 + 0x19D000)
print("rescue entries", len(new), "(was", len(rescue), ")")
print("allowlist", len(new_allow), "(was", len(allow), ")")
print("step2 relocated FAIL removed:", sorted(fail_relocated))
print("step2 in-span FAIL removed:", sorted(inspan_fail))
print("recovery PASS placed:",
      sum(1 for v in rec.values() if v == "PASS"),
      "FAIL out:", sum(1 for v in rec.values() if v == "FAIL"))
print("highest cave end", hex(placed_caves_end), "EXT", ext)
