#!/usr/bin/env python3
"""OZ P3-INC-A: re-prove 0x0828f5bc (PH fix incorporated from 193fe2378) on oz-expansion.
Leg A: in-place fn_diff_test at stock entry (PH standing: IDENTICAL 237, a 95/0/0, b 142/0/0).
Leg B: relocated at shard-5 cave 0x8375260 — oa_gate_driver exact-hold vs ledger baseline
       (95 comparable, 0 failures, blocks 12/12) + oa_fn_diff IDENTICAL, joint_fail(a+b)==0.
Same invocations/env as p1j5/run_gates.py."""
import json, os, subprocess, time
from pathlib import Path
DECOMP = Path.home()/"workspace/airreps/oz-wt/decomp"
OUT = DECOMP/"cwork/oz/p3inca"
PY = str(Path.home()/"workspace/airreps/decomp-tools/venv/bin/python")
ADDR, CAVE, SPAN, SRC, SYM, CFG = "0x0828f5bc", "0x8375260", 116, "src/rust/fn_0828f5bc.rs", "fn_0828f5bc", "gcc13@-Os"
ENV = {"RUSTC_BOOTSTRAP": "1", "NY_RS_TARGET_DIR": "/home/hatch/workspace/airreps/ny-json-scratch", "NY_C_OPT": "-O2"}
BASE = {"comparable": 95, "failures": 0, "blocks_covered": 12, "blocks_total": 12, "tier": "C-semantic"}

def run(cmd, logf, timeout=1200):
    e = dict(os.environ); e.pop("AE2RUN_BIN", None); e.pop("AE2RUN_HOST_OFF", None); e.update(ENV)
    t0 = time.time()
    with open(logf, "w") as lf:
        try:
            r = subprocess.run(cmd, cwd=DECOMP, env=e, stdout=lf, stderr=subprocess.STDOUT, timeout=timeout)
            return r.returncode, round(time.time()-t0, 1), False
        except subprocess.TimeoutExpired:
            lf.write(f"\nTIMEOUT after {timeout}s\n"); return -1, round(time.time()-t0, 1), True

acc = {"addr": ADDR, "cave": CAVE, "baseline": BASE, "recipe_env": ENV}
rc, secs, to = run([PY, "cwork/tools/fn_diff_test.py", ADDR, "--corpora", "a,b,c",
                    "--out", str(OUT/"fndiff-inplace.json")], OUT/"fndiff-inplace.log")
acc["inplace"] = {"rc": rc, "secs": secs, "timeout": to}
try:
    rep = json.load(open(OUT/"fndiff-inplace.json"))["results"][0]
    acc["inplace"].update({"verdict": rep["verdict"], "comparable_total": rep["comparable_total"], "corpora": rep["corpora"]})
except Exception as ex: acc["inplace"]["error"] = str(ex)
print("inplace done", json.dumps(acc["inplace"])[:400], flush=True)

rc, secs, to = run([PY, "cwork/tools/oa_gate_driver.py", ADDR, str(SPAN), SRC, CFG, SYM, CAVE], OUT/"gate.log")
acc["gate_rc"], acc["gate_secs"], acc["gate_timeout"] = rc, secs, to
gate = None
try: gate = json.loads(Path(OUT/"gate.log").read_text().strip().splitlines()[-1])
except Exception as ex: acc["gate_error"] = str(ex)
acc["gate"] = gate
if gate:
    acc["gate_exact_hold"] = bool(gate["comparable"] >= BASE["comparable"] and gate["failures"] == 0
        and gate["blocks_covered"] == gate["blocks_total"] and gate["blocks_total"] >= BASE["blocks_total"]
        and gate["verdict"] == BASE["tier"])
print("gate done", json.dumps(gate), flush=True)

rc, secs, to = run([PY, "cwork/tools/oa_fn_diff.py", ADDR, CAVE, "--corpora", "a,b,c",
                    "--out", str(OUT/"fndiff-relocated.json")], OUT/"fndiff-relocated.log")
acc["fndiff_rc"], acc["fndiff_secs"], acc["fndiff_timeout"] = rc, secs, to
try:
    rep = json.load(open(OUT/"fndiff-relocated.json"))["results"][0]
    jf = sum((rep["corpora"].get(k) or {}).get("joint_fail", 0) for k in ("a", "b"))
    acc["fndiff"] = {"verdict": rep["verdict"], "comparable_total": rep["comparable_total"],
                     "divergent_cases": rep.get("divergent_cases"), "joint_fail_ab": jf, "corpora": rep["corpora"]}
except Exception as ex: acc["fndiff_error"] = str(ex)
ok = bool(acc.get("gate_exact_hold") and acc.get("fndiff", {}).get("verdict") == "IDENTICAL"
          and acc.get("fndiff", {}).get("joint_fail_ab") == 0)
acc["relocated_verdict"] = "PASS" if ok else "FAIL"
json.dump(acc, open(OUT/"account.json", "w"), indent=1)
print("ALL DONE relocated:", acc["relocated_verdict"], flush=True)
