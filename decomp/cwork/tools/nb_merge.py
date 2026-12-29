#!/usr/bin/env python3
"""nb_merge — Programme NB Stage 1 integration: apply
adjudication-nb1.json (Task NB-A verdict-shaped rows) and
adjudication-nb2.json (Task NB c_conversion-shaped rows) to
decomp/ledger.json.

Guards (standing procedure):
- round-trip: the ledger must re-serialise byte-exact
  (indent=1, insertion order, no trailing newline) before
  any edit;
- never overwrite a dissolved row;
- never let a STAY overwrite a C row (both payloads' STAY
  targets must currently be asm);
- record-diff after the apply must be exactly the payload
  address set, and only the c_conversion field may differ.
Writes the ledger only on full success; prints the diff
summary either way.
"""
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
LEDGER = DECOMP / "ledger.json"
CW = DECOMP / "cwork"
DATE = "2026-12-29"


def build_updates():
    upd = {}
    nb1 = json.loads((CW / "adjudication-nb1.json").read_text())
    for addr, row in nb1.items():
        verdict = row["verdict"]
        if verdict.startswith("PROMOTE"):
            upd[addr] = {
                "by": "Task NB1", "date": DATE,
                "form": "C-semantic", "proof": verdict,
                "source": "src/app/081e/app_fn_081e672c.c"}
        else:
            upd[addr] = {
                "by": "Task NB1", "date": DATE, "form": "asm",
                "reason": verdict}
    nb2 = json.loads((CW / "adjudication-nb2.json").read_text())
    for addr, row in nb2.items():
        upd[addr] = row["c_conversion"]
    return upd


def main():
    raw = LEDGER.read_bytes()
    ledger = json.loads(raw)
    assert json.dumps(ledger, indent=1).encode() == raw, \
        "ledger round-trip is not byte-exact; refusing to edit"
    upd = build_updates()
    print(f"payload rows: {len(upd)}")
    for addr, cc in upd.items():
        assert addr in ledger, f"{addr} not in ledger"
        cur = ledger[addr]["c_conversion"]
        assert cur.get("form") != "dissolved", \
            f"{addr} is dissolved; refusing"
        if cc["form"] == "asm":
            assert cur.get("form") == "asm", \
                f"STAY would overwrite a C row at {addr}"
    before = {a: json.dumps(r, sort_keys=True)
              for a, r in ledger.items()}
    for addr, cc in upd.items():
        ledger[addr]["c_conversion"] = cc
    diff = [a for a in ledger
            if json.dumps(ledger[a], sort_keys=True)
            != before[a]]
    assert set(diff) == set(upd), \
        f"record-diff mismatch: {sorted(set(diff) ^ set(upd))}"
    for a in diff:
        old = json.loads(before[a])
        assert old.keys() == ledger[a].keys()
        for k in old:
            if k != "c_conversion":
                assert old[k] == ledger[a][k], \
                    f"{a}: field {k} changed"
    LEDGER.write_text(json.dumps(ledger, indent=1))
    forms = {}
    for r in ledger.values():
        f = r["c_conversion"].get("form")
        forms[f] = forms.get(f, 0) + 1
    print("record-diff rows:", len(diff))
    print("ledger forms after:", forms)
    inc = sum(v for k, v in forms.items()
              if k in ("C-semantic", "C-byte"))
    print("in-C total:", inc)


if __name__ == "__main__":
    sys.exit(main())
