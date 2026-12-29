#!/usr/bin/env python3
"""MS-G re-gate helper: ms2_gate pattern, artefacts under cwork/msg/gates/.
Usage: msg_gate.py <addr> <size> <src-rel> <entry> <tag>"""
import json, subprocess, sys
from pathlib import Path
DECOMP = Path(__file__).resolve().parents[2]
PY = str(Path.home() / "workspace/airreps/decomp-tools/venv/bin/python")
addr, size, src, entry, tag = sys.argv[1:6]
r = subprocess.run([PY, str(DECOMP / "tools/fw-opt/fw_opt_driver_rs.py"),
                    addr, size, src, "gcc13@-Os", entry],
                   capture_output=True, text=True, cwd=DECOMP)
lines = [ln for ln in r.stdout.splitlines() if ln.startswith("{")]
if not lines:
    print("DRIVER FAILED", r.returncode, r.stdout[-600:], r.stderr[-600:])
    sys.exit(1)
out = json.loads(lines[-1])
out["msg_src"] = src; out["msg_tag"] = tag
dest = DECOMP / "cwork" / "msg" / "gates" / f"{addr}-{tag}.json"
dest.parent.mkdir(parents=True, exist_ok=True)
dest.write_text(json.dumps(out, indent=1))
print(json.dumps(out))
