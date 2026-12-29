#!/usr/bin/env python3
"""mumw_merge — Task MU-MW payload integration (adapted from mu_merge).

Applies adjudication-mu-mw.json to decomp/ledger.json:
  - every payload row's address must be a live ledger
    row whose current c_conversion form is "asm"
    (promotions and restatements alike start from asm;
    a row that moved since the population was built —
    e.g. a concurrent tranche — aborts the merge and is
    named, never overwritten);
  - dissolved rows are never touched (asserted by the
    form check: dissolved forms are not "asm");
  - only the c_conversion field of each row changes;
  - the record-diff after the merge is asserted to be
    exactly the payload's rows, c_conversion only;
  - ledger serialization round-trips byte-exact before
    the edit (indent=1, insertion order, no trailing
    newline), per the standing ledger discipline.

Prints the before/after headline recount. Writes the
ledger only on full success.
"""
import json
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
LED = DECOMP / "ledger.json"


def recount(led):
    # standing headline: in-census C = C-semantic + C-byte
    # (the 5 "C-semantic (out-of-census)" rows are counted
    # in the 11,228 denominator but not in the numerator)
    c = sum(1 for r in led.values()
            if isinstance(r.get("c_conversion"), dict)
            and r["c_conversion"].get("form")
            in ("C-semantic", "C-byte"))
    asm = sum(1 for r in led.values()
              if isinstance(r.get("c_conversion"), dict)
              and r["c_conversion"].get("form") == "asm")
    return c, asm


def main():
    raw = LED.read_text()
    led = json.loads(raw)
    assert json.dumps(led, indent=1) == raw, \
        "ledger serialization does not round-trip"
    payload = json.loads(
        (DECOMP / "cwork" / "adjudication-mu-mw.json")
        .read_text())
    payload = payload.get("adjudications", payload)
    before = recount(led)
    for addr, row in payload.items():
        cur = led.get(addr)
        assert cur is not None, f"{addr} not in ledger"
        cc = cur.get("c_conversion") or {}
        assert cc.get("form") == "asm", \
            f"{addr} no longer asm (form={cc.get('form')})"
    new = json.loads(raw)
    for addr, row in payload.items():
        new[addr]["c_conversion"] = row["c_conversion"]
    # record-diff: exactly the payload rows, c_conversion only
    diff = [a for a in new if new[a] != led[a]]
    assert set(diff) == set(payload), \
        f"diff {len(diff)} != payload {len(payload)}"
    for a in diff:
        rest_new = {k: v for k, v in new[a].items()
                    if k != "c_conversion"}
        rest_old = {k: v for k, v in led[a].items()
                    if k != "c_conversion"}
        assert rest_new == rest_old, f"{a} non-cc field moved"
    LED.write_text(json.dumps(new, indent=1))
    after = recount(new)
    print(f"headline before: {before[0]} in C, {before[1]} asm")
    print(f"headline after:  {after[0]} in C, {after[1]} asm")
    print(f"rows applied: {len(payload)}")


if __name__ == "__main__":
    main()
