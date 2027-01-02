#!/usr/bin/env python3
"""PR-P1-W7: amend p3b1/population.json with the W7 rebuild
outcomes. placed + out = 666, zero unexplained.
Final: 573 placed / 93 out.
- B2 records: minus 9 step-2 in-span FAILs, minus 4 W7 audit
  OUTs (081cf064, 081e05d8, 08240a0c, 082eb4f2); the 9 W7
  audit-(b) relocations keep their record with route
  extended + w7 cave + gate-form-of-record.
- Recovery: latest rec190 verdict PASS (187, incl. W6's
  0828f5bc) minus 2 build-mechanics OUTs (0825f67c mp_hook
  conflict, 08230c26 module-contained thunk drop) = 185.
- 0828bc80 / 0828be94 / 08294ecc: build-report placed, no
  packaged Rust bytes (standing B2S anomaly class); closing
  check names them as the 3 unaccounted of 573."""
import json
from pathlib import Path

OZ = Path(__file__).resolve().parents[1]
OUT = OZ / "p3b2s"
pop = json.loads((OZ / "p3b1/population.json").read_text())

reg = {}
for f in sorted(OUT.glob("regate-*.json")):
    if "w" in f.name.split("-")[1]:
        continue
    d = json.loads(f.read_text())
    reg[d["addr"]] = d
inspan_fail = {a for a, d in reg.items()
               if d.get("route") == "in-span" and d["verdict"] == "FAIL"}
rec = {}
for f in sorted(OUT.glob("rec190-*.json")):
    d = json.loads(f.read_text())
    rec[d["addr"]] = d
asg = {a["entry"]: a for a in
       json.loads((OUT / "recovery-assignment.json").read_text())}
bc = {m["addr"]: m for m in
      json.loads((OUT / "bytecheck.json").read_text())}
closing = json.loads((OUT / "closing-check-w7.json").read_text())
W7OUT = {
    "0x081cf064": "PR-P1-W7 audit (c): lone tail-call span; "
                  "must not be truncate-placed in-span; OA "
                  "relocated gate at 0x8390658 FAIL on the "
                  "production daemon (gate comparable 0, 35 "
                  "failures; fn_diff IDENTICAL but joint_fail "
                  "97/97) - out, entry reverts to stock",
    "0x081e05d8": "PR-P1-W7 audit (b): audited 364 B > census "
                  "span 230 B, overshoot holds unguarded entry "
                  "0x081e06d8; OA relocated gate at 0x8390cb8 "
                  "coverage-partial (86/105, blocks 5/20), "
                  "fn_diff IDENTICAL 222 joint 0 - out",
    "0x08240a0c": "PR-P1-W7 audit (b): audited 80 B > census "
                  "span 52 B, overshoot holds unguarded entry "
                  "0x08240a44; OA relocated gate at 0x83918b8 "
                  "FAIL (comparable 0, 34 failures; fn_diff "
                  "IDENTICAL, joint_fail 97/97) - out",
    "0x082eb4f2": "PR-P1-W7 audit (b): audited 52 B > census "
                  "span 42 B, overshoot holds unguarded entry "
                  "0x082eb51c; OA relocated gate at 0x83942b8 "
                  "FAIL (gate no-comparable; fn_diff IDENTICAL "
                  "24, joint_fail 15) - out",
}
MECH_OUT = {"0x0825f67c", "0x08230c26"}
W7R = {}
for a, it in {x["entry"]: x for x in
              json.loads((OUT / "w7-assignment.json")
                         .read_text())}.items():
    if it.get("w7") == "audit-b-relocate":
        acc = json.loads((OUT / f"w7-{a[2:]}.json").read_text())
        if acc["verdict"] == "PASS":
            W7R[a] = it["cave"]
noblob = {"0x0828bc80", "0x08294ecc", "0x0828be94"}

records, out_list = [], []
for r in pop["records"]:
    a = r["address"]
    r = dict(r)
    if a in inspan_fail:
        out_list.append({
            "address": a, "former_route": "in-span",
            "blocker": "B2S step 2: build-form re-gate FAIL - "
                       "out, entry reverts to stock",
            "worklist_state": r.get("worklist_state")})
        continue
    if a in W7OUT:
        out_list.append({"address": a, "former_route": "in-span",
                         "blocker": W7OUT[a],
                         "worklist_state": r.get("worklist_state")})
        continue
    if a in W7R:
        r["route"] = "extended"
        r["cave"] = W7R[a]
        r["form_of_record"] = "OA relocated gate-form (PR-P1-W7 " \
            "audit-b relocation, w7 gate PASS at cave on the " \
            "production daemon)"
    elif a in noblob:
        r["form_of_record"] = "none in segment - build report " \
            "placed but no packaged Rust bytes (contained " \
            "alternate / module-superseded); entry is stock " \
            "residue in the packaged segment (standing B2S " \
            "anomaly class, named in the W7 closing check)"
    elif a in reg and reg[a]["verdict"] == "PASS":
        r["form_of_record"] = "build-form (segment-extracted " \
            "bytes re-gated, B2S step 2 PASS)"
    elif r["route"] == "in-span":
        r["form_of_record"] = "gate-form (byte-identical to " \
            "gate compile, B2S step 1)"
    elif (bc.get(a) or {}).get("status") == "no_gate_account":
        r["form_of_record"] = "JV4 gate form (JV4 relocation " \
            "gates, branch jv4; no OZ account - B2S step 1)"
    else:
        r["form_of_record"] = "gate-form (byte-identical to " \
            "gate compile, B2S step 1)"
    r["v8_segment_b2s"] = "placed"
    records.append(r)

recovery_placed = []
for a, d in sorted(rec.items()):
    if d["verdict"] != "PASS" or a in MECH_OUT:
        continue
    recovery_placed.append({
        "address": a, "cave": asg[a]["cave"],
        "cave_len": asg[a]["cave_len"],
        "evidence": "B2S step 3 / PR-P1-W5b/W6 re-gates on the "
                    "production daemon; p3b2s/rec190 accounts",
        "recipe": d["build_used"], "route": "extended",
        "set": "p3b2s-recovery",
        "form_of_record": "gate-form (re-gated at fresh cave)",
        "v8_segment_b2s": "placed-extended"})
records.extend(recovery_placed)
placed_addrs = {r["address"] for r in records}

for r in pop["out_with_blocker"]:
    a = r["address"]
    if a in placed_addrs:
        continue
    r = dict(r)
    if a == "0x0825f67c":
        r["blocker"] = "PR-P1-W7 build-mechanics: entry is an " \
            "mp_hook site; OA thunk entry dropped by the " \
            "overlap sweep, orphan thunk section breaks the " \
            "link - out (B2 also never oa-placed it)"
    elif a == "0x08230c26":
        r["blocker"] = "PR-P1-W7 build-mechanics: entry lies " \
            "inside the MagicPairing module region (owner " \
            "0x0822f300, module-c-source, span 8064 - PH audit " \
            "w7); OA thunk contained-dropped, orphan section " \
            "breaks the link - out"
    elif a in rec and rec[a]["verdict"] != "PASS":
        g = rec[a].get("gate") or {}
        fn = rec[a].get("fndiff") or {}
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
pop["build_outcomes_w7"] = {
    "population_restated": "573 placed / 93 out = 666",
    "w7_audit_a_ragate_pass": 9,
    "w7_audit_b_relocated_pass": 9,
    "w7_outs": sorted(W7OUT) + sorted(MECH_OUT),
    "closing_check": "%d/%d accounted, 3 named no-account "
                     "(0828bc80, 0828be94, 08294ecc)" % (
                         sum(1 for v in closing.values() if v["ok"]),
                         len(closing)),
    "ph_audit_class1": 0,
}
assert pop["check"] == 666, pop["check"]
assert len(records) == 573 and len(out_list) == 93, \
    (len(records), len(out_list))
json.dump(pop, open(OZ / "p3b1/population.json", "w"), indent=1)
print("placed", len(records), "out", len(out_list),
      "check", pop["check"], "by_route", by_route)
