#!/usr/bin/env python3
"""PH-I2 whole-set entry audit for JV4 v7 artefacts A and B.

For every census entry in the S865 CM4 segment, compare the packaged
entry bytes against what the build intended:
  - placed in-span record : its own gated form (region in change_set);
    also flag audited_span > census_span overruns and any census entry
    starting inside the written span.
  - placed relocated record: entry must be a 4-byte B.W thunk to the
    manifest cave; cave write must not contain a census entry start.
  - every other census entry: packaged entry bytes must equal stock,
    unless the entry is a declared change_set region start (NR units,
    hooks, module, ...) or a named contained alternate.
Any non-placed census entry whose entry bytes differ from stock and
which lies strictly inside another record's written region is an
AFFECTED record (the 0x0828f5bc class).

Read-only. Inputs are the jv4 branch artefacts (byte-identical to the
packaged segments: A sha 815cd3b5..., B sha 28310fdb..., stock
cc95be57...; cross-checked against oy-scratch packaged slices).
"""
import json, sys, hashlib
from pathlib import Path

JV4 = Path.home() / "workspace/airreps/ph-scratch/i2/jv4-clone/decomp/cwork/jv4"
DECOMP = JV4.parent.parent
BASE = 0x081CA000

def load(p): return Path(p).read_bytes()
def sha(d): return hashlib.sha256(d).hexdigest()

def bw_target(seg, addr):
    """Decode B.W/BL target at addr (build_segment.thumb_branch_target logic)."""
    off = addr - BASE
    hw = int.from_bytes(seg[off:off+2], "little")
    hw2 = int.from_bytes(seg[off+2:off+4], "little")
    if hw & 0xF800 != 0xF000: return None
    s = (hw >> 10) & 1; j1 = (hw2 >> 13) & 1; j2 = (hw2 >> 11) & 1
    i1 = 1 - (j1 ^ s); i2 = 1 - (j2 ^ s)
    def sext(v, b): return v - (1 << b) if v & (1 << (b-1)) else v
    if hw2 & 0xD000 == 0xD000: kind = "BL"
    elif hw2 & 0xD000 == 0xC000: kind = "BLX"
    elif hw2 & 0xC000 == 0x8000: kind = "B.W"
    else: return None
    imm = (s << 24) | (i1 << 23) | (i2 << 22) | ((hw & 0x3FF) << 12) | ((hw2 & 0x7FF) << 1)
    return kind, addr + 4 + sext(imm, 25)

def audit(name, seg, placed_file, report_file, stock, census, out):
    placed = json.loads(Path(placed_file).read_text())
    report = json.loads(Path(report_file).read_text())
    regions = [(int(r["addr"], 16), r["span"], r["class"]) for r in report["change_set"]]
    regions.sort()
    contained_alt = {int(a, 16) for a in report.get("contained_alternate_entries_not_placed", [])}
    in_span = {int(r["addr"], 16): r for r in placed["in_span"]}
    reloc = {int(r["addr"], 16): r for r in placed["relocated"]}
    rows, affected, notes = [], [], []

    def region_at(a):
        for lo, span, cls in regions:
            if lo <= a < lo + span: return (lo, span, cls)
        return None

    # --- placed in-span: overrun census entries inside the written span
    span_adj = {int(a, 16): (c, s) for a, c, s in report.get("span_adjustments_census_to_section", [])}
    for a, r in sorted(in_span.items()):
        cen = census[a]["size"]
        aud = span_adj.get(a, (cen, cen))[1]
        inside = [v for v in sorted(census) if a < v < a + aud]
        rows.append({"record": hex(a), "kind": "in-span", "census_span": cen,
                     "audited_span": aud, "overrun_B": max(0, aud - cen),
                     "census_entries_inside_written_span": [hex(v) for v in inside],
                     "entry_hw_pkg": seg[a-BASE:a-BASE+2].hex()})
        for v in inside:
            if v not in in_span and v not in reloc and v not in contained_alt:
                affected.append({"record": hex(v), "class": "inside-in-span-written-span",
                                 "owner": hex(a), "owner_audited_span": aud, "owner_census_span": cen})

    # --- placed relocated: thunk decode + cave containment
    for a, r in sorted(reloc.items()):
        cave = int(r["cave"], 16); cspan = r["cave_span"]
        dec = bw_target(seg, a)
        ok = dec is not None and dec[0] == "B.W" and dec[1] == cave
        inside = [v for v in sorted(census) if cave < v < cave + cspan]
        rows.append({"record": hex(a), "kind": "relocated", "cave": hex(cave),
                     "cave_span": cspan, "thunk": seg[a-BASE:a-BASE+4].hex(),
                     "thunk_decodes_to_cave": ok,
                     "census_entries_inside_cave": [hex(v) for v in inside]})
        if not ok:
            affected.append({"record": hex(a), "class": "thunk-mismatch", "detail": str(dec)})
        for v in inside:
            affected.append({"record": hex(v), "class": "inside-cave-write", "owner": hex(a)})

    # --- every census entry: packaged entry bytes vs intended
    region_starts = {lo for lo, _, _ in regions}
    n_checked = 0
    for a in sorted(census):
        if a in in_span or a in reloc: continue
        n_checked += 1
        pkg = seg[a-BASE:a-BASE+4]; stk = stock[a-BASE:a-BASE+4]
        if pkg == stk: continue
        reg = region_at(a)
        if a in region_starts:
            cls = f"own-region-start:{reg[2]}"
            notes.append({"record": hex(a), "class": cls, "pkg": pkg.hex(), "stock": stk.hex()})
        elif a in contained_alt:
            notes.append({"record": hex(a), "class": "contained-alternate (named in report)",
                          "pkg": pkg.hex(), "stock": stk.hex(), "inside_region": hex(reg[0]) if reg else None})
        elif reg:
            affected.append({"record": hex(a), "class": "entry-bytes-differ-inside-foreign-region",
                             "owner": hex(reg[0]), "owner_class": reg[2], "owner_span": reg[1],
                             "pkg_entry4": pkg.hex(), "stock_entry4": stk.hex()})
        else:
            affected.append({"record": hex(a), "class": "entry-bytes-differ-no-region",
                             "pkg_entry4": pkg.hex(), "stock_entry4": stk.hex()})
    out[name] = {"segment_sha256": sha(seg), "placed_total": placed["placed_total"],
                 "in_span": len(in_span), "relocated": len(reloc),
                 "nonplaced_census_entries_checked": n_checked,
                 "placed_rows": rows, "affected": affected, "attributed_notes": notes}
    return out

def main():
    stock = load(JV4 / "segment/segment-stock.bin")
    segA = load(JV4 / "reloc3d/segment-joint.bin")
    segB = load(JV4 / "extended/segment-ext.bin")
    census = {f["address"]: f for f in json.loads((DECOMP / "census-s865.json").read_text())["functions"]}
    out = {"stock_sha256": sha(stock), "census_entries": len(census)}
    audit("A", segA, JV4 / "placed-a.json", JV4 / "reloc3d/report-joint.json", stock, census, out)
    audit("B", segB, JV4 / "placed-b.json", JV4 / "extended/report-ext.json", stock, census, out)
    Path(__file__).with_name("audit-output.json").write_text(json.dumps(out, indent=1))
    for name in ("A", "B"):
        o = out[name]
        print(f"== Artefact {name}: seg sha {o['segment_sha256'][:16]} placed {o['placed_total']} "
              f"({o['in_span']} in-span + {o['relocated']} relocated); "
              f"non-placed census entries checked {o['nonplaced_census_entries_checked']}")
        print(f"   AFFECTED: {len(o['affected'])}")
        for af in o["affected"]: print("   ", json.dumps(af))
        print(f"   attributed notes (own-region/contained-alt): {len(o['attributed_notes'])}")
        ov = [r for r in o["placed_rows"] if r.get("overrun_B")]
        print(f"   in-span records with audited>census overrun: {len(ov)}")
        for r in ov: print("   ", json.dumps(r))

if __name__ == "__main__":
    main()
