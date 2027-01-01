#!/usr/bin/env python3
"""PR-P1-W4 trace: run ae2._run_vma (Python mirror, GT-declared)
for orig and candidate blobs on a captured spec, with a Unicorn
subclass that ring-records executed PCs; on fault, dump the last
PCs + registers. Usage: trace.py <addr> <capture-idx> [candfile...]"""
import json, os, pickle, sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parents[3]
sys.path.insert(0, str(DECOMP / "cwork/tools"))
sys.path.insert(0, str(DECOMP / "tools"))
os.environ["AE2RUN_CHAIN"] = "0"
os.environ["AE2RUN_GROUND_TRUTH"] = "1"
os.environ.pop("NY_C_OPT", None)
os.environ.pop("NY_C_EXTRA", None)

import unicorn
from unicorn import UC_HOOK_CODE
from unicorn.arm_const import (UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2,
                               UC_ARM_REG_R3, UC_ARM_REG_R4, UC_ARM_REG_SP,
                               UC_ARM_REG_LR, UC_ARM_REG_PC)

TRACE = []
_RealUc = unicorn.Uc
def TraceUc(*a, **kw):
    uc = _RealUc(*a, **kw)
    real_start = uc.emu_start
    def start(begin, until, timeout=0, count=0):
        def hk(u, address, size, _):
            TRACE.append(address)
            if len(TRACE) > 400:
                del TRACE[:200]
        uc.hook_add(UC_HOOK_CODE, hk)
        return real_start(begin, until, timeout, count)
    uc.emu_start = start
    return uc
unicorn.Uc = TraceUc

import fn_diff_test as fdt
ft = fdt.ft
ae2 = ft.ae2
ADDR = int(sys.argv[1], 16)
IDX = int(sys.argv[2])
d = pickle.loads((HERE / f"capture-{ADDR:08x}.pkl").read_bytes())
cap = d["captured"][IDX]
orig = (HERE / f"blob-{ADDR:08x}-orig.bin").read_bytes()
callees = ft._callees_for(orig, ADDR)
print("callees:", [hex(c) for c in callees])
names = sys.argv[3:] or [f"blob-{ADDR:08x}-r.bin", f"blob-{ADDR:08x}-c.bin"]
import re as _re
for name in ["blob-%08x-orig.bin" % ADDR] + names:
    code = (HERE / name).read_bytes()
    run_addr = ADDR
    m = _re.search(r"capture-([0-9a-f]+)", "")
    if name.endswith("-r.bin") and cap["cand_addr"]:
        run_addr = cap["cand_addr"]
    TRACE.clear()
    out, err, _ = ae2._run_vma(code, run_addr, cap["regs"], cap["image"],
                               990000 + IDX, cap=cap["cap"],
                               pokes=cap["pokes"] or None,
                               call_model=cap["call_model"],
                               callees=callees or None,
                               entry_apsr=ft.ENTRY_APSR)
    print(f"== {name}: out={'None' if out is None else 'ok'} err={err}")
    if out is not None:
        print("   regs:", [hex(x) for x in out[0]], "sp:", hex(out[1]))
    print("   n PCs:", len(TRACE))
    print("   first PCs:", [hex(p) for p in TRACE[:48]])
    print("   last PCs:", [hex(p) for p in TRACE[-24:]])
    (HERE / f"trace-{name}.json").write_text(json.dumps(TRACE))
