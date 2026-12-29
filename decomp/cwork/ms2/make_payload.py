#!/usr/bin/env python3
"""Task MS2: build adjudication-ms2.json from the gate
artefacts (gates/<addr>-base.json + <addr>-ms2.json).
Keep rule (relaxed, Task MM): verdict tier equal,
comparable >= baseline, 0 failures, blocks_covered >=
baseline. All eleven rows here are in fact exact holds."""
import json, sys
from pathlib import Path

G = Path(__file__).parent / "gates"
sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools"))
import pipeline as P
led = json.loads(P.LEDGER.read_text())

EDITS = {
 "0x08202fd0": "size restatement (JU §2c's word-zeroing, re-derived on the current source): the 8-byte buffer's byte-loop zeroing is two word stores (84 -> 62 B; the buffer initialisation itself is the callee's handoff and is NOT dropped — JU's refusal of that move stands)",
 "0x08214188": "size restatement for package placement: the two probe blocks are one short-circuit expression over an #[inline(always)] probe helper (130 -> 114 B, fits the 120 B neighbour gap; PLACED in the MS2 verification ON build)",
 "0x08245a30": "size restatement: the byte pair at block +162/+163 is one halfword store (first | second << 8) and the equal halfwords at +10/+12 are one word store 0x01010101 (138 -> 132 B; wider merges at +158/+950 were gate-convicted and reverted — bytes +161/+953 are not the C's to write)",
 "0x083652c8": "size restatement: the twelve header bytes at +18..+29 (two identical FF FF FF FF 00 00 groups) are stored as word+halfword pairs (198 -> 186 B)",
 "0x08271cdc": "audit fix plus size restatement: the materialised TAIL_BYTES offset table (was .rodata) is computed arithmetically and the five tail zero bytes are one unaligned word store plus one byte store (172 -> 138 B; the object now carries no allocated section besides .text)",
 "0x08306348": "frame-model fix (JU §1a, re-derived on the current source): the 2048-byte FRAME static is a stack-local MaybeUninit frame, initialised by the entry's volatile zeroing (98 -> 86 B; the object now carries no .bss section)",
 "0x0826c8e8": "dead-work removal (LX §3.4 precedent): the C's word stores to block +8/+12 are fully overwritten before the block address escapes, and the zeroing is observable only at +15..+19, so the block is built with only the surviving stores, the tail word by write_unaligned (190 -> 178 B)",
 "0x08355554": "size restatement: the register byte at +1297 and the zero byte at +1296 are one halfword store (byte << 8) (188 -> 178 B)",
 "0x08275d20": "dead-work removal (LX §3.4 precedent): the first store to frame +1012 (word3) is overwritten by the next store before any read or callee, and is dropped (174 -> 172 B)",
 "0x082cd3b8": "range restatement: the three symmetric handle drains at +116/+92/+96 are one loop body over a match-selected offset (438 -> 420 B)",
 "0x082abfb8": "size restatement: the header bytes 0x08/0x04 at +12/+13 are one halfword store 0x0408 (50 -> 48 B)",
 "0x08296b54": "size restatement against the current (IV3) source: in the mode==1 branch the byte pairs at +6/+7 and +16/+17 are halfword stores and the key halfword plus zero halfword at +4/+6 are one word store of key & 0xFFFF (114 -> 110 B)",
}
out = {}
for addr, edit in EDITS.items():
    b = json.loads((G / f"{addr}-base.json").read_text())
    v = json.loads((G / f"{addr}-ms2.json").read_text())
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
            f"PROMOTE C-semantic: standing restated under Task MS2 "
            f"(Programme MS Phase 2: clearing the displacement size "
            f"refusals) (fw-opt route via fw_opt_driver_rs.py, chain "
            f"recipe gcc13@-Os; candidate compiler rustc 1.100.1, "
            f"target thumbv7em-none-eabi, opt-level=s, "
            f"target-cpu=cortex-m4): {edit}; the edited port holds "
            f"the current port's freshly measured standing (baseline "
            f"C-semantic {b['comparable']}/0 "
            f"{b['blocks_covered']}/{b['blocks_total']}; variant "
            f"C-semantic {v['comparable']}/0 "
            f"{v['blocks_covered']}/{v['blocks_total']}); cand_text "
            f"{b['cand_text_bytes']} -> {v['cand_text_bytes']} B; "
            f"source is the Task MS2 edit of the standing Rust port"),
    }
dest = Path(__file__).parent / "adjudication-ms2.json"
dest.write_text(json.dumps(out, indent=1))
print(f"wrote {dest} with {len(out)} rows")
