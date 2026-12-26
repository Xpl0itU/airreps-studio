#!/usr/bin/env python3
"""gy_contain — Task GY containment analysis.

For every population-gy row, find its true parent extent:
  (a) the smallest promoted (in-C) census span containing it
      -> covered by an existing proof;
  else the smallest Ghidra true body containing it -> parent
      candidate (entry = body entry), with the recursion
      check: the candidate entry is itself tested for being
      a slice (inside a promoted span, inside another Ghidra
      body, or fragment-signatured);
  else no container -> recorded for the walk-up search.
Output: containment-gy.json.
"""
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
CW = HERE.parent
LED = json.loads((CW.parent / "ledger.json").read_text())
POP = json.loads((CW / "population-gy.json").read_text())["rows"]
BODIES = json.loads(Path(
    "/home/hatch/workspace/airreps/ghidra-pilot/"
    "gc-ghidra-bodies.json").read_text())


def form(r):
    return (r.get("c_conversion") or {}).get("form")


def main():
    promoted = []
    for a, r in LED.items():
        if form(r) in ("C-semantic", "C-byte"):
            lo = int(a, 16)
            promoted.append((lo, lo + r["size"], a))
    promoted.sort()
    bodies = []
    for b in BODIES:
        for lo, hi in b["ranges"]:
            bodies.append((lo, hi + 1, b["entry"]))
    bodies.sort(key=lambda t: t[1] - t[0])

    def smallest_container(spans, lo, hi, exclude_lo=None):
        best = None
        for slo, shi, key in spans:
            if slo <= lo and hi <= shi and slo != exclude_lo:
                if best is None or shi - slo < best[1] - best[0]:
                    best = (slo, shi, key)
        return best

    out = {}
    for a, v in POP.items():
        lo = int(a, 16)
        hi = lo + v["size"]
        pc = smallest_container(promoted, lo, hi, exclude_lo=lo)
        rec = {"size": v["size"], "source_set": v["source_set"]}
        if pc:
            rec["class"] = "a"
            rec["promoted_container"] = pc[2]
            rec["container_span"] = [pc[0], pc[1]]
            out[a] = rec
            continue
        gb = smallest_container(bodies, lo, hi)
        if gb:
            rec["class"] = "b-candidate"
            rec["ghidra_parent"] = hex(gb[2])
            rec["ghidra_span"] = [gb[0], gb[1]]
            # recursion checks on the parent entry itself
            plo, phi = gb[0], gb[1]
            ppc = smallest_container(promoted, plo, phi,
                                     exclude_lo=plo)
            rec["parent_in_promoted"] = ppc[2] if ppc else None
            nest = None
            for blo, bhi, bent in bodies:
                if bent != gb[2] and blo <= plo and phi <= bhi:
                    if nest is None or bhi - blo < nest[1] - nest[0]:
                        nest = (blo, bhi, bent)
            rec["parent_nested_in"] = hex(nest[2]) if nest else None
            prow = LED.get(hex(gb[2]))
            rec["parent_census_row"] = bool(prow)
            rec["parent_form"] = form(prow) if prow else None
            rec["parent_callers"] = prow.get("caller_count") \
                if prow else None
        else:
            rec["class"] = "c-candidate"
        out[a] = rec
    (CW / "containment-gy.json").write_text(json.dumps(
        {"task": "GY", "rows": out}, indent=1))
    from collections import Counter
    print(Counter(r["class"] for r in out.values()))
    parents = Counter(r.get("ghidra_parent") for r in out.values()
                      if r["class"] == "b-candidate")
    print("distinct ghidra parents:", len(parents))
    print("parent census forms:",
          Counter(r.get("parent_form") for r in out.values()
                  if r["class"] == "b-candidate"))
    print("parents nested in another body:",
          sum(1 for r in out.values()
              if r.get("parent_nested_in")))
    print("parents inside a promoted span:",
          sum(1 for r in out.values()
              if r.get("parent_in_promoted")))


if __name__ == "__main__":
    main()
