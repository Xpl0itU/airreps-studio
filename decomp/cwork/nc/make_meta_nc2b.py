#!/usr/bin/env python3
"""Task NC2-B: build port-meta-nc2b.json + table-nc2b.json (merged)
from the six chunk tables, the port sources (unsafe-block count)
and the per-record LZ reports under nc/lz/."""
import json
import re
import sys
from pathlib import Path

NC = Path("decomp/cwork/nc")
FULL = {"0x0828bc5c", "0x0828bc80", "0x0828e358"}

rows = []
for i in range(1, 7):
    t = json.load(open(NC / f"table-nc2b-c{i}.json"))
    rows.extend(t["rows"])
assert len(rows) == 35, len(rows)
json.dump({"tool": "ir_run (via gate_pairs)", "rows": rows},
          open(NC / "table-nc2b.json", "w"), indent=1)

meta = {}
for r in rows:
    if r["decision"] != "keep":
        continue
    src = Path("decomp/src/rust/%s.rs" % r["rs_symbol"])
    text = src.read_text()
    lz = "not-run"
    p = NC / "lz" / ("lz-%s.json" % r["address"][2:])
    if p.exists():
        d = json.load(open(p))
        rec = d["results"][0]
        corp = rec["corpora"]
        astr = "a:%d" % corp["a"]["comparable"] if "comparable" in corp.get("a", {}) else "a:untestable"
        bstr = "b:%d" % corp["b"]["comparable"] if "comparable" in corp.get("b", {}) else "b:untestable"
        cstr = corp.get("c", {}).get("status", "c:?")
        lz = "%s [%s %s c:%s]" % (rec["verdict"], astr, bstr, cstr)
        if rec["verdict"] == "DIVERGENT":
            lz += " " + json.dumps(rec.get("divergent_cases", rec.get("cases", "")))[:400]
    meta[r["address"]] = {
        "file": src.name,
        "symbol": r["rs_symbol"],
        "understanding": "full" if r["address"] in FULL else "partial",
        "unsafe_blocks": len(re.findall(r"unsafe\s*\{", text)),
        "c_text": r["baseline"]["cand_text_bytes"],
        "rust_text": r["variant"]["cand_text_bytes"],
        "comparable": r["variant"]["comparable"],
        "blocks": "%d/%d" % (r["variant"]["blocks_covered"], r["variant"]["blocks_total"]),
        "lz": lz,
    }
json.dump(meta, open(NC / "port-meta-nc2b.json", "w"), indent=1, sort_keys=True)
print("meta rows:", len(meta))
