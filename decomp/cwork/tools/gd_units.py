#!/usr/bin/env python3
"""gd_units — Task GD: containing-unit hunt for the 45
fragment-exit-state parents.

GC settled each FW fragment's parent one level up (nearest
preceding census row whose gen_band reachable set covers the
fragment). GD convicted 45 of those parents as fragments
themselves (exit diffs confined to candidate-restored
r4-r11, SP/memory equal, no restoring return in span), so
the same search iterates: treat the parent's span as the
fragment and walk up until a head's reachable set closes
over the whole chain and no preceding row's reachable set
covers that head, or the search fails.

Method mirrors gc_extent exactly: candidate containers are
GC's adjudicated unit/single spans first, then the nearest
3 preceding census rows within 8192 B, span ladder
[max(census size, span_end - cand), next-entry bound];
gen_band.Func's reachable set is the evidence.

Output: cwork/gd-units.json — per parent: the chain walked,
the unit candidate (head, span, kind) or the failure;
units deduplicated.
Run with the decomp-tools venv python."""
import json
import sys
from bisect import bisect_right
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))

import gen_band  # noqa: E402
from gc_extent import try_func  # noqa: E402

CW = DECOMP / "cwork"
REGION = (0x08313424, 0x083394e0)


def hx(a):
    return f"0x{a:08x}"


def main():
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, \
        CS_MODE_MCLASS
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True

    led = json.loads((DECOMP / "ledger.json").read_text())
    rows = sorted(led.values(), key=lambda r: r["address"])
    addrs = [r["address"] for r in rows]
    idx = {r["address"]: i for i, r in enumerate(rows)}

    def next_row_start(a, k=1):
        i = bisect_right(addrs, a)
        return addrs[i + k - 1] if i + k - 1 < len(addrs) \
            else a + 0x10000

    # GC adjudicated spans as ready-made containers
    ext = json.loads((CW / "extent-gc.json").read_text())
    gc_spans = []
    for h_s, rec in ext["units"].items():
        if rec.get("adjudicated_span"):
            gc_spans.append((int(h_s, 16),
                             int(h_s, 16) + rec["adjudicated_span"],
                             h_s, "gc-unit"))
    for a_s, rec in ext["rows"].items():
        if rec.get("adjudicated_span"):
            gc_spans.append((int(a_s, 16),
                             int(a_s, 16) + rec["adjudicated_span"],
                             a_s, "gc-single"))
    gc_spans.sort()

    def census_container(lo, hi):
        """Nearest preceding census row whose reachable set
        closes covering [lo, hi); -> (head, end, notes)."""
        i = idx.get(lo)
        if i is None:
            i = bisect_right(addrs, lo) - 1
        cands = []
        j = i - 1
        while j >= 0 and len(cands) < 3 and addrs[j] >= lo - 8192:
            cands.append(addrs[j])
            j -= 1
        notes = []
        for p in cands:
            bound = next_row_start(hi - 1)
            for span in (max(led[hx(p)]["size"], hi - p),
                         bound - p):
                if span <= 0:
                    continue
                end, ext_calls, err = try_func(p, span, md)
                if err is None and end >= hi:
                    return p, end, notes
                if err is not None and "out of span" not in err:
                    notes.append(f"{hx(p)} span {span}: {err}")
                    break
        return None, None, notes

    def own_span(h, size):
        """The head's own closing reachable span (ladder:
        census span, then next-entry bound)."""
        end, _, err = try_func(h, size, md)
        if err is None:
            return end, None
        bound = next_row_start(h + size - 1)
        end2, _, err2 = try_func(h, bound - h, md)
        if err2 is None and end2 <= bound:
            return end2, None
        return None, f"census span: {err}; bound span: {err2}"

    gc = json.loads((CW / "adjudication-gc.json").read_text())
    cls = json.loads((CW / "gd-classify.json").read_text())
    parents = sorted(a for a, r in cls.items()
                     if r["class"] == "fragment-exit-state")
    out = {"parents": {}, "units": {}}
    for p_s in parents:
        p = int(p_s, 16)
        lo, hi = p, p + led[p_s]["size"]
        chain = [{"head": p_s, "span": [hx(lo), hx(hi)],
                  "via": "self"}]
        notes = []
        for _ in range(8):
            # GC adjudicated container?
            cont = None
            for glo, ghi, h_s, kind in gc_spans:
                if glo < lo and hi <= ghi:
                    if cont is None or glo > cont[0]:
                        cont = (glo, ghi, h_s, kind)
            if cont is not None:
                lo, hi = cont[0], cont[1]
                chain.append({"head": cont[2], "span":
                              [hx(lo), hx(hi)], "via": cont[3]})
                continue
            head, end, nts = census_container(lo, hi)
            notes.extend(nts)
            if head is None:
                break
            lo, hi = head, end
            chain.append({"head": hx(head),
                          "span": [hx(lo), hx(hi)],
                          "via": "reachable-set"})
        # the chain top is the unit candidate; settle its span
        top = chain[-1]["head"]
        t = int(top, 16)
        end, err = own_span(t, hi - t)
        rec = {"chain": chain, "notes": notes,
               "fragment": gc[p_s].get("gc_fragment"),
               "in_region": REGION[0] <= p < REGION[1]}
        if end is not None:
            key = f"{top}+{end - t}"
            rec.update(unit=key, unit_head=top,
                       unit_span=end - t)
            u = out["units"].setdefault(
                key, {"head": top, "span": end - t,
                      "members": []})
            u["members"].append(p_s)
        else:
            rec.update(unit=None, unit_error=err)
        out["parents"][p_s] = rec
        print(p_s, "->", rec.get("unit") or
              f"NO UNIT ({err})", f"chain {len(chain)}",
              flush=True)
    (CW / "gd-units.json").write_text(json.dumps(out, indent=1))
    print(f"{len(out['units'])} distinct units for "
          f"{len(parents)} parents")


if __name__ == "__main__":
    main()
