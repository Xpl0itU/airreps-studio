import sys, json
sys.path.insert(0, 'decomp/cwork/boot-ho')
sys.path.insert(0, '/home/hatch/.local/lib/python3.12/site-packages')
sys.path.insert(0, 'decomp/tools')
import ho
res = ho.probe_unit([0x080061d0, 0x080063ac, 0x08006424, 0x08006592],
                    0x08005e64, 0x080065f4, lo=0x08005e64)
for r in res["entries"]:
    cov = r.get("coverage") or {}
    print(r["entry"], r["verdict"], "|", r["detail"], "| cov",
          cov.get("covered"), "/", cov.get("total"))
json.dump(res, open('decomp/cwork/boot-hp/reprobe-fp.json', 'w'), indent=1)
