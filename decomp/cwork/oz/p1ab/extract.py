import csv, json, pathlib
OZ=pathlib.Path.home()/"workspace/airreps/oz-wt/decomp"
rows=[r for r in csv.DictReader(open(OZ/"cwork/oz/oz-worklist-ranked.csv")) if r["block"] in ("1","2")]
led=json.load(open(OZ/"ledger.json"))
snap={}
import csv as c2
for r in c2.DictReader(open(OZ/"cwork/nb-benchmarks-snapshot6.csv")):
    snap[r.get("address") or r.get("addr") or list(r.values())[0]]=r
print("snap cols", list(next(iter(snap.values())).keys()) if snap else None)
out=[]
for r in rows:
    a=r["address"]
    L=led.get(a) or led.get(a.lower())
    s=snap.get(a) or snap.get(a.lower())
    out.append({"addr":a,"block":r["block"],"cave_pack":r["pack_fragment"],"fits_frag":r["fits_inseg_fragment"],"census_span":r["census_span_B"],"size_standing":r["size_standing_B"],"size_recipe":r["size_recipe_ny_B"],"rs_after": (s or {}).get("rs_after_insns"), "snap_row":s, "ledger":L})
    print(a, "block",r["block"],"cave",r["pack_fragment"],"span",r["census_span_B"],"ledger_found",bool(L),"snap_found",bool(s))
json.dump(out, open(OZ/"cwork/oz/p1ab/worklist10.json","w"), indent=1)
if out and out[0]["ledger"]: print("LEDGER SAMPLE", json.dumps(out[0]["ledger"],indent=1)[:2500])
if out and out[0]["snap_row"]: print("SNAP SAMPLE", json.dumps(out[0]["snap_row"],indent=1)[:1500])
