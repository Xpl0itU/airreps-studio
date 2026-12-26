#!/usr/bin/env python3
"""gz_assign — Task GZ phase 2: assign GY's fragment
population against the extent oracle, under GY's rules:

  (a) fragment inside an already-promoted parent's
      PROVEN (adjudicated) span -> dissolution candidate,
      evidence only, never dissolved;
  (b) parent established by a strong/moderate oracle
      extent and not in C -> adjudicate the parent as a
      unit at the oracle span (units whose span GY already
      adjudicated are reused, not re-run);
  (c) parent still not establishable -> stay, with the
      oracle's evidence recorded.

Heads inside the dissolved data region are never
adjudicated (maintainer's ruling). A row inside a
promoted head's oracle extent but outside its proven
span is class (c): the proof does not cover it (GY's
accounting rule).
Output: assign-gz.json {rows, units, units_to_adjudicate}.
Run with the decomp-tools venv python.
"""
import json
from collections import Counter
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CW = DECOMP / "cwork"
REGION = (0x08313424, 0x083394e0)
MAXSPAN = 32768


def hx(a):
    return f"0x{a:08x}"


def main():
    led = json.loads((DECOMP / "ledger.json").read_text())
    pop = json.loads((CW / "population-gy.json").read_text())["rows"]
    cont = json.loads((CW / "containment-gy.json").read_text())["rows"]
    ora = json.loads((CW / "extent-oracle-gz.json")
                     .read_text())["extents"]
    gyrun = json.loads((CW / "gy-run.json").read_text())

    def form(a_s):
        cc = (led.get(a_s) or {}).get("c_conversion") or {}
        return cc.get("form")

    # proven parent spans (oracle map entries marked proven).
    # A head whose own promotion verdict states the proof
    # covered only part of its span (GY's 0x0828d720 thunk:
    # "promotes alone and no other row converts with it")
    # is NOT a container: conversion follows proof coverage,
    # not span containment (GY accounting rule).
    import glob
    import re
    non_container = set()
    for f in glob.glob(str(CW / "adjudication-*.json")):
        try:
            d = json.loads(Path(f).read_text())
        except Exception:
            continue
        rows = d.get("adjudications", d) if isinstance(d, dict) \
            else {}
        if not isinstance(rows, dict):
            continue
        for a_s, e in rows.items():
            if isinstance(e, dict) and \
                    str(e.get("verdict", "")).startswith("PROMOTE") \
                    and re.search(r"promotes alone|no other row "
                                  r"converts|reachable code only",
                                  str(e.get("verdict", ""))):
                non_container.add(a_s)
    proven_spans = []
    for a_s, rec in ora.items():
        if rec.get("confidence") == "proven" and "span" in rec \
                and a_s not in non_container:
            a = int(a_s, 16)
            proven_spans.append((a, a + rec["span"], a_s))
    proven_spans.sort()

    # oracle extents usable as parents, smallest first
    usable = []
    for a_s, rec in ora.items():
        if rec.get("confidence") in ("strong", "moderate") \
                and "oracle_span" in rec:
            a = int(a_s, 16)
            usable.append((a, a + rec["oracle_span"], a_s, rec))
    usable.sort(key=lambda t: (t[1] - t[0]))

    ext_list = sorted(
        ((int(a_s, 16), rec) for a_s, rec in ora.items()),
        key=lambda t: t[0])

    rows = {}
    units = {}
    for a_s, v in sorted(pop.items()):
        a = int(a_s, 16)
        hi = a + v["size"]
        rec = {"gz_class": None}
        # (a) GY's own class-a, or inside a proven parent span
        if cont[a_s]["class"] == "a":
            rec.update(gz_class="a-dissolution-candidate",
                       container=cont[a_s]["promoted_container"],
                       container_span=cont[a_s]["container_span"])
            rows[a_s] = rec
            continue
        hit = None
        for lo, phi, p_s in proven_spans:
            if lo < a and hi <= phi:
                hit = (p_s, phi - lo)
                break
            if lo == a and hi <= phi and v["size"] < phi - lo:
                hit = (p_s, phi - lo)
                break
        if hit and form(hit[0]) and \
                str(form(hit[0])).startswith("C-"):
            rec.update(gz_class="a-dissolution-candidate",
                       container=hit[0], container_span=hit[1])
            rows[a_s] = rec
            continue
        # (b) smallest usable oracle extent covering the row
        chosen = None
        for lo, ehi, h_s, orec in usable:
            if lo <= a and hi <= ehi:
                span = ehi - lo
                if span > MAXSPAN:
                    continue
                if lo == a and span <= v["size"]:
                    continue
                chosen = (h_s, span, orec)
                break
        if chosen:
            h_s, span, orec = chosen
            h = int(h_s, 16)
            if REGION[0] <= h < REGION[1]:
                rec.update(
                    gz_class="c-no-parent",
                    oracle_note=f"only covering oracle extent "
                                f"is headed inside the dissolved "
                                f"region ({h_s}+{span}); held "
                                f"unadjudicated under the "
                                f"maintainer's ruling")
                rows[a_s] = rec
                continue
            if form(h_s) and str(form(h_s)).startswith("C-"):
                rec.update(
                    gz_class="c-no-parent",
                    oracle_note=f"inside the oracle extent of "
                                f"promoted head {h_s}+{span} but "
                                f"outside its proven span; the "
                                f"proof does not cover this row "
                                f"(GY accounting rule)")
                rows[a_s] = rec
                continue
            key = f"{h_s}+{span}"
            rec.update(gz_class="b-unit", unit=key,
                       oracle_confidence=orec["confidence"],
                       oracle_tier=orec["tier"],
                       oracle_votes=orec["votes"])
            u = units.setdefault(key, {
                "head": h_s, "span": span, "members": [],
                "head_in_region": False,
                "head_form": form(h_s),
                "head_census": h_s in led,
                "oracle_confidence": orec["confidence"],
                "gy_reuse": key in gyrun})
            u["members"].append(a_s)
            rows[a_s] = rec
            continue
        # (c) evidence: nearest extent ending at/before the row,
        # any weak/error/data-suspect extent covering it
        prev_end = None
        covering_weak = []
        for lo, orec in ext_list:
            if lo > a:
                break
            if "span" in orec:
                e = lo + orec["span"]
                if e <= a and (prev_end is None or e > prev_end[1]):
                    prev_end = (orec["entry"], e)
                if lo <= a and hi <= e:
                    covering_weak.append(
                        (orec["entry"], orec["span"],
                         orec["confidence"],
                         orec.get("oracle_span")))
        rec.update(gz_class="c-no-parent",
                   oracle_prev_end=prev_end,
                   oracle_covering_weak=covering_weak,
                   in_region=REGION[0] <= a < REGION[1])
        rows[a_s] = rec

    adj = {k: u for k, u in units.items() if not u["gy_reuse"]}
    doc = {"task": "GZ", "rows": rows, "units": units,
           "units_to_adjudicate": adj}
    (CW / "assign-gz.json").write_text(json.dumps(doc, indent=1))
    print("classes:", Counter(r["gz_class"] for r in rows.values()))
    print("units total:", len(units),
          " to adjudicate:", len(adj),
          " reused from GY:", len(units) - len(adj))
    print("unit members:", sum(len(u["members"]) for u in units.values()))


if __name__ == "__main__":
    main()
