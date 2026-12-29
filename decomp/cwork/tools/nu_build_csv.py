#!/usr/bin/env python3
"""nu_build_csv — Task NU: build benchmark snapshot 5.

Assembles decomp/cwork/nb-benchmarks-snapshot5.csv (one row
per Rust-port pool record) from:
  - fresh nu_run counts (the 13 records whose sources
    drifted from their landed rows' basis, the 4 records
    with no landed row — NE-T3's 3 handover keeps and
    0x082d5550 — and an 8-record stratified control sample
    whose fresh counts must reproduce the landed rows
    digit-exact before any reuse is trusted);
  - landed rows (snapshot 4 / NC3-A / MZ) reused ONLY
    where nu_identity verified the record's C and Rust
    sources byte-identical between the row's basis commit
    and HEAD; the basis column states this per row.
Special rows:
  - 0x08210a60: NK reverted its source to the JV2 shipped
    content, so snapshot 4's NB-S3 row no longer describes
    HEAD; the MZ jv2-fresh row (the JV2 content's own
    count) is used, identity-verified.
  - 0x081e672c: snapshot 4's NB-S2 harvested-corpus row;
    its RS blob is byte-identical between the NB-S2
    landing commit and HEAD (verified in NU).

Every aggregate printed here is re-derived from the
written CSV by a second, independent pass at the end of
this script (the sum-check), and the script asserts the
control-sample reproduction, the NC3-A 85-record sums,
the placed-149 JV2 sums and the frame-zero family's
MJ-basis sums against their printed values.

Usage: nu_build_csv.py
"""
import csv
import json
import statistics
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CW = DECOMP / "cwork"
OUT_CSV = CW / "nb-benchmarks-snapshot5.csv"
NS_PER_SEC = 1e9 / 208e6  # 4.8077 ns per insn at CPI 1.0


def rd(p):
    with open(CW / p) as f:
        return {r["address"]: r for r in csv.DictReader(f)}


def secs(insns):
    return insns * NS_PER_SEC / 1e9


def main():
    s4 = rd("nb-benchmarks-snapshot4.csv")
    mz = rd("mz-benchmarks.csv")
    nc = rd("nc3a-benchmarks.csv")
    ident = json.loads((CW / "nu" / "identity.json")
                       .read_text())
    nu = {}
    for ln in (CW / "nu" / "nu-rows.jsonl").read_text() \
            .splitlines():
        if ln.strip():
            r = json.loads(ln)
            nu[r["address"]] = r
    fresh = {a for a, r in nu.items()
             if r.get("status") == "done"}
    assert len(fresh) == 25, sorted(fresh)

    # --- control sample: fresh must equal landed --------
    controls = {
        "0x081cb26c": s4["0x081cb26c"],
        "0x081d1738": s4["0x081d1738"],
        "0x0820f2dc": s4["0x0820f2dc"],
        "0x0823ed18": s4["0x0823ed18"],
        "0x082e8370": s4["0x082e8370"],
        "0x0834615c": s4["0x0834615c"],
        "0x081cffcc": nc["0x081cffcc"],
        "0x082111b0": nc["0x082111b0"],
    }
    for a, landed in controls.items():
        f = nu[a]
        assert int(landed["c_insns"]) == f["c_insns"] and \
            int(landed["rs_insns"]) == f["rs_insns"], \
            (a, landed, f)
    print(f"controls: {len(controls)}/{len(controls)} "
          "digit-exact")

    rows = []
    for addr in sorted(ident):
        v = ident[addr]
        if addr in fresh:
            f = nu[addr]
            c, rs = f["c_insns"], f["rs_insns"]
            config = "gcc13@-Os"
            if v["verdict"] == "no-landed-row":
                basis = ("fresh-count (nu_run, snapshot 5; "
                         "first MZ-basis count)")
            elif addr in controls:
                basis = ("fresh-count (nu_run, snapshot 5; "
                         "control — reproduces the landed "
                         "row digit-exact)")
            else:
                basis = ("fresh-count (nu_run, snapshot 5; "
                         "sources drifted from the landed "
                         "row's basis)")
        elif addr == "0x08210a60":
            m = mz[addr]
            c, rs = int(m["c_insns"]), int(m["rs_insns"])
            config = m["config"]
            basis = ("jv2-placed (jv2-fresh) — MZ row; NK "
                     "reverted the source to the JV2 "
                     "content, identity-verified in NU "
                     "(snapshot 4's nb-s3 row describes "
                     "the reverted-away source)")
        elif addr == "0x081e672c":
            m = s4[addr]
            c, rs = int(m["c_insns"]), int(m["rs_insns"])
            config = m["config"]
            basis = ("nb-s2-harvested; RS blob identical "
                     "NB-S2 landing 1d6e0067..HEAD "
                     "(verified in NU)")
        elif v["landed"] == "snapshot4":
            m = s4[addr]
            c, rs = int(m["c_insns"]), int(m["rs_insns"])
            config = m["config"]
            basis = (f"{m['basis']}; sources byte-identical "
                     "to basis at HEAD (NU identity audit)")
        elif v["landed"] == "nc3a":
            m = nc[addr]
            c, rs = int(m["c_insns"]), int(m["rs_insns"])
            config = m["config"]
            basis = ("fresh-count (nc3a_run, gcc13@-Os "
                     "chain recipe); sources byte-identical "
                     "to basis at HEAD (NU identity audit)")
        else:
            raise SystemExit(f"unhandled {addr} {v}")
        rows.append({
            "address": addr, "c_insns": c, "rs_insns": rs,
            "ratio": round(rs / c, 4),
            "c_time_s_est": f"{secs(c):.9f}",
            "rs_time_s_est": f"{secs(rs):.9f}",
            "delta_s_est": f"{secs(rs - c):.9f}",
            "delta_pct": round((rs - c) / c * 100, 2),
            "config": config, "basis": basis})
    assert len(rows) == 566, len(rows)
    with open(OUT_CSV, "w", newline="") as f:
        w = csv.DictWriter(f, fieldnames=list(rows[0]),
                           lineterminator="\n")
        w.writeheader()
        w.writerows(rows)
    print(f"CSV written: {len(rows)} rows -> {OUT_CSV}")

    # ============ second pass: re-derive from CSV =======
    back = list(csv.DictReader(open(OUT_CSV)))
    assert len(back) == 566
    by = {r["address"]: r for r in back}

    def agg(addrs):
        C = sum(int(by[a]["c_insns"]) for a in addrs)
        R = sum(int(by[a]["rs_insns"]) for a in addrs)
        med = statistics.median(
            float(by[a]["ratio"]) for a in addrs)
        return C, R, R / C, med

    pool = sorted(by)
    C, R, ratio, med = agg(pool)
    print(f"POOL 566: C={C} ({secs(C):.5f}s) RS={R} "
          f"({secs(R):.5f}s) delta={secs(R-C):.5f}s "
          f"({(R-C)/C*100:.2f}%) ratio={ratio:.4f} "
          f"median={med:.4f}")

    # placed: MZ's 149 jv2-placed span records on JV2
    # basis (MZ CSV rows), + the contained alternate.
    placed149 = [a for a, r in mz.items()
                 if r["basis"].startswith("jv2-placed")]
    assert len(placed149) == 149
    pC = sum(int(mz[a]["c_insns"]) for a in placed149)
    pR = sum(int(mz[a]["rs_insns"]) for a in placed149)
    assert (pC, pR) == (6902102, 5386130), (pC, pR)
    print(f"PLACED-149 (JV2 basis): C={pC} ({secs(pC):.5f}s)"
          f" RS={pR} ({secs(pR):.5f}s) "
          f"delta={secs(pR-pC):.5f}s ({(pR-pC)/pC*100:.2f}%)"
          f" ratio={pR/pC:.4f}")
    alt = by["0x08294ecc"]
    print(f"contained alternate 0x08294ecc (MZ basis): "
          f"C={alt['c_insns']} RS={alt['rs_insns']} "
          f"ratio={alt['ratio']}")
    fresh_in_placed = [a for a in placed149 if a in fresh]
    print(f"placed members fresh-measured in NU (pool "
          f"rows only; subset stays on JV2 basis): "
          f"{fresh_in_placed}")

    # audio: NC3-A's 85 + 0x082d5550
    audio85 = sorted(nc)
    aC = sum(int(by[a]["c_insns"]) for a in audio85)
    aR = sum(int(by[a]["rs_insns"]) for a in audio85)
    assert (aC, aR) == (33221849, 978794), (aC, aR)
    print(f"AUDIO-85 (== NC3-A sums, asserted): C={aC} "
          f"({secs(aC):.5f}s) RS={aR} ({secs(aR):.5f}s) "
          f"ratio={aR/aC:.4f}")
    audio86 = audio85 + ["0x082d5550"]
    C86, R86, r86, m86 = agg(audio86)
    print(f"AUDIO-86 (incl. 0x082d5550 fresh): C={C86} "
          f"({secs(C86):.5f}s) RS={R86} ({secs(R86):.5f}s) "
          f"delta={secs(R86-C86):.5f}s "
          f"({(R86-C86)/C86*100:.2f}%) ratio={r86:.4f} "
          f"median={m86:.4f}")

    # frame-zero family: membership from MJ's own rows
    mj = {}
    for ln in (CW / "mj" / "mj-rows.jsonl").read_text() \
            .splitlines():
        if ln.strip():
            r = json.loads(ln)
            if r.get("status") == "done":
                mj[r["address"]] = r
    fam = sorted(a for a, r in mj.items()
                 if r.get("ratio") is not None
                 and 0.66 <= r["ratio"] <= 0.76)
    fC = sum(mj[a]["c_insns"] for a in fam)
    fR = sum(mj[a]["rs_insns"] for a in fam)
    assert (len(fam), fC, fR) == (73, 31239325, 20922779), \
        (len(fam), fC, fR)
    print(f"family membership check: 73 records, MJ sums "
          f"C={fC} RS={fR} (== MZ printed)")
    fam5 = [a for a in fam if a in by]
    assert len(fam5) == 73
    C5, R5, r5, m5 = agg(fam5)
    print(f"FAMILY-73 on snapshot-5 rows: C={C5} "
          f"({secs(C5):.5f}s) RS={R5} ({secs(R5):.5f}s) "
          f"delta={secs(R5-C5):.5f}s "
          f"({(R5-C5)/C5*100:.2f}%) ratio={r5:.4f}")
    rest = [a for a in pool if a not in set(fam)]
    Cr, Rr, rr, mr = agg(rest)
    print(f"REST-{len(rest)}: C={Cr} ({secs(Cr):.5f}s) "
          f"RS={Rr} ({secs(Rr):.5f}s) "
          f"delta={secs(Rr-Cr):.5f}s "
          f"({(Rr-Cr)/Cr*100:.2f}%) ratio={rr:.4f} "
          f"median={mr:.4f}")

    srt = sorted(back, key=lambda r: float(r["ratio"]))
    print("TOP-20 FASTEST (lowest ratio):")
    for r in srt[:20]:
        print(f"  {r['address']} C={r['c_insns']} "
              f"RS={r['rs_insns']} ratio={r['ratio']} "
              f"delta={r['delta_pct']}%")
    print("TOP-20 SLOWEST (highest ratio):")
    for r in srt[-20:][::-1]:
        print(f"  {r['address']} C={r['c_insns']} "
              f"RS={r['rs_insns']} ratio={r['ratio']} "
              f"delta={r['delta_pct']}%")
    n15 = sum(1 for r in back if float(r["ratio"]) >= 1.5)
    n20 = sum(1 for r in back if float(r["ratio"]) >= 2.0)
    n05 = sum(1 for r in back if float(r["ratio"]) <= 0.5)
    print(f"outliers: ratio>=1.5: {n15}; ratio>=2.0: {n20}"
          f"; ratio<=0.5: {n05}")
    print("RESULT: all hard checks passed")


if __name__ == "__main__":
    main()
