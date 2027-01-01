#!/usr/bin/env python3
"""PH audit_entries.audit() applied to the OZ-P30 post-fix owners-3 segment."""
import importlib.util, json
from pathlib import Path
spec = importlib.util.spec_from_file_location("ph_audit", "/home/hatch/workspace/airreps/oz-p30-scratch/audit_entries.py")
m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m)
SCR = Path("/home/hatch/workspace/airreps/oz-p30-scratch")
JV4 = Path("/home/hatch/workspace/airreps/jv4-wt/decomp/cwork/jv4")
OZ = Path("/home/hatch/workspace/airreps/oz-wt/decomp")
stock = (JV4 / "segment/segment-stock.bin").read_bytes()
seg = (SCR / "segment-owners3-postfix.bin").read_bytes()
census = {f["address"]: f for f in json.loads((OZ / "census-s865.json").read_text())["functions"]}
out = {}
m.audit("OZ-P30-postfix", seg, SCR / "placed-owners3-postfix.json",
        SCR / "report-owners3-postfix-adapted.json", stock, census, out)
o = out["OZ-P30-postfix"]
print(json.dumps(o, indent=1))
class1 = [a for a in o["affected"] if a.get("owner_class") == "source-rust"
          or a["class"] in ("inside-in-span-written-span", "inside-cave-write", "thunk-mismatch")]
print("AFFECTED total:", len(o["affected"]))
for a in o["affected"]: print("  ", json.dumps(a))
print("CLASS-1 (PH guard-gap class):", len(class1))
