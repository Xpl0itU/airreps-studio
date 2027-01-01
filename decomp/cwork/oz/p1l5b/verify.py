#!/usr/bin/env python3
"""OZ P1-L5B re-verification for shard-4's five ASM-AUDIT-P1K4
defects after the fixes. Acceptance per the P1-L5B brief:
  relocated gate at the record's P1-J4 shard-4 cave:
    oa_gate_driver exact-hold (comparable >= baseline,
    0 failures, full blocks, tier == baseline tier);
  relocated fn_diff (oa_fn_diff at the cave) IDENTICAL +
    joint_fail(a+b)==0;
  in-place gate + fn_diff as the standing-route second leg
  (for 0x082075e8 the brief names the at-entry fn_diff as a
  valid proof leg: the defect is address-independent).
Recipe env per record from its P1-J4 account. Production
Blood daemon (AE2RUN_BIN unset). Writes p1l5b/verify-<tag>.json
+ logs beside it.
Usage: verify.py [tag ...] (default: all five)."""
import json, os, subprocess, sys, time
from pathlib import Path
DECOMP = Path.home() / "workspace/airreps/oz-wt/decomp"
OZ = DECOMP / "cwork/oz"; OUT = OZ / "p1l5b"
PY = str(Path.home() / "workspace/airreps/decomp-tools/venv/bin/python")
TAGS = sys.argv[1:] or ["081dc1c0", "0826c8e8", "082d09dc",
                        "082075e8", "082de898"]
ACC = {t: json.load(open(OZ / f"p1j4/account-{t}.json")) for t in TAGS}

def run(cmd, logf, extra_env):
    e = dict(os.environ); e.pop("AE2RUN_BIN", None); e.pop("AE2RUN_HOST_OFF", None)
    e.update(extra_env)
    t0 = time.time()
    with open(logf, "w") as lf:
        rc = subprocess.run(cmd, cwd=DECOMP, env=e, stdout=lf, stderr=subprocess.STDOUT, timeout=3600).returncode
    return rc, round(time.time() - t0, 1)

def last_json(path):
    return json.loads(Path(path).read_text().strip().splitlines()[-1])

def fndiff_summary(path):
    rep = json.load(open(path))["results"][0]
    jf = sum((rep["corpora"].get(k) or {}).get("joint_fail", 0) for k in ("a", "b"))
    return {"verdict": rep["verdict"], "comparable_total": rep["comparable_total"],
            "joint_fail_ab": jf, "n_divergent": len(rep.get("divergent_cases") or []),
            "corpora": rep["corpora"]}

def main():
    for tag, acc in ACC.items():
        addr, span = acc["addr"], acc["census_span"]
        src, sym, cfg = acc["source"], acc["symbol"], acc["config"]
        cave, base, env = acc["cave"], acc["baseline"], acc.get("recipe_env") or {}
        out = {"addr": addr, "cave": cave, "baseline": base, "recipe_env": env}
        rc, s = run([PY, "cwork/tools/oa_gate_driver.py", addr, str(span), src, cfg, sym, cave], OUT / f"gate-{tag}.log", env)
        g = last_json(OUT / f"gate-{tag}.log"); out["reloc_gate"] = g; out["reloc_gate_secs"] = s
        out["reloc_gate_exact_hold"] = bool(g["comparable"] >= base["comparable"] and g["failures"] == 0
            and g["blocks_covered"] == g["blocks_total"] and g["blocks_total"] >= base["blocks_total"]
            and g["verdict"] == base["tier"])
        rc, s = run([PY, "cwork/tools/oa_fn_diff.py", addr, cave, "--corpora", "a,b,c", "--out", str(OUT / f"fndiff-{tag}.json")], OUT / f"fndiff-{tag}.log", env)
        out["reloc_fndiff"] = fndiff_summary(OUT / f"fndiff-{tag}.json"); out["reloc_fndiff_secs"] = s
        rc, s = run([PY, "tools/fw-opt/fw_opt_driver_rs.py", addr, str(span), src, cfg, sym], OUT / f"diag-gate-{tag}.log", env)
        out["inplace_gate"] = last_json(OUT / f"diag-gate-{tag}.log"); out["inplace_gate_secs"] = s
        rc, s = run([PY, "cwork/tools/fn_diff_test.py", addr, "--corpora", "a,b,c", "--out", str(OUT / f"diag-fndiff-{tag}.json")], OUT / f"diag-fndiff-{tag}.log", env)
        out["inplace_fndiff"] = fndiff_summary(OUT / f"diag-fndiff-{tag}.json"); out["inplace_fndiff_secs"] = s
        ok = (out["reloc_gate_exact_hold"] and out["reloc_fndiff"]["verdict"] == "IDENTICAL"
              and out["reloc_fndiff"]["joint_fail_ab"] == 0
              and out["inplace_fndiff"]["verdict"] == "IDENTICAL" and out["inplace_fndiff"]["joint_fail_ab"] == 0
              and out["inplace_gate"]["comparable"] >= base["comparable"] and out["inplace_gate"]["failures"] == 0
              and out["inplace_gate"]["blocks_covered"] == out["inplace_gate"]["blocks_total"])
        out["acceptance"] = "PASS" if ok else "FAIL"
        json.dump(out, open(OUT / f"verify-{tag}.json", "w"), indent=1)
        print(addr, out["acceptance"], flush=True)

if __name__ == "__main__":
    main()
