#!/usr/bin/env python3
"""gt_extent — Task GT (band 6) triage + extent adjudication.

Population: the band-6 work set — population-gj-band6.json
(1,362 rows: >=512 B + sub-128 B never-adjudicated census
rows) minus the 4 rows GJ already verdicted (RESULTS-GJ
§5); 1,358 rows, asserted, not trusted.

Triage (cheap, before any probing): each row is classified
against the Ghidra true body ranges (gc-ghidra-bodies.json,
GC's re-export — true ranges, not FU's min/max shadow) and
the census's own extent geometry (neighbour gap):
  ghidra: entry | inside | unseen
  extent: exact-to-next | gap-after | overlaps-next
Fragment-suspect = overlaps-next or inside-larger. Triage
decides the grind order and the extent route, never a
verdict.

Extent adjudication (FR/FS/GC method): gen_band.Func's
recursive-descent reachable set IS the span evidence;
Ghidra extents are hypotheses the reachable set confirms
or corrects. Inside-larger rows group by their containing
Ghidra body: the body's head is probed as a merged unit
(hypothesis ladder: Ghidra first-range span -> Ghidra body
extent -> census bound) and members inside the adjudicated
span are swallowed (unit verdicts at assembly). All other
rows take the individual ladder (census span -> two-entry
span for merged singles). Rows with no adjudicated span
still enter the probe pool at census span — the chain
decides; extent is evidence, not a gate.

Outputs: cwork/extent-gt.json, cwork/triage-gt.json,
cwork/population-gt.json (the probe pool).
Run with the decomp-tools venv python.
"""
import json
import sys
from bisect import bisect_right
from collections import Counter
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))

import gen_band  # noqa: E402

CW = DECOMP / "cwork"
APP_LO, APP_HI = 0x081CA000, 0x081CA000 + 0x19D000


def hx(a):
    return f"0x{a:08x}"


def try_func(addr, size, md):
    """(reachable_end, ext_calls, error) per fs_extent."""
    try:
        fn = gen_band.Func(addr, size, md)
    except gen_band.Unsupported as e:
        return None, None, str(e)
    except Exception as e:
        return None, None, f"{type(e).__name__}: {e}"
    if not fn.insns:
        return None, None, "undecodable: no instructions in span"
    end = max(a + i.size for a, i in fn.insns.items())
    return end, sorted(fn.ext_calls), None


def main():
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True

    led = json.loads((DECOMP / "ledger.json").read_text())
    rows = sorted(led.values(), key=lambda r: r["address"])
    addrs = [r["address"] for r in rows]
    idx = {r["address"]: i for i, r in enumerate(rows)}

    EXCLUDED = {"0x082abc2c", "0x083084d4", "0x0834f888",
                "0x08361790"}  # verdicted by GJ (RESULTS-GJ §5)
    band6 = json.loads((CW / "population-gj-band6.json").read_text())
    want = {r["address"] for r in band6["functions"]} - EXCLUDED
    assert len(want) == 1358, len(want)
    pop = {hx(r["address"]): r for r in rows
           if hx(r["address"]) in want}
    assert len(pop) == 1358, len(pop)

    def next_row_start(a, k=1):
        i = bisect_right(addrs, a)
        return addrs[i + k - 1] if i + k - 1 < len(addrs) else a + 0x10000

    # ---- Ghidra bodies (true ranges) ----------------------------------
    bodies = json.loads(Path(
        "/home/hatch/workspace/airreps/ghidra-pilot/"
        "gc-ghidra-bodies.json").read_text())
    funcs = [f for f in bodies
             if APP_LO <= f["entry"] < APP_HI and not f["external"]]
    for f in funcs:
        f["nbytes"] = sum(hi - lo + 1 for lo, hi in f["ranges"])
    g_entries = {f["entry"]: f for f in funcs}
    allranges = sorted((lo, hi, f) for f in funcs
                       for lo, hi in f["ranges"])
    starts = [r[0] for r in allranges]

    def body_containers(addr):
        out = []
        i = bisect_right(starts, addr) - 1
        while i >= 0 and allranges[i][0] > addr - 0x40000:
            lo, hi, f = allranges[i]
            if lo <= addr <= hi:
                out.append(f)
            i -= 1
        out.sort(key=lambda f: f["nbytes"])
        return out

    # ---- triage ---------------------------------------------------------
    triage = {}
    for a_s, r in pop.items():
        a = r["address"]
        i = idx[a]
        nxt = rows[i + 1]["address"] if i + 1 < len(rows) else a + r["size"]
        gap = nxt - a
        extent_class = ("exact-to-next" if r["size"] == gap else
                        "gap-after" if r["size"] < gap else
                        "overlaps-next")
        if a in g_entries:
            g, cont = "entry", None
        else:
            cs = body_containers(a)
            g = "inside" if cs else "unseen"
            cont = cs[0] if cs else None
        triage[a_s] = {
            "address": a_s, "size": r["size"],
            "confidence": r.get("confidence"),
            "caller_count": r.get("caller_count", 0),
            "extent_class": extent_class,
            "ghidra": g,
            "container_entry": hx(cont["entry"]) if cont else None,
            "container_bytes": cont["nbytes"] if cont else None,
            "fragment_suspect": extent_class == "overlaps-next"
            or g == "inside",
        }
    print("triage ghidra:", Counter(t["ghidra"] for t in triage.values()))
    print("triage extent:", Counter(t["extent_class"]
                                    for t in triage.values()))
    print("fragment-suspect:",
          sum(1 for t in triage.values() if t["fragment_suspect"]))

    extent = {"units": {}, "rows": {}}
    probe = {}

    def add_probe(addr, size, kind, extra=None):
        a_s = hx(addr)
        row = {"address": a_s, "symbol": f"fn_{addr:08x}",
               "size": size, "leaf": False,
               "extent_class": "gt-pool",
               "confidence": "n/a", "has_literal_pool": False,
               "gt_extent": kind}
        if extra:
            row.update(extra)
        probe[a_s] = row
        return row

    swallowed_by = {}   # pop addr -> unit head addr

    # ---- units: inside-larger groups by container head ----------------
    groups = {}
    for a_s, t in triage.items():
        if t["ghidra"] == "inside":
            groups.setdefault(t["container_entry"], []).append(a_s)
    for head_s in sorted(groups):
        head = int(head_s, 16)
        f = g_entries[head]
        members = sorted(groups[head_s])
        head_is_pop = head_s in pop
        head_cc = led[head_s].get("c_conversion") \
            if head_s in led else None
        if head_cc is not None:
            # container head already adjudicated: no unit;
            # members take the individual ladder below.
            extent["units"][head_s] = {
                "head": head_s, "kind": "head-already-adjudicated",
                "members": members,
                "head_form": head_cc.get("form")
                if isinstance(head_cc, dict) else head_cc}
            continue
        if head_s in swallowed_by:
            extent["units"][head_s] = {
                "head": head_s, "kind": "head-swallowed-by-earlier-unit",
                "members": members,
                "swallowed_by": swallowed_by[head_s]}
            continue
        first_range = next((lo, hi) for lo, hi in f["ranges"]
                           if lo <= head <= hi)
        body_end = max(hi for _, hi in f["ranges"]) + 1
        rec = {"head": head_s, "ghidra_size_bytes": f["nbytes"],
               "ghidra_first_range": [hx(first_range[0]),
                                      hx(first_range[1])],
               "ghidra_body_end": hx(body_end),
               "members": members,
               "head_is_census_row": head_s in led,
               "kind": None}
        end, ext, err = try_func(head, first_range[1] + 1 - head, md)
        if err is None and end <= first_range[1] + 1:
            rec.update(kind="closes-in-ghidra-range",
                       adjudicated_span=end - head,
                       ext_calls=[hx(x) for x in ext])
        else:
            done = False
            if body_end - head <= 0x10000:
                end2, ext2, err2 = try_func(head, body_end - head, md)
                if err2 is None:
                    rec.update(kind="closes-in-ghidra-body",
                               adjudicated_span=end2 - head,
                               ext_calls=[hx(x) for x in ext2],
                               first_error=err)
                    done = True
            if not done:
                bound = next_row_start(head)
                end3, ext3, err3 = try_func(head, bound - head, md)
                if err3 is None and end3 <= bound:
                    rec.update(kind="merged-census",
                               adjudicated_span=end3 - head,
                               ext_calls=[hx(x) for x in ext3],
                               first_error=err)
                else:
                    rec.update(kind="flows-out",
                               adjudicated_span=None,
                               detail=f"range span: {err}; census "
                                      f"bound: {err3}")
        extent["units"][head_s] = rec
        if rec.get("adjudicated_span"):
            span = rec["adjudicated_span"]
            add_probe(head, span, rec["kind"],
                      {"gt_unit_head": True,
                       "gt_unit_members": members,
                       "gt_non_census": head_s not in led})
            for m_s in members:
                m = int(m_s, 16)
                if head <= m < head + span:
                    swallowed_by[m_s] = head_s
        # members outside the span (or all, if the head did not
        # close) fall through to the individual ladder.

    extent["swallowed_by_unit"] = swallowed_by

    # ---- individual ladder ---------------------------------------------
    claimed = {}  # census addr -> single head addr (merged swallows)
    for a_s in sorted(pop):
        if a_s in swallowed_by:
            continue
        if a_s in claimed:
            extent["rows"][a_s] = {
                "address": a_s, "kind": "swallowed-by-single",
                "head": claimed[a_s],
                "census_size": led[a_s]["size"]}
            continue
        # a population row that is a unit head probes as the head
        if a_s in probe and probe[a_s].get("gt_unit_head"):
            extent["rows"][a_s] = {
                "address": a_s, "kind": "unit-head",
                "head": a_s, "census_size": led[a_s]["size"],
                "adjudicated_span":
                    extent["units"][a_s].get("adjudicated_span")}
            continue
        a = int(a_s, 16)
        r = led[a_s]
        i = idx[a]
        nxt = rows[i + 1]["address"] if i + 1 < len(rows) else a + r["size"]
        bound2 = (rows[i + 2]["address"] if i + 2 < len(rows)
                  else nxt + 0x1000)
        end, ext, err = try_func(a, r["size"], md)
        rec = {"address": a_s, "census_size": r["size"],
               "confidence": r.get("confidence"),
               "triage_ghidra": triage[a_s]["ghidra"],
               "triage_extent": triage[a_s]["extent_class"]}
        if err is None and end <= nxt:
            rec.update(kind="closes-in-census-span"
                       if end == a + r["size"] else "closes-early",
                       adjudicated_span=end - a,
                       ext_calls=[hx(x) for x in ext])
        elif err is None or (err and "out of span" in err):
            end2, ext2, err2 = try_func(a, bound2 - a, md)
            if err2 is None and end2 <= bound2:
                rec.update(kind="merged", adjudicated_span=end2 - a,
                           ext_calls=[hx(x) for x in ext2],
                           swallows=hx(nxt), first_error=err)
                if hx(nxt) in pop and hx(nxt) not in swallowed_by:
                    claimed[hx(nxt)] = a_s
            elif err is None:
                rec.update(kind="flows-into-next", adjudicated_span=None,
                           detail=f"reachable set visits the next "
                                  f"entry and does not close within "
                                  f"the two-entry span (end {hx(end)})")
            else:
                rec.update(kind="flows-out", adjudicated_span=None,
                           detail=f"census span: {err}; two-entry "
                                  f"span: {err2}")
        elif "undecodable" in err:
            rec.update(kind="undecodable", adjudicated_span=None,
                       detail=err)
        else:
            rec.update(kind="cfg-refused", adjudicated_span=None,
                       detail=err)
        extent["rows"][a_s] = rec
        span = rec.get("adjudicated_span") or r["size"]
        add_probe(a, span, rec["kind"], {"gt_single": True})
    extent["claimed_by_single"] = claimed

    out_pop = {"programme": "Task GT band 6 (the last never-adjudicated "
                            "stratum: >=512 B + sub-128 B): "
                            "unit heads + singles at adjudicated "
                            "spans",
               "rule": "gt_extent adjudication (reachable-set span "
                       "evidence; Ghidra extents as hypotheses)",
               "count": len(probe),
               "functions": sorted(probe.values(),
                                   key=lambda r: r["address"])}
    (CW / "population-gt.json").write_text(json.dumps(out_pop, indent=1))
    (CW / "extent-gt.json").write_text(json.dumps(extent, indent=1))
    (CW / "triage-gt.json").write_text(json.dumps(triage, indent=1))
    print("units:", Counter(v["kind"] for v in extent["units"].values()))
    print("unit-swallowed rows:", len(swallowed_by))
    print("rows:", Counter(v["kind"] for v in extent["rows"].values()))
    print("probe pool:", len(probe))


if __name__ == "__main__":
    main()
