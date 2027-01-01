import json,sys
sys.path.insert(0,'cwork/oz/p1j5')
import importlib.util
spec=importlib.util.spec_from_file_location('rg','cwork/oz/p1j5/run_gates.py'); rg=importlib.util.module_from_spec(spec); spec.loader.exec_module(rg)
from pathlib import Path
targets=["0x082d0d90","0x082609b8","0x0828f5bc","0x08249c34","0x081d4768","0x0835e2b0","0x08238dbc","0x082d5f30","0x082de568"]
for a in targets:
    base,cfg=rg.baseline(a); env,build=rg.recipe_env(a)
    src=rg.led[a]["c_conversion"]["source"]; sym=Path(src).stem
    span=None
    for r in rg.rows:
        if r["address"]==a: span=int(r["census_span_B"])
    rc,secs,to=rg.run([rg.PY,"cwork/tools/oa_gate_driver.py",a,str(span),src,cfg,sym,a],env,rg.OUT/f"diag-gate-{a[2:]}.log")
    gate=None
    try: gate=json.loads(Path(rg.OUT/f"diag-gate-{a[2:]}.log").read_text().strip().splitlines()[-1])
    except Exception as ex: print(a,'ERR',ex)
    print(a,'stock gate:',gate,flush=True)
    json.dump({"addr":a,"stock_gate":gate,"secs":secs,"timeout":to},open(rg.OUT/f"diag-{a[2:]}.json","w"),indent=1)
# fn_diff at stock for the DIVERGENT one
a="0x082609b8"; base,cfg=rg.baseline(a); env,build=rg.recipe_env(a)
rc,secs,to=rg.run([rg.PY,"cwork/tools/oa_fn_diff.py",a,a,"--corpora","a,b,c","--out",str(rg.OUT/"diag-fndiff-082609b8.json")],env,rg.OUT/"diag-fndiff-082609b8.log")
rep=json.load(open(rg.OUT/"diag-fndiff-082609b8.json"))["results"][0]
jf=sum((rep["corpora"].get(k) or {}).get("joint_fail",0) for k in ("a","b"))
print(a,'stock fndiff:',rep["verdict"],'joint',jf,flush=True)
