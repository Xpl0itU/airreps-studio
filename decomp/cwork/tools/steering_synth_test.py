#!/usr/bin/env python3
"""steering_synth_test — unit checks for steering_synth.py's
pure translation layer (no Unicorn runs): Plan -> call_model
translation (by-target, by-key occurrence lists, default
fan-out, inexpressible identity occurrences) and the
JSON -> runner-case roundtrip (load_cases). The behavioural
validation on real records lives in
steering_synth_validate.py.

Run with the decomp-tools venv python, cwd = decomp/.
Exit status 0 = all checks passed.
"""
import importlib.util
import json
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(HERE.parent.parent / "tools"))
sys.path.insert(0, str(HERE.parent.parent))

spec = importlib.util.spec_from_file_location(
    "steering_synth", HERE / "steering_synth.py")
ss = importlib.util.module_from_spec(spec)
spec.loader.exec_module(ss)

Plan = ss.sr.Plan
FAIL = []


def check(name, cond, detail=""):
    print(("PASS " if cond else "FAIL ") + name +
          (f" — {detail}" if detail and not cond else ""))
    if not cond:
        FAIL.append(name)


class FakeFn:
    ext_calls = {0x1000, 0x2000}


# by_target only
cm, inex = ss.plan_to_call_model(
    Plan(by_target={0x1000: 7}), FakeFn)
check("by_target", cm == {0x1000: [7]} and not inex, repr(cm))

# by_key occurrence list with by_target fill
cm, inex = ss.plan_to_call_model(
    Plan(by_target={0x1000: 7}, by_key={(0x1000, 1): 9}), FakeFn)
check("by_key fill", cm == {0x1000: [7, 9]} and not inex,
      repr(cm))

# by_key with no fallback -> inexpressible (identity needed)
cm, inex = ss.plan_to_call_model(
    Plan(by_key={(0x1000, 1): 9}), FakeFn)
check("by_key inexpressible", inex == [0x1000] and
      0x1000 not in cm, repr((cm, inex)))

# default fan-out over ext_calls
cm, inex = ss.plan_to_call_model(Plan(default=3), FakeFn)
check("default fan-out",
      cm == {0x1000: [3], 0x2000: [3]} and not inex, repr(cm))

# JSON roundtrip through load_cases
case = {"regs": [1, 2, 3], "scratch_in": "zeros", "case": 91001,
        "zero_ram": False,
        "pokes": {"0x14200000": "2a00"},
        "call_model": {"0x00001000": [7, 9]},
        "target_block": "0x08000000", "condition_chain": [],
        "assignments": [], "hit_blocks": []}
doc = {"address": "0x08000000", "span": 16, "lo": None,
       "targets": {}, "cases": [case], "confirming_runs": 1}
with tempfile.NamedTemporaryFile("w", suffix=".json",
                                 delete=False) as f:
    f.write(json.dumps(doc))
    path = f.name
loaded = ss.load_cases(path)
check("roundtrip regs", loaded[0]["regs"] == [1, 2, 3])
check("roundtrip pokes",
      loaded[0]["pokes"] == {0x14200000: b"\x2a\x00"},
      repr(loaded[0]["pokes"]))
check("roundtrip call_model",
      loaded[0]["call_model"] == {0x1000: [7, 9]},
      repr(loaded[0]["call_model"]))
check("roundtrip scratch",
      loaded[0]["scratch_in"] == b"\x00" * 0x10000)

print(f"{'ALL PASS' if not FAIL else 'FAILURES: ' + str(FAIL)}")
sys.exit(1 if FAIL else 0)
