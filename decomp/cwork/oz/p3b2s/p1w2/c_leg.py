#!/usr/bin/env python3
"""P1-W2 control: corpus-a adjudicate of ONE leg (C twin or
Rust port) of 0x0828f5bc vs stock, in-place. Env is set by
the caller: with NY_C_OPT=-O2 the C compile is overridden
(cprobe.compile_obj); clean = standing gcc13@-Os.
Usage: c_leg.py <c|rs> ; prints the all-one case row + tally."""
import json, sys
sys.path.insert(0, "cwork/tools")
import fn_diff_test as fdt

ADDR = 0x0828F5BC
leg = sys.argv[1]
rec = fdt.resolve_record(ADDR, fdt.registry(), fdt.ledger())
src = rec["c_src"] if leg == "c" else rec["rs_src"]
if leg == "rs":
    RS = fdt._load_rs_driver()
    fdt.RS = RS
    RS.RS_ENTRY_SYMBOL = rec.get("rs_symbol")
    fdt.ft.compile_candidate = RS.rs_compile_candidate
    import gi_formed
    gi_formed.compile_candidate = RS.rs_compile_candidate
res = fdt.adjudicate(ADDR, rec["size"], src, rec["build"])
cases = res["cases"]
tally = {}
for c in cases:
    tally[c["status"]] = tally.get(c["status"], 0) + 1
print("LEG", leg, "build", rec["build"], "tally", tally)
for c in cases:
    if c["case"] == "all-one" or c["status"] != "pass":
        print(json.dumps(c, default=str)[:800])
