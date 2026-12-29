#!/usr/bin/env python3
"""lb_analyse — Task LB aggregation: IU snapshot 2.

Same aggregation as iu_analyse (snapshot 1) over
cwork/lb/lb-rows.jsonl -> cwork/lb/lb-benchmarks.json,
plus the snapshot-1 comparison block: snapshot 1's
distribution recomputed from cwork/iu/iu-rows.jsonl,
band movement over the records tabled in both
snapshots, and the named-class deltas (frame-zero
family share, class-C pair, class-D five, snapshot 1's
quarantined pair). All figures are recomputed from the
rows files; nothing is copied from RESULTS-IU prose.
"""
import json
import statistics
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
LB = DECOMP / "cwork" / "lb"
IU = DECOMP / "cwork" / "iu"
OUT = LB / "lb-benchmarks.json"

BANDS = ("lt_0.95", "0.95_1.05", "1.05_1.25", "gt_1.25")


def pct(sorted_vals, q):
    if not sorted_vals:
        return None
    i = (len(sorted_vals) - 1) * q
    lo = int(i)
    hi = min(lo + 1, len(sorted_vals) - 1)
    return round(sorted_vals[lo] + (sorted_vals[hi] -
                                    sorted_vals[lo]) * (i - lo), 4)


def band_of(x):
    if x < 0.95:
        return "lt_0.95"
    if x <= 1.05:
        return "0.95_1.05"
    if x <= 1.25:
        return "1.05_1.25"
    return "gt_1.25"


def dist_of(table):
    ratios = sorted(t["ratio_rs_over_c"] for t in table)
    bands = {b: 0 for b in BANDS}
    for x in ratios:
        bands[band_of(x)] += 1
    tot_c = sum(t["c_insns"] for t in table)
    tot_r = sum(t["rs_insns"] for t in table)
    tot_cb = sum(t["c_text_bytes"] for t in table)
    tot_rb = sum(t["rs_text_bytes"] for t in table)
    fam = [t for t in table
           if 0.66 <= t["ratio_rs_over_c"] <= 0.76]
    return {
        "records": len(ratios),
        "min": ratios[0] if ratios else None,
        "p25": pct(ratios, 0.25),
        "median": round(statistics.median(ratios), 4)
            if ratios else None,
        "p75": pct(ratios, 0.75),
        "max": ratios[-1] if ratios else None,
        "bands": bands,
        "total_c_insns": tot_c,
        "total_rs_insns": tot_r,
        "total_ratio": round(tot_r / tot_c, 4) if tot_c
            else None,
        "total_c_text_bytes": tot_cb,
        "total_rs_text_bytes": tot_rb,
        "total_text_delta_bytes": tot_rb - tot_cb,
        "frame_family": {
            "records": len(fam),
            "c_insns": sum(t["c_insns"] for t in fam),
            "c_insns_share": round(
                sum(t["c_insns"] for t in fam) / tot_c, 4)
                if tot_c else None,
            "rs_insns": sum(t["rs_insns"] for t in fam),
            "ratio": round(
                sum(t["rs_insns"] for t in fam) /
                sum(t["c_insns"] for t in fam), 4)
                if fam else None,
        },
    }


def load_rows(path):
    latest = {}
    for ln in path.read_text().splitlines():
        if ln.strip():
            r = json.loads(ln)
            latest[r["address"]] = r
    return latest


def table_of(latest, port_tranche):
    table = []
    for r in latest.values():
        if r["status"] != "done":
            continue
        table.append({
            "address": r["address"],
            "port_tranche": port_tranche.get(r["address"]),
            "orig_span_bytes": r["size"],
            "build": r["build"],
            "rs_symbol": r["rs_symbol"],
            "cases": r["cases_intersection"],
            "orig_insns": r["orig_insns"],
            "c_insns": r["c_insns"],
            "rs_insns": r["rs_insns"],
            "ratio_rs_over_c": r["ratio"],
            "c_text_bytes": r["c_text_bytes"],
            "rs_text_bytes": r["rs_text_bytes"],
            "text_delta_bytes": r["rs_text_bytes"] -
                r["c_text_bytes"],
            "blocks_covered": r["blocks_covered"],
            "blocks_total": r["blocks_total"],
            "touched_by": r.get("touched_by", []),
            "table_check": r.get("table_check", []),
        })
    return sorted(table, key=lambda x: x["address"])


def main():
    port_tranche = {}
    for name, tag in (("adjudication-ir.json", "IR"),
                      ("adjudication-ir2.json", "IR2"),
                      ("adjudication-ir3.json", "IR3"),
                      ("adjudication-ir4.json", "IR4"),
                      ("adjudication-ir5.json", "IR5"),
                      ("adjudication-ir6.json", "IR6")):
        p = json.loads(
            (DECOMP / "cwork" / name).read_text())
        for a in p.get("adjudications", p).keys():
            port_tranche[a] = tag
    latest = load_rows(LB / "lb-rows.jsonl")
    table = table_of(latest, port_tranche)
    failed = [r for r in latest.values()
              if r["status"] == "validation-failed"]
    errors = [r for r in latest.values()
              if r["status"] == "error"]
    comp = {}
    for t in table:
        comp[t["port_tranche"]] = \
            comp.get(t["port_tranche"], 0) + 1

    s1_latest = load_rows(IU / "iu-rows.jsonl")
    s1_table = table_of(s1_latest, port_tranche)
    s1 = {t["address"]: t for t in s1_table}
    s2 = {t["address"]: t for t in table}
    both = sorted(set(s1) & set(s2))
    movement = {a: {b: 0 for b in BANDS} for a in BANDS}
    for a in both:
        movement[band_of(s1[a]["ratio_rs_over_c"])][
            band_of(s2[a]["ratio_rs_over_c"])] += 1
    named = {}
    for a in ("0x0828ca60", "0x08294d14",          # class C
              "0x081f4838", "0x082e28c4", "0x0820f2dc",
              "0x08210a60", "0x08266534",          # class D
              "0x082ee9f8", "0x0835ead4"):         # snap1 quarantine
        named[a] = {
            "snap1_ratio": s1_latest.get(a, {}).get("ratio"),
            "snap1_status": s1_latest.get(a, {}).get("status"),
            "snap2_ratio": s2.get(a, {}).get(
                "ratio_rs_over_c"),
            "snap2_status": latest.get(a, {}).get("status"),
        }
    comparison = {
        "snapshot1_distribution": dist_of(s1_table),
        "snapshot2_distribution": dist_of(table),
        "records_tabled_in_both": len(both),
        "band_movement_snap1_to_snap2": movement,
        "named_records": named,
    }
    out = {
        "tool": "lb_analyse",
        "provenance": "EMULATOR numbers: executed-"
                      "instruction counts under Unicorn "
                      "(ae2run daemon, counting build), "
                      "over the formed case corpus. NOT "
                      "hardware cycles: no CM4 pipeline, "
                      "flash wait-state, or bus timing is "
                      "modelled. Read every figure in this "
                      "file under that label.",
        "population": f"{len(table)} measured records "
                      f"(per-record source-tranche "
                      f"composition in 'composition')",
        "composition": comp,
        "metric": "EMULATOR metric: in-span executed "
                  "instructions under Unicorn/ae2run over "
                  "the formed case corpus (per-record "
                  "case-key intersection of the C and "
                  "Rust legs). Instruction counts are "
                  "not hardware cycles.",
        "distribution": dist_of(table),
        "comparison": comparison,
        "records": table,
        "outliers_high": [t for t in table
                          if t["ratio_rs_over_c"] > 1.25],
        "outliers_low": [t for t in table
                         if t["ratio_rs_over_c"] < 0.85],
        "validation_failed": [
            {"address": r["address"],
             "validation": r["validation"]} for r in failed],
        "errors": [
            {"address": r["address"],
             "error": r.get("error")} for r in errors],
    }
    OUT.write_text(json.dumps(out, indent=1) + "\n")
    print(json.dumps(out["distribution"], indent=1))
    print(json.dumps(comparison, indent=1))
    print(f"validation-failed: {len(failed)}, "
          f"errors: {len(errors)}")


if __name__ == "__main__":
    main()
