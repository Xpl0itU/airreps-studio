#!/usr/bin/env python3
"""hm_census4 — Task HM item 4 declaration census.

For every census record, compute the callees
declaration twice: the pre-HM resync scan
(ft_formed._span_callsites) and the HM guarded
block-map derivation (the new _callees_for logic,
recomputed uncached). Population = records whose
declaration set differs, split by grows / shrinks /
mixed. Span = the adjudicated span where a payload
declares a size correction, else the ledger size.

Output: hm-census4.json {addr: {old, new, kind,
size}}.
"""
import json
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CW = DECOMP / "cwork"

import ft_formed as ft  # noqa: E402
import hm_census1 as hc1  # noqa: E402


def new_set(orig, addr):
    scan = ft._span_callsites(orig, addr)
    bm = ft._callees_blockmap(orig, addr)
    if bm is None:
        return sorted(scan), "fallback-scan"
    out, in_block = bm
    for tgt, sites in scan.items():
        if any(s in in_block for s in sites):
            out.add(tgt)
    return sorted(out), "blockmap"


def main():
    led = json.loads((DECOMP / "ledger.json").read_text())
    priors = hc1.collect_priors()
    img = ft.IMAGE.read_bytes()
    pop = {}
    kinds = {}
    n = 0
    for addr_s, row in sorted(led.items()):
        addr = int(addr_s, 16)
        size = row["size"]
        prior = priors.get(addr_s)
        if prior:
            sc = prior[1].get("size_correction")
            if sc:
                size = sc.get("adjudicated_span") or size
        orig = img[addr - ft.FLASH: addr - ft.FLASH + size]
        old = sorted(ft._span_callsites(orig, addr))
        new, how = new_set(orig, addr)
        n += 1
        if old != new:
            so, sn = set(old), set(new)
            kind = ("grow" if sn > so else
                    "shrink" if sn < so else "mixed")
            kinds[kind] = kinds.get(kind, 0) + 1
            pop[addr_s] = {
                "old": [f"0x{x:08x}" for x in old],
                "new": [f"0x{x:08x}" for x in new],
                "kind": kind, "how": how, "size": size,
                "size_correction":
                    (prior[1].get("size_correction")
                     if prior else None),
                "probe_source":
                    (prior[1].get("probe_source")
                     if prior else None),
                "probe_semantic_build":
                    (prior[1].get("probe_semantic_build")
                     if prior else None),
                "form": (row.get("c_conversion") or {}).get(
                    "form") if isinstance(
                        row.get("c_conversion"), dict) else None,
            }
        if n % 2000 == 0:
            print(f"{n} records censused, {len(pop)} differ",
                  flush=True)
    (CW / "hm-census4.json").write_text(json.dumps(
        {"records": n, "kinds": kinds, "population": pop},
        indent=1))
    print(f"records {n}; differs {len(pop)}; kinds {kinds}")


if __name__ == "__main__":
    main()
