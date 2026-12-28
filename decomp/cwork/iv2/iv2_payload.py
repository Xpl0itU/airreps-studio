#!/usr/bin/env python3
"""iv2_payload — build adjudication-iv2.json + keep-stats from the
iv2 tables. Mirrors Task IV batch 1's payload shape. Run after all
four chunk tables hold decisions."""
import json, re, sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
SRC = DECOMP / "src" / "rust"

def unsafe_stats(text):
    """Count unsafe blocks and the source lines inside them by
    brace matching from each `unsafe {` / `unsafe{` opener."""
    blocks = 0
    lines_inside = 0
    lines = text.splitlines()
    i = 0
    while i < len(lines):
        if re.search(r"\bunsafe\s*\{", lines[i]):
            blocks += 1
            depth = 0
            j = i
            while j < len(lines):
                depth += lines[j].count("{") - lines[j].count("}")
                if j > i:
                    lines_inside += 1
                j += 1
                if depth <= 0:
                    break
            i = j
        else:
            i += 1
    return blocks, lines_inside

def main():
    tables = []
    for n in (1, 2, 3, 4):
        p = HERE / "tables" / f"table-b{n}.json"
        tables += json.loads(p.read_text())["rows"]
    sel = {}
    chunk_of = {}
    for n in (1, 2, 3, 4):
        for rec in json.loads((HERE / f"sel-b{n}.json").read_text()):
            sel[rec["address"]] = rec
            chunk_of[rec["address"]] = n
    payload = {}
    stats = {}
    for row in sorted(tables, key=lambda r: r["address"]):
        if row.get("decision") != "keep":
            continue
        addr = row["address"]
        rec = sel[addr]
        base, var = row["baseline"], row["variant"]
        before = (HERE / "before" / f"{row['base_symbol']}.rs").read_text()
        after = (HERE / "variants" / f"{row['var_symbol']}.rs").read_text()
        bb, bl = unsafe_stats(before)
        ab, al = unsafe_stats(after)
        stats[addr] = {
            "base_symbol": row["base_symbol"],
            "var_symbol": row["var_symbol"],
            "unsafe_before": [bb, bl],
            "unsafe_after": [ab, al],
            "delta_text_bytes": row["delta_text_bytes"],
            "baseline_text": base["cand_text_bytes"],
            "variant_text": var["cand_text_bytes"],
        }
        standard = (
            "idiom standard v2 (docs/rust-idiom-standard.md)"
            if chunk_of[addr] >= 3
            else "the batch-1 quality bar (pre-v2; idiom standard v2 "
            "landed mid-batch and the v2 pass revisits this record)")
        verdict = (
            "PROMOTE C-semantic: standing restated under Task IV batch 2 "
            f"Rust quality refactor to {standard} (fw-opt route via "
            "fw_opt_driver_rs.py, "
            f"chain recipe {rec['build']}; candidate compiler rustc "
            "1.100.1, target thumbv7em-none-eabi, opt-level=s, "
            "target-cpu=cortex-m4): refactored port holds the current "
            "port's freshly measured standing exactly "
            f"(baseline {base['verdict']} {base['comparable']}/"
            f"{base['failures']} {base['blocks_covered']}/"
            f"{base['blocks_total']}; variant {var['verdict']} "
            f"{var['comparable']}/{var['failures']} "
            f"{var['blocks_covered']}/{var['blocks_total']}); "
            f"unsafe blocks {bb} -> {ab}, lines inside unsafe "
            f"{bl} -> {al}; source is the Task IV batch 2 refactor of "
            f"the {rec['tranche']} Rust port")
        payload[addr] = {
            "census_row": True,
            "source": f"src/rust/{row['var_symbol']}.rs",
            "verdict": verdict,
        }
    out = DECOMP / "cwork" / "adjudication-iv2.json"
    out.write_text(json.dumps(payload, indent=1) + "\n")
    (HERE / "keep-stats.json").write_text(json.dumps(stats, indent=1) + "\n")
    print(f"payload rows: {len(payload)} -> {out}")

if __name__ == "__main__":
    main()
