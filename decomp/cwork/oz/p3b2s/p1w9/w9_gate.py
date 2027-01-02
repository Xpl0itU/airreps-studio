#!/usr/bin/env python3
"""PR-P1-W9 Step 4 pre-build gate: the 8 repaired records' FIXED forms
at their v9 placement geometry, production daemon (pin asserted,
control 0x0834615c IDENTICAL 97 first).
- tail quartet (in-span in v9): candidate blob = in-span gate compile
  of the fixed Rust source at the stock entry (bytecheck_inspan form),
  adjudicated by blob_gate_driver + blob_fn_diff at the entry.
  Baseline substitution (named): oz ledger proof text for these 4
  carries NX-2 fn_diff numbers only, no parseable gate baseline;
  baseline comparable = NX-2 corpus-a comparable from the ledger
  proof (103/103/103/28), failures 0, blocks full-coverage required,
  tier C-semantic. (W8 used the same 103 for 0x0828be94 from JV4.)
- OI quartet (relocated in v9): oa_gate_driver + oa_fn_diff at the
  placed-w7 caves; baseline from regate_build_rust.baseline (parses).
Standard: exact-hold + fn_diff IDENTICAL + joint_fail(a+b)==0."""
import hashlib, json, os, re, sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
P3 = HERE.parent
DECOMP = P3.parent.parent.parent
OUT = HERE
sys.path.insert(0, str(P3))
sys.path.insert(0, str(P3 / "p1w7"))
from regate_build_rust import baseline  # noqa: E402
from regate_w7 import run, recipe_env  # noqa: E402

pin = hashlib.md5(Path(
    "/home/hatch/workspace/airreps/oz-wt/decomp/tools/ae2run/"
    "target-v2/release/ae2run").read_bytes()).hexdigest()
assert pin == "e906c9c621c55534af184225483eb8ea", pin
print("daemon pin OK", pin, flush=True)

PY = "/home/hatch/workspace/airreps/decomp-tools/venv/bin/python"
led = json.load(open(DECOMP / "ledger.json"))
placed = json.loads((P3 / "placed-w7.json").read_text())
CAVES = {r["addr"]: r for r in placed["relocated"]}

# control first
cf = OUT / "w9-control.json"
env, _b = recipe_env("0x0834615c")
run([PY, "cwork/tools/fn_diff_test.py", "0x0834615c",
     "--corpora", "a,b,c", "--out", str(cf)], env, OUT / "w9-control.log")
rep = json.load(open(cf))["results"][0]
print("control", rep["verdict"], rep["comparable_total"], flush=True)
assert rep["verdict"] == "IDENTICAL" and rep["comparable_total"] == 97

TAIL = {  # addr: NX-2 corpus-a comparable (ledger proof text)
    "0x0825e02c": 103, "0x0828be94": 103,
    "0x0828d7dc": 103, "0x0828f5a4": 28}
OI = ["0x0821283c", "0x0825644c", "0x082b3e56", "0x082d49f8"]

results = {}

# ---- in-span tail quartet: compile fixed form in-process ----
sys.path.insert(0, str(P3))
import compile_blob  # noqa: E402
RS = compile_blob.load_rs()


def inspan_blob(addr):
    env, _b = recipe_env(addr)
    form = ("o3" if env.get("NY_RS_OPT") == "3"
            else "json-ny" if "RUSTC_BOOTSTRAP" in env else "standing")
    for k in ("NY_RS_OPT", "NY_RS_TARGET_DIR", "RUSTC_BOOTSTRAP",
              "NY_RS_EXTRA"):
        os.environ.pop(k, None)
    os.environ.update(compile_blob.form_env(form))
    e = led[addr]
    src_rel = e["c_conversion"]["source"]
    src = DECOMP / src_rel
    symbol = Path(src_rel).stem
    span = int(e["size"])
    m = re.search(r"chain recipe ([A-Za-z0-9]+@[A-Za-z0-9-]+)",
                  e["c_conversion"]["proof"])
    build = m.group(1) if m else "gcc13@-Os"
    cname, opt = build.split("@")
    ft = RS.ft
    cfg = dict(ft.cprobe.COMPILERS[cname])
    cfg["extra"] = list(cfg.get("extra", [])) + \
        ["-include", str(DECOMP / "cwork/tools/ghidra_types.h")] + \
        list(ft.BUILD_EXTRA_FLAGS)
    RS.RS_ENTRY_SYMBOL = symbol
    blob = RS.rs_compile_candidate(cfg, src, opt, symbol,
                                   int(addr, 16), span, f"w9_{addr[2:]}")
    return blob, form, build


def finish(acc, base, cfg):
    g = acc.get("gate")
    if g:
        acc["gate_exact_hold"] = bool(
            g["comparable"] >= base["comparable"] and g["failures"] == 0
            and g["blocks_covered"] == g["blocks_total"]
            and g["blocks_total"] >= base["blocks_total"]
            and g["verdict"] == base["tier"])
    acc["verdict"] = "PASS" if (
        acc.get("gate_exact_hold")
        and acc.get("fndiff", {}).get("verdict") == "IDENTICAL"
        and acc.get("fndiff", {}).get("joint_fail_ab") == 0) else "FAIL"
    return acc


def blob_fndiff(acc, addr, cand, bf, env):
    rc, secs, to = run([PY, "cwork/oz/p3b2s/blob_fn_diff.py",
                        addr, cand, str(bf), "--corpora", "a,b,c",
                        "--out", str(OUT / f"w9fndiff-{addr[2:]}.json")],
                       env, OUT / f"w9fndiff-{addr[2:]}.log")
    acc["fndiff_rc"] = rc
    try:
        rep = json.load(open(OUT / f"w9fndiff-{addr[2:]}.json"))["results"][0]
        jf = sum((rep["corpora"].get(k) or {}).get("joint_fail", 0)
                 for k in ("a", "b"))
        acc["fndiff"] = {"verdict": rep["verdict"],
                         "comparable_total": rep["comparable_total"],
                         "divergent_cases": rep.get("divergent_cases"),
                         "joint_fail_ab": jf, "corpora": rep["corpora"]}
    except Exception as ex:
        acc["fndiff_error"] = str(ex)


for addr, nx_a in TAIL.items():
    tag = addr[2:]
    blob, form, build = inspan_blob(addr)
    (OUT / "blobs").mkdir(exist_ok=True)
    bf = OUT / "blobs" / f"{tag}.bin"
    bf.write_bytes(blob)
    base = {"comparable": nx_a, "failures": 0, "blocks_covered": 0,
            "blocks_total": 0, "tier": "C-semantic"}
    cfg = "gcc13@-Os"
    env, _b = recipe_env(addr)
    src = led[addr]["c_conversion"]["source"]
    sym = Path(src).stem
    acc = {"addr": addr, "geometry": "in-span", "form": form,
           "build": build, "blob_len": len(blob),
           "blob_sha256": hashlib.sha256(blob).hexdigest(),
           "baseline_substitution": "NX-2 corpus-a comparable (ledger proof)",
           "baseline": base, "config": cfg}
    rc, secs, to = run([PY, "cwork/oz/p3b2s/blob_gate_driver.py",
                        addr, str(led[addr]["size"]), src, cfg, sym,
                        addr, str(bf)], env, OUT / f"w9gate-{tag}.log")
    acc["gate_rc"] = rc
    try:
        acc["gate"] = json.loads((OUT / f"w9gate-{tag}.log")
                                 .read_text().strip().splitlines()[-1])
    except Exception as ex:
        acc["gate_error"] = str(ex)
    if acc.get("gate"):
        base["blocks_total"] = acc["gate"]["blocks_total"]
        base["blocks_covered"] = acc["gate"]["blocks_total"]
    blob_fndiff(acc, addr, addr, bf, env)
    results[addr] = finish(acc, base, cfg)
    print(addr, results[addr]["verdict"], flush=True)

for addr in OI:
    tag = addr[2:]
    cave = CAVES[addr]["cave"]
    base, cfg = baseline(addr)
    env, build = recipe_env(addr)
    src = led[addr]["c_conversion"]["source"]
    sym = Path(src).stem
    span = led[addr]["size"]
    acc = {"addr": addr, "geometry": "relocated", "cave": cave,
           "cave_span": CAVES[addr].get("cave_span"), "build_used": build,
           "baseline": base, "config": cfg, "source": src}
    rc, secs, to = run([PY, "cwork/tools/oa_gate_driver.py", addr,
                        str(span), src, cfg, sym, cave],
                       env, OUT / f"w9gate-{tag}.log")
    acc["gate_rc"] = rc
    try:
        acc["gate"] = json.loads((OUT / f"w9gate-{tag}.log")
                                 .read_text().strip().splitlines()[-1])
    except Exception as ex:
        acc["gate_error"] = str(ex)
    rc, secs, to = run([PY, "cwork/tools/oa_fn_diff.py", addr, cave,
                        "--corpora", "a,b,c",
                        "--out", str(OUT / f"w9fndiff-{tag}.json")],
                       env, OUT / f"w9fndiff-{tag}.log")
    acc["fndiff_rc"] = rc
    try:
        rep = json.load(open(OUT / f"w9fndiff-{tag}.json"))["results"][0]
        jf = sum((rep["corpora"].get(k) or {}).get("joint_fail", 0)
                 for k in ("a", "b"))
        acc["fndiff"] = {"verdict": rep["verdict"],
                         "comparable_total": rep["comparable_total"],
                         "divergent_cases": rep.get("divergent_cases"),
                         "joint_fail_ab": jf, "corpora": rep["corpora"]}
    except Exception as ex:
        acc["fndiff_error"] = str(ex)
    results[addr] = finish(acc, base, cfg)
    print(addr, results[addr]["verdict"], flush=True)

(OUT / "w9-pregate.json").write_text(json.dumps(results, indent=1))
print("DONE", {a: r["verdict"] for a, r in results.items()}, flush=True)
