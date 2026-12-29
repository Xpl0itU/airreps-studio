"""mj_run — Task MJ orchestrator: IU benchmark snapshot 3.
LB's counting route, bands and validation design,
unchanged (lb_run / RESULTS-LB §2); the population is
extended to every Rust port standing on origin/main at
the as-of commit: the full IR..IR9 payload union (480
keeps). Rows/captures written under cwork/mj/ so
snapshots 1-2 data is untouched. Deltas from lb_run,
each forced by the tree moving since snapshot 2:
(1) selection reads the IR..IR9 payloads and the
ir2..ir9 selection files; IR tables load from the
ir2..ir6 dirs as in LB plus the ir7/ir8/ir9 merged
table-b*.json files only (the .part/.sel fragments in
those dirs are partial runs; the merged file is the
table of record, and loading both would double-count);
(2) the post-IR rewrite excuse set grows by the
tranches that landed after snapshot 2 and changed
port internals by design — IV4/IV5/IV6 refactors,
ME's four port fixes, LX's two port repairs — while
JD/IT/IT2/LV restatements stay in the zero-delta note
class (a mismatch there is NOT excused);
(3) recover_c_source first copies the C source from
the working tree when it still stands there (the 32
IR9 keeps whose C sources were never deleted — their
ledger rows still name the C file); the git
deletion-commit recovery is unchanged otherwise;
(4) an aggregate mismatch confined to the comparable
field, with the two legs measuring the same comparable
(lockstep), is recorded in table_check as chain
corpus drift instead of failing validation — the
formed corpus re-formed under the post-KZ chain
(Task JR's coverage-drift class; verdict, failures,
blocks and .text still have to match the IR table
exactly on the leg in question, and the post-IR
rewrite excuse keeps precedence on the RS leg).

Per record, two adjudications through iu_driver.py,
both legs on an AE2RUN_BIN-pinned counting build of
the ae2run daemon with IU_COUNT=1; ratio over the
case-key intersection of the two legs, exactly as
IU/LB. Failed records are reported, never silently
dropped from the accounting.

Usage:
  mj_run.py [--limit N] [--only 0xADDR,...] [--list]
"""
import json
import subprocess
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
REPO = DECOMP.parent
IU = DECOMP / "cwork" / "mj"
CSRC = IU / "csrc"
CAP = IU / "cap"
ROWS = IU / "mj-rows.jsonl"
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
                      ("adjudication-ir6.json", "IR6"),
                      ("adjudication-ir7.json", "IR7"),
                      ("adjudication-ir8.json", "IR8"),
                      ("adjudication-ir9.json", "IR9")):
        p = json.loads((DECOMP / "cwork" / name).read_text())
        for a, row in p.get("adjudications", p).items():
            keeps.append(a)
            port_tranche[a] = tag
            if isinstance(row, dict) and row.get("source"):
                payload_src[a] = row["source"]
    sel = {}
    import glob
    files = [DECOMP / "cwork" / "ir-selection.json"]
    for d in ("ir2", "ir3", "ir4", "ir5", "ir6", "ir7",
              "ir8", "ir9"):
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
            ("adjudication-iv4.json", "IV4", excuse),
            ("adjudication-iv5.json", "IV5", excuse),
            ("adjudication-iv6.json", "IV6", excuse),
            ("adjudication-ju.json", "JU", excuse),
            ("adjudication-ix.json", "IX", excuse),
            ("adjudication-me.json", "ME", excuse),
            ("adjudication-lx.json", "LX", excuse),
            ("adjudication-jd.json", "JD", note),
            ("adjudication-it.json", "IT", note),
            ("adjudication-it2.json", "IT2", note),
            ("adjudication-lv.json", "LV", note)):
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
    import re
    for d in ("ir7", "ir8", "ir9"):
        files += [f for f in sorted(
            (DECOMP / "cwork" / d).glob("table-*.json"))
            if re.fullmatch(r"table-b[0-9a-z]+\.json",
                            f.name)]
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
    live = REPO / rel
    if live.exists():
        dst.write_text(live.read_text())
        return dst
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
            _ca, _ta = agg_key(c_drv), table_key(tab["baseline"])
            _only_comp = all(
                _ca[i] == _ta[i] for i in (0, 2, 3, 4, 5))
            if _only_comp and \
                    c_drv["comparable"] == rs_drv["comparable"]:
                row["table_check"].append(
                    f"C leg comparable {c_drv['comparable']} "
                    f"!= IR baseline {_ta[1]} with all other "
                    f"aggregate fields equal and the RS leg "
                    f"in lockstep — chain corpus drift "
                    f"(post-KZ case formation), not a "
                    f"validation failure")
            else:
                row["validation"].append(
                    f"C leg aggregate {_ca} != IR "
                    f"baseline {_ta}")
        if agg_key(rs_drv) != table_key(tab["variant"]):
            msg = (f"RS leg aggregate {agg_key(rs_drv)} != IR "
                   f"variant {table_key(tab['variant'])}")
            if rec.get("touched_by"):
                row["table_check"].append(
                    msg + f" — stale table, post-IR rewrite "
                    f"by {'/'.join(rec['touched_by'])}")
            elif all(agg_key(rs_drv)[i] ==
                     table_key(tab["variant"])[i]
                     for i in (0, 2, 3, 4, 5)) and \
                    c_drv["comparable"] == rs_drv["comparable"]:
                row["table_check"].append(
                    msg + " — comparable-only, RS leg in "
                    "lockstep with the C leg: chain corpus "
                    "drift (post-KZ case formation), not a "
                    "validation failure")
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
            c_rel = f"cwork/mj/csrc/{rec['c_symbol']}.c"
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
