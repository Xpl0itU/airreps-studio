import sys, json
sys.path.insert(0, 'decomp/cwork/boot-ho')
sys.path.insert(0, '/home/hatch/.local/lib/python3.12/site-packages')
sys.path.insert(0, 'decomp/tools')
import ho
r = ho.probe_entry(0x080061d0, 0x08005e64, 0x080065f4,
                   'decomp/cwork/boot-ho/cand/boot_080061d0.c')
print(r["entry"], r["verdict"], "|", r["detail"])
cov = r.get("coverage") or {}
print("coverage:", cov.get("covered"), "/", cov.get("total"))
json.dump(r, open('decomp/cwork/boot-hp/reprobe-61d0.json', 'w'), indent=1)
