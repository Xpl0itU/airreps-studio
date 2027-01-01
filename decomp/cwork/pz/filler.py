#!/usr/bin/env python3
"""PZ LOW filler: run session40 in-process (daemon fills, forced high
via caller env), then sleep HOLD_S keeping the daemon resident."""
import os, runpy, sys, time
from pathlib import Path
WT = Path(__file__).resolve().parents[3]
outdir = Path(os.environ["PZ_FILLER_OUT"]); outdir.mkdir(parents=True, exist_ok=True)
sys.argv = ["capture.py", "--list", str(WT / "decomp/cwork/py/p0w2/growth-list.txt"),
            "--corpora", "a", "--p0w2-out", str(outdir)]
runpy.run_path(str(WT / "decomp/cwork/py/p0w2/capture.py"), run_name="__main__")
print("FILLER_HOLDING", flush=True)
time.sleep(float(os.environ.get("PZ_HOLD_S", "90")))
print("FILLER_DONE", flush=True)
