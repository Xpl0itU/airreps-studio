import sys, json, random
sys.path.insert(0, 'decomp/cwork/boot-ho')
sys.path.insert(0, '/home/hatch/.local/lib/python3.12/site-packages')
sys.path.insert(0, 'decomp/tools')
import ho, bootregion_probe as bp
from unicorn import (Uc, UC_ARCH_ARM, UC_MODE_THUMB, UC_MODE_MCLASS, UcError,
                     UC_HOOK_MEM_INVALID, UC_HOOK_CODE, UC_MEM_FETCH_UNMAPPED)
from unicorn.arm_const import *
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS

# verbatim copy of bp._run_stubbed with a transition log added
def run_traced(code, addr, region, regs_in, case_seed, callees, start=None):
    uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
    pages = {}
    def seed_page(base):
        return random.Random(f"by:{case_seed}:{base:#x}").randbytes(bp.PAGE)
    def ensure(base, fill=None):
        base &= ~(bp.PAGE - 1)
        if base not in pages:
            uc.mem_map(base, bp.PAGE)
            uc.mem_write(base, fill if fill is not None else seed_page(base))
            pages[base] = True
        return base
    def hook_invalid(uc_, access, address, size, value, user_data):
        if (address & ~(bp.PAGE - 1)) >= 0xFFFFF000: return False
        if access == UC_MEM_FETCH_UNMAPPED: ensure(address, b"\x70\x47" * (bp.PAGE // 2))
        else: ensure(address)
        return True
    uc.hook_add(UC_HOOK_MEM_INVALID, hook_invalid)
    for off in range(0, bp.REGION_SPAN, bp.PAGE): ensure(bp.REGION_BASE + off, b"\x00" * bp.PAGE)
    uc.mem_write(bp.REGION_BASE, region[:bp.REGION_SPAN])
    uc.mem_write(addr, code)
    for callee in callees:
        if bp.REGION_BASE <= callee < bp.REGION_BASE + bp.REGION_SPAN and \
                not (addr <= callee < addr + len(code)):
            uc.mem_write(callee, b"\x70\x47")
    for off in range(0, 0x10000, bp.PAGE):
        base = bp.STUB_STACK + off
        ensure(base, bytes(((base + k - (bp.STUB_STACK + 0x8000)) & 0xFF) for k in range(bp.PAGE)))
    ensure(bp.STUB_SCRATCH)
    for off in range(0, 0x10000, bp.PAGE): ensure(bp.STUB_SCRATCH + off)
    ensure(bp.STUB_SENTINEL, b"\x70\x47" * (bp.PAGE // 2))
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS); md.detail = True
    span_lo, span_hi = addr, addr + len(code)
    log = []
    def chook(uc_, address, size, _):
        if span_lo <= address < span_hi:
            log.append(address)
            return
        if bp.STUB_SENTINEL <= address < bp.STUB_SENTINEL + bp.PAGE: return
        lr = uc_.reg_read(UC_ARM_REG_LR)
        uc_.reg_write(UC_ARM_REG_PC, lr)
    uc.hook_add(UC_HOOK_CODE, chook)
    reg_ids = [UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3,
               UC_ARM_REG_R4, UC_ARM_REG_R5, UC_ARM_REG_R6, UC_ARM_REG_R7,
               UC_ARM_REG_R8, UC_ARM_REG_R9, UC_ARM_REG_R10, UC_ARM_REG_R11, UC_ARM_REG_R12]
    for rid, val in zip(reg_ids, regs_in): uc.reg_write(rid, val)
    uc.reg_write(UC_ARM_REG_SP, bp.STUB_STACK + 0x8000)
    uc.reg_write(UC_ARM_REG_LR, bp.STUB_SENTINEL | 1)
    try: uc.emu_start((addr if start is None else start) | 1, bp.STUB_SENTINEL, count=60000)
    except UcError as e:
        if uc.reg_read(UC_ARM_REG_PC) != bp.STUB_SENTINEL: return None, f"fault {e}", log, uc
    if uc.reg_read(UC_ARM_REG_PC) != bp.STUB_SENTINEL: return None, "no return", log, uc
    return [uc.reg_read(r) for r in reg_ids], None, log, uc

ENTRY = 0x08006424
pth, meta = ho.gen(ENTRY, 0x08005e64, 0x080065f4)
cand = ho.compile_cand(pth, ENTRY, f"hp_{ENTRY:08x}")
d_lo, d_hi = (int(x, 16) for x in meta["descent"])
orig = ho.BASELINE[d_lo - ho.BASE: d_hi - ho.BASE]
case = json.load(open('decomp/cwork/boot-hp/divcase-08006424.json'))
regs, seed = case['regs'], case['seed']
RELOC = 0x0800d000
out, err, log, _uc = run_traced(cand, RELOC, ho.BASELINE, regs, seed, frozenset([0x08006592]), start=RELOC)
print("cand exit r0..r3", [hex(x) for x in out[:4]] if out else err, "insns", len(log))
md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS); md.detail = True
# skeleton: only control-transfer instructions + their targets
seq = []
prev = None
for a in log:
    if a == prev: continue
    prev = a
    ins = list(md.disasm(bytes(cand[a-RELOC:a-RELOC+4]), a, count=1))
    if not ins: continue
    i = ins[0]
    if i.mnemonic[0] == 'b' or i.mnemonic in ('cbz','cbnz'):
        seq.append((a, f"{i.mnemonic} {i.op_str}"))
seen_loop = 0
for a, t in seq:
    if a in (0x0800d01e, 0x0800d03c):
        seen_loop += 1
        if seen_loop > 2: continue
    print(f"{a:#010x}: {t}")
