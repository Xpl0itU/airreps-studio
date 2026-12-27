import sys, json
sys.path.insert(0, 'decomp/cwork/boot-ho')
sys.path.insert(0, '/home/hatch/.local/lib/python3.12/site-packages')
sys.path.insert(0, 'decomp/tools')
import ho, bootregion_probe as bp
from unicorn import (Uc, UC_ARCH_ARM, UC_MODE_THUMB, UC_MODE_MCLASS, UcError,
                     UC_HOOK_MEM_INVALID, UC_HOOK_CODE, UC_MEM_FETCH_UNMAPPED)
from unicorn.arm_const import *
import random
E = 0x08006ba8
led = json.load(open('decomp/ledger-bootregion.json'))['functions']['0x08006ba8']
callees = frozenset(led['calls'])
cases = bp._stub_cases(E)
# find a completing and a non-completing case
comp = None; noncomp = None
for idx, (regs, seed) in enumerate(cases):
    o, oe = bp._run_stubbed(ho.BASELINE[E-ho.BASE:E-ho.BASE+6412], E, ho.BASELINE, regs, seed, callees, None)
    if o is not None and comp is None: comp = (idx, regs, seed)
    if o is None and noncomp is None: noncomp = (idx, regs, seed, oe)
    if comp and noncomp: break
print("completing case:", comp[0] if comp else None, "noncompleting:", noncomp[0] if noncomp else None, noncomp[3] if noncomp else "")

def trace(regs, seed, maxlog=400):
    uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
    pages = {}
    def seed_page(base): return random.Random(f"by:{seed}:{base:#x}").randbytes(bp.PAGE)
    def ensure(base, fill=None):
        base &= ~(bp.PAGE - 1)
        if base not in pages:
            uc.mem_map(base, bp.PAGE); uc.mem_write(base, fill if fill is not None else seed_page(base)); pages[base] = True
        return base
    def hook_invalid(uc_, access, address, size, value, user_data):
        if (address & ~(bp.PAGE - 1)) >= 0xFFFFF000: return False
        if access == UC_MEM_FETCH_UNMAPPED: ensure(address, b"\x70\x47" * (bp.PAGE // 2))
        else: ensure(address)
        return True
    uc.hook_add(UC_HOOK_MEM_INVALID, hook_invalid)
    for off in range(0, bp.REGION_SPAN, bp.PAGE): ensure(bp.REGION_BASE + off, b"\x00" * bp.PAGE)
    uc.mem_write(bp.REGION_BASE, ho.BASELINE[:bp.REGION_SPAN])
    for callee in callees:
        if bp.REGION_BASE <= callee < bp.REGION_BASE + bp.REGION_SPAN:
            uc.mem_write(callee, b"\x70\x47")
    for off in range(0, 0x10000, bp.PAGE):
        base = bp.STUB_STACK + off
        ensure(base, bytes(((base + k - (bp.STUB_STACK + 0x8000)) & 0xFF) for k in range(bp.PAGE)))
    ensure(bp.STUB_SCRATCH)
    for off in range(0, 0x10000, bp.PAGE): ensure(bp.STUB_SCRATCH + off)
    ensure(bp.STUB_SENTINEL, b"\x70\x47" * (bp.PAGE // 2))
    seq = []
    def chook(uc_, address, size, _):
        if E <= address < E + 6412:
            if not seq or seq[-1] != address: seq.append(address)
            return
        if bp.STUB_SENTINEL <= address < bp.STUB_SENTINEL + bp.PAGE: return
        uc_.reg_write(UC_ARM_REG_PC, uc_.reg_read(UC_ARM_REG_LR))
    uc.hook_add(UC_HOOK_CODE, chook)
    reg_ids = [UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3, UC_ARM_REG_R4, UC_ARM_REG_R5, UC_ARM_REG_R6, UC_ARM_REG_R7, UC_ARM_REG_R8, UC_ARM_REG_R9, UC_ARM_REG_R10, UC_ARM_REG_R11, UC_ARM_REG_R12]
    for rid, val in zip(reg_ids, regs): uc.reg_write(rid, val)
    uc.reg_write(UC_ARM_REG_SP, bp.STUB_STACK + 0x8000)
    uc.reg_write(UC_ARM_REG_LR, bp.STUB_SENTINEL | 1)
    try: uc.emu_start(E | 1, bp.STUB_SENTINEL, count=60000)
    except UcError as e: seq.append(f"fault {e}")
    return seq
if noncomp:
    seq = trace(noncomp[1], noncomp[2])
    print("noncomp seq tail:", [hex(x) if isinstance(x, int) else x for x in seq[-14:]])
if comp:
    seq = trace(comp[1], comp[2])
    print("comp seq len:", len(seq))
    print("comp seq:", [hex(x) for x in seq[:60]])
