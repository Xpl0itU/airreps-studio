import sys, random
sys.path.insert(0, 'decomp/cwork/boot-hr')
sys.path.insert(0, '/home/hatch/.local/lib/python3.12/site-packages')
sys.path.insert(0, 'decomp/tools')
import hr_lib as H
import bootregion_probe as bp
from shapes import ZERO
from unicorn import (Uc, UC_ARCH_ARM, UC_MODE_THUMB, UC_MODE_MCLASS,
                     UcError, UC_HOOK_MEM_INVALID, UC_HOOK_CODE,
                     UC_MEM_FETCH_UNMAPPED)
from unicorn.arm_const import *

PAGE = bp.PAGE
E = H.E
callees = H.CALLEES
code, addr, region = H.ORIG, E, H.ho.BASELINE
regs_in, case_seed = bp._stub_cases(E)[int(sys.argv[1])]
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
for paddr, psize, pvalue in ZERO:
    ensure(paddr)
    uc.mem_write(paddr, pvalue.to_bytes(psize, "little"))

seen = set()
def chook(uc_, address, size, _):
    target = address & ~1
    if address in (0x08006F44, 0x08006FB6, 0x08006F8E, 0x08006FD0) \
            and address not in seen:
        seen.add(address)
        r = [uc_.reg_read(x) for x in (UC_ARM_REG_R0, UC_ARM_REG_R1,
             UC_ARM_REG_R2, UC_ARM_REG_R3, UC_ARM_REG_R5, UC_ARM_REG_R7)]
        print(f"PC {address:#x}: r0={r[0]:#x} r1={r[1]:#x} r2={r[2]:#x} "
              f"r3={r[3]:#x} r5={r[4]:#x} r7={r[5]:#x}")
        for ptr in (r[0], r[4]):
            if 0x10000 < ptr < 0xF0000000:
                try:
                    print(f"   mem[{ptr:#x}] =", uc_.mem_read(ptr, 12).hex())
                except Exception:
                    pass
    if bp.STUB_SENTINEL <= address < bp.STUB_SENTINEL + PAGE:
        return
    if addr <= address < addr + len(code):
        return
    lr = uc_.reg_read(UC_ARM_REG_LR)
    uc_.reg_write(UC_ARM_REG_PC, lr)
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
    print("completed")
except UcError as e:
    print("fault:", e, hex(uc.reg_read(UC_ARM_REG_PC)))
