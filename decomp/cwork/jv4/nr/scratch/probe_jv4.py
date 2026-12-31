#!/usr/bin/env python3
"""Ground-truth full-diff probe for JV4 segment legs
(inspection only, no verdict taken from this backend)."""
import os
import sys
from pathlib import Path

os.environ["AE2RUN_CHAIN"] = "0"
os.environ["AE2RUN_GROUND_TRUTH"] = "1"
HERE = Path(__file__).resolve().parent.parent
DECOMP = HERE.parents[2]
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "cwork" / "tools"))
sys.path.insert(0, str(DECOMP / "tools"))

import nr_scenario_diff as nsd  # noqa: E402

ae2 = nsd.ft.ae2
SCR = HERE / "scratch"
BASE = 0x81CA000
STOCK = (SCR / "segment_phase1.bin").read_bytes()
CAND = (DECOMP / "build/segment/865-custom/segment.bin").read_bytes()
SPANS = {0x081FA540: 136, 0x081FAB14: 756}
EXTENT = {0x081FA540: 110, 0x081FAB14: 672}


def full_run(code, addr, regs, pokes, cm, cid):
    kw = {"pokes": pokes or None}
    if cm:
        kw["call_model"] = cm
    callees = nsd.ft._callees_for(code, addr)
    if callees:
        kw["callees"] = callees
    out, err, _ = ae2._run_vma(code, addr, regs, nsd.EMPTY_IMG,
                               cid, **kw)
    if out is None:
        return None, err
    regs_out, sp, mem = out
    mem = {k: v for k, v in mem.items() if k != "stack"}
    return (regs_out, sp, mem), ""


def show(unit_addr, case_filter):
    span = SPANS[unit_addr]
    orig = STOCK[unit_addr - BASE: unit_addr - BASE + span]
    cand = CAND[unit_addr - BASE: unit_addr - BASE + span]
    img = nsd.ft.IMAGE.read_bytes()
    struct = nsd.ft.derive(unit_addr, EXTENT[unit_addr], img)
    regs0 = nsd.ft.base_regs(struct)
    cases = (nsd.refresh_cases if unit_addr == 0x081FA540
             else nsd.handler_cases)
    cid = 950000
    for name, regs, pokes, cm, div in cases(regs0):
        if case_filter not in name:
            continue
        cid += 1
        o, oe = full_run(orig, unit_addr, regs, pokes, cm, cid)
        c, ce = full_run(cand, unit_addr, regs, pokes, cm, cid)
        print(f"== 0x{unit_addr:08x} case {name} div={div}")
        if o is None or c is None:
            print(f"  run failure: orig={oe} cand={ce}")
            return
        oreg, osp, omem = o
        creg, csp, cmem = c
        for i, (a, b) in enumerate(zip(oreg, creg)):
            if a != b:
                print(f"  r{i}: stock={a:#010x} jv4={b:#010x}")
        if osp != csp:
            print(f"  sp: stock={osp:#x} jv4={csp:#x}")
        n = 0
        for k in sorted(set(omem) | set(cmem), key=lambda x: str(x)):
            a, b = omem.get(k), cmem.get(k)
            if a == b:
                continue
            if isinstance(a, (bytes, bytearray)) and \
                    isinstance(b, (bytes, bytearray)):
                base = k if isinstance(k, int) else 0
                for off in range(min(len(a), len(b))):
                    if a[off] != b[off]:
                        print(f"  mem {base + off:#010x}: "
                              f"stock={a[off]:#04x} "
                              f"jv4={b[off]:#04x}")
                        n += 1
                        if n >= 40:
                            break
            else:
                print(f"  mem {k}: stock={a!r:.80} "
                      f"jv4={b!r:.80}")
            if n >= 40:
                break
        return
    print("no case matched")


if __name__ == "__main__":
    show(0x081FAB14, sys.argv[1])
