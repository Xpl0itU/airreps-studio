import json, collections
rows=[]
for f in ['decomp/cwork/ny/va-scratch/p2a-rows.jsonl','decomp/cwork/ny/va-scratch/p2bcd-rows.jsonl']:
    for line in open(f):
        if line.strip(): rows.append(json.loads(line))
oc=json.load(open('decomp/cwork/ny/oc-overlap.json'))
ocset=set(oc['oc60'])|set(oc['pulled'])|{'0x082d4b00'}
comp=[r for r in rows if r['address'] not in ocset and isinstance(r['c_before'],int)]
snap={}
for f in ['decomp/cwork/ny/before-snapshot5.json','decomp/cwork/ny/before-nv.json']:
    d=json.load(open(f))
    print(f, type(d), str(d)[:300])
