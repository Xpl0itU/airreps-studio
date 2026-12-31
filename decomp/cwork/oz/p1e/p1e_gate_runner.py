#!/usr/bin/env python3
"""OZ P1-E runner: relocated gates for the 64 Block-5 graduates
packed into Blocks 1/2 by Phase 1-D, at their measured
pack_fragment caves. Exactly the P1-A method: oa_gate_driver.py
(exact-hold vs ledger baseline) + oa_fn_diff.py --corpora a,b,c
(no harvest; corpus c untestable expected), production Blood
daemon (managed route, AE2RUN_BIN unset). Build gated = the
fit build Phase 1-D measured (min(standing, recipe) blob from
p1d/size-<tag>.json): recipe -> snapshot-6 NY env, standing ->
no env. Acceptance: gate exact-hold AND fn_diff IDENTICAL AND
joint_fail(a+b)==0. No fixes; failures classified separately.
Usage: p1e_gate_runner.py [addr ...] (default: all 64, skip done)"""
import csv, json, os, re, subprocess, sys, time
from pathlib import Path
DECOMP = Path.home()/"workspace/airreps/oz-wt/decomp"
OZ = DECOMP/"cwork/oz"
OUT = OZ/"p1e"
PY = str(Path.home()/"workspace/airreps/decomp-tools/venv/bin/python")
NYT = "/home/hatch/workspace/airreps/ny-json-scratch"
led = json.load(open(DECOMP/"ledger.json"))
snap = {r["address"]: r for r in csv.DictReader(open(DECOMP/"cwork/nb-benchmarks-snapshot6.csv"))}
meas = {r["address"]: r for r in csv.DictReader(open(OZ/"oz-worklist-measured.csv"))}
rank = {r["address"]: r for r in csv.DictReader(open(OZ/"oz-worklist-ranked.csv"))}
GRADS = [a for a, r in meas.items() if r["block"] in ("1", "2") and rank[a]["block"] == "5"]

def baseline(addr):
    p = led[addr]["c_conversion"]["proof"]
    m = re.search(r"(\d+) comparable, (\d+) failures, blocks (\d+)/(\d+)", p)
    cfg = re.search(r"chain recipe ([A-Za-z0-9]+@[A-Za-z0-9-]+)", p)
    return {"comparable": int(m.group(1)), "failures": int(m.group(2)),
            "blocks_covered": int(m.group(3)), "blocks_total": int(m.group(4)),
            "tier": led[addr]["c_conversion"]["form"]}, (cfg.group(1) if cfg else "gcc13@-Os")

def recipe_env(addr):
    s = snap[addr]; env = {}
    if s["rs_recipe"] == "o3": env["NY_RS_OPT"] = "3"
    elif s["rs_recipe"] == "json": env.update({"RUSTC_BOOTSTRAP": "1", "NY_RS_TARGET_DIR": NYT})
    if s["c_recipe"] in ("o2", "o3"): env["NY_C_OPT"] = "-" + s["c_recipe"].upper()
    return env

def fit_build(addr):
    s = json.load(open(OZ/f"p1d/size-{addr[2:]}.json"))
    return ("recipe" if s["recipe"]["bytes"] < s["standing"]["bytes"] else "standing"), s

def run(cmd, env, logf, timeout=3600):
    e = dict(os.environ); e.pop("AE2RUN_BIN", None); e.pop("AE2RUN_HOST_OFF", None); e.update(env)
    t0 = time.time()
    with open(logf, "w") as lf:
        r = subprocess.run(cmd, cwd=DECOMP, env=e, stdout=lf, stderr=subprocess.STDOUT, timeout=timeout)
    return r.returncode, round(time.time()-t0, 1)

def do_record(addr):
    tag = addr[2:]; r = meas[addr]
    base, cfg = baseline(addr)
    fit, sizes = fit_build(addr)
    env = recipe_env(addr) if fit == "recipe" else {}
    build = f"NY recipe (rs={snap[addr]['rs_recipe']} c={snap[addr]['c_recipe']})" if fit == "recipe" else "standing"
    src = led[addr]["c_conversion"]["source"]; sym = Path(src).stem
    cave = "0x%08x" % int(r["pack_fragment"], 16)
    span = int(r["census_span_B"])
    acc = {"addr": addr, "block": r["block"], "cave": cave, "fit_build": fit, "build_used": build,
           "recipe_env": env, "fit_sizes": {"standing_B": sizes["standing"]["bytes"], "recipe_B": sizes["recipe"]["bytes"]},
           "source": src, "symbol": sym, "config": cfg, "census_span": span, "baseline": base,
           "tail_exits": r["tail_exits"], "coverage_class": r["coverage_class"]}
    rc, secs = run([PY, "cwork/tools/oa_gate_driver.py", addr, str(span), src, cfg, sym, cave],
                   env, OUT/f"gate-{tag}.log")
    acc["gate_rc"] = rc; acc["gate_secs"] = secs
    gate = None
    try: gate = json.loads(Path(OUT/f"gate-{tag}.log").read_text().strip().splitlines()[-1])
    except Exception as ex: acc["gate_error"] = str(ex)
    acc["gate"] = gate
    if gate:
        acc["gate_exact_hold"] = bool(gate["comparable"] >= base["comparable"] and gate["failures"] == 0
            and gate["blocks_covered"] == gate["blocks_total"] and gate["blocks_total"] >= base["blocks_total"]
            and gate["verdict"] == base["tier"])
    rc, secs = run([PY, "cwork/tools/oa_fn_diff.py", addr, cave, "--corpora", "a,b,c",
                    "--out", str(OUT/f"fndiff-{tag}.json")], env, OUT/f"fndiff-{tag}.log")
    acc["fndiff_rc"] = rc; acc["fndiff_secs"] = secs
    try:
        rep = json.load(open(OUT/f"fndiff-{tag}.json"))["results"][0]
        jf = sum((rep["corpora"].get(k) or {}).get("joint_fail", 0) for k in ("a", "b"))
        acc["fndiff"] = {"verdict": rep["verdict"], "comparable_total": rep["comparable_total"],
                         "divergent_cases": rep.get("divergent_cases"), "joint_fail_ab": jf,
                         "corpora": rep["corpora"]}
    except Exception as ex: acc["fndiff_error"] = str(ex)
    ok = bool(acc.get("gate_exact_hold") and acc.get("fndiff", {}).get("verdict") == "IDENTICAL"
              and acc.get("fndiff", {}).get("joint_fail_ab") == 0)
    acc["verdict"] = "PASS" if ok else "FAIL"
    return acc

def main():
    addrs = sys.argv[1:] or GRADS
    for a in addrs:
        tag = a[2:]
        if (OUT/f"account-{tag}.json").exists(): print("skip done", a, flush=True); continue
        acc = do_record(a)
        json.dump(acc, open(OUT/f"account-{tag}.json", "w"), indent=1)
        print(a, acc["verdict"], flush=True)
if __name__ == "__main__": main()
