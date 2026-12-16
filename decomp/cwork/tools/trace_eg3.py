#!/usr/bin/env python3
"""trace_eg3 — trace_eg2 twin that also records the PC
sequence and register state at every arrival at a watch
address (the spinning callee), to identify the exact
tight loop and whether the loop cursor advances.

Usage: trace_eg3.py <addr> <builder-module> <idx> <side>
       <watch-hex> [cap] [max-watch-prints]
"""
import importlib.util
import json
import sys
from collections import Counter, deque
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
ae2 = vdz.ae2
gdp = _load("gen_dp", "gen_dp.py")
import itstate_fix  # noqa: E402

addr_s = sys.argv[1].lower()
addr = int(addr_s, 16)
mod = _load("builder_mod", sys.argv[2])
idx = int(sys.argv[3])
side = sys.argv[4]
watch = int(sys.argv[5], 16)
cap = int(sys.argv[6]) if len(sys.argv) > 6 else 300000
maxp = int(sys.argv[7]) if len(sys.argv) > 7 else 12

builders = {}
builders.update(getattr(mod, "BUILDERS", {}))
builders.update(getattr(mod, "BUILDERS_EE", {}))
builders.update(vdz.BUILDERS)
case = builders[addr_s]()[idx]

span = vdz.span_of(addr_s)
img = cprobe.IMAGE.read_bytes()
orig = img[addr - cprobe.FLASH_OF_RAW0:
           addr - cprobe.FLASH_OF_RAW0 + span]
lo = vdz.LO.get(addr_s)
if side == "cand":
    gdp.gen(addr, span, lo=lo)
    code = vdn.build_cand(
        f"func_{addr:08x}",
        f"cwork/dp/func_{addr:08x}__{addr:08x}.c", addr, span,
        False)
else:
    code = orig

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

from unicorn import (Uc, UC_ARCH_ARM, UC_MODE_THUMB,
                     UC_MODE_MCLASS, UC_HOOK_MEM_INVALID,
                     UC_HOOK_CODE, UC_MEM_FETCH_UNMAPPED,
                     UC_MEM_READ_UNMAPPED, UC_MEM_WRITE_UNMAPPED,
                     UcError)
from unicorn.arm_const import (UC_ARM_REG_R0, UC_ARM_REG_R1,
                               UC_ARM_REG_R2, UC_ARM_REG_R3,
                               UC_ARM_REG_R4, UC_ARM_REG_R5,
                               UC_ARM_REG_R6, UC_ARM_REG_R7,
                               UC_ARM_REG_R8, UC_ARM_REG_R9,
                               UC_ARM_REG_R10, UC_ARM_REG_R11,
                               UC_ARM_REG_R12, UC_ARM_REG_SP,
                               UC_ARM_REG_LR, UC_ARM_REG_PC)
reg_ids = [UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2,
           UC_ARM_REG_R3, UC_ARM_REG_R4, UC_ARM_REG_R5,
           UC_ARM_REG_R6, UC_ARM_REG_R7, UC_ARM_REG_R8,
           UC_ARM_REG_R9, UC_ARM_REG_R10, UC_ARM_REG_R11,
           UC_ARM_REG_R12]
uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
base, size = ae2.IMG_WINDOW
uc.mem_map(base, size)
uc.mem_write(cprobe.FLASH_OF_RAW0, img)
uc.mem_write(addr, code)
for wbase, wsize in ae2.RAM_WINDOWS:
    uc.mem_map(wbase, wsize)
    uc.mem_write(wbase, b"\x00" * wsize if case["zero_ram"]
                 else ae2._seeded_window(wbase, wsize,
                                         case["case"]))
uc.mem_map(ae2.VMA_STACK, 0x10000)
uc.mem_map(ae2.VMA_SCRATCH, 0x10000)
uc.mem_write(ae2.VMA_SCRATCH, case["scratch_in"])
uc.mem_map(ae2.VMA_SENTINEL, ae2.PAGE)
uc.mem_write(ae2.VMA_SENTINEL, b"\x70\x47" * (ae2.PAGE // 2))
demand = {}


def hook(uc, access, address, sz, value, _):
    page = address & ~(ae2.PAGE - 1)
    if access == UC_MEM_FETCH_UNMAPPED:
        try:
            uc.mem_map(page, ae2.PAGE)
        except UcError:
            return False
        uc.mem_write(page, b"\x70\x47" * (ae2.PAGE // 2))
        demand[page] = "stub"
        return True
    if access in (UC_MEM_READ_UNMAPPED, UC_MEM_WRITE_UNMAPPED):
        try:
            uc.mem_map(page, ae2.PAGE)
        except UcError:
            return False
        uc.mem_write(page, ae2._seeded_page(page, case["case"]))
        demand[page] = "data"
        return True
    return False


uc.hook_add(UC_HOOK_MEM_INVALID, hook)
if case["pokes"]:
    for paddr, data in case["pokes"].items():
        try:
            uc.mem_write(paddr, data)
        except UcError:
            page = paddr & ~(ae2.PAGE - 1)
            uc.mem_map(page, ae2.PAGE)
            uc.mem_write(page, ae2._seeded_page(page,
                                                case["case"]))
            demand[page] = "data"
            uc.mem_write(paddr, data)

hist = Counter()
calls = {}
call_model = case["call_model"]
it_guard = itstate_fix.make_guard(code, addr)
seq = deque(maxlen=48)
watch_log = []


def chook(uc, address, sz, _):
    hist[address] += 1
    seq.append(address)
    if address == watch and len(watch_log) < maxp:
        regs = [uc.reg_read(r) for r in reg_ids]
        watch_log.append({
            "n": hist[address],
            "lr": f"0x{uc.reg_read(UC_ARM_REG_LR):08x}",
            "sp": f"0x{uc.reg_read(UC_ARM_REG_SP):08x}",
            "regs": [f"0x{v:08x}" for v in regs],
            "prev": [f"0x{a:08x}" for a in list(seq)[:-1]][-10:]})
    if addr <= address < addr + len(code) and \
            address not in callees:
        if it_guard is not None:
            it_guard(uc, address)
        return
    if ae2.VMA_SENTINEL <= address < ae2.VMA_SENTINEL + ae2.PAGE:
        return
    if call_model:
        key = address if address in call_model else \
            ("indirect" if "indirect" in call_model else None)
        if key is not None:
            vals = call_model[key]
            n = calls.get(key, 0)
            calls[key] = n + 1
            spec = vals[min(n, len(vals) - 1)]
            if isinstance(spec, dict):
                for regidx, off, data in spec.get("writes", []):
                    b = uc.reg_read(reg_ids[regidx])
                    uc.mem_write(b + off, data)
                for aaddr, data in spec.get("abs_writes", []):
                    uc.mem_write(aaddr, data)
                uc.reg_write(UC_ARM_REG_R0, spec.get("ret", 0))
            else:
                uc.reg_write(UC_ARM_REG_R0, spec)
            uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))
            return
    if address not in callees and addr <= address < addr + len(code):
        return
    uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))


uc.hook_add(UC_HOOK_CODE, chook)
for rid, val in zip(reg_ids, case["regs"]):
    uc.reg_write(rid, val)
uc.reg_write(UC_ARM_REG_SP, ae2.VMA_STACK + 0x8000)
uc.reg_write(UC_ARM_REG_LR, ae2.VMA_SENTINEL | 1)
err = None
try:
    uc.emu_start(addr | 1, ae2.VMA_SENTINEL, count=cap)
except UcError as e:
    err = str(e)
returned = uc.reg_read(UC_ARM_REG_PC) == ae2.VMA_SENTINEL
print(json.dumps({
    "side": side, "returned": returned, "err": err,
    "total": sum(hist.values()),
    "watch_count": hist[watch],
    "watch_log": watch_log,
    "tail_seq": [f"0x{a:08x}" for a in seq]}))
