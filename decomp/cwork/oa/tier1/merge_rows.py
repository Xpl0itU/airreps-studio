#!/usr/bin/env python3
"""Assemble verdicts.json from row-<tag>.json files, in
tier1-manifest order. Fails loudly if any record is
missing."""
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
man = json.loads((HERE / "tier1-manifest.json").read_text())
rows = []
missing = []
for rec in man:
    p = HERE / f"row-{rec['entry'][2:]}.json"
    if not p.exists():
        missing.append(rec["entry"])
        continue
    rows.append(json.loads(p.read_text()))
if missing:
    print("MISSING", missing)
    sys.exit(1)
(HERE / "verdicts.json").write_text(json.dumps(rows, indent=1))
n = sum(1 for r in rows if r["rescued"])
print(f"verdicts.json: {n}/{len(rows)} rescued")
print("gate comparable total (rescued):",
      sum(r["gate"]["comparable"] for r in rows if r["rescued"]))
print("gate failures total:",
      sum(r["gate"].get("failures", 0) for r in rows))
print("fndiff comparable total (rescued):",
      sum(r["fndiff"]["comparable_total"] or 0
          for r in rows if r["rescued"]))
for r in rows:
    if not r["rescued"]:
        print("OUT", r["entry"], "hold", r.get("gate_exact_hold"),
              "fndiff", r.get("fndiff_verdict"),
              "gate", {k: r["gate"].get(k) for k in
                       ("comparable", "failures", "verdict",
                        "blocks_covered", "blocks_total")},
              "baseline", r["baseline"])
