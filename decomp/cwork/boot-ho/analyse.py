#!/usr/bin/env python3
"""HO grouping analysis: CFG closure per asm extent over the probe
baseline (build output, never the capture), extent-level flow
families, entry evidence. Evidence-side only; writes groups.json."""
import json, sys
sys.path.insert(0, 'decomp/tools')
from pathlib import Path
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
import bootregion_probe as bp

BASE = 0x08000000
baseline = Path('decomp/build/bootregion/probe-baseline.bin').read_bytes()
led = json.load(open('decomp/ledger-bootregion.json'))['functions']
cen = {f['address']: f for f in json.load(open('decomp/census-bootregion.json'))['functions']}
rows = sorted((int(k,16), v) for k,v in led.items())
extents = [(a, a+v['size']) for a,v in rows]
def extent_of(a):
    for lo,hi in extents:
        if lo <= a < hi: return lo
    return None

md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS); md.detail=True
BR = {"b","beq","bne","bcs","bhs","bcc","blo","bmi","bpl","bvs","bvc","bhi","bls","bge","blt","bgt","ble"}
IT = ("it","itt","ite","ittt","itte","itet","itttt","ittte","itete","ittee","ittet")

def closure(start, lo_bound=0x08003000, hi_bound=0x0800C4F0):
    """Recursive-descent closure from start over the whole code
    extent. Returns (blocks:set of insn addrs, returns:bool,
    exits:set of out-of-closure targets, complete:bool)."""
    seen=set(); work=[start]; returns=False; exits=set(); complete=True
    while work:
        a=work.pop(); it_arms=0
        while lo_bound <= a < hi_bound and a not in seen:
            off=a-BASE
            got=list(md.disasm(baseline[off:off+4], a, count=1))
            if not got: complete=False; break
            i=got[0]; seen.add(a)
            m=i.mnemonic.replace('.w','')
            nxt=a+i.size; pred=it_arms>0
            if m in IT: it_arms=len(m)-1
            elif it_arms: it_arms-=1
            if m in ("tbb","tbh"):
                idx=None
                if i.operands and i.operands[0].type==3: idx=i.reg_name(i.operands[0].mem.index)
                # reuse probe's table parse relative to region start
                code=baseline[0x3000:0xC4F0]
                tg=bp._tbb_targets(code, 0x08003000, a, m, None)
                if not tg: complete=False
                for t in tg:
                    if t not in seen: work.append(t)
                break
            if m=="bx" and "lr" not in i.op_str and not pred:
                exits.add(('bx', i.op_str)); complete=False; break
            if m=="bx" or (m=="pop" and "pc" in i.op_str):
                if pred: a=nxt; continue
                returns=True; break
            if m.startswith("ldr") and i.op_str.startswith("pc,"):
                complete=False; break
            if m=="bl" or m=="blx":
                a=nxt; continue
            if m in BR:
                from capstone.arm import ARM_OP_IMM
                t=i.operands[-1].imm & ~1 if i.operands and i.operands[-1].type==ARM_OP_IMM else None
                if t is not None:
                    if not (lo_bound <= t < hi_bound): exits.add(('br', t))
                    elif t not in seen: work.append(t)
                if m=="b" and not pred: break
                a=nxt; continue
            a=nxt
        else:
            continue
        # fell off a block end without terminator: fall-through
        if a not in seen and lo_bound <= a < hi_bound:
            exits.add(('fall', a))
    return seen, returns, exits, complete

out={}
asm=[a for a,v in rows if v['c_conversion']['form']=='asm']
for a,v in rows:
    if v['c_conversion']['form']!='asm': continue
    seen, ret, exits, comp = closure(a)
    touched = sorted({extent_of(x) for x in seen} - {None})
    out[f'{a:#x}'] = {
        'size': v['size'], 'reason': v['c_conversion']['reason'][:60],
        'evidence': v.get('evidence'), 'caller_count': v.get('caller_count'),
        'pointer_refs': v.get('pointer_refs'),
        'closure_insns': len(seen), 'closure_min': f'{min(seen):#x}' if seen else None,
        'closure_max': f'{max(seen):#x}' if seen else None,
        'returns': ret, 'complete': comp,
        'exits': [(k, f'{t:#x}' if isinstance(t,int) else t) for k,t in sorted(exits, key=lambda e: str(e))][:6],
        'touches_extents': [f'{t:#x}' for t in touched],
    }
json.dump(out, open('decomp/cwork/boot-ho/closures.json','w'), indent=1)
for k,v in out.items():
    print(k, 'sz', v['size'], 'insns', v['closure_insns'], f"[{v['closure_min']}..{v['closure_max']}]",
          'ret' if v['returns'] else 'NORET', 'complete' if v['complete'] else 'INCOMPLETE',
          'touches', v['touches_extents'], 'exits', v['exits'][:3])
