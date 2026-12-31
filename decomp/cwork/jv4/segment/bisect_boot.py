import json, subprocess, sys
from pathlib import Path
def norm(a): return int(a,16)
BASE=0x081ca000
stock=open('decomp/cwork/jv4/segment/segment-stock.bin','rb').read()
cen={f['address']:f['size'] for f in json.load(open('decomp/census-s865.json'))['functions']}
rescue={norm(x['entry']):x for x in json.load(open('decomp/tools/jv4/oa-rescue-44.json'))}
r=json.load(open('decomp/cwork/jv4/segment/report-recipe.json'))
units=[]  # (kind, addr)
for x in r['rust_ports']['placed']:
    if 'not_placed' not in x: units.append(('in',norm(x['addr'])))
for x in r['oa_rescue']['placed']: units.append(('res',norm(x['addr'])))
units.sort(key=lambda u:u[1])
orig=open('decomp/cwork/jv4/segment/segment-recipe.bin','rb').read()
def make(revert_set, name):
    seg=bytearray(orig)
    for kind,a in revert_set:
        if kind=='in':
            s=cen[a]; seg[a-BASE:a-BASE+s]=stock[a-BASE:a-BASE+s]
        else:
            cave=norm(rescue[a]['cave']); ln=rescue[a]['cave_len']
            seg[cave-BASE:cave-BASE+ln]=stock[cave-BASE:cave-BASE+ln]
            seg[a-BASE:a-BASE+4]=stock[a-BASE:a-BASE+4]
    p=Path(f'decomp/cwork/jv4/segment/segment-{name}.bin'); p.write_bytes(seg); return p
def boot(name):
    out=Path(f'decomp/cwork/jv4/segment/boot-{name}')
    subprocess.run([sys.executable,'decomp/cwork/jv4/nr/jv4_boot.py',f'decomp/cwork/jv4/segment/segment-{name}.bin',str(out)],capture_output=True,text=True)
    b=json.load(open(out/'boot.json'))
    return b['instructions'], b['pc'], b['faultEvents'][0]['cycle'] if b['faultEvents'] else None
STOCK=(24002595,'0x4000920',6938006)
# bisect: maintain set S of units still placed; revert complement? Simpler: find culprits by reverting halves of currently-placed set.
placed=units[:]
log=[]
step=0
while True:
    step+=1
    if len(placed)<=1: break
    half=placed[:len(placed)//2]
    name=f'bis{step}'
    make(set(half), name)  # revert first half, keep second half placed
    res=boot(name); log.append((step,'revert-first-half',len(half),res))
    print(step,'keep',len(placed)-len(half),'revert',len(half),res, flush=True)
    if res==STOCK:
        placed=placed[len(placed)//2:]  # culprits in kept half
    else:
        # delta persists with first half reverted -> culprit(s) may be in both; check revert second half
        name2=f'bis{step}b'
        make(set(placed[len(placed)//2:]), name2)
        res2=boot(name2); log.append((step,'revert-second-half',len(placed)-len(half),res2))
        print(step,'b revert-second',res2, flush=True)
        if res2==STOCK:
            placed=half
        else:
            print('BOTH halves contribute or interaction; placed halves both retain delta when other reverted')
            # narrow: keep both results; split problem: culprits in both halves -> recurse separately not supported; break with halves info
            json.dump({'placed':[(k,hex(a)) for k,a in placed],'log':log}, open('decomp/cwork/jv4/segment/bisect-log.json','w'), indent=1)
            sys.exit(2)
print('culprit candidates', [(k,hex(a)) for k,a in placed])
json.dump({'placed':[(k,hex(a)) for k,a in placed],'log':log}, open('decomp/cwork/jv4/segment/bisect-log.json','w'), indent=1)
