#!/usr/bin/env python3
"""lb_validate — Task LB validation (IU snapshot 2):
the counting route must reproduce the chain's behaviour
verdicts exactly. Adapted from iu_validate.py with the
same design; the aggregate comparison targets the LB
counting run's own stored leg figures (the IR tables
are stale for post-IR-rewritten records, so they are
not a valid reference here).

For each given address, re-run both legs (C and Rust)
through iu_driver.py with the PRODUCTION daemon
(AE2RUN_BIN unset, IU_COUNT unset — the capture wrapper
records statuses only), then compare, per leg:

  - every captured per-case (status, detail) against
    the counting run's capture for the same case key;
  - the production driver aggregate's stored-figure
    subset (cand_text_bytes, blocks_covered/total)
    against the counting run's row in lb-rows.jsonl.

Usage:
  lb_validate.py 0xADDR [0xADDR ...]
Writes cwork/lb/lb-validate-<addr>.json per address and
prints one summary line per address.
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

sys.path.insert(0, str(HERE))
import lb_run  # noqa: E402


def run_leg_prod(mode, rec, src_rel, symbol, tag):
    cap_path = CAP / f"{rec['address'][2:]}_{tag}_prod.json"
    env = dict(os.environ)
    env.pop("AE2RUN_BIN", None)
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
        raise RuntimeError(f"{tag} prod leg failed: {tail}")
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
        result = {"address": addr, "legs": {}}
        ok = True
        for mode, src_rel, symbol, tag in (
                ("c", f"cwork/lb/csrc/{rec['c_symbol']}.c",
                 rec["c_symbol"], "c"),
                ("rs", rec["rs_source"], rec["rs_symbol"],
                 "rs")):
            drv, cap = run_leg_prod(mode, rec, src_rel,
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
        (LB / f"lb-validate-{addr[2:]}.json").write_text(
            json.dumps(result, indent=1) + "\n")
        print(f"{addr} {'OK' if ok else 'MISMATCH'} "
              f"{json.dumps(result['legs'])}", flush=True)


if __name__ == "__main__":
    main()
