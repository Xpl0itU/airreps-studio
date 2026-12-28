#!/usr/bin/env python3
"""GH minimal test of the probe_fn linked-build retry: the convicted
record 0x08222580 must now reach a semantic verdict via the linked
build; control records (already-promoted leaf records, with and
without ext_ calls) must return exactly their recorded tiers.

Usage: gh_test_fix.py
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

cls = json.loads((HERE.parent / "gh-classify.json").read_text())
ge = json.loads((HERE.parent / "adjudication-ge.json").read_text())
probe_a = json.loads((HERE.parent / "results-ge-probe-a-all.json")
                     .read_text())["functions"]

# controls: GE probe promotions (tier C-semantic) — one whose source
# declares ext_ calls, one whose source does not
controls = []
for a, r in sorted(probe_a.items()):
    if r.get("tier") != "C-semantic" or a in cls:
        continue
    src = (DECOMP / r["source"]).read_text()
    has_ext = "ext_" in src
    if has_ext and not any(c[1] for c in controls):
        controls.append((a, True))
    if not has_ext and not any(not c[1] for c in controls):
        controls.append((a, False))
    if len(controls) == 2:
        break

targets = [("0x08222580", None)] + [(a, ext) for a, ext in controls]
for addr_s, _ in targets:
    r = probe_a[addr_s]
    fn = {"address": addr_s, "symbol": r["symbol"], "size": r["size"],
          "leaf": True,
          "returns_value": cls.get(addr_s, {}).get("returns_value", True),
          "source": r["source"], "group": r.get("group")}
    res, _, _ = ae2.probe_fn(fn, 32)
    print(f"{addr_s}: tier={res['tier']} "
          f"recorded={r['tier']} build={res.get('semantic_build')}")
    print(f"   detail: {res.get('tier_detail', '')[:280]}")
