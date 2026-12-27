import sys
sys.path.insert(0, 'decomp/cwork/boot-hr')
import hr_lib as H
import bootregion_probe as bp
from unicorn import Uc, UC_ARCH_ARM, UC_MODE_THUMB, UC_MODE_MCLASS, UC_HOOK_CODE
from unicorn.arm_const import *
import random
# standalone trace of the original under HP zero-state pokes
E = H.E
uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
pages = {}
def seed_page(base):
    return random.Random(f"by:{12345}:{base:#x}").randbytes(0x1000)
def ensure(base, fill=None):
    base &= ~0xFFF
    if base not in pages:
        uc.mem_map(base, 0x1000)
        uc.mem_write(base, fill if fill is not None else seed_page(base))
        pages[base] = True
    return base
from unicorn import UC_HOOK_MEM_INVALID, UC_MEM_FETCH_UNMAPPED
def hook_invalid(uc_, access, address, size, value, ud):
    if (address & ~0xFFF) >= 0xFFFFF000: return False
    if access == UC_MEM_FETCH_UNMAPPED: ensure(address, b"\x70\x47" * 0x800)
    else: ensure(address)
    return True
uc.hook_add(UC_HOOK_MEM_INVALID, hook_invalid)
for off in range(0, 0x20000, 0x1000): ensure(0x08000000 + off, b"\x00" * 0x1000)
uc.mem_write(0x08000000, H.ho.BASELINE[:0x20000])
uc.mem_write(E, H.ORIG)
for callee in H.CALLEES:
    if 0x08000000 <= callee < 0x08020000 and not (E <= callee < E + len(H.ORIG)):
        uc.mem_write(callee, b"\x70\x47")
for off in range(0, 0x10000, 0x1000):
    base = 0x20000000 + off
    ensure(base, bytes(((base + k - (0x20000000 + 0x8000)) & 0xFF) for k in range(0x1000)))
for off in range(0, 0x10000, 0x1000): ensure(0x30000000 + off)
ensure(0x70000000, b"\x70\x47" * 0x800)
for paddr, psize, pvalue in H.ZERO_POKES:
    ensure(paddr)
    uc.mem_write(paddr, pvalue.to_bytes(psize, "little"))
WATCH = {0x08006fd0, 0x08006fd2, 0x080070b6, 0x08007460, 0x080075fc, 0x08007362}
def chook(uc_, address, size, _):
    t = address & ~1
    if t in WATCH:
        r = [uc_.reg_read(x) for x in (UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3, UC_ARM_REG_R4, UC_ARM_REG_R5, UC_ARM_REG_R6, UC_ARM_REG_R7, UC_ARM_REG_SP)]
        print(f"@{t:#x} r0={r[0]:#x} r1={r[1]:#x} r2={r[2]:#x} r3={r[3]:#x} r4={r[4]:#x} r5={r[5]:#x} r6={r[6]:#x} r7={r[7]:#x} sp={r[8]:#x}")
    if E <= address < E + len(H.ORIG): return
    if 0x70000000 <= address < 0x70001000: return
    lr = uc_.reg_read(UC_ARM_REG_LR)
    uc_.reg_write(UC_ARM_REG_PC, lr)
uc.hook_add(UC_HOOK_CODE, chook)
regs, seed = bp._stub_cases(E)[0]
rids = [UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3, UC_ARM_REG_R4, UC_ARM_REG_R5, UC_ARM_REG_R6, UC_ARM_REG_R7, UC_ARM_REG_R8, UC_ARM_REG_R9, UC_ARM_REG_R10, UC_ARM_REG_R11, UC_ARM_REG_R12]
for rid, val in zip(rids, regs): uc.reg_write(rid, val)
uc.reg_write(UC_ARM_REG_SP, 0x20000000 + 0x8000)
uc.reg_write(UC_ARM_REG_LR, 0x70000001)
print("entry regs:", [hex(x) for x in regs[:4]], "seed", seed)
try:
    uc.emu_start(E | 1, 0x70000000, count=60000)
    print("returned, pc:", hex(uc.reg_read(UC_ARM_REG_PC)))
except Exception as ex:
    print("fault:", ex, "pc:", hex(uc.reg_read(UC_ARM_REG_PC)))
