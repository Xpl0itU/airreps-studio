#!/usr/bin/env python3
"""Task DW staging: land adjudicated outcomes into a target
tree's ledger + src/unassigned/. Usage: stage_dw.py <decomp-dir>.
Candidate bodies come from the work tree's cwork/dp (gen_dp
candidates, verify_dw.py adjudication). Mirrors stage_dr.py.

Promotions (11):
- seven singles promoted at full block coverage after
  bespoke steering (verify_dw.py): 0x0829598c (item 1: the
  standard corpus concludes PASS at the raised 3,000,000-insn
  cap), 0x081ce0e0, 0x082914c8, 0x08202668, 0x0827e8c8,
  0x08296038, 0x0822b20c (also cap-raised standard);
- four divider-cluster wrappers (0x081ca424/42e/444/44e)
  promoted as multi-entry units: each candidate is generated
  from its own entry with descent floor 0x081ca1ac (the
  gen_band `lo` extension) and covers exactly the blocks
  reachable from that entry; the remaining unit blocks are
  proven unreachable from these entries and are covered by
  the main entry 0x081ca1ac's Task DR proof. The fifth
  wrapper, 0x081ca468, stays (sim IT live-flag gap; its
  ledger record carries no c_conversion entry, so its
  disposition lives in adjudication-dw.json + RESULTS-DW.md
  only, per the Task DR precedent for such records).
Stay-reason replacements carry the fresh DW evidence: two
mechanism stays (0x08263328 harness frame-pointer class;
0x0829a12c provably-unreachable readback traps) and 25
coverage-partial records re-adjudicated individually (the 7
remaining records of Task DR's 13 unadjudicated + the 18
base-ladder records, every figure reproducing DR's).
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

HDR = """/*
 * {name} -- S865 stock function at {addr} (ledger extent {size} bytes).
 *
 * C conversion (Task DW, 2026-12-15) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * {proof}
 * Callees are external symbols (ext_*), resolved by the link map.
 */

"""

# addr: (span, blocks, gen/gen2 compared, bespoke compared,
#        bespoke detail, standard-corpus note)
SINGLES = {
    "0x0829598c": (118, "13/13", "148/96", 8,
                   "the Task DR bespoke corpus (seeded packet "
                   "shapes for the checksum validator), re-run "
                   "under verify_dw.py",
                   " at the raised 3,000,000-insn standard cap "
                   "(tranche item 1: at the fixed 40k cap the "
                   "standard verdict was INCONCLUSIVE, 84/128 "
                   "cases compared; at the raised cap the "
                   "standard corpus concludes PASS over 128 "
                   "seeded cases, stack bytes also identical)"),
    "0x081ce0e0": (574, "27/27", "97/41", 26,
                   "24 seed-mined cases carried from Task DR "
                   "plus 2 Task DW poke cases steering the last "
                   "two blocks: 0x081ce140 (byte at 0xa2040000 "
                   "equal to the ubfx of the word at "
                   "0xa2040200) and 0x081ce282 (counter byte at "
                   "0x14209490 == 0x13 with the loop counter "
                   "zero at 0x081ce264)",
                   " (82 seeded cases, 46 skipped where the "
                   "original itself does not complete at the "
                   "standard cap)"),
    "0x082914c8": (268, "25/25", "148/96", 7,
                   "steered object cases over the K field "
                   "layout (K=16, so the halfword write at "
                   "BUF+K+1 cannot clobber the K field at "
                   "BUF+6)",
                   " (128 seeded cases)"),
    "0x08202668": (578, "30/30", "148/96", 0,
                   "no bespoke corpus needed: full block "
                   "coverage from the generic corpora alone",
                   " (128 seeded cases)"),
    "0x0827e8c8": (330, "31/31", "148/96", 10,
                   "type/object dispatch cases; the final "
                   "block 0x0827e9e0 steered by poking "
                   "byte[a1+1] = 5 in the type-9 case with "
                   "object byte +0x74 == 0",
                   " (128 seeded cases)"),
    "0x08296038": (294, "30/30", "148/96", 8,
                   "the g8 compare matrix (the compare at "
                   "0x0829612a is against exactly 0x40): "
                   "g8=0x10 reaches 0x0829611e; g8=0x40 with "
                   "halfword 0xA000 and the finder modelled 1 "
                   "reaches 0x0829612e/0x08296136/0x0829613c/"
                   "0x08296142; the create-returns-0 case "
                   "reaches 0x082960dc",
                   " (128 seeded cases)"),
    "0x0822b20c": (574, "59/59", "99/84", 6,
                   "AT-parser string cases plus a constructed "
                   "command table (count word at 0x142353B0 = "
                   "1, slot at 0x14235310 pointing at an entry "
                   "whose +8/+0xc out-params read 0 under the "
                   "stub model and whose +4 callback is the "
                   "Thumb address 0x08309261; every successful "
                   "'#' parse enters the table loop, so all "
                   "'#' cases carry the table pokes)",
                   " at the raised 3,000,000-insn standard cap "
                   "(74 cases compared, 54 skipped where the "
                   "original itself does not complete within "
                   "the cap)"),
}

# addr: (unit span, blocks, reachable-set detail)
WRAPPERS = {
    "0x081ca424": (646, "7/13",
                   "this entry's own leaf block plus the "
                   "shared-body blocks reachable from it; "
                   "promotion also required the gen_band "
                   "bx-wrap fix (a predicated bx was rendered "
                   "as an unconditional return, dropping the "
                   "IT predicate: the candidate returned its "
                   "input on the bxeq leaf where the original "
                   "falls through)"),
    "0x081ca42e": (636, "6/12",
                   "the shared-body blocks reachable from "
                   "this entry"),
    "0x081ca444": (614, "7/13",
                   "this entry's own leaf block plus the "
                   "shared-body blocks reachable from it"),
    "0x081ca44e": (604, "6/12",
                   "the shared-body blocks reachable from "
                   "this entry"),
}

WRAPPER_PROOF = (
    "Proof (verify_dw.py, 2026-12-15): multi-entry unit "
    "over the soft-float divider cluster [0x081ca1ac, "
    "0x081ca4aa), generated with descent floor 0x081ca1ac "
    "and adjudicated from this entry at span {span}: "
    "standard 128-case seeded differential PASS; generic "
    "directed corpora 148+96 compared, zero failures; block "
    "coverage {blocks} of the unit's blocks -- {detail}. "
    "Entry invariant: this wrapper presets r4 = 0x432 and "
    "r1 = 0 (r5 = 0 or sign) and tail-branches to the "
    "shared body at 0x081ca2e4; the body's teq-eq arm "
    "always executes, so r3 = clz + 21 lies in [21, 53] and "
    "the subs r4, r4, r3 at 0x081ca330 is always >= 0 -- "
    "blocks 0x081ca316, 0x081ca33c, 0x081ca344, 0x081ca348, "
    "0x081ca366 and 0x081ca37e are unreachable from this "
    "entry; they are covered by the main entry "
    "0x081ca1ac's Task DR proof (40/41 blocks, the one "
    "remaining block there proven unreachable).")

STAYS = {
    "0x08263328": (
        "Task DW (2026-12-15): stays asm -- harness "
        "frame-pointer class. Standard FAIL case 0 and "
        "generic FAIL case 19 with a constant delta 0x428 "
        "(orig r0=0x20007F68, cand r0=0x20007B40): the "
        "function returns pointers into its own stack frame "
        "(&[sp+0x50], &[sp+0x80], &[sp+0xa0]; the spacings "
        "0x30/0x20 are identical on both sides, entry sp = "
        "0x20008000) and the harness places the candidate's "
        "modelled frame at a different stack depth, so the "
        "escaped frame pointers cannot match under "
        "verify_dn.compare()'s strict r0 check even though "
        "all pointed-to contents and relative offsets "
        "agree. Coverage 30/33 (uncovered 0x0826342e, "
        "0x0826343c, 0x08263454; bespoke not run -- the "
        "generic corpus failed first). Named unblock: "
        "harness frame-base alignment (place the candidate "
        "frame at the original's post-prologue sp) or a "
        "compare() rule relativizing frame-pointer-valued "
        "registers."),
    "0x0829a12c": (
        "Task DW (2026-12-15): stays asm -- "
        "provably-unreachable-block class (joins 0x08273894 "
        "and 0x081ca1ac). Standard PASS (128 cases), "
        "generic corpora 148+96 compared zero failures, "
        "coverage 3/5: blocks 0x0829a156 and 0x0829a16e are "
        "b. hang traps behind hardware readback checks "
        "(write a register field, read it back, compare); "
        "under the emulator's store-and-return memory "
        "contract the read-back always equals the write, so "
        "both traps are unreachable in the model (the "
        "earlier 'pokeable MMIO' gating analysis was wrong: "
        "the compared value is the function's own write "
        "read back). Pending the same programme-level "
        "reachable-coverage decision as 0x08273894."),
}

# Coverage-partial stays first adjudicated by DW (the
# remaining 7 of Task DR's 13 unadjudicated records):
# addr: (span, blocks). Generic corpora 148+96 throughout.
PARTIAL_NEW = {
    "0x08348554": (578, "16/49"), "0x0826c668": (580, "35/57"),
    "0x0820a0f4": (586, "6/34"), "0x081d8f20": (592, "31/57"),
    "0x082a3b30": (594, "25/58"), "0x08274788": (598, "9/36"),
    "0x082d9840": (604, "33/50"),
}

# Coverage-partial stays re-adjudicated by DW (Task DR's 18
# base-ladder records): addr: (span, blocks, gen, gen2,
# standard note).
PARTIAL_AGAIN = {
    "0x081fde74": (342, "9/35", 148, 96, ""),
    "0x08274a30": (392, "11/26", 148, 96, ""),
    "0x08201284": (410, "11/32", 148, 96, ""),
    "0x08295798": (444, "9/36", 148, 96, ""),
    "0x082745ac": (456, "3/43", 148, 96, ""),
    "0x081dce68": (516, "26/51", 148, 96, ""),
    "0x082e61a4": (518, "12/44", 148, 96, ""),
    "0x08295158": (522, "8/44", 148, 96, ""),
    "0x082c5dec": (528, "24/43", 148, 96, ""),
    "0x0824d5d4": (530, "8/35", 148, 96, ""),
    "0x082934ac": (532, "29/43", 148, 96, ""),
    "0x08350ed4": (534, "25/52", 148, 96, ""),
    "0x082f94c0": (536, "5/34", 148, 96, ""),
    "0x082388a0": (540, "9/59", 148, 96, ""),
    "0x08348098": (550, "8/50", 148, 96, ""),
    "0x082c744c": (556, "20/39", 148, 96, ""),
    "0x082d1b4c": (560, "26/40", 148, 96, ""),
    "0x08200e04": (576, "27/36", 129, 83,
                   " (109 seeded cases, 19 skipped where the "
                   "original does not complete at the standard "
                   "cap; the generic corpora are reduced for "
                   "the same reason)"),
}

for _a, (_s, _b) in PARTIAL_NEW.items():
    STAYS[_a] = (
        f"Task DW (2026-12-15): one of the 13 records Task "
        f"DR left unadjudicated; adjudicated individually "
        f"this tranche (verify_dw.py, span {_s}): standard "
        f"seeded differential PASS, generic directed "
        f"corpora 148+96 compared, zero failures; block "
        f"coverage {_b}. Stays asm (coverage-partial): the "
        f"uncovered blocks need per-record bespoke "
        f"steering, the named next step.")
for _a, (_s, _b, _g, _g2, _n) in PARTIAL_AGAIN.items():
    STAYS[_a] = (
        f"Task DW (2026-12-15): re-adjudicated "
        f"individually (verify_dw.py, span {_s}), "
        f"reproducing the Task DR base-ladder outcome with "
        f"fresh evidence: standard seeded differential "
        f"PASS{_n}, generic directed corpora {_g}+{_g2} "
        f"compared, zero failures; block coverage {_b}. "
        f"Stays asm (coverage-partial): the uncovered "
        f"blocks need per-record bespoke steering, the "
        f"named next step.")


def body_of(path):
    body = path.read_text()
    cut = body.find("*/")
    assert cut > 0, path
    return body[cut + 2:].lstrip("\n")


def set_promo(led, addr_s, source_rel, proof):
    fn = led[addr_s]
    fn["c_conversion"] = {
        "form": "C-semantic",
        "source": source_rel,
        "proof": proof,
        "by": "Task DW (C-conversion tranche 7)",
        "date": "2026-12-15",
    }


def main():
    led = json.loads(LEDGER.read_text())
    staged = []
    for addr_s, (span, blocks, gg, nb, detail, std_note) \
            in SINGLES.items():
        fn = led[addr_s]
        cur = fn.get("c_conversion")
        assert cur is not None and cur["form"] == "asm", \
            (addr_s, cur)
        name = fn.get("name") or f"func_{addr_s[2:]}"
        if nb:
            bespoke = (f"bespoke corpus {nb} cases zero "
                       f"failures ({detail})")
        else:
            bespoke = detail
        proof = (f"Proof (verify_dw.py, 2026-12-15): span "
                 f"{span}; standard seeded differential "
                 f"PASS{std_note}; generic directed corpora "
                 f"{gg} compared, zero failures; {bespoke}; "
                 f"block coverage {blocks}.")
        out = SRC / f"{name}__{addr_s[2:]}.c"
        assert not out.exists(), out
        out.write_text(HDR.format(name=name, addr=addr_s,
                                  size=fn["size"], proof=proof)
                       + body_of(DPD / f"func_{addr_s[2:]}__"
                                 f"{addr_s[2:]}.c"))
        set_promo(led, addr_s, f"src/unassigned/{out.name}",
                  "emulator differential (verify_dw.py): see "
                  "source header")
        staged.append(addr_s)
        print("promoted", addr_s, "->", out.name)
    for addr_s, (span, blocks, detail) in WRAPPERS.items():
        fn = led[addr_s]
        cur = fn.get("c_conversion")
        assert cur is None, (addr_s, cur)
        name = fn.get("name") or f"func_{addr_s[2:]}"
        proof = WRAPPER_PROOF.format(span=span, blocks=blocks,
                                     detail=detail)
        out = SRC / f"{name}__{addr_s[2:]}.c"
        assert not out.exists(), out
        out.write_text(HDR.format(name=name, addr=addr_s,
                                  size=fn["size"], proof=proof)
                       + body_of(DPD / f"func_{addr_s[2:]}__"
                                 f"{addr_s[2:]}.c"))
        set_promo(led, addr_s, f"src/unassigned/{out.name}",
                  "emulator differential (verify_dw.py): see "
                  "source header")
        staged.append(addr_s)
        print("promoted wrapper", addr_s, "->", out.name)
    for addr_s, reason in STAYS.items():
        fn = led[addr_s]
        cur = fn.get("c_conversion")
        assert cur is not None and cur["form"] == "asm", \
            (addr_s, cur)
        fn["c_conversion"] = {"form": "asm", "reason": reason}
        print("stay reason updated", addr_s)
    LEDGER.write_text(json.dumps(led, indent=1) + "\n")
    print("staged", len(staged), "promotions +", len(STAYS),
          "stay updates in", TARGET)


if __name__ == "__main__":
    main()
