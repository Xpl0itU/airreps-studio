import json
def norm(a): return int(a,16)
BASE=0x081ca000
A=open('decomp/cwork/jv4/segment/segment-recipe.bin','rb').read()
B=open('decomp/cwork/jv4/segment/segment-standing.bin','rb').read()
assert len(A)==len(B)
ranges=[]; i=0
while i<len(A):
    if A[i]!=B[i]:
        j=i
        while j<len(A) and A[j]!=B[j]: j+=1
        ranges.append((i,j)); i=j
    else: i+=1
print('diff ranges',len(ranges),'bytes',sum(j-i for i,j in ranges))
cen={f['address']:f['size'] for f in json.load(open('decomp/census-s865.json'))['functions']}
sizes_r=json.load(open('decomp/cwork/jv4/segment/sizes-recipe3b.json'))
sizes_s=json.load(open('decomp/cwork/jv4/segment/sizes-standing.json'))
def spans(report, sizes):
    r=json.load(open(report)); out=[]
    for x in r['rust_ports']['placed']:
        if 'not_placed' in x: continue
        a=norm(x['addr']); sz=sizes.get(hex(a)) or sizes.get(f'{a:#010x}')
        aud=sz['audited_span'] if sz else cen[a]
        out.append((a-BASE, a-BASE+aud, f"placed {hex(a)}"))
    for x in r['oa_rescue']['placed']:
        cave=norm(x['cave']); out.append((cave-BASE, cave-BASE+x['cave_span'], f"rescue cave {hex(cave)} for {x['addr']}"))
        a=norm(x['addr']); out.append((a-BASE, a-BASE+4, f"rescue thunk {x['addr']}"))
    return out
sp=spans('decomp/cwork/jv4/segment/report-recipe.json', sizes_r)+spans('decomp/cwork/jv4/segment/report-standing.json', sizes_s)
unclassified=[]
for (i,j) in ranges:
    hits=[name for (s,e,name) in sp if s<j and i<e]
    if not hits: unclassified.append((hex(BASE+i),hex(BASE+j),j-i))
print('unclassified ranges',len(unclassified), unclassified[:20])
json.dump({'ranges':len(ranges),'bytes':sum(j-i for i,j in ranges),'unclassified':unclassified}, open('decomp/cwork/jv4/segment/diff-recipe-vs-standing.json','w'), indent=1)
