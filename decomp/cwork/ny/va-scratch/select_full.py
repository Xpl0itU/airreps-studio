import json
rows=[]
for f in ['decomp/cwork/ny/va-scratch/p2a-rows.jsonl','decomp/cwork/ny/va-scratch/p2bcd-rows.jsonl']:
    for line in open(f):
        if line.strip(): rows.append(json.loads(line))
oc=json.load(open('decomp/cwork/ny/oc-overlap.json'))
ocset=set(oc['oc60'])|set(oc['pulled'])|{'0x082d4b00'}
comp=[r for r in rows if r['address'] not in ocset and isinstance(r['c_before'],int)]
fz=json.load(open('decomp/cwork/ny/va-scratch/fz-class.json'))
def cls(a):
    v=fz[a]; return 'FZ-both' if v['c_fz'] and v['rs_fz'] else 'FZ-C-only' if v['c_fz'] else 'FZ-RS-only' if v['rs_fz'] else 'noFZ'
topc={r['address'] for r in sorted(comp,key=lambda r:-(r['c_before']-r['c_after']))[:15]}
topr={r['address'] for r in sorted(comp,key=lambda r:-(r['rs_before']-r['rs_after']))[:15]}
extr=[]
for r in comp:
    for lang in ['c','rs']:
        b,a=r[f'{lang}_before'],r[f'{lang}_after']
        if b and (a/b<=0.5 or a/b>=2.0): extr.append((r['address'],lang,b,a,round(a/b,3),cls(r['address']),r[f'{lang}_recipe']))
print('extreme legs',len(extr))
import collections
print('extreme by class:',collections.Counter(e[5] for e in extr))
print('extreme noFZ legs:',[e for e in extr if e[5]=='noFZ'])
print('extreme FZ-RS-only:',[e for e in extr if e[5]=='FZ-RS-only'])
sel=['0x08237ea0','0x08239030','0x082d5528','0x082d5550','0x081cd8ec','0x081ce384','0x08288a30','0x081d26bc','0x082128a4','0x0823e438','0x0820c6c8','0x08346874','0x081ca9c8','0x081f0b4c','0x08236f38','0x08274d3c']
full=sorted(set(sel)|topc|topr)
print('full-check records:',len(full),full)
json.dump(full,open('decomp/cwork/ny/va-scratch/full-check.json','w'))
json.dump(extr,open('decomp/cwork/ny/va-scratch/extreme-legs.json','w'))
# panel overlap
for br in ['ny-panel-c','ny-panel-rs']:
    pass
