#!/usr/bin/env python3
"""Task IJ driver-route adjudication (IG S1 route): fw-opt's entry
finder refuses non-regsim signatures, so these records are measured
by invoking fw_opt_driver.py directly — once on the shipped source
(baseline) and once with the variant swapped in at the shipped
path, restored byte-verified afterwards. All execution is the
daemon chain inside the driver; this script only swaps files.

Usage: driver_run.py <pool.json> <variants-dir|-> <out.json>
Variant file for address A: <variants-dir>/<A>.c (if present).
"""
import hashlib
import json
import subprocess
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[3]
DECOMP = REPO / "decomp"
PY = Path.home() / "workspace/airreps/decomp-tools/venv/bin/python3"
DRIVER = DECOMP / "tools/fw-opt/fw_opt_driver.py"


def adjudicate(rec):
    r = subprocess.run(
        [str(PY), str(DRIVER), rec["address"], str(rec["size"]),
         rec["src"], rec["build"], rec["symbol"]],
        capture_output=True, text=True, cwd=REPO)
    if r.returncode != 0:
        return {"error": r.stderr.strip().splitlines()[-1]
                if r.stderr.strip() else f"exit {r.returncode}"}
    return json.loads(r.stdout.strip().splitlines()[-1])


def main():
    pool = json.load(open(sys.argv[1]))
    vdir = None if sys.argv[2] == "-" else Path(sys.argv[2])
    out = {}
    for rec in pool:
        ship = DECOMP / rec["src"]
        orig = ship.read_bytes()
        row = {"baseline": adjudicate(rec)}
        if vdir is not None:
            vf = vdir / (rec["address"] + ".c")
            if vf.exists():
                ship.write_bytes(vf.read_bytes())
                try:
                    row["variant"] = adjudicate(rec)
                finally:
                    ship.write_bytes(orig)
                assert ship.read_bytes() == orig, "restore failed"
                row["restored_sha"] = hashlib.sha256(orig).hexdigest()
        out[rec["address"]] = row
        print(rec["address"], json.dumps(row)[:200], flush=True)
    json.dump(out, open(sys.argv[3], "w"), indent=1)


if __name__ == "__main__":
    main()
