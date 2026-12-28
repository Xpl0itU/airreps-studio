#!/usr/bin/env python3
"""Task IT2 variant builder (B1 chunks).

Usage: make_variants2.py <chunk-file.json>

For each record in the chunk (pool rows from select_b1.py),
produce the migrated source under cwork/it2/variants/<addr>.c:

  * the entry symbol is replaced by the registry clean name
    (whole-token, everywhere in the file, comments included);
  * a func_<own address> self-call token is replaced by the
    clean name;
  * every ext_<addr> callee token is replaced by the callee's
    registry clean name — the callee must be named AND its
    clean name bindable (present in by_clean_name), else the
    record is refused here (selection already enforced this;
    this is the drift guard);
  * documented per-file comment substitutions (EXTRA_SUBS)
    for provenance citations the mechanical pass cannot
    rewrite;
  * any remaining address-shaped token is reported as a
    leftover; a variant with leftovers is written for
    inspection but flagged — the gate runner must not
    certify it.

Nothing in src/ is touched here.
"""
import json
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
REG = json.loads((DECOMP / "cleanup" / "name-registry.json").read_text())
OUT = HERE / "variants"
OUT.mkdir(exist_ok=True)

ADDRTOK = re.compile(r"_[0-9a-f]{8}\b")
EXTTOK = re.compile(r"ext_([0-9a-f]{8})")

# Documented per-file comment fixes, in the pilot's form:
# provenance citations naming another record's address-shaped
# file. Each replacement keeps the information without the
# address-shaped file name.
EXTRA_SUBS = {}


def whole_token_sub(text, old, new):
    return re.sub(r"(?<![A-Za-z0-9_])" + re.escape(old) +
                  r"(?![A-Za-z0-9_])", new, text)


def transform(src_text, row):
    """The migration transformation for one record. Shared
    with stage_chunk.py's drift check — one definition, so
    the staged bytes are always the gated bytes."""
    text = src_text
    if row["symbol_base"] != row["symbol_var"]:
        text = whole_token_sub(text, row["symbol_base"],
                               row["symbol_var"])
    own = row["address"][2:]
    text = whole_token_sub(text, f"func_{own}", row["symbol_var"])
    # Header provenance citations of the record's own cwork
    # candidate file (the pilot's EXTRA_SUBS class, recurring
    # across this population): the citation keeps its
    # information — which cwork directory holds the candidate —
    # without the address-shaped file name.
    text = re.sub(
        r"decomp/cwork/([\w.-]+)/fn_" + own + "__" + own +
        r"\.c",
        r"the candidate file for this address (cwork/\1/)",
        text)
    # gen_band local labels carry the record's own address as
    # a suffix (L<target>_<addr>, in code and in the header's
    # disassembly echo). The suffix is stripped; the target
    # part is a function-local offset and stays. Labels are
    # local to the function and renamed consistently, so the
    # transformation cannot change codegen — the gate's .text
    # comparison verifies that per record.
    text = re.sub(r"(\.?L[0-9a-f]+)_" + own + r"\b", r"\1",
                  text)

    def ext_sub(m):
        ca = "0x" + m.group(1)
        ce = REG["entries"].get(ca)
        if ce is None or not ce["named"] \
                or ce["clean_name"] not in REG["by_clean_name"]:
            raise ValueError(
                f"{row['address']}: callee {ca} has no bindable "
                "clean name; record is not callee-closed")
        return ce["clean_name"]
    text = EXTTOK.sub(ext_sub, text)
    for old, new in EXTRA_SUBS.get(row["address"], []):
        if old not in text:
            raise ValueError(
                f"{row['address']}: extra sub source missing: "
                f"{old!r}")
        text = text.replace(old, new)
    return text


def main():
    chunk = json.loads(Path(sys.argv[1]).read_text())
    rows = chunk["records"] if isinstance(chunk, dict) else chunk
    report = {}
    bad = 0
    for row in sorted(rows, key=lambda r: r["address"]):
        addr = row["address"]
        src = (DECOMP / row["src"]).read_text()
        try:
            text = transform(src, row)
            err = None
        except ValueError as e:
            text, err = src, str(e)
        leftovers = sorted(set(ADDRTOK.findall(text)))
        ext_left = sorted(set(EXTTOK.findall(text)))
        (OUT / f"{addr}.c").write_text(text)
        report[addr] = {"leftovers_underscore_hex": leftovers,
                        "leftovers_ext": ext_left,
                        "error": err,
                        "changed": text != src}
        if leftovers or ext_left or err:
            bad += 1
            print(f"{addr}: LEFTOVERS {leftovers} {ext_left} "
                  f"ERR {err}")
    tag = Path(sys.argv[1]).stem
    (HERE / f"variant-report-{tag}.json").write_text(
        json.dumps(report, indent=1, sort_keys=True))
    print(f"variants written: {len(report)}; with leftovers: "
          f"{bad}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
