#!/usr/bin/env python3
"""P1-E in-place diagnostic (P1-A form): for each FAIL record run
(1) the in-place gate driver fw_opt_driver_rs.py at the stock
entry under standing AND recipe env, and (2) in-place fn_diff
(fn_diff_test.py, no relocation) under the fit build. Compare
with the relocated account: identical failure in-place excludes
relocation/geometry; c-only divergent cases in fn_diff separate
a C-twin defect from a port defect."""
import csv, json, os, re, subprocess, sys
from pathlib import Path
DECOMP = Path.home()/"workspace/airreps/oz-wt/decomp"
OZ = DECOMP/"cwork/oz"; OUT = OZ/"p1e"
PY = str(Path.home()/"workspace/airreps/decomp-tools/venv/bin/python")
NYT = "/home/hatch/workspace/airreps/ny-json-scratch"
led = json.load(open(DECOMP/"ledger.json"))
snap = {r["address"]: r for r in csv.DictReader(open(DECOMP/"cwork/nb-benchmarks-snapshot6.csv"))}
def recipe_env(addr):
    s = snap[addr]; env = {}
    if s["rs_recipe"] == "o3": env["NY_RS_OPT"] = "3"
    elif s["rs_recipe"] == "json": env.update({"RUSTC_BOOTSTRAP": "1", "NY_RS_TARGET_DIR": NYT})
    if s["c_recipe"] in ("o2", "o3"): env["NY_C_OPT"] = "-" + s["c_recipe"].upper()
    return env
def run(cmd, env, logf):
    e = dict(os.environ); e.pop("AE2RUN_BIN", None); e.pop("AE2RUN_HOST_OFF", None); e.update(env)
    with open(logf, "w") as lf:
        return subprocess.run(cmd, cwd=DECOMP, env=e, stdout=lf, stderr=subprocess.STDOUT, timeout=3600).returncode
for addr in sys.argv[1:]:
    tag = addr[2:]
    acc = json.load(open(OUT/f"account-{tag}.json"))
    src, sym, span, cfg = acc["source"], acc["symbol"], acc["census_span"], acc["config"]
    diag = {}
    for mode, env in (("standing", {}), ("recipe", recipe_env(addr))):
        log = OUT/f"diag-{tag}-{mode}.log"
        rc = run([PY, "tools/fw-opt/fw_opt_driver_rs.py", addr, str(span), src, cfg, sym], env, log)
        try: res = json.loads(Path(log).read_text().strip().splitlines()[-1])
        except Exception as ex: res = {"parse_error": str(ex), "rc": rc}
        diag[mode] = res
        print(addr, mode, json.dumps(res)[:260], flush=True)
    fit_env = recipe_env(addr) if acc["fit_build"] == "recipe" else {}
    log = OUT/f"diag-fndiff-{tag}.log"
    run([PY, "cwork/tools/fn_diff_test.py", addr, "--corpora", "a,b,c", "--out", str(OUT/f"diag-fndiff-{tag}.json")], fit_env, log)
    try:
        rep = json.load(open(OUT/f"diag-fndiff-{tag}.json"))["results"][0]
        jf = sum((rep["corpora"].get(k) or {}).get("joint_fail", 0) for k in ("a", "b"))
        div = rep.get("divergent_cases") or []
        cs = {}
        for d in div: cs[(d["c_status"], d["r_status"])] = cs.get((d["c_status"], d["r_status"]), 0) + 1
        diag["fndiff_inplace"] = {"verdict": rep["verdict"], "comparable_total": rep["comparable_total"],
                                   "joint_fail_ab": jf, "n_divergent": len(div),
                                   "divergent_c_r_status_counts": {f"{k[0]}/{k[1]}": v for k, v in cs.items()},
                                   "first_divergent": div[0] if div else None}
    except Exception as ex: diag["fndiff_inplace"] = {"error": str(ex)}
    acc["diag_inplace"] = diag
    json.dump(acc, open(OUT/f"account-{tag}.json", "w"), indent=1)
    print(addr, "diag written", flush=True)
