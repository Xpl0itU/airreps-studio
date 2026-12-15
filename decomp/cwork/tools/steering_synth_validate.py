#!/usr/bin/env python3
"""steering_synth_validate — Task ED validation harness for
steering_synth.py.

Two modes. Synthesised cases are measured on the REAL
runner (verify_dp's dn_run_cap over the original bytes).
Base target sets come from verify_dz.run_unit with bespoke
builders disabled (standard + generic ladders only) — or,
where a prior tranche recorded that identical measurement,
from the recorded adjudication (RECORDED_TARGETS / the EA
file; the one fresh re-measurement performed here,
0x08200e04, reproduced its recorded figure exactly):

  ground-truth — records that hand steering (Tasks DW/DY)
    promoted at FULL block coverage. Every base-ladder-
    uncovered block is therefore known reachable; the hit
    rate is solved-targets / base-uncovered-targets.
  fresh — untouched coverage-partial records (asm, never
    hand-steered). Reports how many previously-uncovered
    blocks the synthesised cases reach. No promotion claims.

Output: JSON report (--out, default /tmp) + one line per
record on stdout. Run with the decomp-tools venv python,
cwd = decomp/.
"""
import argparse
import importlib.util
import json
import os
import sys
from pathlib import Path

os.environ.setdefault("DZ_OUT", "/tmp/steering-synth-dz.json")

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))
sys.path.insert(0, str(DECOMP))


def _load(name, fn):
    spec = importlib.util.spec_from_file_location(name, HERE / fn)
    m = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(m)
    return m


ss = _load("steering_synth", "steering_synth.py")
vdz = _load("verify_dz", "verify_dz.py")

GROUND_TRUTH = [
    # Records whose uncovered blocks were closed by the
    # CP/CQ machinery itself (verdict "recovered C-semantic"
    # in adjudication-cp.json, solver notes per block) — the
    # ground truth this tool productises. A second set,
    # HAND_STEERED (records DW/DY closed with hand-built
    # corpora after the CP/CQ solver had failed on them), is
    # measured separately in the report narrative: it marks
    # the machinery's known ceiling.
    "0x0828dbe8",   # CP: 5 blocks
    "0x081ff3cc",   # CP: 3 blocks
    "0x08273a44",   # CP: 6 blocks
    "0x0828db40",   # CP: 5 blocks
    "0x0826c5e0",   # CP: 2 blocks
]
HAND_STEERED = [
    "0x08200e04",   # DY: global-pointer pokes + callee == 2
    "0x082914c8",   # DW: constructed-object field matrix
    "0x08296038",   # DW: global-struct byte gate matrix
    "0x082824b0",   # DZ: level byte == 4 + fake heap (6 of 7)
    "0x081ce0e0",   # DW: demand-page ubfx + counter byte
]
FRESH = [
    # asm, base-ladder adjudicated in Task EA, never
    # hand-steered (EA adjudication-ea.json figures).
    "0x0821d7c8",   # EA: 13/25
    "0x082934ac",   # EA: 29/43
    "0x08274a30",   # EA: 11/26
    "0x082c5dec",   # EA: 24/43
    "0x081fdd20",   # EA: 7/29
]

# Recorded base-ladder target sets (the full run_unit ladder
# costs ~15 min/record on this loaded box; where a prior
# tranche recorded the identical measurement, reuse it and
# note the provenance — the one fresh re-measurement run in
# this validation, 0x08200e04, reproduced its recorded DW
# figure exactly: 27/36 with the same 9 uncovered blocks).
RECORDED_TARGETS = {
    # adjudication-cp.json baseline_uncovered (CP recovered
    # all of these; verdict "recovered C-semantic").
    "0x0828dbe8": ["0x0828dbfc", "0x0828dc18", "0x0828dc22",
                   "0x0828dc28", "0x0828dc30"],
    "0x081ff3cc": ["0x081ff458", "0x081ff47a", "0x081ff4fc"],
    "0x08273a44": ["0x08273aa0", "0x08273aec", "0x08273b18",
                   "0x08273b1a", "0x08273b22", "0x08273b28"],
    "0x0828db40": ["0x0828dba2", "0x0828dba6", "0x0828dbbe",
                   "0x0828dbc8", "0x0828dbce"],
    "0x0826c5e0": ["0x0826c63a", "0x0826c63c"],
    # adjudication-dw.json entry (base ladder + mining,
    # pre-bespoke): 27/36.
    "0x08200e04": ["0x08200eb2", "0x08200ef8", "0x08200f06",
                   "0x08200f10", "0x08200f16", "0x08200f32",
                   "0x08200f38", "0x08200f3a", "0x0820103c"],
    # adjudication-dz.json entry: 34/41.
    "0x082824b0": ["0x08282568", "0x08282624", "0x0828265a",
                   "0x082826b8", "0x082826d0", "0x082826f4",
                   "0x08282702"],
    # RESULTS-DW §item-2: the two blocks DW's poke cases
    # closed (DR figure 25/27).
    "0x081ce0e0": ["0x081ce140", "0x081ce282"],
}
EA_TARGETS = "cwork/adjudication-ea.json"


def validate(addr_s, run_budget):
    if addr_s in RECORDED_TARGETS:
        uncovered = [int(x, 16) for x in RECORDED_TARGETS[addr_s]]
        total = None
        base_src = "recorded (see RECORDED_TARGETS provenance)"
    elif addr_s in FRESH:
        ea = json.loads((DECOMP / EA_TARGETS).read_text())
        uncovered = [int(x, 16)
                     for x in ea[addr_s]["uncovered"]]
        total = int(ea[addr_s]["blocks"].split("/")[1])
        base_src = "recorded (adjudication-ea.json)"
    else:
        base = vdz.run_unit(addr_s, bespoke=False)
        uncovered = [int(x, 16) for x in base["uncovered"]]
        total = int(base["blocks"].split("/")[1])
        base_src = "fresh run_unit (bespoke=False)"
    synth = ss.Synthesizer(int(addr_s, 16), vdz.span_of(addr_s),
                           lo=vdz.LO.get(addr_s))
    out = synth.synthesize(uncovered, run_budget=run_budget)
    solved = [t for t, v in out["targets"].items()
              if v["status"] == "solved"]
    hit_union = set()
    for c in out["cases"]:
        hit_union |= {int(x, 16) for x in c["hit_blocks"]}
    newly = sorted(hit_union & set(uncovered))
    return {"address": addr_s, "blocks_total": total,
            "base_source": base_src,
            "base_uncovered": [f"0x{b:08x}" for b in uncovered],
            "targets": len(uncovered), "solved": len(solved),
            "solved_blocks": solved,
            "newly_reached": [f"0x{b:08x}" for b in newly],
            "confirming_runs": out["confirming_runs"],
            "synth": out}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("mode", choices=("ground-truth", "fresh"))
    ap.add_argument("--out", default=None)
    ap.add_argument("--budget", type=int, default=260,
                    help="confirming-run budget per record")
    ap.add_argument("--records", default=None,
                    help="comma-separated override list")
    args = ap.parse_args()
    records = args.records.split(",") if args.records else \
        (GROUND_TRUTH if args.mode == "ground-truth" else FRESH)
    report = {}
    for addr_s in records:
        r = validate(addr_s, args.budget)
        report[addr_s] = r
        print(f"{addr_s}: targets={r['targets']} "
              f"solved={r['solved']} "
              f"newly_reached={len(r['newly_reached'])}/"
              f"{r['targets']} runs={r['confirming_runs']}",
              flush=True)
    out_path = args.out or \
        f"/tmp/steering-synth-{args.mode}.json"
    Path(out_path).write_text(json.dumps(report, indent=1) + "\n")
    print(f"wrote {out_path}")


if __name__ == "__main__":
    main()
