#!/usr/bin/env python3
"""Task MW Spike 4, rule (b) validation — NOT a unit test.

Extracts the measured numbers (comparable, failures, blocks
covered/total) from historical ledger proof prose, rebuilds a
gate_report record from them, renders the canonical measure
clause, and checks the rendered numbers equal the prose numbers.
Sampling: every ledger row whose proof carries the standard
patterns (digit or word numbers); the verdict is the match rate
against the pre-registered >=95% bar in RESULTS-MW.

Run from the repo root with the system python:
  python3 decomp/cwork/tools/mw_spike4_validate.py
"""
import json
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import gate_report

WORDS = {"zero": 0, "one": 1, "two": 2, "three": 3}
NUM = r"(\d+|zero|one|two|three)"
PAT = re.compile(NUM + r" comparable, " + NUM + r" failures")
PATB = re.compile(r"blocks (\d+)/(\d+)")


def num(s):
    return WORDS.get(s, None) if not s.isdigit() else int(s)


def main():
    led = json.load(open("decomp/ledger.json"))
    rows = mismatches = ambiguous = 0
    bad = []
    for addr, v in led.items():
        cc = v.get("c_conversion")
        if not isinstance(cc, dict):
            continue
        proof = cc.get("proof") or ""
        m, mb = PAT.search(proof), PATB.search(proof)
        if not (m and mb):
            continue
        rows += 1
        want = (num(m.group(1)), num(m.group(2)),
                int(mb.group(1)), int(mb.group(2)))
        rec = {"address": addr, "form": cc.get("form") or "asm",
               "comparable": want[0], "failures": want[1],
               "blocks_covered": want[2], "blocks_total": want[3],
               "insns_stock": None, "insns_cand": None,
               "cand_text": None, "base_text": None,
               "build_config": cc.get("probe_semantic_build") or "n/a",
               "source": cc.get("source") or "n/a",
               "provenance": {"candidate_sha256": "n/a", "span": "n/a",
                              "tool": "mw_spike4_validate"}}
        if rec["form"] not in gate_report.FORMS:
            rec["form"] = "asm"
        if gate_report.validate_record(rec):
            # Prose pair is not a well-formed measurement (e.g. the
            # first regex match spans two legs of a comparison).
            # Counted separately, excluded from the match rate:
            # unparseable prose is itself the finding this spike
            # exists to remove.
            ambiguous += 1
            rows -= 1
            continue
        clause = gate_report.measure_clause(rec)
        got_m, got_b = PAT.search(clause), PATB.search(clause)
        got = (num(got_m.group(1)), num(got_m.group(2)),
               int(got_b.group(1)), int(got_b.group(2)))
        if got != want:
            mismatches += 1
            bad.append((addr, want, got))
    print(f"rows sampled: {rows}, mismatches: {mismatches}, "
          f"ambiguous-prose excluded: {ambiguous}, "
          f"match rate: {(rows - mismatches) / rows:.4f} (bar: 0.95)")
    for b in bad[:10]:
        print("MISMATCH", b)
    return 0 if rows and (rows - mismatches) / rows >= 0.95 else 1


if __name__ == "__main__":
    sys.exit(main())
