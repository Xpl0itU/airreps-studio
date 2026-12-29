"""mj_analyse — Task MJ aggregation: IU benchmark snapshot 3.

LB's aggregation, extended: distribution over the full
480-record snapshot-3 table (cwork/mj/mj-rows.jsonl ->
cwork/mj/mj-benchmarks.json), the snapshot-2
comparison over the 329-record intersection (band
movement plus named movers with causes attributed from
the post-snapshot-2 tranche payloads IV5/IV6/ME/LX,
the source-changing set, and IT2/LV, the zero-delta
note class), and the post-IR6 population (IR7/IR8/IR9
keeps, 151 records) as its own distribution. Snapshot
1 and 2 distributions are recomputed from their rows
files; nothing is copied from RESULTS prose. All
figures are EMULATOR numbers (see the provenance
string written into the output).
"""
import json
import statistics
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
LB = DECOMP / "cwork" / "lb"
MJ = DECOMP / "cwork" / "mj"
IU = DECOMP / "cwork" / "iu"
OUT = MJ / "mj-benchmarks.json"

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
                      ("adjudication-ir6.json", "IR6"),
                      ("adjudication-ir7.json", "IR7"),
                      ("adjudication-ir8.json", "IR8"),
                      ("adjudication-ir9.json", "IR9")):
        p = json.loads(
            (DECOMP / "cwork" / name).read_text())
        for a in p.get("adjudications", p).keys():
            port_tranche[a] = tag
    latest = load_rows(MJ / "mj-rows.jsonl")
    table = table_of(latest, port_tranche)
    failed = [r for r in latest.values()
              if r["status"] == "validation-failed"]
    errors = [r for r in latest.values()
              if r["status"] == "error"]
    comp = {}
    for t in table:
        comp[t["port_tranche"]] = \
            comp.get(t["port_tranche"], 0) + 1

    # post-snapshot-2 source-changing tranches (cause
    # attribution for intersection movers) and the
    # zero-delta note class active in the same window
    cause, note2 = {}, {}
    for name, tag, dst in (
            ("adjudication-iv5.json", "IV5", cause),
            ("adjudication-iv6.json", "IV6", cause),
            ("adjudication-me.json", "ME", cause),
            ("adjudication-lx.json", "LX", cause),
            ("adjudication-it2.json", "IT2", note2),
            ("adjudication-lv.json", "LV", note2)):
        p = DECOMP / "cwork" / name
        if not p.exists():
            continue
        d = json.loads(p.read_text())
        for a in d.get("adjudications", d).keys():
            dst.setdefault(a, []).append(tag)

    s1_latest = load_rows(IU / "iu-rows.jsonl")
    s1_table = table_of(s1_latest, port_tranche)
    s2_latest = load_rows(LB / "lb-rows.jsonl")
    s2_table = table_of(s2_latest, port_tranche)
    s1 = {t["address"]: t for t in s1_table}
    s2 = {t["address"]: t for t in s2_table}
    s3 = {t["address"]: t for t in table}
    both = sorted(set(s2) & set(s3))
    movement = {a: {b: 0 for b in BANDS} for a in BANDS}
    for a in both:
        movement[band_of(s2[a]["ratio_rs_over_c"])][
            band_of(s3[a]["ratio_rs_over_c"])] += 1
    movers = []
    for a in both:
        b2 = band_of(s2[a]["ratio_rs_over_c"])
        b3 = band_of(s3[a]["ratio_rs_over_c"])
        if b2 != b3:
            movers.append({
                "address": a,
                "snap2_ratio": s2[a]["ratio_rs_over_c"],
                "snap3_ratio": s3[a]["ratio_rs_over_c"],
                "snap2_band": b2, "snap3_band": b3,
                "post_snap2_tranches": cause.get(a, []),
                "post_snap2_note_class": note2.get(a, []),
                "touched_by": s3[a]["touched_by"],
            })
    named = {}
    for a in ("0x0828ca60", "0x08294d14",          # class C
              "0x081f4838", "0x082e28c4", "0x0820f2dc",
              "0x08210a60", "0x08266534",          # class D
              "0x082ee9f8", "0x0835ead4",          # snap1 quarantine
              "0x082476bc", "0x0821480c", "0x0823abf4",
              "0x082075e8",                        # ME four
              "0x083439e0", "0x0834615c"):         # LX two
        named[a] = {
            "snap1_ratio": s1_latest.get(a, {}).get("ratio"),
            "snap1_status": s1_latest.get(a, {}).get("status"),
            "snap2_ratio": s2.get(a, {}).get(
                "ratio_rs_over_c"),
            "snap2_status": s2_latest.get(a, {}).get("status"),
            "snap3_ratio": s3.get(a, {}).get(
                "ratio_rs_over_c"),
            "snap3_status": latest.get(a, {}).get("status"),
        }
    newpop = [t for t in table
              if t["port_tranche"] in ("IR7", "IR8", "IR9")]
    comparison = {
        "snapshot1_distribution": dist_of(s1_table),
        "snapshot2_distribution": dist_of(s2_table),
        "snapshot3_distribution": dist_of(table),
        "records_tabled_in_snap2_and_snap3": len(both),
        "band_movement_snap2_to_snap3": movement,
        "band_movers_snap2_to_snap3": movers,
        "named_records": named,
        "new_population_post_ir6": dist_of(newpop),
        "new_population_records": len(newpop),
    }
    out = {
        "tool": "mj_analyse",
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
                      f"composition in 'composition'); "
                      f"population = every Rust port "
                      f"standing on origin/main at the "
                      f"as-of commit (IR..IR9 payload "
                      f"union)",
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
