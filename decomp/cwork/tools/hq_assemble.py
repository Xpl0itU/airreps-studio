#!/usr/bin/env python3
"""hq_assemble — Task HQ payload.

Per the HQ brief, the payload carries ONLY records
whose evidence actually changes, plus the census
accounting (in RESULTS-HQ). The sweep's population is
exactly one record:

- 0x081ca518: the descent census's only main-track
  body with umlal-class sites. It was a no-candidate
  stay (pre-HO gen_band had no umlal emission, so no
  candidate could ever be generated); with the fixed
  generator its first candidate adjudicates to a
  divergence FAIL. Evidence changes -> payload entry.
- Promoted records in the population: NONE (the disk
  census found zero buggy-render sources among
  promoted records; the descent census found zero
  promoted bodies with umlal sites). Nothing to
  re-verify, nothing impugned.
- Regression records: verdicts reproduced exactly ->
  no payload entries (accounted in RESULTS-HQ).
"""
import json
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CW = DECOMP / "cwork"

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
    "runner": "ae2run daemon (wired chain, GS/GV); "
    "no Python adjudication (maintainer directive "
    "2026-12-25)",
}


def main():
    raw = json.loads((CW / "hq-raw.json").read_text())
    buggy = json.loads(
        (CW / "hq-raw-buggy.json").read_text())
    a = "0x081ca518"
    e, b = raw[a], buggy[a]
    tf = {str(c["case"]): c["status"] for c in e["cases"]}
    tb = {str(c["case"]): c["status"] for c in b["cases"]}
    fixed_only = sorted(k for k in tf
                        if tb.get(k) == "fail"
                        and tf[k] == "pass")
    entry = {
        "task": "HQ",
        "census_row": True,
        "probe_source":
            "cwork/hq-gen/sim/fn_081ca518__081ca518.c",
        "probe_semantic_build": "gcc13@-Os",
        "formed": {
            "comparable": e.get("comparable"),
            "blocks_total": e.get("blocks_total"),
            "blocks_covered": e.get("blocks_covered"),
            "blocks_uncovered": e.get("blocks_uncovered"),
            "steering_tries": e.get("steering_tries"),
            "joint_tries": e.get("joint_tries"),
            "joint_diag": e.get("joint_diag"),
            "ha_config": HA_CONFIG,
            "ha_formed_via": "gi_formed.adjudicate_sized",
        },
        "hq_sites": ["0x081ca562:umlal",
                     "0x081ca56a:umlal",
                     "0x081ca572:umlal"],
        "hq_isolation_control": {
            "buggy_candidate":
                "cwork/hq-gen-buggy/sim/"
                "fn_081ca518__081ca518.c (fixed candidate "
                "with the pre-fix unparenthesised "
                "accumulator restored at the 3 sites)",
            "buggy_verdict": b["verdict"],
            "buggy_comparable": b.get("comparable"),
            "buggy_coverage":
                f"{b.get('blocks_covered')}/"
                f"{b.get('blocks_total')}",
            "cases_fail_buggy_pass_fixed": fixed_only,
            "reading": "the 7 listed cases exercise the "
            "umlal accumulation and diverge ONLY under "
            "the buggy render — the carry loss was "
            "their deciding divergence and the fix is "
            "proven live on this record. The remaining "
            "divergences occur under BOTH candidate "
            "forms and are not the umlal defect.",
        },
        "verdict": (
            "STAY asm: divergence (formed chain, "
            "Task HQ) — first candidate ever generated "
            "for this record (pre-HO gen_band had no "
            "umlal/smlal/umaal emission; GT-era verdict "
            "was no-candidate, both backends "
            "unsupported). Re-classed no-candidate -> "
            "divergence stay: "
            + str(e.get("fail_detail"))[:200]
            + ". The umlal sites themselves are "
            "exonerated by the isolation control in "
            "hq_isolation_control (7 cases fail only "
            "under the buggy render); the residual "
            "divergence is the FP-cluster entry-state "
            "class of RESULTS-HP, outside this sweep."),
    }
    out = {a: entry}
    (CW / "adjudication-hq.json").write_text(
        json.dumps(out, indent=1))
    print("payload entries:", len(out),
          "| fixed-only passes:", fixed_only)


if __name__ == "__main__":
    main()
