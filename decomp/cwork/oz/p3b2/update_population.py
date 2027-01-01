#!/usr/bin/env python3
"""OZ P3-B2: amend p3b1/population.json with B2 outcomes.
- Δ5 correction: the 9 PULLED records leave the placed set
  (verify acceptance FAIL, sources reverted — RESULTS-OZ-P3B2 s1).
- Extended block build refusals (from the final build report)
  leave the placed set with their build mechanism as blocker.
- 0x0833fa28 (link ABI) and 0x0827cbd8 (thunk orphaned into the
  NR cluster span) leave with their mechanisms.
- Leftover gates: group (a) 12 and group (b) failers leave with
  their gate signatures; group (b) passers move to extended
  route at their new caves.
Result must satisfy placed + out = 666, zero unexplained."""
import json
from pathlib import Path

OZ = Path("decomp/cwork/oz")
pop = json.loads((OZ / "p3b1/population.json").read_text())
report = json.loads(Path(
    "decomp/build/segment/865-custom/report.json").read_text())
oa = report["oa_rescue"]
refused = {r["addr"]: r["reason"] for r in oa["refused"]}
placed_oa = {p["addr"] for p in oa["placed"]}
asg = {r["entry"]: r for r in json.loads(
    (OZ / "p3b2/leftover-assignment.json").read_text())}
import glob
acc = {}
for f in glob.glob(str(OZ / "p3b2/account-*.json")):
    d = json.loads(Path(f).read_text())
    acc[d["addr"]] = d

PULLED9 = ["0x081ce548", "0x081cef04", "0x08202eb8", "0x08204fc4",
           "0x082954dc", "0x082de568", "0x081d4768", "0x08279960",
           "0x08266534"]
SPECIAL = {
    "0x0833fa28": "extended block build refusal: segment link "
                  "fails — object uses VFP register arguments "
                  "(eabihf, f32 in source) vs the segment's "
                  "soft-float link (arm-none-eabi-ld error, "
                  "RESULTS-OZ-P3B2 s2)",
    "0x082aeae2": "contained-entry guard refusal on this tree "
                  "(PH-fixed guard): audited span contains census "
                  "entry 0x082aeb40, referenced from outside the "
                  "span — refused in B1 s3 and again in the B2 "
                  "build; TRUNCATE did not rescue (RESULTS-OZ-P3B1 "
                  "s3, RESULTS-OZ-P3B2 s2)",
    "0x083652c8": "contained-entry guard refusal on this tree: "
                  "audited span contains census entry 0x08365380, "
                  "referenced from outside at 0x8351006 — refused "
                  "in B1 s3 and again in the B2 build "
                  "(RESULTS-OZ-P3B1 s3, RESULTS-OZ-P3B2 s2)",
    "0x0827cbd8": "extended block build refusal: entry-thunk "
                  "section orphaned to the segment end — the "
                  "stock entry lies inside the hooked app "
                  "cluster (0x08278000) span, so no thunk can be "
                  "placed at the entry (RESULTS-OZ-P3B2 s2)",
}

records = {r["address"]: r for r in pop["records"]}
out = {o["address"]: o for o in pop["out_with_blocker"]}


def move_out(addr, blocker):
    r = records.pop(addr, None)
    out[addr] = {"address": addr, "blocker": blocker,
                 "worklist_state": pop["worklist_states"].get(addr),
                 "b2_former_route": (r or {}).get("route")}


for a in PULLED9:
    move_out(a, "PULLED (P1-L4/L5A/L6/L7): fix transcribed, "
                "sources reverted to pre-fix standing; verify "
                "acceptance FAIL, reloc_gate_exact_hold False — "
                "no gate evidence at placement standard "
                "(RESULTS-OZ-P3B2 s1, the Δ5 correction)")
for a, b in SPECIAL.items():
    move_out(a, b)
for a, d in acc.items():
    if d["verdict"] == "PASS":
        r = records[a]
        r["route"] = "extended"
        r["cave"] = asg[a]["cave"]
        r["cave_len"] = asg[a]["cave_len"]
        r["evidence"] = (r.get("evidence", "") +
                         f" + RESULTS-OZ-P3B2 s3 (leftover gate "
                         f"PASS at {asg[a]['cave']}, "
                         f"p3b2/account-{a[2:]}.json)")
        r["v8_segment"] = "placed-extended"
    else:
        g = d.get("gate") or {}
        fd = d.get("fndiff") or {}
        if d.get("gate_rc") == -1200 or d.get("fndiff_rc") == -1200:
            sig = "leftover gate leg hit the 1,200 s cap"
        else:
            sig = (f"leftover relocated gate at {asg[a]['cave']}: "
                   f"exact_hold {d.get('gate_exact_hold')} "
                   f"(comparable {g.get('comparable')}/"
                   f"{d['baseline']['comparable']}, failures "
                   f"{g.get('failures')}); fn_diff "
                   f"{fd.get('verdict')} joint {fd.get('joint_fail_ab')}")
        move_out(a, sig + " (RESULTS-OZ-P3B2 s3)")
# extended build refusals among the staged set
for a in sorted(refused):
    if a in records and records[a]["route"] == "extended":
        move_out(a, "extended block build refusal: " +
                 refused[a] + " (RESULTS-OZ-P3B2 s2)")
# mark placed dispositions
for r in records.values():
    if r["route"] == "extended":
        r["v8_segment"] = ("placed-extended" if r["address"]
                           in placed_oa else r.get("v8_segment"))
pop["records"] = [records[a] for a in sorted(records)]
pop["out_with_blocker"] = [out[a] for a in sorted(out)]
pop["placed_population_count"] = len(records)
pop["out_count"] = len(out)
pop["check"] = len(records) + len(out)
from collections import Counter
pop["by_route"] = dict(Counter(r["route"] for r in records.values()))
pop["label"] = ("v8 (OZ P3-B2 amended population; see "
                "RESULTS-OZ-P3B2.md)")
pop["build_outcomes_b2"] = {
    "segment_sha256": report["built_sha256"],
    "oa_placed": len(oa["placed"]), "oa_refused": len(oa["refused"]),
    "in_span_placed": len(report["rust_ports"]["placed"]),
    "confinement": report["stock_confinement"],
}
assert pop["check"] == 666, pop["check"]
json.dump(pop, open(OZ / "p3b1/population.json", "w"),
          indent=1, sort_keys=True)
print("placed", len(records), "out", len(out), "check",
      pop["check"], pop["by_route"])
