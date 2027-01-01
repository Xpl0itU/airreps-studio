#!/usr/bin/env python3
"""OZ P3-B2S step 3 assignment: the 190 layout>cave records
(B2R diagnosis) at fresh extended caves from 0x0837B3E8,
4-byte aligned, gain order (insn_gain_rs descending from
oz-worklist-measured.csv), cave_len = gate-validated recipe
layout (diagnosis build_layout == gate cand_blob_bytes,
proven equal by B2R for 190/190)."""
import csv, json
from pathlib import Path

OZ = Path(__file__).resolve().parents[1]
diag = json.loads((OZ / "p3b2r/diagnosis.json").read_text())
wl = {r["address"]: r for r in csv.DictReader(
    open(OZ / "oz-worklist-measured.csv"))}
rows = []
for x in diag["refused190"]:
    g = int(wl[x["addr"]]["insn_gain_rs"] or 0)
    gate_cand, gate_file = x["gate"][2], x["gate"][0]
    if x["addr"] == "0x0828f5bc":
        # B2R s1: the diagnosis gate entry is the stale p1j5
        # account (154); the final clearing gate is P3-INC-A
        # (p3inca/account.json, cand_blob_bytes 166 == build
        # layout 166).
        gate_cand, gate_file = 166, "p3inca/account.json"
    rows.append({"entry": x["addr"], "cave_len": x["build_layout"],
                 "gain": g, "gate_cand": gate_cand,
                 "gate_file": gate_file})
assert all(r["cave_len"] == r["gate_cand"] for r in rows)
rows.sort(key=lambda r: -r["gain"])
cur = 0x0837B3E8
out = []
for i, r in enumerate(rows):
    cur = (cur + 3) & ~3
    out.append({"entry": r["entry"], "cave": hex(cur),
                "cave_len": r["cave_len"], "order": i,
                "gain": r["gain"], "gate_file": r["gate_file"]})
    cur += r["cave_len"]
json.dump(out, open(Path(__file__).parent /
                    "recovery-assignment.json", "w"), indent=1)
print("records", len(out), "start 0x0837b3e8 end", hex(cur),
      "span", cur - 0x0837B3E8)
