#!/usr/bin/env python3
"""gj_band6 — Task GJ: stand up the band-6 population
mechanically from the ledger: every never-adjudicated
census row (no c_conversion entry) NOT in band 5's
128-511 B stratum — the >=512 B rows plus the sub-128 B
leftovers. Membership only; no adjudication.
Output: cwork/population-gj-band6.json.
"""
import json
from collections import Counter
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CW = DECOMP / "cwork"

led = json.loads((DECOMP / "ledger.json").read_text())
rows = []
for a_s, r in sorted(led.items()):
    if "c_conversion" in r:
        continue
    if 128 <= r["size"] < 512:
        continue  # band 5 (Task GJ)
    rows.append({"address": a_s, "symbol": f"fn_{int(a_s, 16):08x}",
                 "size": r["size"], "leaf": r.get("leaf", False),
                 "confidence": r.get("confidence"),
                 "caller_count": r.get("caller_count", 0),
                 "stratum": ">=512" if r["size"] >= 512 else "<128"})
out = {"programme": "Task GJ band-6 standup: never-adjudicated "
                    "rows outside band 5 (>=512 B + sub-128 B "
                    "leftovers)",
       "rule": "no c_conversion entry in ledger.json and size "
               "outside [128, 512)",
       "count": len(rows),
       "strata": dict(Counter(r["stratum"] for r in rows)),
       "functions": rows}
(CW / "population-gj-band6.json").write_text(json.dumps(out, indent=1))
print("band 6 population:", len(rows), out["strata"])
