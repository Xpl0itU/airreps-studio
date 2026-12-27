import sys, random
sys.path.insert(0, 'decomp/cwork/boot-hr')
sys.path.insert(0, '/home/hatch/.local/lib/python3.12/site-packages')
sys.path.insert(0, 'decomp/tools')
import hr_lib as H
import bootregion_probe as bp
from shapes import ZERO, F100A, segtable, R1
from unicorn import (Uc, UC_ARCH_ARM, UC_MODE_THUMB, UC_MODE_MCLASS,
                     UcError, UC_HOOK_MEM_INVALID, UC_HOOK_CODE,
                     UC_MEM_FETCH_UNMAPPED)
from unicorn.arm_const import *

PAGE = bp.PAGE
E = H.E

def with_target(plan, addr, val):
    p = {"writes": dict(plan["writes"]), "by_key": dict(plan["by_key"]),
         "by_target": dict(plan["by_target"])}
    p["by_target"] = dict(p["by_target"]); p["by_target"][addr] = val
    return p

pg = with_target(F100A, 0x080040A4, 0)
ph = with_target(pg, 0x08004DB2, 0)
SB2 = [(0x040093B0, 4, 0x08004A3F), (0x040093B4, 4, 0x08004A3F)]
pokes = tuple(ZERO) + tuple(segtable(1, R1, mode=2)) + tuple(SB2)
plan = ph
callees = H.CALLEES
code, addr, region = H.ORIG, E, H.ho.BASELINE
regs_in, case_seed = bp._stub_cases(E)[int(sys.argv[1]) if len(sys.argv) > 1 else 0]

uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
pages = {}
def seed_page(base):
    return random.Random(f"by:{case_seed}:{base:#x}").randbytes(PAGE)
def ensure(base, fill=None):
    base &= ~(PAGE - 1)
    if base not in pages:
        uc.mem_map(base, PAGE)
        uc.mem_write(base, fill if fill is not None else seed_page(base))
        pages[base] = True
    return base
def hook_invalid(uc_, access, address, size, value, user_data):
    if (address & ~(PAGE - 1)) >= 0xFFFFF000:
        return False
    if access == UC_MEM_FETCH_UNMAPPED:
        ensure(address, b"\x70\x47" * (PAGE // 2))
    else:
        ensure(address)
    return True
uc.hook_add(UC_HOOK_MEM_INVALID, hook_invalid)
for off in range(0, bp.REGION_SPAN, PAGE):
    ensure(bp.REGION_BASE + off, b"\x00" * PAGE)
uc.mem_write(bp.REGION_BASE, region[:bp.REGION_SPAN])
uc.mem_write(addr, code)
for callee in callees:
    if bp.REGION_BASE <= callee < bp.REGION_BASE + bp.REGION_SPAN and \
            not (addr <= callee < addr + len(code)):
        uc.mem_write(callee, b"\x70\x47")
for off in range(0, 0x10000, PAGE):
    base = bp.STUB_STACK + off
    ensure(base, bytes(((base + k - (bp.STUB_STACK + 0x8000)) & 0xFF)
                       for k in range(PAGE)))
ensure(bp.STUB_SCRATCH)
for off in range(0, 0x10000, PAGE):
    ensure(bp.STUB_SCRATCH + off)
ensure(bp.STUB_SENTINEL, b"\x70\x47" * (PAGE // 2))
for paddr, psize, pvalue in pokes:
    ensure(paddr)
    uc.mem_write(paddr, pvalue.to_bytes(psize, "little"))

from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS); md.detail = True
span_lo, span_hi = addr, addr + len(code)
occ = {}
def is_call_exit(lr, target):
    ret = lr & ~1
    off = ret - addr
    if off < 2 or off > len(code):
        return False
    for start in (off - 4, off - 2):
        if start < 0: continue
        got = list(md.disasm(code[start:off], addr + start, count=1))
        if not got: continue
        i = got[0]
        if i.address + i.size != ret: continue
        if i.mnemonic.replace(".w", "") not in ("bl", "blx"): continue
        from capstone.arm import ARM_OP_IMM
        if i.operands and i.operands[-1].type == ARM_OP_IMM:
            return (i.operands[-1].imm & ~1) == target
        return True
    return False

trace = []
def chook(uc_, address, size, _):
    if address == 0x08007DC8:
        print("at blx: r0=", hex(uc_.reg_read(UC_ARM_REG_R0)),
              "r3=", hex(uc_.reg_read(UC_ARM_REG_R3)),
              "sbtab=", uc_.mem_read(0x040093B0, 16).hex())
    target = address & ~1
    if target in callees and is_call_exit(uc_.reg_read(UC_ARM_REG_LR), target):
        pass
    elif span_lo <= address < span_hi:
        trace.append(address)
        return
    elif bp.STUB_SENTINEL <= address < bp.STUB_SENTINEL + PAGE:
        return
    lr = uc_.reg_read(UC_ARM_REG_LR)
    o = occ.get(target, 0); occ[target] = o + 1
    if plan is not None and (target in callees or is_call_exit(lr, target)):
        for areg, off, wsz, wval in plan.get("writes", {}).get((target, o), ()):
            waddr = uc_.reg_read((UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2,
                                  UC_ARM_REG_R3)[areg]) + off
            ensure(waddr)
            uc_.mem_write(waddr, wval.to_bytes(wsz, "little"))
        v = None
        if (target, o) in plan.get("by_key", {}):
            v = plan["by_key"][(target, o)]
        elif target in plan.get("by_target", {}):
            v = plan["by_target"][target]
        else:
            v = plan.get("default")
        if v is not None:
            uc_.reg_write(UC_ARM_REG_R0, v & 0xFFFFFFFF)
    uc_.reg_write(UC_ARM_REG_PC, lr)
def whook(uc_, access, address, size, value, user_data):
    if 0x040093B0 <= address < 0x040093C0:
        print("write to", hex(address), "val", hex(value), "size", size,
              "from PC", hex(uc_.reg_read(UC_ARM_REG_PC)))
from unicorn import UC_HOOK_MEM_WRITE
uc.hook_add(UC_HOOK_MEM_WRITE, whook)
uc.hook_add(UC_HOOK_CODE, chook)
reg_ids = [UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3,
           UC_ARM_REG_R4, UC_ARM_REG_R5, UC_ARM_REG_R6, UC_ARM_REG_R7,
           UC_ARM_REG_R8, UC_ARM_REG_R9, UC_ARM_REG_R10, UC_ARM_REG_R11,
           UC_ARM_REG_R12]
for rid, val in zip(reg_ids, regs_in):
    uc.reg_write(rid, val)
uc.reg_write(UC_ARM_REG_SP, bp.STUB_STACK + 0x8000)
uc.reg_write(UC_ARM_REG_LR, bp.STUB_SENTINEL | 1)
try:
    uc.emu_start(addr | 1, bp.STUB_SENTINEL, count=60000)
    print("completed, PC:", hex(uc.reg_read(UC_ARM_REG_PC)))
except UcError as e:
    print("fault:", e, "at PC:", hex(uc.reg_read(UC_ARM_REG_PC)))
print("last 25 in-span PCs:", [hex(x) for x in trace[-25:]])
print("regs:", [hex(uc.reg_read(r)) for r in reg_ids[:8]])
