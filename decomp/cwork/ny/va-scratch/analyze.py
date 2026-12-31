import json, csv, collections
rows=[]
for f in ['decomp/cwork/ny/va-scratch/p2a-rows.jsonl','decomp/cwork/ny/va-scratch/p2bcd-rows.jsonl']:
    for line in open(f):
        line=line.strip()
        if line: r=json.loads(line); r['_src']=f.split('/')[-1]; rows.append(r)
print('rows',len(rows))
oc=json.load(open('decomp/cwork/ny/oc-overlap.json'))
ocset={'0x082d4b00'}
for k,v in oc.items():
    if isinstance(v,list): ocset.update(v)
    print('oc key',k,len(v) if isinstance(v,list) else v)
print('oc total',len(ocset))
comp=[r for r in rows if r['address'] not in ocset and isinstance(r['c_before'],int)]
print('comparable',len(comp))
for lang in ['c','rs']:
    b=sum(r[f'{lang}_before'] for r in comp); a=sum(r[f'{lang}_after'] for r in comp)
    print(lang,'before',b,'after',a,'delta%',round(100*(a-b)/b,2))
# gates/lz anomalies in comparable
anom=[r for r in comp if r.get('c_gate') not in ('pass','keep') or r.get('rs_gate') not in ('pass','keep') or r.get('c_lz') not in ('IDENTICAL','n/a') or r.get('rs_lz') not in ('IDENTICAL','n/a')]
print('gate/lz anomalies comparable:',len(anom))
for r in anom[:20]: print(' ANOM',r['address'],r.get('c_gate'),r.get('c_lz'),r.get('rs_gate'),r.get('rs_lz'),r.get('notes'))
print('recipes C',collections.Counter(r['c_recipe'] for r in comp))
print('recipes RS',collections.Counter(r['rs_recipe'] for r in comp))
# extreme legs
legs=[]
for r in comp:
    for lang in ['c','rs']:
        b,a=r[f'{lang}_before'],r[f'{lang}_after']
        if b and (a/b<=0.5 or a/b>=2.0): legs.append((r['address'],lang,b,a,round(a/b,4)))
print('extreme legs',len(legs))
json.dump(legs,open('decomp/cwork/ny/va-scratch/extreme-legs.json','w'))
for lang in ['c','rs']:
    top=sorted(comp,key=lambda r:-abs(r[f'{lang}_after']-r[f'{lang}_before']))[:15]
    tot=sum(r[f'{lang}_before']-r[f'{lang}_after'] for r in comp)
    print(f'TOP15 {lang} (pool delta {tot}):')
    for r in top: print(' ',r['address'],r[f'{lang}_before'],'->',r[f'{lang}_after'],'d',r[f'{lang}_before']-r[f'{lang}_after'],r[f'{lang}_recipe'])
# sim-render membership from verify-before
vb={}
for row in csv.DictReader(open('decomp/cwork/ny/va-scratch/verify-before.csv')):
    vb[row['address']]=row
print('verify-before cols',list(next(iter(vb.values())).keys()) if vb else None)
sr=set(a for a,row in vb.items() if 'sim-render' in str(row.values()))
print('sim-render in vb:',len(sr))
src=[r for r in comp if r['address'] in sr]
print('sim-render comparable:',len(src))
for lang in ['c','rs']:
    b=sum(r[f'{lang}_before'] for r in src); a=sum(r[f'{lang}_after'] for r in src)
    tb=sum(r[f'{lang}_before'] for r in comp); ta=sum(r[f'{lang}_after'] for r in comp)
    print(f' sim {lang}: {b}->{a} share_of_delta {(b-a)/(tb-ta)*100:.1f}%')
json.dump(sorted(src and [r['address'] for r in src]),open('decomp/cwork/ny/va-scratch/sim-comp.json','w'))
