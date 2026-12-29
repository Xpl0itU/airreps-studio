#!/usr/bin/env python3
"""lb2_validate — Task LB2 validation variant (IU snapshot 2).

lb_validate.py re-runs the sample legs on the PRODUCTION
daemon resolved through the ae2run host path (AE2RUN_BIN
unset). In the LB tree that resolution enters the
fail-closed recovery cascade (no admitted binary in this
tree on this host: a v2 rebuild, then a native PGO
rebuild), which runs for hours under box contention.
This variant performs lb_validate's exact comparison —
per-case (status, detail) of every captured case plus
the driver aggregate (cand_text_bytes, blocks
covered/total) against the counting run's stored row —
but pins AE2RUN_BIN to the counting build itself
(target-iu) with IU_COUNT unset, so every job takes the
daemon's production code path (IU RESULTS §2: absent
the count flag, every job kind is the production path,
unchanged). It therefore proves the counting flag's
neutrality on the measurement binary across the sample;
the cross-binary leg remains lb_validate.py's, run by
Task LB's own process against the host-resolved
production daemon.

Usage:
  lb2_validate.py 0xADDR [0xADDR ...]
Writes cwork/lb/lb2-validate-<addr>.json per address
and prints one summary line per address. Capture files
use the _prod2 suffix so a concurrent lb_validate run
is never disturbed.
"""
import json
import os
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
REPO = DECOMP.parent
LB = DECOMP / "cwork" / "lb"
CAP = LB / "cap"
PY = Path.home() / "workspace/airreps/decomp-tools" / \
    "venv" / "bin" / "python3"
DRIVER = DECOMP / "tools" / "fw-opt" / "iu_driver.py"
DAEMON = DECOMP / "tools" / "ae2run" / "target-iu" / \
    "release" / "ae2run"

sys.path.insert(0, str(HERE))
import lb_run  # noqa: E402


def run_leg_prod2(mode, rec, src_rel, symbol, tag):
    cap_path = CAP / f"{rec['address'][2:]}_{tag}_prod2.json"
    env = dict(os.environ)
    env["AE2RUN_BIN"] = str(DAEMON)
    env.pop("IU_COUNT", None)
    env["IU_CAPTURE"] = str(cap_path)
    p = subprocess.run(
        [str(PY), str(DRIVER), mode, rec["address"],
         str(rec["size"]), src_rel, rec["build"], symbol],
        capture_output=True, text=True, cwd=REPO, env=env)
    line = None
    for ln in reversed(p.stdout.splitlines()):
        if ln.strip().startswith("{"):
            line = ln
            break
    if p.returncode != 0 or line is None:
        tail = "\n".join((p.stderr or "").splitlines()[-4:])
        raise RuntimeError(f"{tag} prod2 leg failed: {tail}")
    return json.loads(line), json.loads(cap_path.read_text())


def statuses(cap):
    out = {}
    for e in cap:
        k = (e["status"], e["detail"])
        prev = out.get(e["key"])
        if prev is not None and prev != k:
            out[e["key"]] = ("INCONSISTENT", prev, k)
        else:
            out[e["key"]] = k
    return out


def main():
    addrs = sys.argv[1:]
    sel = {r["address"]: r for r in lb_run.load_selection()}
    rows = {}
    for ln in (LB / "lb-rows.jsonl").read_text().splitlines():
        if ln.strip():
            r = json.loads(ln)
            rows[r["address"]] = r
    for addr in addrs:
        rec = sel[addr]
        lb_run.recover_c_source(rec)
        row = rows[addr]
        result = {"address": addr,
                  "daemon": "target-iu counting build, "
                            "IU_COUNT unset (production "
                            "code path)",
                  "legs": {}}
        ok = True
        for mode, src_rel, symbol, tag in (
                ("c", f"cwork/lb/csrc/{rec['c_symbol']}.c",
                 rec["c_symbol"], "c"),
                ("rs", rec["rs_source"], rec["rs_symbol"],
                 "rs")):
            drv, cap = run_leg_prod2(mode, rec, src_rel,
                                     symbol, tag)
            counted = json.loads(
                (CAP / f"{addr[2:]}_{tag}.json").read_text())
            ps, cs = statuses(cap), statuses(counted)
            mism = [k for k in cs
                    if ps.get(k) != cs[k]]
            want_text = row["c_text_bytes"] if tag == "c" \
                else row["rs_text_bytes"]
            agg_ok = (
                drv["cand_text_bytes"] == want_text and
                drv["blocks_covered"] ==
                row["blocks_covered"] and
                drv["blocks_total"] == row["blocks_total"])
            leg_ok = not mism and agg_ok
            ok = ok and leg_ok
            result["legs"][tag] = {
                "prod_cases": len(ps),
                "counted_cases": len(cs),
                "status_mismatches": len(mism),
                "mismatch_keys": mism[:5],
                "aggregate_matches_counting_row": agg_ok,
                "ok": leg_ok,
            }
        result["ok"] = ok
        (LB / f"lb2-validate-{addr[2:]}.json").write_text(
            json.dumps(result, indent=1) + "\n")
        print(f"{addr} {'OK' if ok else 'MISMATCH'} "
              f"{json.dumps(result['legs'])}", flush=True)


if __name__ == "__main__":
    main()
