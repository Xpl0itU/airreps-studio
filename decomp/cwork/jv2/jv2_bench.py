#!/usr/bin/env python3
"""jv2_bench — Task JV2 per-record executed-instruction
counts for the v5 placed Rust set (150 entries, 149 spans),
on MJ snapshot 3's counting route (mj_run legs/analyse,
IU counting daemon pinned by sha in RESULTS-JV2).

Per record, counts come from exactly one of:
  * "mj-reused" — MJ snapshot 3's row, reused only when
    the record's current .rs source is byte-identical
    (sha256) to the source at MJ's as-of commit 62d8b53c9
    AND its placed config is gcc13@-Os (MJ's config).
  * "jv2-fresh" — both legs re-run here on the current
    tree's sources through mj_run.run_leg/analyse at the
    record's placed config (gcc13@-Os or gcc13@-Oz).
    A validation entry that is only the RS leg's
    cand_text_bytes differing from a stale IR-era table
    does not impugn the counts when the fresh
    rs_text_bytes equals the record's audited span
    (JV's treatment, RESULTS-JV §5); any other validation
    entry stands and the record is validation-failed.

Rows append to jv2-rows.jsonl as they complete; re-running
skips finished records. --summarise folds all rows (reuse
+ fresh) into jv2-benchmarks.json.

ALL figures are EMULATOR numbers: executed-instruction
counts under Unicorn over the formed case corpus. They
are not hardware cycles or timings.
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
ROWS = HERE / "jv2-rows.jsonl"
ON_REPORT = HERE / "on-report.json"
MJ_ROWS = DECOMP / "cwork" / "mj" / "mj-rows.jsonl"
MJ_COMMIT = "62d8b53c9"
sys.path.insert(0, str(DECOMP / "cwork" / "tools"))
import mj_run  # noqa: E402

mj_run.CAP = HERE / "cap"
mj_run.CSRC = HERE / "csrc"


def git_show(commit, rel):
    p = subprocess.run(["git", "show", f"{commit}:{rel}"],
                       capture_output=True, cwd=REPO)
    return p.stdout if p.returncode == 0 else None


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


def load_mj_rows():
    out = {}
    for ln in MJ_ROWS.read_text().splitlines():
        if ln.strip():
            r = json.loads(ln)
            out[r["address"]] = r
    return out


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
    if "--summarise" in args:
        return summarise()
    pop = placed_population()
    mj = load_mj_rows()
    sel = {r["address"]: r for r in mj_run.load_selection()}
    tabs = mj_run.load_ir_tables()
    mj_run.CAP.mkdir(parents=True, exist_ok=True)
    mj_run.CSRC.mkdir(parents=True, exist_ok=True)
    done = done_rows()
    for p in pop:
        addr = p["address"]
        prev = done.get(addr)
        if prev and prev.get("status") in (
                "done", "validation-failed", "mj-reused"):
            continue
        t0 = time.time()
        row = {"address": addr, "audited_span": p["audited_span"],
               "rs_source": p["rs_source"], "config": p["config"]}
        try:
            mjrow = mj.get(addr)
            cur = (REPO / "decomp" / p["rs_source"]).read_bytes()
            old = git_show(MJ_COMMIT, "decomp/" + p["rs_source"])
            ident = old is not None and \
                hashlib.sha256(old).hexdigest() == \
                hashlib.sha256(cur).hexdigest()
            row["rs_sha256"] = hashlib.sha256(cur).hexdigest()
            row["rs_identical_to_mj"] = ident
            if ident and p["config"] == "gcc13@-Os" \
                    and mjrow is not None \
                    and mjrow.get("status") == "done" \
                    and mjrow.get("build") == "gcc13@-Os" \
                    and not mjrow.get("validation"):
                row.update({
                    "status": "mj-reused",
                    "measured_by": "mj-snapshot-3",
                    "c_insns": mjrow["c_insns"],
                    "rs_insns": mjrow["rs_insns"],
                    "orig_insns": mjrow["orig_insns"],
                    "ratio": mjrow["ratio"],
                    "c_text_bytes": mjrow["c_text_bytes"],
                    "rs_text_bytes": mjrow["rs_text_bytes"],
                    "cases_intersection":
                        mjrow["cases_intersection"],
                    "validation": []})
            else:
                base = sel.get(addr)
                if base is None:
                    raise RuntimeError("no selection record")
                rec = dict(base)
                rec["build"] = p["config"]
                rec["rs_source"] = p["rs_source"]
                rec["rs_symbol"] = p["rs_source"][
                    len("src/rust/"):-len(".rs")]
                mj_run.recover_c_source(rec)
                c_rel = f"cwork/jv2/csrc/{rec['c_symbol']}.c"
                c_drv, c_cap, c_dt = mj_run.run_leg(
                    "c", rec, c_rel, rec["c_symbol"], "c")
                rs_drv, rs_cap, rs_dt = mj_run.run_leg(
                    "rs", rec, rec["rs_source"],
                    rec["rs_symbol"], "rs")
                mrow = mj_run.analyse(
                    rec, c_drv, c_cap, rs_drv, rs_cap,
                    tabs.get(addr))
                kept = []
                for v in mrow["validation"]:
                    if v.startswith("RS leg aggregate") and \
                            mrow["rs_text_bytes"] == \
                            p["audited_span"]:
                        mrow.setdefault("table_stale_note",
                                        []).append(v)
                    else:
                        kept.append(v)
                mrow["validation"] = kept
                mrow["status"] = "done" if not kept else \
                    "validation-failed"
                mrow["measured_by"] = "jv2-fresh"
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
                "reason": (r or {}).get("error", "not measured")})
        elif r.get("status") == "validation-failed":
            failed.append({"address": p["address"],
                           "validation": r.get("validation")})
        else:
            recs.append({
                "address": p["address"],
                "audited_span": p["audited_span"],
                "rs_source": p["rs_source"],
                "config": p["config"],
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
                          int(q * len(ratios)))] if ratios else None
    doc = {
        "metric": "executed instructions in-span under "
                  "Unicorn (ae2run counting route), formed "
                  "case corpus, EMULATOR numbers — not "
                  "hardware cycles",
        "population_placed_sections": len(pop),
        "measured": len(recs),
        "reuse_mj": sum(1 for r in recs
                        if r["measured_by"] == "mj-snapshot-3"),
        "fresh_jv2": sum(1 for r in recs
                         if r["measured_by"] == "jv2-fresh"),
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
            "median": statistics.median(ratios) if ratios else None,
            "p75": pct(0.75),
            "max": ratios[-1] if ratios else None,
            "corpus_ratio": (
                sum(r["rs_insns"] for r in recs) /
                sum(r["c_insns"] for r in recs)) if recs else None,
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
    (HERE / "jv2-benchmarks.json").write_text(
        json.dumps(doc, indent=1) + "\n")
    print(f"measured {len(recs)}/{len(pop)} placed; "
          f"reuse {doc['reuse_mj']}; fresh {doc['fresh_jv2']}; "
          f"validation-failed {len(failed)}; "
          f"unmeasured {len(unmeasured)}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
