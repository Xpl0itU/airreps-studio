#!/usr/bin/env python3
"""PR-P1-W9 Step 4b: the 3 tail records whose FIXED forms the
contained-entry guard refuses in-span (audited spans 54/70/26 contain
the next census entry, referenced from outside) are gated at fresh
relocation caves, W7 s1b precedent: OA relocated gate on the
production daemon (pin asserted, control first), exact-hold vs the
named NX-2 baseline substitution + fn_diff IDENTICAL + joint 0."""
import hashlib, json, sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
P3 = HERE.parent
DECOMP = P3.parent.parent.parent
OUT = HERE
sys.path.insert(0, str(P3))
sys.path.insert(0, str(P3 / "p1w7"))
from regate_w7 import run, recipe_env  # noqa: E402

pin = hashlib.md5(Path(
    "/home/hatch/workspace/airreps/oz-wt/decomp/tools/ae2run/"
    "target-v2/release/ae2run").read_bytes()).hexdigest()
assert pin == "e906c9c621c55534af184225483eb8ea", pin
print("daemon pin OK", pin, flush=True)
PY = "/home/hatch/workspace/airreps/decomp-tools/venv/bin/python"
led = json.load(open(DECOMP / "ledger.json"))

cf = OUT / "w9-control-reloc.json"
env, _b = recipe_env("0x0834615c")
run([PY, "cwork/tools/fn_diff_test.py", "0x0834615c",
     "--corpora", "a,b,c", "--out", str(cf)], env,
    OUT / "w9-control-reloc.log")
rep = json.load(open(cf))["results"][0]
print("control", rep["verdict"], rep["comparable_total"], flush=True)
assert rep["verdict"] == "IDENTICAL" and rep["comparable_total"] == 97

# addr: (cave, cave_len, NX-2 corpus-a comparable baseline)
JOBS = {"0x0825e02c": ("0x8393d48", 64, 103),
        "0x0828be94": ("0x8393e48", 80, 103),
        "0x0828f5a4": ("0x8393f48", 32, 28)}
results = {}
for addr, (cave, cave_len, nx_a) in JOBS.items():
    tag = addr[2:]
    base = {"comparable": nx_a, "failures": 0, "blocks_covered": 0,
            "blocks_total": 0, "tier": "C-semantic"}
    cfg = "gcc13@-Os"
    env, build = recipe_env(addr)
    src = led[addr]["c_conversion"]["source"]
    sym = Path(src).stem
    acc = {"addr": addr, "geometry": "relocated", "cave": cave,
           "cave_len": cave_len, "build_used": build,
           "baseline_substitution": "NX-2 corpus-a comparable (ledger proof)",
           "baseline": base, "config": cfg, "source": src}
    rc, secs, to = run([PY, "cwork/tools/oa_gate_driver.py", addr,
                        str(led[addr]["size"]), src, cfg, sym, cave],
                       env, OUT / f"w9gate-reloc-{tag}.log")
    acc["gate_rc"] = rc
    try:
        acc["gate"] = json.loads((OUT / f"w9gate-reloc-{tag}.log")
                                 .read_text().strip().splitlines()[-1])
    except Exception as ex:
        acc["gate_error"] = str(ex)
    if acc.get("gate"):
        base["blocks_total"] = acc["gate"]["blocks_total"]
        base["blocks_covered"] = acc["gate"]["blocks_total"]
        g = acc["gate"]
        acc["gate_exact_hold"] = bool(
            g["comparable"] >= base["comparable"] and g["failures"] == 0
            and g["blocks_covered"] == g["blocks_total"]
            and g["verdict"] == base["tier"])
    rc, secs, to = run([PY, "cwork/tools/oa_fn_diff.py", addr, cave,
                        "--corpora", "a,b,c",
                        "--out", str(OUT / f"w9fndiff-reloc-{tag}.json")],
                       env, OUT / f"w9fndiff-reloc-{tag}.log")
    acc["fndiff_rc"] = rc
    try:
        rep = json.load(open(OUT / f"w9fndiff-reloc-{tag}.json"))["results"][0]
        jf = sum((rep["corpora"].get(k) or {}).get("joint_fail", 0)
                 for k in ("a", "b"))
        acc["fndiff"] = {"verdict": rep["verdict"],
                         "comparable_total": rep["comparable_total"],
                         "divergent_cases": rep.get("divergent_cases"),
                         "joint_fail_ab": jf, "corpora": rep["corpora"]}
    except Exception as ex:
        acc["fndiff_error"] = str(ex)
    acc["verdict"] = "PASS" if (
        acc.get("gate_exact_hold")
        and acc.get("fndiff", {}).get("verdict") == "IDENTICAL"
        and acc.get("fndiff", {}).get("joint_fail_ab") == 0) else "FAIL"
    results[addr] = acc
    print(addr, acc["verdict"], flush=True)
(OUT / "w9-reloc-gate.json").write_text(json.dumps(results, indent=1))
print("DONE", {a: r["verdict"] for a, r in results.items()}, flush=True)
