import sys
sys.path.insert(0, '/home/hatch/.local/lib/python3.12/site-packages')
from unicorn import *
from unicorn.arm_const import *
uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
BASE=0xA2020000
uc.mem_map(BASE, 0x1000)
uc.mem_write(BASE+0x250, (0x11111111).to_bytes(4,'little'))
uc.mem_map(0x10000000, 0x1000)
# ldr r0,[r3,#0x250]; ldr r1,[r3,#0x250]; ldr r2,[r3,#0x250]; bx lr  with r3=BASE
code = bytes.fromhex('9847') # placeholder replaced below
# assemble by hand: ldr r0,[r3,0x250] = F8D0 0250? use bytes: ldr.w r0,[r3,#0x250]
import struct
ins = b''
ins += bytes.fromhex('d3f85002')  # ldr.w r0, [r3, #0x250]
ins += bytes.fromhex('d3f85012')  # ldr.w r1, [r3, #0x250]
ins += bytes.fromhex('d3f85022')  # ldr.w r2, [r3, #0x250]
ins += bytes.fromhex('7047')      # bx lr
uc.mem_write(0x10000000, ins)
count=[0]
def rd(uc_, access, address, size, value, ud):
    if address == BASE+0x250:
        count[0]+=1
        uc_.mem_write(BASE+0x250, (0x1000*count[0]).to_bytes(4,'little'))
uc.hook_add(UC_HOOK_MEM_READ, rd)
uc.reg_write(UC_ARM_REG_R3, BASE)
uc.reg_write(UC_ARM_REG_LR, 0x10000000+0x100)
uc.emu_start(0x10000001, 0x10000000+0x100)
print('r0=%#x r1=%#x r2=%#x reads=%d' % (uc.reg_read(UC_ARM_REG_R0), uc.reg_read(UC_ARM_REG_R1), uc.reg_read(UC_ARM_REG_R2), count[0]))
