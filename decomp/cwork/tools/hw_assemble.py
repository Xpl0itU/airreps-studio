#!/usr/bin/env python3
"""hw_assemble — Task HW payload assembly.

One payload entry: 0x081ca76c, re-adjudicated under
the pair runner's entry-offset original span (the
Task HT fold, previously refused at the chain level).
Figures are taken from hw-a76c-raw.json verbatim;
the A/B and regression evidence lives in RESULTS-HW
(hw-a76c-off-raw.json, hw-controls-raw.json).
"""
import json
from pathlib import Path

HERE = Path(__file__).resolve().parent
CW = HERE.parent

raw = json.loads((CW / "hw-a76c-raw.json").read_text())
r = raw["0x081ca76c"]
assert r["verdict"] == "coverage-partial", r["verdict"]
assert r["fail_detail"] is None

entry = {
    "task": "HW",
    "census_row": True,
    "probe_source": r["probe_source"],
    "probe_semantic_build": r["probe_semantic_build"],
    "formed": {
        "comparable": r["comparable"],
        "blocks_total": r["blocks_total"],
        "blocks_covered": r["blocks_covered"],
        "blocks_uncovered": r["blocks_uncovered"],
        "steering_tries": r["steering_tries"],
        "joint_tries": r["joint_tries"],
        "joint_diag": r["joint_diag"],
        "ha_config": {
            "frame_relativize": True,
            "entry_apsr": 0,
            "joint_steering": True,
            "fw_build_fixes": True,
            "gi_ext": True,
            "joint_max_depth": 12,
            "joint_budget": 48,
            "m1": False,
            "ha_ext": True,
            "runner": "ae2run daemon (wired chain, GS/GV; "
                      "rebuilt + GV-admitted for HW: native "
                      "md5 988af3544921611b5c2f1c3a3f1d69c3, "
                      "v2 md5 7190f58f1375e406b00c16068eb6228b); "
                      "no Python adjudication (maintainer "
                      "directive 2026-12-25)",
            "hw_chain": "pair-runner entry-offset original "
                        "span: ft_formed.UNIT_LO_RECORDS "
                        "declares 0x081ca76c -> 0x081ca6b4; "
                        "the daemon pair job forwards lo to "
                        "the original side only",
        },
        "ha_formed_via": "gi_formed.adjudicate_sized",
    },
    "verdict": (
        "STAY asm: coverage-partial (formed chain, Task HW) "
        f"— {r['comparable']} comparable, blocks "
        f"{r['blocks_covered']}/{r['blocks_total']}. "
        "Task HW: the Task HT fold of helper 0x081ca8da "
        "re-adjudicated under the pair runner's "
        "entry-offset (extent-anchored) original span "
        "(UNIT_LO_RECORDS: unit base 0x081ca6b4). HT's "
        "chain-extent FAIL (21 comparable, 'case "
        "arg1=0x0: r0 differs') is cleared: it was the "
        "original's helper execution truncated at the "
        "first below-entry branch (RESULTS-HT §4); the "
        "widened span executes the unit's shared tails "
        "from the resident image. Zero failures; figures "
        "match Task HM's corrected-candidate standing "
        "(35 comparable). A/B under the HW chain: flag "
        "off reproduces HT's FAIL exactly (21 comparable, "
        "10/13, same fail detail); flag on gives this "
        "verdict. Remaining uncovered blocks "
        "0x081ca880 / 0x081ca8b0 (gate on a logic/shift "
        "result the solver does not invert) and "
        "0x081ca8c8 (no path of <= 12 edges from the "
        "entry block) are the helper's special-operand "
        "arms — the named follow-on is a Task HT-pattern "
        "DIRECTED_REGS derivation for them. No size "
        "correction: the adjudicated span 464 over the "
        "census span 348 is Task HT's unit span (via the "
        "population prior); the ledger census span "
        "stays 348."),
}

out = {"0x081ca76c": entry}
(CW / "adjudication-hw.json").write_text(
    json.dumps(out, indent=1))
print("adjudication-hw.json written:",
      entry["formed"]["comparable"], "comparable,",
      entry["formed"]["blocks_covered"], "/",
      entry["formed"]["blocks_total"], "blocks")
