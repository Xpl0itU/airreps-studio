#!/usr/bin/env python3
"""OJ leg3: relocated gates, same driver/manifest as NX-OA/OI, daemon swapped via AE2RUN_BIN only.
Usage: run_gates.py <daemon-binary> <tag>"""
import json, os, subprocess, sys
from pathlib import Path
BIN, TAG = sys.argv[1], sys.argv[2]
WT = __import__("pathlib").Path(sys.argv[3]) if len(sys.argv) > 3 else Path.home()/"workspace/airreps/nxoa-wt"
DECOMP = WT/"decomp"
OUT = Path.home()/"workspace/airreps/os-wt/decomp/cwork/os/E2/gates"; OUT.mkdir(parents=True, exist_ok=True)
manifest = {r["entry"]: r for r in json.loads((DECOMP/"cwork/oa/tier1/tier1-manifest.json").read_text())}
WANT = "0x081ddc9c 0x081ecfe8 0x08202fd0 0x0820ebcc 0x0821283c 0x08298d18".split()
env = dict(os.environ); env["AE2RUN_BIN"] = BIN; env["PYTHONPATH"] = "/home/hatch/.local/lib/python3.12/site-packages" + (":"+env["PYTHONPATH"] if env.get("PYTHONPATH") else "")
rows = []
for addr in WANT:
    rec = manifest[addr]; tag = addr[2:]
    cmd = [sys.executable, str(DECOMP/"cwork/tools/oa_gate_driver.py"), addr, str(rec["census_span"]), rec["source"], rec["config"], rec["entry_symbol"], rec["cave"]]
    gj = {}
    for attempt in (1, 2):
        r = subprocess.run(cmd, capture_output=True, text=True, env=env, cwd=str(DECOMP))
        (OUT/f"gate-{TAG}-{tag}.log").write_text(r.stdout+"\nSTDERR:\n"+r.stderr)
        try:
            gj = json.loads(r.stdout.strip().splitlines()[-1]); break
        except Exception:
            gj = {}
    (OUT/f"gate-{TAG}-{tag}.json").write_text(json.dumps(gj, indent=1))
    row = {"entry": addr, "cave": rec["cave"], "verdict": gj.get("verdict"), "comparable": gj.get("comparable"), "failures": gj.get("failures"), "blocks": f"{gj.get('blocks_covered')}/{gj.get('blocks_total')}", "fail_detail": gj.get("fail_detail")}
    rows.append(row); print(TAG, row, flush=True)
# control 0x0834615c via fn_diff_test --corpora a
outp = OUT/f"control-{TAG}-0834615c.json"
if outp.exists(): outp.unlink()
r = subprocess.run([sys.executable, str(DECOMP/"cwork/tools/fn_diff_test.py"), "0x0834615c", "--corpora", "a", "--out", str(outp)], capture_output=True, text=True, env=env, cwd=str(DECOMP))
(OUT/f"control-{TAG}-0834615c.log").write_text(r.stdout+"\nSTDERR:\n"+r.stderr)
try:
    res = json.loads(outp.read_text())["results"][0]
    crow = {"entry": "0x0834615c", "verdict": res.get("verdict"), "comparable_total": res.get("comparable_total"), "corpora": res.get("corpora")}
except Exception as e:
    crow = {"entry": "0x0834615c", "verdict": f"ERROR {e!r}", "log_tail": r.stdout[-300:]+r.stderr[-300:]}
rows.append(crow); print(TAG, crow, flush=True)
(OUT/f"account-{TAG}.json").write_text(json.dumps(rows, indent=1))
print("GATES_DONE", TAG)
