import sys
sys.path.insert(0, 'decomp/cwork/boot-hs'); sys.path.insert(0, 'decomp/cwork/boot-hr')
sys.path.insert(0, '/home/hatch/.local/lib/python3.12/site-packages'); sys.path.insert(0, 'decomp/tools')
import hs_lib as H, hr_lib, bootregion_probe as bp
from gen_encoding import S
from shapes import ZERO
import random
from unicorn import (Uc, UC_ARCH_ARM, UC_MODE_THUMB, UC_MODE_MCLASS,
                     UcError, UC_HOOK_MEM_INVALID, UC_HOOK_CODE, UC_HOOK_MEM_WRITE)
from unicorn.arm_const import *

E, PAGE = H.E, bp.PAGE
shape_name = sys.argv[1] if len(sys.argv) > 1 else 'session name len3'
name, plan, pokes = next(s for s in S if s[0] == shape_name)
pk = list(ZERO) + list(pokes)
regs_in, case_seed = bp._stub_cases(E)[int(sys.argv[2]) if len(sys.argv) > 2 else 0]
code, region = H.ORIG, hr_lib.ho.BASELINE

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
    if (address & ~(PAGE - 1)) >= 0xFFFFF000: return False
    if access == 5:  # FETCH_UNMAPPED
        ensure(address, b"\x70\x47" * (PAGE // 2))
    else:
        ensure(address)
    return True
uc.hook_add(UC_HOOK_MEM_INVALID, hook_invalid)
for off in range(0, bp.REGION_SPAN, PAGE):
    ensure(bp.REGION_BASE + off, b"\x00" * PAGE)
uc.mem_write(bp.REGION_BASE, region[:bp.REGION_SPAN])
uc.mem_write(E, code)
for callee in H.CALLEES:
    if bp.REGION_BASE <= callee < bp.REGION_BASE + bp.REGION_SPAN and \
            not (E <= callee < E + len(code)):
        uc.mem_write(callee, b"\x70\x47")
for off in range(0, 0x10000, PAGE):
    base = bp.STUB_STACK + off
    ensure(base, bytes(((base + k - (bp.STUB_STACK + 0x8000)) & 0xFF) for k in range(PAGE)))
ensure(bp.STUB_SCRATCH)
for off in range(0, 0x10000, PAGE):
    ensure(bp.STUB_SCRATCH + off)
ensure(bp.STUB_SENTINEL, b"\x70\x47" * (PAGE // 2))
for paddr, psize, pvalue in pk:
    ensure(paddr); uc.mem_write(paddr, pvalue.to_bytes(psize, "little"))

state = {'r4': None, 'writes': [], 'at712e': None, 'hits712e': 0}
def whook(uc_, access, address, size, value, user_data):
    r4 = state['r4']
    if r4 is not None and r4 + 0x190 <= address < r4 + 0x1B0:
        state['writes'].append((hex(uc_.reg_read(UC_ARM_REG_PC)), hex(address), size, hex(value)))
def chook(uc_, address, size_, _):
    if 0x08006FD0 <= address < 0x08007240 and state['r4'] is None:
        state['r4'] = uc_.reg_read(UC_ARM_REG_R4)
        print('session cluster entered, r4 =', hex(state['r4']))
    if address == 0x0800712E:
        state['hits712e'] += 1
        if state['at712e'] is None and state['r4'] is not None:
            r4 = state['r4']
            state['at712e'] = uc_.mem_read(r4 + 0x19F, 3).hex()
    if not (E <= address < E + len(code)) and not (bp.STUB_SENTINEL <= address < bp.STUB_SENTINEL + PAGE):
        uc_.reg_write(UC_ARM_REG_PC, uc_.reg_read(UC_ARM_REG_LR))
uc.hook_add(UC_HOOK_MEM_WRITE, whook)
uc.hook_add(UC_HOOK_CODE, chook)
reg_ids = [UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3,
           UC_ARM_REG_R4, UC_ARM_REG_R5, UC_ARM_REG_R6, UC_ARM_REG_R7,
           UC_ARM_REG_R8, UC_ARM_REG_R9, UC_ARM_REG_R10, UC_ARM_REG_R11, UC_ARM_REG_R12]
for rid, val in zip(reg_ids, regs_in):
    uc.reg_write(rid, val)
uc.reg_write(UC_ARM_REG_SP, bp.STUB_STACK + 0x8000)
uc.reg_write(UC_ARM_REG_LR, bp.STUB_SENTINEL | 1)
try:
    uc.emu_start(E | 1, bp.STUB_SENTINEL, count=60000)
    print('completed')
except UcError as e:
    print('fault:', e, 'PC', hex(uc.reg_read(UC_ARM_REG_PC)))
print('hits at 0x0800712e:', state['hits712e'], 'bytes [r4+0x19f..0x1a1] then:', state['at712e'])
print('writes to [r4+0x190, r4+0x1b0):')
for w in state['writes'][:40]:
    print('  from', w[0], 'addr', w[1], 'size', w[2], 'val', w[3])
