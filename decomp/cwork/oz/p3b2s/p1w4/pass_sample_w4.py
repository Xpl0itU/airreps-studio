#!/usr/bin/env python3
"""PR-P1-W4 no-regression sample: re-run the fn_diff legs of the
26 set-(b) PASS records (W1B regate-rust accounts) on the FIXED
daemon (scratch pin 5414df0a). PASS = IDENTICAL + joint_fail 0,
comparable == the W1B account's comparable_total."""
import json, os, subprocess, sys, time
from pathlib import Path

DECOMP = Path.home() / "workspace/airreps/oz-wt/decomp"
OUT = DECOMP / "cwork/oz/p3b2s"
W4 = OUT / "p1w4/passcheck"
W4.mkdir(exist_ok=True)
PY = str(Path.home() / "workspace/airreps/decomp-tools/venv/bin/python")
FIX = "/home/hatch/workspace/airreps/oz-w4-scratch/build/tools/ae2run/target-v2/release/ae2run"
ADDRS = ["0x081cc0c6","0x081cc21c","0x081cc444","0x081cc46c","0x081cc4c0",
"0x081cc95c","0x081cc984","0x081cc9ac","0x081ccc78","0x081d0004",
"0x081d003c","0x081dc1c0","0x081ec070","0x0820fc80","0x0822f010",
"0x08237e78","0x0826537c","0x0828bc5c","0x0828d860","0x0828e358",
"0x0828f584","0x0828f63c","0x0828f65c","0x082c0948","0x082cacec",
"0x082d5528"]
res = {}
for addr in ADDRS:
    tag = addr[2:]
    acc = json.load(open(OUT / f"regate-rust-{tag}.json"))
    link = acc["link"]
    env = dict(os.environ)
    env["AE2RUN_BIN"] = FIX
    env["AE2RUN_HOST_OFF"] = "1"
    env.update(acc.get("recipe_env") or {})
    out = W4 / f"bfndiff-w4-{tag}.json"
    t0 = time.time()
    with open(W4 / f"bfndiff-w4-{tag}.log", "w") as lf:
        rc = subprocess.run([PY, "cwork/oz/p3b2s/blob_fn_diff.py", addr,
                             link, str(OUT / f"blobs/{tag}.bin"),
                             "--corpora", "a,b,c", "--out", str(out)],
                            cwd=DECOMP, env=env, stdout=lf,
                            stderr=subprocess.STDOUT).returncode
    rep = json.load(open(out))["results"][0]
    jf = sum((rep["corpora"].get(k) or {}).get("joint_fail", 0)
             for k in ("a", "b"))
    ok = rep["verdict"] == "IDENTICAL" and jf == 0 and \
        rep["comparable_total"] == acc["fndiff"]["comparable_total"]
    res[addr] = {"verdict": rep["verdict"], "comparable": rep["comparable_total"],
                 "expected": acc["fndiff"]["comparable_total"],
                 "joint_fail": jf, "ok": ok, "secs": round(time.time()-t0,1)}
    print(addr, res[addr], flush=True)
(W4 / "summary.json").write_text(json.dumps(res, indent=1))
print("PASS sample:", sum(1 for v in res.values() if v["ok"]), "/", len(res))
