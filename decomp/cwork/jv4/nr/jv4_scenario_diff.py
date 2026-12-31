#!/usr/bin/env python3
"""jv4_scenario_diff — Task JV4 Phase 2: NR scenario
differential against the BUILT SEGMENT bytes.

Same directed corpus, pokes, call_model steering and case
ids as Task NR's nr_scenario_diff.py (imported, unmodified
generators), same execution engine (ft_formed.run_case,
ae2run daemon pair jobs). The legs differ from NR's only in
what the candidate is:

  control: Phase-1 segment slice (stock form of the unit,
           full span incl. literal pool) vs itself — must
           PASS on every comparable case;
  test:    Phase-1 segment slice vs the JV4 flag-off
           segment slice (the cluster .S byte-form fix) —
           must PASS outside the partner-absent
           finalisation class and FAIL inside it, with
           NR's tallies: refresh 192 cases, in-class 5/5
           diverged, out-of-class 187/187 identical;
           handler 212 cases, in-class 20/20 diverged,
           out-of-class 192/192 identical.

Full-span blobs (136 / 756 B) are placed so each unit's own
literal pool is part of the executed blob. Structure
derivation (ft.derive / base_regs) is NR's, at census
extents (110 / 672) against the stock image.

Run with the decomp-tools venv python; AE2RUN_BIN pinned
to the same daemon build NR recorded (x86-64-v2,
sha256 39cea41c0322d72d8ad39e87ef3385e0c541c2f8d8a5b9d20
750c8e4f30ac590), AE2RUN_HOST_OFF=1.
Segments: argv[1] = Phase-1 (stock-form) segment.bin,
argv[2] = JV4 flag-off segment.bin.
"""
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parents[2]
sys.path.insert(0, str(HERE))

import nr_scenario_diff as nsd  # noqa: E402

ft = nsd.ft
SEG_BASE = 0x81CA000
UNITS = {
    0x081FA540: {"span": 136, "extent": 110,
                 "cases": nsd.refresh_cases},
    0x081FAB14: {"span": 756, "extent": 672,
                 "cases": nsd.handler_cases},
}


def main():
    stock_seg = Path(sys.argv[1]).read_bytes()
    cand_seg = Path(sys.argv[2]).read_bytes()
    img = ft.IMAGE.read_bytes()
    out = {}
    cid = [nsd.CASE0]
    for addr, u in UNITS.items():
        orig = stock_seg[addr - SEG_BASE: addr - SEG_BASE
                         + u["span"]]
        cand = cand_seg[addr - SEG_BASE: addr - SEG_BASE
                        + u["span"]]
        struct = ft.derive(addr, u["extent"], img)
        regs0 = ft.base_regs(struct)
        rows = []
        for name, regs, pokes, cm, div in u["cases"](regs0):
            cid[0] += 1
            sc, dc = nsd.run_pair(orig, orig, addr, regs,
                                  pokes, cm, cid[0])
            st, dt = nsd.run_pair(orig, cand, addr, regs,
                                  pokes, cm, cid[0])
            rows.append({"case": name, "class": div,
                         "control": sc, "control_detail": dc,
                         "test": st, "test_detail": dt})
        comp = [r for r in rows if r["control"] in ("pass",
                                                    "fail")]
        in_class = [r for r in rows if r["class"]]
        out_class = [r for r in rows if not r["class"]]
        summary = {
            "cases": len(rows),
            "control_comparable": len(comp),
            "control_fail":
                sum(1 for r in rows if r["control"] == "fail"),
            "control_other":
                sum(1 for r in rows
                    if r["control"] not in ("pass", "fail")),
            "in_class": len(in_class),
            "in_class_diverged":
                sum(1 for r in in_class if r["test"] == "fail"),
            "in_class_other":
                sum(1 for r in in_class if r["test"] != "fail"),
            "out_class": len(out_class),
            "out_class_identical":
                sum(1 for r in out_class if r["test"] == "pass"),
            "out_class_other":
                sum(1 for r in out_class if r["test"] != "pass"),
        }
        out[f"0x{addr:08x}"] = {"summary": summary,
                                "rows": rows}
        print(f"0x{addr:08x}: {summary}", flush=True)
    (HERE / "jv4-scenario-results.json").write_text(
        json.dumps(out, indent=1))
    print("wrote jv4-scenario-results.json")


if __name__ == "__main__":
    main()
