#!/usr/bin/env python3
"""PR-P1-W4 replay: take a captured run_case spec (capture_first.py
pkl) and replay it: daemon (default env) or Python mirror
(AE2RUN_CHAIN=0 + AE2RUN_GROUND_TRUTH=1, self-declaring GT harness),
for identity (stock vs stock), C pair and R pair.
Usage: replay.py <addr> <capture-idx> <daemon|mirror>"""
import os, pickle, sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parents[3]
sys.path.insert(0, str(DECOMP / "cwork/tools"))
sys.path.insert(0, str(DECOMP / "tools"))
MODE = sys.argv[3]
if MODE == "mirror":
    os.environ["AE2RUN_CHAIN"] = "0"
    os.environ["AE2RUN_GROUND_TRUTH"] = "1"
os.environ.pop("NY_C_OPT", None)
os.environ.pop("NY_C_EXTRA", None)

import fn_diff_test as fdt
ft = fdt.ft
ADDR = int(sys.argv[1], 16)
IDX = int(sys.argv[2])
d = pickle.loads((HERE / f"capture-{ADDR:08x}.pkl").read_bytes())
cap = d["captured"][IDX]
orig = (HERE / f"blob-{ADDR:08x}-orig.bin").read_bytes()
cb = (HERE / f"blob-{ADDR:08x}-c.bin").read_bytes()
rb = (HERE / f"blob-{ADDR:08x}-r.bin").read_bytes()
print("spec: case", cap["case"], "cap", cap["cap"], "regs",
      [hex(r) for r in cap["regs"]], "pokes", cap["pokes"],
      "call_model", cap["call_model"], "cand_addr", cap["cand_addr"],
      "captured:", cap["leg"], cap["status"], cap["detail"])
for label, cand, ca in [("identity", orig, None), ("C pair", cb, None),
                        ("R pair", rb, cap["cand_addr"])]:
    ft.CAND_ADDR = ca
    try:
        st, det = ft.run_case(orig, cand, ADDR, cap["regs"], cap["image"],
                              cap["pokes"], 990000 + IDX, cap=cap["cap"],
                              call_model=cap["call_model"])
    finally:
        ft.CAND_ADDR = None
    print(f"{MODE} {label}: {st} {det}")
