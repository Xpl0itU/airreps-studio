#!/usr/bin/env python3
"""Task LV variant builder.

Uses Task IT2's make_variants2.transform verbatim (imported —
one definition of the migration transformation, so the staged
bytes are always the gated bytes) and writes variants under
cwork/lv/variants/. One LV-local extra substitution, in the
make_variants2 EXTRA_SUBS pattern (documented per-file fix):

  0x0831bc3e (the unit sibling): its source is the unit's
  gen_band conversion, whose entry label is L0831bbaa — the
  unit head's address as a whole label name. IT2's transform
  strips _<own-address> suffixes from gen_band labels; this
  label carries the address as its entire name, so it is
  renamed to the neutral Lunit_entry. Labels are
  function-local and never reach .text; the gate's byte
  comparison covers the change.
"""
import json
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(DECOMP / "cwork" / "it2"))
import make_variants2 as mv  # noqa: E402

OUT = HERE / "variants"
OUT.mkdir(exist_ok=True)

EXTRA_SUBS = {
    "0x0831bc3e": [("L0831bbaa", "Lunit_entry")],
}


def lv_transform(src_text, row):
    text = mv.transform(src_text, row)
    for old, new in EXTRA_SUBS.get(row["address"], []):
        if old not in text:
            raise ValueError(
                f"{row['address']}: extra sub source missing: "
                f"{old!r}")
        text = mv.whole_token_sub(text, old, new)
    return text


def main():
    batch = json.loads((HERE / "lv-batch.json").read_text())
    report = {}
    bad = 0
    for row in sorted(batch["records"],
                      key=lambda r: r["address"]):
        addr = row["address"]
        src = (DECOMP / row["src"]).read_text()
        try:
            text = lv_transform(src, row)
            err = None
        except ValueError as e:
            text, err = src, str(e)
        leftovers = sorted(set(mv.ADDRTOK.findall(text)))
        ext_left = sorted(set(mv.EXTTOK.findall(text)))
        (OUT / f"{addr}.c").write_text(text)
        report[addr] = {"leftovers_underscore_hex": leftovers,
                        "leftovers_ext": ext_left,
                        "error": err,
                        "changed": text != src}
        if leftovers or ext_left or err:
            bad += 1
            print(f"{addr}: LEFTOVERS {leftovers} {ext_left} "
                  f"ERR {err}")
    (HERE / "variant-report.json").write_text(
        json.dumps(report, indent=1, sort_keys=True))
    print(f"variants written: {len(report)}; with leftovers: "
          f"{bad}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
