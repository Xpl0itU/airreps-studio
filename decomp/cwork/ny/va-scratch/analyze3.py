import json, collections
rows=[]
for f in ['decomp/cwork/ny/va-scratch/p2a-rows.jsonl','decomp/cwork/ny/va-scratch/p2bcd-rows.jsonl']:
    for line in open(f):
        if line.strip(): rows.append(json.loads(line))
oc=json.load(open('decomp/cwork/ny/oc-overlap.json'))
ocset=set(oc['oc60'])|set(oc['pulled'])|{'0x082d4b00'}
comp=[r for r in rows if r['address'] not in ocset and isinstance(r['c_before'],int)]
by={r['address']:r for r in comp}
# before figures cross-check vs snapshot5+nv
snap=json.load(open('decomp/cwork/ny/before-snapshot5.json')); nv=json.load(open('decomp/cwork/ny/before-nv.json'))
base={**snap,**nv}
mism=[(a,by[a]['c_before'],base[a]['c'],by[a]['rs_before'],base[a]['rs']) for a in by if a in base and (by[a]['c_before']!=base[a]['c'] or by[a]['rs_before']!=base[a]['rs'])]
print('before mismatches vs snapshot5/nv:',len(mism), mism[:5])
print('comp not in base:',[a for a in by if a not in base][:10])
# delta concentration
for lang in ['c','rs']:
    ds=sorted(((r[f'{lang}_before']-r[f'{lang}_after'],r['address']) for r in comp),reverse=True)
    tot=sum(d for d,_ in ds)
    for n in [15,30,50,100,200]:
        print(lang,'top',n,'share %.1f%%'%(100*sum(d for d,_ in ds[:n])/tot))
    print(lang,'records with delta>0:',sum(1 for d,_ in ds if d>0),'delta<0:',sum(1 for d,_ in ds if d<0),'=0:',sum(1 for d,_ in ds if d==0))
# cluster by rs_before magnitude
big=[r for r in comp if r['rs_before']>=100000]
print('rs_before>=100k records:',len(big),'their rs delta share %.1f%%'%(100*sum(r['rs_before']-r['rs_after'] for r in big)/sum(r['rs_before']-r['rs_after'] for r in comp)))
bigc=[r for r in comp if r['c_before']>=100000]
print('c_before>=100k records:',len(bigc),'their c delta share %.1f%%'%(100*sum(r['c_before']-r['c_after'] for r in bigc)/sum(r['c_before']-r['c_after'] for r in comp)))
print('both>=100k:',len([r for r in comp if r['c_before']>=100000 and r['rs_before']>=100000]))
# ratio distribution for big-rs
import statistics
print('big-rs ratio after/before: min %.3f med %.3f max %.3f'%(min(r['rs_after']/r['rs_before'] for r in big),statistics.median(r['rs_after']/r['rs_before'] for r in big),max(r['rs_after']/r['rs_before'] for r in big)))
print('big-rs recipes:',collections.Counter(r['rs_recipe'] for r in big))
small=[r for r in comp if r['rs_before']<100000]
print('small-rs totals: %d -> %d (%.2f%%)'%(sum(r['rs_before'] for r in small),sum(r['rs_after'] for r in small),100*(sum(r['rs_after'] for r in small)/sum(r['rs_before'] for r in small)-1)))
print('big-rs totals: %d -> %d (%.2f%%)'%(sum(r['rs_before'] for r in big),sum(r['rs_after'] for r in big),100*(sum(r['rs_after'] for r in big)/sum(r['rs_before'] for r in big)-1)))
bigc2=[r for r in comp if r['c_before']>=100000]; smallc=[r for r in comp if r['c_before']<100000]
print('big-c totals: %d -> %d (%.2f%%) n=%d'%(sum(r['c_before'] for r in bigc2),sum(r['c_after'] for r in bigc2),100*(sum(r['c_after'] for r in bigc2)/sum(r['c_before'] for r in bigc2)-1),len(bigc2)))
print('small-c totals: %d -> %d (%.2f%%) n=%d'%(sum(r['c_before'] for r in smallc),sum(r['c_after'] for r in smallc),100*(sum(r['c_after'] for r in smallc)/sum(r['c_before'] for r in smallc)-1),len(smallc)))
json.dump([r['address'] for r in big],open('decomp/cwork/ny/va-scratch/big-rs.json','w'))
json.dump([r['address'] for r in bigc2],open('decomp/cwork/ny/va-scratch/big-c.json','w'))
# sample big-rs rows
for a in ['0x082128a4','0x0823e438','0x081cd8ec','0x081ca9c8','0x08237ea0']:
    if a in by: print(a, by[a])
