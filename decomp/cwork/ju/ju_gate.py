#!/usr/bin/env python3
"""Task JU re-gate helper: run fw_opt_driver_rs.py for one
record against a given source (relative to decomp/) and
record the JSON. Usage:
  ju_gate.py <addr> <size> <src-rel> <build> <entry> <tag>
Writes decomp/cwork/ju/gates/<addr>-<tag>.json and prints it."""
import json, subprocess, sys
from pathlib import Path

DECOMP = Path(__file__).resolve().parents[2]
PY = str(Path.home() / "workspace/airreps/decomp-tools/venv/bin/python")
addr, size, src, build, entry, tag = sys.argv[1:7]
r = subprocess.run([PY, str(DECOMP / "tools/fw-opt/fw_opt_driver_rs.py"),
                    addr, size, src, build, entry],
                   capture_output=True, text=True, cwd=DECOMP)
lines = [ln for ln in r.stdout.splitlines() if ln.startswith("{")]
if not lines:
    print("DRIVER FAILED", r.returncode, r.stdout[-500:], r.stderr[-500:])
    sys.exit(1)
out = json.loads(lines[-1])
out["ju_src"] = src; out["ju_tag"] = tag
dest = DECOMP / "cwork" / "ju" / "gates" / f"{addr}-{tag}.json"
dest.write_text(json.dumps(out, indent=1))
print(json.dumps(out))
