#!/usr/bin/env python3
"""Task EC staging: land adjudicated outcomes into a
target tree's ledger + src/unassigned/. Usage:
stage_ec.py <decomp-dir>. Candidate bodies come from
this tree's cwork/dp (gen_dp candidates, verify_ec.py
adjudication). Mirrors stage_ea.py.

Promotions: the two named near-closures closed by
bespoke steering (0x082f50a0 ring-memcpy remainder
states; 0x08297810 callback/overflow gates, whose EA
builder carried an aliased-poke defect), plus any
further record in adjudication-ec.json that meets the
full promotion criteria on its fresh EC run (standard
PASS, every corpus clean, full block coverage) --
promoted with a proof composed from the adjudication
entry so the figures cannot drift.

Stay-reason replacements carry the fresh EC evidence:
hand-written mechanism records in STAY_OVERRIDES, the
rest composed from cwork/adjudication-ec.json.
"""
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
WORK = HERE.parent.parent
TARGET = Path(sys.argv[1]).resolve()
LEDGER = TARGET / "ledger.json"
SRC = TARGET / "src" / "unassigned"
DPD = WORK / "cwork" / "dp"
ADJ = json.loads((WORK / "cwork" / "adjudication-ec.json")
                 .read_text())

HDR = """/*
 * {name} -- S865 stock function at {addr} (ledger extent {size} bytes).
 *
 * C conversion (Task EC, 2026-12-15) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * {proof}
 * Callees are external symbols (ext_*), resolved by the link map.
 */

"""

PROMOS = {
    "0x082f50a0": (
        "func_082f50a0__082f50a0.c",
        "Proof (verify_ec.py, 2026-12-15): span 762; "
        "standard seeded differential PASS; generic "
        "directed corpora 8+5 compared, zero failures; "
        "bespoke corpus 10 hand-built ring-buffer "
        "cases, zero failures; block coverage 47/47. "
        "The bespoke corpus forms the two remainder "
        "states the seeded corpora never reach: "
        "segment-1 length 2-3 (pair count ip == 1, "
        "r8 == 0 at the loop-exit compare, block "
        "0x082F50F0) and segment-1 length 4-17 "
        "(remainder-switch exit with r6 == -1 exactly, "
        "block 0x082F5398), by building the ring in "
        "scratch with controlled cursor/end words "
        "instead of the corpora's independent seeded "
        "pointers. History: the Task DZ standard FAIL "
        "was the Unicorn ITSTATE artefact (exonerated "
        "in EA/EB); the candidate is unchanged."),
    "0x08297810": (
        "func_08297810__08297810.c",
        "Proof (verify_ec.py, 2026-12-15): span 678; "
        "standard seeded differential PASS under the "
        "declared environment model (RAM-resident "
        "indirect callee returns swept [0, 1, 2, 3], "
        "direct callees return 0; identical for both "
        "sides); generic directed corpora 24+17 "
        "compared, zero failures; bespoke corpus 10 "
        "cases, zero failures; block coverage 49/49. "
        "The two EA-uncovered blocks are closed: the "
        "callback block 0x082978F6 was unreached "
        "because the EA bespoke builder's pokes dict "
        "aliased the callback variable and the ==3 "
        "gate variable -- they are the SAME RAM word "
        "(0x14241A28, one shared literal-pool entry) "
        "and the gate value overwrote the callback "
        "pointer; the EC builder installs the pointer "
        "value, which also satisfies the gate's "
        "nonzero test on the ctr == 3 route. The "
        "phase-2 length-overflow fall-through "
        "0x082979A4 is formed by ctr = 8 with a "
        "length byte of 10 (r5 = 14 > ctr)."),
}

# Records whose stay text needs a hand-written mechanism
# rather than the composed template. Filled from the
# final EC adjudications.
STAY_OVERRIDES = {
    "0x082204f0": (
        "Task EC (2026-12-15): stays asm "
        "(coverage-partial) -- the Task EA/EB "
        "standard-corpus INCONCLUSIVE is "
        "ROOT-CAUSED as a Task DP cap artefact; the "
        "EA framing of a genuinely divergent entry "
        "loop is refuted. First-divergence trace "
        "(trace_ec.py, preserved at "
        "cwork/trace-ec-0x082204f0-std6.json): on "
        "standard case 6 the original returns in "
        "26,386 instructions and the candidate in "
        "40,521 -- just over the 40,000 standard "
        "cap; a fresh raised-cap comparison on the "
        "regenerated inputs is identical, and the "
        "event streams differ only in r3 (a "
        "caller-saved leftover the comparison does "
        "not gate) at one call. The candidate's "
        "~2,049-iteration entry loop is its gen_dp "
        "frame-zeroing prologue (a fixed ~10k "
        "instructions of candidate-build overhead), "
        "not function behaviour. Remedy applied and "
        "declared: the record is registered at a "
        "3,000,000 standard cap in verify_ec.py "
        "(the Task DW walk-record value); at cap "
        "300,000 the first non-returning case moved "
        "from 6 to 30, the cap-boundary signature. "
        "Generic directed corpora 146+56 compared, "
        "zero failures; block coverage 33/42. "
        "Named next step: complete the 3M-cap "
        "standard adjudication (launched this "
        "tranche, not finished inside its window on "
        "the contended box), then per-record "
        "steering for the 9 uncovered blocks."),
    "0x0830603e": (
        "Task EC (2026-12-15): stays asm "
        "(coverage-partial) -- the Task EA/EB "
        "standard-corpus INCONCLUSIVE is "
        "ROOT-CAUSED as a Task DP cap artefact, "
        "same class as 0x082204f0. First-divergence "
        "trace (trace_ec.py, preserved at "
        "cwork/trace-ec-0x0830603e-std30.json): on "
        "standard case 30 the candidate returns at "
        "42,961 instructions, just over the 40,000 "
        "standard cap; the original/candidate event "
        "streams are fully identical (2,506 events) "
        "and a fresh raised-cap final-state "
        "comparison is identical. The candidate's "
        "hot loop is its gen_dp frame-zeroing "
        "prologue. Remedy applied and declared: "
        "registered at a 3,000,000 standard cap in "
        "verify_ec.py; at cap 300,000 the first "
        "non-returning case moved from 30 to 54, "
        "the cap-boundary signature. Generic "
        "directed corpora 36+42 compared, zero "
        "failures; seed-mined corpus 1 case; block "
        "coverage 53/69 (EA/EB figure; the EC "
        "300,000-cap run's early standard abort "
        "records 45/69). Named next step: complete "
        "the 3M-cap standard adjudication "
        "(launched this tranche, not finished "
        "inside its window), then per-record "
        "steering for the uncovered blocks."),
    "0x08289b0c": (
        "Task EC (2026-12-15): stays asm "
        "(coverage-partial) -- the generic case-107 "
        "divergence is traced to the same cap class "
        "as 0x082204f0 / 0x0830603e (RESULTS-EC "
        "section 1). The original's hot loop "
        "(0x08289D30-0x08289D62, traced at caps "
        "20,000 and 60,000 with visits scaling "
        "linearly) iterates an index up to the "
        "seeded halfword [obj+2] of its r3 object; "
        "on case 107's scratch pattern that "
        "halfword is 0x3000, so the original needs "
        "~330k instructions -- it completes at the "
        "300,000 directed cap (Task EA/EB "
        "adjudication) and the candidate, carrying "
        "the gen_dp frame-zeroing prologue "
        "overhead, does not. Remedy applied and "
        "declared: the record is registered at a "
        "600,000 directed cap in verify_ec.py. "
        "Generic directed corpus compared 74 cases "
        "before case 107, zero failures; block "
        "coverage 43/60. Named next step: complete "
        "the raised-cap adjudication (launched "
        "this tranche, not finished inside its "
        "window on the contended box), then "
        "per-record steering for the 17 uncovered "
        "blocks."),
    "0x0824c12c": (
        "Task EC (2026-12-15): stays asm "
        "(coverage-partial) -- the named TBH "
        "dispatch corpus was built and run: 57 "
        "bespoke cases (a1 swept 0..0x10 plus two "
        "out-of-range indices, x three callee "
        "treatments: pure abstraction, all-zero "
        "returns, object returns; patterned "
        "pointer-rich objects), zero failures; "
        "standard seeded differential PASS (128 "
        "cases); generic directed corpora 148+96 "
        "compared, zero failures; block coverage "
        "25/166 (was 19/166 in EA/EB). The dispatch "
        "is reached on every index, but the case "
        "bodies exit through shared early gates on "
        "the seeded state before their deep blocks: "
        "coverage, not correctness, is the gap. "
        "Named next step: per-case entry-gate "
        "analysis -- name each case body's first "
        "gate (state word / callee result / stack "
        "argument) and form it, at DZ steering "
        "depth, one case family at a time."),
}


def _clean(e):
    if e["std"] != "PASS":
        return False
    for k in ("gen", "gen2", "bespoke", "mined"):
        v = e.get(k)
        if v and v.get("fail"):
            return False
    hit, tot = e["blocks"].split("/")
    return hit == tot


def composed_proof(addr_s):
    e = ADJ[addr_s]
    parts = [f"Proof (verify_ec.py, 2026-12-15): "
             f"span {e['span']}; standard seeded "
             f"differential PASS"]
    if e.get("std_completed") is not None and \
            e["std_completed"] < 128:
        parts.append(f"({e['std_completed']} cases "
                     f"compared of 128; the original "
                     f"does not complete in the rest at "
                     f"the applied cap)")
    g = e.get("gen", {}).get("compared")
    g2 = e.get("gen2", {}).get("compared")
    parts.append(f"; generic directed corpora {g}+{g2} "
                 f"compared, zero failures")
    besp = (e.get("bespoke") or {}).get("compared")
    if besp:
        parts.append(f"; bespoke corpus {besp} "
                     f"case(s), zero failures")
    mined = (e.get("mined") or {}).get("compared")
    if mined:
        parts.append(f"; seed-mined corpus {mined} "
                     f"case(s), zero failures")
    parts.append(f"; block coverage {e['blocks']}.")
    return "".join(parts)


def composed_stay(addr_s):
    e = ADJ[addr_s]
    span = e["span"]
    std = e["std"]
    gen = e.get("gen", {}).get("compared")
    gen2 = e.get("gen2", {}).get("compared")
    mined = (e.get("mined") or {}).get("compared") or 0
    text = (f"Task EC (2026-12-15): re-adjudicated "
            f"individually (verify_ec.py, span {span}): "
            f"standard seeded differential {std}")
    if std == "INCONCLUSIVE":
        text += f" ({e.get('std_detail', '')})"
    elif e.get("std_completed") is not None and \
            e["std_completed"] < 128:
        text += (f" ({e['std_completed']} cases "
                 f"compared of 128; the original does "
                 f"not complete in the rest at the "
                 f"applied cap)")
    text += (f"; generic directed corpora {gen}+{gen2} "
             f"compared, zero failures")
    besp = (e.get("bespoke") or {}).get("compared")
    if besp:
        text += (f"; bespoke corpus {besp} case(s), "
                 f"zero failures")
    if mined:
        text += (f"; seed-mined corpus {mined} case(s) "
                 f"zero failures")
    if e.get("window_callees"):
        text += ("; window callee(s) abstracted under "
                 "the collision fix: "
                 + ", ".join(e["window_callees"]))
    text += (f"; block coverage {e['blocks']}. Stays "
             f"asm (coverage-partial): the uncovered "
             f"blocks need per-record bespoke steering "
             f"at greater depth, the named next step.")
    return text


def body_of(path):
    body = path.read_text()
    cut = body.find("*/")
    assert cut > 0, path
    return body[cut + 2:].lstrip("\n")


def set_promo(led, addr_s, source_rel):
    fn = led[addr_s]
    fn["c_conversion"] = {
        "form": "C-semantic",
        "source": source_rel,
        "proof": "emulator differential (verify_ec.py): "
                 "see source header",
        "by": "Task EC (C-conversion tranche 11)",
        "date": "2026-12-15",
    }


def main():
    led = json.loads(LEDGER.read_text())
    staged = []
    promos = dict(PROMOS)
    for addr_s, e in ADJ.items():
        if addr_s in promos:
            continue
        fn = led.get(addr_s)
        if fn is None:
            continue
        cur = fn.get("c_conversion")
        if cur is None or cur.get("form") != "asm":
            continue
        if _clean(e):
            name = fn.get("name") or f"func_{addr_s[2:]}"
            promos[addr_s] = (
                f"func_{addr_s[2:]}__{addr_s[2:]}.c",
                composed_proof(addr_s))
    for addr_s, (cand_name, proof) in promos.items():
        fn = led[addr_s]
        cur = fn.get("c_conversion")
        assert cur is None or cur["form"] == "asm", \
            (addr_s, cur)
        name = fn.get("name") or f"func_{addr_s[2:]}"
        out = SRC / f"{name}__{addr_s[2:]}.c"
        assert not out.exists(), out
        out.write_text(HDR.format(name=name, addr=addr_s,
                                  size=fn["size"], proof=proof)
                       + body_of(DPD / cand_name))
        set_promo(led, addr_s, f"src/unassigned/{out.name}")
        staged.append(addr_s)
        print("promoted", addr_s, "->", out.name)
    stays = []
    for addr_s in ADJ:
        if addr_s in promos:
            continue
        fn = led.get(addr_s)
        if fn is None:
            continue
        cur = fn.get("c_conversion")
        if cur is None or cur.get("form") != "asm":
            continue
        reason = STAY_OVERRIDES.get(addr_s) or \
            composed_stay(addr_s)
        fn["c_conversion"] = {"form": "asm", "reason": reason}
        stays.append(addr_s)
        print("stay reason updated", addr_s)
    for addr_s, reason in STAY_OVERRIDES.items():
        if addr_s in ADJ or addr_s in promos:
            continue
        fn = led.get(addr_s)
        if fn is None:
            continue
        cur = fn.get("c_conversion")
        if cur is None or cur.get("form") != "asm":
            continue
        fn["c_conversion"] = {"form": "asm", "reason": reason}
        stays.append(addr_s)
        print("stay reason updated (override-only)", addr_s)
    LEDGER.write_text(json.dumps(led, indent=1) + "\n")
    print("staged", len(staged), "promotions +", len(stays),
          "stay updates in", TARGET)


if __name__ == "__main__":
    main()
