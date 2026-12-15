#!/usr/bin/env python3
"""Task DZ staging: land adjudicated outcomes into a target
tree's ledger + src/unassigned/. Usage: stage_dz.py
<decomp-dir>. Candidate bodies come from this tree's
cwork/dp (gen_dp candidates, verify_dz.py adjudication).
Mirrors stage_dy.py.

Promotions (2), both from the harness-completion class
(item 2): originals that cannot complete under pure callee
abstraction because they wait on state only the environment
changes. Each promotion's proof declares its environment
model in the source header; the model is applied
identically to original and candidate in every corpus.

- 0x081d9428: command dispatcher whose dispatch arms arm a
  flag byte and poll it, calling a wait/yield callee each
  iteration; the peer task clears the flag in the firmware.
  Modelled: the yield callee (0x081d9250) clears the eight
  flag bytes at struct 0x1420A264+0x108..0x10F per call
  (verify_dn dict-spec abs_writes, threaded through the
  std runner as call_model).
- 0x0834328e: 16-byte delay loop spinning on the
  free-running counter word at [r0+0x18]. Modelled: the
  word advances by 1<<22 per read (env_advance), both
  sides.

Stay-reason replacements carry the fresh DZ evidence for
the item-4 batch and the special records, composed from
cwork/adjudication-dz.json so the figures cannot drift
from the recorded runs; mechanism records are hand-written
in STAY_OVERRIDES.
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
ADJ = json.loads((WORK / "cwork" / "adjudication-dz.json")
                 .read_text())

HDR = """/*
 * {name} -- S865 stock function at {addr} (ledger extent {size} bytes).
 *
 * C conversion (Task DZ, 2026-12-15) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * {proof}
 * Callees are external symbols (ext_*), resolved by the link map.
 */

"""

PROMOS = {
    "0x081d9428": (
        "func_081d9428__081d9428.c",
        "Proof (verify_dz.py, 2026-12-15): span 614; "
        "standard seeded differential PASS (128 cases) "
        "under a declared environment model; generic "
        "directed corpora 37+32 compared, zero failures "
        "(reduced counts: generic register patterns "
        "mostly do not form valid dispatch states); "
        "bespoke corpus 40 hand-built dispatch cases, "
        "zero failures; block coverage 75/75. The "
        "function is a command-code dispatcher: each "
        "dispatch arm arms one of eight flag bytes in "
        "the struct at 0x1420A264 (+0x108..+0x10F) and "
        "polls it, calling the wait/yield callee "
        "0x081d9250 every iteration; in the firmware "
        "the peer task clears the flag while this task "
        "waits, so under pure callee abstraction every "
        "dispatch case polls forever (the pre-DZ "
        "evidence: 1/128 standard cases completing, "
        "the a3 == 0 early exit only). Environment "
        "model, applied identically to original and "
        "candidate in every corpus and declared in the "
        "PASS text: each 0x081d9250 call clears all "
        "eight flag bytes (call_model abs_writes); the "
        "bespoke corpus also includes a delayed-clear "
        "case (1,000 yields before the clear) covering "
        "the poll loop's iteration-count reporting "
        "path. First gate modelled in the bespoke "
        "corpus: callee 0x081d6c00's return against "
        "0x2615F selects the r6 = 1 arm set (command "
        "codes 0x2202/0x2402/0x2702)."),
    "0x0834328e": (
        "func_0834328e__0834328e.c",
        "Proof (verify_dz.py, 2026-12-15): span 16; "
        "standard seeded differential PASS (128 cases) "
        "under a declared environment model; generic "
        "directed corpora 148+96 compared, zero "
        "failures; bespoke corpus 5 cases, zero "
        "failures; block coverage 4/4. The function is "
        "a delay loop: it snapshots the word at "
        "[r0+0x18] and spins until that word has "
        "advanced past r1. The word is a free-running "
        "counter owned by the environment (a timer); "
        "with static memory the elapsed count is "
        "identically zero and the loop never returns "
        "for any r1, which was this record's "
        "pre-DZ justified stay. Environment model, "
        "applied identically to original and candidate "
        "and declared in the PASS text: the word at "
        "[r0+0x18] advances by 1<<22 on every read "
        "(env_advance). The bespoke corpus includes "
        "step-1 cases (advance of exactly 1 per read "
        "for r1 in {0, 1, 5, 1000}), which pin the "
        "final counter value as an exact read-count "
        "check on the loop's trip count."),
}

# Records whose stay text needs a hand-written mechanism
# rather than the composed template.
STAY_OVERRIDES = {
    "0x082b506c": (
        "Task DZ (2026-12-15): stays asm "
        "(coverage-partial), block coverage 24/42 -- "
        "but the Task DY standard-corpus FAIL is "
        "root-caused and FIXED. Root cause (RESULTS-DZ "
        "section 1): candidate-build/harness defect, "
        "not a candidate or generator-render defect. "
        "GCC 13 at -Os emitted the generated shift "
        "helper sh_lsl as a separate .constprop.0 "
        "section outside .text.func_082b506c; the "
        "harness extracted only the function's own "
        "section, so every bl sh_lsl landed on the "
        "first byte past the extracted blob and the "
        "callee-abstraction hook silently no-opped "
        "the shift (case 104: candidate stored "
        "byte-1 where the original stores "
        "(1 << (byte-1)) & 0xFF = 0). Fix: the five "
        "gen_band helpers are now always_inline, and "
        "cprobe gained orphan-section tripwires on "
        "both extraction paths (verified firing "
        "pre-fix). Fresh adjudication: standard "
        "seeded differential PASS (128 cases), "
        "generic directed corpora 148+96 compared "
        "zero failures, seed-mined corpus 1 case; "
        "DY-style regression sweep over all 754 "
        "exact-form promoted records: 749 candidates "
        "byte-identical pre/post fix, the 3 that "
        "differ re-verified PASS at unchanged "
        "coverage (0x081ca1ac, 0x081ca468, "
        "0x0822b20c), 2 generator-unsupported "
        "records' hand sources untouched by "
        "construction. Stays for coverage only: the "
        "18 uncovered blocks need per-record bespoke "
        "steering, the named next step."),
    "0x082f50a0": (
        "Task DZ (2026-12-15): stays asm -- standard "
        "corpus FAIL case 0 root-caused to a HARNESS "
        "emulator artefact; the candidate is "
        "exonerated (RESULTS-DZ section 4). One "
        "written byte differs (window 0 offset 0x9d: "
        "original 0x4B, candidate 0x00; r0 agrees). "
        "Trace evidence: the candidate never reads "
        "the source byte's address (0xCB1E1670) and "
        "the load instruction at candidate+0x9E "
        "records zero executions while its "
        "neighbours record one each; the run's "
        "CPSR ITSTATE is stale (0x12) across the "
        "whole loop head -- the compiled candidate's "
        "dense IT-block sequence for the predicated "
        "odd-byte head leaves Unicorn's ITSTATE "
        "tracking wrong, and the pair-head load is "
        "predicated off. The candidate's own bytes "
        "executed in isolation (fresh emulator, "
        "clean ITSTATE) copy byte-exact. Generic "
        "directed corpora 8+5 compared, zero "
        "failures (the original completes few "
        "generic cases; the standard corpus is the "
        "discriminating one); block coverage "
        "45/47. Named "
        "unblock: a Unicorn ITSTATE fix or an "
        "emulator swap; do not tweak the candidate."),
    "0x0824c12c": (
        "Task DZ (2026-12-15): stays asm -- the "
        "ledger extent truncates a TBH dispatcher "
        "(programme finding, Task DN): candidate "
        "generation at the ledger span (602) raises "
        "gen_band.Unsupported, TBH case target "
        "0x0824C394 lies past the ledger end "
        "0x0824C386; the next ledger record starts "
        "1,326 bytes later, so the true extent is "
        "recoverable. The pre-DZ ledger reason "
        "(extended differential FAIL) came from an "
        "older extended-span attempt and is not "
        "reproducible at the ledger span, where no "
        "candidate can be built at all. Named "
        "unblock: an extent-correction adjudication "
        "(extend the span to the true function end, "
        "prove at that span, correct the ledger "
        "extent with the proof)."),
    "0x0828fb28": (
        "Task DZ (2026-12-15): stays asm -- same "
        "TBH extent class as 0x0824C12c: candidate "
        "generation at the ledger span (636) raises "
        "gen_band.Unsupported, TBH case target "
        "0x0828FDA4 equals the ledger end "
        "0x0828FDA4 (the case block starts exactly "
        "where the ledger extent stops); the next "
        "ledger record starts 148 bytes later. "
        "Named unblock: an extent-correction "
        "adjudication, as for 0x0824C12c."),
    "0x08297810": (
        "Task DZ (2026-12-15): stays asm -- "
        "harness-completion class, second member "
        "named (RESULTS-DZ section 2). The original "
        "completes ZERO cases in every corpus "
        "(standard 0/128, generic 0+0 compared): it "
        "calls a RAM-resident function pointer "
        "(blx, argument 0x800) whose return value "
        "becomes the trip count of a loop over two "
        "further callees; under callee abstraction "
        "the return is unmodelled garbage and the "
        "count is effectively unbounded. Block "
        "coverage 4/49 is a consequence, not the "
        "blocker. Named unblock: environment-model "
        "the indirect callee's return (the runners "
        "support an 'indirect' call_model key) plus "
        "a bespoke dispatch corpus, the treatment "
        "that promoted 0x081d9428 this tranche."),
    "0x082204f0": (
        "Task DZ (2026-12-15): stays asm -- standard "
        "corpus INCONCLUSIVE: the candidate did not "
        "return where the original completed (case "
        "6); generic directed corpora 146+56 "
        "compared, zero failures; block coverage "
        "33/42. Suspected same class as "
        "0x082F50A0's proven Unicorn ITSTATE "
        "artefact (a predicated-off loop exit spins "
        "the candidate to the cap); not individually "
        "root-caused this tranche. Named next step: "
        "PC hit-count trace on case 6, the "
        "0x082F50A0 method."),
    "0x0830603e": (
        "Task DZ (2026-12-15): stays asm -- standard "
        "corpus INCONCLUSIVE: the candidate did not "
        "return where the original completed (case "
        "30); generic directed corpora 36+42 "
        "compared, zero failures; block coverage "
        "53/69. "
        "Suspected same class as 0x082F50A0's "
        "proven Unicorn ITSTATE artefact; not "
        "individually root-caused this tranche. "
        "Named next step: PC hit-count trace on "
        "case 30, the 0x082F50A0 method."),
    "0x082824b0": (
        "Task DZ (2026-12-15): stays asm "
        "(coverage-partial) -- all corpora PASS "
        "(standard 128 cases; generic directed "
        "148+96, zero failures); block coverage "
        "34/41. Gate analysis of the 7 uncovered "
        "blocks (a heap block-manager path): six "
        "need the level byte at 0x142416F8 == 4 "
        "plus a coherent fake heap (block-pointer "
        "table at 0x142418A8, table cell at "
        "0x142416FC, header size/flag fields "
        "satisfying the split/merge inequalities "
        "at 0x08282634/0x082826D0 and the assert "
        "arms at 0x0828265A/0x082826B8/0x082826F4); "
        "the seventh, 0x08282624, sits between "
        "complementary bhs/blo branches on one "
        "compare and reads as a compiler-dead "
        "assert remnant (proven-unreachable "
        "candidate, not formally proven this "
        "tranche). Named next step: one bespoke "
        "heap-construction corpus."),
    "0x08289b0c": (
        "Task DZ (2026-12-15): stays asm -- fresh "
        "standard seeded differential PASS (128 "
        "cases, run this tranche), superseding the "
        "pre-DZ ledger reason (an older extended "
        "differential FAIL that does not reproduce "
        "at standard caps). Full adjudication did "
        "not complete inside the tranche: the "
        "record's emulation is intrinsically slow "
        "(the standard corpus alone takes ~48 s; "
        "two full runs were cut off by session "
        "time limits during the generic corpora / "
        "mining phases, and one chain run died "
        "with the harness under parallel load). "
        "Block coverage from the partial runs: "
        "not recorded -- the coverage figure is "
        "not asserted rather than guessed. Named "
        "next step: one uninterrupted solo "
        "adjudication run (verify_dz.py run "
        "0x08289b0c --mine, ~25 min budget)."),
}


def composed_stay(addr_s):
    e = ADJ[addr_s]
    span = e["span"]
    std = e["std"]
    gen = e.get("gen", {}).get("compared")
    gen2 = e.get("gen2", {}).get("compared")
    mined = (e.get("mined") or {}).get("compared") or 0
    text = (f"Task DZ (2026-12-15): re-adjudicated "
            f"individually (verify_dz.py, span {span}): "
            f"standard seeded differential {std}")
    if e.get("std_completed") is not None and \
            e["std_completed"] < 128:
        text += (f" ({e['std_completed']} cases "
                 f"compared of 128; the original does "
                 f"not complete in the rest at the "
                 f"applied cap)")
    text += (f"; generic directed corpora {gen}+{gen2} "
             f"compared, zero failures")
    if mined:
        text += (f"; seed-mined corpus {mined} case(s) "
                 f"zero failures")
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
        "proof": "emulator differential (verify_dz.py): "
                 "see source header",
        "by": "Task DZ (C-conversion tranche 9)",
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
    # Records adjudicated outside the merged runs (the
    # TBH-extent pair never reach run_unit's write).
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
