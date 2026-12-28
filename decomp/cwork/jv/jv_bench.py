#!/usr/bin/env python3
"""jv_bench — Task JV per-record executed-instruction counts
for the v5 placed Rust set, on IU's counting route unchanged
(daemon "count" flag via decomp/tools/fw-opt/iu_driver.py +
decomp/cwork/tools/iu_run.py's leg/analyse machinery).

Population: the placed Rust sections of the JV ON segment
build (decomp/cwork/jv/on-report.json, rust_ports.placed
minus the not_placed contained alternates).

Per record, counts come from exactly one of:
  * "iu-snapshot-1" — IU's committed row (decomp/cwork/iu/
    iu-rows.jsonl), reused only when the record's Rust
    source is untouched since IU's commit (c4b7b9d2), its
    C source of record is likewise untouched or absent
    (deleted at port time, hence immutable in git), and
    IU's measured rs_text_bytes equals the placed audited
    span in the JV build. IU measured the candidate in the
    formed chain — the candidate blob overlaid on the
    original image at its stock address — which is the
    placed arrangement itself (RESULTS-JU.md §3), so IU's
    in-span counts are the placed-form counts.
  * "jv-fresh" — both legs re-run here on the current
    tree's sources through iu_run.run_leg/analyse, with
    the same cross-leg consistency assertions IU applied
    (original-side counts agree per case, per-case
    statuses agree); a record failing them is
    validation-failed, never silently dropped.

Rows append to decomp/cwork/jv/jv-rows.jsonl as they
complete (a kill loses at most the in-flight record);
re-running skips finished records. --summarise folds the
rows + the ON report into jv-benchmarks.json.

ALL figures are EMULATOR numbers: executed-instruction
counts under Unicorn over the formed case corpus. They
are not hardware cycles or timings (RESULTS-IU.md §7).

Usage:
  jv_bench.py [--only 0xADDR,...] [--limit N] [--summarise]
"""
import hashlib
import json
import subprocess
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
REPO = DECOMP.parent
JV = HERE
CAP = JV / "cap"
CSRC = JV / "csrc"
ROWS = JV / "jv-rows.jsonl"
ON_REPORT = JV / "on-report.json"
IU_ROWS = DECOMP / "cwork" / "iu" / "iu-rows.jsonl"
IU_COMMIT = "c4b7b9d2"
sys.path.insert(0, str(DECOMP / "cwork" / "tools"))
import iu_run  # noqa: E402

iu_run.CAP = CAP
iu_run.CSRC = CSRC


def git(*args):
    return subprocess.run(["git", *args], capture_output=True,
                          text=True, cwd=REPO).stdout.strip()


def touched_since(commit, rel):
    return bool(git("log", "--format=%H", f"{commit}..HEAD",
                    "--", rel))


def load_iu_rows():
    out = {}
    for ln in IU_ROWS.read_text().splitlines():
        if ln.strip():
            r = json.loads(ln)
            out[r["address"]] = r
    return out


def load_c_candidates():
    """address -> [ {source, symbol, build, size, tranche,
    src_sha256?} ] from every tranche's selection/pool
    artefacts, newest tranche first."""
    import glob as g
    files = [
        (DECOMP / "cwork" / "ir6" / "pool.json"),
        (DECOMP / "cwork" / "ir5" / "pool.json"),
    ]
    files += [Path(p) for p in sorted(
        g.glob(str(DECOMP / "cwork" / "ir4" / "sel-*.json")))]
    files += [Path(p) for p in sorted(
        g.glob(str(DECOMP / "cwork" / "ir3" / "sel-*.json")))]
    files += [Path(p) for p in sorted(
        g.glob(str(DECOMP / "cwork" / "ir2" / "sel-*.json")))]
    files += [DECOMP / "cwork" / "ir-selection.json"]
    out = {}
    for f in files:
        if not f.exists():
            continue
        try:
            rows = json.loads(f.read_text())
        except Exception:
            continue
        if isinstance(rows, dict):
            rows = rows.get("rows", [])
        for r in rows:
            if "address" in r and "source" in r and \
                    "symbol" in r:
                out.setdefault(r["address"], []).append(r)
    return out


def load_ir_tables():
    import glob as g
    tabs = {}
    pats = [str(DECOMP / "cwork" / "ir-table-*.json"),
            str(DECOMP / "cwork" / "ir2" / "table-*.json"),
            str(DECOMP / "cwork" / "ir3" / "table-*.json"),
            str(DECOMP / "cwork" / "ir4" / "table-*.json"),
            str(DECOMP / "cwork" / "ir5" / "table-*.json"),
            str(DECOMP / "cwork" / "ir6" / "table-*.json")]
    files = []
    for p in pats:
        files += [Path(x) for x in sorted(g.glob(p))]
    for f in files:
        try:
            t = json.loads(f.read_text())
        except Exception:
            continue
        for r in t.get("rows", []):
            if r.get("decision") == "keep":
                tabs[r["address"]] = r
    return tabs


def placed_population():
    rep = json.loads(ON_REPORT.read_text())
    spans = {int(c["addr"], 16): c["span"]
             for c in rep["change_set"]
             if c["class"] == "source-rust"}
    out = []
    for p in rep["rust_ports"]["placed"]:
        if "not_placed" in p:
            continue
        out.append({"address": p["addr"],
                    "audited_span": spans[int(p["addr"], 16)],
                    "rs_source": p["source"],
                    "entry": p["entry"],
                    "config": p["config"]})
    return out


def resolve_c(rec_addr, candidates, ledger_row):
    """Pick the C-source record for a placed record:
    first candidate whose recovered content hashes to the
    candidate's recorded src_sha256; else the first
    candidate, flagged unverified."""
    cands = candidates.get(rec_addr, [])
    fallback = None
    for cand in cands:
        rec = {"address": rec_addr,
               "c_source": cand["source"],
               "c_symbol": cand["symbol"]}
        try:
            dst = iu_run.recover_c_source(rec)
        except Exception:
            continue
        if fallback is None:
            fallback = (cand, False)
        want = cand.get("src_sha256")
        if want and hashlib.sha256(
                dst.read_bytes()).hexdigest() == want:
            return cand, True
        if not want:
            return cand, False
    if fallback:
        return fallback
    return None, False


def done_rows():
    out = {}
    if ROWS.exists():
        for ln in ROWS.read_text().splitlines():
            if ln.strip():
                r = json.loads(ln)
                out[r["address"]] = r
    return out


def main():
    args = sys.argv[1:]
    only = None
    limit = None
    if "--only" in args:
        only = set(args[args.index("--only") + 1].split(","))
    if "--limit" in args:
        limit = int(args[args.index("--limit") + 1])
    if "--summarise" in args:
        return summarise()
    assert subprocess.run(
        ["git", "merge-base", "--is-ancestor", IU_COMMIT,
         "HEAD"], cwd=REPO).returncode == 0, \
        "IU commit is not an ancestor of HEAD"
    pop = placed_population()
    iu = load_iu_rows()
    cands = load_c_candidates()
    tabs = load_ir_tables()
    ledger = json.loads((DECOMP / "ledger.json").read_text())
    census = {f["address"]: f["size"] for f in json.loads(
        (DECOMP / "census-s865.json").read_text())["functions"]}
    CAP.mkdir(parents=True, exist_ok=True)
    CSRC.mkdir(parents=True, exist_ok=True)
    done = done_rows()
    n = 0
    for p in pop:
        addr = p["address"]
        if only and addr not in only:
            continue
        prev = done.get(addr)
        if prev and prev.get("status") in (
                "done", "validation-failed", "iu-reused"):
            continue
        if limit is not None and n >= limit:
            break
        n += 1
        t0 = time.time()
        row = {"address": addr, "audited_span": p["audited_span"],
               "rs_source": p["rs_source"]}
        try:
            iurow = iu.get(addr)
            rs_rel = "decomp/" + p["rs_source"]
            cand, verified = resolve_c(
                addr, cands, ledger.get(addr, {}))
            c_rel_path = ("decomp/" + cand["source"]) if cand \
                else None
            c_in_tree = bool(c_rel_path) and \
                (DECOMP / cand["source"]).exists()
            reusable = (
                iurow is not None
                and iurow.get("status") == "done"
                and not iurow.get("validation")
                and iurow.get("rs_text_bytes") == p["audited_span"]
                and not touched_since(IU_COMMIT, rs_rel)
                and not (c_in_tree and touched_since(
                    IU_COMMIT, c_rel_path)))
            if reusable:
                row.update({
                    "status": "iu-reused",
                    "measured_by": "iu-snapshot-1",
                    "c_insns": iurow["c_insns"],
                    "rs_insns": iurow["rs_insns"],
                    "orig_insns": iurow["orig_insns"],
                    "ratio": iurow["ratio"],
                    "c_text_bytes": iurow["c_text_bytes"],
                    "rs_text_bytes": iurow["rs_text_bytes"],
                    "cases_intersection":
                        iurow["cases_intersection"],
                    "validation": []})
            else:
                if cand is None:
                    raise RuntimeError(
                        "no C-source candidate resolvable")
                cc = ledger.get(addr, {}).get(
                    "c_conversion") or {}
                rec = {
                    "address": addr,
                    "size": census[int(addr, 16)],
                    "build": cand.get("build") or cc.get(
                        "probe_semantic_build") or "gcc13@-Os",
                    "c_source": cand["source"],
                    "c_symbol": cand["symbol"],
                    "rs_source": p["rs_source"],
                    "rs_symbol": p["rs_source"][
                        len("src/rust/"):-len(".rs")],
                    "tranche": cand.get("tranche"),
                }
                iu_run.recover_c_source(rec)
                c_rel = f"cwork/jv/csrc/{rec['c_symbol']}.c"
                c_drv, c_cap, c_dt = iu_run.run_leg(
                    "c", rec, c_rel, rec["c_symbol"], "c")
                rs_drv, rs_cap, rs_dt = iu_run.run_leg(
                    "rs", rec, rec["rs_source"],
                    rec["rs_symbol"], "rs")
                mrow = iu_run.analyse(
                    rec, c_drv, c_cap, rs_drv, rs_cap,
                    tabs.get(addr))
                # IU §5's quarantine shape, JV treatment: a
                # validation entry that is ONLY the RS leg's
                # cand_text_bytes differing from a stale
                # IR-era table (the port was refactored after
                # its table was written) does not impugn the
                # counts when the fresh rs_text_bytes equals
                # the placed audited span — the placed bytes
                # are what JV measures. IU recorded the same
                # pair's counts as measured cleanly. Any other
                # validation entry stands.
                kept_val = []
                for v in mrow["validation"]:
                    if v.startswith("RS leg aggregate") and \
                            "IR variant" in v and \
                            mrow["rs_text_bytes"] == \
                            p["audited_span"]:
                        mrow["table_stale_note"] = v
                    else:
                        kept_val.append(v)
                mrow["validation"] = kept_val
                mrow["status"] = "done" if not \
                    mrow["validation"] else "validation-failed"
                mrow["measured_by"] = "jv-fresh"
                mrow["c_source_verified"] = verified
                mrow["leg_secs"] = [c_dt, rs_dt]
                row.update(mrow)
            row["secs"] = round(time.time() - t0, 1)
        except Exception as e:
            row.update({"status": "error",
                        "error": str(e)[:500],
                        "secs": round(time.time() - t0, 1)})
        with ROWS.open("a") as f:
            f.write(json.dumps(row) + "\n")
        print(f"{addr} {row['status']} "
              f"ratio={row.get('ratio')} "
              f"cases={row.get('cases_intersection')} "
              f"{row['secs']}s", flush=True)
    return 0


def summarise():
    import statistics
    pop = placed_population()
    rows = done_rows()
    recs, unmeasured, failed = [], [], []
    for p in pop:
        r = rows.get(p["address"])
        if r is None or r.get("status") == "error":
            unmeasured.append({
                "address": p["address"],
                "reason": (r or {}).get(
                    "error", "not measured")})
        elif r.get("status") == "validation-failed":
            failed.append({"address": p["address"],
                           "validation": r.get("validation")})
        else:
            recs.append({
                "address": p["address"],
                "audited_span": p["audited_span"],
                "rs_source": p["rs_source"],
                "measured_by": r["measured_by"],
                "c_insns": r["c_insns"],
                "rs_insns": r["rs_insns"],
                "orig_insns": r["orig_insns"],
                "ratio": r["ratio"],
                "cases_intersection": r["cases_intersection"]})
    ratios = sorted(r["ratio"] for r in recs
                    if r["ratio"] is not None)
    def pct(q):
        return ratios[min(len(ratios) - 1,
                          int(q * len(ratios)))] if ratios \
            else None
    doc = {
        "metric": "executed instructions in-span under "
                  "Unicorn (ae2run counting route), formed "
                  "case corpus, EMULATOR numbers — not "
                  "hardware cycles",
        "population_placed_sections": len(pop),
        "measured": len(recs),
        "validation_failed": failed,
        "unmeasured": unmeasured,
        "totals": {
            "c_insns": sum(r["c_insns"] for r in recs),
            "rs_insns": sum(r["rs_insns"] for r in recs),
            "orig_insns": sum(r["orig_insns"] for r in recs),
        },
        "distribution": {
            "min": ratios[0] if ratios else None,
            "p25": pct(0.25),
            "median": statistics.median(ratios)
            if ratios else None,
            "p75": pct(0.75),
            "max": ratios[-1] if ratios else None,
            "corpus_ratio": (
                sum(r["rs_insns"] for r in recs) /
                sum(r["c_insns"] for r in recs))
            if recs else None,
            "bands": {
                "<0.95": sum(1 for x in ratios if x < 0.95),
                "0.95-1.05": sum(1 for x in ratios
                                 if 0.95 <= x <= 1.05),
                "1.05-1.25": sum(1 for x in ratios
                                 if 1.05 < x <= 1.25),
                ">1.25": sum(1 for x in ratios if x > 1.25),
            },
        },
        "records": recs,
    }
    (JV / "jv-benchmarks.json").write_text(
        json.dumps(doc, indent=1) + "\n")
    print(f"measured {len(recs)}/{len(pop)} placed; "
          f"validation-failed {len(failed)}; "
          f"unmeasured {len(unmeasured)}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
