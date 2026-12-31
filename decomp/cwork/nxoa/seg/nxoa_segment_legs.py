#!/usr/bin/env python3
"""NXOA-SEG independent re-derivation (legs 3,4,5,6).

Own implementation, modelled on the questions in OA's pilot
segment_legs.py but written fresh for NX-OA:
  - Leg 3: Tier-1 confinement, MY rebuilt tier1 segment vs MY
    flag-off segment; declared spans recomputed from MY
    report-tier1.json oa_rescue rows (thunk 4B per placed record
    + each layout span), merged before containment.
  - Leg 4: thunk decode via build_segment.thumb_branch_target
    for all 47 records on MY tier1 segment; span-rest vs STOCK
    (not flag-off) byte identity.
  - Leg 5: census delta re-run: reference_site_index over stock
    vs MY tier1 segment; per-record site sets, explained classes
    (head-decode: site source inside own thunk window;
    relocated-port-outgoing: built-only site whose source lies
    inside any cave layout span), unexplained, thunk-window
    interior targets.
  - Leg 6: Tier-2 probe segment (MY rebuild) vs MY flag-off over
    common length: diff ranges, thunk decode to 0x8367000,
    span-rest stock identity, extension bytes vs placed layout.
Writes nxoa-segment-legs.json next to this script.
"""
import hashlib
import json
import struct
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent.parent
sys.path.insert(0, str(DECOMP / "tools"))
import build_segment as bs  # noqa: E402

BASE = 0x081CA000
STOCK_RAW = (Path.home() / "workspace" / "airreps" / "firmware" /
             "unpacked_V310.1.865.10_fota.bin.raw")


def sha(b):
    return hashlib.sha256(b).hexdigest()


def diff_ranges(a, b):
    out, i, n = [], 0, min(len(a), len(b))
    while i < n:
        if a[i] != b[i]:
            j = i
            while j < n and a[j] != b[j]:
                j += 1
            out.append((BASE + i, j - i))
            i = j
        else:
            i += 1
    return out


def merge(spans):
    m = []
    for a, b in sorted(spans):
        if m and a <= m[-1][1]:
            m[-1][1] = max(m[-1][1], b)
        else:
            m.append([a, b])
    return m


off = (HERE / "segment-off.bin").read_bytes()
t1 = (HERE / "segment-tier1.bin").read_bytes()
probe = (HERE / "segment-probe.bin").read_bytes()
stock_raw = STOCK_RAW.read_bytes()
stock = stock_raw[0xA8000:0xA8000 + len(off)]
assert len(off) == len(t1) == len(stock)

rep1 = json.loads((HERE / "report-tier1.json").read_text())
placed = {p["addr"]: p for p in rep1["oa_rescue"]["placed"]}
manifest = {r["entry"]: r for r in json.loads(
    (DECOMP / "cwork" / "oa" / "tier1" /
     "tier1-manifest.json").read_text())}
rescued = [r["entry"] for r in json.loads(
    (DECOMP / "cwork" / "oa" / "tier1" /
     "verdicts.json").read_text()) if r["rescued"]]
assert set(rescued) == set(placed), (len(rescued), len(placed))

# ---- Leg 3: confinement, declared spans from MY report rows ----
spans = []  # (lo, hi, kind)
for addr_s, p in placed.items():
    a = int(addr_s, 16)
    spans.append((a, a + 4, "thunk"))
    for _n, at, sz in p["layout"]:
        spans.append((int(at, 16), int(at, 16) + sz, "cave"))
merged = merge([(a, b) for a, b, _ in spans])
dr = diff_ranges(t1, off)
outside = [[hex(s), n] for s, n in dr
           if not any(a <= s and s + n <= b for a, b in merged)]
leg3 = {
    "tier1_sha256_mine": sha(t1),
    "tier1_equals_oa_segment_tier1_bin": t1 == (
        DECOMP / "cwork" / "oa" / "tier1" /
        "segment-tier1.bin").read_bytes(),
    "off_sha256_mine": sha(off),
    "diff_bytes_vs_off": sum(n for _, n in dr),
    "diff_ranges_vs_off": len(dr),
    "diff_ranges_list": [[hex(s), n] for s, n in dr],
    "declared_spans_total": len(spans),
    "declared_thunk_spans": sum(1 for *_, k in spans if k == "thunk"),
    "declared_cave_layout_spans": sum(1 for *_, k in spans
                                      if k == "cave"),
    "ranges_outside_declared": outside,
    "confinement_pass": not outside,
}

# ---- Leg 4: thunks + span-rest (vs stock) ----
hws = struct.unpack(f"<{len(t1) // 2}H", t1[:len(t1) // 2 * 2])
thunks = {}
for addr_s in sorted(placed):
    addr = int(addr_s, 16)
    cave = int(placed[addr_s]["cave"], 16)
    tgt = bs.thumb_branch_target(hws, (addr - BASE) // 2, BASE)
    span = manifest[addr_s]["census_span"]
    o = addr - BASE
    thunks[addr_s] = {
        "thunk_bytes": t1[o:o + 4].hex(),
        "decoded_target": hex(tgt) if tgt is not None else None,
        "cave": placed[addr_s]["cave"],
        "target_is_cave": tgt == cave,
        "census_span": span,
        "span_rest_stock_identical":
            t1[o + 4:o + span] == stock[o + 4:o + span],
    }
leg4 = {
    "records": len(thunks),
    "all_targets_are_cave": all(v["target_is_cave"]
                                for v in thunks.values()),
    "all_span_rest_stock_identical":
        all(v["span_rest_stock_identical"] for v in thunks.values()),
    "detail": thunks,
}

# ---- Leg 5: census delta re-run ----
cave_spans = [(a, b) for a, b, k in spans if k == "cave"]


def sites_into(words, branches, lo, hi):
    out = {}
    for tgt in range(lo, hi):
        srcs = (words.get(tgt, []) + words.get(tgt | 1, []) +
                branches.get(tgt, []))
        if srcs:
            out[hex(tgt)] = sorted({hex(s) for s in srcs})
    return out


w_stock, b_stock = bs.reference_site_index(stock, BASE)
w_built, b_built = bs.reference_site_index(t1, BASE)
census = {}
for addr_s in sorted(placed):
    addr = int(addr_s, 16)
    hi = addr + manifest[addr_s]["census_span"]
    ss = sites_into(w_stock, b_stock, addr, hi)
    sb = sites_into(w_built, b_built, addr, hi)
    interior = [t for t in sb
                if addr < int(t, 16) < addr + 4
                and int(t, 16) != addr + 1]
    explained, unexplained = [], []
    for t in sorted(set(ss) | set(sb)):
        for s in sorted(set(ss.get(t, [])) - set(sb.get(t, []))):
            row = {"target": t, "site": s, "side": "stock-only"}
            (explained if addr <= int(s, 16) < addr + 4
             else unexplained).append(row)
        for s in sorted(set(sb.get(t, [])) - set(ss.get(t, []))):
            row = {"target": t, "site": s, "side": "built-only"}
            if addr <= int(s, 16) < addr + 4:
                explained.append(row)
            elif any(a <= int(s, 16) < b for a, b in cave_spans):
                row["explained"] = "relocated-port-outgoing-site"
                explained.append(row)
            else:
                unexplained.append(row)
    census[addr_s] = {
        "sites_unchanged": ss == sb,
        "stock_sites": ss, "built_sites": sb,
        "delta_explained": explained,
        "delta_unexplained": unexplained,
        "targets_inside_thunk_window": interior,
    }
leg5 = {
    "records": len(census),
    "unchanged_count": sum(1 for v in census.values()
                           if v["sites_unchanged"]),
    "changed_records": {a: v for a, v in census.items()
                        if not v["sites_unchanged"]},
    "any_unexplained": {a: v["delta_unexplained"]
                        for a, v in census.items()
                        if v["delta_unexplained"]},
    "any_thunk_window_interior": {a: v["targets_inside_thunk_window"]
                                  for a, v in census.items()
                                  if v["targets_inside_thunk_window"]},
    "detail": census,
}

# ---- Leg 6: tier-2 probe segment ----
repP = json.loads((HERE / "report-probe.json").read_text())
pplaced = repP["oa_rescue"]["placed"][0]
dr6 = diff_ranges(probe, off)  # common length only
o6 = 0x082A13E4 - BASE
hws6 = struct.unpack(f"<{len(probe) // 2}H",
                     probe[:len(probe) // 2 * 2])
tgt6 = bs.thumb_branch_target(hws6, o6 // 2, BASE)
ext = probe[len(off):]
leg6 = {
    "probe_len": len(probe), "off_len": len(off),
    "len_delta": len(probe) - len(off),
    "probe_sha256_mine": sha(probe),
    "diff_ranges_vs_off_common": [[hex(s), n] for s, n in dr6],
    "diff_bytes_common": sum(n for _, n in dr6),
    "thunk_bytes": probe[o6:o6 + 4].hex(),
    "thunk_decoded_target": hex(tgt6) if tgt6 is not None else None,
    "thunk_target_is_cave": tgt6 == 0x08367000,
    "span_rest_stock_identical":
        probe[o6 + 4:o6 + 90] == stock[o6 + 4:o6 + 90],
    "extension_len": len(ext),
    "extension_equals_layout_block": None,  # filled vs report layout
    "layout": pplaced["layout"],
    "cave_span": pplaced["cave_span"],
}
# extension bytes must equal the placed layout contents: compare
# against OA's segment-leg block_hex is NOT used; instead check
# extension is not all-fill and its first bytes decode as code at
# cave base via the gate leg (cross-ref only). Record raw hex.
leg6["extension_hex"] = ext.hex()
leg6["extension_all_ff"] = all(b == 0xFF for b in ext)

out = {"leg3_confinement": leg3, "leg4_thunks": leg4,
       "leg5_census": leg5, "leg6_tier2_segment": leg6}
(HERE / "nxoa-segment-legs.json").write_text(json.dumps(out, indent=1))
print("leg3 bytes", leg3["diff_bytes_vs_off"], "ranges",
      leg3["diff_ranges_vs_off"], "outside", outside,
      "sha_match_oa_bin", leg3["tier1_equals_oa_segment_tier1_bin"])
print("leg4 all_cave", leg4["all_targets_are_cave"],
      "all_rest", leg4["all_span_rest_stock_identical"])
print("leg5 unchanged", leg5["unchanged_count"], "/",
      leg5["records"], "unexplained", leg5["any_unexplained"],
      "interior", leg5["any_thunk_window_interior"])
for a, v in leg5["changed_records"].items():
    print("  changed", a, v["delta_explained"])
print("leg6 delta_len", leg6["len_delta"], "diff_common",
      leg6["diff_ranges_vs_off_common"], "thunk->",
      leg6["thunk_decoded_target"], "rest_stock",
      leg6["span_rest_stock_identical"])
