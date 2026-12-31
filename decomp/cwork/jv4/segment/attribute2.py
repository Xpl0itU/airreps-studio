import json, subprocess, sys
from pathlib import Path
exec(open('decomp/cwork/jv4/segment/attribute_boot.py').read().split("second=units")[0])
second=units[75:]
def run(revert_set,name):
    d=boot_of(set(revert_set),name); print(name,'delta_after',d, flush=True); return d
res={}
res['q2+q3']=run(second[37:], 'attr-q23')
# eighths of second half
for i in range(4,8):
    g=second[i*len(second)//8:(i+1)*len(second)//8]
    res[f'e{i}']={'units':[(k,hex(a)) for k,a in g],'delta_after':run(g,f'attr-e{i}')}
json.dump(res, open('decomp/cwork/jv4/segment/attribution-eighths.json','w'), indent=1)
