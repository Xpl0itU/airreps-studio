#!/usr/bin/env python3
"""ge_populations — Task GE: derive the two untriaged
band-4 populations and annotate each row with the
structural evidence GE adjudication needs.

A (717): band-4 census rows Ghidra does not see, by
FU's own classification (diff_census.py containing(),
verbatim): the entry is not a Ghidra entry and no
Ghidra function's min/max span, walked back from the
nearest preceding entry, contains it. GC's correction
is recorded per row: 653 of FU's inside-larger rows
were min/max shadow of ONE pathological function
(entry 0x081e47e8, min 0x081cb878, 20 true body bytes);
of GE's 717 only 10 lie inside any TRUE Ghidra body
range (gc-ghidra-bodies.json) — annotated as
ge_body_container, probed individually per GC's
loose-in-body precedent.

B (367): Ghidra entries in the app segment with no
census row; size = true body bytes. Annotated with the
Ghidra thunk flag, any other Ghidra body containing
the entry, whether any census row calls the entry
(ledger calls lists), and prior adjudication (20 of
the >=64 B entries were GC unit heads).

Outputs population-ge-a.json / population-ge-b.json.
"""
import json
from bisect import bisect_right
from collections import Counter
from pathlib import Path

HERE = Path(__file__).resolve().parent
CW = HERE.parent
DECOMP = CW.parent
PILOT = Path.home() / "workspace/airreps/ghidra-pilot"
APP_LO, APP_HI = 0x081CA000, 0x081CA000 + 0x19D000


def load(p):
    return json.loads(Path(p).read_text())


def hx(a):
    return f"0x{a:08x}"


ledger = load(DECOMP / "ledger.json")
band4 = load(CW / "population-fs-band4.json")["functions"]
gfuncs = [f for f in load(PILOT / "fu-ghidra-functions.json")
          if APP_LO <= f["entry"] < APP_HI and not f["external"]]
bodies = {e["entry"]: e["ranges"]
          for e in load(PILOT / "gc-ghidra-bodies.json")}

g_by_entry = {f["entry"]: f for f in gfuncs}
g_entries = sorted(g_by_entry)


def fu_containing(addr):
    """diff_census.py containing(), verbatim."""
    i = bisect_right(g_entries, addr) - 1
    while i >= 0:
        f = g_by_entry[g_entries[i]]
        if f["min"] <= addr <= f["max"]:
            return f
        if f["max"] < addr and g_entries[i] < addr - 0x10000:
            break
        i -= 1
    return None


# true body ranges, for container evidence
allranges = sorted((lo, hi, e) for e, rr in bodies.items()
                   for lo, hi in rr)
starts = [r[0] for r in allranges]


def body_containers(addr, exclude=None):
    out = []
    i = bisect_right(starts, addr) - 1
    while i >= 0 and allranges[i][0] > addr - 0x40000:
        lo, hi, e = allranges[i]
        if lo <= addr <= hi and e != exclude:
            out.append(e)
        i -= 1
    return out


# census call targets (whole-function evidence for B)
call_targets = Counter()
for row in ledger.values():
    for t in row.get("calls") or []:
        call_targets[t] += 1

gc = load(CW / "adjudication-gc.json")

# ---- population A -------------------------------------------------
popA = []
for r in band4:
    a = int(r["address"], 16)
    if a in g_by_entry or fu_containing(a) is not None:
        continue
    led = ledger[r["address"]]
    row = dict(r)
    row["ge_body_container"] = [hx(e) for e in body_containers(a)]
    row["ge_ledger"] = {
        "confidence": led.get("confidence"),
        "evidence": led.get("evidence"),
        "caller_count": led.get("caller_count"),
        "tier": led.get("tier")}
    popA.append(row)
print("population A:", len(popA))
assert len(popA) == 717
print("A in a true Ghidra body:",
      sum(1 for r in popA if r["ge_body_container"]))
print("A ledger confidence:", Counter(
    r["ge_ledger"]["confidence"] for r in popA))
print("A caller_count>0:",
      sum(1 for r in popA if (r["ge_ledger"]["caller_count"] or 0) > 0))

# ---- population B -------------------------------------------------
popB = []
for f in gfuncs:
    a = f["entry"]
    if hx(a) in ledger:
        continue
    rng = bodies.get(a, [])
    row = {"address": hx(a), "symbol": f"fn_{a:08x}",
           "size": sum(hi - lo + 1 for lo, hi in rng),
           "ghidra_size": f["size"],
           "ghidra_span": f["max"] - f["min"] + 1,
           "thunk": f["thunk"], "ranges": rng, "leaf": None,
           "ge_body_container": [hx(e) for e in
                                 body_containers(a, exclude=a)],
           "ge_census_callers": call_targets.get(a, 0),
           "ge_prior_gc": hx(a) in gc}
    popB.append(row)
print("population B:", len(popB))
assert len(popB) == 367
print("B buckets:", Counter(
    ">=64" if r["size"] >= 64 else "16-63" if r["size"] >= 16
    else "<16" for r in popB))
print("B prior-GC:", sum(1 for r in popB if r["ge_prior_gc"]))
print("B thunk-flagged:", sum(1 for r in popB if r["thunk"]))
print("B with census callers:",
      sum(1 for r in popB if r["ge_census_callers"] > 0))
print("B inside another body:",
      sum(1 for r in popB if r["ge_body_container"]))

out_a = {"programme": "Task GE population A: band-4 census "
                      "rows Ghidra does not see (FU not-seen "
                      "class, diff_census.py rule verbatim)",
         "rule": "band-4 row; not a Ghidra entry; FU "
                 "containing() finds no Ghidra function",
         "count": len(popA), "functions": popA}
(CW / "population-ge-a.json").write_text(json.dumps(out_a, indent=1))
out_b = {"programme": "Task GE population B: Ghidra-only "
                      "function entries in the CM4 app "
                      "segment, not census rows",
         "rule": "Ghidra entry (fu-ghidra-functions.json) "
                 "with no ledger row; size = true body "
                 "bytes (gc-ghidra-bodies.json ranges)",
         "count": len(popB), "functions": popB}
(CW / "population-ge-b.json").write_text(json.dumps(out_b, indent=1))
print("wrote population-ge-a.json / population-ge-b.json")
