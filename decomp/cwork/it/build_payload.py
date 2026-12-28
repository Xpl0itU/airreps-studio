#!/usr/bin/env python3
"""Task IT adjudication payload builder.

Emits decomp/cwork/adjudication-it.json: one PROMOTE
restatement per pilot record, carrying the new (clean) source
path. Runs after staging (stage-moves.json must exist) and
requires every pilot gate row to be "done".
"""
import json
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
POOL = json.loads((HERE / "pilot-pool.json").read_text())
MOVES = json.loads((HERE / "stage-moves.json").read_text())

rows = {}
for ln in (HERE / "it-rows.jsonl").read_text().splitlines():
    if ln.strip():
        r = json.loads(ln)
        rows[r["address"]] = r

out = {}
for addr, row in sorted(POOL.items()):
    assert rows[addr]["status"] == "done", addr
    assert addr in MOVES, addr
    out[addr] = {
        "verdict": (
            "PROMOTE (restated) — Task IT clean-name migration: "
            f"entry symbol {row['symbol_base']} renamed to "
            f"{row['symbol_var']}; source file renamed; callee "
            "bindings migrated to registry clean names where "
            "present. Exact-hold re-gate through the registry "
            "route: baseline == variant on verdict, comparable, "
            "failures, block coverage and candidate .text "
            "bytes (decomp/cwork/it/it-rows.jsonl). Form "
            "unchanged."),
        "form": row["form"],
        "census_row": addr,
        "source": MOVES[addr]["to"],
        "by": "Task IT",
        "date": "2026-12-28",
        "proof": "decomp/cwork/it/it-rows.jsonl",
    }
(DECOMP / "cwork" / "adjudication-it.json").write_text(
    json.dumps(out, indent=1, sort_keys=True) + "\n")
print(f"payload entries: {len(out)}")
