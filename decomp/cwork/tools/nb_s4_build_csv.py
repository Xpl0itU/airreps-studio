#!/usr/bin/env python3
"""Snapshot-4 builder (Programme NB Stage 4).

Derives nb-benchmarks-snapshot4.csv from mz-benchmarks.csv:
  * the three NB-S3 keeps carry their after-counts (RESULTS-NBS3 §1,
    MJ counting route, baselines reproduced to the digit);
  * 0x081e672c is added with its NB-S2 harvested-corpus totals
    (RESULTS-NBS2 §5: C 112658 / RS 84169 over 9 cases).
MZ's CSV is read, never modified. All sums are re-derived and
printed for the RESULTS-NB-S4 sum-check.
"""
import csv, statistics, sys

CLK = 208_000_000
SRC = "decomp/cwork/mz-benchmarks.csv"
DST = "decomp/cwork/nb-benchmarks-snapshot4.csv"

KEEPS = {  # address: (rs_after, config or None to keep MZ's, basis_note)
    "0x0820f2dc": (3167, None, "nb-s3-keep (mj-route)"),
    # MZ row carried the JV2 placed count at gcc13@-Oz; the NB-S3
    # after-count was measured on the MJ route (gcc13@-Os), so the
    # config is restated with the count it now describes.
    "0x08210a60": (2944, "gcc13@-Os", "nb-s3-keep (mj-route; replaces jv2-placed row)"),
    "0x082e28c4": (879, None, "nb-s3-keep (mj-route)"),
}
NEW_ROW = ("0x081e672c", 112658, 84169, "gcc13@-Os", "nb-s2-harvested")


def fmt_ratio(c, rs):
    return f"{rs / c:.4f}"


def fmt_time(insns):
    return f"{insns / CLK:.9f}"


rows = list(csv.DictReader(open(SRC)))
assert len(rows) == 480, len(rows)
mz_c = sum(int(r["c_insns"]) for r in rows)
mz_rs = sum(int(r["rs_insns"]) for r in rows)
print(f"MZ CSV re-derived sums: C={mz_c} RS={mz_rs} (MZ printed merged: C=56531618 RS=42215513)")
assert (mz_c, mz_rs) == (56531618, 42215513)

placed_addrs = {r["address"] for r in rows if r["basis"].startswith("jv2-placed")}
pl_c = sum(int(r["c_insns"]) for r in rows if r["address"] in placed_addrs)
pl_rs = sum(int(r["rs_insns"]) for r in rows if r["address"] in placed_addrs)
print(f"Placed-149 on JV2 basis (from MZ CSV): n={len(placed_addrs)} C={pl_c} RS={pl_rs} (JV2 printed: C=6902102 RS=5386130)")
assert (len(placed_addrs), pl_c, pl_rs) == (149, 6902102, 5386130)

out = []
for r in rows:
    r = dict(r)
    if r["address"] in KEEPS:
        rs_after, cfg, note = KEEPS[r["address"]]
        print(f"keep {r['address']}: RS {r['rs_insns']} -> {rs_after} (CSV-row delta {rs_after - int(r['rs_insns'])})")
        r["rs_insns"] = str(rs_after)
        if cfg is not None:
            r["config"] = cfg
        r["ratio"] = fmt_ratio(int(r["c_insns"]), rs_after)
        r["rs_time_s_est"] = fmt_time(rs_after)
        r["basis"] = note
    out.append(r)

addr, c, rs, cfg, basis = NEW_ROW
out.append({
    "address": addr, "c_insns": str(c), "rs_insns": str(rs),
    "ratio": fmt_ratio(c, rs), "c_time_s_est": fmt_time(c),
    "rs_time_s_est": fmt_time(rs), "config": cfg, "basis": basis,
})
out.sort(key=lambda r: int(r["address"], 16))
assert len(out) == 481

with open(DST, "w", newline="") as f:
    w = csv.DictWriter(f, fieldnames=list(rows[0].keys()), lineterminator="\n")
    w.writeheader()
    w.writerows(out)

s4_c = sum(int(r["c_insns"]) for r in out)
s4_rs = sum(int(r["rs_insns"]) for r in out)
print(f"Snapshot-4 sums over {len(out)} rows: C={s4_c} RS={s4_rs}")
print(f"  C delta vs MZ merged: {s4_c - mz_c:+d} (= +112658, the added record; keeps change no C count)")
print(f"  RS delta vs MZ merged: {s4_rs - mz_rs:+d} (= -2739 -1883 -526 keeps, +84169 added record = {-2739 - 1883 - 526 + 84169:+d})")
assert s4_c - mz_c == 112658 and s4_rs - mz_rs == -2739 - 1883 - 526 + 84169
print(f"  corpus ratio RS/C = {s4_rs / s4_c:.4f}; C time est {s4_c / CLK:.5f} s; RS time est {s4_rs / CLK:.5f} s; delta {(s4_rs - s4_c) / CLK:.5f} s ({(s4_rs - s4_c) / s4_c * 100:.2f}%)")
med = statistics.median(int(r["rs_insns"]) / int(r["c_insns"]) for r in out)
print(f"  median record ratio = {med:.4f}")

fam = [r for r in out if 0.66 <= int(r["rs_insns"]) / int(r["c_insns"]) <= 0.76]
fam73 = [r for r in fam if r["address"] != NEW_ROW[0]]
f_c = sum(int(r["c_insns"]) for r in fam73)
f_rs = sum(int(r["rs_insns"]) for r in fam73)
print(f"Frame-zero band [0.66,0.76] on snapshot 4: {len(fam)} rows; standing 73 (excl. added record): C={f_c} RS={f_rs} ratio={f_rs / f_c:.4f} (MZ printed: n=73 C=31239325 RS=20922779 ratio=0.6698)")
assert (len(fam73), f_c, f_rs) == (73, 31239325, 20922779)

hi = [(r["address"], int(r["rs_insns"]) / int(r["c_insns"])) for r in out if int(r["rs_insns"]) / int(r["c_insns"]) >= 2]
lo = [(r["address"], int(r["rs_insns"]) / int(r["c_insns"])) for r in out if int(r["rs_insns"]) / int(r["c_insns"]) <= 0.5]
print(f"Outliers snapshot 4: ratio>=2: {len(hi)} {[(a, round(x, 4)) for a, x in hi]}; ratio<=0.5: {len(lo)} {[(a, round(x, 4)) for a, x in lo]}")
print("RESULT: all hard checks passed")
