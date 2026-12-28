#!/usr/bin/env python3
"""iu_validate — Task IU validation: the counting route
must reproduce the chain's behaviour verdicts exactly.

For each given address, re-run both legs (C and Rust)
through iu_driver.py with the PRODUCTION daemon
(AE2RUN_BIN unset, IU_COUNT unset — the capture wrapper
records statuses only), then compare, per leg:

  - every captured per-case (status, detail) against the
    counting run's capture for the same case key, and
  - the driver aggregate (verdict, comparable, failures,
    blocks, cand_text_bytes) against the counting run's
    (recomputed from iu-rows.jsonl's stored aggregates is
    not possible — the row stores only derived figures —
    so the counting-run aggregates are re-derived here
    from a fresh counting run when --recount is passed;
    default compares statuses only and aggregates against
    the IR tables via iu_run.load_ir_tables).

Usage:
  iu_validate.py 0xADDR [0xADDR ...]
Writes cwork/iu/iu-validate-<addr>.json per address and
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
IU = DECOMP / "cwork" / "iu"
CAP = IU / "cap"
PY = Path.home() / "workspace/airreps/decomp-tools" / \
    "venv" / "bin" / "python3"
DRIVER = DECOMP / "tools" / "fw-opt" / "iu_driver.py"

sys.path.insert(0, str(HERE))
import iu_run  # noqa: E402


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
    sel = {r["address"]: r for r in iu_run.load_selection()}
    tabs = iu_run.load_ir_tables()
    for addr in addrs:
        rec = sel[addr]
        iu_run.recover_c_source(rec)
        result = {"address": addr, "legs": {}}
        ok = True
        for mode, src_rel, symbol, tag in (
                ("c", f"cwork/iu/csrc/{rec['c_symbol']}.c",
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
            agg_ok = True
            tab = tabs.get(addr)
            if tab is not None:
                want = tab["baseline"] if tag == "c" \
                    else tab["variant"]
                agg_ok = iu_run.agg_key(drv) == \
                    iu_run.table_key(want)
            leg_ok = not mism and agg_ok
            ok = ok and leg_ok
            result["legs"][tag] = {
                "prod_cases": len(ps),
                "counted_cases": len(cs),
                "status_mismatches": len(mism),
                "mismatch_keys": mism[:5],
                "aggregate_matches_ir_table": agg_ok,
                "ok": leg_ok,
            }
        result["ok"] = ok
        (IU / f"iu-validate-{addr[2:]}.json").write_text(
            json.dumps(result, indent=1) + "\n")
        print(f"{addr} {'OK' if ok else 'MISMATCH'} "
              f"{json.dumps(result['legs'])}", flush=True)


if __name__ == "__main__":
    main()
