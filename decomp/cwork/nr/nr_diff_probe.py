#!/usr/bin/env python3
"""nr_diff_probe — Task NR: full-diff inspection of ONE
scenario case per unit, on the Python ground-truth backend
(AE2RUN_GROUND_TRUTH=1). Inspection only: it prints the
complete register + memory-write diff between the stock
bytes and the fixed C candidate for a case the daemon pair
job already adjudicated FAIL (divergent). No verdict is
taken from this backend.
"""
import os
import sys
from pathlib import Path

os.environ["AE2RUN_CHAIN"] = "0"
os.environ["AE2RUN_GROUND_TRUTH"] = "1"
HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(DECOMP / "cwork" / "tools"))
sys.path.insert(0, str(DECOMP / "tools"))

import nr_scenario_diff as nsd  # noqa: E402

ae2 = nsd.ft.ae2  # ae2_probe, loaded by ft_formed


def full_run(code, addr, regs, pokes, cm, cid):
    kw = {"pokes": pokes or None}
    if cm:
        kw["call_model"] = cm
    callees = nsd.ft._callees_for(code if addr == 0x081FA540
                                  else code, addr)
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
    u = nsd.UNITS[unit_addr]
    img = nsd.ft.IMAGE.read_bytes()
    orig = img[unit_addr - nsd.ft.FLASH:
               unit_addr - nsd.ft.FLASH + u["size"]]
    fixed = nsd.compile_c(u["fixed"], unit_addr, u["size"],
                          f"nr_p_{unit_addr:08x}")
    struct = nsd.ft.derive(unit_addr, u["size"], img)
    regs0 = nsd.ft.base_regs(struct)
    cid = 900000
    for name, regs, pokes, cm, div in u["cases"](regs0):
        if not div or case_filter not in name:
            continue
        cid += 1
        o, oe = full_run(orig, unit_addr, regs, pokes, cm, cid)
        c, ce = full_run(fixed, unit_addr, regs, pokes, cm, cid)
        print(f"== 0x{unit_addr:08x} case {name}")
        if o is None or c is None:
            print(f"  run failure: orig={oe} cand={ce}")
            return
        oreg, osp, omem = o
        creg, csp, cmem = c
        for i, (a, b) in enumerate(zip(oreg, creg)):
            if a != b:
                print(f"  r{i}: stock={a:#010x} fixed={b:#010x}")
        if osp != csp:
            print(f"  sp: stock={osp:#x} fixed={csp:#x}")
        n = 0
        for k in sorted(set(omem) | set(cmem),
                        key=lambda x: str(x)):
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
                              f"fixed={b[off]:#04x}")
                        n += 1
                        if n >= 40:
                            break
                if len(a) != len(b):
                    print(f"  mem {k}: length differs "
                          f"{len(a)} vs {len(b)}")
            else:
                print(f"  mem {k}: stock={a!r:.80} "
                      f"fixed={b!r:.80}")
            if n >= 40:
                print("  (diff list capped at 40)")
                break
        return
    print(f"== 0x{unit_addr:08x}: no case matched")


if __name__ == "__main__":
    show(0x081FA540, "link=0x30")
    show(0x081FAB14, "link=0x30")
