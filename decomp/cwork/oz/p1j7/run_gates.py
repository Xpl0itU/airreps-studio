#!/usr/bin/env python3
"""OZ P1-J2 runner: Block 4 shard 7 ranks 388-400 final shard (11 gated of 40 remaining) relocated gates at extended-segment caves (ext-assignment-shard7.json). P1-A method adapted from p1g/run_gates.py. Acceptance: exact_hold AND fn_diff IDENTICAL AND joint_fail(a+b)==0."""
import csv, json, os, re, subprocess, sys, time
from pathlib import Path
DECOMP = Path.home()/"workspace/airreps/oz-wt/decomp"
OUT = DECOMP/"cwork/oz/p1j7"
PY = str(Path.home()/"workspace/airreps/decomp-tools/venv/bin/python")
NYT = "/home/hatch/workspace/airreps/ny-json-scratch"
led = json.load(open(DECOMP/"ledger.json"))
snap = {r["address"]: r for r in csv.DictReader(open(DECOMP/"cwork/nb-benchmarks-snapshot6.csv"))}
ASSIGN = {it["entry"]: it for it in json.load(open(OUT/"ext-assignment-shard7.json"))}
rows = [r for r in csv.DictReader(open(DECOMP/"cwork/oz/oz-worklist-measured.csv")) if r["address"] in ASSIGN]

def baseline(addr):
    p = led[addr]["c_conversion"]["proof"]
    m = re.search(r"(\d+) comparable, (\d+) failures, blocks (\d+)/(\d+)", p) or re.search(r"baseline C-semantic (\d+)/(\d+) (\d+)/(\d+)", p) or re.search(r"comparable (\d+) == \d+, failures (\d+), blocks (\d+)/(\d+)", p) or re.search(r"baseline gate at gcc13@-Os C-semantic (\d+)/(\d+) (\d+)/(\d+)", p)
    cfg = re.search(r"chain recipe ([A-Za-z0-9]+@[A-Za-z0-9-]+)", p)
    if m is None:
        # 0x08339684 only: ledger proof overwritten by MS-D placement-refusal note ("gate standing unchanged, not impugned"); baseline from RESULTS-MT3.md "C-semantic 45/0 33/33"
        assert addr == "0x08339684", addr
        return {"comparable": 45, "failures": 0, "blocks_covered": 33, "blocks_total": 33,
                "tier": led[addr]["c_conversion"]["form"]}, "gcc13@-Os"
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

def run(cmd, env, logf, timeout=1200):
    # per-leg wall-clock cap 1200 s (J3 note: one fn_diff leg ran 26 min); a capped leg is recorded as timeout, never retried
    e = dict(os.environ); e.pop("AE2RUN_BIN", None); e.pop("AE2RUN_HOST_OFF", None); e.update(env)
    t0 = time.time()
    with open(logf, "w") as lf:
        try:
            r = subprocess.run(cmd, cwd=DECOMP, env=e, stdout=lf, stderr=subprocess.STDOUT, timeout=timeout)
            return r.returncode, round(time.time()-t0, 1), False
        except subprocess.TimeoutExpired:
            lf.write(f"\nTIMEOUT after {timeout}s (per-leg cap)\n")
            return -1, round(time.time()-t0, 1), True

def do_record(addr, cave, span, src, sym, cfg, base, env, build, control=False):
    tag = addr[2:]
    acc = {"addr": addr, "cave": cave, "build_used": build, "recipe_env": env,
           "source": src, "symbol": sym, "config": cfg, "census_span": span, "baseline": base}
    if control:
        rc, secs, to = run([PY, "cwork/tools/fn_diff_test.py", addr, "--corpora", "a,b,c",
                        "--out", str(OUT/f"fndiff-control-{tag}.json")], env, OUT/f"fndiff-control-{tag}.log")
        acc["control_fn_diff_rc"] = rc; acc["control_secs"] = secs; acc["control_timeout"] = to
        try:
            rep = json.load(open(OUT/f"fndiff-control-{tag}.json"))["results"][0]
            acc["fndiff"] = {"verdict": rep["verdict"], "comparable_total": rep["comparable_total"], "corpora": rep["corpora"]}
        except Exception as ex: acc["fndiff_error"] = str(ex)
        return acc
    rc, secs, to = run([PY, "cwork/tools/oa_gate_driver.py", addr, str(span), src, cfg, sym, cave],
                   env, OUT/f"gate-{tag}.log")
    acc["gate_rc"] = rc; acc["gate_secs"] = secs; acc["gate_timeout"] = to
    gate = None
    try:
        gate = json.loads(Path(OUT/f"gate-{tag}.log").read_text().strip().splitlines()[-1])
    except Exception as ex: acc["gate_error"] = str(ex)
    acc["gate"] = gate
    if gate:
        acc["gate_exact_hold"] = bool(gate["comparable"] >= base["comparable"] and gate["failures"] == 0
            and gate["blocks_covered"] == gate["blocks_total"] and gate["blocks_total"] >= base["blocks_total"]
            and gate["verdict"] == base["tier"])
    rc, secs, to = run([PY, "cwork/tools/oa_fn_diff.py", addr, cave, "--corpora", "a,b,c",
                    "--out", str(OUT/f"fndiff-{tag}.json")], env, OUT/f"fndiff-{tag}.log")
    acc["fndiff_rc"] = rc; acc["fndiff_secs"] = secs; acc["fndiff_timeout"] = to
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
        for r in sorted(rows, key=lambda r: list(ASSIGN).index(r["address"])):
            a = r["address"]; tag = a[2:]
            if (OUT/f"account-{tag}.json").exists(): print("skip done", a, flush=True); continue
            base, cfg = baseline(a); env, build = recipe_env(a)
            src = led[a]["c_conversion"]["source"]; sym = Path(src).stem
            cave = ASSIGN[a]["cave"]
            acc = do_record(a, cave, int(r["census_span_B"]), src, sym, cfg, base, env, build)
            json.dump(acc, open(OUT/f"account-{tag}.json", "w"), indent=1)
            print(a, acc["verdict"], flush=True)
if __name__ == "__main__": main()
