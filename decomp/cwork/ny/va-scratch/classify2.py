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
cache={}
def get_src(rel):
    if rel in cache: return cache[rel]
    p=DECOMP/rel
    if p.exists(): t=p.read_text(errors='replace')
    else:
        c=subprocess.run(['git','log','--diff-filter=D','--format=%H','-1','--','decomp/'+rel],capture_output=True,text=True,cwd=WT).stdout.strip()
        if not c: t=None
        else:
            o=subprocess.run(['git','show',f'{c}^:decomp/{rel}'],capture_output=True,text=True,cwd=WT)
            t=o.stdout if o.returncode==0 else None
    cache[rel]=t; return t

def c_fz(t):
    if not t or '_frame' not in t or 'volatile' not in t: return None
    m=re.search(r'_frame\s*\+\s*(\d+)', t)
    if m and int(m.group(1))>=256: return int(m.group(1))
    m=re.search(r'\[\s*(\d{4,})\s*\]', t)
    if m and 'for' in t: return int(m.group(1))
    return None

def rs_fz(t):
    if not t or 'write_volatile' not in t: return None
    if not re.search(r'MaybeUninit|_frame|frame', t): return None
    m=re.search(r'0\.\.(\d+)', t)
    if m and int(m.group(1))>=256: return int(m.group(1))
    if '2048' in t or '1024' in t: return 2048 if 'full 2048' in t or '2048 bytes are zeroed' in t else 1024
    return None

out={}
for r in comp:
    a=r['address']; s=sel[a]
    out[a]={'c_fz':c_fz(get_src(s['c_source'])),'rs_fz':rs_fz(get_src(s['rs_source']))}
json.dump(out,open('decomp/cwork/ny/va-scratch/fz-class.json','w'),indent=0)
print('c_fz:',sum(1 for v in out.values() if v['c_fz']),'rs_fz:',sum(1 for v in out.values() if v['rs_fz']),'both:',sum(1 for v in out.values() if v['c_fz'] and v['rs_fz']))
tot={}
for name,sub in [('FZ-both',lambda v:v['c_fz'] and v['rs_fz']),('FZ-C-only',lambda v:v['c_fz'] and not v['rs_fz']),('FZ-RS-only',lambda v:v['rs_fz'] and not v['c_fz']),('noFZ',lambda v:not v['c_fz'] and not v['rs_fz'])]:
    ss=[r for r in comp if sub(out[r['address']])]
    line=f'{name} n={len(ss)}'
    for lang in ['c','rs']:
        b=sum(r[f'{lang}_before'] for r in ss); a=sum(r[f'{lang}_after'] for r in ss)
        line+=f' | {lang} {b}->{a} ({100*(a/b-1) if b else 0:.2f}%, d={b-a})'
    print(line); tot[name]=ss
# delta shares
for lang in ['c','rs']:
    td=sum(r[f'{lang}_before']-r[f'{lang}_after'] for r in comp)
    for name,ss in tot.items():
        d=sum(r[f'{lang}_before']-r[f'{lang}_after'] for r in ss)
        print(f'{lang} delta share {name}: {100*d/td:.1f}%')
