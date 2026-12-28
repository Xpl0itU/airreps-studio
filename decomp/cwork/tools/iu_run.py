#!/usr/bin/env python3
"""iu_run — Task IU orchestrator: C-vs-Rust executed-
instruction benchmarks over the integrated ported
population (snapshot 1: IR/IR2/IR3/IR4 = 209 records;
the selection is built from the adjudication-ir*.json
payloads, so a later snapshot tranche re-runs this
unchanged against its larger population).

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
IU = DECOMP / "cwork" / "iu"
CSRC = IU / "csrc"
CAP = IU / "cap"
ROWS = IU / "iu-rows.jsonl"
PY = Path.home() / "workspace/airreps/decomp-tools" / \
    "venv" / "bin" / "python3"
DRIVER = DECOMP / "tools" / "fw-opt" / "iu_driver.py"
DAEMON = DECOMP / "tools" / "ae2run" / "target-iu" / \
    "release" / "ae2run"


def load_selection():
    keeps = []
    port_tranche = {}
    for name, tag in (("adjudication-ir.json", "IR"),
                      ("adjudication-ir2.json", "IR2"),
                      ("adjudication-ir3.json", "IR3"),
                      ("adjudication-ir4.json", "IR4")):
        p = json.loads((DECOMP / "cwork" / name).read_text())
        for a in p.get("adjudications", p).keys():
            keeps.append(a)
            port_tranche[a] = tag
    sel = {}
    import glob
    files = [DECOMP / "cwork" / "ir-selection.json"]
    files += sorted((DECOMP / "cwork" / "ir2").glob("sel-*.json"))
    files += sorted((DECOMP / "cwork" / "ir3").glob("sel-*.json"))
    files += sorted((DECOMP / "cwork" / "ir4").glob("sel-*.json"))
    for f in files:
        for r in json.loads(f.read_text()):
            sel[r["address"]] = r
    led = json.loads((DECOMP / "ledger.json").read_text())
    out = []
    for addr in sorted(set(keeps)):
        s = sel[addr]
        rs_src = led[addr]["c_conversion"]["source"]
        assert rs_src.startswith("src/rust/"), (addr, rs_src)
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
        })
    return out


def load_ir_tables():
    import glob
    tabs = {}
    files = sorted((DECOMP / "cwork").glob("ir-table-*.json"))
    files += sorted((DECOMP / "cwork" / "ir2").glob("table-*.json"))
    files += sorted((DECOMP / "cwork" / "ir3").glob("table-*.json"))
    files += sorted((DECOMP / "cwork" / "ir4").glob("table-*.json"))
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
           "c_text_bytes": c_drv["cand_text_bytes"],
           "rs_text_bytes": rs_drv["cand_text_bytes"],
           "blocks_covered": c_drv["blocks_covered"],
           "blocks_total": c_drv["blocks_total"],
           "validation": []}
    if tab is not None:
        if agg_key(c_drv) != table_key(tab["baseline"]):
            row["validation"].append(
                f"C leg aggregate {agg_key(c_drv)} != IR "
                f"baseline {table_key(tab['baseline'])}")
        if agg_key(rs_drv) != table_key(tab["variant"]):
            row["validation"].append(
                f"RS leg aggregate {agg_key(rs_drv)} != IR "
                f"variant {table_key(tab['variant'])}")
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
    if "--list" in args:
        print(f"{len(sel)} records; {len(tabs)} IR table rows")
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
            c_rel = f"cwork/iu/csrc/{rec['c_symbol']}.c"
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
