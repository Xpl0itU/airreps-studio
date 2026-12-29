#!/usr/bin/env python3
"""gate_report — Task MW Spike 4 (objdiff-pattern adoption).

One structured per-record report emitted by the gate, from which
the ledger payload row is rendered mechanically — so the numbers
in a verdict's prose can only come from measured fields, never
re-typed by hand (the failure mode the MQ/MN digit-exactness
re-checks exist to catch).

Report shape (frogress-style: project > version > entries):

  {"project": "airreps-s865", "version": "<git sha or task>",
   "entries": [ {record}, ... ]}

Record fields (all measured by the gate, none prose):
  address        "0x........"
  form           "C-semantic" | "C-byte" | "asm"
  comparable     int   comparable cases run
  failures       int   failing cases
  blocks_covered int
  blocks_total   int
  insns_stock    int | None   executed insns, stock leg
  insns_cand     int | None   executed insns, candidate leg
  cand_text      int | None   candidate .text bytes
  base_text      int | None   baseline .text bytes
  build_config   str   e.g. "gcc13@-Oz" (travels with the proof)
  source         str   repo-relative source path
  provenance     {"candidate_sha256": str, "span": str,
                  "tool": str} — JR binding, hashes not prose

This module validates reports and renders the canonical measure
clause. ledger_row.py renders the payload row from a record.
New files only; no existing gate imports this unless it opts in.
"""
import json
import sys

FIELDS = {
    "address": str, "form": str, "comparable": int, "failures": int,
    "blocks_covered": int, "blocks_total": int,
    "insns_stock": (int, type(None)), "insns_cand": (int, type(None)),
    "cand_text": (int, type(None)), "base_text": (int, type(None)),
    "build_config": str, "source": str, "provenance": dict,
}
PROV_FIELDS = {"candidate_sha256": str, "span": str, "tool": str}
FORMS = ("C-semantic", "C-byte", "asm")


def validate_record(rec):
    """Return a list of problems; empty = valid. Fail-closed:
    unknown or missing fields are problems, not defaults."""
    problems = []
    for name, typ in FIELDS.items():
        if name not in rec:
            problems.append(f"missing field {name}")
        elif not isinstance(rec[name], typ):
            problems.append(f"field {name} wrong type")
    if problems:
        return problems
    if rec["form"] not in FORMS:
        problems.append(f"form {rec['form']!r} not in {FORMS}")
    if not (rec["address"].startswith("0x") and len(rec["address"]) == 10):
        problems.append(f"address {rec['address']!r} not 0x........")
    if rec["blocks_covered"] > rec["blocks_total"]:
        problems.append("blocks_covered > blocks_total")
    if rec["failures"] > rec["comparable"]:
        problems.append("failures > comparable")
    for name, typ in PROV_FIELDS.items():
        if not isinstance(rec["provenance"].get(name), typ):
            problems.append(f"provenance.{name} missing/wrong type")
    return problems


def validate_report(rep):
    problems = []
    for key in ("project", "version", "entries"):
        if key not in rep:
            problems.append(f"report missing {key}")
    if problems:
        return problems
    seen = set()
    for rec in rep["entries"]:
        problems += [f"{rec.get('address', '?')}: {p}"
                     for p in validate_record(rec)]
        if rec.get("address") in seen:
            problems.append(f"duplicate entry {rec.get('address')}")
        seen.add(rec.get("address"))
    return problems


def measure_clause(rec):
    """The canonical measured-numbers clause, rendered ONLY from
    the record's fields. This is the sentence fragment verdict
    prose embeds; if a number is not in the record it cannot
    appear here."""
    p = validate_record(rec)
    if p:
        raise ValueError(f"invalid record: {p}")
    clause = (f"{rec['comparable']} comparable, {rec['failures']} failures, "
              f"blocks {rec['blocks_covered']}/{rec['blocks_total']}")
    if rec["cand_text"] is not None and rec["base_text"] is not None:
        clause += f"; cand_text {rec['base_text']} -> {rec['cand_text']} B"
    if rec["insns_cand"] is not None and rec["insns_stock"] is not None:
        clause += (f"; insns stock {rec['insns_stock']} -> "
                   f"cand {rec['insns_cand']}")
    return clause


def main(argv):
    if len(argv) != 2:
        print("usage: gate_report.py <report.json>  (validate + summarise)")
        return 2
    rep = json.load(open(argv[1]))
    problems = validate_report(rep)
    if problems:
        print("INVALID:", *problems, sep="\n  ")
        return 1
    print(f"OK: {len(rep['entries'])} entries, project={rep['project']} "
          f"version={rep['version']}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
