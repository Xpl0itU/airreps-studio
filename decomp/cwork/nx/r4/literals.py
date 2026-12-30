#!/usr/bin/env python3
import sys, json
sys.path.insert(0, '/home/hatch/workspace/airreps/nx-r4-wt/decomp/tools')
import fota_pack as fp
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB
from capstone.arm import ARM_OP_MEM, ARM_REG_PC
BASE=0x081CA000; R4='/home/hatch/workspace/airreps/nx-r4-wt/decomp/cwork/nx/r4'
raw=open(R4+'/stock-unpacked.raw','rb').read(); b=fp.MODELS['865']['bounds']; cm4=raw[b[1]:b[2]]
L=json.load(open('/home/hatch/workspace/airreps/nx-r4-wt/decomp/ledger.json'))
md=Cs(CS_ARCH_ARM, CS_MODE_THUMB); md.detail=True
out={}
for a in [l.strip() for l in open(R4+'/population.txt') if l.strip()]:
    size=L[a]['size']; start=int(a,16)&~1; ents=[]
    for ins in md.disasm(cm4[start-BASE:start-BASE+size], start):
        for op in ins.operands:
            if op.type==ARM_OP_MEM and op.mem.base==ARM_REG_PC:
                tgt=((ins.address+4)&~3)+op.mem.disp
                w=int.from_bytes(cm4[tgt-BASE:tgt-BASE+4],'little') if 0<=tgt-BASE<len(cm4)-4 else None
                ents.append(dict(at=hex(ins.address), tgt=hex(tgt), word=hex(w) if w is not None else None))
    if ents: out[a]=ents
json.dump(out, open(R4+'/literals.json','w'), indent=1)
for a,es in out.items():
    for e in es: print(a, e['at'], '->', e['tgt'], '=', e['word'])
