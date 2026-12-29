#!/usr/bin/env python3
"""MT-D gate helper: mt_gate pattern, artefacts under cwork/mt/gates-mtd/.
Usage: mtd_gate.py <addr> <size> <src-rel> <entry> <build> <tag>"""
import json, subprocess, sys
from pathlib import Path
DECOMP = Path(__file__).resolve().parents[2]
PY = str(Path.home() / "workspace/airreps/decomp-tools/venv/bin/python")
addr, size, src, entry, build, tag = sys.argv[1:7]
r = subprocess.run([PY, str(DECOMP / "tools/fw-opt/fw_opt_driver_rs.py"),
                    addr, size, src, build, entry],
                   capture_output=True, text=True, cwd=DECOMP)
lines = [ln for ln in r.stdout.splitlines() if ln.startswith("{")]
if not lines:
    print("DRIVER FAILED", r.returncode, r.stdout[-800:], r.stderr[-800:])
    sys.exit(1)
out = json.loads(lines[-1])
out["mtd_src"] = src; out["mtd_tag"] = tag; out["mtd_build"] = build
dest = DECOMP / "cwork" / "mt" / "gates-mtd" / f"{addr}-{tag}.json"
dest.parent.mkdir(parents=True, exist_ok=True)
dest.write_text(json.dumps(out, indent=1))
print(json.dumps(out))
