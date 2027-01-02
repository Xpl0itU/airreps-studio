#!/usr/bin/env python3
"""PR-P1-W6 control: 0x0834615c fn_diff on the production
daemon (pin asserted), exactly the regate_build control
step form. Must read IDENTICAL comparable 97 before any
ruling in this task."""
import hashlib, json, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
from regate190_w6 import run, recipe_env, OUT, PY  # noqa: E402

pin = hashlib.md5(Path(
    "/home/hatch/workspace/airreps/oz-wt/decomp/tools/ae2run/"
    "target-v2/release/ae2run").read_bytes()).hexdigest()
print("daemon pin (rust)", pin, flush=True)
assert pin == "e906c9c621c55534af184225483eb8ea", pin
cf = OUT / "bfndiff-w6-control.json"
env, _build = recipe_env("0x0834615c")
rc, secs, to = run(
    [PY, "cwork/tools/fn_diff_test.py", "0x0834615c",
     "--corpora", "a,b,c", "--out", str(cf)],
    env, OUT / "bfndiff-w6-control.log")
print("control rc", rc, secs, "timeout", to, flush=True)
rep = json.load(open(cf))["results"][0]
print("control", rep["verdict"], rep["comparable_total"],
      rep["corpora"], flush=True)
assert rep["verdict"] == "IDENTICAL" and rep["comparable_total"] == 97
print("CONTROL OK", flush=True)
