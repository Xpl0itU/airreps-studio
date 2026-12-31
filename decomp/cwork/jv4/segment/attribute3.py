import json, subprocess, sys
from pathlib import Path
exec(open('decomp/cwork/jv4/segment/attribute_boot.py').read().split("second=units")[0])
second=units[75:]
e5=second[5*len(second)//8:6*len(second)//8]
e6=second[6*len(second)//8:7*len(second)//8]
print('e5',[(k,hex(a)) for k,a in e5]); print('e6',[(k,hex(a)) for k,a in e6])
res={}
for tag,g in [('e5',e5),('e6',e6)]:
    for kind,a in g:
        d=boot_of({(kind,a)}, f'attr-s-{a:08x}')
        res[hex(a)]={'kind':kind,'delta_after_single_revert':d,'contribution':91-d}
        print(hex(a),kind,'delta_after',d,'contrib',91-d, flush=True)
json.dump(res, open('decomp/cwork/jv4/segment/attribution-singles.json','w'), indent=1)
