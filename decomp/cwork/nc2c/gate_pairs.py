#!/usr/bin/env python3
"""NC2C gate helper: split a chunk selection into pair
sub-selections, gate each with ir_run.py in THIS
(foreground) process tree, then merge the sub-tables
into the chunk table.

Why: on this host, file writes from exec calls that get
backgrounded are not reliably visible afterwards (two
completed background ir_run runs of chunk b1b left no
table on disk; their stdout verdicts were identical).
Foreground pair runs stay under the exec yield cap and
their writes persist.

Usage: gate_pairs.py <sel.json> <table.json>
Writes <table>.part<i>.json next to the table and the
merged table at <table.json>. Refuses to overwrite an
existing merged table.
"""
import json
import os
import subprocess
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
REPO = HERE.parent.parent.parent
PY = Path.home() / "workspace/airreps/decomp-tools" / \
    "venv" / "bin" / "python3"
IR_RUN = REPO / "decomp/cwork/tools/ir_run.py"


def main():
    sel_path = Path(sys.argv[1])
    out_path = Path(sys.argv[2])
    assert not out_path.exists(), f"{out_path} already exists"
    sel = json.loads(sel_path.read_text())
    pairs = [sel[i:i + 2] for i in range(0, len(sel), 2)]
    rows = []
    wall = 0.0
    for i, pair in enumerate(pairs):
        part_sel = out_path.with_suffix(f".sel{i}.json")
        part_tab = out_path.with_suffix(f".part{i}.json")
        part_sel.write_text(json.dumps(pair, indent=1) + "\n")
        t0 = time.time()
        p = subprocess.run(
            [str(PY), str(IR_RUN), str(part_sel), str(part_tab)],
            capture_output=True, text=True, cwd=REPO, env={**os.environ, "AE2RUN_BIN": str(REPO / "decomp/tools/ae2run/target-v2/release/ae2run"), "AE2RUN_HOST_OFF": "1"})
        wall += time.time() - t0
        sys.stdout.write(p.stdout)
        if p.returncode != 0 or not part_tab.exists():
            print(f"PAIR {i} FAILED rc={p.returncode}\n{p.stderr[-2000:]}")
            sys.exit(1)
        rows += json.loads(part_tab.read_text())["rows"]
    table = {"tool": "ir_run (via gate_pairs)", "rows": rows,
             "wall_secs": round(wall, 1)}
    out_path.write_text(json.dumps(table, indent=1) + "\n")
    keeps = sum(1 for r in rows if r["decision"] == "keep")
    print(f"merged: {keeps} keeps of {len(rows)} rows -> {out_path}")


if __name__ == "__main__":
    main()
