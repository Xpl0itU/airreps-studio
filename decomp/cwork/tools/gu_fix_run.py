#!/usr/bin/env python3
"""gu_fix_run — Task GU item 1 regression set: run the
16 GJ/GT deterministic tooling-error records through
gu_run.py, one subprocess per record with a 360 s wall
clock (GJ's singles cure; the runaway 0x08294f04 must
not hold the set). Each record lands in
gu-fix-raw-<addr>.json; a timeout lands as a TIMEOUT
entry. Run with the decomp-tools venv python.
"""
import json
import subprocess
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
CW = HERE.parent
PY = sys.executable


def main():
    pop = json.loads((CW / "population-gu-fix.json").read_text())
    out = {}
    outp = CW / "gu-fix-raw.json"
    if outp.exists():
        out = json.loads(outp.read_text())
    for rec in pop["functions"]:
        addr = rec["address"]
        if addr in out:
            continue
        t0 = time.time()
        try:
            r = subprocess.run(
                [PY, str(HERE / "gu_run.py"),
                 "--pop", "population-gu-fix.json",
                 "--addrs", addr,
                 "--out", f"gu-fix-one-{addr}.json"],
                capture_output=True, text=True, timeout=360)
            one = json.loads(
                (CW / f"gu-fix-one-{addr}.json").read_text())
            entry = one[addr]
            if r.returncode != 0 and entry["verdict"] == "ERROR":
                entry["stderr_tail"] = (r.stderr or "")[-300:]
        except subprocess.TimeoutExpired:
            entry = {"address": addr, "size": rec["size"],
                     "census_row": True, "origin": rec["origin"],
                     "verdict": "TIMEOUT",
                     "error": "gu_fix_run 360 s wall clock"}
        entry["secs"] = round(time.time() - t0, 1)
        out[addr] = entry
        outp.write_text(json.dumps(out, indent=1))
        print(addr, entry["verdict"], entry["secs"], flush=True)
    print("fix set done:", len(out))


if __name__ == "__main__":
    main()
