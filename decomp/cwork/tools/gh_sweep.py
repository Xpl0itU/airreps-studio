#!/usr/bin/env python3
"""GH regression sweep: re-run the fixed probe_fn over a sample of
already-promoted records that share the convicted shape's
preconditions (leaf candidates whose sources declare ext_ calls —
the records whose section bytes carry placeholders), drawn from the
GE probe winners and the FQ grand winners. Every sampled record's
tier must come back exactly as recorded; the GH retry fires only on
INCONCLUSIVE-nonreturn verdicts, so a promoted record's path cannot
change — the sweep proves that on real records, and reports any
exception instead of re-judging it.

Usage: gh_sweep.py
"""
import importlib.util
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))


def _load(name, fname):
    spec = importlib.util.spec_from_file_location(name, HERE / fname)
    m = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(m)
    return m


ae2 = _load("ae2_probe", "ae2_probe.py")

OUT = HERE.parent / "gh-sweep.json"
sample = []

for fname in ("results-ge-probe-a-all.json",
              "results-ge-probe-b-all.json",
              "results-fq-grand.json"):
    p = HERE.parent / fname
    if not p.exists():
        continue
    fns = json.loads(p.read_text())["functions"]
    winners = []
    for a, r in sorted(fns.items()):
        if r.get("tier") not in ("C-semantic", "C-byte"):
            continue
        src = DECOMP / r["source"]
        if not src.exists() or "ext_" not in src.read_text():
            continue
        winners.append((a, r))
    step = max(1, len(winners) // 15)
    for a, r in winners[::step][:15]:
        sample.append((fname, a, r))

print(f"sweep sample: {len(sample)} promoted records with ext_ calls")
results = {}
bad = 0
for fname, a, r in sample:
    fn = {"address": a, "symbol": r["symbol"], "size": r["size"],
          "leaf": True, "returns_value": r.get("returns_value", True),
          "source": r["source"], "group": r.get("group")}
    res, _, _ = ae2.probe_fn(fn, 32)
    same = res["tier"] == r["tier"]
    if not same:
        bad += 1
    results[a] = {"from": fname, "recorded": r["tier"],
                  "rerun": res["tier"], "same": same,
                  "detail": res.get("tier_detail", "")[:200]}
    print(f"{a}: recorded={r['tier']} rerun={res['tier']} "
          f"{'OK' if same else 'CHANGED'}", flush=True)
OUT.write_text(json.dumps(
    {"sample": len(results), "changed": bad, "results": results},
    indent=1))
print(f"sweep: {len(results)} records, {bad} changed -> {OUT}")
