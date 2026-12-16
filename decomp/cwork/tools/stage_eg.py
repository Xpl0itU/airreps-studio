#!/usr/bin/env python3
"""Task EG staging: land adjudicated outcomes into a
target tree's ledger + src/unassigned/. Usage:
stage_eg.py <decomp-dir>. Candidate bodies come from
this tree's cwork/dp (gen_dp candidates; verify_eg.py
/ verify_eg3.py adjudication). Mirrors stage_ec.py.

Promotions: the two Task EE divergences root-caused
and closed (0x081e80fc harness callee-abstraction
re-entry; 0x082eca14 gen_band caller-memory zeroing
plus frame-base alignment) and the two synthesis-plus
-hand closures (0x082c1650, 0x0826bfb0) -- plus any
further record in adjudication-eg.json meeting the
full promotion criteria on its fresh EG run, promoted
with a proof composed from the adjudication entry.

Stay reasons carry the fresh EG evidence: hand-written
mechanism records in STAY_OVERRIDES, the rest composed
from cwork/adjudication-eg.json.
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
ADJ = json.loads((WORK / "cwork" / "adjudication-eg.json")
                 .read_text())

HDR = """/*
 * {name} -- S865 stock function at {addr} (ledger extent {size} bytes).
 *
 * C conversion (Task EG, 2026-12-16) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * {proof}
 * Callees are external symbols (ext_*), resolved by the link map.
 */

"""

PROMOS = {
    "0x081e80fc": (
        "func_081e80fc__081e80fc.c",
        "Proof (verify_eg.py, 2026-12-16): span 686; "
        "standard seeded differential PASS (128 cases); "
        "generic directed corpora 148+96 compared, zero "
        "failures; bespoke corpus 7 cases (the Task EE "
        "corpus), zero failures; block coverage 24/24. "
        "The Task EE bespoke divergence (candidate "
        "non-terminating loop) is ROOT-CAUSED as a "
        "harness callee-abstraction re-entry defect, "
        "not a candidate defect: the candidate's call "
        "to callee 0x081e84ac returns to an address "
        "that is itself a callee entry, and the old "
        "abstraction re-fired on the return arrival "
        "with the same stale LR (PC <- LR self-loop; "
        "the candidate burned the 300,000 cap at one "
        "PC while the original returns in 1,644 "
        "instructions). The fix (ArrivalTracker in "
        "itstate_fix.py, wired into all four runner "
        "chooks) abstracts an in-window callee visit "
        "only on a genuine call arrival. Task EE's "
        "named frame-slot hypothesis is refuted by "
        "audit: the original's [sp+0x24] store and "
        "reload map consistently to the candidate's "
        "_frame + 916. Regression: the exposed "
        "promoted population re-verified unchanged "
        "(adjudication-eg-sweep.json / -b.json)."),
    "0x082eca14": (
        "func_082eca14__082eca14.c",
        "Proof (verify_eg.py, 2026-12-16): span 670; "
        "standard seeded differential PASS; generic "
        "directed corpora 136+84 compared, zero "
        "failures; bespoke corpus 5 cases (the Task "
        "EE corpus), zero failures; block coverage "
        "23/23. The Task EE bespoke divergence is "
        "ROOT-CAUSED as two stacked harness/generator "
        "defects, not a candidate defect: (1) the "
        "candidate's _frame zeroing loop (gen_band) "
        "cleared the caller-memory region at and "
        "above FRAME_PAD, where the render model "
        "places the incoming stack arguments -- the "
        "candidate read its argH slot as 0 on every "
        "steering case and skipped the first "
        "0x82ec7f4 call (original: two calls, returns "
        "the second modelled value; candidate: one "
        "call). gen_band now zeroes only the "
        "function's own frame extent. (2) The "
        "candidate's compiled frame is displaced by "
        "the constant delta 0x428 against the render "
        "model, so caller-placed arguments land at "
        "displaced addresses; the record is "
        "adjudicated under the declared frame-base "
        "alignment (SP_SHIFT in verify_eg.py: the "
        "candidate runs with its stack base shifted "
        "by the delta, its final SP normalised "
        "before comparison). Regression: the exposed "
        "promoted population re-verified unchanged "
        "(adjudication-eg-sweep.json / -b.json)."),
    "0x082c1650": (
        "func_082c1650__082c1650.c",
        "Proof (verify_eg.py, 2026-12-16): span 666; "
        "standard seeded differential PASS; generic "
        "directed corpora 148+96 compared, zero "
        "failures; bespoke corpus 16 cases, zero "
        "failures; block coverage 39/39. The bespoke "
        "corpus is 14 steering-synthesis cases (Task "
        "ED tooling, first field use) reaching 16 of "
        "the 18 blocks the base ladder missed, plus "
        "2 hand-built cases closing the last two: "
        "both are gated by the 0x82d287c lookup's "
        "return (a named synthesis ceiling) -- one "
        "forms the returned node's link byte nonzero "
        "(0x082c18a4), the other returns a formed "
        "node whose +6 byte matches [r6+0x11] with "
        "0x82c0818 modelled nonzero (0x082c1800)."),
    "0x0826bfb0": (
        "func_0826bfb0__0826bfb0.c",
        "Proof (verify_eg.py, 2026-12-16): span 660; "
        "standard seeded differential PASS; generic "
        "directed corpora 148+96 compared, zero "
        "failures; bespoke corpus 19 cases, zero "
        "failures; block coverage 58/58. The bespoke "
        "corpus is 14 steering-synthesis cases "
        "reaching 14 of the 24 blocks the base ladder "
        "missed, plus 5 hand-built cases closing the "
        "remaining 10, all behind the r8 != 0 fork at "
        "0x0826c024 (r8 = entry r2; every synthesis "
        "case had r2 = 0): the product-table case "
        "(entry object halfword formed to 0x2027, "
        "present in the flash table at 0x0832c008; "
        "0x8282c98 nonzero) opens 0x0826c046/05e; "
        "the fallback chain (0x8282c98 zero, "
        "0x8282a20 nonzero, 0x8281af0 formed, "
        "0x8282cb4 returning the compared literal "
        "0x03fffff2) opens 0x0826c102/116/126/130; "
        "the counter case (object halfword 0x0c3f, "
        "counter at 0x142413fc formed to 99) opens "
        "0x0826c14a/15e; the two r6 == 0x0406 cases "
        "open 0x0826c18c and 0x0826c1fe."),
}

STAY_OVERRIDES = {
    "0x0824e3c8": (
        "Task EG (2026-12-16): stays asm "
        "(coverage-partial) -- re-adjudicated with "
        "the steering-synthesis corpus: standard "
        "seeded differential PASS (128 cases); "
        "generic directed corpora 148+96 compared, "
        "zero failures; block coverage 18/38. Of the "
        "17 synthesis cases, 15 form a LOCAL stack "
        "buffer (the byte at the original's "
        "[sp+0x34] == 1 steers the entry gate at "
        "0x0824e446): the candidate's locals are a "
        "private _frame array, zero-initialised at "
        "entry by construction (Task CO), so the "
        "formed local state is unrepresentable for "
        "the candidate and every such case diverges "
        "on frame placement alone (verified per "
        "case: orig r0 = 0x08339008, cand r0 = 4 via "
        "the fall-through gate). Those 15 cases are "
        "excluded from the bespoke corpus as "
        "original-only evidence (EXCLUDE in "
        "verify_eg.py); the remaining 2 compare "
        "clean. Named unblock: a frame-poke harness "
        "model that writes a case's formed local "
        "state into the candidate's _frame after "
        "its entry zeroing."),
    "0x082e87dc": (
        "Task EG (2026-12-16): stays asm "
        "(coverage-partial) -- steering synthesis "
        "reached 6 of the 12 uncovered blocks "
        "(bespoke corpus 6 cases, zero failures); "
        "standard seeded differential PASS; generic "
        "directed corpora 148+96 compared, zero "
        "failures; block coverage 11/17. The 6 "
        "residual blocks (0x082e88ac, 0x082e88de, "
        "0x082e88e8, 0x082e8902, 0x082e8906, "
        "0x082e890c) are gated on APSR flags set "
        "outside the analysed span: this record is "
        "a mid-function entry whose incoming flag "
        "state the harness does not form (the "
        "synthesiser's named ceiling, recorded per "
        "target in cwork/synth-eg/0x082e87dc.json). "
        "Named unblock: an entry-flag formation "
        "model for mid-function entries."),
    "0x08278ce0": (
        "Task EG (2026-12-16): stays asm "
        "(coverage-partial) -- first adjudication "
        "(EC queue remainder, verify_eg3.py): "
        "standard seeded differential PASS (32 of "
        "128 seeded cases complete at the standard "
        "cap; the original is walk-shaped); generic "
        "directed corpora 77+34 compared, zero "
        "failures; steering-synthesis bespoke "
        "corpus 8 cases, zero failures; block "
        "coverage 37/40 (base ladder 30/40). The 3 "
        "residual blocks sit in a loop region no "
        "corpus case enters (their entry gate is "
        "upstream of 0x08278eac); their local gates "
        "are derived and recorded in RESULTS-EG: "
        "0x08278e24 needs the 0x82752bc result "
        "nonzero with r7 == 0 after the cursor "
        "increment; 0x08278f3e needs the same "
        "callee to return 0 with r7 equal to the "
        "global at the 0x08278f2a literal; "
        "0x08278f82 needs 0x8283808 to return 0 in "
        "the 0x08278f62 loop. Named next step: "
        "entry-gate analysis for the 0x08278eac "
        "loop region, then form the three local "
        "gates."),
    "0x081f1460": (
        "Task EG (2026-12-16): stays asm "
        "(coverage-partial) -- first adjudication "
        "(EC queue remainder, verify_eg3.py) under "
        "the declared frame-pointer relativization "
        "rule (Task DY class): the generic corpus's "
        "case 1 returns a stack pointer differing "
        "by the constant frame delta 0x428 (orig "
        "0x20007fd3, cand 0x20007bab). Standard "
        "seeded differential PASS (128 cases); "
        "generic directed corpora 148+96 compared, "
        "zero failures under relativization; "
        "steering-synthesis bespoke corpus 13 "
        "cases, zero failures; block coverage "
        "22/61 (base ladder 7/61). Stays "
        "coverage-partial: the uncovered blocks "
        "need per-record bespoke steering at "
        "greater depth, the named next step."),
}

ITEM3 = {"0x08278ce0", "0x083453c0", "0x08306904",
         "0x0829efb8", "0x0827590c", "0x081f1460",
         "0x0827ad60", "0x082d3ab0", "0x082208f4",
         "0x081ffbf0"}


def _clean(e):
    if e["std"] != "PASS":
        return False
    for k in ("gen", "gen2", "bespoke", "mined"):
        v = e.get(k)
        if v and v.get("fail"):
            return False
    hit, tot = e["blocks"].split("/")
    return hit == tot


def _tool(addr_s):
    return "verify_eg3.py" if addr_s in ITEM3 \
        else "verify_eg.py"


def composed_proof(addr_s):
    e = ADJ[addr_s]
    parts = [f"Proof ({_tool(addr_s)}, 2026-12-16): "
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
    parts.append(f"; block coverage {e['blocks']}.")
    return "".join(parts)


def composed_stay(addr_s):
    e = ADJ[addr_s]
    span = e["span"]
    std = e["std"]
    gen = e.get("gen", {}).get("compared")
    gen2 = e.get("gen2", {}).get("compared")
    text = (f"Task EG (2026-12-16): re-adjudicated "
            f"individually ({_tool(addr_s)}, span "
            f"{span}): standard seeded differential "
            f"{std}")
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
        text += (f"; steering-synthesis bespoke "
                 f"corpus {besp} case(s), zero failures")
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
        "proof": "emulator differential (verify_eg.py): "
                 "see source header",
        "by": "Task EG (C-conversion tranche 14)",
        "date": "2026-12-16",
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
                                  size=fn["size"],
                                  proof=proof)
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
        fn["c_conversion"] = {"form": "asm",
                              "reason": reason}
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
        fn["c_conversion"] = {"form": "asm",
                              "reason": reason}
        stays.append(addr_s)
        print("stay reason updated (override-only)",
              addr_s)
    LEDGER.write_text(json.dumps(led, indent=1) + "\n")
    print("staged", len(staged), "promotions +",
          len(stays), "stay updates in", TARGET)


if __name__ == "__main__":
    main()
