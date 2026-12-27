#!/usr/bin/env python3
"""hy_assemble — Task HY payload + staging.

Builds adjudication-hy.json from hy-raw.json:

- 0x081ca76c: PROMOTE C-semantic (cross-row fold,
  Route A; 46 comparable, 0 failures, blocks 13/13).
  Source staged per the FG2 layout with an HY proof
  header. size_correction 348 -> 464 (Task HT's unit
  span, already the adjudicated span of record since
  HT/HW/HX via the population prior; the ledger
  census span is 348).

Asserts the raw verdict figures before writing
anything; a mismatch aborts the assembly.
"""
import json
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CW = DECOMP / "cwork"
A = "0x081ca76c"

HA_CONFIG = {
    "frame_relativize": True,
    "entry_apsr": 0,
    "joint_steering": True,
    "fw_build_fixes": True,
    "gi_ext": True,
    "joint_max_depth": 12,
    "joint_budget": 48,
    "m1": False,
    "ha_ext": True,
    "ha_production": "ha_produce table (as wired)",
    "ht_chain": "gen_band fold (declared per record, "
    "default-off) + ft_formed.DIRECTED_REGS directed "
    "entry-register cases (declared per record, "
    "default-empty)",
    "hw_chain": "pair-runner entry-offset original span: "
    "ft_formed.UNIT_LO_RECORDS declares 0x081ca76c -> "
    "0x081ca5f6 (Task HY; Task HW declared 0x081ca6b4); "
    "the daemon pair job forwards lo to the original "
    "side only",
    "hx_chain": "ft_formed.DIRECTED_REGS declares 11 "
    "directed entry-register cases for 0x081ca76c "
    "(Task HX derivations, RESULTS-HX §1); appended to "
    "the ladder by both adjudicate entry points, "
    "counted like any other comparable case",
    "hy_chain": "cross-row fold (Route A): gen_band "
    "descent floor for the candidate unit lowered to "
    "the sibling row 0x081ca518's pack-tail head "
    "0x081ca5f6 (tools/hy_gen.py; Task HT fold gates "
    "A-F re-checked on the widened unit); the tail "
    "blocks render as internal blocks of this unit. "
    "No daemon change, no completion-model change",
    "runner": "ae2run daemon (wired chain, GS/GV; HW's "
    "rebuilt + GV-admitted binary, unchanged for HY); "
    "no Python adjudication (maintainer directive "
    "2026-12-25)",
}

MECHANISM = (
    "Task HY: the record is the soft-float double "
    "divide of the compiler FP cluster; its proof "
    "spans four tasks. Task HT folded its special-case "
    "helper 0x081ca8da (own census row) into the unit "
    "[0x081ca6b4, 0x081ca93c) — the helper's contract "
    "is not AAPCS (adjusted exponents returned in "
    "callee-saved r4/r5, exits through the caller's "
    "frame) — but the pair runner's entry-anchored "
    "original blob refused the fold at the chain "
    "level. Task HW built the entry-offset original "
    "span (ft_formed.UNIT_LO_RECORDS, floor "
    "0x081ca6b4), clearing the artefact FAIL; the "
    "record stood coverage-partial (35 comparable, "
    "10/13). Task HX closed two of the three uncovered "
    "arms with derived DIRECTED_REGS cases (43 "
    "comparable, 12/13); the last block, 0x081ca8c8 "
    "(the gradual-underflow arm), exits only by the "
    "branch at 0x081ca8d2 into the shared pack tail at "
    "0x081ca5f6 — inside the sibling row 0x081ca518's "
    "span, below the unit floor — where the runner's "
    "out-of-span completion resumed at PC := LR with "
    "LR clobbered to 0, so the three underflow cases "
    "fault-skipped (trace-convicted, RESULTS-HX §1). "
    "Task HY takes Route A, the cross-row fold: the "
    "candidate's descent floor and the original's "
    "span floor both drop to the tail head 0x081ca5f6 "
    "(tools/hy_gen.py; HT fold gates A-F re-checked, "
    "sp-delta fixed point over the widened unit), so "
    "both sides execute the tail's real blocks. The "
    "tail is compiler-shared code: both entries push "
    "{r4,r5,r6,lr} and the tail's pop {r4,r5,r6,pc} "
    "exits return through the live entry's stacked "
    "LR; the tail contains no call instruction and "
    "the declared-callees guard over the widened span "
    "is empty. The three HX underflow cases "
    "(hx-uf-min / hx-uf-edge / hx-uf-deep) become "
    "comparable and pass, and the division loop's own "
    "bhi pack arm (0x081ca894) takes the same internal "
    "path. The sibling row 0x081ca518's standing is "
    "untouched (Task GY rule: a unit proof converts "
    "only the row it adjudicates; the sibling stands "
    "on its own Task HT proof).")

HEADER = """/*
 * app_fn_081CA76C -- S865 stock function at 0x081CA76C.
 *
 * C conversion (Task HY, 2026-12-27) -- promoted to
 * C-semantic under the no-assembly rule. Acceptance is
 * behavioural equivalence on the emulator differential
 * runner, NOT byte identity.
 * Proof (ae2_probe VMA runner via the wired ae2run
 * daemon, formed-input cases, fresh Task HY run,
 * 2026-12-27): 46 formed cases completed on
 * the original and compared identical on the candidate
 * (r0, r4-r11, SP, non-stack memory); cases where the
 * original faulted or did not return were discarded as
 * malformed, never counted. Block coverage
 * 13/13 (full; caller-region blocks of the
 * unit extent — the folded helper's blocks and the
 * cross-row pack tail's blocks are inside the same
 * proof as internal blocks).
 * Mechanism: {mechanism}
 * Candidate generated locally by tools/gen_band.py
 * (sim backend, fold of the internal helper and the
 * cross-row pack tail rendered as internal blocks);
 * source of record for the proof is
 * cwork/hy-gen/sim/fn_081ca76c__081ca76c.c.
 */
"""


def main():
    raw = json.loads((CW / "hy-raw.json").read_text())[A]
    assert raw["verdict"] == "C-semantic", raw["verdict"]
    assert raw["comparable"] == 46, raw["comparable"]
    assert raw["fail_detail"] is None, raw["fail_detail"]
    assert raw["blocks_covered"] == 13 and \
        raw["blocks_total"] == 13, raw["blocks_covered"]
    assert raw["blocks_uncovered"] == []
    uf = {c["case"]: c["status"] for c in raw["cases"]
          if c["case"].startswith("hx-uf")}
    assert uf == {"hx-uf-min": "pass",
                  "hx-uf-edge": "pass",
                  "hx-uf-deep": "pass"}, uf

    # stage the source: HY header + generated body
    gen = (CW / "hy-gen" / "sim" /
           "fn_081ca76c__081ca76c.c").read_text()
    body = gen[gen.index("*/") + 2:].lstrip("\n")
    staged = DECOMP / "src" / "app" / "081c" / \
        "app_fn_081ca76c.c"
    staged.write_text(
        HEADER.format(mechanism=MECHANISM) + body)
    print("staged:", staged)

    entry = {
        "task": "HY",
        "census_row": True,
        "probe_source":
            "cwork/hy-gen/sim/fn_081ca76c__081ca76c.c",
        "probe_semantic_build": "gcc13@-Os",
        "formed": {
            "comparable": raw["comparable"],
            "blocks_total": raw["blocks_total"],
            "blocks_covered": raw["blocks_covered"],
            "blocks_uncovered": raw["blocks_uncovered"],
            "steering_tries": raw["steering_tries"],
            "joint_tries": raw["joint_tries"],
            "joint_diag": raw["joint_diag"],
            "ha_config": HA_CONFIG,
            "ha_formed_via": "gi_formed.adjudicate_sized",
        },
        "ha_paths": raw.get("ha_paths", {}),
        "size_correction": {
            "census_span": 348,
            "adjudicated_span": 464},
        "source": "src/app/081c/app_fn_081ca76c.c",
        "ha_mechanism": MECHANISM,
        "verdict": (
            "PROMOTE C-semantic: confirmed C-semantic "
            "(formed chain, Task HY) — 46 comparable, "
            "0 failures, blocks 13/13 (full). Cross-row "
            "fold (Route A) of the sibling row "
            "0x081ca518's pack tail: candidate descent "
            "floor and original span floor both at the "
            "tail head 0x081ca5f6; the three Task HX "
            "underflow cases (hx-uf-min / hx-uf-edge / "
            "hx-uf-deep) become comparable and pass, "
            "closing the last block 0x081ca8c8. "
            "Comparable rises 43 -> 46 over the Task "
            "HX standing; the sibling row's standing "
            "is untouched. Size correction: census "
            "span 348 -> adjudicated 464 (Task HT's "
            "unit span, the span of record since HT)."),
    }
    (CW / "adjudication-hy.json").write_text(
        json.dumps({A: entry}, indent=1))
    print("payload: adjudication-hy.json (1 PROMOTE)")


if __name__ == "__main__":
    main()
