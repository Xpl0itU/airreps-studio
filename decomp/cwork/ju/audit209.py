#!/usr/bin/env python3
"""Task JU: exact mirror of build_segment.rust_port_entries'
compile+normalise+audit for every ledger Rust-sourced record.
Records audited .text.<entry> size and extra allocated sections
(the ground truth JC's census lacked: it never stripped exidx
and predates IR5/IV2 source edits)."""
import json, re, subprocess, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools"))
import pipeline as P
import build_segment as B

DECOMP = Path(__file__).resolve().parents[2]
OUT = Path(__file__).resolve().parent
work = OUT / "audit-obj"
work.mkdir(parents=True, exist_ok=True)
entries, placed, refused = B.rust_port_entries(work)
sizes = {}
objdump = str(P.TC_BIN / "arm-none-eabi-objdump")
for e in entries:
    for line in B.run([objdump, "-h", e["obj"]]).splitlines():
        p = line.split()
        if len(p) >= 3 and p[1] == e["section"]:
            sizes[e["addr"]] = int(p[2], 16)
rows = []
for e in entries:
    rows.append({"addr": hex(e["addr"]), "entry": e["entry"],
                 "source": e["file"], "census_span": e["census_span"],
                 "audited": sizes.get(e["addr"])})
for r in refused:
    rows.append({"addr": r["addr"], "refused_at_audit": r["reason"]})
json.dump(rows, open(OUT / "audit209.json", "w"), indent=1)
print(f"entries={len(entries)} audit-refused={len(refused)}")
