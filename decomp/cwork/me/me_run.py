#!/usr/bin/env python3
"""me_run — Task ME one-record RS-leg runner + recount.

Runs the standing counting route (iu_driver.py mode rs,
AE2RUN_BIN pinned to the snapshot counting build,
IU_COUNT=1) for one record against a chosen Rust source,
then:
  * prints the driver aggregate (the exact-hold gate
    figures: verdict, comparable, failures, blocks,
    cand_text_bytes);
  * recounts the record's executed-instruction ratio on
    LB's methodology: per-case keys from the RS capture
    intersected with LB's stored C-leg capture
    (decomp/cwork/lb/cap/<addr>_c.json), sums over the
    intersection, cross-leg original-count and status
    equality asserted exactly as lb_run.analyse does.
All counts are EMULATOR numbers (Unicorn/ae2run).

Usage:
  me_run.py <addr> <src-rel-to-decomp> <tag> [--f1]
--f1 routes through iu_driver_f1.py (the
force-frame-pointers=no recipe variant; Part 2 only).
"""
import json
import subprocess
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
REPO = DECOMP.parent
ME = DECOMP / "cwork" / "me"
CAP = ME / "cap"
CAP.mkdir(parents=True, exist_ok=True)
PY = Path.home() / "workspace/airreps/decomp-tools" / \
    "venv" / "bin" / "python3"
DRIVER = DECOMP / "tools" / "fw-opt" / "iu_driver.py"
DRIVER_F1 = ME / "iu_driver_f1.py"
DAEMON = Path("/home/hatch/workspace/airreps/fork-rewrite"
              "/decomp/tools/ae2run/target-iu/release/ae2run")
LBROWS = DECOMP / "cwork" / "lb" / "lb-rows.jsonl"
LBCAP = DECOMP / "cwork" / "lb" / "cap"


def lb_row(addr):
    for ln in LBROWS.read_text().splitlines():
        if ln.strip():
            r = json.loads(ln)
            if r["address"] == addr:
                return r
    raise KeyError(addr)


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


def main():
    addr, src_rel, tag = sys.argv[1:4]
    f1 = "--f1" in sys.argv[4:]
    rec = lb_row(addr)
    cap_path = CAP / f"{addr[2:]}_{tag}.json"
    env = dict(__import__("os").environ)
    env["AE2RUN_BIN"] = str(DAEMON)
    env["IU_COUNT"] = "1"
    env["IU_CAPTURE"] = str(cap_path)
    drv = DRIVER_F1 if f1 else DRIVER
    t0 = time.time()
    p = subprocess.run(
        [str(PY), str(drv), "rs", addr, str(rec["size"]),
         src_rel, rec["build"], rec["rs_symbol"]],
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
        return 1
    agg = json.loads(line)
    cap = json.loads(cap_path.read_text())
    rk = by_key(cap)
    ck = by_key(json.loads(
        (LBCAP / f"{addr[2:]}_c.json").read_text()))
    inter = sorted(set(ck) & set(rk))
    o_bad = [k for k in inter
             if ck[k]["o_insns"] != rk[k]["o_insns"]]
    s_bad = [k for k in inter
             if (ck[k]["status"], ck[k]["detail"])
             != (rk[k]["status"], rk[k]["detail"])]
    c_tot = sum(ck[k]["c_insns"] for k in inter)
    r_tot = sum(rk[k]["c_insns"] for k in inter)
    out = {
        "address": addr, "tag": tag, "src": src_rel,
        "secs": dt,
        "verdict": agg["verdict"],
        "formed_verdict": agg["formed_verdict"],
        "comparable": agg["comparable"],
        "failures": agg["failures"],
        "blocks_covered": agg["blocks_covered"],
        "blocks_total": agg["blocks_total"],
        "cand_text_bytes": agg["cand_text_bytes"],
        "cases_intersection": len(inter),
        "orig_insns": sum(ck[k]["o_insns"] for k in inter),
        "c_insns": c_tot, "rs_insns": r_tot,
        "ratio": round(r_tot / c_tot, 4) if c_tot else None,
        "lb_ratio": rec["ratio"], "lb_rs_insns": rec["rs_insns"],
        "lb_c_insns": rec["c_insns"],
        "orig_mismatch_cases": len(o_bad),
        "status_mismatch_cases": len(s_bad),
    }
    print(json.dumps(out, indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main())
