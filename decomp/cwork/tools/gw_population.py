#!/usr/bin/env python3
"""gw_population — Task GW: derive the M1 re-run pool
from Task GU's coverage-partial residue.

Selection rule (from GU's recorded output only —
gu-formed-raw-{0,1}.json + population-gu.json): a GU
coverage-partial record with a harvestable prior is
selected iff

  (a) its recorded joint draws used a callee-return
      location (an assignment key starting "ret" —
      'ret…' scalar returns or 'retobj…' object fields),
      AND its recorded joint diagnosis for some
      uncovered block is one of the two conflict shapes
      GI §5 convicted on M1's ground:
        - "joint predicates on one location have no
          common value" (the collapsed per-target
          location signature: two callsites' gates on
          one target are forced onto one location), or
        - "satisfied its derived predicates and passed,
          but the target block was not entered" (the
          not-entered class, whose named head is M1);
  OR
  (b) its recorded 'retobj' draws place the same
      callee target at two or more distinct callsites
      (the shared return-buffer shape).

Output: population-gw.json in the population-gu.json
shape (functions[] with prior), so gw_run.py (the
gu_run pattern) consumes it unchanged.
"""
import json
import re
from pathlib import Path

HERE = Path(__file__).resolve().parent
CW = HERE.parent


def main():
    raw = {}
    for f in ("gu-formed-raw-0.json", "gu-formed-raw-1.json"):
        raw.update(json.loads((CW / f).read_text()))
    pop_gu = {r["address"]: r for r in
              json.loads((CW / "population-gu.json")
                         .read_text())["functions"]}
    out = []
    why = {}
    for addr, e in sorted(raw.items()):
        if e.get("verdict") != "coverage-partial":
            continue
        if addr not in pop_gu:
            continue
        draws = set()
        rsites = {}
        for c in e.get("cases", []):
            for k in (c.get("assignments") or {}):
                if k.startswith("ret"):
                    draws.add(k)
                m = re.match(r"retobj([0-9a-fx]+)@([0-9a-fx]+)\+", k)
                if m:
                    rsites.setdefault(m.group(1), set()).add(
                        m.group(2))
        jd = e.get("joint_diag") or {}
        nc = any("no common value" in v for v in jd.values())
        ne = any("not entered" in v for v in jd.values())
        multi_r = any(len(s) >= 2 for s in rsites.values())
        reasons = []
        if draws and nc:
            reasons.append("callret draws + collapsed-location "
                           "no-common-value diagnosis")
        if draws and ne:
            reasons.append("callret draws + not-entered "
                           "diagnosis")
        if multi_r:
            reasons.append("same-target retobj draws at "
                           ">=2 callsites")
        if not reasons:
            continue
        rec = dict(pop_gu[addr])
        rec["gw_selection"] = reasons
        out.append(rec)
        why[addr] = reasons
    doc = {"task": "GW",
           "rule": "GU coverage-partial records with priors "
                   "whose recorded joint draws used a "
                   "callee-return location AND whose recorded "
                   "diagnosis carries a collapsed-location "
                   "(no-common-value) or not-entered note, or "
                   "whose retobj draws place one target at "
                   ">=2 callsites",
           "functions": out}
    (CW / "population-gw.json").write_text(
        json.dumps(doc, indent=1))
    print(f"selected {len(out)} of "
          f"{sum(1 for e in raw.values() if e.get('verdict') == 'coverage-partial')} "
          "GU coverage-partial records")
    from collections import Counter
    print(Counter(r for v in why.values() for r in v))


if __name__ == "__main__":
    main()
