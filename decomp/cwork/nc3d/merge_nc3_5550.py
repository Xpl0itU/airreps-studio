#!/usr/bin/env python3
"""nc3_5550_merge — Task NC3-5550 integration: apply one
adjudication payload (NC2 format: {addr: {verdict,
census_row, source}}) to decomp/ledger.json.

Guards (standing procedure, after nb_merge.py):
- round-trip: the ledger must re-serialise byte-exact
  (indent=1, insertion order, no trailing newline)
  before any edit;
- never overwrite a dissolved row;
- the payload must hold exactly one row, 0x082d5550;
- record-diff after the apply must be exactly that
  address, and only its c_conversion field may differ.
Writes the ledger only on full success; prints the diff
summary either way.

Usage: merge_nc3_5550.py <payload.json> <by-label>
"""
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
LEDGER = DECOMP / "ledger.json"
DATE = "2026-12-29"
ADDR = "0x082d5550"


def main():
    payload_path = Path(sys.argv[1])
    by = sys.argv[2]
    payload = json.loads(payload_path.read_text())
    assert set(payload) == {ADDR}, f"payload rows: {sorted(payload)}"
    row = payload[ADDR]
    assert row["census_row"] is True
    cc = {"by": by, "date": DATE, "form": "C-semantic",
          "proof": row["verdict"], "source": row["source"]}

    raw = LEDGER.read_bytes()
    ledger = json.loads(raw)
    assert json.dumps(ledger, indent=1).encode() == raw, \
        "ledger round-trip is not byte-exact; refusing to edit"
    assert ADDR in ledger
    cur = ledger[ADDR]["c_conversion"]
    assert cur.get("form") != "dissolved", "row is dissolved; refusing"
    print(f"old c_conversion: by={cur.get('by')} form={cur.get('form')} "
          f"source={cur.get('source')}")

    before = {a: json.dumps(r, sort_keys=True)
              for a, r in ledger.items()}
    ledger[ADDR]["c_conversion"] = cc
    diff = [a for a in ledger
            if json.dumps(ledger[a], sort_keys=True) != before[a]]
    assert diff == [ADDR], f"record-diff mismatch: {diff}"
    old = json.loads(before[ADDR])
    assert old.keys() == ledger[ADDR].keys()
    for k in old:
        if k != "c_conversion":
            assert old[k] == ledger[ADDR][k], f"field {k} changed"
    LEDGER.write_text(json.dumps(ledger, indent=1))
    print(f"record-diff: exactly {[ADDR]}, c_conversion only")
    print(f"new c_conversion: by={cc['by']} form={cc['form']} "
          f"source={cc['source']}")


if __name__ == "__main__":
    main()
