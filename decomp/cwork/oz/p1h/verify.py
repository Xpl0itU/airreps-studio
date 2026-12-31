#!/usr/bin/env python3
"""OZ P1-H re-verification for 0x081cd35c / 0x081cd370 after
the C-twin fix. Exactly the P1-E acceptance, both geometries:
  relocated: oa_gate_driver.py at the P1-D pack_fragment cave
    + oa_fn_diff.py at the cave (corpora a,b,c);
  in-place: fw_opt_driver_rs.py at the entry (standing) +
    fn_diff_test.py in place.
Standing build (the records' fit build), production Blood
daemon (AE2RUN_BIN unset). Acceptance: gate exact-hold AND
fn_diff IDENTICAL AND joint_fail(a+b)==0, both geometries.
Writes p1h/verify-<tag>.json + logs beside it.
"""
import json
import re
import subprocess
import sys
import time
from pathlib import Path

DECOMP = Path.home() / "workspace/airreps/oz-wt/decomp"
OZ = DECOMP / "cwork/oz"
OUT = OZ / "p1h"
PY = str(Path.home() / "workspace/airreps/decomp-tools/venv/bin/python")
led = json.load(open(DECOMP / "ledger.json"))
ACC = {t: json.load(open(OZ / f"p1e/account-{t}.json"))
       for t in ("081cd35c", "081cd370")}


def run(cmd, logf):
    import os
    e = dict(os.environ)
    e.pop("AE2RUN_BIN", None)
    e.pop("AE2RUN_HOST_OFF", None)
    t0 = time.time()
    with open(logf, "w") as lf:
        rc = subprocess.run(cmd, cwd=DECOMP, env=e, stdout=lf,
                            stderr=subprocess.STDOUT,
                            timeout=3600).returncode
    return rc, round(time.time() - t0, 1)


def last_json(path):
    return json.loads(Path(path).read_text().strip()
                      .splitlines()[-1])


def main():
    for tag, acc in ACC.items():
        addr = acc["addr"]
        span = acc["census_span"]
        src, sym, cfg = acc["source"], acc["symbol"], acc["config"]
        cave = acc["cave"]
        base = acc["baseline"]
        out = {"addr": addr, "cave": cave, "baseline": base}
        # relocated gate
        rc, s = run([PY, "cwork/tools/oa_gate_driver.py", addr,
                     str(span), src, cfg, sym, cave],
                    OUT / f"gate-{tag}.log")
        g = last_json(OUT / f"gate-{tag}.log")
        out["reloc_gate"] = g
        out["reloc_gate_secs"] = s
        out["reloc_gate_exact_hold"] = bool(
            g["comparable"] >= base["comparable"]
            and g["failures"] == 0
            and g["blocks_covered"] == g["blocks_total"]
            and g["blocks_total"] >= base["blocks_total"]
            and g["verdict"] == base["tier"])
        # relocated fn_diff
        rc, s = run([PY, "cwork/tools/oa_fn_diff.py", addr, cave,
                     "--corpora", "a,b,c", "--out",
                     str(OUT / f"fndiff-{tag}.json")],
                    OUT / f"fndiff-{tag}.log")
        rep = json.load(open(OUT / f"fndiff-{tag}.json"))["results"][0]
        jf = sum((rep["corpora"].get(k) or {}).get("joint_fail", 0)
                 for k in ("a", "b"))
        out["reloc_fndiff"] = {"verdict": rep["verdict"],
                               "comparable_total": rep["comparable_total"],
                               "joint_fail_ab": jf,
                               "n_divergent": len(rep.get("divergent_cases") or []),
                               "corpora": rep["corpora"]}
        out["reloc_fndiff_secs"] = s
        # in-place gate (standing)
        rc, s = run([PY, "tools/fw-opt/fw_opt_driver_rs.py", addr,
                     str(span), src, cfg, sym],
                    OUT / f"diag-gate-{tag}.log")
        out["inplace_gate"] = last_json(OUT / f"diag-gate-{tag}.log")
        out["inplace_gate_secs"] = s
        # in-place fn_diff
        rc, s = run([PY, "cwork/tools/fn_diff_test.py", addr,
                     "--corpora", "a,b,c", "--out",
                     str(OUT / f"diag-fndiff-{tag}.json")],
                    OUT / f"diag-fndiff-{tag}.log")
        rep = json.load(open(OUT / f"diag-fndiff-{tag}.json"))["results"][0]
        jf = sum((rep["corpora"].get(k) or {}).get("joint_fail", 0)
                 for k in ("a", "b"))
        out["inplace_fndiff"] = {"verdict": rep["verdict"],
                                 "comparable_total": rep["comparable_total"],
                                 "joint_fail_ab": jf,
                                 "n_divergent": len(rep.get("divergent_cases") or []),
                                 "corpora": rep["corpora"]}
        out["inplace_fndiff_secs"] = s
        ok = (out["reloc_gate_exact_hold"]
              and out["reloc_fndiff"]["verdict"] == "IDENTICAL"
              and out["reloc_fndiff"]["joint_fail_ab"] == 0
              and out["inplace_fndiff"]["verdict"] == "IDENTICAL"
              and out["inplace_fndiff"]["joint_fail_ab"] == 0
              and out["inplace_gate"]["comparable"] >= base["comparable"]
              and out["inplace_gate"]["failures"] == 0)
        out["acceptance"] = "PASS" if ok else "FAIL"
        json.dump(out, open(OUT / f"verify-{tag}.json", "w"),
                  indent=1)
        print(addr, out["acceptance"], flush=True)


if __name__ == "__main__":
    main()
