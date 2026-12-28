#!/usr/bin/env python3
"""Task IS driver-route adjudication.

fw-opt's Rust driver pins the entry symbol derived from the
shipped source for both its baseline and variant runs, so a
variant whose entry symbol is RENAMED aborts in its standalone
section compile (section .text.<old symbol> empty — measured
in RESULTS-IS §mechanics). The rename route therefore invokes
fw_opt_driver.py directly (the IG/IJ driver route): baseline
with the shipped symbol, variant swapped in at the shipped
path with the NEW symbol passed explicitly, shipped bytes
restored and sha-verified afterwards. gi_formed itself
re-derives the entry symbol from the source text (fn_/func_
primary; the Task IJ5 descriptive fallback for names ending
_<addr>), so the formed adjudication sees the renamed entry
exactly as the shipped tree will present it. All execution
is the daemon chain inside the driver; this script only
swaps files.

Usage: driver_run_is.py <pool.json> <variants-dir|-> <out.json>
Pool entries: {address, size, src, build, symbol_base,
symbol_var (optional)}. Variant file: <variants-dir>/<A>.c.
Callers are run with variants-dir '-' (baseline only).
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


def adjudicate(rec, symbol):
    r = subprocess.run(
        [str(PY), str(DRIVER), rec["address"], str(rec["size"]),
         rec["src"], rec["build"], symbol],
        capture_output=True, text=True, cwd=REPO)
    if r.returncode != 0:
        tail = r.stderr.strip().splitlines()
        return {"error": tail[-1] if tail else f"exit {r.returncode}"}
    return json.loads(r.stdout.strip().splitlines()[-1])


def main():
    pool = json.load(open(sys.argv[1]))
    vdir = None if sys.argv[2] == "-" else Path(sys.argv[2])
    out = {}
    for rec in pool:
        ship = DECOMP / rec["src"]
        orig = ship.read_bytes()
        row = {"baseline": adjudicate(rec, rec["symbol_base"])}
        out[rec["address"]] = row
        json.dump(out, open(sys.argv[3], "w"), indent=1)
        if vdir is not None:
            vf = vdir / (rec["address"] + ".c")
            if vf.exists():
                ship.write_bytes(vf.read_bytes())
                try:
                    row["variant"] = adjudicate(
                        rec, rec.get("symbol_var", rec["symbol_base"]))
                finally:
                    ship.write_bytes(orig)
                assert ship.read_bytes() == orig, "restore failed"
                row["restored_sha"] = hashlib.sha256(orig).hexdigest()
        out[rec["address"]] = row
        print(rec["address"], json.dumps(row)[:220], flush=True)
    json.dump(out, open(sys.argv[3], "w"), indent=1)


if __name__ == "__main__":
    main()
