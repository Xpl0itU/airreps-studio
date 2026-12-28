#!/usr/bin/env python3
"""gc_extent — Task GC extent adjudication.

Population A: the 1,253 band-4 rows FU's overlay placed
"inside a larger Ghidra function". FU's summary carried only
body min/max/byte-count, so GC re-exported the true body
address ranges (gc-ghidra-bodies.json, GcBodyExport.java).
True body membership: only 137 of the 1,253 rows lie inside
a Ghidra body at all; the other 1,116 sit in the min/max
shadow (gaps between a fragmented body's ranges) — the
merged-unit hypothesis is refuted for them by Ghidra's own
body data, and they are adjudicated individually.

Population B: the 74 FW fragment records. None lies in any
Ghidra body; parents are settled by census reachable sets.

Method (FR/FS): gen_band.Func's recursive-descent reachable
set IS the span evidence. Ghidra extents are hypotheses the
reachable set confirms or corrects, never verdicts.

Outputs: cwork/extent-gc.json (per-unit / per-row records)
and cwork/population-gc.json (the probe pool: unit heads +
singles at adjudicated spans).
Run with the decomp-tools venv python.
"""
import json
import sys
from bisect import bisect_left, bisect_right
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

    def next_row_start(a, k=1):
        i = bisect_right(addrs, a)
        return addrs[i + k - 1] if i + k - 1 < len(addrs) else a + 0x10000

    # ---- Ghidra bodies -------------------------------------------------
    bodies = json.loads(Path(
        "/home/hatch/workspace/airreps/ghidra-pilot/"
        "gc-ghidra-bodies.json").read_text())
    funcs = [f for f in bodies
             if APP_LO <= f["entry"] < APP_HI and not f["external"]]
    for f in funcs:
        f["nbytes"] = sum(hi - lo + 1 for lo, hi in f["ranges"])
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

    # ---- populations ---------------------------------------------------
    popA = {}
    b4 = json.loads((CW / "population-fs-band4.json").read_text())
    b4rows = {r["address"]: r for r in b4["functions"]}
    fu = json.loads((CW / "fu-census-diff.json").read_text())
    # rebuild FU's min/max attribution exactly (diff_census.py)
    g_by_entry = {f["entry"]: f for f in funcs}
    g_entries = sorted(g_by_entry)

    def fu_container(addr):
        if addr in g_by_entry:
            return None  # confirmed entry, not inside-larger
        i = bisect_right(g_entries, addr) - 1
        while i >= 0:
            f = g_by_entry[g_entries[i]]
            if f["ranges"] and min(lo for lo, _ in f["ranges"]) <= addr \
                    <= max(hi for _, hi in f["ranges"]):
                return f
            if max(hi for _, hi in f["ranges"]) < addr \
                    and g_entries[i] < addr - 0x10000:
                break
            i -= 1
        return None

    for a_s in b4rows:
        a = int(a_s, 16)
        c = fu_container(a)
        if c is not None:
            popA[a_s] = c
    assert len(popA) == 1253, len(popA)

    fw = json.loads((CW / "adjudication-fw.json").read_text())
    popB = [a for a, e in fw.items()
            if "fragment" in (e.get("verdict") or "").lower()]
    assert len(popB) == 74, len(popB)

    inbody = {}   # popA addr -> ghidra fn (true body membership)
    shadow = []   # popA addr -> FU container only (min/max shadow)
    for a_s, c in popA.items():
        a = int(a_s, 16)
        cs = body_containers(a)
        if cs:
            inbody[a_s] = cs[0]
        else:
            shadow.append(a_s)

    extent = {"units": {}, "rows": {}, "fragments": {}}
    probe = {}    # addr_s -> population row for the probe pool

    def add_probe(addr, size, kind, extra=None):
        a_s = hx(addr)
        row = {"address": a_s, "symbol": f"fn_{addr:08x}",
               "size": size, "leaf": False,
               "extent_class": "gc-unit",
               "confidence": "n/a", "has_literal_pool": False,
               "gc_extent": kind}
        if extra:
            row.update(extra)
        probe[a_s] = row
        return row

    # ---- A-units: adjudicate each in-body container head ---------------
    units_by_head = {}
    for f in sorted({id(v): v for v in inbody.values()}.values(),
                    key=lambda f: f["entry"]):
        head = f["entry"]
        h_s = hx(head)
        first_range = next((lo, hi) for lo, hi in f["ranges"]
                           if lo <= head <= hi)
        body_end = max(hi for _, hi in f["ranges"]) + 1
        members = sorted(a for a, cf in inbody.items()
                         if cf["entry"] == head)
        rec = {"head": h_s, "ghidra_size_bytes": f["nbytes"],
               "ghidra_first_range": [hx(first_range[0]),
                                      hx(first_range[1])],
               "ghidra_body_end": hx(body_end),
               "popA_members": members, "kind": None}
        # hypothesis 1: the head's own contiguous range
        end, ext, err = try_func(head, first_range[1] + 1 - head, md)
        if err is None and end <= first_range[1] + 1:
            rec.update(kind="closes-in-ghidra-range",
                       adjudicated_span=end - head,
                       ext_calls=[hx(x) for x in ext])
        else:
            # hypothesis 2: full body extent (if sane)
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
                # hypothesis 3: widen over census entries (FS ladder)
                bound = next_row_start(head)
                end3, ext3, err3 = try_func(head, bound - head, md)
                if err3 is None and end3 <= bound:
                    rec.update(kind="merged-census",
                               adjudicated_span=end3 - head,
                               ext_calls=[hx(x) for x in ext3],
                               first_error=err)
                elif err and "undecodable" in err:
                    rec.update(kind="undecodable",
                               adjudicated_span=None, detail=err)
                else:
                    rec.update(kind="flows-out",
                               adjudicated_span=None,
                               detail=f"range span: {err}; "
                                      f"body span: {err2 if body_end - head <= 0x10000 else 'body extent > 64 KiB, not tried'}; "
                                      f"census bound: {err3}")
        extent["units"][h_s] = rec
        units_by_head[head] = rec
        if rec.get("adjudicated_span"):
            add_probe(head, rec["adjudicated_span"], rec["kind"],
                      {"gc_unit_head": True,
                       "gc_popA_members": members})

    # which popA rows does each unit's adjudicated span swallow?
    swallowed_by = {}   # popA addr -> head addr
    for h_s, rec in extent["units"].items():
        if not rec.get("adjudicated_span"):
            continue
        head = int(h_s, 16)
        for a_s in rec["popA_members"]:
            a = int(a_s, 16)
            if head <= a < head + rec["adjudicated_span"]:
                swallowed_by[a_s] = h_s
    extent["swallowed_by_unit"] = swallowed_by

    # ---- individual pool: shadow rows + unswallowed in-body rows -------
    indiv = sorted(set(shadow) |
                   {a for a in inbody if a not in swallowed_by})
    claimed = {}  # census addr -> head addr (merged-single swallows)
    for a_s in indiv:
        if a_s in claimed:
            extent["rows"][a_s] = {
                "address": a_s, "kind": "swallowed-by-single",
                "head": claimed[a_s],
                "census_size": led[a_s]["size"]}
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
               "origin": ("shadow" if a_s in shadow else "inbody-loose")}
        if err is None and end <= nxt:
            rec.update(kind="closes-early", adjudicated_span=end - a,
                       ext_calls=[hx(x) for x in ext])
        elif err is None or (err and "out of span" in err):
            end2, ext2, err2 = try_func(a, bound2 - a, md)
            if err2 is None and end2 <= bound2:
                rec.update(kind="merged", adjudicated_span=end2 - a,
                           ext_calls=[hx(x) for x in ext2],
                           swallows=hx(nxt), first_error=err)
                claimed[hx(nxt)] = a_s
            elif err is None:
                rec.update(kind="flows-into-next", adjudicated_span=None,
                           detail=f"reachable set visits the next entry "
                                  f"and does not close within the "
                                  f"two-entry span (end {hx(end)})")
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
        if rec.get("adjudicated_span"):
            add_probe(a, rec["adjudicated_span"], rec["kind"],
                      {"gc_single": True})
    extent["claimed_by_single"] = claimed

    # ---- B: fragment parents by reachable set --------------------------
    # candidate parents: adjudicated GC units first, then preceding
    # census rows (nearest 3 within 8192 B).
    unit_spans = []
    for h_s, rec in extent["units"].items():
        if rec.get("adjudicated_span"):
            unit_spans.append((int(h_s, 16),
                               int(h_s, 16) + rec["adjudicated_span"],
                               h_s, "ghidra-unit"))
    for a_s, rec in extent["rows"].items():
        if rec.get("adjudicated_span"):
            unit_spans.append((int(a_s, 16),
                               int(a_s, 16) + rec["adjudicated_span"],
                               a_s, "gc-single"))
    unit_spans.sort()

    for a_s in popB:
        a = int(a_s, 16)
        fend = a + led[a_s]["size"]
        rec = {"address": a_s, "census_size": led[a_s]["size"],
               "parent": None}
        for lo, hi, h_s, kind in unit_spans:
            if lo <= a and fend <= hi:
                rec.update(parent=h_s, parent_kind=kind,
                           parent_via="gc-unit-span")
                break
        if rec["parent"] is None:
            i = idx[a]
            cands = []
            j = i - 1
            while j >= 0 and len(cands) < 3 \
                    and addrs[j] >= a - 8192:
                cands.append(addrs[j])
                j -= 1
            for p in cands:
                # span ladder: the parent's own census span widened
                # to cover the fragment, then the next-entry bound;
                # the reachable set closes where it closes
                bound = next_row_start(fend - 1)
                spans = [max(led[hx(p)]["size"], fend - p),
                         bound - p]
                found = False
                for span in spans:
                    if span <= 0:
                        continue
                    end, ext, err = try_func(p, span, md)
                    if err is None and end >= fend:
                        rec.update(parent=hx(p),
                                   parent_kind="census-row",
                                   parent_via="reachable-set",
                                   parent_adjudicated_span=end - p,
                                   parent_ext_calls=[hx(x)
                                                      for x in ext])
                        found = True
                        break
                    if err is not None and "out of span" not in err:
                        rec.setdefault("parent_notes", []).append(
                            f"{hx(p)} span {span}: {err}")
                        break
                if found:
                    break
            if rec["parent"] is None:
                rec["detail"] = ("no preceding census row's reachable "
                                 "set covers the fragment and no GC "
                                 "unit span contains it")
        extent["fragments"][a_s] = rec
        # join the probe pool: unpromoted census-row parents at their
        # adjudicated span
        if rec.get("parent_kind") == "census-row":
            p_s = rec["parent"]
            p = int(p_s, 16)
            cc = led[p_s].get("c_conversion")
            promoted = isinstance(cc, dict) and \
                cc.get("form", "").startswith("C")
            rec["parent_promoted"] = promoted
            if not promoted and p_s not in probe:
                add_probe(p, rec["parent_adjudicated_span"],
                          "fragment-parent",
                          {"gc_fragment_parent": True,
                           "gc_fragment": a_s})

    out_pop = {"programme": "Task GC extent-merger population: "
                            "A-unit heads + adjudicated singles + "
                            "B-parent units",
               "rule": "gc_extent adjudication (reachable-set span "
                       "evidence; Ghidra extents as hypotheses)",
               "count": len(probe),
               "functions": sorted(probe.values(),
                                   key=lambda r: r["address"])}
    (CW / "population-gc.json").write_text(json.dumps(out_pop, indent=1))
    (CW / "extent-gc.json").write_text(json.dumps(extent, indent=1))
    print("units:", Counter(v["kind"] for v in extent["units"].values()))
    print("unit-swallowed popA:", len(swallowed_by))
    print("rows:", Counter(v["kind"] for v in extent["rows"].values()))
    print("fragments with parent:",
          sum(1 for v in extent["fragments"].values() if v["parent"]),
          "of", len(popB))
    print("fragment parent kinds:",
          Counter(v.get("parent_kind") for v in
                  extent["fragments"].values()))
    print("probe pool:", len(probe))


if __name__ == "__main__":
    main()
