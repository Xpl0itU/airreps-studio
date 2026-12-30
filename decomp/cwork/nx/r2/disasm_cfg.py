#!/usr/bin/env python3
# NX-R2: fresh Capstone disasm + CFG block split for placed records 51-100.
import json, sys, csv
sys.path.insert(0, '/home/hatch/workspace/airreps/nx-r2-wt/decomp/tools')
import fota_pack as fp
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB
from capstone import CS_GRP_JUMP, CS_GRP_CALL

BASE = 0x081CA000
raw = open('/home/hatch/workspace/airreps/nx-r2-wt/decomp/cwork/nx/r2/stock-unpacked.raw','rb').read()
b = fp.MODELS['865']['bounds']
cm4 = raw[b[1]:b[2]]
addrs = [l.strip() for l in open('/home/hatch/workspace/airreps/nx-r2-wt/decomp/cwork/nx/r2/placed-addrs.txt')][50:100]
L = json.load(open('/home/hatch/workspace/airreps/nx-r2-wt/decomp/ledger.json'))
md = Cs(CS_ARCH_ARM, CS_MODE_THUMB); md.detail = True
BR = {'b','bne','beq','bcs','bcc','bmi','bpl','bvs','bvc','bhi','bls','bge','blt','bgt','ble','bal','cbz','cbnz','tbb','tbh','bx','blx','pop','ldmia'}
out_rows = []
import os
os.makedirs('/home/hatch/workspace/airreps/nx-r2-wt/decomp/cwork/nx/r2/disasm', exist_ok=True)
for a in addrs:
    ent = L[a]; size = ent['size']; start = int(a,16) & ~1
    code = cm4[start-BASE:start-BASE+size]
    insns = list(md.disasm(code, start))
    leaders = {start}; covered_end = start
    for ins in insns:
        covered_end = max(covered_end, ins.address+ins.size)
        m = ins.mnemonic
        if m in BR or ins.group(CS_GRP_JUMP):
            for op in ins.operands:
                if op.type == 2:  # imm target
                    t = op.imm & ~1
                    if start <= t < start+size: leaders.add(t)
            nxt = ins.address + ins.size
            if start <= nxt < start+size: leaders.add(nxt)
    blocks = sorted(leaders)
    blist = []
    for i, s in enumerate(blocks):
        e = blocks[i+1] if i+1 < len(blocks) else start+size
        blist.append((s, e))
    with open(f'/home/hatch/workspace/airreps/nx-r2-wt/decomp/cwork/nx/r2/disasm/{a}.txt','w') as f:
        f.write(f'# {a} stock size {size} insns {len(insns)} decoded_end {covered_end:#x} record_end {start+size:#x}\n')
        f.write('# blocks: ' + ' '.join(f'{s:#x}-{e:#x}' for s,e in blist) + '\n')
        for ins in insns:
            mark = ' ; BLOCK' if ins.address in leaders else ''
            f.write(f'{ins.address:#010x}: {ins.mnemonic:8s} {ins.op_str}{mark}\n')
    out_rows.append(dict(record=a, size=size, insns=len(insns), blocks_total=len(blist),
                         blocks=' '.join(f'{s:#x}-{e:#x}' for s,e in blist),
                         decoded_end=hex(covered_end)))
json.dump(out_rows, open('/home/hatch/workspace/airreps/nx-r2-wt/decomp/cwork/nx/r2/cfg.json','w'), indent=1)
for r in out_rows: print(r['record'], r['size'], 'insns', r['insns'], 'blocks', r['blocks_total'], 'decoded_end', r['decoded_end'])
