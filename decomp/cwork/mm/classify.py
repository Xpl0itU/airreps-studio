#!/usr/bin/env python3
"""Task MM classification + payload builder.

Classes (per the MM brief):
  CONFIRMED        both recipes agree with the standing (for a C
                   standing: current-route verdict C-semantic, 0
                   failures, full block coverage; for an asm stay:
                   the candidate does not earn promotion on the
                   current route). No payload row.
  RECIPE-DEPENDENT the verdict is obtainable only under one
                   recipe: the recorded-config leg cannot be run
                   on the current route while the standard leg
                   disagrees with the standing, or the current
                   route yields no comparable cases at all (the
                   standing is measurable only under its era
                   recipe). Payload row annotates the standing
                   with its recipe binding; form unchanged.
  CORRECTED        the standing is wrong under both recipes:
                   FAIL (failures > 0) against a C standing ->
                   demotion row; coverage-partial (0 failures)
                   against a full-coverage C standing -> caveat
                   restatement row (form unchanged, the KQ shape);
                   full C-semantic pass against an asm stay ->
                   promotion row.
  UNRESOLVED       no verdict could be taken (timeout / route
                   error with no second leg). No payload row;
                   standing untouched, named in RESULTS.

'Both recipes': leg A = recorded build, leg B = standard build
gcc13@-Os; where A == B the single run serves both and the era
measurement recorded by the source tranche is the second
witness. For HG records the recorded-recipe witness is HG's own
sweep+toggle pair (era-tranche config on the corrected chain).
"""
import json
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
POP = json.loads((HERE / "population.json").read_text())
SUPP = json.loads((HERE / "rows-supplementary.json").read_text())
BORROWED = json.loads((HERE / "borrowed-candidates.json").read_text())
FAIL_DETAIL = SUPP.get("fail_details", {})

rows = {}
for line in (HERE / "rows.jsonl").read_text().splitlines():
    if line.strip():
        r = json.loads(line)
        rows[r["address"]] = r


def mm_leg(e):
    """The record's current-route measurement: dict with verdict
    fields, or an outcome marker."""
    addr = e["address"]
    if addr in SUPP and "verdict" in SUPP[addr]:
        s = SUPP[addr]
        return {"outcome": "verdict", "verdict": s["verdict"],
                "comparable": s["comparable"],
                "failures": s["failures"],
                "blocks_covered": s["blocks_covered"],
                "blocks_total": s["blocks_total"],
                "driver": s["driver"]}
    r = rows.get(addr)
    if r is None:
        return {"outcome": "missing"}
    legs = r["legs"]
    leg = legs.get(e["recorded_build"]) or legs.get("gcc13@-Os")
    if leg is None:
        return {"outcome": "missing"}
    if leg.get("outcome") != "verdict" and "gcc13@-Os" in legs:
        # recorded-config leg could not be executed (route error);
        # the standard-config leg is the measurement, the recorded
        # leg's error is a separate witness (0x08238184's shape).
        alt = dict(legs["gcc13@-Os"])
        alt["recorded_leg_outcome"] = leg.get("outcome")
        return alt
    return leg


def fmt(leg):
    if leg.get("outcome") != "verdict":
        return leg.get("outcome", "missing")
    return (f"{leg['verdict']}, {leg['comparable']} comparable, "
            f"{leg['failures']} failures, blocks "
            f"{leg['blocks_covered']}/{leg['blocks_total']}")


def full_pass(leg):
    return (leg.get("outcome") == "verdict"
            and leg.get("verdict") == "C-semantic"
            and leg.get("failures") == 0
            and leg.get("blocks_covered") == leg.get("blocks_total")
            and (leg.get("blocks_total") or 0) > 0)


def classify(e):
    addr = e["address"]
    standing = e.get("standing")
    leg = mm_leg(e)
    oc = leg.get("outcome")
    if addr == "0x081fcf2c":
        return ("keep-rule-case", None,
                "not a standing classification; see the keep-rule "
                "recommendation in RESULTS-MM")
    if oc != "verdict":
        return ("UNRESOLVED", None,
                f"no verdict taken on the current route ({oc}); "
                f"standing untouched")
    v = leg["verdict"]
    if standing in ("C-semantic", "C-byte"):
        if full_pass(leg):
            return ("CONFIRMED", None,
                    f"current route reproduces the standing "
                    f"exactly: {fmt(leg)}")
        if v == "coverage-partial" and leg["failures"] == 0:
            verdict = (
                f"RESTATE {standing} WITH COVERAGE-PARTIAL CAVEAT "
                f"(Task MM recipe-sensitivity re-certification): "
                f"the standing candidate passes every comparable "
                f"case on the current standard route "
                f"(fw_opt_driver, {e['recorded_build']}) — "
                f"{fmt(leg)} — but the current case set does not "
                f"exercise all blocks, so the era full-coverage "
                f"claim is not re-certified. The shortfall is "
                f"coverage only (0 failures); the code is not "
                f"impugned. Form unchanged.")
            return ("CORRECTED", {"census_row": True,
                                   "source": e.get("source"),
                                   "form": standing,
                                   "verdict": verdict},
                    f"coverage-partial on the current route: "
                    f"{fmt(leg)}")
        if v == "FAIL":
            if addr == "0x08238184":
                verdict = (
                    "RESTATE C-byte WITH RECIPE BINDING (Task MM): "
                    "this standing is valid only under its "
                    "recorded configs (byte-identical: clang-sys"
                    "@-Os/-O2/-O1, llvm-et@-Os/-O2/-O1, per the "
                    "standing proof). Re-certification on the "
                    "current route: the recorded build "
                    "llvm-et@-Os cannot be built through the "
                    "route (its clang rejects the chain's "
                    "GCC-only flag "
                    "'-fno-isolate-erroneous-paths-dereference' "
                    "at the baseline compile — reproduces Task "
                    "MF's recorded error exactly), and under the "
                    "standard build gcc13@-Os the candidate "
                    "measures FAIL (1 comparable, 27 failures, "
                    "blocks 1/1). The C-byte claim under its "
                    "named configs is unrefuted — no current "
                    "route can execute those configs through "
                    "the formed chain — but no re-certification "
                    "under any other recipe exists or should be "
                    "inferred. Form unchanged.")
                return ("RECIPE-DEPENDENT",
                        {"census_row": True,
                         "source": e.get("source"),
                         "form": "C-byte", "verdict": verdict},
                        "recorded config unbuildable through the "
                        "route; standard-config leg FAILs; standing "
                        "is config-scoped by its own proof")
            fd = FAIL_DETAIL.get(addr, "r0 differs")
            verdict = (
                f"CORRECTION — DEMOTE to asm (Task MM recipe-"
                f"sensitivity re-certification): the standing "
                f"candidate FAILS re-adjudication on the current "
                f"standard route (fw_opt_driver, daemon chain, "
                f"{e['recorded_build']}): {fmt(leg)}; first "
                f"failure: {fd}. The failure count reproduces "
                f"the source tranche's own baseline measurement "
                f"where one exists (see RESULTS-MM §3). The "
                f"standing does not reproduce under the current "
                f"recipe and no second recipe supports it.")
            return ("CORRECTED", {"census_row": True,
                                   "source": e.get("source"),
                                   "form": "asm",
                                   "verdict": verdict},
                    f"FAIL on the current route: {fmt(leg)}")
        if v == "no-comparable":
            verdict = (
                f"RESTATE {standing} WITH RECIPE BINDING "
                f"(Task MM): on the current standard route "
                f"(fw_opt_driver, {e['recorded_build']}) the "
                f"record yields no comparable cases at all "
                f"({fmt(leg)}) — the route's case generation "
                f"produces nothing measurable for this entry, "
                f"so the standing is neither confirmed nor "
                f"contradicted by the current recipe; it rests "
                f"on its era recipe alone and must be read as "
                f"recipe-bound. Form unchanged.")
            return ("RECIPE-DEPENDENT",
                    {"census_row": True, "source": e.get("source"),
                     "form": standing, "verdict": verdict},
                    f"no-comparable on the current route: "
                    f"{fmt(leg)}")
        return ("UNRESOLVED", None, f"unclassified verdict {v}")
    # asm stay
    if full_pass(leg):
        src = e.get("source")
        sha = BORROWED.get(addr, {}).get("sha256")
        verdict = (
            f"PROMOTE C-semantic (Task MM recipe-sensitivity "
            f"re-certification): the era candidate passes on "
            f"both recipes — HG's era-config sweep measured "
            f"C-semantic in both toggle arms, and the current "
            f"standard route (fw_opt_driver, "
            f"{e['recorded_build']}) measures {fmt(leg)}. The "
            f"asm stay rested on era-chain verdicts that neither "
            f"recipe reproduces. Candidate source "
            f"{src} (sha256 {sha}); the file currently exists "
            f"only in the shared tree's uncommitted stratum and "
            f"must be staged by the integrating task.")
        return ("CORRECTED", {"census_row": True, "source": src,
                               "form": "C-semantic",
                               "verdict": verdict},
                f"candidate passes both recipes: {fmt(leg)}")
    return ("CONFIRMED", None,
            f"stay stands: the candidate does not earn promotion "
            f"on the current route ({fmt(leg)})")


out = {}
payload = {}
for e in POP["records"]:
    cls, row, why = classify(e)
    out[e["address"]] = {"class": cls, "standing": e.get("standing"),
                         "sources": e["sources"], "why": why,
                         "mm": mm_leg(e)}
    if row is not None:
        payload[e["address"]] = row

(HERE / "classification.json").write_text(json.dumps(out, indent=1))
(DECOMP / "cwork" / "adjudication-mm.json").write_text(
    json.dumps(payload, indent=1))

from collections import Counter
print("classes:", dict(Counter(v["class"] for v in out.values())))
print("payload rows:", len(payload))
by = {}
for a, v in out.items():
    for s in v["sources"]:
        by.setdefault(s, Counter())[v["class"]] += 1
for s in sorted(by):
    print(s, dict(by[s]))
print("demotions:", [a for a, r in payload.items()
                     if r.get("form") == "asm"])
print("promotions:", [a for a, r in payload.items()
                      if r.get("form") == "C-semantic"
                      and out[a]["standing"] == "asm"])
print("unresolved:", [a for a, v in out.items()
                      if v["class"] == "UNRESOLVED"])
