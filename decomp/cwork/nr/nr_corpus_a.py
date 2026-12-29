#!/usr/bin/env python3
"""nr_corpus_a — Task NR: fn_diff_test's corpus-(a) C leg
(the chain's formed + steered adjudication, gi_formed.
adjudicate_sized, exactly as fn_diff_test.corpus_a runs
it) for the faithful and the fixed C source of each
record. The per-case status lists are diffed: any case
whose status flips is one where the fixed candidate's
behaviour against stock changed under the formed corpus's
own presented state.
"""
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(DECOMP / "cwork" / "tools"))
sys.path.insert(0, str(DECOMP / "tools"))

import fn_diff_test as fdt  # noqa: E402

UNITS = {
    0x081FA540: ("cwork/nr/faithful_081fa540.c",
                 "src/app/081f/app_fn_081fa540.c", 110),
    0x081FAB14: ("cwork/nr/faithful_081fab14.c",
                 "src/app/081f/rhos_event_handler__081fab14.c",
                 672),
}


def leg(addr, src, size):
    res = fdt.adjudicate(addr, size, src, "gcc13@-Os")
    cases = {c["case"]: c["status"] for c in res["cases"]}
    return res, cases


def main():
    out = {}
    for addr, (faithful, fixed, size) in UNITS.items():
        rf, cf = leg(addr, faithful, size)
        rx, cx = leg(addr, fixed, size)
        flips = {k: (cf.get(k), cx.get(k)) for k in
                 sorted(set(cf) | set(cx))
                 if cf.get(k) != cx.get(k)}
        from collections import Counter
        out[f"0x{addr:08x}"] = {
            "faithful_verdict": rf.get("verdict"),
            "faithful_cases": len(cf),
            "faithful_statuses": dict(Counter(cf.values())),
            "fixed_verdict": rx.get("verdict"),
            "fixed_cases": len(cx),
            "fixed_statuses": dict(Counter(cx.values())),
            "flips": flips,
        }
        print(f"0x{addr:08x}: faithful={rf.get('verdict')} "
              f"({len(cf)} cases) fixed={rx.get('verdict')} "
              f"({len(cx)} cases) flips={flips}", flush=True)
    (HERE / "nr-corpus-a-results.json").write_text(
        json.dumps(out, indent=1))


if __name__ == "__main__":
    main()
