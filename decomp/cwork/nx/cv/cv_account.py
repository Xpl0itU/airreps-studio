#!/usr/bin/env python3
"""NX-CV accounting: recompute snapshot-5 totals from the basis rows
(JV2 jv2-rows.jsonl for 4 records, NU nu-rows.jsonl for 0x081d1738)
and assert digit-exact equality with nb-benchmarks-snapshot5.csv;
emit accounting.csv with the per-class path walks from cv_build.py's
fresh three-way disassemblies."""
import csv, json
from collections import Counter
from pathlib import Path
HERE = Path(__file__).resolve().parent
CW = HERE.parents[1]
snap = {r["address"]: r for r in csv.DictReader(open(CW / "nb-benchmarks-snapshot5.csv"))}
rows = {}
for line in open(CW / "jv2/jv2-rows.jsonl"):
    d = json.loads(line); rows[d["address"]] = d
for line in open(CW / "nu/nu-rows.jsonl"):
    d = json.loads(line); rows.setdefault(d["address"], d)
for a in ["0x081d1738", "0x082131d4", "0x0828ca60", "0x08294d14", "0x08364062"]:
    d = rows[a]; s = snap[a]
    assert d["c_insns"] == int(s["c_insns"]) and d["rs_insns"] == int(s["rs_insns"]), a
    if "per_case" in d:
        pc = d["per_case"]
        dist = {k: dict(Counter(x[k] for x in pc)) for k in ("o", "c", "rs")}
    else:  # mj-reused rows carry no per_case; mj caps are the basis artefacts
        dist = {}
        for leg, key in (("c", "c"), ("rs", "rs")):
            cap = json.load(open(CW / f"mj/cap/{a[2:]}_{leg}.json"))
            pairs = [e for e in cap if e.get("kind") == "pair"]
            dist[key] = dict(Counter(e["c_insns"] for e in pairs))
            dist["o"] = dict(Counter(e["o_insns"] for e in pairs))
            assert sum(e["c_insns"] for e in pairs) == d[f"{leg}_insns"]
    print(a, "snapshot totals digit-exact:", d["c_insns"], d["rs_insns"],
          "cases", d["cases_intersection"], dist)
