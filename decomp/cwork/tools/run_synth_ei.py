#!/usr/bin/env python3
"""run_synth_ei — Task EI driver for steering_synth.

Runs the Task ED synthesiser over one record's uncovered
list (from an adjudication JSON entry), with the ED
validation budget (260 confirming runs per record), and
writes the runner-ready output to cwork/synth-ei/<addr>.json.
Prints a one-line JSON summary: per-target status and the
synthesis-reached block set (hit union of emitted cases,
intersected with the uncovered list — measured on the
ORIGINAL by the synthesiser's confirming runs).

Usage: run_synth_ei.py <addr> <adjudication.json>
       run_synth_ei.py <addr> --uncovered 0x..,0x..
"""
import importlib.util
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))


def _load(name, fn):
    spec = importlib.util.spec_from_file_location(name, HERE / fn)
    m = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(m)
    return m


ss = _load("steering_synth", "steering_synth.py")
vdz = _load("verify_dz", "verify_dz.py")

BUDGET = 260
OUTDIR = DECOMP / "cwork" / "synth-ei"


def main():
    addr_s = sys.argv[1].lower()
    if sys.argv[2] == "--uncovered":
        uncovered = [int(x, 16) for x in sys.argv[3].split(",")
                     if x]
    else:
        data = json.loads(Path(sys.argv[2]).read_text())
        uncovered = [int(x, 16)
                     for x in data[addr_s]["uncovered"]]
    synth = ss.Synthesizer(int(addr_s, 16), vdz.span_of(addr_s),
                           lo=vdz.LO.get(addr_s))
    out = synth.synthesize(uncovered, run_budget=BUDGET)
    OUTDIR.mkdir(exist_ok=True)
    (OUTDIR / f"{addr_s}.json").write_text(
        json.dumps(out, indent=1) + "\n")
    hit = set()
    for c in out["cases"]:
        hit |= {int(x, 16) for x in c["hit_blocks"]}
    reached = sorted(hit & set(uncovered))
    solved = [t for t, v in out["targets"].items()
              if v["status"] == "solved"]
    print(json.dumps({
        "address": addr_s, "targets": len(uncovered),
        "solved_targets": solved,
        "synth_reached": [f"0x{b:08x}" for b in reached],
        "confirming_runs": out["confirming_runs"],
        "cases": len(out["cases"])}))


if __name__ == "__main__":
    main()
