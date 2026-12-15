#!/usr/bin/env python3
"""Task DY staging: land adjudicated outcomes into a target
tree's ledger + src/unassigned/. Usage: stage_dy.py
<decomp-dir>. Candidate bodies come from this tree's
cwork/dp (gen_dp candidates, verify_dy.py adjudication).
Mirrors stage_dw.py.

Promotions (6):
- 0x08263328 (item 2): full coverage 33/33 under the new
  frame-pointer relativization compare rule (single delta
  class 0x428 on the standard corpus);
- 0x0829a12c, 0x08273894, 0x081ca1ac (item 3): the
  proven-unreachable class promoted at exactly their
  reachable sets, unreachability proofs in the headers;
- 0x08200e04 (item 4): hand-steered bespoke corpus to full
  coverage 36/36;
- 0x081ca468 (item 1): the divider-cluster fragment row
  blocked on the IT live-flag gap; promoted as a
  multi-entry unit at its proven reachable set (10/15)
  after the gen_band live-flag fix.
Stay-reason replacements carry the fresh DY evidence for
the 40 item-4 records (39 coverage-partial/failure stays
+ the deep case 0x08252600) and are composed from
cwork/adjudication-dy.json so the figures cannot drift
from the recorded runs.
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
ADJ = json.loads((WORK / "cwork" / "adjudication-dy.json")
                 .read_text())

HDR = """/*
 * {name} -- S865 stock function at {addr} (ledger extent {size} bytes).
 *
 * C conversion (Task DY, 2026-12-15) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * {proof}
 * Callees are external symbols (ext_*), resolved by the link map.
 */

"""

PROMOS = {
    "0x08263328": (
        "func_08263328__08263328.c",
        "Proof (verify_dy.py, 2026-12-15): span 582; "
        "standard seeded differential PASS under the Task "
        "DY frame-pointer relativization rule (128 cases; "
        "the rule fired with a single delta class, 0x428: "
        "the function returns &[sp+0x50], &[sp+0x80] and "
        "&[sp+0xa0] into its own stack frame and the "
        "harness places the candidate's modelled frame at "
        "a different stack depth, so the escaped pointers "
        "differ by one constant delta while sp itself, all "
        "pointed-to contents and the 0x30/0x20 spacings "
        "agree; ae2_probe.frame_delta_explains admits a "
        "case only when every differing compared value is "
        "a stack-window pointer translated by that one "
        "delta); generic directed corpora 148+96 compared, "
        "zero failures (unrelativized); bespoke corpus 1 "
        "case (the Task DW a2==0/a3==0 steering case) zero "
        "failures; block coverage 33/33."),
    "0x0829a12c": (
        "func_0829a12c__0829a12c.c",
        "Proof (verify_dy.py, 2026-12-15): span 604; "
        "standard seeded differential PASS (128 cases); "
        "generic directed corpora 148+96 compared, zero "
        "failures; block coverage 3/5 -- blocks 0x0829a156 "
        "and 0x0829a16e are b. hang traps behind "
        "write/readback/compare checks on a hardware "
        "register field; under the emulator's "
        "store-and-return memory contract the read-back "
        "always equals the write, so both traps are "
        "provably unreachable in the model. Promoted at "
        "exactly the reachable set under the "
        "proven-unreachable precedent (0x08273894, "
        "divider block 0x081ca3b2; programme decision (a), "
        "RESULTS-DW section 5)."),
    "0x08273894": (
        "func_08273894__08273894.c",
        "Proof (verify_dy.py with the Task DQ bespoke "
        "corpus re-run against this render, 2026-12-15): "
        "span 384; standard seeded differential PASS (128 "
        "cases); generic directed corpora 148+96 "
        "compared, zero failures; bespoke corpus 7 cases "
        "zero failures; block coverage 33/35 -- blocks "
        "0x0827394a and 0x08273950 sit behind the a1 == "
        "0x200a gate at 0x08273946, but the entry TBB "
        "range gate (index = 0xF3FFDFFA + a1 <= 4) admits "
        "only a1 in {0x0C002006..0x0C00200A}, excluding "
        "0x200a, so no input reaches them (Task DQ proof, "
        "re-verified fresh this tranche). Promoted at "
        "exactly the reachable set under the "
        "proven-unreachable precedent (divider block "
        "0x081ca3b2; programme decision (a), RESULTS-DW "
        "section 5)."),
    "0x081ca1ac": (
        "func_081ca1ac__081ca1ac.c",
        "Proof (verify_dy.py with the Task DR bespoke "
        "corpus, 2026-12-15): span 632 (the ledger extent "
        "truncates the unit by 2 bytes); standard seeded "
        "differential PASS (128 cases); generic directed "
        "corpora 148+96 compared, zero failures; bespoke "
        "corpus 30 cases (structured double bit-pattern "
        "cases) zero failures; block coverage 40/41 -- "
        "block 0x081ca3b2 is proven unreachable (Task DR "
        "path proof: entry to 0x081ca39a is only via the "
        "Z=1 arm of the beq at 0x081ca1d2, and every such "
        "path is routed to 0x081ca3fa or 0x081ca3be "
        "first). Promoted at exactly the reachable set "
        "under the proven-unreachable precedent "
        "(programme decision (a), RESULTS-DW section 5)."),
    "0x08200e04": (
        "func_08200e04__08200e04.c",
        "Proof (verify_dy.py, 2026-12-15): span 576; "
        "standard seeded differential PASS (109 cases, 19 "
        "skipped where the original does not complete at "
        "the standard cap; the generic corpora are "
        "reduced for the same reason: 129+83 compared, "
        "zero failures); bespoke corpus 3 hand-steered "
        "cases zero failures (the r7 == 0 path through "
        "0x08200eca into the counted loop at 0x08200f32, "
        "gated on the ext_0822002c result being exactly 2 "
        "so block 0x08200e4c does not clobber the compared "
        "byte, and the byte[P2] < r4 path to 0x0820103c; "
        "P1/P2 are the globals at 0x14231f4c/0x14231f50, "
        "poked to scratch); block coverage 36/36."),
    "0x081ca468": (
        "func_081ca468__081ca468.c",
        "Proof (verify_dy.py, 2026-12-15): multi-entry "
        "unit over the soft-float divider cluster "
        "[0x081ca1ac, 0x081ca4aa), generated with descent "
        "floor 0x081ca1ac and adjudicated from this entry "
        "at span 578: standard seeded differential PASS "
        "(128 cases); generic directed corpora 148+96 "
        "compared, zero failures; block coverage 10/15 of "
        "the unit's blocks -- exactly the blocks "
        "reachable from this entry. Entry invariant: "
        "this entry presets r4 = 0x380 and branches to "
        "the shared body at 0x081ca2e4; at the body r3 "
        "is clz-derived and bounded above by 53 in all "
        "cases (clz <= 32, +0x20 in the teq-eq arm, "
        "-0xb; the r1 != 0 case gives <= 20), so the "
        "subs r4, r4, r3 at 0x081ca330 is always >= 843 "
        "and the ittt-ge return arm always executes -- "
        "blocks 0x081ca33c, 0x081ca344, 0x081ca348, "
        "0x081ca366 and 0x081ca37e are unreachable from "
        "this entry; they are covered by the main entry "
        "0x081ca1ac's proof (40/41, promoted this "
        "tranche). Promotion also required the Task DY "
        "gen_band IT live-flag fix: under the previous "
        "latched-flag render this record's standard "
        "corpus failed case 0 (RESULTS-DY section 1)."),
}

# Item-4 records whose stay text needs a hand-written
# mechanism rather than the composed template.
STAY_OVERRIDES = {
    "0x082b506c": (
        "Task DY (2026-12-15): stays asm -- standard "
        "corpus FAIL case 104: memory writes differ on "
        "demand page 0x946af000 (r0 agrees, 0x2); generic "
        "directed corpora 148+96 compared zero failures; "
        "block coverage 24/42. The identical failure "
        "reproduces with the pre-DY (latched-IT) render, "
        "so it is not an artefact of the Task DY IT "
        "live-flag fix; root cause not isolated this "
        "tranche. Named next step: bisect case 104's "
        "input family to the divergent write."),
    "0x08252600": (
        "Task DY (2026-12-15): stays asm -- the deep "
        "case. Standard seeded differential PASS (128 "
        "cases), generic directed corpora 148+96 "
        "compared zero failures, bespoke corpus 144 "
        "cases zero failures (Task DR rounds 1-2 plus "
        "the DY round-3 matrix: the full dispatch set x "
        "six found-object content patterns x both byte "
        "gates); block coverage 58/158, unchanged from "
        "Task DR -- the round-3 matrix covered no new "
        "blocks, so the remaining ~100 per-message case "
        "bodies are gated on state the matrix does not "
        "vary (aux-object fields, message fields beyond "
        "+1/+4, or other callees' returns). Named next "
        "step: body-by-body gate analysis, one dispatch "
        "value at a time."),
}


def composed_stay(addr_s):
    e = ADJ[addr_s]
    span = e["span"]
    std = e["std"]
    gen = e.get("gen", {}).get("compared")
    gen2 = e.get("gen2", {}).get("compared")
    mined = (e.get("mined") or {}).get("compared") or 0
    text = (f"Task DY (2026-12-15): re-adjudicated "
            f"individually (verify_dy.py, span {span}): "
            f"standard seeded differential {std}")
    if e.get("std_completed") is not None and \
            e["std_completed"] < 128:
        text += (f" ({e['std_completed']} cases compared "
                 f"of 128; the original does not complete "
                 f"in the rest at the applied cap)")
    text += (f"; generic directed corpora {gen}+{gen2} "
             f"compared, zero failures")
    if mined:
        text += (f"; seed-mined corpus {mined} case(s) "
                 f"zero failures")
    text += (f"; block coverage {e['blocks']}. Stays asm "
             f"(coverage-partial): the uncovered blocks "
             f"need per-record bespoke steering at "
             f"greater depth, the named next step.")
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
        "proof": "emulator differential (verify_dy.py): "
                 "see source header",
        "by": "Task DY (C-conversion tranche 8)",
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
        if addr_s in PROMOS or addr_s in (
                "0x08361230", "0x0821ff1c"):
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
    LEDGER.write_text(json.dumps(led, indent=1) + "\n")
    print("staged", len(staged), "promotions +", len(stays),
          "stay updates in", TARGET)


if __name__ == "__main__":
    main()
