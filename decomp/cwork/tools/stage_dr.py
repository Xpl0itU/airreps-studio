#!/usr/bin/env python3
"""Task DR staging: land adjudicated outcomes into a target
tree's ledger + src/unassigned/. Usage: stage_dr.py <decomp-dir>.
Candidate bodies always come from the work tree's cwork/dp
(gen_dp candidates, verify_dr.py adjudication).

Promotions:
- two multi-row units (0x0828a3dc span 2256, 26 rows;
  0x082d447c span 1018, 4 rows) — the unit starts were
  unattempted rows, their in-span rows convert with them;
- three fragments adjudicated at their true entry points
  (0x08282898, 0x08282c98, 0x0828331c);
- six coverage-partial band singles promoted at full
  coverage after bespoke steering (verify_dr.py).
Stay-reason replacements carry the fresh DR evidence for the
records that resisted. Mirrors stage_dq.py.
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
 * C conversion (Task DR, 2026-12-15) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * {proof}
 * Callees are external symbols (ext_*), resolved by the link map.
 */

"""

# start: (span, blocks, proof detail, [(record, role)])
UNITS = {
    "0x0828a3dc": (2256, "131/131",
                   "the head TBH on (a1-1) with 12 cases, the "
                   "word-table jump at 0x0828a458 (34 entries, "
                   "sim wtab support added this tranche), and "
                   "the three deeper TBHs steered via callee "
                   "sequence models, a callee write model for "
                   "the frame halfword, and object field pokes; "
                   "94 bespoke cases",
                   [("0x0828a3dc", "start"),
                    ("0x0828a434", "frag"), ("0x0828a4e4", "frag"),
                    ("0x0828a4f8", "frag"), ("0x0828a510", "frag"),
                    ("0x0828a51a", "frag"), ("0x0828a532", "frag"),
                    ("0x0828a53c", "frag"), ("0x0828a546", "frag"),
                    ("0x0828a550", "frag"), ("0x0828a55a", "frag"),
                    ("0x0828a56c", "frag"), ("0x0828a57e", "frag"),
                    ("0x0828a588", "frag"), ("0x0828a5a0", "frag"),
                    ("0x0828a5b8", "frag"), ("0x0828a5d0", "frag"),
                    ("0x0828a5da", "frag"), ("0x0828a61e", "frag"),
                    ("0x0828a636", "frag"), ("0x0828a64e", "frag"),
                    ("0x0828a670", "frag"), ("0x0828a6ae", "frag"),
                    ("0x0828a6c6", "frag"), ("0x0828a6dc", "frag"),
                    ("0x0828a74c", "frag")]),
    "0x082d447c": (1018, "44/44",
                   "the self-relative message dispatch (byte at "
                   "a0+hw[a0]+4: <=7 and 0x16..0x3f exit, 8..21 "
                   "TBH, 0x40/0x41/0x87 deep path) incl. the two "
                   "blocks behind the persistent-global gate "
                   "byte at 0x14242dcc+0x81, whose seeded value "
                   "is 1 for the bespoke case seeds used; 38 "
                   "bespoke cases",
                   [("0x082d447c", "start"),
                    ("0x082d4834", "frag"), ("0x082d4838", "frag"),
                    ("0x082d483c", "frag")]),
    "0x08282898": (20, "1/1",
                   "true entry identified (the recorded "
                   "enclosure 0x08281b94 was wrong; this row is "
                   "a standalone leaf)",
                   [("0x08282898", "start")]),
    "0x08282c98": (28, "3/3",
                   "true entry identified (the recorded "
                   "enclosure 0x08281b94 was wrong; standalone "
                   "accessor entry)",
                   [("0x08282c98", "start")]),
    "0x0828331c": (4, "1/1",
                   "true entry identified (a lone b.w thunk, "
                   "standalone)",
                   [("0x0828331c", "start")]),
}

# addr: (span, blocks, gen/gen2 compared, bespoke compared,
#        bespoke detail)
SINGLES = {
    "0x08275c98": (106, "8/8", "148/96", 5,
                   "get-or-create: ext_08281ef2 hit/miss, "
                   "ext_08274f34 create, ext_082953fc modelled "
                   "with a write setting the object halfword "
                   "+0x14 to 5 so the final check block runs, "
                   "ext_08295434 both outcomes"),
    "0x08205ce8": (558, "36/36", "148/96", 5,
                   "head memcmp (ext_0820c214) modelled 0 for "
                   "the 0x08205d30 block; the two table scans "
                   "run out under a 17-nonzero-then-0 compare "
                   "sequence for the 0x08205ec4 block"),
    "0x082c68cc": (562, "24/24", "148/96", 8,
                   "TBH on byte[a0] 0..5 with the head gate "
                   "byte at 0x14242dcc+4 poked nonzero; case 3 "
                   "via ext_082d2ac4 sequences (0, record) and "
                   "(0, 0), case 4 via ext_082d261e 0 with "
                   "ext_082d26d0 0"),
    "0x08305498": (520, "45/45", "148/96", 10,
                   "calendar decomposition: state pointer "
                   "poked through its pool global (0x14208d8c); "
                   "the 64-bit bound compare at 0x08305528 "
                   "steered by the hi/lo field split; the "
                   "month-rollover cluster reached with the "
                   "seconds field [a0+0x28] = 3600 driving "
                   "the hour field negative, day counter 1, "
                   "month indices 0/3 and a year sweep"),
    "0x0828cd14": (676, "52/52", "148/96", 11,
                   "ledger extent 584 truncates this TBH "
                   "dispatcher (case target 0x0828cf74 lies "
                   "outside); adjudicated at the true span "
                   "676 under the programme extent rule. TBH "
                   "on a0-1, 7 cases: case 1 via "
                   "ext_08285efc/ext_0828cc18 (compare "
                   "constant 0x03fffff2), case 3 via the "
                   "ext_083064a6 call sequence, case 4 via "
                   "ext_0828cc18 == 0x03fffff2"),
    "0x08206fc4": (558, "28/28", "75/89", 0,
                   "walk-shaped: the generic corpora complete "
                   "only under raised insn caps (gen at "
                   "3,000,000; gen2 at 10,000,000 — the 300k "
                   "failures were cap artefacts, DP's "
                   "standing note); standard corpus PASS, "
                   "block coverage full from the generic "
                   "corpora alone"),
}

STAYS = {
    "0x08252600": (
        "Task DR (2026-12-15): sim word-table-jump support "
        "landed (this unit holds two: 0x082526b0, 6 entries; "
        "0x08252b58, 25 entries) and the unit adjudicated at "
        "span 2668: standard PASS, generic corpora 244 "
        "compared zero failures, bespoke steering (the "
        "ext_081f424a object-lookup modelled to 0 and to a "
        "scratch object; second-table index sweep) raises "
        "coverage to 58/158 blocks, zero failures. The "
        "remaining 100 blocks are the deep per-message case "
        "bodies, each gated on its own found-object field "
        "state; they need per-body steering rounds beyond "
        "this tranche. Stays asm (coverage-partial)."),
    "0x081ca1ac": (
        "Task DR (2026-12-15): the soft-float double core, "
        "adjudicated whole at span 632: standard PASS, "
        "generic corpora 244 compared zero failures, bespoke "
        "30 cases zero failures, coverage 40/41 blocks. The "
        "one uncovered block, 0x081ca3b2, is provably "
        "unreachable: its only predecessor chain enters "
        "block 0x081ca39a only via the Z=1 arm of the beq at "
        "0x081ca1d2, and on every such path the re-tests at "
        "0x081ca39a/0x081ca3a6 route to 0x081ca3fa or "
        "0x081ca3be, never to 0x081ca3b2 (full case analysis "
        "in RESULTS-DR.md). Per the 0x08273894 precedent a "
        "unit with provably unreachable blocks stays asm."),
    "0x081ca424": (
        "Task DR (2026-12-15): tail-branch wrapper into the "
        "shared soft-float body at 0x081ca2e4 (a backward "
        "branch to an earlier address); a single-entry "
        "forward-span candidate cannot express it. The "
        "shared body itself is differentially verified from "
        "the main entry 0x081ca1ac (40/41 blocks, one "
        "provably unreachable). Stays asm; the named "
        "machinery step is multi-entry candidates."),
    "0x081ca42e": (
        "Task DR (2026-12-15): tail-branch wrapper into the "
        "shared soft-float body at 0x081ca2e4 (backward "
        "branch, out of any forward span from this entry). "
        "Stays asm; see 0x081ca424 for the mechanism and "
        "the multi-entry-candidate next step."),
    "0x081ca444": (
        "Task DR (2026-12-15): fragment heading the wrapper "
        "at 0x081ca44e, which tail-branches backward into "
        "the shared soft-float body at 0x081ca2e4. Stays "
        "asm; see 0x081ca424."),
    "0x081ca44e": (
        "Task DR (2026-12-15): tail-branch wrapper into the "
        "shared soft-float body at 0x081ca2e4 (backward "
        "branch, out of any forward span from this entry). "
        "Stays asm; see 0x081ca424."),
    "0x081ca468": (
        "Task DR (2026-12-15): fragment of the soft-float "
        "wrapper cluster sharing the body at 0x081ca2e4; "
        "not a standalone forward-span unit. Stays asm; "
        "see 0x081ca424."),
    "0x0829598c": (
        "Task DR (2026-12-15): packet validator adjudicated "
        "at span 118: block coverage 13/13, generic corpora "
        "244 compared zero failures and bespoke 8 cases "
        "zero failures — all under a raised 3,000,000 insn "
        "cap (the checksum loop over a seeded packet of up "
        "to 64 KB; the 300k failures were cap artefacts). "
        "The standard corpus's own harness cap is fixed at "
        "40,000 insns and its verdict is INCONCLUSIVE (84 "
        "of 128 cases compared, the candidate needing more "
        "than 40k insns on long-packet cases where the "
        "original completes). Per the programme's standing "
        "practice (cf. Task DQ's INCONCLUSIVE stays) it "
        "does not promote on an INCONCLUSIVE standard "
        "verdict. Stays asm; the unblocking step is a "
        "cap-raised standard-corpus run in the harness."),
    "0x0827a380": (
        "Task DR (2026-12-15): linear search over a table "
        "whose base/count come from ext_081fd9d0's "
        "out-pointer. Bespoke corpus (empty table, miss, "
        "hit at index 0 and 1, single entry) compares 5/5 "
        "zero failures at full block coverage 6/6. The "
        "standard and generic corpora are environmentally "
        "infeasible for this record: under the default "
        "stub the table walk runs over demand-mapped "
        "memory to the insn cap on nearly every case "
        "(a 900 s bounded full-ladder run did not "
        "finish). Stays asm on harness throughput, not on "
        "any observed divergence."),
    "0x081ce0e0": (
        "Task DR (2026-12-15): standard PASS, generic "
        "corpora 138 compared zero failures, seed-mined "
        "bespoke corpora (43 cases) raise coverage to "
        "25/27 blocks. The two remaining blocks need "
        "compound seeded-state conditions the mining did "
        "not reach: 0x081ce140 (byte at 0xa2040000 equal "
        "to ubfx of the word at 0xa2040200 on a path the "
        "mined shapes do not take) and 0x081ce282 (the "
        "counter byte at 0x14209490 == 0x13 with the loop "
        "counter zero at 0x081ce264). Stays asm "
        "(coverage-partial)."),
    "0x0822b20c": (
        "Task DR (2026-12-15): base ladder: standard "
        "INCONCLUSIVE (51 cases compared), generic corpora "
        "183 compared zero failures, coverage 47/59 "
        "blocks. Does not promote on an INCONCLUSIVE "
        "standard verdict; the uncovered blocks also "
        "remain. Stays asm."),
}

# Base-ladder outcomes for the remaining item-3 records
# (standard PASS, generic corpora zero failures in every
# case; bespoke steering not attempted this tranche).
BATCH_STAYS = {
    "0x081fde74": (342, "9/35"), "0x08274a30": (392, "11/26"),
    "0x08201284": (410, "11/32"), "0x08295798": (444, "9/36"),
    "0x082745ac": (456, "3/43"), "0x081dce68": (516, "26/51"),
    "0x082e61a4": (518, "12/44"), "0x08295158": (522, "8/44"),
    "0x082c5dec": (528, "24/43"), "0x0824d5d4": (530, "8/35"),
    "0x082934ac": (532, "29/43"), "0x08350ed4": (534, "25/52"),
    "0x082f94c0": (536, "5/34"), "0x082388a0": (540, "9/59"),
    "0x08348098": (550, "8/50"), "0x082c744c": (556, "20/39"),
    "0x082d1b4c": (560, "26/40"), "0x08200e04": (576, "27/36"),
}


def body_of(path):
    body = path.read_text()
    cut = body.find("*/")
    assert cut > 0, path
    return body[cut + 2:].lstrip("\n")


def set_promo(led, addr_s, source_rel, proof, role_note=""):
    fn = led[addr_s]
    fn["c_conversion"] = {
        "form": "C-semantic",
        "source": source_rel,
        "proof": proof,
        "by": "Task DR (C-conversion tranche 6)",
        "date": "2026-12-15",
    }


def main():
    led = json.loads(LEDGER.read_text())
    staged = []
    for start_s, (span, blocks, detail, records) in UNITS.items():
        src_body = body_of(DPD / f"func_{start_s[2:]}__"
                           f"{start_s[2:]}.c")
        sfn = led[start_s]
        sname = sfn.get("name") or f"func_{start_s[2:]}"
        out = SRC / f"{sname}__{start_s[2:]}.c"
        assert not out.exists(), out
        frags = [a for a, r in records if r == "frag"]
        proof = (f"Proof (verify_dr.py, 2026-12-15): unit "
                 f"adjudicated whole at span {span} (unit "
                 f"start {start_s}): standard 128-case seeded "
                 f"differential PASS, generic directed corpora "
                 f"244 compared zero failures, bespoke corpus "
                 f"zero failures ({detail}); block coverage "
                 f"{blocks}.")
        out.write_text(HDR.format(name=sname, addr=start_s,
                                  size=sfn["size"], proof=proof)
                       + src_body)
        src_rel = f"src/unassigned/{out.name}"
        print("unit file", start_s, "->", src_rel)
        for addr_s, role in records:
            fn = led[addr_s]
            cur = fn.get("c_conversion")
            assert cur is None, (addr_s, cur)
            if role == "start":
                pf = ("emulator differential (verify_dr.py): "
                      "see source header")
            else:
                pf = (f"Converted as part of its enclosing "
                      f"unit {start_s} (span {span}); the "
                      f"record's blocks are inside the unit "
                      f"span and covered by the unit proof in "
                      f"the source header.")
            set_promo(led, addr_s, src_rel, pf)
            staged.append(addr_s)
            print("promoted", role, addr_s, "via", start_s)
    for addr_s, (span, blocks, gg, nb, detail) in SINGLES.items():
        fn = led[addr_s]
        cur = fn.get("c_conversion")
        assert cur is not None and cur["form"] == "asm", \
            (addr_s, cur)
        name = fn.get("name") or f"func_{addr_s[2:]}"
        proof = (f"Proof (verify_dr.py, 2026-12-15): span "
                 f"{span}; standard 128-case seeded "
                 f"differential PASS; generic directed "
                 f"corpora {gg} compared, zero failures; "
                 f"bespoke corpus ({nb} cases: {detail}) "
                 f"zero failures; block coverage {blocks}.")
        out = SRC / f"{name}__{addr_s[2:]}.c"
        assert not out.exists(), out
        out.write_text(HDR.format(name=name, addr=addr_s,
                                  size=fn["size"], proof=proof)
                       + body_of(DPD / f"func_{addr_s[2:]}__"
                                 f"{addr_s[2:]}.c"))
        set_promo(led, addr_s, f"src/unassigned/{out.name}",
                  "emulator differential (verify_dr.py): see "
                  "source header")
        staged.append(addr_s)
        print("promoted", addr_s, "->", out.name)
    # Only records already carrying form "asm" get a ledger
    # reason replacement. Records with c_conversion None
    # (0x08252600, the divider wrappers/fragments) keep their
    # form untouched — their DR dispositions are recorded
    # in adjudication-dr.json, the DQ fragments precedent.
    LEDGER_STAYS = ("0x081ca1ac", "0x0829598c", "0x0827a380",
                    "0x081ce0e0", "0x0822b20c")
    for addr_s, reason in STAYS.items():
        if addr_s not in LEDGER_STAYS:
            print("stay recorded (ledger untouched)", addr_s)
            continue
        fn = led[addr_s]
        cur = fn.get("c_conversion")
        assert cur is not None and cur["form"] == "asm", \
            (addr_s, cur)
        fn["c_conversion"] = {"form": "asm", "reason": reason}
        print("stay reason updated", addr_s)
    for addr_s, (size, blocks) in BATCH_STAYS.items():
        fn = led[addr_s]
        cur = fn.get("c_conversion")
        assert cur is not None and cur["form"] == "asm", \
            (addr_s, cur)
        fn["c_conversion"] = {
            "form": "asm",
            "reason": (
                f"Task DR (2026-12-15): base ladder at span "
                f"{size}: standard 128-case seeded "
                f"differential PASS, generic directed "
                f"corpora 244 compared, zero failures; "
                f"block coverage {blocks}. Bespoke steering "
                f"not attempted this tranche (the tranche "
                f"steered the smallest/named records first); "
                f"stays asm (coverage-partial), bespoke "
                f"per-record steering is the named next "
                f"step.")}
        print("stay reason updated", addr_s)
    LEDGER.write_text(json.dumps(led, indent=1) + "\n")
    print("staged", len(staged), "promotions +",
          len(STAYS) + len(BATCH_STAYS), "stay updates in",
          TARGET)


if __name__ == "__main__":
    main()
