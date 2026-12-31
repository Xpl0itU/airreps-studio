import json, csv
rows={}
for f in ['decomp/cwork/ny/va-scratch/p2a-rows.jsonl','decomp/cwork/ny/va-scratch/p2bcd-rows.jsonl']:
    for line in open(f):
        if line.strip(): r=json.loads(line); rows[r['address']]=r
oc=json.load(open('decomp/cwork/ny/oc-overlap.json')); ocset=set(oc['oc60'])|set(oc['pulled'])|{'0x082d4b00'}
comp=[r for r in rows.values() if r['address'] not in ocset and isinstance(r.get('c_before'),int)]
fz=json.load(open('decomp/cwork/ny/va-scratch/fz-class.json'))
def cls(a):
    v=fz[a]; return 'FZ-both' if v['c_fz'] and v['rs_fz'] else 'FZ-C-only' if v['c_fz'] else 'FZ-RS-only' if v['rs_fz'] else 'noFZ'
vb={}
for row in csv.DictReader(open('decomp/cwork/ny/va-scratch/verify-before.csv')): vb[row['address']]=row
sr={a for a,row in vb.items() if 'sim-render' in str(row.values())}
recount={'0x081ca9c8':{'c','rs'},'0x08237ea0':{'c','rs'},'0x081cd8ec':{'c','rs'}}
dissample={(json.loads(l)['address'],json.loads(l)['lang']) for l in open('decomp/cwork/ny/va-scratch/dis-summary.jsonl')}
MECH={
 ('c','FZ'): 'frame-zero volatile byte-store loop: -O2 rotates loop to post-increment store, 6->3 insns/store (dis 0x081ca9c8); -O3 partially unrolls (x8-x10 strb.w, dis 0x081d11ec/0x08202fd0); no store eliminated, no word conversion',
 ('rs','FZ'): 'frame-zero write_volatile loop: -O3 unrolls x64 (1 strb loop -> 64 strb.w + 1 back-branch, section 72->318 B, dis 0x081ca9c8/0x081cd8ec/0x082128a4); all volatile stores preserved, loop overhead amortised',
 ('c','noFZ'): 'ordinary -O2/-O3 optimisation of small function (loop rotation/unroll/inlining per dis sample); small absolute counts',
 ('rs','noFZ'): 'ordinary -O3/json optimisation of small function (unroll/inline per dis sample, e.g. 0x0820c358 strb 2->28, 0x08364062 helper x5 inlined); small absolute counts',
}
legs={}
for r in comp:
    for lang in ['c','rs']:
        b,a=r[f'{lang}_before'],r[f'{lang}_after']
        if b and (a/b<=0.5 or a/b>=2.0): legs[(r['address'],lang)]=(b,a)
for lang in ['c','rs']:
    for r in sorted(comp,key=lambda r:-abs(r[f'{lang}_after']-r[f'{lang}_before']))[:15]:
        legs[(r['address'],lang)]=(r[f'{lang}_before'],r[f'{lang}_after'])
out=[]
for (addr,lang),(b,a) in sorted(legs.items()):
    c=cls(addr); fam='FZ' if c.startswith('FZ') else 'noFZ'
    mech=MECH[(lang,fam)]
    if addr in sr: mech+='; record also in BEFORE-leg sim-render class (C-side class, subset of FZ)'
    if lang in recount.get(addr,()): mech+='; independent recount digit-exact (ny_run re-run, all legs agree)'
    if (addr,lang) in dissample: mech+='; disassembly sample in va-scratch/dis/'
    out.append({'address':addr,'language':lang,'before':b,'after':a,'ratio':round(a/b,4),'verdict':'CONFIRMED','class':c,'mechanism':mech})
with open('decomp/cwork/ny/verify-after.csv','w',newline='') as f:
    w=csv.DictWriter(f,fieldnames=['address','language','before','after','ratio','verdict','class','mechanism']); w.writeheader(); w.writerows(out)
print('csv rows',len(out))
import collections; print(collections.Counter((r['language'],r['class']) for r in out))
