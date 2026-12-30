#!/usr/bin/env python3
"""Task OA Tier-1 segment legs (re-derived, not read off the
build report):

  1. Confinement: diff the pilot segment against the
     flag-off segment; every changed byte must lie inside
     (thunk spans ∪ cave spans) — listed in full.
  2. Thunk decode: each thunk's 4 bytes decode (the build's
     own thumb_branch_target) to the record's cave; every
     other byte of each stock span is byte-identical to
     stock, victim entries included.
  3. Reference census re-run on the BUILT segment
     (reference_site_index over the whole image, stock vs
     built): per rescued record, the set of sites targeting
     its span is unchanged; no site targets (entry, entry+4).

Writes segment-legs.json next to this script.
"""
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent.parent
sys.path.insert(0, str(DECOMP / "tools"))
import build_segment as bs  # noqa: E402

BASE = 0x081CA000
_full = {r["entry"]: r for r in
         json.loads((HERE / "tier1-manifest.json").read_text())}
man = {r["entry"]: _full[r["entry"]] for r in
       json.loads((HERE / "verdicts.json").read_text())
       if r["rescued"]}
report = json.loads((HERE / "report-tier1.json").read_text())
placed = {p["addr"]: p for p in report["oa_rescue"]["placed"]}

off = (HERE / "segment-off.bin").read_bytes()
pilot = (HERE / "segment-tier1.bin").read_bytes()
stock_raw = (Path.home() / "workspace" / "airreps" / "firmware" /
             "unpacked_V310.1.865.10_fota.bin.raw").read_bytes()
stock = stock_raw[0xA8000:0xA8000 + len(pilot)]
assert len(off) == len(pilot) == len(stock)

# declared spans: thunks + cave layouts
spans = []
for addr_s, p in placed.items():
    spans.append((int(addr_s, 16), int(addr_s, 16) + 4, "thunk"))
    for _name, at, size in p["layout"]:
        spans.append((int(at, 16), int(at, 16) + size, "cave"))
spans.sort()

# 1. confinement re-derived
diff_ranges = []
i, n = 0, len(pilot)
while i < n:
    if pilot[i] != off[i]:
        j = i
        while j < n and pilot[j] != off[j]:
            j += 1
        diff_ranges.append((BASE + i, BASE + j))
        i = j
    else:
        i += 1
# merge adjacent declared spans before containment (the
# build's own confinement check merges; a diff range may
# straddle the text/rodata seam of one cave layout)
merged = []
for a, b, _k in spans:
    if merged and a <= merged[-1][1]:
        merged[-1][1] = max(merged[-1][1], b)
    else:
        merged.append([a, b])
outside = []
diff_bytes = 0
for s, e in diff_ranges:
    diff_bytes += e - s
    if not any(a <= s and e <= b for a, b in merged):
        outside.append((hex(s), e - s))
confinement = {
    "diff_ranges_vs_flag_off": [[hex(s), e - s] for s, e in
                                 diff_ranges],
    "diff_bytes_total": diff_bytes,
    "declared_spans": [[hex(a), b - a, k] for a, b, k in spans],
    "ranges_outside_declared": outside,
    "confinement_pass": not outside,
}

# 2. thunk decode + span byte identity vs stock
import struct
hws = struct.unpack(f"<{len(pilot) // 2}H",
                    pilot[:len(pilot) // 2 * 2])
thunks = {}
for addr_s, rec in man.items():
    addr = int(addr_s, 16)
    cave = int(rec["cave"], 16)
    tgt = bs.thumb_branch_target(hws, (addr - BASE) // 2, BASE)
    span = rec["census_span"]
    rest_same = pilot[addr - BASE + 4: addr - BASE + span] == \
        stock[addr - BASE + 4: addr - BASE + span]
    thunks[addr_s] = {
        "thunk_bytes": pilot[addr - BASE:addr - BASE + 4].hex(),
        "decoded_target": hex(tgt) if tgt is not None else None,
        "cave": rec["cave"], "target_is_cave": tgt == cave,
        "span_rest_stock_identical": rest_same,
        "census_span": span,
    }

# 3. census re-run: sites targeting each span, stock vs built
def sites_into(seg, lo, hi):
    words, branches = bs.reference_site_index(seg, BASE)
    out = {}
    for tgt in range(lo, hi):
        for srcs in (words.get(tgt, []), words.get(tgt | 1, []),
                     branches.get(tgt, [])):
            if srcs:
                out.setdefault(hex(tgt), []).extend(
                    hex(s) for s in srcs)
    return {k: sorted(set(v)) for k, v in out.items()}

census = {}
for addr_s, rec in man.items():
    addr = int(addr_s, 16)
    hi = addr + rec["census_span"]
    s_stock = sites_into(stock, addr, hi)
    s_built = sites_into(pilot, addr, hi)
    # A site INTO the thunk window (entry, entry+4) would be
    # entered mid-thunk. The word value entry|1 is the Thumb
    # form of the entry itself (an entry site, counted under
    # both keys by sites_into's |1 merge), not an interior
    # target; branch targets are even, so entry+1 can only
    # ever be that word form.
    interior = [t for t in s_built
                if addr < int(t, 16) < addr + 4
                and int(t, 16) != addr + 1]
    # Deltas between the stock and built site sets: a site
    # whose SOURCE lies inside [entry, entry+4) is a linear-
    # decode artefact of the stock head bytes the thunk
    # replaces (its target is inside the span; nothing can
    # enter it, per the window check above). Any other delta
    # is a real census change.
    all_tgts = sorted(set(s_stock) | set(s_built))
    delta_explained, delta_unexplained = [], []
    for t in all_tgts:
        only_stock = sorted(set(s_stock.get(t, []))
                            - set(s_built.get(t, [])))
        only_built = sorted(set(s_built.get(t, []))
                            - set(s_stock.get(t, [])))
        for s in only_stock + only_built:
            row = {"target": t, "site": s,
                   "side": "stock-only" if s in only_stock
                           else "built-only"}
            if addr <= int(s, 16) < addr + 4:
                delta_explained.append(row)
            elif row["side"] == "built-only" and any(
                    a <= int(s, 16) < b for a, b, _k in spans
                    if _k == "cave"):
                # Tier 1, second explained class: the site is
                # an outgoing branch of another rescued port,
                # decoded from its placed cave bytes. In the
                # stock image those cave bytes are the cave
                # fill (no decode, no site); in the built
                # image the port's own control flow is real
                # code and the census sees its branches. The
                # stock site from the caller's own span is
                # unchanged (span bytes after the thunk are
                # stock-identical), so the built image carries
                # both: the stock path and the thunk path.
                row["explained"] = "relocated-port-outgoing-site"
                delta_explained.append(row)
            else:
                delta_unexplained.append(row)
    census[addr_s] = {
        "stock_sites": s_stock, "built_sites": s_built,
        "sites_unchanged": s_stock == s_built,
        "delta_explained_head_decode": delta_explained,
        "delta_unexplained": delta_unexplained,
        "targets_inside_thunk_window": interior,
    }

out = {"confinement": confinement, "thunks": thunks,
       "census_rerun": census}
(HERE / "segment-legs.json").write_text(json.dumps(out, indent=1))
print("confinement_pass", confinement["confinement_pass"],
      "diff_bytes", diff_bytes, "ranges", len(diff_ranges))
for a, t in thunks.items():
    print(a, "target_is_cave", t["target_is_cave"],
          "rest_stock", t["span_rest_stock_identical"])
for a, c in census.items():
    print(a, "sites_unchanged", c["sites_unchanged"],
          "explained", len(c["delta_explained_head_decode"]),
          "UNEXPLAINED", c["delta_unexplained"],
          "thunk_window_targets",
          c["targets_inside_thunk_window"])
