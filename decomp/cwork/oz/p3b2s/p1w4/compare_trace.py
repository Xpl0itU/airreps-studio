#!/usr/bin/env python3
"""PR-P1-W4: full run_case compare (CMP_REGS r0,r4-r11, SP, mem)
from ae2._run_vma outputs, candidate at its captured cand_addr
(true geometry) vs stock at entry, on a captured spec.
Usage: compare_trace.py <addr> <capture-idx>"""
import os, pickle, sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parents[3]
sys.path.insert(0, str(DECOMP / "cwork/tools"))
sys.path.insert(0, str(DECOMP / "tools"))
os.environ["AE2RUN_CHAIN"] = "0"
os.environ["AE2RUN_GROUND_TRUTH"] = "1"
os.environ.pop("NY_C_OPT", None)
os.environ.pop("NY_C_EXTRA", None)

import fn_diff_test as fdt
ft = fdt.ft
ae2 = ft.ae2
ADDR = int(sys.argv[1], 16)
IDX = int(sys.argv[2])
d = pickle.loads((HERE / f"capture-{ADDR:08x}.pkl").read_bytes())
cap = d["captured"][IDX]
orig = (HERE / f"blob-{ADDR:08x}-orig.bin").read_bytes()
rb = (HERE / f"blob-{ADDR:08x}-r.bin").read_bytes()
cb = (HERE / f"blob-{ADDR:08x}-c.bin").read_bytes()
callees = ft._callees_for(orig, ADDR)
CMP = [0, 4, 5, 6, 7, 8, 9, 10, 11]

def run(code, addr):
    return ae2._run_vma(code, addr, cap["regs"], cap["image"],
                        990000 + IDX, cap=cap["cap"],
                        pokes=cap["pokes"] or None,
                        call_model=cap["call_model"],
                        callees=callees or None,
                        entry_apsr=ft.ENTRY_APSR)

o, oerr, _ = run(orig, ADDR)
print("orig:", "ok" if o else oerr)
for label, code, addr in [("C@entry", cb, ADDR),
                          ("R@cave", rb, cap["cand_addr"])]:
    c, cerr, _ = run(code, addr)
    if c is None:
        print(label, "NONRETURN", cerr)
        continue
    diffs = [i for i in CMP if o[0][i] != c[0][i]]
    om = {k: v for k, v in o[2].items() if k != "stack"}
    cm = {k: v for k, v in c[2].items() if k != "stack"}
    md = [k for k in om if om.get(k) != cm.get(k)]
    print(f"{label}: regdiffs={diffs} spdiff={o[1] != c[1]} "
          f"memdiffs={md} -> {'PASS' if not diffs and o[1] == c[1] and not md else 'FAIL'}")
