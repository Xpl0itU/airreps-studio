#!/usr/bin/env python3
"""gy_units — Task GY: true-parent hunt for the fragment
population (population-gy.json minus class-(a) rows).

Generalises gd_units: from each fragment span, climb
containers until no container covers the current span:
  1. an already-established GY unit span;
  2. a GC adjudicated span (extent-gc.json);
  3. a census row's own ledger (adjudicated) span;
  4. a Ghidra true body (gc-ghidra-bodies.json);
  5. the nearest preceding census rows whose gen_band
     reachable set closes covering the span (gd method).
The chain top's span is settled by the gd own_span ladder
(try_func at census span, then next-entry bound). Rooting
evidence for the top head is recorded (ledger callers,
call-graph membership, Ghidra entry, prologue decode).
Output: gy-units.json — per row: chain + unit key or
failure; units deduplicated with member lists.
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

import gen_band  # noqa: E402
from gc_extent import try_func  # noqa: E402
import gx_fragment  # noqa: E402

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
    called = set()
    for r in rows:
        called.update(r.get("calls") or [])

    pop = json.loads((CW / "population-gy.json").read_text())["rows"]
    cont = json.loads((CW / "containment-gy.json").read_text())["rows"]
    todo = {a: v for a, v in pop.items()
            if cont[a]["class"] != "a"}

    # container sources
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
    bodies = []
    gh = json.loads(Path("/home/hatch/workspace/airreps/"
                         "ghidra-pilot/gc-ghidra-bodies.json")
                    .read_text())
    gh_entries = set()
    for b in gh:
        gh_entries.add(b["entry"])
        for lo, hi in b["ranges"]:
            bodies.append((lo, hi + 1, b["entry"]))
    bodies.sort()

    def next_row_start(a, k=1):
        i = bisect_right(addrs, a)
        return addrs[i + k - 1] if i + k - 1 < len(addrs) \
            else a + 0x10000

    def census_container(lo, hi):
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
                end, _xc, err = try_func(p, span, md)
                if err is None and end >= hi:
                    return p, end, notes
                if err is not None and "out of span" not in err:
                    notes.append(f"{hx(p)} span {span}: {err}")
                    break
        return None, None, notes

    def own_span(h, size):
        end, _xc, err = try_func(h, size, md)
        if err is None:
            return end, None
        bound = next_row_start(h + size - 1)
        end2, _x2, err2 = try_func(h, bound - h, md)
        if err2 is None and end2 <= bound:
            return end2, None
        return None, f"census span: {err}; bound span: {err2}"

    def prologue_at(a):
        blob = gx_fragment.IMG[a - gx_fragment.FLASH:
                               a - gx_fragment.FLASH + 16]
        for ins in md.disasm(blob, a):
            reads = set()
            for op in ins.operands:
                if op.type == 1 and (op.access & 1):
                    reads.add(gx_fragment.regname(op.reg))
            if ins.mnemonic in ("push", "stmdb") and "lr" in reads:
                return True
            return False
        return False

    units = {}          # key -> {head, span, members[]}
    unit_spans = []     # (lo, hi, key)
    out = {}
    for a_s in sorted(todo, key=lambda s: int(s, 16)):
        a = int(a_s, 16)
        lo, hi = a, a + todo[a_s]["size"]
        chain = [{"head": a_s, "span": [hx(lo), hx(hi)],
                  "via": "self"}]
        notes = []
        for _ in range(10):
            # 1. established GY unit
            hit = None
            for ulo, uhi, key in unit_spans:
                if ulo <= lo and hi <= uhi and ulo != lo:
                    hit = (ulo, uhi, key)
                    break
            if hit:
                lo, hi = hit[0], hit[1]
                chain.append({"head": key.split("+")[0],
                              "span": [hx(lo), hx(hi)],
                              "via": "gy-unit"})
                continue
            # 2. GC adjudicated container
            cont_gc = None
            for glo, ghi, h_s, kind in gc_spans:
                if glo < lo and hi <= ghi:
                    if cont_gc is None or glo > cont_gc[0]:
                        cont_gc = (glo, ghi, h_s, kind)
            if cont_gc:
                lo, hi = cont_gc[0], cont_gc[1]
                chain.append({"head": cont_gc[2],
                              "span": [hx(lo), hx(hi)],
                              "via": cont_gc[3]})
                continue
            # 3. census ledger-span container
            i = bisect_right(addrs, lo) - 1
            cont_led = None
            j = i
            while j >= 0 and addrs[j] >= lo - 8192:
                r = rows[j]
                if r["address"] < lo and \
                        lo + 0 <= r["address"] + r["size"] and \
                        hi <= r["address"] + r["size"]:
                    cont_led = r
                    break
                j -= 1
            if cont_led is not None:
                lo = cont_led["address"]
                hi = lo + cont_led["size"]
                chain.append({"head": hx(lo),
                              "span": [hx(lo), hx(hi)],
                              "via": "ledger-span"})
                continue
            # 4. Ghidra body container
            cont_gh = None
            for blo, bhi, bent in bodies:
                if blo < lo and hi <= bhi:
                    if cont_gh is None or blo > cont_gh[0]:
                        cont_gh = (blo, bhi, bent)
            if cont_gh:
                lo, hi = cont_gh[0], cont_gh[1]
                chain.append({"head": hx(cont_gh[2]),
                              "span": [hx(lo), hx(hi)],
                              "via": "ghidra-body"})
                continue
            # 5. reachable-set container
            head, end, nts = census_container(lo, hi)
            notes.extend(nts)
            if head is None:
                break
            lo, hi = head, end
            chain.append({"head": hx(head),
                          "span": [hx(lo), hx(hi)],
                          "via": "reachable-set"})
        top = chain[-1]["head"]
        t = int(top, 16)
        end, err = own_span(t, hi - t)
        rec = {"chain": chain, "notes": notes,
               "in_region": REGION[0] <= a < REGION[1],
               "rooting": {
                   "caller_count": led[top]["caller_count"]
                   if top in led else None,
                   "in_calls": t in called,
                   "ghidra_entry": t in gh_entries,
                   "prologue_lr": prologue_at(t),
                   "census_row": top in led}}
        if end is not None:
            key = f"{top}+{end - t}"
            rec.update(unit=key, unit_head=top,
                       unit_span=end - t)
            u = units.setdefault(key, {"head": top,
                                       "span": end - t,
                                       "members": []})
            u["members"].append(a_s)
            if all(key != k for _l, _h, k in unit_spans):
                unit_spans.append((t, end, key))
        else:
            rec.update(unit=None, unit_error=err)
        out[a_s] = rec
        print(a_s, "->", rec.get("unit") or "NO UNIT",
              f"chain {len(chain)}", flush=True)
    doc = {"task": "GY", "rows": out, "units": units}
    (CW / "gy-units.json").write_text(json.dumps(doc, indent=1))
    print(f"{len(units)} distinct units for {len(out)} rows; "
          f"{sum(1 for r in out.values() if not r['unit'])} "
          f"without unit")


if __name__ == "__main__":
    main()
