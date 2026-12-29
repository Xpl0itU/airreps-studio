#!/usr/bin/env python3
"""nc3a_run — Task NC3-A: MZ-basis instruction counts for the
81 NC2-ported AUDIO records (the 4 pre-existing audio ports
reuse their mz-benchmarks.csv rows; see RESULTS-NC3A).

Method identical to mj_run (MZ basis): per record, two
adjudications through iu_driver.py, both legs on an
AE2RUN_BIN-pinned counting build of the ae2run daemon with
IU_COUNT=1; C/Rust executed in-span instruction totals over
the case-key intersection of the two legs. The daemon is
the in-worktree x86-64-v2 build (build.sh --v2), passed via
NC3A_DAEMON. Selection (C source, symbol, build, size,
rs_symbol) comes from the NC2 tranches' own sel files —
the same selections their gates ran. Rows written under
cwork/nc3a/; mj/ data untouched.

Cross-validation: --xval 0xADDR runs one MJ-selection
record through the identical machinery; its counts must
reproduce its mj-rows.jsonl row digit-exact before any
NC3-A row is trusted.

Usage:
  nc3a_run.py [--only 0xADDR,...] [--xval 0xADDR]
"""
import glob
import json
import os
import subprocess
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
REPO = DECOMP.parent
OUT = DECOMP / "cwork" / "nc3a"
CSRC = OUT / "csrc"
CAP = OUT / "cap"
ROWS = OUT / "nc3a-rows.jsonl"
PY = Path.home() / "workspace/airreps/decomp-tools" / \
    "venv" / "bin" / "python3"
DRIVER = DECOMP / "tools" / "fw-opt" / "iu_driver.py"
DAEMON = Path(os.environ.get(
    "NC3A_DAEMON",
    str(DECOMP / "tools" / "ae2run" / "target-v2" /
        "release" / "ae2run")))

sys.path.insert(0, str(HERE))
import mj_run  # noqa: E402  (analyse/by_key machinery, reused)


def load_selection():
    cen = json.loads((DECOMP / "cwork" / "nc" /
                      "nc-audio-census.json").read_text())
    audio = {a for a, v in cen.items()
             if v["verdict"] == "AUDIO"}
    led = json.loads((DECOMP / "ledger.json").read_text())
    pm = {}
    for n in ("nc2a", "nc2b", "nc2c"):
        pm.update(json.loads(
            (DECOMP / "cwork" / "nc" /
             f"port-meta-{n}.json").read_text()))
    sel = {}
    for pat in ("nc2a/sel-c*.json", "nc2a/sel-fix*.json",
                "nc/sel-nc2b.json", "nc2c/sel-c*.json"):
        for f in glob.glob(str(DECOMP / "cwork" / pat)):
            for r in json.loads(Path(f).read_text()):
                sel[r["address"]] = r
    out = []
    for addr in sorted(pm):
        assert addr in audio, addr
        s = sel[addr]
        conv = led[addr].get("c_conversion", {})
        rs_src = conv.get("source", "")
        assert rs_src.startswith("src/rust/"), (addr, rs_src)
        assert (DECOMP / rs_src).exists(), addr
        out.append({
            "address": addr, "size": s["size"],
            "build": s["build"], "c_source": s["source"],
            "c_symbol": s["symbol"], "rs_source": rs_src,
            "rs_symbol": s.get("rs_symbol") or
            rs_src[len("src/rust/"):-len(".rs")],
            "tranche": s.get("tranche"),
            "port_tranche": "NC2",
            "ledger_by": conv.get("by"),
            "touched_by": [], "noted_by": [],
        })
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


def recover_c_source(rec):
    dst = CSRC / f"{rec['c_symbol']}.c"
    if dst.exists():
        return dst
    live = REPO / "decomp" / rec["c_source"]
    assert live.exists(), rec["c_source"]
    dst.write_text(live.read_text())
    return dst


def do_record(rec):
    recover_c_source(rec)
    c_rel = f"cwork/nc3a/csrc/{rec['c_symbol']}.c"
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
    if "--xval" in args:
        addr = args[args.index("--xval") + 1]
        sel = {r["address"]: r
               for r in mj_run.load_selection()}
        rec = sel[addr]
        rec["touched_by"] = []
        rec["noted_by"] = []
        # mj csrc recovery writes under mj/; reuse its fn but
        # redirect the csrc dir by copying the recovered file
        mj_run.CSRC = CSRC
        mj_run.recover_c_source(rec)
        c_rel = f"cwork/nc3a/csrc/{rec['c_symbol']}.c"
        c_drv, c_cap, _ = run_leg("c", rec, c_rel,
                                  rec["c_symbol"], "c")
        rs_drv, rs_cap, _ = run_leg("rs", rec,
                                    rec["rs_source"],
                                    rec["rs_symbol"], "rs")
        row = mj_run.analyse(rec, c_drv, c_cap, rs_drv,
                             rs_cap, None)
        print(json.dumps({k: row.get(k) for k in (
            "address", "c_insns", "rs_insns", "ratio",
            "cases_intersection", "validation")}, indent=1))
        return
    only = None
    if "--only" in args:
        only = set(args[args.index("--only") + 1].split(","))
    sel = load_selection()
    print(f"{len(sel)} NC2 audio records selected",
          flush=True)
    done = done_rows()
    for rec in sel:
        addr = rec["address"]
        if only and addr not in only:
            continue
        prev = done.get(addr)
        if prev and prev.get("status") in (
                "done", "validation-failed"):
            continue
        t0 = time.time()
        try:
            row = do_record(rec)
        except Exception as e:
            row = {"address": addr, "status": "error",
                   "error": str(e)[:500]}
        row["secs"] = round(time.time() - t0, 1)
        with ROWS.open("a") as f:
            f.write(json.dumps(row) + "\n")
        print(f"{addr} {row['status']} "
              f"ratio={row.get('ratio')} "
              f"cases={row.get('cases_intersection')} "
              f"{row['secs']}s", flush=True)


if __name__ == "__main__":
    main()
