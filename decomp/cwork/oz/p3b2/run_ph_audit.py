#!/usr/bin/env python3
"""PH audit_entries.audit() applied to the OZ P3-B2 v8 extended
segment (same verbatim PH module as B1's runner)."""
import importlib.util, json
from pathlib import Path

spec = importlib.util.spec_from_file_location(
    "ph_audit", "/home/hatch/workspace/airreps/ph-scratch/i2/audit_entries.py")
m = importlib.util.module_from_spec(spec)
spec.loader.exec_module(m)
P3 = Path("/home/hatch/workspace/airreps/oz-wt/decomp/cwork/oz/p3b2")
JV4 = Path("/home/hatch/workspace/airreps/ph-scratch/i2/jv4-clone/decomp/cwork/jv4")
OZ = Path("/home/hatch/workspace/airreps/oz-wt/decomp")
stock = (JV4 / "segment/segment-stock.bin").read_bytes()
seg = (P3 / "segment-v8-ext.bin").read_bytes()
census = {f["address"]: f for f in
          json.loads((OZ / "census-s865.json").read_text())["functions"]}
out = {}
m.audit("OZ-P3B2-v8-ext", seg, P3 / "placed-v8-ext.json",
        P3 / "report-v8-ext.json", stock, census, out)
o = out["OZ-P3B2-v8-ext"]
json.dump(o, open(P3 / "ph-audit-v8-ext.json", "w"), indent=1)
class1_raw = [a for a in o["affected"]
              if a.get("owner_class") == "source-rust"
              or a["class"] in ("inside-in-span-written-span",
                                 "inside-cave-write", "thunk-mismatch")]
print("AFFECTED total:", len(o["affected"]))
for a in o["affected"]:
    print("  ", json.dumps(a))
print("CLASS-1 raw row formula (P3-0 audit_postfix.py):",
      len(class1_raw))
print({k: o[k] for k in o if k not in ("affected", "rows")})
