#!/usr/bin/env python3
"""gi_outcomes — Task GI per-ceiling outcome table:
join the classifier's per-block diagnosis
(gi-diag-merged.json) with the GI run's before/after
uncovered sets (population-gi.json vs
gi-formed-raw-*.json) and print, per diagnosis
category, how many blocks the extended vocabulary
covered and how many remain. Also the verdict counts
and the surviving joint_diag reason census (the stay
classification). Read-only; prints JSON.
"""
import glob
import json
import re
from collections import Counter
from pathlib import Path

HERE = Path(__file__).resolve().parent
CW = HERE.parent


def load(p, default=None):
    p = Path(p)
    return json.loads(p.read_text()) if p.exists() else default


def category(reason):
    r = reason or ""
    if r.startswith("no path of <="):
        return "no path <= 6 edges (depth)"
    if "not entered" in r:
        return "satisfied but not entered"
    if "does not complete" in r or "not completable" in r:
        return "not completable (drawn)"
    if "fixed values" in r:
        return "fixed values"
    if "already drawn" in r:
        return "already drawn"
    if "no common value" in r:
        return "joint predicates: no common value"
    if "conflict on one location" in r:
        return "path constraints conflict"
    if "budget exhausted" in r or "no joint case drawn" in r:
        return "budget / no case drawn"
    m = re.match(r"gate value provenance not steerable "
                 r"\((.+)\)", r)
    if m:
        return f"provenance: {m.group(1)}"
    m = re.match(r"gate on a (.+?) (beyond|the solver)", r)
    if m:
        return f"gate: {m.group(1)}"
    if "no flag-setting site" in r:
        return "no governing site"
    if "no compare site" in r:
        return "no compare site (cbz)"
    if "dispatch-index" in r:
        return "no dispatch-index site (tbb)"
    return r[:60]


def main():
    pop = {r["address"]: r for r in
           load(CW / "population-gi.json")["functions"]}
    diag = load(CW / "gi-diag-merged.json")
    formed = {}
    for f in sorted(glob.glob(str(CW / "gi-formed-raw-*.json"))):
        formed.update(load(f, {}))
    verdicts = Counter()
    ceil = {}
    stay = Counter()
    stay_records = Counter()
    for addr, rec in pop.items():
        run = formed.get(addr)
        if run is None:
            verdicts["not run"] += 1
            continue
        verdicts[run["verdict"]] += 1
        before = set(rec["blocks_uncovered"])
        after = set(run.get("blocks_uncovered") or [])
        d = diag.get(addr, {})
        for b in before:
            cat = category(d.get(b, ""))
            c = ceil.setdefault(cat, {"before": 0,
                                      "covered": 0,
                                      "remain": 0})
            c["before"] += 1
            if b in after:
                c["remain"] += 1
            else:
                c["covered"] += 1
        if run["verdict"] == "coverage-partial":
            rec_cats = set()
            for b, r in (run.get("joint_diag") or {}).items():
                stay[category(r)] += 1
                rec_cats.add(category(r))
            for c in rec_cats:
                stay_records[c] += 1
    print(json.dumps({
        "verdicts": dict(verdicts),
        "ceilings": dict(sorted(
            ceil.items(), key=lambda kv: -kv[1]["before"])),
        "stay_reasons_blocks": dict(stay.most_common()),
        "stay_reasons_records": dict(stay_records.most_common()),
    }, indent=1))


if __name__ == "__main__":
    main()
