#!/usr/bin/env python3
"""Task IF: span-true renders for the IC largest growers whose
shipped candidates are full-descent renders. Generates at the
ledger adjudicated span via fp_probe.gen_candidates (the chain's
own generator entry, as hq_regen used)."""
import json, sys
from pathlib import Path
HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CW = DECOMP / "cwork"
sys.path.insert(0, str(HERE))
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
import fp_probe
MD = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
MD.detail = True
TARGETS = ["0x08359f4c", "0x08256620", "0x0825cb80"]
led = json.loads((DECOMP / "ledger.json").read_text())
for a in TARGETS:
    sym = "fn_" + a[2:]
    out, err = fp_probe.gen_candidates(
        {"address": a, "symbol": sym, "size": led[a]["size"]},
        CW / "if-gen", MD)
    print(a, "span", led[a]["size"], "->", out, err, flush=True)
