#!/usr/bin/env python3
"""OW-ENUM merge: static sites x dynamic harvest x boot histogram.

Post-processing / aggregation only (Python) — no gate adjudication
happens here; the harvest itself ran on the repo's JS CM4 emulator,
the same core the pinned trace-prof histogram came from.

Cross-check leg: a site counts as exercised by the harvest iff its
hit count > 0; independently, a site counts as exercised by the
pinned histogram iff its PC is a key of trace-prof-cm4-hist.json's
pcs. The two sets must be identical — the harvest replays the same
deterministic trajectory (last-discovery chunk and boot-path
instruction total are also checked).
"""
import bisect, csv, json
from collections import Counter
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = Path.home() / "workspace/airreps/ow-wt"
BASE, SEG_END = 0x081CA000, 0x08367000

sites_doc = json.loads((HERE / "ow_sites.json").read_text())
harv = json.loads((HERE / "ow_harvest.json").read_text())
hist = json.loads((ROOT / "decomp/cwork/trace-prof-cm4-hist.json").read_text())
census = json.loads((ROOT / "decomp/census-s865.json").read_text())["functions"]
spans = sorted((r["address"], r["address"] + r["size"]) for r in census if r["size"] > 0)
starts = [s[0] for s in spans]
entry_set = set(starts)

def classify(t):
    """Target classification: census entry / census interior /
    in-segment non-census (data or unmodelled code) / RAM / outside."""
    a = t & ~1
    if a in entry_set:
        return "census_entry"
    i = bisect.bisect_right(starts, a) - 1
    if i >= 0 and spans[i][0] <= a < spans[i][1]:
        return "census_interior"
    if BASE <= a < SEG_END:
        return "segment_non_census"
    if 0x14000000 <= a < 0x15000000 or 0x20000000 <= a < 0x20100000 or 0x04000000 <= a < 0x05000000:
        return "ram"
    return "outside_image"

hist_pcs = {int(k, 16) for k in hist["pcs"]}
harv_sites = harv["sites"]

rows, exercised_hist, exercised_harv = [], set(), set()
tgt_class_counter = Counter()
reached_entries = set()
multi, single = 0, 0
for s in sites_doc["sites"]:
    pc, cls = s["pc"], s["class"]
    h = harv_sites.get(hex(pc)) if cls != "POP_PC" else None
    hits = h["hits"] if h else 0
    targets = h["targets"] if h else {}
    if pc in hist_pcs and cls != "POP_PC":
        exercised_hist.add(pc)
    if hits:
        exercised_harv.add(pc)
        if len(targets) > 1: multi += 1
        elif len(targets) == 1: single += 1
    tcls = {}
    for t, n in targets.items():
        c = classify(int(t, 16))
        tcls[t] = c
        tgt_class_counter[c] += 1
        if c == "census_entry":
            reached_entries.add(int(t, 16) & ~1)
    rows.append({"pc": hex(pc), "class": cls, "text": s["text"],
                 "exercised": bool(hits), "hits": hits,
                 "n_targets": len(targets),
                 "targets": ";".join(f"{t}:{tcls[t]}x{n}" for t, n in sorted(targets.items()))})

with open(HERE / "ow_dataset.csv", "w", newline="") as f:
    w = csv.DictWriter(f, fieldnames=list(rows[0]))
    w.writeheader(); w.writerows(rows)

headline = [r for r in rows if r["class"] != "POP_PC"]
by_class = {}
for cls in sorted({r["class"] for r in headline}):
    sub = [r for r in headline if r["class"] == cls]
    by_class[cls] = {"sites": len(sub), "exercised": sum(r["exercised"] for r in sub)}
summary = {
    "segment_sha256": sites_doc["segment_sha256"],
    "census_records": len(spans),
    "headline_sites_total": len(headline),
    "pop_pc_separate": len(rows) - len(headline),
    "by_class": by_class,
    "exercised_sites": len(exercised_harv),
    "exercised_single_target": single,
    "exercised_multi_target": multi,
    "target_class_counts_distinct_pairs": dict(tgt_class_counter),
    "census_entries_reached_as_computed_target": len(reached_entries),
    "census_records_total": len(spans),
    "crosscheck_hist_vs_harvest_exercised_equal": exercised_hist == exercised_harv,
    "crosscheck_hist_only": sorted(hex(x) for x in exercised_hist - exercised_harv),
    "crosscheck_harvest_only": sorted(hex(x) for x in exercised_harv - exercised_hist),
    "harvest_total_insns_260_chunks": harv["total_insns"],
    "harvest_last_discovery_chunk": harv["last_discovery_chunk"],
    "hist_boot_path_insns": hist["boot_path_insns"],
    "hist_boot_path_chunks": hist["idle"]["boot_path_chunks"],
    "hist_run_distinct_pcs": hist["idle"]["run_distinct_pcs"],
    "harvest_distinct_pcs": harv["distinct_pcs"],
}
(HERE / "ow_summary.json").write_text(json.dumps(summary, indent=1))
print(json.dumps(summary, indent=1))
# examples for the report
ex = [r for r in headline if r["exercised"]]
print("\nexercised examples:")
for r in ex[:15]: print(" ", r["pc"], r["class"], r["text"], "hits", r["hits"], "->", r["targets"][:110])
unex = [r for r in headline if not r["exercised"]]
print("unexercised examples:")
for r in unex[:10]: print(" ", r["pc"], r["class"], r["text"])
print("reached entries sample:", sorted(hex(x) for x in reached_entries)[:10])
