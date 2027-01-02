#!/usr/bin/env python3
"""PR-P1-W7 Step 2 build inputs: make_build_inputs.py logic
(rescue-final + recovery-assignment at latest rec190 verdicts,
allowlist minus step-2 in-span FAILs) adjusted for:
- 0x0828f5bc IN at recovery cave 0x838fc08 (latest rec190
  verdict is the W6 PASS, so the standing logic already
  includes it; asserted here),
- W7 audit relocations: 9 records move in-span -> OA rescue
  at their w7 caves (cave_len = w7 gate cand_blob_bytes),
- W7 audit OUTs: 0x081cf064, 0x081e05d8, 0x08240a0c,
  0x082eb4f2 removed from every list.
Writes rescue-b2s.json + allowlist-b2s.json, prints EXT."""
import json
from pathlib import Path

OZ = Path(__file__).resolve().parents[1]
OUT = OZ / "p3b2s"
rescue = json.loads((OZ / "p3b2/rescue-final.json").read_text())
asg = {a["entry"]: a for a in
       json.loads((OUT / "recovery-assignment.json").read_text())}
w7asg = {a["entry"]: a for a in
         json.loads((OUT / "w7-assignment.json").read_text())}

OUT_ADDRS = {"0x081cf064", "0x081e05d8", "0x08240a0c", "0x082eb4f2",
             # build-mechanics OUT (Step 3 finding): entry is an
             # mp_hook site; the OA thunk entry is dropped by the
             # overlap sweep and its orphan section breaks the
             # link. B2 never oa-placed it either (layout refusal
             # at its rescue-final cave).
             "0x0825f67c",
             # build-mechanics OUT (Step 3 finding, same class):
             # OA thunk contained-dropped at its entry (a kept
             # non-Rust entry covers it), orphan section breaks
             # the link in the same way.
             "0x08230c26"}
RELOC = {}
for a, it in w7asg.items():
    if it.get("w7") == "audit-b-relocate":
        acc = json.loads((OUT / f"w7-{a[2:]}.json").read_text())
        if acc["verdict"] == "PASS":
            RELOC[a] = {"entry": a, "cave": it["cave"],
                        "cave_len": acc["gate"]["cand_blob_bytes"]}
assert "0x081cee8c" in RELOC and len(RELOC) == 9, RELOC.keys()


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
inspan_fail = set()
for f in sorted(OUT.glob("regate-*.json")):
    if "w" in f.name.split("-")[1]:
        continue
    d = json.loads(f.read_text())
    if d.get("route") == "in-span" and d["verdict"] == "FAIL":
        inspan_fail.add(d["addr"])

new = []
placed_caves_end = 0
for x in rescue:
    a = x["entry"]
    if a in fail_relocated or a in OUT_ADDRS:
        continue
    if a in asg:
        if rec.get(a) == "PASS":
            new.append({"entry": a, "cave": asg[a]["cave"],
                        "cave_len": asg[a]["cave_len"]})
            end = int(asg[a]["cave"], 16) + asg[a]["cave_len"]
            placed_caves_end = max(placed_caves_end, end)
        continue
    new.append(x)
    placed_caves_end = max(placed_caves_end,
                            int(x["cave"], 16) + x["cave_len"])
have = {x["entry"] for x in new}
for a, v in rec.items():
    if v == "PASS" and a not in have and a not in asg:
        raise SystemExit("recovery passer not in assignment: " + a)
assert "0x0828f5bc" in have, "f5bc missing from rescue"
f5 = [x for x in new if x["entry"] == "0x0828f5bc"][0]
assert f5["cave"] == "0x838fc08", f5
for a, r in sorted(RELOC.items()):
    assert a not in have, a
    new.append(r)
    placed_caves_end = max(placed_caves_end,
                            int(r["cave"], 16) + r["cave_len"])
json.dump(new, open(OUT / "rescue-b2s.json", "w"), indent=1)

allow = json.loads((OZ / ".." / ".." / "tools/jv4/"
                    "inspan-allowlist.json").read_text())
new_allow = [a for a in allow if a not in inspan_fail
             and a not in OUT_ADDRS and a not in RELOC]
json.dump(new_allow, open(OUT / "allowlist-b2s.json", "w"),
          indent=1)
# EXT convention per RESULTS-OZ-P3B2S s5: their printed EXT
# 0x495F8 for highest cave end 0x83905F8 implies the standing
# segment end 0x8347000; EXT grows by the cave-end delta.
ext = placed_caves_end - 0x8347000
print("rescue entries", len(new), "(was", len(rescue), ")")
print("allowlist", len(new_allow), "(was", len(allow), ")")
print("step2 in-span FAIL removed:", sorted(inspan_fail))
print("w7 relocated in:", sorted(RELOC))
print("w7 out:", sorted(OUT_ADDRS))
print("highest cave end", hex(placed_caves_end), "EXT", ext,
      hex(ext))
