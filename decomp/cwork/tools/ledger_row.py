#!/usr/bin/env python3
"""ledger_row — Task MW Spike 4 (objdiff-pattern adoption).

Render one adjudication-payload row from a gate_report record +
a verdict template. The template's {placeholders} are filled
ONLY from the record (plus {measure_clause}); an unknown
placeholder raises KeyError — fail-closed, so a verdict can
never carry a number the gate did not measure.

Payload row shape (the standing integration contract):
  {address: {"census_row": true, "source": ..., "verdict": ...}}
"""
import string

import gate_report


def render_row(rec, verdict_template):
    problems = gate_report.validate_record(rec)
    if problems:
        raise ValueError(f"invalid record: {problems}")
    fields = dict(rec)
    fields["measure_clause"] = gate_report.measure_clause(rec)
    # string.Formatter raises KeyError on an unknown placeholder.
    verdict = string.Formatter().vformat(verdict_template, [], fields)
    return {rec["address"]: {"census_row": True,
                              "source": rec["source"],
                              "verdict": verdict}}


def render_payload(records, verdict_template):
    out = {}
    for rec in records:
        row = render_row(rec, verdict_template)
        addr = rec["address"]
        if addr in out:
            raise ValueError(f"duplicate record {addr}")
        out.update(row)
    return out
