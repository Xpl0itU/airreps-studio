#!/usr/bin/env python3
"""OZ P3-B2S: amend p3b1/population.json with B2S outcomes.
placed + out = 666, zero unexplained; every placed record
carries form_of_record. Run after the rebuild + closing
check (closing-check.json must exist; recovery records whose
closing identity failed are excluded by the caller via
--exclude addr,...)."""
import json, sys
from pathlib import Path

OZ = Path(__file__).resolve().parents[1]
OUT = OZ / "p3b2s"
pop = json.loads((OZ / "p3b1/population.json").read_text())
exclude = set()
if len(sys.argv) > 2 and sys.argv[1] == "--exclude":
    exclude = set(sys.argv[2].split(","))

reg = {}
for f in sorted(OUT.glob("regate-*.json")):
    d = json.loads(f.read_text())
    reg[d["addr"]] = d
rec = {}
for f in sorted(OUT.glob("rec190-*.json")):
    d = json.loads(f.read_text())
    rec[d["addr"]] = d
asg = {a["entry"]: a for a in
       json.loads((OUT / "recovery-assignment.json").read_text())}
bc = {m["addr"]: m for m in
      json.loads((OUT / "bytecheck.json").read_text())}
bci = json.loads((OUT / "bytecheck-inspan.json").read_text())
closing = json.loads((OUT / "closing-check.json").read_text())

inspan_fail = {a for a, d in reg.items()
               if d.get("route") == "in-span"
               and d["verdict"] == "FAIL"}
noblob = {"0x0828bc80", "0x08294ecc"}

records = []
out_list = []
out_addrs = {r["address"] for r in pop["out_with_blocker"]}
for r in pop["records"]:
    a = r["address"]
    r = dict(r)
    if a in inspan_fail:
        g = reg[a].get("gate") or {}
        fn = reg[a].get("fndiff") or {}
        out_list.append({
            "address": a, "former_route": "in-span",
            "blocker": "B2S step 2: build-form re-gate FAIL "
                       "(gate comparable %s/%s, failures %s, "
                       "verdict %s; fn_diff %s, joint %s) — "
                       "packaged .text section is not the gated "
                       "port; out, entry reverts to stock" % (
                           g.get("comparable"),
                           reg[a]["baseline"]["comparable"],
                           g.get("failures"), g.get("verdict"),
                           fn.get("verdict"),
                           fn.get("joint_fail_ab")),
            "worklist_state": r.get("worklist_state")})
        continue
    if a in noblob:
        r["form_of_record"] = "none in segment — build report " \
            "not_placed (contained alternate / module-" \
            "superseded); entry is stock residue in the " \
            "packaged segment"
    elif a in reg and reg[a]["verdict"] == "PASS":
        r["form_of_record"] = "build-form (segment-extracted " \
            "bytes re-gated, B2S step 2 PASS)"
    elif r["route"] == "in-span":
        r["form_of_record"] = "gate-form (byte-identical to " \
            "gate compile, B2S step 1)"
    elif (bc.get(a) or {}).get("status") == "no_gate_account":
        r["form_of_record"] = "JV4 gate form (JV4 relocation " \
            "gates, branch jv4; no OZ account — B2S step 1)"
    else:
        r["form_of_record"] = "gate-form (byte-identical to " \
            "gate compile, B2S step 1)"
    r["v8_segment_b2s"] = "placed"
    records.append(r)

recovery_placed = []
for a, d in sorted(rec.items()):
    if d["verdict"] != "PASS" or a in exclude:
        continue
    cl = closing.get(a) or {}
    form = "gate-form (re-gated at fresh cave, B2S step 3)" \
        if cl.get("class", "").startswith("B") else \
        "build-form (segment-extracted bytes re-gated after " \
        "closing-check mismatch, B2S step 5)"
    recovery_placed.append({
        "address": a, "cave": asg[a]["cave"],
        "cave_len": asg[a]["cave_len"],
        "evidence": "RESULTS-OZ-P3B2S s3 + decomp/cwork/oz/"
                    "p3b2s/rec190-%s.json" % a[2:],
        "recipe": d["build_used"], "route": "extended",
        "set": "p3b2s-recovery", "form_of_record": form,
        "v8_segment_b2s": "placed-extended"})
records.extend(recovery_placed)

placed_addrs = {r["address"] for r in records}
for r in pop["out_with_blocker"]:
    a = r["address"]
    if a in placed_addrs:
        continue  # recovered
    if a in rec and rec[a]["verdict"] == "PASS" and a in exclude:
        r = dict(r)
        r["blocker"] = "B2S step 5: closing byte-check " \
            "identity failed and build-form re-gate did not " \
            "close it; stays out"
    elif a in rec:
        g = rec[a].get("gate") or {}
        fn = rec[a].get("fndiff") or {}
        r = dict(r)
        r["b2s_recovery"] = "re-gated at fresh cave %s: FAIL " \
            "(gate comparable %s/%s, failures %s, verdict %s; " \
            "fn_diff %s, joint %s)" % (
                asg[a]["cave"], g.get("comparable"),
                rec[a]["baseline"]["comparable"],
                g.get("failures"), g.get("verdict"),
                fn.get("verdict"), fn.get("joint_fail_ab"))
    out_list.append(r)

pop["records"] = records
pop["out_with_blocker"] = out_list
pop["placed_population_count"] = len(records)
pop["out_count"] = len(out_list)
pop["check"] = len(records) + len(out_list)
by_route = {}
for r in records:
    by_route[r["route"]] = by_route.get(r["route"], 0) + 1
pop["by_route"] = by_route
pop["build_outcomes_b2s"] = {
    "step2_relocated_pass": 33, "step2_inspan_fail_out": 9,
    "step3_recovery_pass": len(recovery_placed),
    "step3_recovery_fail": sum(1 for d in rec.values()
                               if d["verdict"] == "FAIL"),
    "closing_check": "%d/%d" % (
        sum(1 for v in closing.values() if v["ok"]),
        len(closing)),
}
assert pop["check"] == 666, pop["check"]
json.dump(pop, open(OZ / "p3b1/population.json", "w"), indent=1)
print("placed", len(records), "out", len(out_list),
      "check", pop["check"], "by_route", by_route)
