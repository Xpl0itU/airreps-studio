#!/usr/bin/env python3
"""iu_analyse — Task IU aggregation over iu-rows.jsonl.

Emits decomp/cwork/iu-benchmarks.json: the per-record
table (address, sizes, per-leg totals over the case
intersection, ratio) for every validation-clean record,
the ratio distribution (min/p25/median/p75/max + band
counts), validation-failed and error rows listed
separately (never silently dropped), and the outlier
lists (ratio > 1.25 and ratio < 0.85) for the cause
investigation in RESULTS-IU. All figures are recomputed
from the rows file; per-case detail stays in the rows
and in cwork/iu/cap/ captures.
"""
import json
import statistics
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
IU = DECOMP / "cwork" / "iu"
OUT = DECOMP / "cwork" / "iu-benchmarks.json"


def pct(sorted_vals, q):
    if not sorted_vals:
        return None
    i = (len(sorted_vals) - 1) * q
    lo = int(i)
    hi = min(lo + 1, len(sorted_vals) - 1)
    return round(sorted_vals[lo] + (sorted_vals[hi] -
                                    sorted_vals[lo]) * (i - lo), 4)


def main():
    rows = [json.loads(ln) for ln in
            (IU / "iu-rows.jsonl").read_text().splitlines()
            if ln.strip()]
    latest = {}
    for r in rows:
        latest[r["address"]] = r
    good, failed, errors = [], [], []
    for r in latest.values():
        if r["status"] == "done":
            good.append(r)
        elif r["status"] == "validation-failed":
            failed.append(r)
        else:
            errors.append(r)
    port_tranche = {}
    for name, tag in (("adjudication-ir.json", "IR"),
                      ("adjudication-ir2.json", "IR2"),
                      ("adjudication-ir3.json", "IR3"),
                      ("adjudication-ir4.json", "IR4")):
        p = json.loads(
            (DECOMP / "cwork" / name).read_text())
        for a in p.get("adjudications", p).keys():
            port_tranche[a] = tag
    table = []
    for r in sorted(good, key=lambda x: x["address"]):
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
        })
    ratios = sorted(t["ratio_rs_over_c"] for t in table)
    bands = {"lt_0.95": 0, "0.95_1.05": 0, "1.05_1.25": 0,
             "gt_1.25": 0}
    for x in ratios:
        if x < 0.95:
            bands["lt_0.95"] += 1
        elif x <= 1.05:
            bands["0.95_1.05"] += 1
        elif x <= 1.25:
            bands["1.05_1.25"] += 1
        else:
            bands["gt_1.25"] += 1
    tot_c = sum(t["c_insns"] for t in table)
    tot_r = sum(t["rs_insns"] for t in table)
    tot_cb = sum(t["c_text_bytes"] for t in table)
    tot_rb = sum(t["rs_text_bytes"] for t in table)
    dist = {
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
    }
    port_tranche = {}
    for name, tag in (("adjudication-ir.json", "IR"),
                      ("adjudication-ir2.json", "IR2"),
                      ("adjudication-ir3.json", "IR3"),
                      ("adjudication-ir4.json", "IR4")):
        p = json.loads(
            (DECOMP / "cwork" / name).read_text())
        for a in p.get("adjudications", p).keys():
            port_tranche[a] = tag
    comp = {}
    for r in latest.values():
        if r["status"] == "done":
            t = port_tranche.get(r["address"], "?")
            comp[t] = comp.get(t, 0) + 1
    out = {
        "tool": "iu_analyse",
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
        "distribution": dist,
        "records": table,
        "outliers_high": [t for t in table
                          if t["ratio_rs_over_c"] > 1.25],
        "outliers_low": [t for t in table
                         if t["ratio_rs_over_c"] < 0.85],
        "unmeasured": {
            "note": "Ported keeps integrated after this "
                    "snapshot's population was fixed; "
                    "first in line for snapshot 2.",
            "ir5": sorted(
                (lambda p: p.get("adjudications", p))(
                    json.loads((DECOMP / "cwork" /
                                "adjudication-ir5.json")
                               .read_text())).keys())
            if (DECOMP / "cwork" /
                    "adjudication-ir5.json").exists()
            else [],
        },
        "validation_failed": [
            {"address": r["address"],
             "validation": r["validation"]} for r in failed],
        "errors": [
            {"address": r["address"],
             "error": r.get("error")} for r in errors],
    }
    OUT.write_text(json.dumps(out, indent=1) + "\n")
    print(json.dumps(dist, indent=1))
    print(f"high outliers: {len(out['outliers_high'])}, "
          f"low: {len(out['outliers_low'])}, "
          f"validation-failed: {len(failed)}, "
          f"errors: {len(errors)}")


if __name__ == "__main__":
    main()
