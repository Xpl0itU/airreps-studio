import sys
sys.path.insert(0, 'decomp/cwork/boot-hr')
import hr_lib as H
import bootregion_probe as bp
from unicorn import Uc, UC_ARCH_ARM, UC_MODE_THUMB, UC_MODE_MCLASS, UC_HOOK_CODE, UC_HOOK_MEM_INVALID, UC_MEM_FETCH_UNMAPPED
from unicorn.arm_const import *
import random
E = H.E
uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
pages = {}
def seed_page(base, seed):
    return random.Random(f"by:{seed}:{base:#x}").randbytes(0x1000)
CUR = [0]
def ensure(base, fill=None):
    base &= ~0xFFF
    if base not in pages:
        uc.mem_map(base, 0x1000)
        uc.mem_write(base, fill if fill is not None else seed_page(base, CUR[0]))
        pages[base] = True
    return base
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
pokes = list(H.ZERO_POKES) + [(0x040093CE + 0x12 * i, 1, 2 + i) for i in range(18)]
for paddr, psize, pvalue in pokes:
    ensure(paddr)
    uc.mem_write(paddr, pvalue.to_bytes(psize, "little"))
print("tag byte at 0x040093CE now:", uc.mem_read(0x040093CE, 1)[0])
WATCH = {0x08007460, 0x08007474, 0x0800747c, 0x080075e2}
def chook(uc_, address, size, _):
    t = address & ~1
    if t in WATCH:
        r = [uc_.reg_read(x) for x in (UC_ARM_REG_R0, UC_ARM_REG_R2, UC_ARM_REG_R3, UC_ARM_REG_R6, UC_ARM_REG_R7, UC_ARM_REG_R8)]
        print(f"@{t:#x} r0={r[0]:#x} r2={r[1]:#x} r3={r[2]:#x} r6={r[3]:#x} r7={r[4]:#x} r8={r[5]:#x}")
    if E <= address < E + len(H.ORIG): return
    if 0x70000000 <= address < 0x70001000: return
    uc_.reg_write(UC_ARM_REG_PC, uc_.reg_read(UC_ARM_REG_LR))
uc.hook_add(UC_HOOK_CODE, chook)
regs, seed = bp._stub_cases(E)[0]
CUR[0] = seed
# NOTE: pages were seeded above with seed=0 via ensure default; redo properly:
rids = [UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3, UC_ARM_REG_R4, UC_ARM_REG_R5, UC_ARM_REG_R6, UC_ARM_REG_R7, UC_ARM_REG_R8, UC_ARM_REG_R9, UC_ARM_REG_R10, UC_ARM_REG_R11, UC_ARM_REG_R12]
for rid, val in zip(rids, regs): uc.reg_write(rid, val)
uc.reg_write(UC_ARM_REG_SP, 0x20000000 + 0x8000)
uc.reg_write(UC_ARM_REG_LR, 0x70000001)
print("case seed", seed)
try:
    uc.emu_start(E | 1, 0x70000000, count=60000)
    print("returned")
except Exception as ex:
    print("fault:", ex, "pc:", hex(uc.reg_read(UC_ARM_REG_PC)))
