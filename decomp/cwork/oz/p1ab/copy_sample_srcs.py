import json, shutil
from pathlib import Path
OZ=Path.home()/"workspace/airreps/oz-wt/decomp"; OS=Path.home()/"workspace/airreps/os-wt/decomp"
led=json.loads((OZ/"ledger.json").read_text()); copied=[]
for pay_name in ("adjudication-gi.json","adjudication-ge.json","adjudication-fz.json","adjudication-fx.json","adjudication-gc.json","adjudication-fq.json","adjudication-fr.json"):
    pay=json.loads((OZ/"cwork"/pay_name).read_text())
    for addr,e in pay.items():
        src=e.get("probe_source") or e.get("source")
        if src and addr in led and not (OZ/src).exists() and (OS/src).exists():
            (OZ/src).parent.mkdir(parents=True, exist_ok=True); shutil.copy2(OS/src, OZ/src); copied.append(src)
print("copied", len(set(copied)))
