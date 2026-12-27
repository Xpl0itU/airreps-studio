#!/usr/bin/env python3
"""hm_regen1 — Task HM item 1: regenerate the census
population's candidates with the fixed gen_band into
cwork/hm-gen/ and write population-hm1.json (hb
shape). The generation size is parsed from each
record's current source header (the size the buggy
candidate was generated at)."""
import json
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CW = DECOMP / "cwork"
sys.path.insert(0, str(HERE))

from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, \
    CS_MODE_MCLASS  # noqa: E402
import fp_probe  # noqa: E402
import hm_census1 as hc1  # noqa: E402

MD = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
MD.detail = True


def main():
    census = json.loads((CW / "hm-census1.json").read_text())
    pop = census["population"]
    led = json.loads((DECOMP / "ledger.json").read_text())
    priors = hc1.collect_priors()
    rows = []
    for addr_s, e in sorted(pop.items()):
        src_path = DECOMP / e["source"]
        text = src_path.read_text(errors="replace")
        m = re.search(r"flash 0x[0-9a-fA-F]+, (\d+) bytes",
                      text)
        gen_size = int(m.group(1))
        sym = src_path.stem.split("__")[0]
        fp_probe.gen_candidates(
            {"address": addr_s, "symbol": sym,
             "size": gen_size}, CW / "hm-gen", MD)
        new_src = (f"cwork/hm-gen/sim/{sym}__"
                   f"{addr_s[2:]}.c")
        rows.append({
            "address": addr_s,
            "size": led[addr_s]["size"],
            "size_correction": e.get("size_correction"),
            "prior": {
                "probe_source": new_src,
                "probe_semantic_build":
                    (priors.get(addr_s, (0, {}, 0))[1]
                     .get("probe_semantic_build")
                     or "gcc13@-Os"),
                "size_correction": e.get("size_correction"),
            },
            "hm_item": 1,
            "hm_form_before": e.get("form"),
            "hm_sites": e.get("sites"),
        })
        print(addr_s, "->", new_src, flush=True)
    (CW / "population-hm1.json").write_text(json.dumps(
        {"functions": rows}, indent=1))
    print(len(rows), "population rows")


if __name__ == "__main__":
    main()
