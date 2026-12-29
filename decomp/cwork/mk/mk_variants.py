#!/usr/bin/env python3
"""Task MK variant builder — Task IT2's make_variants2.transform
imported verbatim (one definition, so staged bytes are the
gated bytes), MK-scoped output paths.

For each record in mk-batch.json, produce the migrated source
under cwork/mk/variants/<addr>.c and variant-report.json in
make_variants2's report shape. Nothing in src/ is touched.
"""
import importlib.util
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
OUT = HERE / "variants"
OUT.mkdir(exist_ok=True)

spec = importlib.util.spec_from_file_location(
    "make_variants2", DECOMP / "cwork" / "it2" / "make_variants2.py")
mv = importlib.util.module_from_spec(spec)
spec.loader.exec_module(mv)


def main():
    batch = json.loads((HERE / "mk-batch.json").read_text())
    rows = batch["records"]
    report = {}
    bad = 0
    for row in sorted(rows, key=lambda r: r["address"]):
        addr = row["address"]
        src = (DECOMP / row["src"]).read_text()
        try:
            text = mv.transform(src, row)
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
