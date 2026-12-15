#!/usr/bin/env python3
"""Task DQ staging: land adjudicated outcomes into a target
tree's ledger + src/unassigned/. Usage: stage_dq.py <decomp-dir>.
Candidate bodies always come from the work tree's cwork.
Promotions: 11 band records (items 1-2, verify_dq.py bespoke
corpora at full coverage) and 11 prologue-scan unit records
(item 3: 9 fragments + 2 enclosing starts, adjudicate_dq.py).
Plus the 0x08273894 stay-reason replacement (33/35; the last
two blocks are provably unreachable). Mirrors stage_dp.py.
"""
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
WORK = HERE.parent.parent
TARGET = Path(sys.argv[1]).resolve()
LEDGER = TARGET / "ledger.json"
SRC = TARGET / "src" / "unassigned"
BAND = WORK / "cwork" / "band3" / "band-sim"
DPD = WORK / "cwork" / "dp"

HDR = """/*
 * {name} -- S865 stock function at {addr} (ledger extent {size} bytes).
 *
 * C conversion (Task DQ, 2026-12-15) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * {proof}
 * Callees are external symbols (ext_*), resolved by the link map.
 */

"""

BAND_PROMO = {
    "0x08272764": (298, 1, "20/20",
                   "the a0==0 entry path where hw[a2+4] equals "
                   "hw[a3+5] and both pool flag words (halfword at "
                   "the 0x08272862 literal, word at the 0x0827286e "
                   "literal) are nonzero"),
    "0x08295c10": (312, 3, "23/23",
                   "state-struct cases with the mode byte "
                   "[state+8] == 0x40 (sub-state 2 and 1, a1 zero "
                   "and nonzero), the node pointer at [state+4] "
                   "and ext_08281ef2 modelled to a scratch object"),
    "0x08272a9c": (270, 5, "25/25",
                   "the a1 == pool-constant gate (both shift "
                   "classes), the [r8+0x128] list-pop with node "
                   "halfword+0x14 == 0x2042 and ext_0826c668 "
                   "nonzero, the empty-list a2-low-byte 1 and 3 "
                   "dispatches, and the a1 == 0x10FFFFFF sentinel "
                   "block"),
    "0x081fe89c": (362, 2, "21/21",
                   "ext_08221b84 modelled to 0x40 with the "
                   "ext_081fdff0 call sequence steered per call "
                   "site (0, 2, then 1 returning nonzero, then 0 "
                   "returning a nonzero object), and to 0x10 with "
                   "ext_0820c214 returning 0 through the six-step "
                   "0x30-bit scan loop"),
    "0x081ff8f0": (378, 3, "26/26",
                   "ext_0822002c returning 1 (the <= 1 exit) and "
                   "2 with ext_08221b84 returning a value with no "
                   "0x30 bits, the two ext_081fed7c calls steered "
                   "(0,0) and (0, object) with the object's "
                   "+0x18/+0x20 fields all-ones so the final "
                   "mask expression yields 0"),
    "0x082822e4": (414, 5, "28/28",
                   "allocator slow path: the class-0 entry's block "
                   "pointer at [T+0x14] with size word 0x1000 and "
                   "[fp] == 4 (split path incl. the [fp]==4-only "
                   "blocks), a huge size word for the not-blo "
                   "[fp]==4 fallthrough, and size == cursor + "
                   "0x100 for the blo exit"),
    "0x082743c4": (420, 13, "38/38",
                   "per-gate cases over the two pool constants "
                   "and the 0x10FFFFFF sentinel: r4 zero/nonzero "
                   "via a3 and ext_08281a7a, byte[a2+6] bits 0 "
                   "and 4, byte[a2+8] in {1,2,3}, byte[ret+0xb] "
                   "== 4 and != 4, and the [base+0x124] list-pop "
                   "with ext_0826c668 returning 0 and nonzero"),
    "0x08213910": (328, 30, "30/30",
                   "a sweep of all 24 TBB indices (a0 = index - "
                   "pool base, entry table zeroed), the gate-1 "
                   "equality value, an out-of-range index, a1 == "
                   "0, and body cases with entry 0 / entry 1 live "
                   "and ext_08295e70 returning an object and 0"),
    "0x082ca248": (382, 11, "32/32",
                   "per-case TBB contents with the state object "
                   "poked through its pool pointer: case 0 with "
                   "[state+5] in {1,2}, case 2 with the callee "
                   "pair returning (100,8) and (8,8), case 3 with "
                   "the second callee returning 0 and a pointer, "
                   "case 4 with the value byte at ptr+hw+1 in "
                   "{0,4,5,6,7} (hw = 0x10, byte at ptr+0x11)"),
    "0x082ca914": (364, 6, "29/29",
                   "per-case TBB contents: case 1 with "
                   "[state+5] == 1, != 1 with [state+0x74] == 1 "
                   "and == 0; case 2 with [state+0x24f] == 0 and "
                   "the deep path ([state+0x24f] != 0, "
                   "[state+0x39] bit 3, pool-struct byte+5 bit 3, "
                   "[state+0x250] == 2); case 5 with "
                   "[state+0x39] bit 4 and pool byte+5 bit 4"),
    "0x082db0b4": (1106, 11, "61/61",
                   "per-state cases over the TBH state byte at "
                   "[G5+0x20] with the G4/G5 structs and the "
                   "[G4+0x22c] sub-object poked to scratch: state "
                   "0 flag/list/object variants, state 1 cleanup "
                   "chain, state 2 byte[G4] == 0xff, state 3, and "
                   "state 4's object-chain paths incl. the byte "
                   "the 0x082db436 block stores into the pool "
                   "global at 0x082db520 steered to 0x87 and 0x41 "
                   "at its source. The 0xB0010000 register block "
                   "is pre-mapped as a seeded window for these "
                   "runs (identical setup both sides)"),
}

# start: (span, blocks, [(record, role)]) — role "start" or "frag"
UNITS = {
    "0x081ca180": (28, "1/1", [("0x081ca190", "frag")]),
    "0x08275298": (50, "5/5", [("0x08275298", "start"),
                               ("0x082752bc", "frag")]),
    "0x08221b50": (58, "1/1", [("0x08221b84", "frag")]),
    "0x08275ff8": (62, "1/1", [("0x0827601c", "frag")]),
    "0x08291764": (62, "1/1", [("0x0829179c", "frag")]),
    "0x082d5528": (66, "1/1", [("0x082d5550", "frag")]),
    "0x082709d4": (84, "6/6", [("0x082709d4", "start"),
                               ("0x08270a10", "frag")]),
    "0x0827522c": (100, "4/4", [("0x08275274", "frag")]),
    "0x0831bbaa": (152, "1/1", [("0x0831bc3e", "frag")]),
}

STAY_273894 = (
    "Task DQ (2026-12-15): bespoke per-case corpus (verify_dq.py) "
    "raises coverage to 33/35 blocks, zero failures across the "
    "standard, generic and bespoke corpora (259 compared). The "
    "two remaining blocks, 0x0827394a and 0x08273950, are provably "
    "unreachable: they sit behind the a1 == 0x200a equality gate "
    "at 0x08273946, but the TBB range gate at entry (index = "
    "0xF3FFDFFA + a1 <= 4) admits only a1 in "
    "{0x0C002006..0x0C00200A}, which excludes 0x200a; no input "
    "reaches them in the original. Stays asm: the programme "
    "promotes only at full coverage, and no honest corpus can "
    "cover dead blocks.")


def body_of(path):
    body = path.read_text()
    cut = body.find("*/")
    assert cut > 0, path
    return body[cut + 2:].lstrip("\n")


def main():
    led = json.loads(LEDGER.read_text())
    staged = []
    for addr_s, (span, nb, blocks, bespoke) in BAND_PROMO.items():
        fn = led[addr_s]
        cur = fn.get("c_conversion")
        assert cur is not None and cur["form"] == "asm", (addr_s, cur)
        name = fn.get("name") or f"func_{addr_s[2:]}"
        proof = (f"Proof (verify_dq.py, 2026-12-15): standard "
                 f"128-case seeded differential PASS (earlier "
                 f"tranches) at span {span}; generic directed "
                 f"corpora 244 compared, zero failures; bespoke "
                 f"corpus ({nb} cases: {bespoke}) zero failures; "
                 f"block coverage {blocks}.")
        out = SRC / f"{name}__{addr_s[2:]}.c"
        out.write_text(HDR.format(name=name, addr=addr_s,
                                  size=fn["size"], proof=proof)
                       + body_of(BAND / f"func_{addr_s[2:]}__"
                                 f"{addr_s[2:]}.c"))
        fn["c_conversion"] = {
            "form": "C-semantic",
            "source": f"src/unassigned/{out.name}",
            "proof": "emulator differential (verify_dq.py): see "
                     "source header",
            "by": "Task DQ (C-conversion tranche 5)",
            "date": "2026-12-15",
        }
        staged.append(addr_s)
        print("promoted", addr_s, "->", out.name)
    for start_s, (span, blocks, records) in UNITS.items():
        src_body = body_of(DPD / f"func_{start_s[2:]}__"
                           f"{start_s[2:]}.c")
        sfn = led[start_s]
        sname = sfn.get("name") or f"func_{start_s[2:]}"
        out = SRC / f"{sname}__{start_s[2:]}.c"
        if out.exists():
            out = SRC / f"{sname}__{start_s[2:]}_dq.c"
        assert not out.exists(), out
        frags = [a for a, r in records if r == "frag"]
        proof = (f"Proof (adjudicate_dq.py, 2026-12-15): "
                 f"prologue-scan unit adjudicated whole at span "
                 f"{span} (unit start {start_s}, covering "
                 f"fragment(s) {', '.join(frags)}): standard "
                 f"128-case seeded differential PASS, generic "
                 f"directed corpora 244 compared, zero failures, "
                 f"block coverage {blocks}.")
        out.write_text(HDR.format(name=sname, addr=start_s,
                                  size=sfn["size"], proof=proof)
                       + src_body)
        src_rel = f"src/unassigned/{out.name}"
        print("unit file", start_s, "->", src_rel)
        for addr_s, role in records:
            fn = led[addr_s]
            cur = fn.get("c_conversion")
            if role == "start":
                assert cur is None, (addr_s, cur)
                pf = ("emulator differential "
                      "(adjudicate_dq.py): see source header")
            else:
                assert cur is None, (addr_s, cur)
                pf = (f"Deferred fragment converted as part of "
                      f"its enclosing prologue-scan unit "
                      f"{start_s} (span {span}); the fragment's "
                      f"blocks are inside the unit span and "
                      f"covered by the unit proof in the source "
                      f"header.")
            fn["c_conversion"] = {
                "form": "C-semantic",
                "source": src_rel,
                "proof": pf,
                "by": "Task DQ (C-conversion tranche 5)",
                "date": "2026-12-15",
            }
            staged.append(addr_s)
            print("promoted", role, addr_s, "via", start_s)
    fn = led["0x08273894"]
    cur = fn.get("c_conversion")
    assert cur is not None and cur["form"] == "asm", cur
    fn["c_conversion"] = {"form": "asm", "reason": STAY_273894}
    print("stay reason updated 0x08273894")
    LEDGER.write_text(json.dumps(led, indent=1) + "\n")
    print("staged", len(staged), "promotions + 1 stay update in",
          TARGET)


if __name__ == "__main__":
    main()
