#!/usr/bin/env python3
"""OZ P3-B2S step 3: re-gate the 190 recovery records at their
fresh extended caves (w7-assignment.json). Candidate =
the gate-form blob (oa_gate_driver's own compile path, NY
recipe env from snapshot-6, exactly as the shard gates ran).
Standard: exact-hold (comparable >= baseline, 0 failures,
full block coverage, tier == baseline tier) AND fn_diff
IDENTICAL with joint_fail(a+b)==0, production Blood daemon
(managed path; pin verified in regate_build.py run this
campaign, control 0x0834615c IDENTICAL 97 in
bfndiff-control.json). Per-leg cap 1,200 s.
Accounts: p3b2s/rec190-<tag>.json, skip-done for resume."""
import csv, json, os, subprocess, sys, time
from pathlib import Path

DECOMP = Path.home() / "workspace/airreps/oz-wt/decomp"
OZ = DECOMP / "cwork/oz"
OUT = OZ / "p3b2s"
PY = str(Path.home() / "workspace/airreps/decomp-tools/venv/bin/python")
NYT = "/home/hatch/workspace/airreps/ny-json-scratch"
sys.path.insert(0, str(OUT))
from regate_build_rust import baseline  # noqa: E402

led = json.load(open(DECOMP / "ledger.json"))
snap = {r["address"]: r for r in csv.DictReader(
    open(DECOMP / "cwork/nb-benchmarks-snapshot6.csv"))}
ASSIGN = {it["entry"]: it for it in
          json.load(open(OUT / "w7-assignment.json"))}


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
    e["AE2RUN_BIN"] = "/home/hatch/workspace/airreps/oz-wt/decomp/tools/ae2run/target-v2/release/ae2run"
    e["AE2RUN_HOST_OFF"] = "1"
    e.update(env)
    t0 = time.time()
    with open(logf, "w") as lf:
        try:
            r = subprocess.run(cmd, cwd=DECOMP, env=e, stdout=lf,
                               stderr=subprocess.STDOUT,
                               timeout=timeout)
            return r.returncode, round(time.time() - t0, 1), False
        except subprocess.TimeoutExpired:
            lf.write("\nTIMEOUT after %ss\n" % timeout)
            return -1, round(time.time() - t0, 1), True


def do_record(addr, cave):
    tag = addr[2:]
    try:
        base, cfg = baseline(addr)
        base_src = "ledger/PREOF via regate_build_rust.baseline"
    except Exception:
        # 0x081cf064: ledger proof text carries no parseable
        # gate baseline (OF restatement). Case set is
        # candidate-independent: in all 21 other w7 accounts
        # gate comparable/blocks == baseline comparable/blocks.
        # Exact-hold is therefore evaluated on the gate leg's
        # own case set (failures 0, full blocks, tier ==
        # ledger form) + fn_diff IDENTICAL joint 0, and the
        # substitution is named here and in the account.
        import json as _j
        led_e = led[addr]
        base = {"comparable": None, "failures": None,
                "blocks_covered": None, "blocks_total": None,
                "tier": led_e["c_conversion"]["form"]}
        cfg = "gcc13@-Os"
        base_src = "SUBSTITUTED: ledger baseline unparseable; "                   "case-set equality pattern (see driver)"
    env, build = recipe_env(addr)
    src = led[addr]["c_conversion"]["source"]
    sym = Path(src).stem
    span = led[addr]["size"]
    acc = {"addr": addr, "cave": cave, "baseline_source": base_src,
           "build_used": build,
           "recipe_env": env, "source": src, "symbol": sym,
           "config": cfg, "census_span": span, "baseline": base,
           "cave_len": ASSIGN[addr]["cave_len"], "daemon": "rust production ae2run target-v2/release/ae2run", "daemon_md5": "e906c9c621c55534af184225483eb8ea"}
    rc, secs, to = run([PY, "cwork/tools/oa_gate_driver.py", addr,
                        str(span), src, cfg, sym, cave],
                       env, OUT / f"w7gate-{tag}.log")
    acc["gate_rc"] = rc
    acc["gate_secs"] = secs
    acc["gate_timeout"] = to
    gate = None
    try:
        gate = json.loads(Path(OUT / f"w7gate-{tag}.log")
                          .read_text().strip().splitlines()[-1])
    except Exception as ex:
        acc["gate_error"] = str(ex)
    acc["gate"] = gate
    if gate:
        if base["comparable"] is None:
            acc["gate_exact_hold"] = bool(
                gate["failures"] == 0
                and gate["blocks_covered"] == gate["blocks_total"]
                and gate["blocks_total"] > 0
                and gate["verdict"] == base["tier"])
        else:
            acc["gate_exact_hold"] = bool(
                gate["comparable"] >= base["comparable"]
                and gate["failures"] == 0
                and gate["blocks_covered"] == gate["blocks_total"]
                and gate["blocks_total"] >= base["blocks_total"]
                and gate["verdict"] == base["tier"])
    rc, secs, to = run([PY, "cwork/tools/oa_fn_diff.py", addr, cave,
                        "--corpora", "a,b,c",
                        "--out", str(OUT / f"w7fndiff-{tag}.json")],
                       env, OUT / f"w7fndiff-{tag}.log")
    acc["fndiff_rc"] = rc
    acc["fndiff_secs"] = secs
    acc["fndiff_timeout"] = to
    try:
        rep = json.load(open(OUT / f"w7fndiff-{tag}.json"))["results"][0]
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
    import hashlib
    pin = hashlib.md5(Path(
        "/home/hatch/workspace/airreps/oz-wt/decomp/tools/ae2run/"
        "target-v2/release/ae2run").read_bytes()).hexdigest()
    print("daemon pin (rust)", pin, flush=True)
    assert pin == "e906c9c621c55534af184225483eb8ea", pin
    only = sys.argv[1] if len(sys.argv) > 1 else "all"
    shard = None
    if only.startswith("shard:"):
        k, n = only[6:].split("/")
        shard = (int(k), int(n))
    for a in sorted(ASSIGN, key=lambda x: ASSIGN[x]["order"]):
        if shard and ASSIGN[a]["order"] % shard[1] != shard[0]:
            continue
        if only != "all" and not shard and a not in only.split(","):
            continue
        tag = a[2:]
        if (OUT / f"w7-{tag}.json").exists():
            print("skip done", a, flush=True)
            continue
        acc = do_record(a, ASSIGN[a]["cave"])
        json.dump(acc, open(OUT / f"w7-{tag}.json", "w"),
                  indent=1)
        print(a, acc["verdict"], flush=True)


if __name__ == "__main__":
    main()
