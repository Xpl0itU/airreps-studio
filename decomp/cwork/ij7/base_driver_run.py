#!/usr/bin/env python3
"""Task IJ7 fresh baselines via the direct fw-opt driver route on the
shipped sources (the binary route's detached processes kept dying
under this box's session cleanup; the driver route is the same
gi_formed chain IJ5 used for its driver-route baseline and for all
variant adjudications). Resumable: skips records already present.
Usage: base_driver_run.py <chunk-index> <chunk-size> — chunks are
taken over base-missing.json order."""
import json, subprocess, sys
from pathlib import Path
REPO = Path(__file__).resolve().parents[3]
DECOMP = REPO / "decomp"
PY = Path.home() / "workspace/airreps/decomp-tools/venv/bin/python3"
DRIVER = DECOMP / "tools/fw-opt/fw_opt_driver.py"
led = json.load(open(DECOMP / "ledger.json"))
pop = {r["address"]: r for r in json.load(open(DECOMP / "cwork/ij7/population.json"))}
missing = json.load(open(DECOMP / "cwork/ij7/base-missing.json"))
idx, size = int(sys.argv[1]), int(sys.argv[2])
chunk = missing[idx*size:(idx+1)*size]
outp = DECOMP / "cwork/ij7/driver-base.json"
out = json.load(open(outp)) if outp.exists() else {}
for a in chunk:
    if a in out and "baseline" in out[a]:
        continue
    rec = pop[a]
    sym = rec["symbol"] or f"fn_{a[2:]}"
    r = subprocess.run([str(PY), str(DRIVER), a, str(led[a]["size"]),
                        rec["src"], rec["build"], sym],
                       capture_output=True, text=True, cwd=DECOMP)
    if r.returncode != 0:
        out[a] = {"error": (r.stderr.strip().splitlines() or ["?"])[-1],
                  "build": rec["build"]}
    else:
        out[a] = {"baseline": json.loads(r.stdout.strip().splitlines()[-1]),
                  "build": rec["build"]}
    json.dump(out, open(outp, "w"), indent=1)
    print(a, json.dumps(out[a])[:150], flush=True)
print("chunk", idx, "done", len(out))
