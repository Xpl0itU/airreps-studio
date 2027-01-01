#!/usr/bin/env python3
"""OZ P3-B1 population assembly from machine sources only."""
import csv, glob, json, os
OZ = "decomp/cwork/oz"
def J(p):
    with open(p) as f: return json.load(f)
def N(a): return "0x%08x" % int(a, 16)

pop = {}   # addr -> entry
def add(addr, route, cave, recipe, evidence, source_set):
    a = N(addr)
    if a in pop:
        pop[a].setdefault("also_cleared_by", []).append(
            {"set": source_set, "route": route, "cave": cave})
        return
    pop[a] = {"address": a, "route": route, "cave": cave,
              "recipe": recipe, "evidence": evidence, "set": source_set}

# --- JV4 v7 placed (170) + B-only tier2 ---
pa = J("decomp/cwork/jv4/placed-a.json")
for e in pa["in_span"]:
    add(e["addr"], "in-span", None,
        {"rs": e.get("rs_recipe"), "c": e.get("c_recipe")},
        "RESULTS-JV4.md / placed-a.json (branch jv4)", "jv4-v7")
for e in pa["relocated"]:
    add(e["addr"], "in-segment-relocated", e.get("cave"),
        {"rs": e.get("rs_recipe"), "c": e.get("c_recipe")},
        "RESULTS-JV4.md / placed-a.json (branch jv4)", "jv4-v7")
pb = J("decomp/cwork/jv4/placed-b.json")
a_addrs = {N(e["addr"]) for e in pa["in_span"] + pa["relocated"]}
for grp in ("in_span", "relocated"):
    for e in pb[grp]:
        if N(e["addr"]) not in a_addrs:
            add(e["addr"], "extended", e.get("cave"),
                {"rs": e.get("rs_recipe"), "c": e.get("c_recipe")},
                "RESULTS-JV4.md artefact B (Tier-2 0x082a13e4)", "jv4-v7-Bonly")

# --- OZ account-based clears ---
def account_cleared(d):
    if not isinstance(d, dict) or "addr" not in d: return False
    if d.get("gate_exact_hold") is not True: return False
    fd = d.get("fndiff") or {}
    return fd.get("verdict") == "IDENTICAL" and not fd.get("joint_fail_ab")

def recipe_of(d):
    b = (d.get("build_used") or "standing")
    return b

inseg_dirs = ["p1ab", "p1c", "p1e", "p1g"]
ext_dirs = ["p1j", "p1j2", "p1j3", "p1j4", "p1j5", "p1j6", "p1j7"]
for dname in inseg_dirs + ext_dirs:
    route = "in-segment-relocated" if dname in inseg_dirs else "extended"
    rep = {"p1ab": "RESULTS-OZ-P1AB-gates.md", "p1c": "RESULTS-OZ-P1C.md",
           "p1e": "RESULTS-OZ-P1E-gates.md", "p1g": "RESULTS-OZ-P1G.md"}.get(
               dname, "RESULTS-OZ-%s.md" % dname.upper())
    for f in sorted(glob.glob(f"{OZ}/{dname}/account-*.json")):
        if "control" in f: continue
        d = J(f)
        if account_cleared(d):
            add(d["addr"], route, d.get("cave"), recipe_of(d),
                f"{rep} + {f}", dname)
# L-fix verify files (supersede shard FAILs)
for f in sorted(glob.glob(f"{OZ}/p1l*/verify-*.json")):
    d = J(f)
    acc = d.get("acceptance") or {}
    rg = d.get("reloc_gate") or {}
    rf = d.get("reloc_fndiff") or {}
    ok = (rg.get("failures") == 0 and rf.get("verdict") == "IDENTICAL")
    if ok:
        add(d["addr"], "extended", d.get("cave"), "see verify file",
            f"RESULTS-OZ-P1L* + {f}", os.path.basename(os.path.dirname(f)))
# P1H verify
for f in sorted(glob.glob(f"{OZ}/p1h/verify-*.json")):
    d = J(f)
    add(d["addr"] if "addr" in d else "0x" + os.path.basename(f)[7:-5],
        "in-segment-relocated", d.get("cave"), "see verify file",
        f"RESULTS-OZ-P1H.md + {f}", "p1h")
# P3-LEDGER: 081ec024 unconditional exact-hold at cave 08341f16
add("0x081ec024", "in-segment-relocated", "0x08341f16", "NY rs=json c=o2",
    "RESULTS-OZ-P3LEDGER.md (restated baseline 29, unconditional exact-hold)",
    "p3ledger")
# P2A: 081ce4d0 via RAM model (cave from p1g account / p2a oagate log)
add("0x081ce4d0", "in-segment-relocated", "0x08326f62", "NY rs=o3 c=o2",
    "RESULTS-OZ-P2A.md s2 (RAM model exact-hold, cave per p2a/oagate log)",
    "p2a")
# P3-INC-A: 0828f5bc extended shard-5 cave
add("0x0828f5bc", "extended", "0x8375260", "NY rs=json c=o2",
    "RESULTS-OZ-P3INCA.md + p3inca/account.json", "p3inca")
# P3-INC-B: cleared = assignment entries whose account cleared
incb_assign = {N(e["entry"]): e for e in J(f"{OZ}/p3incb/ext-assignment-incb.json")}
incb_cleared, incb_partial = [], []
for f in sorted(glob.glob(f"{OZ}/p3incb/account-*.json")):
    if "control" in f: continue
    d = J(f)
    (incb_cleared if account_cleared(d) else incb_partial).append(N(d["addr"]))
for a in incb_cleared:
    e = incb_assign.get(a, {})
    add(a, "extended", e.get("cave"), e.get("build"),
        f"RESULTS-OZ-P3INCB.md + {OZ}/p3incb/account-{a[2:]}.json", "p3incb")

# --- worklist (495) + reconciliation vs 666 ---
rows = list(csv.DictReader(open(f"{OZ}/oz-worklist-raw.csv")))
worklist = [N(r["address"]) for r in rows]
pool666 = sorted(set(a_addrs) | {"0x082a13e4"} | set(worklist))
assert len(pool666) == 666, len(pool666)

# P2A/P2B validated-but-no-gated-cave (fn_diff RAM model only)
p2_no_cave = {
 "0x0823ca1c": "RESULTS-OZ-P2A.md s3 FIXED-population (RAM model IDENTICAL 234); no relocated-gate cave on file",
 "0x0825d514": "RESULTS-OZ-P2A.md s3 FIXED-population (RAM model IDENTICAL 233); no relocated-gate cave on file",
 "0x0823cce8": "RESULTS-OZ-P2A.md s3 validated-with-residue (1 joint-fail corpus a); no cave",
 "0x081d014c": "RESULTS-OZ-P2A.md s4 formed-state validated IDENTICAL 97/97 (OY); no cave in OZ files",
 "0x082aeb40": "RESULTS-OZ-P2A.md s4 formed-state validated IDENTICAL 210/210 (OY); no cave in OZ files",
 "0x08294340": "RESULTS-OZ-P2A.md s4 formed-state validated (RAM model 205 comparable); no cave in OZ files",
 "0x082827a8": "RESULTS-OZ-P2B.md FIXED with named residue (comparable 20/215); no relocated-gate cave on file",
 "0x082d901c": "RESULTS-OZ-P2B.md FIXED (IDENTICAL); no relocated-gate cave on file",
 "0x082deafc": "RESULTS-OZ-P2B.md FIXED (IDENTICAL); no relocated-gate cave on file",
 "0x082dec90": "RESULTS-OZ-P2B.md FIXED (IDENTICAL); no relocated-gate cave on file",
 "0x08309870": "RESULTS-OZ-P2B.md FIXED (IDENTICAL); no relocated-gate cave on file",
 "0x0833b188": "RESULTS-OZ-P2B.md FIXED (IDENTICAL); no relocated-gate cave on file",
}
for a, ev in p2_no_cave.items():
    if a not in pop:
        pop[a] = {"address": a, "route": "validated-no-cave",
                  "cave": None, "recipe": None, "evidence": ev,
                  "set": "p2ab-nocave"}

named_out = {
 "0x082d4b00": "fail-closed blocker (corpus comparable 0; P2A s4 veneer chain)",
 "0x081cee80": "formed-data termination (table walk does not terminate in formed corpora; P2A s2)",
 "0x082d5550": "coverage class (task charter; not cleared in any RESULTS)",
 "0x081d7d6e": "DISSOLVED into parent 0x081d7ba0 by P3-LEDGER — no longer a record",
}
for a in incb_partial:
    named_out.setdefault(a, "P3-INC-B coverage-partial (RESULTS-OZ-P3INCB.md)")

out = {}
for a in pool666:
    if a in pop: continue
    out[a] = named_out.get(a, "no clearing evidence in any RESULTS read by this assembly (worklist validation_state in population.json:worklist_states)")
wl_states = {N(r["address"]): r["validation_state"] for r in rows}

# overlap JV4-relocated vs Block-4 extended: records in pop whose
# also_cleared_by shows both
overlaps = {a: e["also_cleared_by"] for a, e in pop.items()
            if "also_cleared_by" in e}
doc = {
 "label": "v8 (OZ P3-B1 population; segment-level, packaging is B2)",
 "pool_total": 666,
 "pool_derivation": "170 JV4 placed-a + 1 B-only (0x082a13e4) + 495 oz-worklist rows",
 "placed_population_count": len(pop),
 "out_count": len(out),
 "check": len(pop) + len(out),
 "by_route": {},
 "records": [pop[a] for a in sorted(pop)],
 "out_with_blocker": [{"address": a, "blocker": out[a],
                       "worklist_state": wl_states.get(a)} for a in sorted(out)],
 "jv4_vs_block4_overlap": overlaps,
 "p2_validated_no_cave": sorted(p2_no_cave),
 "incb_partial_out": sorted(incb_partial),
 "worklist_states": wl_states,
 "modules": ["MagicPairing (Rust module, carried as JV4)",
             "NR double-connection fix (cluster .S byte-form, carried as JV4)"],
}
from collections import Counter
doc["by_route"] = dict(Counter(e["route"] for e in pop.values()))
json.dump(doc, open(f"{OZ}/p3b1/population.json", "w"), indent=1, sort_keys=True)
print(json.dumps({k: doc[k] for k in ("placed_population_count", "out_count", "check", "by_route")}, indent=1))
print("overlaps:", len(overlaps), sorted(overlaps)[:20])
print("incb cleared/partial:", len(incb_cleared), len(incb_partial))
