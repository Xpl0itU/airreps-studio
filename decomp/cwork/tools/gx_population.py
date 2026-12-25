#!/usr/bin/env python3
"""gx_population — Task GX population derivation.

Rule: every S865 census row whose current ledger form is
asm AND whose recorded stay reason is divergence-class:
the reason contains 'diverg' (any case), 'extended-FAIL'
or a leading FAIL class. Rows whose class prefix is
'unit' are excluded (they follow their unit head; heads
in the population carry them). Deduplicated by address
(the ledger is keyed by address, so this is automatic).

Writes population-gx.json in fp_probe population format.
"""
import json
import re
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CW = DECOMP / "cwork"

led = json.load(open(DECOMP / "ledger.json"))
rows = []
excluded_unit = []
for addr, r in sorted(led.items()):
    cc = r.get("c_conversion")
    if not (isinstance(cc, dict) and cc.get("form") == "asm"):
        continue
    reason = cc.get("reason") or ""
    if not re.search(r"diverg|extended-FAIL|std FAIL", reason, re.I):
        continue
    if reason.startswith("STAY asm: unit") or ": unit " in reason[:40]:
        excluded_unit.append(addr)
        continue
    rows.append({
        "address": addr,
        "size": r.get("size"),
        "symbol": r.get("name"),
        "leaf": r.get("leaf"),
        "census_row": True,
        "origin": cc.get("by"),
        "prior_reason": reason,
    })

out = {
    "task": "GX",
    "kind": "divergence-class asm stays",
    "rule": "ledger form == asm and reason matches /diverg|extended-FAIL|std FAIL/i, "
            "excluding unit-class rows (they follow their heads)",
    "count": len(rows),
    "excluded_unit_rows": len(excluded_unit),
    "functions": rows,
}
json.dump(out, open(CW / "population-gx.json", "w"), indent=1)
print("population:", len(rows), "excluded unit rows:", len(excluded_unit))
from collections import Counter
print(Counter(r["origin"] for r in rows))
