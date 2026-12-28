#!/usr/bin/env python3
"""Task JU: build adjudication-ju.json from the gate
artefacts (gates/<addr>-base.json + <addr>-ju.json).
Every entry restates the record's C-semantic standing for
a port whose source changed and re-gated exactly."""
import json
from pathlib import Path

G = Path(__file__).parent / "gates"
EDITS = {
 "0x081ccf70": "the file-static _shc carry cell is a stack local passed to the shift helper by pointer (the cell is written only, never read)",
 "0x081d6d98": "frame-model fix: the 2048-byte FRAME static is a stack-local MaybeUninit frame, initialised by the entry's volatile zeroing",
 "0x081e5378": "frame-model fix: the 2048-byte FRAME static is a stack-local MaybeUninit frame, initialised by the entry's volatile zeroing",
 "0x0821480c": "the FLAG_OFFSETS constant table (was materialised in .rodata) is computed arithmetically from the slot stride",
 "0x08218d80": "frame-model fix: the 2048-byte FRAME static is a stack-local MaybeUninit frame, initialised by the entry's volatile zeroing",
 "0x08238dbc": "size restatement for package placement: the eight zero word stores are doubleword stores and the +212/+213 zero bytes are one halfword store (216 -> 212 B, fits the 212 B neighbour gap)",
 "0x0823abf4": "the KeyTable Iterator::next is #[inline(always)] so the object carries exactly one defined text symbol (the package-path audit's rule)",
 "0x0824511c": "frame-model fix: the 2048-byte FRAME static is a stack-local MaybeUninit frame, initialised by the entry's volatile zeroing",
 "0x08255668": "size restatement for package placement: the C's two zero stores to frame + 992 / + 996, already cleared by the entry zeroing with no intervening observer, are dropped (242 -> 238 B, fits the 240 B neighbour gap)",
 "0x08258c10": "frame-model fix: the 2048-byte FRAME static is a stack-local MaybeUninit frame, initialised by the entry's volatile zeroing",
 "0x0825a0fc": "frame-model fix: the 2048-byte FRAME static is a stack-local MaybeUninit frame, initialised by the entry's volatile zeroing",
 "0x0825e0ec": "frame-model fix: the 2048-byte FRAME static is a stack-local MaybeUninit frame, initialised by the entry's volatile zeroing",
 "0x0826eba0": "frame-model fix: the 2048-byte FRAME static is a stack-local MaybeUninit frame, initialised by the entry's volatile zeroing",
 "0x08270758": "frame-model fix: the 2048-byte FRAME static is a stack-local MaybeUninit frame, initialised by the entry's volatile zeroing",
 "0x08275d20": "frame-model fix: the 2048-byte FRAME static is a stack-local MaybeUninit frame, initialised by the entry's volatile zeroing",
 "0x082883bc": "frame-model fix: the 2048-byte FRAME static is a stack-local MaybeUninit frame, initialised by the entry's volatile zeroing",
 "0x08299468": "size restatement for package placement: the consecutive-value a130 call runs are stated as ranges (468 -> 430 B, fits the 444 B neighbour gap)",
 "0x0829afd0": "frame-model fix: the 2048-byte FRAME static is a stack-local MaybeUninit frame, initialised by the entry's volatile zeroing",
 "0x082e28c4": "the SLOT_OFFSETS constant table (was materialised in .rodata) is computed arithmetically (296 + 4*i)",
 "0x082ee9f8": "the ZERO_WORDS constant table (was materialised in .rodata) is computed arithmetically (16 + 4*i)",
 "0x08306348": "frame-model fix: the 2048-byte FRAME static is a stack-local MaybeUninit frame, initialised by the entry's volatile zeroing",
}
import sys
sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools"))
import pipeline as P
led = json.loads(P.LEDGER.read_text())
out = {}
for addr, edit in EDITS.items():
    b = json.loads((G / f"{addr}-base.json").read_text())
    v = json.loads((G / f"{addr}-ju.json").read_text())
    assert b["verdict"] == v["verdict"] and b["comparable"] == v["comparable"] \
        and b["failures"] == v["failures"] == 0 \
        and b["blocks_covered"] == v["blocks_covered"] \
        and b["blocks_total"] == v["blocks_total"], addr
    src = led[addr]["c_conversion"]["source"]
    out[addr] = {
        "census_row": True,
        "source": src,
        "verdict": (
            f"PROMOTE C-semantic: standing restated under Task JU "
            f"(clearing the JC2 Rust-to-package refusals) "
            f"(fw-opt route via fw_opt_driver_rs.py, chain recipe "
            f"gcc13@-Os; candidate compiler rustc 1.100.1, target "
            f"thumbv7em-none-eabi, opt-level=s, target-cpu=cortex-m4): "
            f"{edit}; the edited port holds the current port's "
            f"freshly measured standing exactly (baseline C-semantic "
            f"{b['comparable']}/0 {b['blocks_covered']}/{b['blocks_total']}; "
            f"variant C-semantic {v['comparable']}/0 "
            f"{v['blocks_covered']}/{v['blocks_total']}); cand_text "
            f"{b['cand_text_bytes']} -> {v['cand_text_bytes']} B; "
            f"source is the Task JU edit of the standing Rust port"),
    }
dest = Path(__file__).resolve().parents[1] / "adjudication-ju.json"
dest.write_text(json.dumps(out, indent=1, sort_keys=True))
print("wrote", dest, len(out), "entries")
