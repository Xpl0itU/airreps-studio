#!/usr/bin/env python3
"""Task NY integration: build nb-benchmarks-snapshot6.csv + set aggregates
from Phase-2 shard rows (p2{a,b,c,d}-rows.jsonl), landed before figures
(before-snapshot5.json / before-nv.json) and verify-before.csv marks.

Row contract (per shard): address, orig_insns|unmeasured, c_before, c_after,
c_recipe, c_gate, c_lz, rs_before, rs_after, rs_recipe, rs_gate, rs_lz, notes.
Before figures are cross-checked against the landed packs; a mismatch is a
hard error (printed, counted) — never silently overwritten.
"""
import csv, json, sys
from pathlib import Path

NY = Path(__file__).resolve().parent.parent / "ny"
CLK = 208_000_000  # MZ basis: 208 MHz, CPI 1.0, seconds = insns/CLK (lower bound)

def secs(n):
    return n / CLK if isinstance(n, (int, float)) else None

def load_before():
    before = {}
    for name in ("before-snapshot5.json", "before-nv.json"):
        p = NY / name
        if p.exists():
            data = json.loads(p.read_text())
            if isinstance(data, dict):
                for addr, row in data.items():
                    row = dict(row); row.setdefault("address", addr)
                    before[addr] = row
            else:
                for row in data:
                    before[row["address"]] = row
    return before

def load_verify():
    marks = {}
    p = NY / "verify-before.csv"
    if p.exists():
        for row in csv.DictReader(p.open()):
            marks[row["address"]] = row
    return marks

def main(shard_files, out_csv):
    before = load_before()
    verify = load_verify()
    rows, mismatches = [], []
    seen = set()
    for f in shard_files:
        for line in Path(f).read_text().splitlines():
            if not line.strip():
                continue
            r = json.loads(line)
            a = r["address"]
            if a in seen:
                mismatches.append(f"duplicate row {a}")
                continue
            seen.add(a)
            b = before.get(a)
            if b:
                for key, bkey in (("c_before", "c_insns"), ("rs_before", "rs_insns")):
                    if r.get(key) is not None and b.get(bkey) is not None and r[key] != b[bkey]:
                        mismatches.append(f"{a} {key}: shard {r[key]} != landed {b[bkey]}")
            v = verify.get(a, {})
            r["verify_class"] = v.get("class", "")
            r["verify_verdict"] = v.get("verdict", "")
            rows.append(r)
    rows.sort(key=lambda r: r["address"])
    cols = ["address", "orig_insns", "c_before_insns", "c_after_insns", "c_recipe",
            "c_regate", "c_lz", "rs_before_insns", "rs_after_insns", "rs_recipe",
            "rs_regate", "rs_lz", "verify_verdict", "verify_class", "notes"]
    with open(out_csv, "w", newline="") as fh:
        w = csv.DictWriter(fh, fieldnames=cols)
        w.writeheader()
        for r in rows:
            w.writerow({
                "address": r["address"],
                "orig_insns": r.get("orig_insns", "unmeasured"),
                "c_before_insns": r.get("c_before", ""),
                "c_after_insns": r.get("c_after", ""),
                "c_recipe": r.get("c_recipe", ""),
                "c_regate": r.get("c_gate", ""),
                "c_lz": r.get("c_lz", ""),
                "rs_before_insns": r.get("rs_before", ""),
                "rs_after_insns": r.get("rs_after", ""),
                "rs_recipe": r.get("rs_recipe", ""),
                "rs_regate": r.get("rs_gate", ""),
                "rs_lz": r.get("rs_lz", ""),
                "verify_verdict": r.get("verify_verdict", ""),
                "verify_class": r.get("verify_class", ""),
                "notes": r.get("notes", ""),
            })
    def tot(key):
        return sum(r[key] for r in rows if isinstance(r.get(key), (int, float)))
    agg = {k: tot(k) for k in ("orig_insns", "c_before", "c_after", "rs_before", "rs_after")}
    print(json.dumps({"rows": len(rows), "mismatches": mismatches, "totals_insns": agg,
                      "totals_secs": {k: secs(v) for k, v in agg.items()}}, indent=1))
    return 1 if mismatches else 0

if __name__ == "__main__":
    sys.exit(main(sys.argv[1:-1], sys.argv[-1]))
