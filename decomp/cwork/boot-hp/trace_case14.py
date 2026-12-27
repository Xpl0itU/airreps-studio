import sys, json
sys.path.insert(0, 'decomp/cwork/boot-ho')
sys.path.insert(0, '/home/hatch/.local/lib/python3.12/site-packages')
sys.path.insert(0, 'decomp/tools')
import ho, bootregion_probe as bp
from unicorn import (Uc, UC_ARCH_ARM, UC_MODE_THUMB, UC_MODE_MCLASS, UcError,
                     UC_HOOK_MEM_INVALID, UC_HOOK_CODE, UC_MEM_FETCH_UNMAPPED)
from unicorn.arm_const import *
import random
ENTRY = 0x08006424; D_LO = 0x080062ae
case = json.load(open('decomp/cwork/boot-hp/divcase2-08006424.json'))
regs_in, seed = case['regs'], case['seed']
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
uc.mem_write(0x08006592, b"\x70\x47")
for off in range(0, 0x10000, bp.PAGE):
    base = bp.STUB_STACK + off
    ensure(base, bytes(((base + k - (bp.STUB_STACK + 0x8000)) & 0xFF) for k in range(bp.PAGE)))
ensure(bp.STUB_SCRATCH)
for off in range(0, 0x10000, bp.PAGE): ensure(bp.STUB_SCRATCH + off)
ensure(bp.STUB_SENTINEL, b"\x70\x47" * (bp.PAGE // 2))
watch = [0x08006424, 0x08006440, 0x08006444, 0x08006458, 0x08006492, 0x080064a6, 0x08006506, 0x08006524, 0x08006542, 0x08006550, 0x08006568]
def chook(uc_, address, size, _):
    if address in watch:
        r = [uc_.reg_read(x) for x in (UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3, UC_ARM_REG_R4, UC_ARM_REG_R5, UC_ARM_REG_R6, UC_ARM_REG_R12)]
        print(f"@{address:#x} r0={r[0]:08x} r1={r[1]:08x} r2={r[2]:08x} r3={r[3]:08x} r4={r[4]:08x} r5={r[5]:08x} r6={r[6]:08x} ip={r[7]:08x} cpsr={uc_.reg_read(UC_ARM_REG_CPSR):08x}")
uc.hook_add(UC_HOOK_CODE, chook)
reg_ids = [UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3, UC_ARM_REG_R4, UC_ARM_REG_R5, UC_ARM_REG_R6, UC_ARM_REG_R7, UC_ARM_REG_R8, UC_ARM_REG_R9, UC_ARM_REG_R10, UC_ARM_REG_R11, UC_ARM_REG_R12]
for rid, val in zip(reg_ids, regs_in): uc.reg_write(rid, val)
uc.reg_write(UC_ARM_REG_SP, bp.STUB_STACK + 0x8000)
uc.reg_write(UC_ARM_REG_LR, bp.STUB_SENTINEL | 1)
try: uc.emu_start(ENTRY | 1, bp.STUB_SENTINEL, count=60000)
except UcError as e: print("fault", e)
print("exit r0..r5", [hex(uc.reg_read(x)) for x in reg_ids[:6]])
