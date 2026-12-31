import json, subprocess, sys
from pathlib import Path
def norm(a): return int(a,16)
BASE=0x081ca000
stock=open('decomp/cwork/jv4/segment/segment-stock.bin','rb').read()
cen={f['address']:f['size'] for f in json.load(open('decomp/census-s865.json'))['functions']}
rescue={norm(x['entry']):x for x in json.load(open('decomp/tools/jv4/oa-rescue-44.json'))}
r=json.load(open('decomp/cwork/jv4/segment/report-recipe.json'))
units=[]
for x in r['rust_ports']['placed']:
    if 'not_placed' not in x: units.append(('in',norm(x['addr'])))
for x in r['oa_rescue']['placed']: units.append(('res',norm(x['addr'])))
units.sort(key=lambda u:u[1])
orig=open('decomp/cwork/jv4/segment/segment-recipe.bin','rb').read()
def boot_of(revert_set,name):
    seg=bytearray(orig)
    for kind,a in revert_set:
        if kind=='in':
            s=cen[a]; seg[a-BASE:a-BASE+s]=stock[a-BASE:a-BASE+s]
        else:
            cave=norm(rescue[a]['cave']); ln=rescue[a]['cave_len']
            seg[cave-BASE:cave-BASE+ln]=stock[cave-BASE:cave-BASE+ln]
            seg[a-BASE:a-BASE+4]=stock[a-BASE:a-BASE+4]
    Path(f'decomp/cwork/jv4/segment/segment-{name}.bin').write_bytes(seg)
    out=Path(f'decomp/cwork/jv4/segment/boot-{name}')
    subprocess.run([sys.executable,'decomp/cwork/jv4/nr/jv4_boot.py',f'decomp/cwork/jv4/segment/segment-{name}.bin',str(out)],capture_output=True,text=True)
    b=json.load(open(out/'boot.json'))
    return b['instructions']-24002595
second=units[75:]
print('second half units',len(second), hex(second[0][1]), hex(second[-1][1]))
results={}
groups=[second[i::4] for i in range(4)]  # interleaved quarters? use contiguous quarters instead
groups=[second[i*len(second)//4:(i+1)*len(second)//4] for i in range(4)]
for i,g in enumerate(groups):
    d=boot_of(set(g), f'attr-q{i}')
    results[f'q{i}']={'units':[(k,hex(a)) for k,a in g],'delta_after_revert':d,'contribution':91-d}
    print(f'q{i}', len(g), hex(g[0][1]), hex(g[-1][1]), 'delta_after', d, 'contrib', 91-d, flush=True)
json.dump(results, open('decomp/cwork/jv4/segment/attribution-quarters.json','w'), indent=1)
