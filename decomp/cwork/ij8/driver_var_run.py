#!/usr/bin/env python3
"""Task IJ8 variant adjudication via the direct fw-opt driver route
(same route as IJ5/IJ7: the driver takes the symbol from argv and
gi_formed derives it name-agnostically; no tree swapping).
Usage: driver_var_run.py <chunk-index> <chunk-size>"""
import json, subprocess, sys
from pathlib import Path
REPO = Path(__file__).resolve().parents[3]
DECOMP = REPO / "decomp"
PY = Path.home() / "workspace/airreps/decomp-tools/venv/bin/python3"
DRIVER = DECOMP / "tools/fw-opt/fw_opt_driver.py"
attempt = json.load(open(DECOMP / "cwork/ij8/attempt.json"))
idx, size = int(sys.argv[1]), int(sys.argv[2])
chunk = attempt[idx*size:(idx+1)*size]
outp = DECOMP / f"cwork/ij8/driver-var-{idx}.json"
out = json.load(open(outp)) if outp.exists() else {}
for rec in chunk:
    a = rec["address"]
    if a in out and "verdict" in out[a]:
        continue
    sym = rec["symbol"] or f"fn_{a[2:]}"
    r = subprocess.run([str(PY), str(DRIVER), a, str(rec["size"]),
                        f"cwork/ij8/variants/{a}.c", rec["build"], sym],
                       capture_output=True, text=True, cwd=DECOMP)
    if r.returncode != 0:
        out[a] = {"error": (r.stderr.strip().splitlines() or ["?"])[-1]}
    else:
        out[a] = json.loads(r.stdout.strip().splitlines()[-1])
    json.dump(out, open(outp, "w"), indent=1)
    print(a, json.dumps(out[a])[:160], flush=True)
print("chunk", idx, "done", len(out))
