#!/usr/bin/env python3
"""Task MS-G: build adjudication-msg.json from gate artefacts
(gates/<addr>-base.json + <addr>-msg.json). All six rows are
exact holds (comparable equal, 0 failures, full blocks)."""
import json
from pathlib import Path

G = Path(__file__).parent / "gates"
import sys
sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools"))
import pipeline as P
led = json.loads(P.LEDGER.read_text())

EDITS = {
 "0x082dec90": "size restatement: the two halfwords at slot +1676/+1678 are one word store of (first | second << 16) -- every byte is this function's to write and the store address is 4-aligned by construction (slot = index*0x1B4 + 0x04025B98 + 1676, all terms 0 mod 4); the two halfword reads are unchanged (46 -> 38 B, fits G'=44 to the first contained census entry; PLACED in the MS-G verification ON build)",
 "0x081ed070": "range restatement: the branch tree reads only value & 3 and returns 3/1/2/0 for low bits 3/1/2/0, so it is exactly value & 3 on every input; the tree is replaced by the single expression (60 -> 36 B, fits G'=52; PLACED in the MS-G verification ON build)",
 "0x082131d4": "range restatement: the four unrolled table probes are one loop over the four entries in the same order, with the same reporting call and result per entry (84 -> 62 B, fits G'=76; PLACED in the MS-G verification ON build)",
 "0x08364062": "range restatement: the inner per-byte bit scan returns the index of the lowest set bit, restated as trailing_zeros on the nonzero byte (62 -> 44 B, fits G'=50; PLACED in the MS-G verification ON build)",
 "0x082383c8": "range restatement: the three accepted header bytes are the single bits 0x10/0x20/0x40 and each mapped output is (b << 1) | (b >> 1) (0x28/0x50/0xA0); the match is replaced by the membership test plus that expression, all other bytes failing as before (64 -> 60 B, fits G'=60; PLACED in the MS-G verification ON build)",
 "0x082bef30": "size restatement: the byte pair at dst+5/+6 is one halfword store of the halfword at glob+559, and the four word copies glob+564.. -> dst+7.. are one walking loop in the same order (176 -> 154 B, fits G'=164; PLACED in the MS-G verification ON build)",
}
out = {}
for addr, edit in EDITS.items():
    b = json.loads((G / f"{addr}-base.json").read_text())
    v = json.loads((G / f"{addr}-msg.json").read_text())
    assert b["verdict"] == v["verdict"], addr
    assert v["comparable"] >= b["comparable"], addr
    assert b["failures"] == v["failures"] == 0, addr
    assert v["blocks_covered"] >= b["blocks_covered"], addr
    assert v["blocks_total"] == b["blocks_total"], addr
    src = led[addr]["c_conversion"]["source"]
    out[addr] = {
        "census_row": True,
        "source": src,
        "verdict": (
            f"PROMOTE C-semantic: standing restated under Task MS-G "
            f"(Programme MS Phase 1 follow-on: recovering the records "
            f"the extended contained-entry guard newly refused) "
            f"(fw-opt route via fw_opt_driver_rs.py, chain recipe "
            f"gcc13@-Os; candidate compiler rustc 1.100.1, target "
            f"thumbv7em-none-eabi, opt-level=s, target-cpu=cortex-m4): "
            f"{edit}; the edited port holds the current port's "
            f"freshly measured standing (baseline C-semantic "
            f"{b['comparable']}/0 {b['blocks_covered']}/{b['blocks_total']}; "
            f"variant C-semantic {v['comparable']}/0 "
            f"{v['blocks_covered']}/{v['blocks_total']}); cand_text "
            f"{b['cand_text_bytes']} -> {v['cand_text_bytes']} B; "
            f"source is the Task MS-G edit of the standing Rust port"),
    }
dest = Path(__file__).resolve().parents[1] / "adjudication-msg.json"
dest.write_text(json.dumps(out, indent=1))
print(f"wrote {dest} with {len(out)} rows")
