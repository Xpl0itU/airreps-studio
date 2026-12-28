#!/usr/bin/env python3
"""Task IT derivation-equivalence sweep.

For every C record in the name registry, compute the entry
symbol two ways over the CURRENT shipped source:
  legacy  — gi_formed's pre-IT text derivation, verbatim
            (fn_/func_ primary, IJ5 descriptive fallback,
            fn_<addr> default);
  patched — the Task IT rule (registry symbol if the source
            defines it, else registry clean name if defined,
            else legacy).
Any record where patched != legacy is a record whose
adjudication symbol would change under the registry route
before any migration — the expected count is zero, and every
exception is printed for explanation.
"""
import json
import re
import sys
from pathlib import Path

DECOMP = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(DECOMP / "cwork" / "tools"))
import name_registry as nr  # noqa: E402


def legacy_derivation(text, addr):
    symbol = f"fn_{addr:08x}"
    m = re.search(r"^uint32_t ((?:fn|func)_[0-9a-f]{8})"
                  r"\(uint32_t \w+", text, re.M)
    if m:
        return m.group(1)
    for m2 in re.finditer(r"^(?:uint32_t|void) (\w+)\(uint32_t \w+",
                          text, re.M):
        if m2.group(1).endswith(f"_{addr:08x}"):
            return m2.group(1)
    return symbol


def main():
    reg = json.loads(
        (DECOMP / "cleanup" / "name-registry.json").read_text())
    diffs = []
    n = 0
    for addr_s, ent in sorted(reg["entries"].items()):
        if not ent["source"].endswith(".c"):
            continue
        n += 1
        addr = int(addr_s, 16)
        src = DECOMP / ent["source"]
        text = src.read_text(errors="ignore")
        legacy = legacy_derivation(text, addr)
        defs = nr.definition_names(src)
        if ent["symbol"] in defs:
            patched = ent["symbol"]
        elif ent["clean_name"] in defs:
            patched = ent["clean_name"]
        else:
            patched = legacy
        if patched != legacy:
            diffs.append({"address": addr_s, "legacy": legacy,
                          "patched": patched,
                          "registry_symbol": ent["symbol"],
                          "clean_name": ent["clean_name"]})
    print(f"checked {n} C records; differences: {len(diffs)}")
    # The safety property: every difference must be a record
    # whose legacy derivation produced the fn_<addr> DEFAULT
    # (a symbol the source does not define — the formed chain
    # refuses those at section extraction today). A difference
    # where legacy found a real symbol would change a live
    # adjudication and must not exist.
    bad = [d for d in diffs
           if d["legacy"] != "fn_" + d["address"][2:]]
    print(f"differences where legacy found a real symbol: "
          f"{len(bad)}")
    for d in bad:
        print("UNEXPLAINED", json.dumps(d))
    Path(DECOMP / "cwork" / "it" / "derivation-sweep.json").write_text(
        json.dumps({"checked": n, "diffs": diffs,
                    "legacy_real_symbol_diffs": bad},
                   indent=1) + "\n")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
