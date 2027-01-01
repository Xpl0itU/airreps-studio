#!/usr/bin/env python3
"""OZ-P30 guard-delta driver: evaluate pre-fix vs fixed
contained_entry_violations over JV4 Artefact A's in-span placed
set (116 records, JV4 audited spans from reloc3d/report-joint.json
span_adjustments; unadjusted records use census span), with the
oz-wt census/ledger and the stock segment. Delta = violations the
fixed guard reports whose victim is a ledger Rust candidate that
JV4 did NOT attempt (not in the 172-record in-span allowlist) —
exactly the PH Item-2 gap class."""
import importlib.util, json, sys
from pathlib import Path

OZ = Path.home() / "workspace/airreps/oz-wt/decomp"
JV4 = Path.home() / "workspace/airreps/jv4-wt/decomp/cwork/jv4"
SCR = Path.home() / "workspace/airreps/oz-p30-scratch"

sys.path.insert(0, str(Path.home() / "workspace/airreps/oz-wt/decomp/tools"))

def load_mod(name, path):
    spec = importlib.util.spec_from_file_location(name, path)
    m = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(m)
    return m

old = load_mod("bs_old", SCR / "build_segment_prefix.py")
new = load_mod("bs_new", OZ / "tools/build_segment.py")

census = {f["address"]: f for f in json.loads((OZ / "census-s865.json").read_text())["functions"]}
ledger = json.loads((OZ / "ledger.json").read_text())
stock = (JV4 / "segment/segment-stock.bin").read_bytes()
BASE = 0x081CA000

placed = json.loads((JV4 / "placed-a.json").read_text())
report = json.loads((JV4 / "reloc3d/report-joint.json").read_text())
adj = {int(r[0], 16): r[2] for r in report["span_adjustments_census_to_section"]}
entries = []
for r in placed["in_span"]:
    a = int(r["addr"], 16)
    entries.append({"addr": a, "span": census[a]["size"],
                    "audited_span": adj.get(a, census[a]["size"])})

allow = {int(x, 16) for x in json.loads(
    (Path.home() / "workspace/airreps/oz-p30-scratch/inspan-allowlist.json").read_text())}
rust_cands = {int(k, 16) for k, row in ledger.items()
              if ((row.get("c_conversion") or {}).get("source") or "").endswith(".rs")}

res = {}
for name, mod in (("prefix", old), ("fixed", new)):
    vios = mod.contained_entry_violations(entries, census, ledger, stock, BASE)
    res[name] = vios
    print(f"== {name}: {len(vios)} inadmissible (entry,victim) pairs over JV4 in-span 116")
    for v in vios:
        print(f"   owner {hex(v['addr'])} victim {hex(v['victim'])} "
              f"victim_rust={v['victim'] in rust_cands} victim_attempted_jv4={v['victim'] in allow} "
              f"sites={len(v['sites'])} outside={[hex(s) for s in v['outside']]}")

delta = [v for v in res["fixed"]
         if v["victim"] in rust_cands and v["victim"] not in allow
         and not any(o["addr"] == v["addr"] and o["victim"] == v["victim"] for o in res["prefix"])]
print(f"== DELTA (fixed-only, non-attempted Rust victims): {len(delta)} pairs")
for v in delta:
    print(f"   owner {hex(v['addr'])} -> victim {hex(v['victim'])}")
owners = sorted({v["addr"] for v in delta})
print("delta owners:", [hex(a) for a in owners])
json.dump({"prefix": res["prefix"], "fixed": res["fixed"],
           "delta": delta, "delta_owners": [hex(a) for a in owners]},
          open(SCR / "guard-delta.json", "w"), indent=1, default=str)
