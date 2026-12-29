#!/usr/bin/env python3
"""Task MZ2 — build decomp/cwork/mz-benchmarks.csv and run the
re-derivation checks for RESULTS-MZ.

Merge rule (MZ §5): the 149 JV2 placed records carry their JV2
counts and placed configs (JV2 basis wins where both exist); the
other 331 records carry the MJ snapshot-3 basis. Time columns are
ESTIMATES: instructions x 1.0 CPI / 208 MHz (MZ §1 basis).

Prints every check; exits non-zero on any hard mismatch (row
counts, subset relation, placed-149 sums, MJ printed totals on
the MJ basis). The all-480 RS sum on the merged basis is EXPECTED
to differ from MJ's printed total by exactly the JV2 fresh
re-measurement delta over the placed set; the differing rows are
enumerated, never adjusted.
"""
import csv
import json
import statistics
import sys
from pathlib import Path

CWORK = Path(__file__).resolve().parent.parent
CLOCK_HZ = 208_000_000

MJ_PRINTED = {"c": 56_531_618, "rs": 42_232_113}
JV2_PRINTED = {"c": 6_902_102, "rs": 5_386_130}
FAMILY_PRINTED = {"n": 73, "c": 31_239_325, "rs": 20_922_779}


def load_mj():
    done = {}
    for ln in (CWORK / "mj" / "mj-rows.jsonl").read_text().splitlines():
        if not ln.strip():
            continue
        r = json.loads(ln)
        if r.get("status") == "done":
            assert r["address"] not in done, r["address"]
            done[r["address"]] = r
    return done


def load_jv2():
    rows = {}
    for ln in (CWORK / "jv2" / "jv2-rows.jsonl").read_text().splitlines():
        if not ln.strip():
            continue
        r = json.loads(ln)
        assert r["address"] not in rows, r["address"]
        rows[r["address"]] = r
    return rows


def main():
    mj = load_mj()
    jv = load_jv2()
    assert len(mj) == 480, len(mj)
    assert len(jv) == 149, len(jv)
    assert set(jv) <= set(mj), "JV2 not a subset of MJ"

    merged = []
    for addr in sorted(mj):
        m = mj[addr]
        if addr in jv:
            j = jv[addr]
            src = "mj-reused" if j["status"] == "mj-reused" else "jv2-fresh"
            merged.append({
                "address": addr, "c_insns": j["c_insns"],
                "rs_insns": j["rs_insns"], "config": j["config"],
                "basis": f"jv2-placed ({src})",
            })
        else:
            merged.append({
                "address": addr, "c_insns": m["c_insns"],
                "rs_insns": m["rs_insns"], "config": m["build"],
                "basis": "mj-snapshot-3",
            })
    for r in merged:
        r["ratio"] = round(r["rs_insns"] / r["c_insns"], 4)
        r["c_time_s_est"] = r["c_insns"] / CLOCK_HZ
        r["rs_time_s_est"] = r["rs_insns"] / CLOCK_HZ

    out = CWORK / "mz-benchmarks.csv"
    with out.open("w", newline="") as fh:
        w = csv.writer(fh)
        w.writerow(["address", "c_insns", "rs_insns", "ratio",
                    "c_time_s_est", "rs_time_s_est", "config", "basis"])
        for r in merged:
            w.writerow([r["address"], r["c_insns"], r["rs_insns"],
                        f"{r['ratio']:.4f}",
                        f"{r['c_time_s_est']:.9f}",
                        f"{r['rs_time_s_est']:.9f}",
                        r["config"], r["basis"]])
    print(f"CSV rows written: {len(merged)} -> {out}")

    hard_fail = False

    # --- MJ basis totals (sanity: the source rows reproduce MJ) ---
    mj_c = sum(r["c_insns"] for r in mj.values())
    mj_r = sum(r["rs_insns"] for r in mj.values())
    print(f"MJ-basis sums from mj-rows.jsonl: C={mj_c} RS={mj_r}")
    print(f"MJ printed totals:                C={MJ_PRINTED['c']} "
          f"RS={MJ_PRINTED['rs']}")
    if (mj_c, mj_r) != (MJ_PRINTED["c"], MJ_PRINTED["rs"]):
        print("HARD FAIL: MJ source rows do not reproduce MJ totals")
        hard_fail = True

    # --- CSV (merged basis) sums vs printed totals ---
    csv_c = sum(r["c_insns"] for r in merged)
    csv_r = sum(r["rs_insns"] for r in merged)
    print(f"CSV merged sums (all 480): C={csv_c} RS={csv_r}")
    print(f"C delta vs MJ printed: {csv_c - MJ_PRINTED['c']}")
    print(f"RS delta vs MJ printed: {csv_r - MJ_PRINTED['rs']}")
    diff_rows = [(a, mj[a]["rs_insns"], jv[a]["rs_insns"])
                 for a in sorted(jv)
                 if mj[a]["rs_insns"] != jv[a]["rs_insns"]
                 or mj[a]["c_insns"] != jv[a]["c_insns"]]
    print(f"Rows whose counts differ MJ vs JV2: {len(diff_rows)}")
    for a, mrs, jrs in diff_rows:
        print(f"  {a}: MJ rs={mrs} -> JV2 rs={jrs}")
    rs_delta_check = sum(jv[a]["rs_insns"] - mj[a]["rs_insns"]
                         for a in jv)
    c_delta_check = sum(jv[a]["c_insns"] - mj[a]["c_insns"]
                        for a in jv)
    print(f"JV2-over-MJ delta over the placed 149: "
          f"C {c_delta_check:+d}, RS {rs_delta_check:+d}")
    if csv_r - MJ_PRINTED["rs"] != rs_delta_check:
        print("HARD FAIL: RS delta not fully explained by JV2 rows")
        hard_fail = True
    if csv_c - MJ_PRINTED["c"] != c_delta_check:
        print("HARD FAIL: C delta not fully explained by JV2 rows")
        hard_fail = True

    # --- Placed-149 subset sums vs JV2 printed totals ---
    sub = [r for r in merged if r["address"] in jv]
    sub_c = sum(r["c_insns"] for r in sub)
    sub_r = sum(r["rs_insns"] for r in sub)
    print(f"Placed-149 subset sums: C={sub_c} RS={sub_r}")
    print(f"JV2 printed totals:     C={JV2_PRINTED['c']} "
          f"RS={JV2_PRINTED['rs']}")
    if (sub_c, sub_r) != (JV2_PRINTED["c"], JV2_PRINTED["rs"]):
        print("HARD FAIL: placed-149 subset sums differ from JV2")
        hard_fail = True

    # --- Frame-zero family (MJ's rule: 0.66 <= ratio <= 0.76) ---
    fam_mj = [r for r in mj.values()
              if 0.66 <= r["rs_insns"] / r["c_insns"] <= 0.76]
    fam_c = sum(r["c_insns"] for r in fam_mj)
    fam_r = sum(r["rs_insns"] for r in fam_mj)
    print(f"Frame-zero family (MJ basis): n={len(fam_mj)} "
          f"C={fam_c} RS={fam_r} ratio={fam_r / fam_c:.4f} "
          f"share={fam_c / mj_c:.4f}")
    print(f"MJ printed family: n={FAMILY_PRINTED['n']} "
          f"C={FAMILY_PRINTED['c']} RS={FAMILY_PRINTED['rs']}")
    if (len(fam_mj), fam_c, fam_r) != (FAMILY_PRINTED["n"],
                                       FAMILY_PRINTED["c"],
                                       FAMILY_PRINTED["rs"]):
        print("HARD FAIL: family does not reproduce MJ's printed sums")
        hard_fail = True
    fam_addrs = {r["address"] for r in fam_mj}
    fam_csv = [r for r in merged if r["address"] in fam_addrs]
    fc = sum(r["c_insns"] for r in fam_csv)
    fr = sum(r["rs_insns"] for r in fam_csv)
    print(f"Same 73 on merged CSV basis: C={fc} RS={fr} "
          f"ratio={fr / fc:.4f}")
    exited = [r["address"] for r in fam_csv
              if not (0.66 <= r["rs_insns"] / r["c_insns"] <= 0.76)]
    print(f"Family members whose merged ratio exits the band: "
          f"{exited}")

    # --- Complete outlier enumeration on the merged basis ---
    hi = [r for r in merged if r["rs_insns"] / r["c_insns"] >= 2.0]
    lo = [r for r in merged if r["rs_insns"] / r["c_insns"] <= 0.5]
    print(f"Outliers merged basis: ratio>=2: {len(hi)}, "
          f"ratio<=0.5: {len(lo)}")
    for r in sorted(hi, key=lambda x: -x["ratio"]):
        print(f"  HI {r['address']} ratio={r['ratio']:.4f} "
              f"C={r['c_insns']} RS={r['rs_insns']} [{r['basis']}]")
    for r in sorted(lo, key=lambda x: x["ratio"]):
        print(f"  LO {r['address']} ratio={r['ratio']:.4f} "
              f"C={r['c_insns']} RS={r['rs_insns']} [{r['basis']}]")
    hi_mj = {r["address"] for r in mj.values()
             if r["rs_insns"] / r["c_insns"] >= 2.0}
    lo_mj = {r["address"] for r in mj.values()
             if r["rs_insns"] / r["c_insns"] <= 0.5}
    print(f"Outliers MJ basis: ratio>=2: {len(hi_mj)}, "
          f"ratio<=0.5: {len(lo_mj)}")
    print(f"  >=2 only on MJ basis: "
          f"{sorted(hi_mj - {r['address'] for r in hi})}")
    print(f"  >=2 only on merged basis: "
          f"{sorted({r['address'] for r in hi} - hi_mj)}")
    print(f"  <=0.5 only on MJ basis: "
          f"{sorted(lo_mj - {r['address'] for r in lo})}")
    print(f"  <=0.5 only on merged basis: "
          f"{sorted({r['address'] for r in lo} - lo_mj)}")

    # --- Medians ---
    med_all = statistics.median(r["rs_insns"] / r["c_insns"]
                                for r in merged)
    med_sub = statistics.median(r["rs_insns"] / r["c_insns"]
                                for r in sub)
    med_mj = statistics.median(r["rs_insns"] / r["c_insns"]
                               for r in mj.values())
    print(f"Median ratio: merged all-480={med_all:.4f} "
          f"(MJ printed 1.0629; MJ-basis recomputed={med_mj:.4f}), "
          f"placed-149={med_sub:.4f} (JV2 printed 1.0673)")
    print(f"Corpus ratio merged: {csv_r / csv_c:.4f} "
          f"(MJ printed 0.7471); placed-149: {sub_r / sub_c:.4f} "
          f"(JV2 printed 0.7804)")

    if hard_fail:
        print("RESULT: HARD FAIL")
        return 1
    print("RESULT: all hard checks passed")
    return 0


if __name__ == "__main__":
    sys.exit(main())
