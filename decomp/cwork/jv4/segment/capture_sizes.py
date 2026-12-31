import json, subprocess, sys, re
from pathlib import Path
def norm(a): return int(a,16)
work=Path('decomp/build/segment/865-custom/obj')
led=json.load(open('decomp/ledger.json'))
cen={f['address']:f['size'] for f in json.load(open('decomp/census-s865.json'))['functions']}
out={}
for key,row in led.items():
    cc=row.get('c_conversion') or {}
    rel=cc.get('source') or ''
    if not rel.endswith('.rs'): continue
    a=norm(key)
    obj=work/(re.sub(r'[^A-Za-z0-9]+','_',rel)+'.o')
    if not obj.exists(): continue
    nm=subprocess.run(['arm-none-eabi-nm',str(obj)],capture_output=True,text=True).stdout
    defined=[p[2] for p in (l.split() for l in nm.splitlines()) if len(p)==3 and p[1] in 'Tt']
    if len(defined)!=1: continue
    entry=defined[0]
    od=subprocess.run(['arm-none-eabi-objdump','-h',str(obj)],capture_output=True,text=True).stdout
    size=None
    for line in od.splitlines():
        p=line.split()
        if len(p)>=3 and p[1]==f'.text.{entry}': size=int(p[2],16)
    out[hex(a)]={'entry':entry,'audited_span':size,'census_span':cen.get(a),'obj':obj.name}
json.dump(out, open(sys.argv[1],'w'), indent=1)
print('captured',len(out))
