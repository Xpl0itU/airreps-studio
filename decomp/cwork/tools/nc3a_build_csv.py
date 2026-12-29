#!/usr/bin/env python3
"""nc3a_build_csv — Task NC3-A: build
decomp/cwork/nc3a-benchmarks.csv (85 rows: the ported
AUDIO set) from mz-benchmarks.csv (4 pre-existing ports,
MZ-row basis) + cwork/nc3a/nc3a-rows.jsonl (81 NC2 ports,
fresh counts on the MZ route), and print every sum-check,
per-class subtotal and the outlier enumeration. Time
columns are ESTIMATES: instructions x 1.0 CPI / 208 MHz
(MZ §1 basis). Exits non-zero on any hard mismatch
(population, row count, status, CSV re-read sums)."""
import csv
import json
import statistics
import sys
from pathlib import Path

CWORK = Path(__file__).resolve().parent.parent
CLOCK_HZ = 208_000_000


def main():
    cen = json.loads((CWORK / "nc" /
                      "nc-audio-census.json").read_text())
    audio = {a: v for a, v in cen.items()
             if v["verdict"] == "AUDIO"}
    led = json.loads((CWORK.parent /
                        "ledger.json").read_text())
    ported = sorted(
        a for a in audio
        if (led[a].get("c_conversion") or {})
        .get("source", "").startswith("src/rust/"))
    pm = {}
    for n in ("nc2a", "nc2b", "nc2c"):
        pm.update(json.loads((CWORK / "nc" /
                              f"port-meta-{n}.json")
                             .read_text()))
    mz = {r["address"]: r for r in csv.DictReader(
        (CWORK / "mz-benchmarks.csv").open())}
    fresh = {}
    for ln in (CWORK / "nc3a" /
               "nc3a-rows.jsonl").read_text().splitlines():
        if ln.strip():
            r = json.loads(ln)
            fresh[r["address"]] = r

    hard = False
    rows = []
    for a in ported:
        cls = audio[a]["class"]
        if a in mz:
            m = mz[a]
            rows.append({
                "address": a, "class": cls,
                "c_insns": int(m["c_insns"]),
                "rs_insns": int(m["rs_insns"]),
                "config": m["config"],
                "basis": f"MZ-row ({m['basis']})"})
        elif a in pm:
            r = fresh.get(a)
            if r is None:
                print(f"HARD FAIL: no fresh row for {a}")
                hard = True
                continue
            if r.get("status") != "done":
                print(f"HARD FAIL: {a} status "
                      f"{r.get('status')} "
                      f"{r.get('validation') or r.get('error')}")
                hard = True
                continue
            rows.append({
                "address": a, "class": cls,
                "c_insns": r["c_insns"],
                "rs_insns": r["rs_insns"],
                "config": r["build"],
                "basis": "fresh-count (nc3a_run, "
                         "gcc13@-Os chain recipe)"})
        else:
            print(f"HARD FAIL: {a} in neither MZ nor NC2")
            hard = True
    print(f"population: {len(ported)} ported audio; "
          f"rows built: {len(rows)} "
          f"(MZ-row {sum(1 for r in rows if r['basis'].startswith('MZ'))}, "
          f"fresh {sum(1 for r in rows if r['basis'].startswith('fresh'))})")
    if len(rows) != len(ported):
        hard = True
    for r in rows:
        r["ratio"] = round(r["rs_insns"] / r["c_insns"], 4)
        r["c_time_s_est"] = r["c_insns"] / CLOCK_HZ
        r["rs_time_s_est"] = r["rs_insns"] / CLOCK_HZ

    out = CWORK / "nc3a-benchmarks.csv"
    with out.open("w", newline="") as fh:
        w = csv.writer(fh)
        w.writerow(["address", "class", "c_insns",
                    "rs_insns", "ratio", "c_time_s_est",
                    "rs_time_s_est", "config", "basis"])
        for r in rows:
            w.writerow([r["address"], r["class"],
                        r["c_insns"], r["rs_insns"],
                        f"{r['ratio']:.4f}",
                        f"{r['c_time_s_est']:.9f}",
                        f"{r['rs_time_s_est']:.9f}",
                        r["config"], r["basis"]])
    print(f"CSV rows written: {len(rows)} -> {out}")

    # re-read the CSV and re-sum: the file is the artefact
    back = list(csv.DictReader(out.open()))
    bc = sum(int(r["c_insns"]) for r in back)
    br = sum(int(r["rs_insns"]) for r in back)
    tc = sum(r["c_insns"] for r in rows)
    tr = sum(r["rs_insns"] for r in rows)
    print(f"sum-check: built C={tc} RS={tr}; "
          f"CSV re-read C={bc} RS={br}")
    if (bc, br) != (tc, tr):
        print("HARD FAIL: CSV re-read sums differ")
        hard = True
    print(f"totals: C {tc} insns = {tc / CLOCK_HZ:.9f} s; "
          f"RS {tr} insns = {tr / CLOCK_HZ:.9f} s; "
          f"delta {tr - tc} insns = "
          f"{(tr - tc) / CLOCK_HZ:.9f} s "
          f"({(tr - tc) / tc * 100:+.2f}%); "
          f"corpus ratio {tr / tc:.4f}; "
          f"median {statistics.median(r['rs_insns'] / r['c_insns'] for r in rows):.4f}")
    for cls in ("OUTPUT", "MIC-IN", "ANC-MIC", "CODEC",
                "DSP-IPC", "CONTROL"):
        sub = [r for r in rows if r["class"] == cls]
        if not sub:
            print(f"class {cls}: n=0 (empty)")
            continue
        sc = sum(r["c_insns"] for r in sub)
        sr = sum(r["rs_insns"] for r in sub)
        print(f"class {cls}: n={len(sub)} C={sc} "
              f"({sc / CLOCK_HZ:.9f} s) RS={sr} "
              f"({sr / CLOCK_HZ:.9f} s) ratio={sr / sc:.4f} "
              f"median={statistics.median(r['rs_insns'] / r['c_insns'] for r in sub):.4f}")
    cc = sum(sum(r["c_insns"] for r in rows
                 if r["class"] == c) for c in
             ("OUTPUT", "MIC-IN", "ANC-MIC", "CODEC",
              "DSP-IPC", "CONTROL"))
    cr = sum(sum(r["rs_insns"] for r in rows
                 if r["class"] == c) for c in
             ("OUTPUT", "MIC-IN", "ANC-MIC", "CODEC",
              "DSP-IPC", "CONTROL"))
    print(f"class subtotals sum-check: C {cc} == total "
          f"{tc}: {cc == tc}; RS {cr} == total {tr}: "
          f"{cr == tr}")
    if (cc, cr) != (tc, tr):
        hard = True
    hi = sorted((r for r in rows
                 if r["rs_insns"] / r["c_insns"] >= 1.5),
                key=lambda r: -r["rs_insns"] / r["c_insns"])
    lo = sorted((r for r in rows
                 if r["rs_insns"] / r["c_insns"] <= 0.5),
                key=lambda r: r["rs_insns"] / r["c_insns"])
    print(f"outliers: ratio>=1.5: {len(hi)}; "
          f"ratio<=0.5: {len(lo)}")
    for r in hi:
        print(f"  HI {r['address']} {r['class']} "
              f"ratio={r['ratio']:.4f} C={r['c_insns']} "
              f"RS={r['rs_insns']}")
    for r in lo:
        print(f"  LO {r['address']} {r['class']} "
              f"ratio={r['ratio']:.4f} C={r['c_insns']} "
              f"RS={r['rs_insns']}")
    top5 = sorted(rows,
                  key=lambda r: -(r["rs_insns"] -
                                  r["c_insns"]))[:5]
    print("top-5 by RS-C instruction delta:")
    for r in top5:
        print(f"  {r['address']} {r['class']} "
              f"delta={r['rs_insns'] - r['c_insns']:+d} "
              f"C={r['c_insns']} RS={r['rs_insns']} "
              f"ratio={r['ratio']:.4f}")
    if hard:
        print("RESULT: HARD FAIL")
        return 1
    print("RESULT: all hard checks passed")
    return 0


if __name__ == "__main__":
    sys.exit(main())
