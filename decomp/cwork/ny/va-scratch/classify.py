import json, re, subprocess
from pathlib import Path
WT=Path('.'); DECOMP=WT/'decomp'
sel={r['address']:r for r in json.load(open('decomp/cwork/ny/va-scratch/pool-sel-full.json'))}
rows=[]
for f in ['decomp/cwork/ny/va-scratch/p2a-rows.jsonl','decomp/cwork/ny/va-scratch/p2bcd-rows.jsonl']:
    for line in open(f):
        if line.strip(): rows.append(json.loads(line))
oc=json.load(open('decomp/cwork/ny/oc-overlap.json'))
ocset=set(oc['oc60'])|set(oc['pulled'])|{'0x082d4b00'}
comp=[r for r in rows if r['address'] not in ocset and isinstance(r['c_before'],int)]

def get_src(rel):
    p=DECOMP/rel
    if p.exists(): return p.read_text(errors='replace')
    # recover from git deletion like mj_run
    c=subprocess.run(['git','log','--diff-filter=D','--format=%H','-1','--','decomp/'+rel],capture_output=True,text=True,cwd=WT).stdout.strip()
    if not c: return None
    o=subprocess.run(['git','show',f'{c}^:decomp/{rel}'],capture_output=True,text=True,cwd=WT)
    return o.stdout if o.returncode==0 else None

def fz(text):
    """frame-zero volatile loop: returns bound or None"""
    if text is None: return None
    if 'volatile' not in text: return None
    # loops with large constant bound
    for m in re.finditer(r'for\s*\([^;]*;\s*\w+\s*<\s*(\d+)', text):
        if int(m.group(1))>=256: return int(m.group(1))
    for m in re.finditer(r'0\.\.(\d{3,})', text):  # rust range
        return int(m.group(1))
    # rust for off in 0..Nusize
    for m in re.finditer(r'0\.\.(\d+)usize', text):
        if int(m.group(1))>=256: return int(m.group(1))
    return None

out={}
miss=0
for r in comp:
    a=r['address']; s=sel[a]
    ct=get_src(s['c_source']); rt=get_src(s['rs_source'])
    if ct is None or rt is None: miss+=1
    out[a]={'c_fz':fz(ct),'rs_fz':fz(rt),'c_src':s['c_source'],'rs_src':s['rs_source']}
print('missing sources:',miss)
json.dump(out,open('decomp/cwork/ny/va-scratch/fz-class.json','w'),indent=0)
import collections
print('c_fz records:',sum(1 for v in out.values() if v['c_fz']))
print('rs_fz records:',sum(1 for v in out.values() if v['rs_fz']))
print('both:',sum(1 for v in out.values() if v['c_fz'] and v['rs_fz']))
for name,sub in [('both',lambda v:v['c_fz'] and v['rs_fz']),('c-only',lambda v:v['c_fz'] and not v['rs_fz']),('rs-only',lambda v:v['rs_fz'] and not v['c_fz']),('neither',lambda v:not v['c_fz'] and not v['rs_fz'])]:
    ss=[r for r in comp if sub(out[r['address']])]
    for lang in ['c','rs']:
        b=sum(r[f'{lang}_before'] for r in ss); a=sum(r[f'{lang}_after'] for r in ss)
        print(f'{name} n={len(ss)} {lang}: {b}->{a} ({100*(a/b-1) if b else 0:.2f}%) delta {b-a}')
