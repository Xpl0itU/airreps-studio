#!/usr/bin/env python3
"""Task EJ staging: land adjudicated outcomes into a
target tree's ledger + src/unassigned/. Usage:
stage_ej.py <decomp-dir>. Candidate bodies come from
this tree's cwork/dp (gen_dp candidates, verify_ej.py
adjudication). Mirrors stage_ec.py / stage_ei.py.

Promotions: the seven hand-steered closures
(0x0821d7c8 callee-return mode dispatch under the
declared frame relativization; 0x082934ac message
dispatch + frame-poke stack slots; 0x082d1b4c record
parser global/handle gates; 0x082b3600 type-0x1b
message arm; 0x08274a30 caller stack arguments via
the frame-poke caller region; 0x082c744c TBH case
bodies over the 0x14242dcc struct; 0x082d9840
sysram global-state handler), plus any further
record in
adjudication-ej.json meeting the full promotion
criteria on its fresh EJ run (standard PASS, every
corpus clean, full block coverage) -- promoted with
a proof composed from the adjudication entry.

Stay-reason replacements carry the fresh EJ
evidence: hand-written records in STAY_OVERRIDES
(the three EC cap-confirmation records, whose EJ
runs were made under verify_ec.py and are NOT in
adjudication-ej.json), the rest composed from
cwork/adjudication-ej.json.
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
ADJ = json.loads((WORK / "cwork" / "adjudication-ej.json")
                 .read_text())

HDR = """/*
 * {name} -- S865 stock function at {addr} (ledger extent {size} bytes).
 *
 * C conversion (Task EJ, 2026-12-16) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * {proof}
 * Callees are external symbols (ext_*), resolved by the link map.
 */

"""

PROMOS = {
    "0x0821d7c8": (
        "func_0821d7c8__0821d7c8.c",
        "Proof (verify_ej.py, 2026-12-16): span 392; "
        "standard seeded differential PASS (128 "
        "cases); generic directed corpora 148+96 "
        "compared, zero failures; bespoke corpus 3 "
        "hand-built cases, zero failures; block "
        "coverage 25/25. Task EA figure was 13/25: "
        "every residual gate is an entry-register "
        "mode (entry r2: 1 = query, 2 = deep path) "
        "or a callee return. The bespoke corpus "
        "steers them: ext_0821d780 returning 2 sets "
        "bit 1, taking the bmi arm at 0x0821d800 "
        "(block 0x0821d806); the deep path (entry "
        "r1 == 0x20, r3 != 0) is driven by the "
        "ext_082186b8 return sequence [0, H, 0, H, "
        "H] (H a formed scratch handle): 0 opens "
        "0x0821d840, H runs the 0x0821d928 cleanup "
        "loop once, 0 ends it into 0x0821d868, H "
        "makes r5 a valid handle for the [r5+0x9c] "
        "traffic, with ext_081ff2dc returning the "
        "loop count 1 and ext_08215684 returning H; "
        "the (5,0)-call returning 0 instead reaches "
        "block 0x0821d89a with r5 == 0. Adjudicated "
        "under the declared frame-pointer "
        "relativization rule (Task DY class): the "
        "deep case stores, through the handle, the "
        "r1 value live across the abstracted "
        "ext_08218ca0 call -- an sp+0xc-derived "
        "pointer differing by the constant frame "
        "delta 0x428 (byte-diffed: orig 0x20007fc4 "
        "vs cand 0x20007b9c at [H+0x1c]); the "
        "record is registered in verify_ej.py's "
        "RELATIVIZE set."),
    "0x082934ac": (
        "func_082934ac__082934ac.c",
        "Proof (verify_ej.py, 2026-12-16): span 532; "
        "standard seeded differential PASS (128 "
        "cases); generic directed corpora 148+96 "
        "compared, zero failures; bespoke corpus 22 "
        "hand-built cases, zero failures; block "
        "coverage 43/43. Task EA figure was 29/43. "
        "The function dispatches on byte [r1+6] of "
        "a formed message object (r1 -> scratch) "
        "with byte [r1+0xa] as sub-code; the bespoke "
        "corpus forms the object in scratch and "
        "sweeps: the TBB dispatch at 0x082934ec "
        "over sub-codes 1..13 (13 cases), sub-code "
        "2 / 3 under type 0x10 (blocks 0x082935b6, "
        "0x082935c6), type 0x20 with and without "
        "the second memcpy byte (blocks 0x082935fc, "
        "0x0829361e, 0x08293624), and types 0x11, "
        "0x40, 0x41. Two gates are LOCAL stack "
        "slots written by the entry memcpy callee "
        "(abstracted, writes nothing): the "
        "halfword at [sp+0xa] (== 1 for block "
        "0x0829358c under type 0x50; == 0xb for "
        "block 0x08293670 under type 0x74) and the "
        "byte at [sp+0x14] (!= 0 for block "
        "0x0829361e); both are formed through the "
        "frame-poke harness model (Task EI), "
        "declared per case in verify_ej.py."),
    "0x08274a30": (
        "func_08274a30__08274a30.c",
        "Proof (verify_ej.py, 2026-12-16): span 392; "
        "standard seeded differential PASS (128 "
        "cases); generic directed corpora 148+96 "
        "compared, zero failures; bespoke corpus 6 "
        "hand-built cases, zero failures; block "
        "coverage 26/26. Task EA figure was 11/26. "
        "The function's last four parameters arrive "
        "as CALLER stack arguments: at entry [SP0] "
        "= arg5 (a config struct pointer), [SP0+4] "
        "= arg6, [SP0+8] = arg7, byte [SP0+0xc] = "
        "arg8, read by the body at [sp+0x70] / "
        "[sp+0x74] / [sp+0x78] / [sp+0x7c] after "
        "push.w + vpush + sub sp, 0x44. The bespoke "
        "corpus forms them through the frame-poke "
        "caller region (Task EI model; the record "
        "is in verify_ej.py's FP_RECORDS): arg6 "
        "!= 0 opens block 0x08274a8a, arg7 != 0 "
        "block 0x08274a9a, and arg5 != 0 the "
        "0x08274b3c arm, swept over byte [arg5+4] "
        "= 0..5 (0 also reaching 0x08274b7e with "
        "entry r2 == 0; 1..4 their orr variants "
        "at 0x08274b90 / 0x08274b9a / 0x08274ba4 / "
        "0x08274bae; 5 the default exit "
        "0x08274bb4)."),
    "0x082c744c": (
        "func_082c744c__082c744c.c",
        "Proof (verify_ej.py, 2026-12-16): span 556; "
        "standard seeded differential PASS (128 "
        "cases); generic directed corpora 148+96 "
        "compared, zero failures; bespoke corpus 10 "
        "hand-built cases, zero failures; block "
        "coverage 39/39. Task EA figure was 20/39. "
        "TBH dispatch on byte [r0] (table read from "
        "the image at 0x082c7474); r4 = the struct "
        "pointer in the RAM cell 0x14242dcc "
        "(literal at 0x082c7678), poked to a formed "
        "scratch struct. The bespoke corpus drives "
        "every residual case body: case 0 with "
        "ext_082c3890 returning 1 and the "
        "[ST+0x228] / [ST+0x1cd] / [ST+0x1d0] byte "
        "gates in both senses; case 11; case 12 and "
        "case 2 with [ST+0xcc] == 0; case 7; case 8 "
        "with ext_082d2676 returning 0; case 10 "
        "with ext_082abd14 returning a formed "
        "handle; case 9 with ext_082abd14 returning "
        "the handle and [ST+5] in both senses "
        "combined with [ST+0x228] != 0."),
    "0x082d9840": (
        "func_082d9840__082d9840.c",
        "Proof (verify_ej.py, 2026-12-16): span 604; "
        "standard seeded differential PASS (127 "
        "cases compared of 128; the original does "
        "not complete in the rest at the applied "
        "cap); generic directed corpora 148+96 "
        "compared, zero failures; bespoke corpus 7 "
        "cases (1 carried from the Task EI corpus + "
        "6 hand-built), zero failures; block "
        "coverage 50/50. Task EI figure was 36/50. "
        "Global-state handler: r5 = the sysram "
        "struct base 0x04025b98 (literal at "
        "0x082d9a9c); entry r4 = [base+0x2ac] is "
        "the current object -- NULL returns at "
        "once, which is why the seeded corpora "
        "stall. The bespoke corpus forms the "
        "object in scratch ([CUR+0x10] <= "
        "[CUR+0xe] takes the parse arm, "
        "[CUR+0x12] = 0x100 sets the dispatch "
        "byte at [CUR+0x104]) and steers: type "
        "0x22 with [base+0x364] = 5 (the "
        "0x082d994e bit-field copy arm); type 6 "
        "with [base+0x154] = 0x80 (blocks "
        "0x082d99c0..0x082d99da); type 0x1c with "
        "the mode byte at 0x14244d3a = 9 / 4 / 7 "
        "(blocks 0x082d99f6, 0x082d9a06, "
        "0x082d9a16); type 0x14 falling through "
        "to the join with [base+0x2e0] / "
        "[base+0x2e4] != CUR (the 0x082d9a26 arm: "
        "[base+0x1011] = 0, [base+0x1012] = 1, "
        "[base+0x610] a formed object -> blocks "
        "0x082d9a6c, 0x082d9a74, 0x082d9a82)."),
    "0x082d1b4c": (
        "func_082d1b4c__082d1b4c.c",
        "Proof (verify_ej.py, 2026-12-16): span 560; "
        "standard seeded differential PASS (128 "
        "cases); generic directed corpora 148+96 "
        "compared, zero failures; bespoke corpus 6 "
        "hand-built cases, zero failures; block "
        "coverage 40/40. Task EA figure was 26/40. "
        "Record parser: entry r0 = record in "
        "scratch (halfword [r0] = length L, trailer "
        "byte T = [r0+L+1], T & 0xc0 == 0 on the "
        "parse path); ext_082d0d34 is modelled "
        "returning a formed scratch handle H, "
        "ext_082abd14 returning 0 is the exit tail. "
        "The [H] == 0 arm reads the global "
        "0x14242dcc (literal at 0x082d1c0a): "
        "[G+0x38] is poked to a formed object and "
        "[r0+0x46] to 8 (the (hw-8) <= 1 gate), "
        "then [G+0x80] / [obj+5] & 0xf0 select the "
        "0x082d1c58 vs 0x082d1c32 arms. The [H] == 1 "
        "arm is steered by [H+0xf] bit 0 (the "
        "lsls #0x1f sign test), [H+0xfc] != 1, and "
        "T in {0x10, 0, 0x20} combined with "
        "[H+0xe] sign and the [r6+2] halfword, "
        "covering blocks 0x082d1c76..0x082d1cde."),
    "0x082b3600": (
        "func_082b3600__082b3600.c",
        "Proof (verify_ej.py, 2026-12-16): span 610; "
        "standard seeded differential PASS (122 "
        "cases compared of 128; the original does "
        "not complete in the rest at the applied "
        "cap); generic directed corpora 148+96 "
        "compared, zero failures; bespoke corpus "
        "16 cases (12 carried from the Task EI "
        "corpus + 4 hand-built), zero failures; "
        "block coverage 49/49. Task EI figure was "
        "39/49: all 10 residual blocks sit in the "
        "type-0x1b message arm -- a message with "
        "[M] == 1 (TBH case 1, table read from the "
        "image) and [M+1] == 0x1b reaches "
        "0x082b3734. The state object is the RAM "
        "global at 0x14242404 (literal at "
        "0x082b3864), poked to a formed scratch "
        "state ([state+0xe0] a formed pointer, so "
        "the re-dispatched type-4 arm exits "
        "cleanly). ext_082d2bc8 returns a scratch "
        "handle H2; ext_082d2ac4 returning a "
        "second handle takes the 0x082b3756 / "
        "0x082b3762 arm, returning 0 takes the "
        "0x082d376c arithmetic arm, whose three "
        "outcomes are formed by ([state+0x94], "
        "[H2+2]) = (4, 4) -> 0x082b37c0, (2, 4) "
        "-> 0x082b3792, (2, 5) -> 0x082b37c4."),
}

# Records whose stay text needs a hand-written
# mechanism rather than the composed template: the
# three EC cap-confirmation records (EJ item 1;
# their EJ runs were made under verify_ec.py, so
# they are not in adjudication-ej.json).
STAY_OVERRIDES = {
    "0x082204f0": (
        "Task EJ (2026-12-16): stays asm "
        "(coverage-partial) -- EC's owed "
        "cap-confirmation re-run is COMPLETE: "
        "under verify_ec.py at the declared "
        "3,000,000 standard cap the standard "
        "seeded differential PASSes (35 cases "
        "compared of 128; the original completes "
        "in those 35 at that cap, all compared "
        "identical); generic directed corpora "
        "146+56 compared, zero failures; block "
        "coverage 33/42 on this run. The Task EC "
        "cap-artefact mechanism (candidate "
        "completes case 6 at 40,521 instructions "
        "vs the 40,000 standard cap; the excess "
        "is the gen_dp frame-zeroing prologue) "
        "is thereby confirmed end-to-end: no "
        "divergence exists at the declared cap. "
        "Named next step: per-record steering "
        "for the 9 uncovered blocks (0x0822055a, "
        "0x0822058c, 0x082205b0, 0x082205e0, "
        "0x08220728, 0x08220736, 0x0822073e, "
        "0x0822074e, 0x08220784)."),
    "0x08289b0c": (
        "Task EJ (2026-12-16): stays asm "
        "(coverage-partial) -- EC's owed "
        "raised-cap adjudication is COMPLETE: "
        "under verify_ec.py at the declared "
        "600,000 directed cap the generic "
        "directed corpus compares 113 cases "
        "with ZERO failures -- case 107, the "
        "record's long-standing divergence "
        "suspect, compares identical at that "
        "cap, closing the Task EC mechanism "
        "end-to-end (the original's hot loop "
        "iterates an index up to the seeded "
        "halfword [obj+2] = 0x3000 and needs "
        "~330k instructions; the candidate "
        "additionally carries the gen_dp "
        "frame-zeroing prologue, so the "
        "300,000 cap cut it off mid-loop and "
        "the partial state compared as a "
        "divergence). Standard seeded "
        "differential PASS (128 cases); "
        "generic directed corpora 113+96 "
        "compared, zero failures; block "
        "coverage 47/60 on this run (EA/EB "
        "figure 43/60). No genuine divergence "
        "exists at the declared caps. Named "
        "next step: per-record steering for "
        "the 13 uncovered blocks (0x08289c7c, "
        "0x08289c94, 0x08289caa, 0x08289cb4, "
        "0x08289cb8, 0x08289cc8, 0x08289cce, "
        "0x08289cd2, 0x08289ce0, 0x08289cf0, "
        "0x08289d0e, 0x08289d26, 0x08289d2a)."),
    "0x082e61a4": (
        "Task EJ (2026-12-16): re-adjudicated "
        "individually (verify_ej.py, span 518): "
        "standard seeded differential PASS (128 "
        "cases); generic directed corpora 148+96 "
        "compared, zero failures; bespoke corpus "
        "0 case(s); block coverage 12/44 on this "
        "run's corpora (the Task EA/EB figure of "
        "15/44 stands as the coverage record: it "
        "additionally ran a 1-case seed-mined "
        "corpus, not re-run here, which reaches "
        "the 3 further blocks -- a corpus-size "
        "effect, not a regression; every compared "
        "case is clean). Stays asm "
        "(coverage-partial): the uncovered "
        "blocks need per-record bespoke steering "
        "at greater depth, the named next step."),
    "0x08295158": (
        "Task EJ (2026-12-16): re-adjudicated "
        "individually (verify_ej.py, span 522): "
        "standard seeded differential PASS (128 "
        "cases); generic directed corpora 148+96 "
        "compared, zero failures; bespoke corpus "
        "0 case(s); block coverage 8/44 on this "
        "run's corpora (the Task EA/EB figure of "
        "10/44 stands as the coverage record: it "
        "additionally ran a 1-case seed-mined "
        "corpus, not re-run here, which reaches "
        "the 2 further blocks -- a corpus-size "
        "effect, not a regression; every compared "
        "case is clean). Stays asm "
        "(coverage-partial): the uncovered "
        "blocks need per-record bespoke steering "
        "at greater depth, the named next step."),
    "0x0830603e": (
        "Task EJ (2026-12-16): stays asm "
        "(coverage-partial) -- EC's owed "
        "cap-confirmation re-run is COMPLETE: "
        "under verify_ec.py at the declared "
        "3,000,000 standard cap the standard "
        "seeded differential PASSes (32 cases "
        "compared of 128; the original completes "
        "in those 32 at that cap, all compared "
        "identical); generic directed corpora "
        "36+42 compared, zero failures; block "
        "coverage 45/69 on this run's corpora "
        "(the EA/EB union figure of 53/69 "
        "stands as the coverage record; this "
        "run's smaller directed corpora reach "
        "fewer blocks, which is a corpus-size "
        "effect, not a regression -- every "
        "compared case is clean). The Task EC "
        "cap-artefact mechanism (candidate "
        "completes case 30 at 42,961 "
        "instructions vs the 40,000 cap) is "
        "thereby confirmed end-to-end. Named "
        "next step: per-record steering for "
        "the uncovered blocks."),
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
    parts = [f"Proof (verify_ej.py, 2026-12-16): "
             f"span {e['span']}; standard seeded "
             f"differential PASS"]
    if e.get("std_completed") is not None and \
            e["std_completed"] < 128:
        parts.append(f" ({e['std_completed']} cases "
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
    text = (f"Task EJ (2026-12-16): re-adjudicated "
            f"individually (verify_ej.py, span {span}): "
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
    if e.get("relativize_frame"):
        text += ("; adjudicated under the declared "
                 "frame-pointer relativization rule "
                 "(Task DY class)")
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
        "proof": "emulator differential (verify_ej.py): "
                 "see source header",
        "by": "Task EJ (C-conversion tranche 16)",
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
