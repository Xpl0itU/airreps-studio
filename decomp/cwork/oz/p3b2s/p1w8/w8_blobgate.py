#!/usr/bin/env python3
"""PR-P1-W8 leg 2 adjudication: blob re-gate of the 3 no-account
records' exact packaged v9 bytes (B2S build-form standard:
candidate = segment-extracted bytes, no compile-form assumption).
Gate: blob_gate_driver exact-hold vs ledger baseline; fn_diff:
blob_fn_diff IDENTICAL + joint_fail(a+b)==0. Production daemon
pin asserted; control 0x0834615c IDENTICAL 97 first."""
import hashlib, json, sys, time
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
BASE = 0x81CA000
seg = (P3 / "segment-w7.bin").read_bytes()
report = json.loads((P3 / "report-w7.json").read_text())
spans = {}
for e in report["change_set"]:
    if e["class"] == "source-rust":
        k = "0x%08x" % int(e["addr"], 16)
        spans[k] = max(spans.get(k, 0), e["span"])

# control first
cf = OUT / "w8-control.json"
env, _b = recipe_env("0x0834615c")
rc, secs, to = run([PY, "cwork/tools/fn_diff_test.py", "0x0834615c",
                    "--corpora", "a,b,c", "--out", str(cf)],
                   env, OUT / "w8-control.log")
rep = json.load(open(cf))["results"][0]
print("control", rep["verdict"], rep["comparable_total"], flush=True)
assert rep["verdict"] == "IDENTICAL" and rep["comparable_total"] == 97

(OUT / "blobs").mkdir(exist_ok=True)
results = {}
for a_hex in ("0x0828bc80", "0x0828be94", "0x08294ecc"):
    a = int(a_hex, 16)
    span = spans[a_hex]
    blob = seg[a - BASE: a - BASE + span]
    bf = OUT / "blobs" / f"{a_hex[2:]}.bin"
    bf.write_bytes(blob)
    # Baselines: bc80 from ledger proof via regate_build_rust;
    # be94 gate baseline per JV4 RESULTS-RELOCATION table
    # (comparable 103, 0 fail, blocks 3/3, C-semantic) — its
    # ledger proof text carries fn_diff numbers only;
    # 94ecc per its ledger proof text ("baseline gate at
    # gcc13@-Os C-semantic 104/0 4/4").
    INLINE = {
        "0x0828be94": ({"comparable": 103, "failures": 0,
                        "blocks_covered": 3, "blocks_total": 3,
                        "tier": "C-semantic"}, "gcc13@-Os"),
        "0x08294ecc": ({"comparable": 104, "failures": 0,
                        "blocks_covered": 4, "blocks_total": 4,
                        "tier": "C-semantic"}, "gcc13@-Os"),
    }
    if a_hex in INLINE:
        base, cfg = INLINE[a_hex]
    else:
        base, cfg = baseline(a_hex)
    env, build = recipe_env(a_hex)
    src = led[a_hex]["c_conversion"]["source"]
    sym = Path(src).stem
    acc = {"addr": a_hex, "span_packaged": span, "blob_sha256":
           hashlib.sha256(blob).hexdigest(), "baseline": base,
           "config": cfg, "build_used": build}
    rc, secs, to = run([PY, "cwork/oz/p3b2s/blob_gate_driver.py",
                        a_hex, str(led[a_hex]["size"]), src, cfg, sym,
                        a_hex, str(bf)], env, OUT / f"w8gate-{a_hex[2:]}.log")
    acc["gate_rc"], acc["gate_secs"] = rc, secs
    gate = None
    try:
        gate = json.loads((OUT / f"w8gate-{a_hex[2:]}.log")
                          .read_text().strip().splitlines()[-1])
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
    rc, secs, to = run([PY, "cwork/oz/p3b2s/blob_fn_diff.py",
                        a_hex, a_hex, str(bf), "--corpora", "a,b,c",
                        "--out", str(OUT / f"w8fndiff-{a_hex[2:]}.json")],
                       env, OUT / f"w8fndiff-{a_hex[2:]}.log")
    acc["fndiff_rc"], acc["fndiff_secs"] = rc, secs
    try:
        rep = json.load(open(OUT / f"w8fndiff-{a_hex[2:]}.json"))["results"][0]
        jf = sum((rep["corpora"].get(k) or {}).get("joint_fail", 0)
                 for k in ("a", "b"))
        acc["fndiff"] = {"verdict": rep["verdict"],
                         "comparable_total": rep["comparable_total"],
                         "divergent_cases": rep.get("divergent_cases"),
                         "joint_fail_ab": jf, "corpora": rep["corpora"]}
    except Exception as ex:
        acc["fndiff_error"] = str(ex)
    acc["verdict"] = "PASS" if (acc.get("gate_exact_hold")
                                and acc.get("fndiff", {}).get("verdict") == "IDENTICAL"
                                and acc.get("fndiff", {}).get("joint_fail_ab") == 0) else "FAIL"
    results[a_hex] = acc
    print(a_hex, acc["verdict"], json.dumps(acc.get("gate"))[:200],
          json.dumps(acc.get("fndiff"))[:200], flush=True)
(OUT / "w8-blobgate.json").write_text(json.dumps(results, indent=1))
print("DONE", flush=True)
