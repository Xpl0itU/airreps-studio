#!/usr/bin/env python3
"""nu_run — Task NU: MZ-basis instruction counts for snapshot 5.

Fresh counts for the records snapshot 5 cannot reuse (the
NE-T3 handover keeps and 0x082d5550, which have no landed
benchmark row) plus a stratified control sample re-measured
to cross-validate the landed rows snapshot 5 reuses.

Method identical to mj_run / nc3a_run (MZ basis): per
record, two adjudications through iu_driver.py, both legs
on an AE2RUN_BIN-pinned counting build of the ae2run
daemon with IU_COUNT=1 (the in-worktree x86-64-v2 build,
passed via NU_DAEMON); C/Rust executed in-span instruction
totals over the case-key intersection of the two legs.

Selections come from the tranches' own sel files (mj_run /
nc3a_run loaders, ne3/selection.json, nc3d/sel.json) — the
same selections their gates ran. Rows under cwork/nu/.

Usage:
  nu_run.py [--only 0xADDR,...]
"""
import json
import os
import subprocess
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
REPO = DECOMP.parent
OUT = DECOMP / "cwork" / "nu"
CSRC = OUT / "csrc"
CAP = OUT / "cap"
ROWS = OUT / "nu-rows.jsonl"
PY = Path.home() / "workspace/airreps/decomp-tools" / \
    "venv" / "bin" / "python3"
DRIVER = DECOMP / "tools" / "fw-opt" / "iu_driver.py"
DAEMON = Path(os.environ.get(
    "NU_DAEMON",
    str(DECOMP / "tools" / "ae2run" / "target-v2" /
        "release" / "ae2run")))

sys.path.insert(0, str(HERE))
import mj_run  # noqa: E402
import nc3a_run  # noqa: E402


def load_selection():
    led = json.loads((DECOMP / "ledger.json").read_text())
    out = {}
    for r in mj_run.load_selection():
        r = dict(r)
        r["origin"] = "mj"
        out[r["address"]] = r
    for r in nc3a_run.load_selection():
        r = dict(r)
        r["origin"] = "nc3a"
        out[r["address"]] = r
    ne3 = json.loads((DECOMP / "cwork" / "ne3" /
                      "selection.json").read_text())
    for s in ne3:
        addr = s["address"]
        conv = led[addr].get("c_conversion", {})
        rs_src = conv.get("source", "")
        if not rs_src.startswith("src/rust/"):
            continue  # baseline-excluded NE records: no port
        out[addr] = {
            "address": addr, "size": s["size"],
            "build": s["build"], "c_source": s["source"],
            "c_symbol": s["symbol"], "rs_source": rs_src,
            "rs_symbol": s.get("rs_symbol") or
            rs_src[len("src/rust/"):-len(".rs")],
            "tranche": s.get("tranche"),
            "port_tranche": "NE3",
            "ledger_by": conv.get("by"),
            "touched_by": [], "noted_by": [],
            "origin": "ne3"}
    nc3d = json.loads((DECOMP / "cwork" / "nc3d" /
                       "sel.json").read_text())
    for s in nc3d:
        addr = s["address"]
        conv = led[addr].get("c_conversion", {})
        rs_src = conv.get("source", "")
        assert rs_src.startswith("src/rust/"), addr
        out[addr] = {
            "address": addr, "size": s["size"],
            "build": s["build"], "c_source": s["source"],
            "c_symbol": s["symbol"], "rs_source": rs_src,
            "rs_symbol": s.get("rs_symbol") or
            rs_src[len("src/rust/"):-len(".rs")],
            "tranche": s.get("tranche"),
            "port_tranche": "NC3-5550",
            "ledger_by": conv.get("by"),
            "touched_by": [], "noted_by": [],
            "origin": "nc3d"}
    return out


def run_leg(mode, rec, src_rel, symbol, tag):
    cap_path = CAP / f"{rec['address'][2:]}_{tag}.json"
    env = dict(os.environ)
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


def do_record(rec):
    if rec["origin"] == "mj":
        mj_run.recover_c_source(rec)
        c_rel = f"cwork/mj/csrc/{rec['c_symbol']}.c"
    else:
        dst = CSRC / f"{rec['c_symbol']}.c"
        if not dst.exists():
            live = REPO / "decomp" / rec["c_source"]
            assert live.exists(), rec["c_source"]
            dst.write_text(live.read_text())
        c_rel = f"cwork/nu/csrc/{rec['c_symbol']}.c"
    c_drv, c_cap, c_dt = run_leg("c", rec, c_rel,
                                 rec["c_symbol"], "c")
    rs_drv, rs_cap, rs_dt = run_leg("rs", rec,
                                    rec["rs_source"],
                                    rec["rs_symbol"], "rs")
    row = mj_run.analyse(rec, c_drv, c_cap, rs_drv, rs_cap,
                         None)
    row["status"] = "done" if not row["validation"] \
        else "validation-failed"
    row["leg_secs"] = [c_dt, rs_dt]
    row["origin"] = rec["origin"]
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
    OUT.mkdir(parents=True, exist_ok=True)
    CSRC.mkdir(parents=True, exist_ok=True)
    CAP.mkdir(parents=True, exist_ok=True)
    only = None
    if "--only" in args:
        only = set(args[args.index("--only") + 1].split(","))
    sel = load_selection()
    print(f"{len(sel)} records selectable", flush=True)
    done = done_rows()
    for addr in sorted(sel):
        if only and addr not in only:
            continue
        prev = done.get(addr)
        if prev and prev.get("status") in (
                "done", "validation-failed"):
            print(f"{addr} already done, skipped",
                  flush=True)
            continue
        rec = sel[addr]
        t0 = time.time()
        try:
            row = do_record(rec)
        except Exception as e:
            row = {"address": addr, "status": "error",
                   "error": str(e)[:500],
                   "origin": rec["origin"]}
        row["secs"] = round(time.time() - t0, 1)
        with ROWS.open("a") as f:
            f.write(json.dumps(row) + "\n")
        print(f"{addr} {row['status']} "
              f"c={row.get('c_insns')} rs={row.get('rs_insns')} "
              f"ratio={row.get('ratio')} "
              f"cases={row.get('cases_intersection')} "
              f"{row['secs']}s", flush=True)


if __name__ == "__main__":
    main()
