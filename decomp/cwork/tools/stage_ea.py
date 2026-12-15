#!/usr/bin/env python3
"""Task EA/EB staging: land adjudicated outcomes into a
target tree's ledger + src/unassigned/. Usage: stage_ea.py
<decomp-dir>. Candidate bodies come from this tree's
cwork/dp (gen_dp candidates, verify_ea.py adjudication).
Mirrors stage_dz.py.

One promotion: 0x082b506c (bespoke steering to full
coverage; the DZ tranche root-caused its DY-era FAIL as a
candidate-build defect and fixed the build).

Stay-reason replacements carry the fresh EA/EB evidence,
composed from cwork/adjudication-ea.json so the figures
cannot drift from the recorded runs; mechanism records
are hand-written in STAY_OVERRIDES.

Two ledger extent corrections ride along (the TBH pair):
0x0824c12c size 602 -> 1928 and 0x0828fb28 size 636 ->
784, each proven by a full adjudication at the corrected
span (programme CO extent rule). These touch the records'
size fields, outside c_conversion; RESULTS-EA.md flags
them explicitly.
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
ADJ = json.loads((WORK / "cwork" / "adjudication-ea.json")
                 .read_text())

HDR = """/*
 * {name} -- S865 stock function at {addr} (ledger extent {size} bytes).
 *
 * C conversion (Task EA/EB, 2026-12-15) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * {proof}
 * Callees are external symbols (ext_*), resolved by the link map.
 */

"""

PROMOS = {
    "0x082b506c": (
        "func_082b506c__082b506c.c",
        "Proof (verify_ea.py, 2026-12-15): span 646; "
        "standard seeded differential PASS (128 cases); "
        "generic directed corpora 148+96 compared, zero "
        "failures; bespoke corpus 13 hand-built "
        "steering cases, zero failures; block coverage "
        "42/42. History: the Task DY standard-corpus "
        "FAIL was root-caused in Task DZ as a "
        "candidate-build defect (GCC constprop orphan "
        "section dropping the shift helper from the "
        "extracted blob), fixed there; this tranche's "
        "fresh full adjudication under the fixed build "
        "plus the bespoke steering corpus is the "
        "promotion evidence. No environment model: the "
        "function is a pure byte-table transform over "
        "its argument buffer."),
}

EXTENT_FIXES = {"0x0824c12c": 1928, "0x0828fb28": 784}

# Records whose stay text needs a hand-written mechanism
# rather than the composed template.
STAY_OVERRIDES = {
    "0x08289b0c": (
        "Task EA/EB (2026-12-15): stays asm "
        "(coverage-partial) -- standard seeded "
        "differential PASS (128 cases, three "
        "independent runs including the run recorded "
        "by Task EA before it terminated); generic "
        "directed corpus diverges at case 107 "
        "(candidate did not return where the "
        "original completed), unchanged under both "
        "of this tranche's harness fixes (the "
        "ITSTATE guard and the callee/window "
        "collision fix; the record has no window "
        "callees); block coverage 43/60. Named next "
        "step: trace generic case 107 to the first "
        "diverging block."),
    "0x082f50a0": (
        "Task EA/EB (2026-12-15): stays asm "
        "(coverage-partial) -- the Task DZ "
        "standard-corpus FAIL is RESOLVED: root "
        "cause is the Unicorn/QEMU ITSTATE-residue "
        "artefact (RESULTS-EA section 1; Task EA's "
        "root-cause writeup, guard implemented and "
        "wired into all runners by Task EB). Under "
        "the guard the standard corpus PASSes (128 "
        "cases); generic directed corpora 8+5 "
        "compared, zero failures; block coverage "
        "45/47. The candidate was never at fault and "
        "is unchanged. The two uncovered blocks "
        "(0x082F50F0, 0x082F5398: single-branch "
        "fall-throughs after the Duff's-device "
        "loop-exit compares, gated on r8 == 0 / "
        "r6 == -1 remainder states) are NOT proven "
        "unreachable, so the record stays. Named "
        "next step: a bespoke corpus forming those "
        "remainder states."),
    "0x082204f0": (
        "Task EA/EB (2026-12-15): stays asm -- "
        "standard corpus INCONCLUSIVE under the "
        "ITSTATE guard: the Task DZ suspicion (same "
        "artefact class as 0x082F50A0) is NOT "
        "confirmed for this record. The record has "
        "no window callees, so the collision fix "
        "does not apply either. Generic directed "
        "corpora 146+56 compared, zero failures; "
        "block coverage 33/42. Trace evidence: the "
        "candidate spins ~2049 iterations in its "
        "entry loop where the original completes "
        "~25k instructions overall, i.e. a "
        "genuinely divergent loop behaviour, not "
        "the phantom-predication signature. Named "
        "next step: per-block PC-sequence diff of "
        "the first divergence between original and "
        "candidate on the failing case."),
    "0x0830603e": (
        "Task EA/EB (2026-12-15): stays asm -- "
        "standard corpus INCONCLUSIVE under the "
        "ITSTATE guard: the Task DZ suspicion (same "
        "artefact class as 0x082F50A0) is NOT "
        "confirmed for this record. The record has "
        "no window callees, so the collision fix "
        "does not apply either. Generic directed "
        "corpora 36+42 compared, zero failures; "
        "seed-mined corpus 1 case; block coverage "
        "53/69. Named next step: per-block "
        "PC-sequence diff of the first divergence "
        "between original and candidate on the "
        "failing case."),
    "0x0824c12c": (
        "Task EA/EB (2026-12-15): stays asm "
        "(coverage-partial) -- EXTENT CORRECTION "
        "PROVEN and staged with this reason: ledger "
        "size 602 -> 1928 (the next ledger record "
        "starts 1,326 bytes past the old end; the "
        "TBH dispatch table and its 17 case blocks "
        "live in the recovered extent). Adjudication "
        "at span 1928 initially FAILED (standard "
        "case 114) -- root-caused to a second "
        "harness defect, the callee/window "
        "collision (RESULTS-EA section 2): the "
        "candidate blob (2,720 bytes) is larger "
        "than the span, so its bl sites to "
        "0x0824C924 / 0x0824C928 land inside its own "
        "run window and the candidate executed its "
        "own bytes as the callee while the "
        "original's identical calls were "
        "abstracted. With the runners abstracting "
        "the original's external call targets "
        "([0x0824C924, 0x0824C928, 0x0824CA10]) "
        "even in-window: standard seeded "
        "differential PASS (128 cases), generic "
        "directed corpora 148+96 compared, zero "
        "failures; block coverage 19/166. Stays "
        "for coverage only: the 17-case TBH "
        "dispatch needs a bespoke corpus over its "
        "case indices and payload shapes, the "
        "named next step."),
    "0x0828fb28": (
        "Task EA/EB (2026-12-15): stays asm "
        "(coverage-partial) -- EXTENT CORRECTION "
        "PROVEN and staged with this reason: ledger "
        "size 636 -> 784 (the TBH case block that "
        "started exactly at the old ledger end is "
        "inside the recovered extent). Adjudication "
        "at span 784: standard seeded differential "
        "PASS (128 cases), generic directed corpora "
        "148+96 compared, zero failures; block "
        "coverage 19/53. Stays for coverage only: "
        "the TBH dispatch needs a bespoke corpus "
        "over its case indices, the named next "
        "step."),
    "0x08297810": (
        "Task EA/EB (2026-12-15): stays asm "
        "(coverage-partial) -- the Task DZ named "
        "unblock was applied: the RAM-resident "
        "indirect callee's return (the phase loop "
        "counts) is environment-modelled "
        "(call_model 'indirect' key sweeping "
        "[0, 1, 2, 3], direct callees return 0; "
        "applied identically to original and "
        "candidate in every corpus and declared "
        "here). Standard seeded differential PASS "
        "(128 cases) under the model; generic "
        "directed corpora 24+17 compared, zero "
        "failures (reduced counts: generic patterns "
        "rarely form valid two-phase states); "
        "bespoke corpus 9 cases, zero failures; "
        "block coverage 47/49. The two uncovered "
        "blocks are corpus gaps, not proven "
        "unreachable: 0x082978F6 (the callback "
        "block) needs r7 != 0 at phase exit with a "
        "nonzero callback pointer installed, and "
        "0x082979A4 is the phase-2 length-overflow "
        "fall-through. Named next step: extend the "
        "bespoke corpus to those two gates."),
}


def composed_stay(addr_s):
    e = ADJ[addr_s]
    span = e["span"]
    std = e["std"]
    gen = e.get("gen", {}).get("compared")
    gen2 = e.get("gen2", {}).get("compared")
    mined = (e.get("mined") or {}).get("compared") or 0
    text = (f"Task EA/EB (2026-12-15): re-adjudicated "
            f"individually (verify_ea.py, span {span}): "
            f"standard seeded differential {std}")
    if e.get("std_completed") is not None and \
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
        "proof": "emulator differential (verify_ea.py): "
                 "see source header",
        "by": "Task EA/EB (C-conversion tranche 10)",
        "date": "2026-12-15",
    }


def main():
    led = json.loads(LEDGER.read_text())
    staged = []
    for addr_s, (cand_name, proof) in PROMOS.items():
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
    for addr_s, size in EXTENT_FIXES.items():
        fn = led[addr_s]
        assert fn["size"] != size, addr_s
        print("extent", addr_s, fn["size"], "->", size)
        fn["size"] = size
    stays = []
    for addr_s in ADJ:
        if addr_s in PROMOS:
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
        if addr_s in ADJ or addr_s in PROMOS:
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
