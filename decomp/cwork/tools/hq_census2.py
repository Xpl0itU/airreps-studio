#!/usr/bin/env python3
"""hq_census2 — Task HQ body census (the authoritative
companion to hq_census.py's source-form census).

gen_band's umlal/smlal/umaal emission did not exist
before Task HO (commit dc6ca2f5, 2026-12-27 09:07) —
such instructions fell through the render switch — and
carried the carry-loss defect from dc6ca2f5 until the
fix (commit 4b2ebd91, 09:52). So the main-track records
affected in substance are exactly those whose
gen_band-descent body (the body a candidate is
generated from) contains an umlal-class instruction:
before HO no correct candidate could be generated for
them at all, and any candidate generated inside the
45-minute window carried the defect (hq_census.py's
disk census over 9,827 candidate sources found ZERO
main-track sources with the buggy render — no
main-track candidate was generated inside the window).

This census constructs gen_band.Func (recursive
descent, the generator's own body definition) for
every census row at its ledger span (plus its
adjudicated span where a size correction is on
record) and lists the rows whose descent body
contains umlal/smlal/umaal, split by ledger form.

Output: hq-census2.json {population: {addr: {size,
form, sites, spans_checked, generation: <what the
pre-fix generator did with this body>}}}.
"""
import json
import sys
from collections import Counter
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CW = DECOMP / "cwork"
sys.path.insert(0, str(HERE))

from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, \
    CS_MODE_MCLASS  # noqa: E402
import gen_band  # noqa: E402
import hm_census1 as hc1  # noqa: E402

hc1.ORDER = hc1.ORDER + ["hm", "ha", "hb", "hd", "he",
                         "hg", "hl"]
MD = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
MD.detail = True
MNEMS = ("umlal", "smlal", "umaal")


def body_sites(addr, size):
    try:
        fn = gen_band.Func(addr, size, MD)
    except Exception:
        return None
    return [(a, gen_band.base_mnemonic(i))
            for a, i in sorted(fn.insns.items())
            if gen_band.base_mnemonic(i) in MNEMS]


def main():
    led = json.loads((DECOMP / "ledger.json").read_text())
    priors = hc1.collect_priors()
    pop = {}
    failed = 0
    for addr_s, row in sorted(led.items()):
        addr = int(addr_s, 16)
        spans = [row["size"]]
        prior = priors.get(addr_s)
        if prior:
            sc = prior[1].get("size_correction")
            if sc and sc.get("adjudicated_span") \
                    and sc["adjudicated_span"] not in spans:
                spans.append(sc["adjudicated_span"])
        sites = []
        ok = False
        for sz in spans:
            s = body_sites(addr, sz)
            if s is None:
                continue
            ok = True
            for a, mn in s:
                e = f"0x{a:08x}:{mn}"
                if e not in sites:
                    sites.append(e)
        if not ok:
            failed += 1
            continue
        if sites:
            cc = row.get("c_conversion")
            pop[addr_s] = {
                "size": row["size"],
                "size_correction":
                    (prior[1].get("size_correction")
                     if prior else None),
                "census_row": True,
                "form": (cc.get("form")
                         if isinstance(cc, dict) else None),
                "sites": sites,
                "spans_checked": spans,
            }
    (CW / "hq-census2.json").write_text(json.dumps(
        {"population": pop,
         "descent_failures": failed}, indent=1))
    print(f"descent census: {len(pop)} records with "
          f"umlal-class sites in body; "
          f"{failed} rows not constructible")
    print("by form:", Counter(v["form"] for v in pop.values()))


if __name__ == "__main__":
    main()
