#!/usr/bin/env python3
"""gy_assign — Task GY: final parent assignment.

Cleans the gy_parents covering result with explicit rules:
  * parent span must cover the fragment, be >= the
    fragment's size and <= 16384 (larger reachable sets are
    gen_band over-approximations, not established bodies);
  * a self-parent counts only when its closed span strictly
    exceeds the row's census span (a grown self-extent);
  * Ghidra-entry heads get one extra ladder rung at their
    Ghidra body span before being declared non-closing;
  * units headed inside the dissolved data region are
    recorded but never adjudicated (maintainer's ruling) —
    their members fall to class (c) with that evidence.
Output: assign-gy.json {rows, units_to_adjudicate}.
Run with the decomp-tools venv python.
"""
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))

from gc_extent import try_func  # noqa: E402

CW = DECOMP / "cwork"
REGION = (0x08313424, 0x083394e0)
MAXSPAN = 16384


def hx(a):
    return f"0x{a:08x}"


def main():
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, \
        CS_MODE_MCLASS
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    led = json.loads((DECOMP / "ledger.json").read_text())
    pop = json.loads((CW / "population-gy.json").read_text())["rows"]
    cont = json.loads((CW / "containment-gy.json").read_text())["rows"]
    par = json.loads((CW / "parents-gy.json").read_text())
    prows, punits = par["rows"], par["units"]
    gh = json.loads(Path("/home/hatch/workspace/airreps/"
                         "ghidra-pilot/gc-ghidra-bodies.json")
                    .read_text())
    gh_span = {}
    for b in gh:
        lo = min(r[0] for r in b["ranges"])
        hi = max(r[1] for r in b["ranges"]) + 1
        gh_span[b["entry"]] = hi - lo

    def form(a):
        return (led[a].get("c_conversion") or {}).get("form") \
            if a in led else None

    # extra rung: ghidra-entry heads at their body span
    extra_closing = {}
    cand_heads = {r["ghidra_parent"] for r in cont.values()
                  if r["class"] == "b-candidate"}
    for h_s in sorted(cand_heads):
        h = int(h_s, 16)
        if h in gh_span and gh_span[h] <= MAXSPAN:
            end, _x, err = try_func(h, gh_span[h], md)
            if err is None:
                extra_closing[h] = end
    print("ghidra heads closing at body span:",
          {hx(h): hx(e) for h, e in extra_closing.items()})

    rows = {}
    units = {}
    for a_s, v in pop.items():
        if cont[a_s]["class"] == "a":
            continue
        a = int(a_s, 16)
        hi = a + v["size"]
        rec = {"parent": None, "unit": None}
        pr = prows[a_s]
        # every rooted head whose closed span covers the row,
        # nearest first; then the ghidra-body extra rung
        all_closed = {int(h, 16): e for h, e in
                      par["closed_spans"].items()}
        for h, e in extra_closing.items():
            all_closed.setdefault(h, e)
        cands = sorted(
            ((h, e) for h, e in all_closed.items()
             if h <= a and hi <= e),
            key=lambda t: -t[0])
        if cont[a_s]["class"] == "b-candidate":
            h = int(cont[a_s]["ghidra_parent"], 16)
            if h in extra_closing:
                cands.insert(0, (h, extra_closing[h]))
        for h, end in cands:
            span = end - h
            if not (v["size"] <= span <= MAXSPAN):
                continue
            if h == a and span <= v["size"]:
                continue
            if h > a or hi > end:
                continue
            rec.update(parent=hx(h), parent_span=span,
                       unit=f"{hx(h)}+{span}",
                       head_in_region=REGION[0] <= h < REGION[1],
                       head_form=form(hx(h)),
                       head_census=hx(h) in led,
                       head_why=(par["rooted_heads"].get(hx(h))
                                 or {}).get("why",
                                            ["ghidra-entry"]))
            key = rec["unit"]
            u = units.setdefault(key, {
                "head": hx(h), "span": span, "members": [],
                "head_in_region": rec["head_in_region"],
                "head_form": rec["head_form"],
                "head_census": rec["head_census"]})
            u["members"].append(a_s)
            break
        rows[a_s] = rec
    adj = {k: u for k, u in units.items()
           if not u["head_in_region"]}
    doc = {"task": "GY", "rows": rows, "units": units,
           "units_to_adjudicate": adj,
           "ghidra_extra_closing":
           {hx(h): e for h, e in extra_closing.items()}}
    (CW / "assign-gy.json").write_text(json.dumps(doc, indent=1))
    print("rows with established parent:",
          sum(1 for r in rows.values() if r["parent"]))
    print("units total:", len(units),
          " to adjudicate:", len(adj),
          " region-headed (held):",
          len(units) - len(adj))
    from collections import Counter
    print("adjudicate head forms:",
          Counter(u["head_form"] for u in adj.values()))
    print("members covered:",
          sum(len(u["members"]) for u in units.values()))


if __name__ == "__main__":
    main()
