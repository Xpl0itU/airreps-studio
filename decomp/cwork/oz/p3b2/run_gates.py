#!/usr/bin/env python3
"""OZ P3-B2 leftover relocated gates: 12 no-cave records (group a)
+ 36 in-segment joint refusals (group b: 19 cave-overlap + 17
layout) at fresh extended caves continuing the staged allocation
from 0x083798F4, gain order within each group, cave_len = measured
fit size (fit.json, oa_rescue layout on this tree).
P1-J runner method: oa_gate_driver.py exact-hold vs ledger
baseline + oa_fn_diff.py IDENTICAL with joint_fail(a+b)==0.
Per-leg cap 1,200 s. Production Blood daemon (managed path, pin
md5 3244bc5e4d067de62ddc5fd1552c4347 verified by caller).
Accounts: p3b2/account-<tag>.json, skip-done for resume."""
import csv, json, os, re, subprocess, sys, time
from pathlib import Path

DECOMP = Path.home() / "workspace/airreps/oz-wt/decomp"
OUT = DECOMP / "cwork/oz/p3b2"
PY = str(Path.home() / "workspace/airreps/decomp-tools/venv/bin/python")
NYT = "/home/hatch/workspace/airreps/ny-json-scratch"
led = json.load(open(DECOMP / "ledger.json"))
snap = {r["address"]: r for r in csv.DictReader(
    open(DECOMP / "cwork/nb-benchmarks-snapshot6.csv"))}
wl = {r["address"]: r for r in csv.DictReader(
    open(DECOMP / "cwork/oz/oz-worklist-measured.csv"))}
fit = json.load(open(OUT / "fit.json"))
ASSIGN = {it["entry"]: it for it in
          json.load(open(OUT / "leftover-assignment.json"))}


def baseline(addr):
    p = led[addr]["c_conversion"]["proof"]
    m = re.search(r"(\d+) comparable, (\d+) failures, blocks (\d+)/(\d+)", p) \
        or re.search(r"baseline C-semantic (\d+)/(\d+) (\d+)/(\d+)", p) \
        or re.search(r"comparable (\d+) == \d+, failures (\d+), blocks (\d+)/(\d+)", p) \
        or re.search(r"baseline gate at \S+ C-semantic (\d+)/(\d+) (\d+)/(\d+)", p)
    cfg = re.search(r"chain recipe ([A-Za-z0-9]+@[A-Za-z0-9-]+)", p)
    return {"comparable": int(m.group(1)), "failures": int(m.group(2)),
            "blocks_covered": int(m.group(3)),
            "blocks_total": int(m.group(4)),
            "tier": led[addr]["c_conversion"]["form"]}, \
        (cfg.group(1) if cfg else "gcc13@-Os")


def recipe_env(addr):
    s = snap[addr]
    env = {}
    if s["rs_recipe"] == "o3":
        env["NY_RS_OPT"] = "3"
    elif s["rs_recipe"] == "json":
        env.update({"RUSTC_BOOTSTRAP": "1", "NY_RS_TARGET_DIR": NYT})
    if s["c_recipe"] in ("o2", "o3"):
        env["NY_C_OPT"] = "-" + s["c_recipe"].upper()
    build = f"NY rs={s['rs_recipe']} c={s['c_recipe']}" \
        if s["rs_after_insns"] else "standing"
    return env, build


def run(cmd, env, logf, timeout=1200):
    e = dict(os.environ)
    e.pop("AE2RUN_BIN", None)
    e.pop("AE2RUN_HOST_OFF", None)
    e.update(env)
    t0 = time.time()
    with open(logf, "w") as lf:
        try:
            r = subprocess.run(cmd, cwd=DECOMP, env=e, stdout=lf,
                               stderr=subprocess.STDOUT, timeout=timeout)
            rc = r.returncode
        except subprocess.TimeoutExpired:
            rc = -1200
    return rc, round(time.time() - t0, 1)


def do_record(addr, cave):
    tag = addr[2:]
    base, cfg = baseline(addr)
    env, build = recipe_env(addr)
    src = led[addr]["c_conversion"]["source"]
    sym = Path(src).stem
    span = led[addr]["size"]
    acc = {"addr": addr, "cave": cave, "build_used": build,
           "recipe_env": env, "source": src, "symbol": sym,
           "config": cfg, "census_span": span, "baseline": base,
           "cave_len": ASSIGN[addr]["cave_len"]}
    rc, secs = run([PY, "cwork/tools/oa_gate_driver.py", addr,
                    str(span), src, cfg, sym, cave],
                   env, OUT / f"gate-{tag}.log")
    acc["gate_rc"] = rc
    acc["gate_secs"] = secs
    gate = None
    try:
        gate = json.loads(Path(OUT / f"gate-{tag}.log").read_text()
                          .strip().splitlines()[-1])
    except Exception as ex:
        acc["gate_error"] = str(ex)
    acc["gate"] = gate
    if gate:
        acc["gate_exact_hold"] = bool(
            gate["comparable"] >= base["comparable"]
            and gate["failures"] == 0
            and gate["blocks_covered"] == gate["blocks_total"]
            and gate["blocks_total"] >= base["blocks_total"]
            and gate["verdict"] == base["tier"])
    rc, secs = run([PY, "cwork/tools/oa_fn_diff.py", addr, cave,
                    "--corpora", "a,b,c",
                    "--out", str(OUT / f"fndiff-{tag}.json")],
                   env, OUT / f"fndiff-{tag}.log")
    acc["fndiff_rc"] = rc
    acc["fndiff_secs"] = secs
    try:
        rep = json.load(open(OUT / f"fndiff-{tag}.json"))["results"][0]
        jf = sum((rep["corpora"].get(k) or {}).get("joint_fail", 0)
                 for k in ("a", "b"))
        acc["fndiff"] = {"verdict": rep["verdict"],
                         "comparable_total": rep["comparable_total"],
                         "divergent_cases": rep.get("divergent_cases"),
                         "joint_fail_ab": jf, "corpora": rep["corpora"]}
    except Exception as ex:
        acc["fndiff_error"] = str(ex)
    ok = bool(acc.get("gate_exact_hold")
              and acc.get("fndiff", {}).get("verdict") == "IDENTICAL"
              and acc.get("fndiff", {}).get("joint_fail_ab") == 0)
    acc["verdict"] = "PASS" if ok else "FAIL"
    return acc


def main():
    only = sys.argv[1] if len(sys.argv) > 1 else "all"
    for a in sorted(ASSIGN, key=lambda x: ASSIGN[x]["order"]):
        if only != "all" and a != only:
            continue
        tag = a[2:]
        if (OUT / f"account-{tag}.json").exists():
            print("skip done", a, flush=True)
            continue
        acc = do_record(a, ASSIGN[a]["cave"])
        json.dump(acc, open(OUT / f"account-{tag}.json", "w"), indent=1)
        print(a, acc["verdict"], flush=True)


if __name__ == "__main__":
    main()
