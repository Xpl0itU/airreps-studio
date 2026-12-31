import json
from pathlib import Path
OZ=Path.home()/"workspace/airreps/oz-wt/decomp"; OS=Path.home()/"workspace/airreps/os-wt/decomp"
led=json.loads((OZ/"ledger.json").read_text())
missing=[]
for pay_name in ("adjudication-gi.json","adjudication-ge.json","adjudication-fz.json","adjudication-fx.json","adjudication-gc.json","adjudication-fq.json","adjudication-fr.json"):
    pay=json.loads((OZ/"cwork"/pay_name).read_text())
    for addr,e in pay.items():
        src=e.get("probe_source") or e.get("source")
        if src and addr in led and not (OZ/src).exists() and (OS/src).exists(): missing.append(src)
missing=sorted(set(missing))
print("missing-but-in-os:", len(missing))
for m in missing[:40]: print(m)
