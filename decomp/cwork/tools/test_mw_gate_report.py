#!/usr/bin/env python3
"""Task MW Spike 4 tests — gate_report + ledger_row.

Run: python3 -m pytest test_mw_gate_report.py  (or plain python3;
the __main__ block runs every test_* and reports).
"""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import gate_report
import ledger_row

REC = {
    "address": "0x08214604", "form": "C-semantic", "comparable": 35,
    "failures": 0, "blocks_covered": 7, "blocks_total": 8,
    "insns_stock": 1234, "insns_cand": 1230, "cand_text": 70,
    "base_text": 90, "build_config": "gcc13@-Oz",
    "source": "src/fn_08214604.c",
    "provenance": {"candidate_sha256": "ab" * 32, "span": "0x08214604+0x5c",
                   "tool": "ae2run/test"},
}


def test_valid_record():
    assert gate_report.validate_record(REC) == []
    rep = {"project": "airreps-s865", "version": "test", "entries": [REC]}
    assert gate_report.validate_report(rep) == []


def test_missing_and_bad_fields_refuse():
    bad = dict(REC)
    del bad["failures"]
    assert gate_report.validate_record(bad)
    bad = dict(REC, blocks_covered=9)
    assert gate_report.validate_record(bad)
    bad = dict(REC, form="C-maybe")
    assert gate_report.validate_record(bad)


def test_measure_clause_numbers_come_from_record():
    clause = gate_report.measure_clause(REC)
    assert clause.startswith("35 comparable, 0 failures, blocks 7/8")
    assert "90 -> 70 B" in clause and "1234 -> cand 1230" in clause


def test_render_row_and_unknown_placeholder_refuses():
    row = ledger_row.render_row(
        REC, "PROMOTE {form}: gate {measure_clause} at {build_config}")
    payload = row["0x08214604"]
    assert payload["census_row"] is True
    assert payload["source"] == "src/fn_08214604.c"
    assert "35 comparable, 0 failures, blocks 7/8" in payload["verdict"]
    try:
        ledger_row.render_row(REC, "PROMOTE with hand-typed {magic_number}")
    except KeyError:
        pass
    else:
        raise AssertionError("unknown placeholder must refuse")


def test_render_payload_duplicate_refuses():
    try:
        ledger_row.render_payload([REC, REC], "x {measure_clause}")
    except ValueError:
        pass
    else:
        raise AssertionError("duplicate address must refuse")


if __name__ == "__main__":
    fns = [v for k, v in sorted(globals().items()) if k.startswith("test_")]
    for fn in fns:
        fn()
        print("PASS", fn.__name__)
    print(f"{len(fns)}/{len(fns)}")
