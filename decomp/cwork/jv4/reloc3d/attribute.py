import json, subprocess, sys
from pathlib import Path
def norm(a): return int(a,16)
BASE=0x081ca000
stock=open('decomp/cwork/jv4/segment/segment-stock.bin','rb').read()
cen={f['address']:f['size'] for f in json.load(open('decomp/census-s865.json'))['functions']}
rescue={norm(x['entry']):x for x in json.load(open('decomp/tools/jv4/oa-rescue-jv4.json'))}
r=json.load(open('decomp/cwork/jv4/reloc3d/report-joint.json'))
orig=open('decomp/cwork/jv4/reloc3d/segment-joint.bin','rb').read()
units=[]
for x in r['rust_ports']['placed']:
    if 'not_placed' not in x: units.append(('in',norm(x['addr'])))
for x in r['oa_rescue']['placed']: units.append(('res',norm(x['addr'])))
def boot_of(revert,name):
    seg=bytearray(orig)
    for kind,a in revert:
        if kind=='in': seg[a-BASE:a-BASE+cen[a]]=stock[a-BASE:a-BASE+cen[a]]
        else:
            x=rescue[a]; c=norm(x['cave'])
            seg[c-BASE:c-BASE+x['cave_len']]=stock[c-BASE:c-BASE+x['cave_len']]
            seg[a-BASE:a-BASE+4]=stock[a-BASE:a-BASE+4]
    p=Path(f'decomp/cwork/jv4/reloc3d/segment-{name}.bin'); p.write_bytes(seg)
    out=Path(f'decomp/cwork/jv4/reloc3d/boot-{name}')
    subprocess.run([sys.executable,'decomp/cwork/jv4/nr/jv4_boot.py',str(p),str(out)],capture_output=True,text=True)
    b=json.load(open(out/'boot.json')); return b['instructions']-24002595, b['pc']
res={}
res['revert_all']=boot_of(units,'revall')
trio=[('in',a) for a in (0x083439e0,0x083445d8,0x0834460e)]
res['revert_trio']=boot_of(trio,'revtrio')
new19=[('in',a) for a in (0x081cb184,0x08206cd0,0x082097c8,0x08217578,0x0823abf4,0x0828b2fc,0x0828ca60,0x08294d14,0x082abf16,0x082b2c50)]+[('res',a) for a in (0x081cf064,0x081e4fa0,0x0825b18a,0x0825e02c,0x082ac034,0x082b09b8,0x082cab84,0x082d4e24,0x0835be7c)]
res['revert_new19']=boot_of(new19,'revnew19')
res['revert_be94']=boot_of([('res',0x0828be94)],'revbe94')
res['joint']=boot_of([],'joint')
print(res)
json.dump({k:{'delta':v[0],'pc':v[1]} for k,v in res.items()}, open('decomp/cwork/jv4/reloc3d/attribution.json','w'), indent=1)
