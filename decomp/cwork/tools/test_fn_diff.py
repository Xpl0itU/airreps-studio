#!/usr/bin/env python3
"""test_fn_diff — Task LZ regression tests for
fn_diff_test.py, in the JR style: a seeded known-divergent
fixture must be caught, a known-good fixture must pass.

Fixtures are real: record 0x0834615c (stage_frame_copy),
whose C counterpart is recovered from git history by the
tool itself, and whose standing Rust port is in the tree.
The seeded divergence is a copy of that port whose
early-return branch returns entry_value + 1: on the
corpus-(b) cases with the count argument above the 0x14
threshold the stock function and the C candidate return
the entry value untouched while the mutated port returns
it incremented — a difference in the exit register, the
pair model's unmediated observable. (A threshold-shift
mutation was tried first and is NOT observable in the
pair model: its only effect is on the frame the abstracted
callee consumes. RESULTS-LZ records that boundary.)

Run with the decomp-tools venv python:
  python3 test_fn_diff.py
"""
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))

import fn_diff_test as T  # noqa: E402

ADDR = 0x0834615C
FIXTURE = T.DECOMP / "cwork" / "lz" / "fixture"
FAILURES = []


def check(name, cond, detail=""):
    print(f"{'PASS' if cond else 'FAIL'} {name} {detail}")
    if not cond:
        FAILURES.append(name)


def mutated_port():
    FIXTURE.mkdir(parents=True, exist_ok=True)
    src = (T.DECOMP / "src" / "rust" /
           "stage_frame_copy__0834615c.rs").read_text()
    assert "return entry_value;" in src
    mut = FIXTURE / "stage_frame_copy_mut.rs"
    mut.write_text(src.replace(
        "return entry_value;",
        "return entry_value.wrapping_add(1);"))
    return "cwork/lz/fixture/stage_frame_copy_mut.rs"


def main():
    reg = T.registry()
    led = T.ledger()

    # T1: the known-good record is IDENTICAL on corpus (b)
    # (its gate corpus is T3's concern; (b) is the fast leg).
    r = T.test_record(ADDR, reg, led, None, {"b"}, 160)
    check("T1 known-good IDENTICAL on corpus (b)",
          r["verdict"] == "IDENTICAL",
          f"got {r['verdict']} {r.get('corpora')}")
    check("T1 corpus (b) comparable > 0",
          r["corpora"]["b"]["comparable"] > 0,
          f"{r['corpora']['b']}")

    # T2: the seeded-divergent port is caught, with the
    # count-at-threshold case among the divergent cases.
    mut_rel = mutated_port()
    reg2 = dict(reg)
    reg2[f"0x{ADDR:08x}"] = {
        "source": mut_rel,
        "symbol": "stage_frame_copy__0834615c"}
    r2 = T.test_record(ADDR, reg2, led, None, {"b"}, 160)
    check("T2 seeded divergence caught",
          r2["verdict"] == "DIVERGENT",
          f"got {r2['verdict']}")
    names = [d.get("case", "") for d in
             r2.get("divergent_cases", [])]
    check("T2 divergent cases named",
          any("arg" in n for n in names),
          f"{names[:4]}")

    # T3: the gate corpus reproduces the standing on both
    # legs (corpus (a) comparable, no divergence).
    r3 = T.test_record(ADDR, reg, led, None, {"a"}, 160)
    check("T3 corpus (a) IDENTICAL",
          r3["verdict"] == "IDENTICAL",
          f"got {r3['verdict']} {r3.get('corpora')}")
    check("T3 corpus (a) comparable == 35",
          r3["corpora"]["a"]["comparable"] == 35,
          f"{r3['corpora']['a']}")

    # T4: corpus (c) bookkeeping is explicit, never silent.
    cases, why = T.trace_cases(ADDR, None)
    check("T4 no-harvest reason", cases == [] and
          "no harvest" in why, f"{why}")
    cases, why = T.trace_cases(
        ADDR, {"snapshots": {"0x0834615c": []}})
    check("T4 never-entered reason", cases == [] and
          "never enters" in why, f"{why}")
    cases, why = T.trace_cases(ADDR, {"snapshots": {}})
    check("T4 absent reason", cases == [] and
          "absent" in why, f"{why}")

    print("FAILURES:", FAILURES if FAILURES else "none")
    return 1 if FAILURES else 0


if __name__ == "__main__":
    sys.exit(main())
