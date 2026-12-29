#!/usr/bin/env python3
"""Task MQ: re-gate 0x081fcf2c under the relaxed exact-hold keep rule
(adopted 2026-12-29: keep = comparable >= baseline + 0 failures +
full block coverage + tier >= baseline + recorded explanation of
any increase). Mirrors mm_iv4.py exactly except the daemon pin
(mq/ae2run-mq, built in-worktree via tools/ae2run/build.sh,
md5 f62b722dba3ab5d5d9d03ad54ac30843, cross-validated on
0x0825c4bc: FAIL 34 cmp / 1 f / blocks 4/5, digit-exact vs MF/MM)
and the output path (mq/rows-iv4.json)."""
import json, os, subprocess, time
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
env["AE2RUN_BIN"] = str(HERE / "ae2run-mq")
env["AE2RUN_HOST_OFF"] = "1"
row = {"address": ADDR, "legs": {}}
for name, src in LEGS.items():
    cmd = [str(PY), str(DRIVER), ADDR, str(SIZE), src, BUILD, SYM]
    t0 = time.time()
    p = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, timeout=1800, env=env)
    dt = round(time.time() - t0, 1)
    lines = (p.stdout or "").strip().splitlines()
    if not lines:
        row["legs"][name] = {"outcome": "error", "error": (p.stderr or "")[-400:], "secs": dt}
    else:
        d = json.loads(lines[-1])
        d = {k: d.get(k) for k in ("verdict", "tier", "comparable", "failures",
             "blocks_covered", "blocks_total", "cand_text_bytes",
             "byte_identical", "formed_verdict")}
        d["outcome"] = "verdict"; d["secs"] = dt
        row["legs"][name] = d
    print(name, json.dumps(row["legs"][name]), flush=True)
(HERE / "rows-iv4.json").write_text(json.dumps(row, indent=1))
print("written mq/rows-iv4.json")
