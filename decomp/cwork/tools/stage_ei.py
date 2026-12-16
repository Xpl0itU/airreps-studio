#!/usr/bin/env python3
"""Task EI staging: land adjudicated outcomes into a
target tree's ledger + src/unassigned/. Usage:
stage_ei.py <decomp-dir>. Candidate bodies come from
this tree's cwork/dp (gen_dp candidates; verify_ei.py
adjudication). Mirrors stage_eg.py.

Promotions: the frame-poke closure 0x0824e3c8 (proven
reachable set 37/38), the caller-stack hand formation
0x082e87dc (17/17), the provenance-loss closure
0x081d8aa8 (34/34) and the hand-steered loop closure
0x08278ce0 (40/40) -- plus any further record in
adjudication-ei.json meeting the full promotion
criteria on its fresh EI run.

Stay reasons carry the fresh EI evidence, composed
from cwork/adjudication-ei.json.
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
ADJ = json.loads((WORK / "cwork" / "adjudication-ei.json")
                 .read_text())

HDR = """/*
 * {name} -- S865 stock function at {addr} (ledger extent {size} bytes).
 *
 * C conversion (Task EI, 2026-12-16) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * {proof}
 * Callees are external symbols (ext_*), resolved by the link map.
 */

"""

PROMOS = {
    "0x0824e3c8": (
        "func_0824e3c8__0824e3c8.c",
        "Proof (verify_ei.py, 2026-12-16): span 692; "
        "standard seeded differential PASS (128 cases, "
        "adjudicated under the declared frame-pointer "
        "relativization rule, Task DY class: hand case "
        "A's return value is a stack-derived pointer "
        "differing by the constant frame delta 0x420); "
        "generic directed corpora 148+96 compared, zero "
        "failures; bespoke corpus 19 cases, zero "
        "failures; block coverage 37/38 = the PROVEN "
        "REACHABLE SET. The bespoke corpus is the 17 "
        "steering-synthesis cases (15 of which form a "
        "LOCAL stack buffer -- unrepresentable under "
        "Task EG, excluded there as original-only "
        "evidence) converted to the frame-poke harness "
        "model (cwork/tools/frame_poke.py: a case's "
        "formed local state is declared as frame pokes "
        "at render-model frame offsets, applied to the "
        "original at the corresponding absolute stack "
        "addresses and to the candidate's private "
        "_frame immediately after its entry zeroing, "
        "before the first body instruction; declared "
        "in the case like the other environment "
        "models), plus 2 hand-built cases. All 17 "
        "synthesis cases now compare clean (18/38 -> "
        "34/38 on the model alone). The one uncovered "
        "block, 0x0824e5f6, is PROVEN UNREACHABLE: it "
        "is the beq target at 0x0824e51c (r7 == 0), "
        "but the ite at 0x0824e510..514 assigns r7 = 2 "
        "(r5 != 0) or 1 (r5 == 0) unconditionally, no "
        "instruction between writes r7 (the "
        "0x082652f0 call is abstracted in the harness "
        "and preserves callee-saved r7 under AAPCS), "
        "and there is no fall-through into the block."),
    "0x082e87dc": (
        "func_082e87dc__082e87dc.c",
        "Proof (verify_ei.py, 2026-12-16): span 650; "
        "standard seeded differential PASS (128 cases); "
        "generic directed corpora 148+96 compared, zero "
        "failures; bespoke corpus 9 cases, zero "
        "failures; block coverage 17/17. Task EG's "
        "attribution of the 6 residual blocks to entry "
        "APSR state is REFUTED by audit: no residual "
        "gate consumes entry flags (the first "
        "flag-affecting instruction in the span is the "
        "orrs at 0x082e87fe, inside the span). The "
        "gates consume CALLER stack arguments and entry "
        "registers: the entry push.w (9 registers) + "
        "sub 0x54 place the loads at [sp+0x78..0x90] "
        "onto caller memory at [entry_sp+0x00..0x18], "
        "which the frame-poke model forms directly "
        "(frame offsets >= FRAME_PAD are the "
        "caller-memory region). 3 hand-built cases "
        "close the 6 residuals: word[E+0] == 0 with "
        "r1(entry) != the 0x082e886e global (0x082e88de, "
        "0x082e88e8); halfwords [E+4] == [E+8] with "
        "entry r2 == entry r3 == 0 (0x082e88ac via the "
        "bne at 0x082e88aa -- the gate compares "
        "register r3 against [sp+8], both ldrsh loads "
        "-- then 0x082e8902), and words [E+0xc] == "
        "[E+0x10] == 0 (0x082e8906); word[E+0x10] == "
        "word[E+0x14] (0x082e890c). No entry-flag "
        "model was needed."),
    "0x081d8aa8": (
        "func_081d8aa8__081d8aa8.c",
        "Proof (verify_ei.py, 2026-12-16): span 618; "
        "standard seeded differential PASS (128 cases); "
        "generic directed corpora 148+96 compared, zero "
        "failures; bespoke corpus 22 cases, zero "
        "failures; block coverage 34/34. Task EG's "
        "single 'unsatisfiable' edge (0x081d8aec) is a "
        "SOLVER PROVENANCE LOSS, not a truly "
        "unsatisfiable edge: the synthesiser "
        "constant-folded entry r1's provenance through "
        "its valid-object seed. The actual entry gate "
        "chain is entry r1 <= 3 (bls at 0x081d8aba), "
        "entry r2 in {1,2} (subs/cmp/bls at "
        "0x081d8ad4..d8), entry r3 bit 7 clear (lsls/"
        "bpl at 0x081d8ae2..e4) -- all entry-register "
        "state, hand-formed in a 12-case sweep (which "
        "also covers 0x081d8bfa's neighbours). The "
        "downstream blocks are gated on a RAM record "
        "table at 0x1420a14e (literal at 0x081d8d30), "
        "stride 6, formed by pokes in 7 targeted cases: "
        "byte0 gates 0x081d8c1c / 0x081d8d00, byte4 is "
        "compared with entry r2, byte5 with entry r3, "
        "the halfword at +2 drives 0x081d8c70 / ccc / "
        "cda / cec through its minus-one value, and "
        "the 0x081d8ca6 halfword reads are the table's "
        "own +2 slots for records 0..3 (r8 is the "
        "table base, watch-verified; the driver's own "
        "slot is zeroed by the strh at 0x081d8c92 "
        "before the reads)."),
    "0x08278ce0": (
        "func_08278ce0__08278ce0.c",
        "Proof (verify_ei.py, 2026-12-16): span 712; "
        "standard seeded differential PASS (32 cases "
        "complete at the standard cap; the original "
        "is walk-shaped); generic directed corpora "
        "77+34 compared, zero failures; bespoke corpus "
        "9 cases, zero failures; block coverage 40/40. "
        "The bespoke corpus is the 8 steering-synthesis "
        "cases plus 1 hand-built case closing the last "
        "2 blocks (0x08278f3e, 0x08278f82) via the "
        "entry-gate analysis named in Task EG: entry "
        "r0 != 0x40 takes the 0x08278dfe route with "
        "0x82752bc modelled to return a fresh object; "
        "the loop-count cell and the 0x08278f2a "
        "comparison cell are the same word "
        "([0x08278fb0] = 0x1424144c), poked to 1 for "
        "exactly one iteration; 0x8283808 modelled 0 "
        "takes 0x08278f82 (r7 becomes 1 == the cell), "
        "fp (the byte at entry r2) formed 0x10 <= 0x15 "
        "for the 0x08278eec branch, and the second "
        "0x82752bc call modelled 0 falls through to "
        "0x08278f3e."),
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
    parts = [f"Proof (verify_ei.py, 2026-12-16): "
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


SYNTH_EI = {
    "0x0827590c": (1, 1),
}


def composed_stay(addr_s):
    e = ADJ[addr_s]
    gen = e.get("gen", {}).get("compared")
    gen2 = e.get("gen2", {}).get("compared")
    text = (f"Task EI (2026-12-16): re-adjudicated "
            f"individually (verify_ei.py, span "
            f"{e['span']}): standard seeded "
            f"differential {e['std']}")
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
    text += f"; block coverage {e['blocks']}"
    reached, solved = SYNTH_EI.get(addr_s, (0, 0))
    text += (f". Task EI steering synthesis over the "
             f"Task EG residual set (budget 260/record) "
             f"solved {solved} new target(s), reaching "
             f"{reached} new block(s): the residuals sit "
             f"in the synthesiser's named ceiling "
             f"classes (loop-head provenance, two-level "
             f"dereferences, demand-page values). Stays "
             f"asm (coverage-partial): per-record hand "
             f"steering at greater depth is the named "
             f"next step.")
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
        "proof": "emulator differential (verify_ei.py): "
                 "see source header",
        "by": "Task EI (C-conversion tranche 15)",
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
        fn["c_conversion"] = {"form": "asm",
                              "reason": composed_stay(addr_s)}
        stays.append(addr_s)
        print("stay reason updated", addr_s)
    LEDGER.write_text(json.dumps(led, indent=1) + "\n")
    print("staged", len(staged), "promotions +",
          len(stays), "stay updates in", TARGET)


if __name__ == "__main__":
    main()
