#!/usr/bin/env python3
"""Task MK ledger integration — Task LV's integration shape.

Applies decomp/cwork/adjudication-mk.json to
decomp/ledger.json: for exactly the payload rows, the
c_conversion subfields by/date/proof/source are restated
(by = payload by, date = payload date, proof = payload
verdict, source = payload source); every other field of
every row is preserved. Asserts the record-diff is exactly
the payload rows and c_conversion-only, and recounts the
headline (restatements move it by zero).
"""
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
LED_PATH = DECOMP / "ledger.json"
PAYLOAD_PATH = DECOMP / "cwork" / "adjudication-mk.json"


def census(led):
    forms = {}
    for row in led.values():
        cc = row.get("c_conversion")
        if isinstance(cc, dict) and cc.get("form"):
            forms[cc["form"]] = forms.get(cc["form"], 0) + 1
    in_c = forms.get("C-semantic", 0) + forms.get("C-byte", 0)
    dissolved = sum(v for k, v in forms.items()
                    if k.startswith("dissolved"))
    total = in_c + forms.get("C-semantic (out-of-census)", 0) \
        + forms.get("asm", 0) + dissolved
    return forms, in_c, total - dissolved


def main():
    led = json.loads(LED_PATH.read_text())
    payload = json.loads(PAYLOAD_PATH.read_text())
    before = json.loads(LED_PATH.read_text())
    forms0, inc0, active0 = census(before)

    for addr, p in payload.items():
        cc = led[addr]["c_conversion"]
        assert cc["form"] == p["form"], addr
        cc["by"] = p["by"]
        cc["date"] = p["date"]
        cc["proof"] = p["verdict"]
        cc["source"] = p["source"]
    # The shipped ledger is insertion-ordered, not sorted:
    # an insertion-order dump round-trips byte-identically
    # (verified), so the diff stays exactly the restated
    # subfields.
    LED_PATH.write_text(json.dumps(led, indent=1))

    # record-diff assertion
    after = json.loads(LED_PATH.read_text())
    assert set(after) == set(before)
    changed = []
    for addr in before:
        if before[addr] != after[addr]:
            changed.append(addr)
            b = dict(before[addr])
            a = dict(after[addr])
            bcc = b.pop("c_conversion")
            acc = a.pop("c_conversion")
            assert b == a, f"{addr}: non-c_conversion change"
            keys = {k for k in set(bcc) | set(acc)
                    if bcc.get(k) != acc.get(k)}
            assert keys <= {"by", "date", "proof", "source"}, \
                (addr, keys)
    assert sorted(changed) == sorted(payload), (
        len(changed), len(payload))
    forms1, inc1, active1 = census(after)
    assert forms0 == forms1 and inc0 == inc1 \
        and active0 == active1
    print(f"integrated {len(changed)} rows; record-diff == "
          f"payload rows, c_conversion only")
    print(f"headline: {inc1} in C of {active1} "
          f"(C-semantic {forms1['C-semantic']} + C-byte "
          f"{forms1['C-byte']}; out-of-census "
          f"{forms1['C-semantic (out-of-census)']}) — unmoved")
    return 0


if __name__ == "__main__":
    sys.exit(main())
