#!/usr/bin/env python3
# dump.py ADDR LEN — disassemble stock CM4 bytes; also `lit ADDR` reads a word.
import sys
sys.path.insert(0, '/home/hatch/workspace/airreps/nx-r4-wt/decomp/tools')
import fota_pack as fp
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB
BASE = 0x081CA000
raw = open('/home/hatch/workspace/airreps/nx-r4-wt/decomp/cwork/nx/r4/stock-unpacked.raw','rb').read()
b = fp.MODELS['865']['bounds']; cm4 = raw[b[1]:b[2]]
def word(a): return int.from_bytes(cm4[a-BASE:a-BASE+4],'little')
if sys.argv[1]=='lit':
    a=int(sys.argv[2],16); print(f'{a:#x}: {word(a):#010x}'); sys.exit()
a=int(sys.argv[1],16)&~1; n=int(sys.argv[2],0)
md = Cs(CS_ARCH_ARM, CS_MODE_THUMB); md.detail=True
for ins in md.disasm(cm4[a-BASE:a-BASE+n], a):
    extra=''
    if ins.mnemonic.startswith('ldr') and '[pc' in ins.op_str:
        for op in ins.operands:
            if op.type==3 and op.mem.base==41:  # pc reg id varies; fallback below
                pass
    print(f'{ins.address:#010x}: {ins.mnemonic:8s} {ins.op_str}')
