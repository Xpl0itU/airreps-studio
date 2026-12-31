#!/usr/bin/env python3
"""Solo re-run of the relocated gate for convicted records (minimized repro)."""
import json, os, subprocess, sys
from pathlib import Path
HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent.parent
PY = sys.executable
CONV = ["0x082aeb40","0x0821283c","0x08298d18","0x08294340","0x082d49f8"]
man = {r["entry"]: r for r in json.loads((DECOMP/"cwork/oa/tier1/tier1-manifest.json").read_text())}
for addr in CONV:
    rec = man[addr]; tag = addr[2:]
    r = subprocess.run([PY, str(DECOMP/"cwork/tools/oa_gate_driver.py"), addr, str(rec["census_span"]), rec["source"], rec["config"], rec["entry_symbol"], rec["cave"]], capture_output=True, text=True, env=dict(os.environ))
    (HERE/f"repro-gate-{tag}.log").write_text(r.stdout+"\nSTDERR:\n"+r.stderr)
    try: gj = json.loads(r.stdout.strip().splitlines()[-1])
    except Exception: gj = {}
    (HERE/f"repro-gate-{tag}.json").write_text(json.dumps(gj, indent=1))
    print(addr, json.dumps(gj), flush=True)
