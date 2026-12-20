#!/usr/bin/env python3
"""fr_extent — Task FR extent adjudication for band-2 overlaps-next rows.

The 167 band-2 rows whose census extent runs into the next census
entry cannot be probed at face value: the span either over-extends
(the body closes before the next entry), under-extends (the body
flows into the next entry's bytes and the two rows are one
function), straddles (an instruction crosses the next entry's
start, so that entry is not a distinct entry), or does not decode
as a function at all. Adjudication rides on gen_band.Func's
recursive-descent CFG build — the reachable set IS the span
evidence:

  Func(addr, census span) builds, reachable end <= next entry
      -> closes-early: adjudicated span = reachable end
         (size correction declared), probe as a single.
  Func raises out-of-span, Func(addr, span to the entry after
  next) builds and closes inside it
      -> merged: one function swallowing the next census entry;
         adjudicated span = reachable end (correction declared);
         the swallowed entry gets a unit stay in the payload.
  Func builds but its reachable set visits the next entry
      -> same merged test at the wider span.
  undecodable / still out-of-span at the wider span
      -> stay with the refusal as evidence (fragment / unit /
         non-function class, named per record).

Usage: fr_extent.py --out cwork/extent-fr.json
       --population cwork/population-fr-band2.json
Run with the decomp-tools venv python.
"""
import argparse
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))

import gen_band  # noqa: E402


def hx(a):
    return f"0x{a:08x}"


def try_func(addr, size, md):
    """Return (reachable_end, ext_calls, error_string)."""
    try:
        fn = gen_band.Func(addr, size, md)
    except gen_band.Unsupported as e:
        return None, None, str(e)
    except Exception as e:  # backend crash shapes
        return None, None, f"{type(e).__name__}: {e}"
    end = max(a + i.size for a, i in fn.insns.items())
    return end, sorted(fn.ext_calls), None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", required=True)
    ap.add_argument("--population", required=True)
    ap.add_argument("--band2", default="cwork/population-fq-band2.json")
    args = ap.parse_args()
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True

    led = json.loads((DECOMP / "ledger.json").read_text())
    rows = sorted(led.values(), key=lambda r: r["address"])
    idx = {r["address"]: i for i, r in enumerate(rows)}

    def unattempted_leaf(r):
        return ("c_conversion" not in r and r.get("leaf")
                and not r.get("calls")
                and 32 <= r["size"] < 128)

    overlap = []
    for i, r in enumerate(rows):
        if not unattempted_leaf(r) or i + 1 >= len(rows):
            continue
        if r["address"] + r["size"] > rows[i + 1]["address"]:
            overlap.append(r)
    assert len(overlap) == 167, len(overlap)

    band2 = json.loads((DECOMP / args.band2).read_text())
    pop = list(band2["functions"])
    pop_addrs = {f["address"] for f in pop}

    adjud = {}
    swallowed = {}   # swallowed addr -> head addr
    probe_rows = []
    for r in overlap:
        addr = r["address"]
        a_s = hx(addr)
        if a_s in swallowed:
            continue  # claimed as part of an earlier head's span
        i = idx[addr]
        nxt = rows[i + 1]
        nxt_a = nxt["address"]
        bound2 = (rows[i + 2]["address"] if i + 2 < len(rows)
                  else addr + r["size"] + nxt["size"])
        end, ext, err = try_func(addr, r["size"], md)
        rec = {"address": a_s, "census_size": r["size"],
               "next_entry": hx(nxt_a),
               "confidence": r.get("confidence")}
        if err is None and end <= nxt_a:
            rec.update(kind="closes-early", adjudicated_span=end - addr,
                       ext_calls=[hx(x) for x in ext])
        elif err is None or (err and "out of span" in err):
            end2, ext2, err2 = try_func(addr, bound2 - addr, md)
            if err2 is None and end2 <= bound2:
                rec.update(kind="merged", adjudicated_span=end2 - addr,
                           ext_calls=[hx(x) for x in ext2],
                           swallows=hx(nxt_a),
                           first_error=err)
                swallowed[hx(nxt_a)] = a_s
            elif err is None:
                rec.update(kind="flows-into-next",
                           adjudicated_span=None,
                           detail=(f"reachable set visits the next "
                                   f"entry and does not close within "
                                   f"the two-entry span (end "
                                   f"0x{end:08x})"))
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
        adjud[a_s] = rec
        if rec.get("adjudicated_span"):
            probe_rows.append({
                "address": a_s, "symbol": f"fn_{addr:08x}",
                "size": rec["adjudicated_span"], "leaf": True,
                "extent_class": "overlaps-next",
                "confidence": r.get("confidence"),
                "has_literal_pool": False,
                "fr_extent": rec["kind"],
                "census_size": r["size"]})

    for a_s, head in swallowed.items():
        adjud[a_s] = {"address": a_s, "kind": "swallowed",
                      "head": head,
                      "census_size": led[a_s]["size"],
                      "confidence": led[a_s].get("confidence")}
        pop_addrs.discard(a_s)

    pop = [f for f in pop if f["address"] not in swallowed]
    pop.extend(probe_rows)
    pop.sort(key=lambda f: f["address"])
    out_pop = {"programme": "Task FR band 2: population-fq-band2.json "
                            "(598) + extent-adjudicated overlaps-next "
                            "rows probeable as singles",
               "rule": "band-2 rule + fr_extent adjudication",
               "count": len(pop), "functions": pop}
    (DECOMP / args.population).write_text(json.dumps(out_pop, indent=1))
    (DECOMP / args.out).write_text(json.dumps(
        {"adjudications": adjud}, indent=1))
    from collections import Counter
    print("kinds:", Counter(v["kind"] for v in adjud.values()))
    print("probe population:", len(pop),
          f"(598 base - {len(swallowed)} swallowed + "
          f"{len(probe_rows)} adjudicated)")


if __name__ == "__main__":
    main()
