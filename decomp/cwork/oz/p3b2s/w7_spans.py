#!/usr/bin/env python3
"""W7 audit (b): build-true audited spans for the in-span set,
via build_segment.rust_port_entries (the build's own compile +
.text.<entry> section measurement). Output w7-spans.json:
{addr: {audited_span, census_span, oversize}}."""
import json, sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parents[2]
sys.path.insert(0, str(DECOMP / "tools"))
import build_segment as BS

audit2 = json.loads((HERE / "w7-audit2.json").read_text())
inspan = audit2["inspan_set"]
allow = {int(a, 16) for a in inspan}
work = HERE / "w7-spans-work"
(work / "obj").mkdir(parents=True, exist_ok=True)
entries, placed, refused = BS.rust_port_entries(work, allowlist=allow)
out = {}
for e in entries:
    a = hex(e["addr"])
    out[a] = {"audited_span": e["audited_span"],
              "census_span": e["census_span"],
              "oversize": e["audited_span"] > e["census_span"]}
ref = {r["addr"]: r["reason"] for r in refused
       if int(r["addr"], 16) in allow}
json.dump({"spans": out, "refused": ref},
          open(HERE / "w7-spans.json", "w"), indent=1)
over = {a: v for a, v in out.items() if v["oversize"]}
print("measured", len(out), "refused", len(ref))
print("oversize (audited > census):", json.dumps(over, indent=1))
for a, r in ref.items():
    print("REFUSED", a, r[:120])
