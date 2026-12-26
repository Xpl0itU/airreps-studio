#!/usr/bin/env python3
"""gy_parents — Task GY: rooted-head covering test.

The gd-style container walk climbs to tops that mostly are
not rooted entries (GD's degenerate case). The stronger
test: a fragment's true parent is a ROOTED head whose
gen_band reachable set closes covering the fragment.
Rooted = ledger caller_count > 0, or address in some row's
calls list, or Ghidra function entry, or entry instruction
is a push/stmdb saving lr. For every rooted head that
could cover a population row, compute its closed reachable
span once (ladder: ledger span, then next-rooted-head
bound capped at +16384) via gc_extent.try_func. A row's
parent is the nearest rooted head whose closed span
covers it. Heads inside the dissolved data region are
recorded but never adjudicated (maintainer's ruling).
Output: parents-gy.json.
Run with the decomp-tools venv python.
"""
import json
import sys
from bisect import bisect_right
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))

from gc_extent import try_func  # noqa: E402
import gx_fragment  # noqa: E402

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
    rows = sorted(led.values(), key=lambda r: r["address"])
    called = set()
    for r in rows:
        called.update(r.get("calls") or [])
    gh = json.loads(Path("/home/hatch/workspace/airreps/"
                         "ghidra-pilot/gc-ghidra-bodies.json")
                    .read_text())
    gh_entries = {b["entry"] for b in gh}

    def prologue_lr(a):
        blob = gx_fragment.IMG[a - gx_fragment.FLASH:
                               a - gx_fragment.FLASH + 16]
        for ins in md.disasm(blob, a):
            reads = set()
            for op in ins.operands:
                if op.type == 1 and (op.access & 1):
                    reads.add(gx_fragment.regname(op.reg))
            return ins.mnemonic in ("push", "stmdb") \
                and "lr" in reads
        return False

    pop = json.loads((CW / "population-gy.json").read_text())["rows"]
    cont = json.loads((CW / "containment-gy.json").read_text())["rows"]
    todo = {a: v for a, v in pop.items() if cont[a]["class"] != "a"}
    frag_lo = min(int(a, 16) for a in todo)
    frag_hi = max(int(a, 16) + v["size"] for a, v in todo.items())

    # rooted heads: census rows + ghidra entries, within reach
    heads = {}
    for r in rows:
        a = r["address"]
        if a > frag_hi or a < frag_lo - 65536:
            continue
        why = []
        if r.get("caller_count"):
            why.append("callers")
        if a in called:
            why.append("called")
        if a in gh_entries:
            why.append("ghidra-entry")
        if why or prologue_lr(a):
            if not why:
                why = ["prologue-lr"]
            heads[a] = {"census": True, "size": r["size"],
                        "form": (r.get("c_conversion") or {})
                        .get("form"), "why": why}
    for e in sorted(gh_entries):
        if e not in heads and frag_lo - 65536 <= e <= frag_hi:
            heads[e] = {"census": False, "size": None,
                        "form": None, "why": ["ghidra-entry"]}
    hsorted = sorted(heads)

    def closed_span(h):
        """Closed reachable span end for head h, or None."""
        size0 = heads[h]["size"] or 256
        end, _x, err = try_func(h, size0, md)
        if err is None:
            return end
        i = bisect_right(hsorted, h)
        bound = hsorted[i] if i < len(hsorted) else h + MAXSPAN
        bound = min(bound, h + MAXSPAN)
        if bound - h > size0:
            end, _x, err = try_func(h, bound - h, md)
            if err is None and end <= bound:
                return end
        return None

    # compute closed spans only for heads that precede a todo
    # row within MAXSPAN
    todo_sorted = sorted((int(a, 16), int(a, 16) + v["size"], a)
                         for a, v in todo.items())
    spans = {}
    for h in hsorted:
        if any(lo - MAXSPAN <= h <= lo for lo, _hi, _a
               in todo_sorted):
            end = closed_span(h)
            if end is not None:
                spans[h] = end
            print(hx(h), "closed->", hx(end) if end else None,
                  flush=True)

    walk = json.loads((CW / "gy-units.json").read_text())["rows"]
    out = {}
    units = {}
    for lo, hi, a_s in todo_sorted:
        best = None
        for h, end in spans.items():
            if h <= lo and hi <= end:
                if best is None or h > best:
                    best = h
        rec = {"walk_unit": walk[a_s].get("unit")}
        if best is not None:
            key = f"{hx(best)}+{spans[best] - best}"
            rec.update(parent=hx(best), parent_span=spans[best] - best,
                       unit=key,
                       head_in_region=REGION[0] <= best < REGION[1],
                       head_form=heads[best]["form"],
                       head_census=heads[best]["census"],
                       head_why=heads[best]["why"])
            u = units.setdefault(key, {"head": hx(best),
                                       "span": spans[best] - best,
                                       "members": []})
            u["members"].append(a_s)
        else:
            rec.update(parent=None, unit=None)
        out[a_s] = rec
    doc = {"task": "GY", "rows": out, "units": units,
           "rooted_heads": {hx(h): heads[h] for h in hsorted},
           "closed_spans": {hx(h): e for h, e in spans.items()}}
    (CW / "parents-gy.json").write_text(json.dumps(doc, indent=1))
    from collections import Counter
    print("rows with rooted parent:", sum(1 for r in out.values()
                                         if r["parent"]))
    print("distinct units:", len(units))
    print("unit head forms:", Counter(
        (led[u["head"]].get("c_conversion") or {}).get("form")
        if u["head"] in led else "non-census"
        for u in units.values()))


if __name__ == "__main__":
    main()
