#!/usr/bin/env python3
"""mo_run — Task MO one-record counting-route runner.

ME's method on MJ's route: runs one leg (the standing
port, or a variant source) through iu_driver.py with
AE2RUN_BIN pinned to the IU/LB/MJ counting build of the
ae2run daemon (copied byte-identical into this worktree,
sha256 70316643...; NOT the LV-pinned iv4-wt binary that
RESULTS-MF section 2 found dying with SIGILL on this
host), IU_COUNT=1, then recounts the record's
executed-instruction ratio against MJ's stored C-leg
capture (cwork/mj/cap/<addr>_c.json) with LB's
intersection arithmetic (me_ratio.by_key): per-case keys
intersected, cross-leg original-count and status
equality asserted/counted, instruction sums over the
intersection. All counts are EMULATOR numbers
(Unicorn/ae2run).

Usage:
  mo_run.py <addr> <tag> <rs-src-rel-to-decomp>
  mo_run.py <addr> cbase --c   (fresh C leg; recount vs
                                MJ's stored C capture as a
                                cross-check)
"""
import json
import subprocess
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
REPO = DECOMP.parent
MO = DECOMP / "cwork" / "mo"
CAP = MO / "cap"
CAP.mkdir(parents=True, exist_ok=True)
MJC = DECOMP / "cwork" / "mj" / "cap"
PY = Path.home() / "workspace/airreps/decomp-tools" / \
    "venv" / "bin" / "python3"
DRIVER = DECOMP / "tools" / "fw-opt" / "iu_driver.py"
DAEMON = DECOMP / "tools" / "ae2run" / "target-iu" / \
    "release" / "ae2run"
sys.path.insert(0, str(DECOMP / "cwork" / "tools"))
import mj_run  # noqa: E402


def by_key(cap):
    out = {}
    for e in cap:
        if e["o_insns"] is not None and e["c_insns"] is not None:
            prev = out.get(e["key"])
            assert prev is None or (
                prev["o_insns"] == e["o_insns"]
                and prev["c_insns"] == e["c_insns"]), \
                f"case {e['key']} repeats with different counts"
            out[e["key"]] = e
    return out


def recount(ck, rk):
    inter = sorted(set(ck) & set(rk))
    o_bad = [k for k in inter
             if ck[k]["o_insns"] != rk[k]["o_insns"]]
    s_bad = [k for k in inter
             if (ck[k]["status"], ck[k]["detail"])
             != (rk[k]["status"], rk[k]["detail"])]
    c_tot = sum(ck[k]["c_insns"] for k in inter)
    r_tot = sum(rk[k]["c_insns"] for k in inter)
    return {
        "cases_intersection": len(inter),
        "orig_insns": sum(ck[k]["o_insns"] for k in inter),
        "c_insns": c_tot, "rs_insns": r_tot,
        "ratio": round(r_tot / c_tot, 4) if c_tot else None,
        "orig_mismatch_cases": len(o_bad),
        "status_mismatch_cases": len(s_bad),
    }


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
        tail = "\n".join((p.stderr or "").splitlines()[-6:])
        print(json.dumps({"error": "driver failed",
                          "rc": p.returncode, "tail": tail}))
        sys.exit(1)
    return json.loads(line), json.loads(cap_path.read_text()), dt


def main():
    addr, tag = sys.argv[1], sys.argv[2]
    sel = {r["address"]: r for r in mj_run.load_selection()}
    rec = sel[addr]
    mjrow = None
    for ln in (DECOMP / "cwork" / "mj" /
               "mj-rows.jsonl").read_text().splitlines():
        if ln.strip():
            r = json.loads(ln)
            if r["address"] == addr:
                mjrow = r
                break
    ck = by_key(json.loads(
        (MJC / f"{addr[2:]}_c.json").read_text()))
    if "--c" in sys.argv:
        mj_run.recover_c_source(rec)
        src_rel = f"cwork/mj/csrc/{rec['c_symbol']}.c"
        agg, cap, dt = run_leg("c", rec, src_rel,
                               rec["c_symbol"], tag)
        fresh = by_key(cap)
        out = {"address": addr, "tag": tag, "mode": "c",
               "secs": dt, "verdict": agg["verdict"],
               "comparable": agg["comparable"],
               "failures": agg["failures"],
               "blocks_covered": agg["blocks_covered"],
               "blocks_total": agg["blocks_total"],
               "cand_text_bytes": agg["cand_text_bytes"],
               "fresh_vs_mj_c": recount(ck, fresh),
               "mj_c_insns": mjrow["c_insns"],
               "mj_cases": mjrow["cases_intersection"]}
        print(json.dumps(out, indent=1))
        return 0
    src_rel = sys.argv[3]
    agg, cap, dt = run_leg("rs", rec, src_rel,
                           rec["rs_symbol"], tag)
    rk = by_key(cap)
    out = {"address": addr, "tag": tag, "src": src_rel,
           "secs": dt,
           "verdict": agg["verdict"],
           "formed_verdict": agg["formed_verdict"],
           "comparable": agg["comparable"],
           "failures": agg["failures"],
           "blocks_covered": agg["blocks_covered"],
           "blocks_total": agg["blocks_total"],
           "cand_text_bytes": agg["cand_text_bytes"],
           "recount_vs_mj_c": recount(ck, rk),
           "mj_ratio": mjrow["ratio"],
           "mj_rs_insns": mjrow["rs_insns"],
           "mj_c_insns": mjrow["c_insns"],
           "mj_cases": mjrow["cases_intersection"],
           "mj_rs_text": mjrow["rs_text_bytes"]}
    print(json.dumps(out, indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main())
