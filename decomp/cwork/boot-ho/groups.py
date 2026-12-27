#!/usr/bin/env python3
"""HO grouping: families = connected components of asm extents under
intra-routine flow (descent closure intersection, calls excluded);
entries = extent starts with call/pointer/entry evidence + interior
addresses targeted from outside their extent. Evidence-side only."""
import json, sys
sys.path.insert(0, '/home/hatch/.local/lib/python3.12/site-packages')
sys.path.insert(0, 'decomp/tools')
from pathlib import Path
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
from capstone.arm import ARM_OP_IMM
import bootregion_probe as bp

BASE=0x08000000; LO=0x08003000; HI=0x0800C4F0
baseline=Path('decomp/build/bootregion/probe-baseline.bin').read_bytes()
led=json.load(open('decomp/ledger-bootregion.json'))['functions']
rows=sorted((int(k,16),v) for k,v in led.items())
ext={a:(a, a+v['size']) for a,v in rows}
def extent_of(a):
    for lo,hi in ext.values():
        if lo<=a<hi: return lo
    return None
md=Cs(CS_ARCH_ARM, CS_MODE_THUMB|CS_MODE_MCLASS); md.detail=True
BR={"b","beq","bne","bcs","bhs","bcc","blo","bmi","bpl","bvs","bvc","bhi","bls","bge","blt","bgt","ble"}
IT=("it","itt","ite","ittt","itte","itet","itttt","ittte","itete","ittee","ittet")

def closure(start):
    seen=set(); work=[start]; returns=False; complete=True
    while work:
        a=work.pop(); it_arms=0
        while LO<=a<HI and a not in seen:
            got=list(md.disasm(baseline[a-BASE:a-BASE+4], a, count=1))
            if not got: complete=False; break
            i=got[0]; seen.add(a); m=i.mnemonic.replace('.w','')
            nxt=a+i.size; pred=it_arms>0
            if m in IT: it_arms=len(m)-1
            elif it_arms: it_arms-=1
            if m in ("tbb","tbh"):
                idx=None
                if i.operands and i.operands[0].type==3: idx=i.reg_name(i.operands[0].mem.index)
                code=baseline[LO-BASE:HI-BASE]
                tg=bp._tbb_targets(code, LO, a, m, bp._tbb_bound({}, a, idx) if idx else None)
                if not tg: complete=False
                work.extend(t for t in tg if t not in seen); break
            if m=="bx" and "lr" not in i.op_str and not pred:
                complete=False; break
            if m=="bx" or (m=="pop" and "pc" in i.op_str):
                if pred: a=nxt; continue
                returns=True; break
            if m.startswith("ldr") and i.op_str.startswith("pc,"):
                complete=False; break
            if m in ("bl","blx"): a=nxt; continue
            if m in BR:
                t=i.operands[-1].imm & ~1 if i.operands and i.operands[-1].type==ARM_OP_IMM else None
                if t is not None and LO<=t<HI and t not in seen: work.append(t)
                if m=="b" and not pred: break
                a=nxt; continue
            a=nxt
    return seen, returns, complete

# insn-level scan of every extent's closure for targets
clos={}; targets={}  # target -> set of source extents (flow or call)
for a,v in rows:
    seen,ret,comp=closure(a)
    clos[a]=(seen,ret,comp)
    for ia in seen:
        got=list(md.disasm(baseline[ia-BASE:ia-BASE+4], ia, count=1))
        if not got: continue
        i=got[0]; m=i.mnemonic.replace('.w','')
        if (m in BR or m in ("bl","blx")) and i.operands and i.operands[-1].type==ARM_OP_IMM:
            t=i.operands[-1].imm & ~1
            if LO<=t<HI: targets.setdefault(t,set()).add(a)

form={a:v['c_conversion']['form'] for a,v in rows}
OOS={0x08003048,0x080045e0,0x08006ba8,0x08008a2a,0x08008c80,0x0800b5e8,0x0800bb28,0x0800c008}
asm=[a for a,v in rows if form[a]=='asm']
# flow edges between asm extents
parent={a:a for a in asm if a not in OOS}
def find(x):
    while parent[x]!=x: parent[x]=parent[parent[x]]; x=parent[x]
    return x
def union(x,y):
    rx,ry=find(x),find(y)
    if rx!=ry: parent[ry]=rx
for a in list(parent):
    seen,_,_=clos[a]
    for t in {extent_of(x) for x in seen}:
        if t is not None and t!=a and form[t]=='asm' and t in parent: union(a,t)
fams={}
for a in parent: fams.setdefault(find(a),[]).append(a)

T=set()
for a,v in rows:
    seen,_,_=clos[a]
    for ia in seen:
        got=list(md.disasm(baseline[ia-BASE:ia-BASE+4], ia, count=1))
        if not got: continue
        i=got[0]; m=i.mnemonic.replace('.w','')
        if m in ("bl","blx") and i.operands and i.operands[-1].type==ARM_OP_IMM:
            T.add(i.operands[-1].imm & ~1)
import struct
for off in range(0, len(baseline)-4, 2):
    w=struct.unpack_from('<I', baseline, off)[0] & ~1
    if LO<=w<HI: T.add(w)
for a,v in rows:  # prologue starts seen in closures
    seen,_,_=clos[a]
    for ia in seen:
        got=list(md.disasm(baseline[ia-BASE:ia-BASE+4], ia, count=1))
        if got and got[0].mnemonic.replace('.w','')=='push' and 'lr' in got[0].op_str:
            T.add(ia)

out=[]
for root,members in sorted(fams.items(), key=lambda kv: min(kv[1])):
    members=sorted(members)
    lo=members[0]; hi=max(ext[a][1] for a in members)
    entries=[]; interior=[]
    for a in members:
        v=dict(rows)[a]
        ev=v.get('evidence') or []
        is_entry = v.get('caller_count',0)>0 or v.get('pointer_refs',0)>0 or 'entry' in ev or 'prologue' in ev
        entries.append({'addr':f'{a:#x}','entry':bool(is_entry),'evidence':ev,
                        'caller_count':v.get('caller_count'),'pointer_refs':v.get('pointer_refs'),
                        'size':v['size'],'form':form[a]})
    # interior targets: targeted from outside this extent, not an extent start
    for t in sorted(T | set(targets)):
        if lo<=t<hi and t not in ext and extent_of(t) in members:
            srcs=targets.get(t,set())
            outside=[x for x in srcs if x not in members]
            if outside or t in T:
                interior.append({'addr':f'{t:#x}','in_extent':f'{extent_of(t):#x}',
                                 'from':[f'{x:#x}' for x in sorted(srcs)] or ['ptr/prologue']})
    boundary_promoted=sorted({f'{extent_of(x):#x}' for a in members for x in clos[a][0]
                              if extent_of(x) is not None and form[extent_of(x)]!='asm'})
    out.append({'span':[f'{lo:#x}',f'{hi:#x}'],'members':entries,
                'interior_entries':interior,'boundary_promoted':boundary_promoted})
json.dump(out, open('decomp/cwork/boot-ho/groups.json','w'), indent=1)
for g in out:
    mem=[m['addr']+('*' if m['entry'] else '') for m in g['members']]
    print(g['span'], 'members:', mem, 'interior:', [i['addr'] for i in g['interior_entries']],
          'bnd:', g['boundary_promoted'])
print('families:', len(out), 'asm rows in families:', sum(len(g['members']) for g in out), 'oos rows:', len(OOS & set(asm)))
