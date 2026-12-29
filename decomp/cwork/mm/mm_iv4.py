#!/usr/bin/env python3
"""Task MM: re-run the IV4 gate for 0x081fcf2c on the current chain.

Baseline leg = the standing (pre-v2) Rust port, exactly the file
IV4 gated (decomp/cwork/iv4/before/copy_adjust_table__081fcf2c.rs);
variant leg = IV4's discarded v2 restatement
(decomp/cwork/iv4/variants/copy_adjust_table__081fcf2c.rs). Both
through fw_opt_driver_rs.py with IV4's recipe (gcc13@-Os chain
recipe). IV4's recorded figures: baseline 80 comparable / 0
failures / blocks 12/12; variant 89 / 0 / 12/12. Output appends
one row to mm/rows-iv4.json.
"""
import json
import os
import subprocess
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
ROOT = DECOMP.parent
PY = Path.home() / "workspace/airreps/decomp-tools/venv/bin/python3"
DRIVER = DECOMP / "tools" / "fw-opt" / "fw_opt_driver_rs.py"
ADDR, SIZE, BUILD = "0x081fcf2c", 110, "gcc13@-Os"
SYM = "copy_adjust_table__081fcf2c"
LEGS = {
    "baseline": "cwork/iv4/before/copy_adjust_table__081fcf2c.rs",
    "variant": "cwork/iv4/variants/copy_adjust_table__081fcf2c.rs",
}

env = dict(os.environ)
env["AE2RUN_BIN"] = str(HERE / "ae2run-mm")
env["AE2RUN_HOST_OFF"] = "1"

row = {"address": ADDR, "legs": {}}
for name, src in LEGS.items():
    cmd = [str(PY), str(DRIVER), ADDR, str(SIZE), src, BUILD, SYM]
    t0 = time.time()
    p = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True,
                       timeout=1800, env=env)
    dt = round(time.time() - t0, 1)
    lines = (p.stdout or "").strip().splitlines()
    if not lines:
        row["legs"][name] = {"outcome": "error",
                             "error": (p.stderr or "")[-400:],
                             "secs": dt}
    else:
        d = json.loads(lines[-1])
        d = {k: d.get(k) for k in
             ("verdict", "tier", "comparable", "failures",
              "blocks_covered", "blocks_total", "cand_text_bytes",
              "byte_identical", "formed_verdict")}
        d["outcome"] = "verdict"
        d["secs"] = dt
        row["legs"][name] = d
    print(name, json.dumps(row["legs"][name]), flush=True)

(HERE / "rows-iv4.json").write_text(json.dumps(row, indent=1))
print("written rows-iv4.json")
