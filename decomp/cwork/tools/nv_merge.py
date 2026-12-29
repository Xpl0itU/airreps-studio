#!/usr/bin/env python3
"""nv_merge — Programme NV Phase 1 integration: apply
adjudication-nv{a,b,c,d}.json (100 keep rows) to
decomp/ledger.json.

Guards (standing procedure, after nb_merge.py):
- round-trip: the ledger must re-serialise byte-exact
  (indent=1, insertion order, no trailing newline);
- drift: every payload row's current c_conversion must be
  identical to its state at the NV base commit fdfe7e4f1
  (the batches gated against that tree);
- never overwrite a dissolved row;
- record-diff after the apply must be exactly the payload
  address set, and only the c_conversion field may differ.
Writes the ledger only on full success.
"""
import json
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
LEDGER = DECOMP / "ledger.json"
CW = DECOMP / "cwork"
BASE = "fdfe7e4f1dcab943ddd8e840d60b42636ddf04c6"


def main():
    raw = LEDGER.read_bytes()
    ledger = json.loads(raw)
    assert json.dumps(ledger, indent=1).encode() == raw, \
        "ledger round-trip is not byte-exact; refusing to edit"
    base_raw = subprocess.run(
        ["git", "show", f"{BASE}:decomp/ledger.json"],
        capture_output=True, cwd=DECOMP.parent, check=True).stdout
    base = json.loads(base_raw)

    upd = {}
    for tag in "abcd":
        p = json.loads((CW / f"adjudication-nv{tag}.json").read_text())
        for addr, row in p.items():
            assert addr not in upd, f"duplicate payload row {addr}"
            upd[addr] = row
    print(f"payload rows: {len(upd)}")

    for addr, cc in upd.items():
        assert addr in ledger, f"{addr} not in ledger"
        cur = ledger[addr]["c_conversion"]
        assert cur.get("form") != "dissolved", f"{addr} dissolved"
        assert cur == base[addr]["c_conversion"], \
            f"{addr} drifted on main since NV base"
        assert str(cc.get("source", "")).endswith(".rs"), \
            f"{addr} payload source is not .rs"
        assert str(cur.get("source", "")).endswith(".c"), \
            f"{addr} current source is not .c (already ported?)"

    before = json.loads(raw)
    for addr, cc in upd.items():
        ledger[addr]["c_conversion"] = cc
    diff = [a for a in ledger
            if ledger[a] != before[a]]
    assert sorted(diff) == sorted(upd), \
        f"record-diff mismatch: {sorted(set(diff) ^ set(upd))}"
    for a in diff:
        d = {k for k in ledger[a]
             if ledger[a][k] != before[a][k]}
        assert d == {"c_conversion"}, f"{a} changed fields {d}"
    out = json.dumps(ledger, indent=1).encode()
    LEDGER.write_bytes(out)
    ported = sum(1 for v in ledger.values()
                 if isinstance(v, dict)
                 and str((v.get("c_conversion") or {})
                         .get("source", "")).endswith(".rs"))
    inc = sum(1 for v in ledger.values()
              if isinstance(v, dict)
              and (v.get("c_conversion") or {}).get("form")
              in ("C-semantic", "C-byte"))
    print(f"applied {len(upd)} rows; ported (.rs) now {ported}; "
          f"in-C rows {inc}")


if __name__ == "__main__":
    main()
