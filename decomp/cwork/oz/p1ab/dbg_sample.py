import json, sys
from pathlib import Path
DECOMP = Path(sys.argv[1]); CWORK = DECOMP/"cwork"
led = json.loads((DECOMP/"ledger.json").read_text())
print("ledger entries", len(led))
for pay_name in ("adjudication-gi.json","adjudication-ge.json","adjudication-fz.json","adjudication-fx.json","adjudication-gc.json","adjudication-fq.json","adjudication-fr.json"):
    p = CWORK/pay_name; pay = json.loads(p.read_text())
    tot=len(pay); inled=sum(1 for a in pay if a in led); srcex=0; tiers={}
    for addr,e in pay.items():
        src=e.get("probe_source") or e.get("source")
        if src and addr in led and (DECOMP/src).exists(): srcex+=1
        tiers[e.get("probe_tier","")] = tiers.get(e.get("probe_tier",""),0)+1
    print(pay_name, "entries",tot,"in_ledger",inled,"src_exists",srcex,"tiers",tiers)
