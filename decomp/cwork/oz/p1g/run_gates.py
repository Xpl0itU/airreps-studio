#!/usr/bin/env python3
"""OZ P1-C runner: relocated re-gates for the 3 fixed records
(0x0825ef5c, 0x081d7460, 0x081f7560) at their P1AB
pack_fragment caves. Adapted from p1ab/run_gates.py.
Legs per record: oa_gate_driver (exact-hold vs ledger baseline)
+ oa_fn_diff --corpora a,b,c (no harvest; corpus c untestable
expected). Acceptance (NX-OI): exact_hold AND fn_diff IDENTICAL
AND joint_fail(a+b)==0. NY recipe env per snapshot6 row."""
import csv, json, os, re, subprocess, sys, time
from pathlib import Path
DECOMP = Path.home()/"workspace/airreps/oz-wt/decomp"
OUT = DECOMP/"cwork/oz/p1g"
PY = str(Path.home()/"workspace/airreps/decomp-tools/venv/bin/python")
NYT = "/home/hatch/workspace/airreps/ny-json-scratch"
led = json.load(open(DECOMP/"ledger.json"))
snap = {r["address"]: r for r in csv.DictReader(open(DECOMP/"cwork/nb-benchmarks-snapshot6.csv"))}
ONLY = {"0x081ce4d0","0x081cee80","0x081cd36a","0x081cd7ec","0x081ce434","0x081cb500","0x081d0134","0x0828d694"}
rows = [r for r in csv.DictReader(open(DECOMP/"cwork/oz/oz-worklist-measured.csv")) if r["address"] in ONLY]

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
    if s["c_recipe"] in ("o2", "o3"): env["NY_C_OPT"] = "-" + s["c_recipe"].upper().replace("O", "O")
    build = f"NY rs={s['rs_recipe']} c={s['c_recipe']}" if s["rs_after_insns"] else "standing"
    return env, build

def run(cmd, env, logf, timeout=3600):
    e = dict(os.environ); e.pop("AE2RUN_BIN", None); e.pop("AE2RUN_HOST_OFF", None); e.update(env)
    t0 = time.time()
    with open(logf, "w") as lf:
        r = subprocess.run(cmd, cwd=DECOMP, env=e, stdout=lf, stderr=subprocess.STDOUT, timeout=timeout)
    return r.returncode, round(time.time()-t0, 1)

def do_record(addr, cave, span, src, sym, cfg, base, env, build, control=False):
    tag = addr[2:]
    acc = {"addr": addr, "cave": cave, "build_used": build, "recipe_env": env,
           "source": src, "symbol": sym, "config": cfg, "census_span": span, "baseline": base}
    if control:
        rc, secs = run([PY, "cwork/tools/fn_diff_test.py", addr, "--corpora", "a,b,c",
                        "--out", str(OUT/f"fndiff-control-{tag}.json")], env, OUT/f"fndiff-control-{tag}.log")
        acc["control_fn_diff_rc"] = rc; acc["control_secs"] = secs
        try:
            rep = json.load(open(OUT/f"fndiff-control-{tag}.json"))["results"][0]
            acc["fndiff"] = {"verdict": rep["verdict"], "comparable_total": rep["comparable_total"], "corpora": rep["corpora"]}
        except Exception as ex: acc["fndiff_error"] = str(ex)
        return acc
    rc, secs = run([PY, "cwork/tools/oa_gate_driver.py", addr, str(span), src, cfg, sym, cave],
                   env, OUT/f"gate-{tag}.log")
    acc["gate_rc"] = rc; acc["gate_secs"] = secs
    gate = None
    try:
        gate = json.loads(Path(OUT/f"gate-{tag}.log").read_text().strip().splitlines()[-1])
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
    which = sys.argv[1] if len(sys.argv) > 1 else "all"
    if which in ("all", "control"):
        a = "0x0834615c"; base, cfg = baseline(a)
        env, build = recipe_env(a)
        src = led[a]["c_conversion"]["source"]; sym = Path(src).stem
        acc = do_record(a, None, led[a]["size"], src, sym, cfg, base, env, build, control=True)
        json.dump(acc, open(OUT/"account-control.json", "w"), indent=1)
        print(json.dumps(acc)[:600], flush=True)
    if which in ("all", "records"):
        for r in rows:
            a = r["address"]; tag = a[2:]
            if (OUT/f"account-{tag}.json").exists(): print("skip done", a, flush=True); continue
            base, cfg = baseline(a); env, build = recipe_env(a)
            src = led[a]["c_conversion"]["source"]; sym = Path(src).stem
            cave = "0x%08x" % int(r["pack_fragment"], 16)
            acc = do_record(a, cave, int(r["census_span_B"]), src, sym, cfg, base, env, build)
            json.dump(acc, open(OUT/f"account-{tag}.json", "w"), indent=1)
            print(a, acc["verdict"], flush=True)
if __name__ == "__main__": main()
