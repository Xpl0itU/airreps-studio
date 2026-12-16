#!/usr/bin/env python3
"""Task EG item 3 adjudication: the EC section-5 queue
remainder (smallest-first coverage-partial records).
Synthesis-first, exactly as verify_eg.py: the bespoke
builder for each record is the steering-synthesis case
set from cwork/synth-eg/<addr>.json (produced by
run_synth_eg.py from the record's base-ladder uncovered
list) plus any hand cases registered in HAND below.
Writes cwork/adjudication-eg.json (shared with
verify_eg.py; entries keyed by address).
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


veg = _load("verify_eg", "verify_eg.py")
vdz = veg.vdz
synth = _load("steering_synth", "steering_synth.py")

OUT = DECOMP / "cwork" / "adjudication-eg.json"
vdz.OUT = OUT

ITEM3 = ["0x08278ce0", "0x083453c0", "0x08306904",
         "0x0829efb8", "0x0827590c", "0x081f1460",
         "0x0827ad60", "0x082d3ab0", "0x082208f4",
         "0x081ffbf0"]
HAND = {}


def _make_builder(addr_s):
    def build():
        cases = []
        f = DECOMP / "cwork" / "synth-eg" / f"{addr_s}.json"
        if f.exists():
            cases.extend(synth.load_cases(f))
        cases.extend(HAND.get(addr_s, []))
        return cases
    return build


for _a in ITEM3:
    vdz.BUILDERS[_a] = _make_builder(_a)

# Task EG: 0x081f1460's generic corpus exposed the
# Task DY frame-pointer class on its first
# adjudication: generic case 1 returns a stack
# pointer differing by the constant frame delta
# 0x428 (orig 0x20007fd3, cand 0x20007bab); the
# record is adjudicated under the declared
# frame-pointer relativization rule.
vdz.RELATIVIZE.add("0x081f1460")

if __name__ == "__main__":
    if sys.argv[1] == "run":
        vdz.run_unit(sys.argv[2],
                     bespoke="--no-bespoke" not in sys.argv)
