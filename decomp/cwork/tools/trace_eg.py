#!/usr/bin/env python3
"""trace_eg — Task EG item-2 investigations: run one
bespoke case on original and candidate with the PC-visit
trace runner and print both behaviours (return, insn
count, hottest addresses, block visit counts).

Usage: trace_eg.py <addr> <builder-module> <case-index>
       [cap]
The builder module is a verify_* module whose BUILDERS
(or BUILDERS_EE) maps the address to a case builder.
"""
import importlib.util
import json
import sys
from collections import Counter
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))


def _load(name, fn):
    spec = importlib.util.spec_from_file_location(name, HERE / fn)
    m = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(m)
    return m


import cprobe  # noqa: E402
import gen_band  # noqa: E402
vdz = _load("verify_dz", "verify_dz.py")
vdn = vdz.vdn
vdp = vdz.vdp
gdp = _load("gen_dp", "gen_dp.py")

addr_s = sys.argv[1].lower()
addr = int(addr_s, 16)
mod = _load("builder_mod", sys.argv[2])
idx = int(sys.argv[3])
cap = int(sys.argv[4]) if len(sys.argv) > 4 else 300000

builders = {}
builders.update(getattr(mod, "BUILDERS", {}))
builders.update(getattr(mod, "BUILDERS_EE", {}))
# verify_ee registers into vdz.BUILDERS at import.
builders.update(vdz.BUILDERS)
case = builders[addr_s]()[idx]

span = vdz.span_of(addr_s)
img = cprobe.IMAGE.read_bytes()
orig = img[addr - cprobe.FLASH_OF_RAW0:
           addr - cprobe.FLASH_OF_RAW0 + span]
lo = vdz.LO.get(addr_s)
gdp.gen(addr, span, lo=lo)
cand = vdn.build_cand(f"func_{addr:08x}",
                      f"cwork/dp/func_{addr:08x}__{addr:08x}.c",
                      addr, span, False)

from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
md.detail = True
fn = gen_band.Func(addr, span, md, lo=lo)
_slo = lo if lo is not None else addr
callees = frozenset(
    (i.operands[0].imm & ~1)
    for i in fn.insns.values()
    if i.mnemonic.replace(".w", "") in ("bl", "blx")
    and i.operands and i.operands[0].type == 2
    and not (_slo <= (i.operands[0].imm & ~1) < addr + span))

for name, code in (("orig", orig), ("cand", cand)):
    ret, total, visits, err = vdp.trace_run(
        code, addr, case["regs"], case["scratch_in"],
        case["case"], zero_ram=case["zero_ram"],
        pokes=case["pokes"], call_model=case["call_model"],
        cap=cap, lo=lo, callees=callees)
    top = Counter(visits).most_common(14)
    print(json.dumps({
        "side": name, "returned": ret, "insns": total,
        "err": err,
        "top": [[f"0x{a:08x}", n] for a, n in top]}))
