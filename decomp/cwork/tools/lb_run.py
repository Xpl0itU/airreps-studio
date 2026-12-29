#!/usr/bin/env python3
"""lb_run — Task LB orchestrator: IU snapshot 2.
Same counting route, bands and validation design as
iu_run (snapshot 1); population extended to the full
329-record port population (IR..IR6 payloads; IX demos
are a subset of the IR union, verified at build time),
rows/captures written under cwork/lb/ so snapshot 1's
data is untouched. Two deliberate deltas from iu_run,
both forced by the tree moving since snapshot 1:
(1) rs_source comes from the ledger where it already
names the Rust file, else from the record's port
payload (IR6's 60 rows are not yet ledger-integrated);
(2) an RS-leg aggregate mismatch against the IR-era
table is a quarantine only when no post-IR rewrite
payload (IV/IV2/IV3/JD/JU/IT) names the record — for
rewritten records the IR table is stale by construction
(IU RESULTS §5's own quarantine explanation) and the
mismatch is recorded in row['table_check'] instead.
Internal cross-leg validation is unchanged and remains
the quarantine criterion for every record.

Per record, two adjudications through iu_driver.py (the
standing fw-opt drivers + a capture wrapper), both legs
on an AE2RUN_BIN-pinned counting build of the ae2run
daemon with IU_COUNT=1:

  C leg   fw_opt_driver.py on the record's readable C
          source, recovered from git at the deletion
          commit (a keep's C source leaves the tree; the
          pre-deletion content is exactly what IR
          baselined) into cwork/iu/csrc/.
  RS leg  fw_opt_driver_rs.py on the ledger's Rust
          source.

The capture wrapper records every pair/pair_batch case
(case key = case no + regs + scratch digest) with its
status and per-side in-span instruction counts. The
record's ratio is over the case-key intersection of the
two legs: sum(Rust cand insns) / sum(C cand insns).
Original-side counts must agree per case across the legs
(same original bytes, same formed cases) — a disagreement
fails the record's validation, as does any driver
aggregate (verdict, comparable, failures, blocks,
cand_text_bytes) differing from the IR tables' recorded
baseline/variant for that record. Failed records are
reported, never silently dropped from the accounting.

Rows append to cwork/iu/iu-rows.jsonl as they complete
(a kill loses at most the in-flight record); re-running
skips rows already recorded as done/validation-failed.

Usage:
  iu_run.py [--limit N] [--only 0xADDR,...] [--list]
"""
import json
import subprocess
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
REPO = DECOMP.parent
IU = DECOMP / "cwork" / "lb"
CSRC = IU / "csrc"
CAP = IU / "cap"
ROWS = IU / "lb-rows.jsonl"
PY = Path.home() / "workspace/airreps/decomp-tools" / \
    "venv" / "bin" / "python3"
DRIVER = DECOMP / "tools" / "fw-opt" / "iu_driver.py"
DAEMON = DECOMP / "tools" / "ae2run" / "target-iu" / \
    "release" / "ae2run"


def load_selection():
    keeps = []
    port_tranche = {}
    payload_src = {}
    for name, tag in (("adjudication-ir.json", "IR"),
                      ("adjudication-ir2.json", "IR2"),
                      ("adjudication-ir3.json", "IR3"),
                      ("adjudication-ir4.json", "IR4"),
                      ("adjudication-ir5.json", "IR5"),
                      ("adjudication-ir6.json", "IR6")):
        p = json.loads((DECOMP / "cwork" / name).read_text())
        for a, row in p.get("adjudications", p).items():
            keeps.append(a)
            port_tranche[a] = tag
            if isinstance(row, dict) and row.get("source"):
                payload_src[a] = row["source"]
    sel = {}
    import glob
    files = [DECOMP / "cwork" / "ir-selection.json"]
    for d in ("ir2", "ir3", "ir4", "ir5", "ir6"):
        files += sorted((DECOMP / "cwork" / d).glob("sel-*.json"))
    for f in files:
        for r in json.loads(f.read_text()):
            sel[r["address"]] = r
    led = json.loads((DECOMP / "ledger.json").read_text())
    out = []
    for addr in sorted(set(keeps)):
        s = sel[addr]
        conv = led[addr].get("c_conversion", {})
        rs_src = conv.get("source", "")
        if not rs_src.startswith("src/rust/"):
            rs_src = payload_src[addr]
        assert rs_src.startswith("src/rust/"), (addr, rs_src)
        assert (DECOMP / rs_src).exists(), (addr, rs_src)
        out.append({
            "address": addr,
            "size": s["size"],
            "build": s["build"],
            "c_source": s["source"],
            "c_symbol": s["symbol"],
            "rs_source": rs_src,
            "rs_symbol": rs_src[len("src/rust/"):-len(".rs")],
            "tranche": s.get("tranche"),
            "port_tranche": port_tranche[addr],
            "ledger_by": conv.get("by"),
        })
    return out


def load_touched():
    """Post-IR rewrites of a record's port source.
    Returns (excuse, note): IV/IV2/IV3 refactors, JU's
    placement clears (RESULTS-JU lists changed .text,
    e.g. 0x081d6d98 300->256) and IX's v2 restatements
    changed port internals / .text by design, so their
    records' IR-era tables are stale (mismatch excused,
    recorded in table_check). JD/IT restatements were
    gated on zero .text delta / exact holds, so a
    mismatch there is NOT excused — it quarantines like
    any other; the payload names are still recorded
    for the report."""
    excuse, note = {}, {}
    for name, tag, dst in (
            ("adjudication-iv.json", "IV", excuse),
            ("adjudication-iv2.json", "IV2", excuse),
            ("adjudication-iv3.json", "IV3", excuse),
            ("adjudication-ju.json", "JU", excuse),
            ("adjudication-ix.json", "IX", excuse),
            ("adjudication-jd.json", "JD", note),
            ("adjudication-it.json", "IT", note)):
        p = DECOMP / "cwork" / name
        if not p.exists():
            continue
        d = json.loads(p.read_text())
        for a in d.get("adjudications", d).keys():
            dst.setdefault(a, []).append(tag)
    return excuse, note


def load_ir_tables():
    import glob
    tabs = {}
    files = sorted((DECOMP / "cwork").glob("ir-table-*.json"))
    files += sorted((DECOMP / "cwork" / "ir2").glob("table-*.json"))
    files += sorted((DECOMP / "cwork" / "ir3").glob("table-*.json"))
    files += sorted((DECOMP / "cwork" / "ir4").glob("table-*.json"))
    files += sorted((DECOMP / "cwork" / "ir5").glob("table-*.json"))
    files += sorted((DECOMP / "cwork" / "ir6").glob("table-*.json"))
    for f in files:
        t = json.loads(f.read_text())
        for r in t["rows"]:
            if r.get("decision") == "keep":
                tabs[r["address"]] = r
    return tabs


def recover_c_source(rec):
    dst = CSRC / f"{rec['c_symbol']}.c"
    if dst.exists():
        return dst
    rel = "decomp/" + rec["c_source"]
    c = subprocess.run(
        ["git", "log", "--diff-filter=D", "--format=%H",
         "-1", "--", rel],
        capture_output=True, text=True, cwd=REPO).stdout.strip()
    if not c:
        raise RuntimeError(f"no deletion commit for {rel}")
    out = subprocess.run(["git", "show", f"{c}^:{rel}"],
                         capture_output=True, text=True, cwd=REPO)
    if out.returncode != 0 or not out.stdout:
        raise RuntimeError(f"git show failed for {rel}@{c}")
    dst.write_text(out.stdout)
    return dst


def run_leg(mode, rec, src_rel, symbol, tag):
    cap_path = CAP / f"{rec['address'][2:]}_{tag}.json"
    env = dict(__import__("os").environ)
    env["AE2RUN_BIN"] = str(DAEMON)
    env["IU_COUNT"] = "1"
    env["IU_CAPTURE"] = str(cap_path)
    t0 = time.time()
    p = subprocess.run(
        [str(PY), str(DRIVER), mode, rec["address"],
         str(rec["size"]), src_rel, rec["build"], symbol],
        capture_output=True, text=True, cwd=REPO, env=env)
    dt = round(time.time() - t0, 1)
    line = None
    for ln in reversed(p.stdout.splitlines()):
        if ln.strip().startswith("{"):
            line = ln
            break
    if p.returncode != 0 or line is None:
        tail = "\n".join((p.stderr or "").splitlines()[-4:])
        raise RuntimeError(f"{tag} leg driver failed: {tail}")
    cap = json.loads(cap_path.read_text())
    return json.loads(line), cap, dt


def agg_key(d):
    return (d["verdict"], d["comparable"], d["failures"],
            d["blocks_covered"], d["blocks_total"],
            d["cand_text_bytes"])


def table_key(d):
    return (d["verdict"], d["comparable"], d["failures"],
            d["blocks_covered"], d["blocks_total"],
            d["cand_text_bytes"])


def analyse(rec, c_drv, c_cap, rs_drv, rs_cap, tab):
    """-> (row dict). Raises nothing; problems land in
    row['validation']."""
    row = {"address": rec["address"], "size": rec["size"],
           "build": rec["build"], "c_symbol": rec["c_symbol"],
           "rs_symbol": rec["rs_symbol"],
           "tranche": rec.get("tranche"),
           "port_tranche": rec.get("port_tranche"),
           "ledger_by": rec.get("ledger_by"),
           "touched_by": rec.get("touched_by", []),
           "noted_by": rec.get("noted_by", []),
           "c_text_bytes": c_drv["cand_text_bytes"],
           "rs_text_bytes": rs_drv["cand_text_bytes"],
           "blocks_covered": c_drv["blocks_covered"],
           "blocks_total": c_drv["blocks_total"],
           "validation": []}
    row["table_check"] = []
    if tab is not None:
        if agg_key(c_drv) != table_key(tab["baseline"]):
            row["validation"].append(
                f"C leg aggregate {agg_key(c_drv)} != IR "
                f"baseline {table_key(tab['baseline'])}")
        if agg_key(rs_drv) != table_key(tab["variant"]):
            msg = (f"RS leg aggregate {agg_key(rs_drv)} != IR "
                   f"variant {table_key(tab['variant'])}")
            if rec.get("touched_by"):
                row["table_check"].append(
                    msg + f" — stale table, post-IR rewrite "
                    f"by {'/'.join(rec['touched_by'])}")
            else:
                if rec.get("noted_by"):
                    msg += (f" — record restated by "
                            f"{'/'.join(rec['noted_by'])} under a "
                            f"zero-delta gate; mismatch NOT excused")
                row["validation"].append(msg)
    elif rec.get("touched_by"):
        row["table_check"].append(
            "no IR table row; post-IR rewrite by "
            + "/".join(rec["touched_by"]))
    def by_key(cap, leg):
        out = {}
        for e in cap:
            if e["o_insns"] is not None and \
                    e["c_insns"] is not None:
                prev = out.get(e["key"])
                if prev is not None and (
                        prev["o_insns"] != e["o_insns"] or
                        prev["c_insns"] != e["c_insns"]):
                    row["validation"].append(
                        f"{leg} leg: case {e['key']} repeats "
                        f"with different counts")
                out[e["key"]] = e
        return out
    ck, rk = by_key(c_cap, "C"), by_key(rs_cap, "RS")
    inter = sorted(set(ck) & set(rk))
    row["cases_c_leg"] = len(ck)
    row["cases_rs_leg"] = len(rk)
    row["cases_intersection"] = len(inter)
    if not inter:
        row["validation"].append("empty case intersection")
        return row
    o_bad = [k for k in inter
             if ck[k]["o_insns"] != rk[k]["o_insns"]]
    if o_bad:
        row["validation"].append(
            f"orig counts differ across legs on "
            f"{len(o_bad)}/{len(inter)} cases")
    s_bad = [k for k in inter
             if (ck[k]["status"], ck[k]["detail"]) !=
             (rk[k]["status"], rk[k]["detail"])]
    if s_bad:
        row["validation"].append(
            f"per-case statuses differ across legs on "
            f"{len(s_bad)}/{len(inter)} cases")
    o_tot = sum(ck[k]["o_insns"] for k in inter)
    c_tot = sum(ck[k]["c_insns"] for k in inter)
    r_tot = sum(rk[k]["c_insns"] for k in inter)
    row["orig_insns"] = o_tot
    row["c_insns"] = c_tot
    row["rs_insns"] = r_tot
    row["ratio"] = round(r_tot / c_tot, 4) if c_tot else None
    row["per_case"] = [
        {"key": k, "o": ck[k]["o_insns"],
         "c": ck[k]["c_insns"], "rs": rk[k]["c_insns"]}
        for k in inter]
    return row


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
    limit = None
    only = None
    if "--limit" in args:
        limit = int(args[args.index("--limit") + 1])
    if "--only" in args:
        only = set(args[args.index("--only") + 1].split(","))
    sel = load_selection()
    tabs = load_ir_tables()
    excuse, note = load_touched()
    for rec in sel:
        rec["touched_by"] = excuse.get(rec["address"], [])
        rec["noted_by"] = note.get(rec["address"], [])
    if "--list" in args:
        print(f"{len(sel)} records; {len(tabs)} IR table rows; "
              f"{len(excuse)} IV-refactored (table-stale) "
              f"records, {len(note)} zero-delta-noted records")
        return
    IU.mkdir(parents=True, exist_ok=True)
    CSRC.mkdir(parents=True, exist_ok=True)
    CAP.mkdir(parents=True, exist_ok=True)
    done = done_rows()
    n = 0
    for rec in sel:
        addr = rec["address"]
        if only and addr not in only:
            continue
        prev = done.get(addr)
        if prev and prev.get("status") in ("done",
                                           "validation-failed"):
            continue
        if limit is not None and n >= limit:
            break
        n += 1
        t0 = time.time()
        try:
            recover_c_source(rec)
            c_rel = f"cwork/lb/csrc/{rec['c_symbol']}.c"
            c_drv, c_cap, c_dt = run_leg(
                "c", rec, c_rel, rec["c_symbol"], "c")
            rs_drv, rs_cap, rs_dt = run_leg(
                "rs", rec, rec["rs_source"], rec["rs_symbol"],
                "rs")
            row = analyse(rec, c_drv, c_cap, rs_drv, rs_cap,
                          tabs.get(addr))
            row["status"] = "done" if not row["validation"] \
                else "validation-failed"
            row["secs"] = round(time.time() - t0, 1)
            row["leg_secs"] = [c_dt, rs_dt]
        except Exception as e:
            row = {"address": addr, "status": "error",
                   "error": str(e)[:500],
                   "secs": round(time.time() - t0, 1)}
        with ROWS.open("a") as f:
            f.write(json.dumps(row) + "\n")
        print(f"{addr} {row['status']} "
              f"ratio={row.get('ratio')} "
              f"cases={row.get('cases_intersection')} "
              f"{row['secs']}s", flush=True)


if __name__ == "__main__":
    main()
