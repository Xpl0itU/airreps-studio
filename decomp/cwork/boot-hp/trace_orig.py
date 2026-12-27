import sys, json
sys.path.insert(0, '/home/hatch/.local/lib/python3.12/site-packages')
import sys
sys.path.insert(0, "decomp/tools")
import bootregion_probe as bp
import sys
sys.path.insert(0, "decomp/tools")
import bootregion_probe as bp
from unicorn import Uc, UC_ARCH_ARM, UC_MODE_THUMB, UC_MODE_MCLASS, UC_HOOK_CODE, UcError
from unicorn.arm_const import *
import random

case = json.load(open('decomp/cwork/boot-hp/divcase-08006424.json'))
regs_in, seed = case['regs'], case['seed']
ENTRY = 0x08006424
region = open('decomp/build/bootregion/probe-baseline.bin','rb').read()
uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
pages = {}
def seed_page(base): return random.Random(f"by:{seed}:{base:#x}").randbytes(bp.PAGE)
def ensure(base, fill=None):
    base &= ~(bp.PAGE-1)
    if base not in pages:
        uc.mem_map(base, bp.PAGE); uc.mem_write(base, fill if fill is not None else seed_page(base)); pages[base]=True
from unicorn import UC_HOOK_MEM_INVALID, UC_MEM_FETCH_UNMAPPED
def hook_invalid(uc_, access, address, size, value, ud):
    if (address & ~(bp.PAGE-1)) >= 0xFFFFF000: return False
    if access == UC_MEM_FETCH_UNMAPPED: ensure(address, b"\x70\x47"*(bp.PAGE//2))
    else: ensure(address)
    return True
uc.hook_add(UC_HOOK_MEM_INVALID, hook_invalid)
for off in range(0, bp.REGION_SPAN, bp.PAGE): ensure(bp.REGION_BASE+off, b"\x00"*bp.PAGE)
uc.mem_write(bp.REGION_BASE, region[:bp.REGION_SPAN])
uc.mem_write(0x08006592, b"\x70\x47")  # stubbed callee overlay, as the runner
for off in range(0, 0x10000, bp.PAGE):
    base = bp.STUB_STACK+off
    ensure(base, bytes(((base+k-(bp.STUB_STACK+0x8000)) & 0xFF) for k in range(bp.PAGE)))
ensure(bp.STUB_SCRATCH)
for off in range(0, 0x10000, bp.PAGE): ensure(bp.STUB_SCRATCH+off)
ensure(bp.STUB_SENTINEL, b"\x70\x47"*(bp.PAGE//2))
log = []
RIDS = [UC_ARM_REG_R0,UC_ARM_REG_R1,UC_ARM_REG_R2,UC_ARM_REG_R3,UC_ARM_REG_R4,UC_ARM_REG_R5,UC_ARM_REG_R6,UC_ARM_REG_R12,UC_ARM_REG_LR]
def chook(uc_, address, size, _):
    if address == bp.STUB_SENTINEL: return
    if not (bp.REGION_BASE <= address < bp.REGION_BASE+bp.REGION_SPAN):
        # out-of-span: stub redirect like the runner
        lr = uc_.reg_read(UC_ARM_REG_LR); uc_.reg_write(UC_ARM_REG_PC, lr); return
    vals = [uc_.reg_read(r) for r in RIDS]
    cpsr = uc_.reg_read(UC_ARM_REG_CPSR)
    log.append((address, vals, (cpsr>>29)&1, (cpsr>>28)&1, (cpsr>>27)&1, (cpsr>>26)&1))  # Z C N V bits: CPSR N=31,Z=30,C=29,V=28
uc.hook_add(UC_HOOK_CODE, chook)
for rid, val in zip(RIDS[:8]+[UC_ARM_REG_R7,UC_ARM_REG_R8,UC_ARM_REG_R9,UC_ARM_REG_R10,UC_ARM_REG_R11], regs_in):
    pass
reg_ids = [UC_ARM_REG_R0,UC_ARM_REG_R1,UC_ARM_REG_R2,UC_ARM_REG_R3,UC_ARM_REG_R4,UC_ARM_REG_R5,UC_ARM_REG_R6,UC_ARM_REG_R7,UC_ARM_REG_R8,UC_ARM_REG_R9,UC_ARM_REG_R10,UC_ARM_REG_R11,UC_ARM_REG_R12]
for rid, val in zip(reg_ids, regs_in): uc.reg_write(rid, val)
uc.reg_write(UC_ARM_REG_SP, bp.STUB_STACK+0x8000)
uc.reg_write(UC_ARM_REG_LR, bp.STUB_SENTINEL|1)
try: uc.emu_start(ENTRY|1, bp.STUB_SENTINEL, count=60000)
except UcError as e: print("fault", e)
out = [uc.reg_read(r) for r in reg_ids]
print("exit regs", [hex(x) for x in out])
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
md = Cs(CS_ARCH_ARM, CS_MODE_THUMB|CS_MODE_MCLASS)
prev = None
for addr, vals, z, c, n, v in log:
    if addr == prev: continue
    prev = addr
    ins = list(md.disasm(region[addr-bp.REGION_BASE:addr-bp.REGION_BASE+4], addr, count=1))
    txt = f"{ins[0].mnemonic} {ins[0].op_str}" if ins else "?"
    print(f"{addr:#010x} {txt:28s} r0={vals[0]:#010x} r1={vals[1]:#010x} r2={vals[2]:#010x} r3={vals[3]:#010x} r4={vals[4]:#010x} r5={vals[5]:#010x} r6={vals[6]:#010x} ip={vals[7]:#010x} lr={vals[8]:#010x} Z{z} C{c} N{n} V{v}")
