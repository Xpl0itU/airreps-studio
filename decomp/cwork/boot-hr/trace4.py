import sys
sys.path.insert(0, 'decomp/cwork/boot-hr')
import hr_lib as H
import bootregion_probe as bp
from unicorn import Uc, UC_ARCH_ARM, UC_MODE_THUMB, UC_MODE_MCLASS, UC_HOOK_CODE, UC_HOOK_MEM_INVALID, UC_MEM_FETCH_UNMAPPED
from unicorn.arm_const import *
import random
E = H.E
PLAN = {"writes": {
    (0x08004A9C, 0): [(1, 0, 2, 0x100)],
    (0x080048C0, 0): [(0, 0, 1, 0), (1, 0, 4, 0x08014000), (2, 0, 4, 0x100000)],
    (0x08004104, 0): [(1, 0, 1, 0x11), (1, 1, 1, 0), (1, 2, 1, 0x0A), (1, 3, 1, 0)],
    (0x08004104, 1): [(1, 1, 1, 1), (1, 2, 2, 0x1000), (1, 6, 4, 0x10000)]},
    "by_key": {(0x080048C0, 0): 0, (0x08004104, 0): 0, (0x08004104, 1): 0,
               (0x08004104, 2): 0},
    "by_target": {0x08004FE8: 0, 0x08008B48: 0, 0x08005984: 1}}
# patch _run_stubbed's chook via a wrapper: easier - copy of _run_stubbed is
# long; instead run the real one but first verify with a direct mini-run:
# use bp._run_stubbed with a hit set and a post-hoc check is impossible for
# mid-state; do a manual unicorn run replicating the stub model for the
# original only, with plan application copied from bp source.
import inspect
src = inspect.getsource(bp._run_stubbed)
print("writes lookup present:", 'plan.get("writes", {})' in src)
# simpler: instrument by running orig through _run_stubbed with hit set,
# then check final state is not enough. Do manual trace:
uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
pages = {}
SEED = [0]
def seed_page(base):
    return random.Random(f"by:{SEED[0]}:{base:#x}").randbytes(0x1000)
def ensure(base, fill=None):
    base &= ~0xFFF
    if base not in pages:
        uc.mem_map(base, 0x1000)
        uc.mem_write(base, fill if fill is not None else seed_page(base))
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
CAL = H.CALLEES
for callee in CAL:
    if 0x08000000 <= callee < 0x08020000 and not (E <= callee < E + len(H.ORIG)):
        uc.mem_write(callee, b"\x70\x47")
for off in range(0, 0x10000, 0x1000):
    base = 0x20000000 + off
    ensure(base, bytes(((base + k - (0x20000000 + 0x8000)) & 0xFF) for k in range(0x1000)))
for off in range(0, 0x10000, 0x1000): ensure(0x30000000 + off)
ensure(0x70000000, b"\x70\x47" * 0x800)
for paddr, psize, pvalue in H.ZERO_POKES:
    ensure(paddr); uc.mem_write(paddr, pvalue.to_bytes(psize, "little"))
occ = {}
RID = [UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3]
def chook(uc_, address, size, _):
    t = address & ~1
    if t == 0x08007742:
        sp = uc_.reg_read(UC_ARM_REG_SP)
        print("at 7742: [sp+0x70..78] =", uc_.mem_read(sp + 0x70, 8).hex())
    if E <= address < E + len(H.ORIG): return
    if 0x70000000 <= address < 0x70001000: return
    lr = uc_.reg_read(UC_ARM_REG_LR)
    o = occ.get(t, 0); occ[t] = o + 1
    for areg, off, wsz, wval in PLAN.get("writes", {}).get((t, o), ()):
        wa = uc_.reg_read(RID[areg]) + off
        ensure(wa); uc_.mem_write(wa, wval.to_bytes(wsz, "little"))
    v = None
    if (t, o) in PLAN.get("by_key", {}): v = PLAN["by_key"][(t, o)]
    elif t in PLAN.get("by_target", {}): v = PLAN["by_target"][t]
    if v is not None: uc_.reg_write(UC_ARM_REG_R0, v & 0xFFFFFFFF)
    uc_.reg_write(UC_ARM_REG_PC, lr)
uc.hook_add(UC_HOOK_CODE, chook)
regs, seed = bp._stub_cases(E)[0]
SEED[0] = seed
rids = [UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3, UC_ARM_REG_R4, UC_ARM_REG_R5, UC_ARM_REG_R6, UC_ARM_REG_R7, UC_ARM_REG_R8, UC_ARM_REG_R9, UC_ARM_REG_R10, UC_ARM_REG_R11, UC_ARM_REG_R12]
for rid, val in zip(rids, regs): uc.reg_write(rid, val)
uc.reg_write(UC_ARM_REG_SP, 0x20000000 + 0x8000)
uc.reg_write(UC_ARM_REG_LR, 0x70000001)
try:
    uc.emu_start(E | 1, 0x70000000, count=60000)
    print("returned")
except Exception as ex:
    print("fault:", ex, hex(uc.reg_read(UC_ARM_REG_PC)))
