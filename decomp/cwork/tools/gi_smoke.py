#!/usr/bin/env python3
"""gi_smoke — Task GI pre-run checks:
  1. derive() with GI_EXT on produces the identical base
     structure as with it off (the GI forms never resolve
     into the sweep), on a sample of pool records;
  2. the GI provenance forms appear where the classifier
     predicted them (callret-field on 0x0820e358,
     flash-table on 0x08241dc0);
  3. _formed_addr_pf / _formed_addr_pg replay build_case's
     allocation exactly (the stored pointer in a real base
     image equals the helper's address) on every sampled
     record with pointer fields/globals;
  4. _operand_form classifies the new provenance tuples.
"""
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))

import ft_formed as ft  # noqa: E402

CW = DECOMP / "cwork"
IMG = ft.IMAGE.read_bytes()
POP = json.loads((CW / "population-gi.json").read_text())["functions"]


def main():
    sample = ["0x081d0bfc", "0x0820e358", "0x08241dc0",
              "0x081d76ac", "0x0825eff0", "0x0827c014"]
    sample += [r["address"] for r in POP[::97]][:5]
    forms_seen = {}
    for addr_s in sample:
        rec = next(r for r in POP if r["address"] == addr_s)
        addr, size = int(addr_s, 16), rec["size"]
        ft.GI_EXT = False
        st_off = ft.derive(addr, size, IMG)
        sites_off = []
        ft.derive(addr, size, IMG, sites=sites_off)
        ft.GI_EXT = True
        st_on = ft.derive(addr, size, IMG)
        sites_on = []
        ft.derive(addr, size, IMG, sites=sites_on)
        assert st_off == st_on, f"{addr_s}: struct changed"
        for s in sites_on:
            for op in (s.get("lhs"), s.get("rhs")):
                if isinstance(op, tuple):
                    forms_seen[op[0]] = forms_seen.get(op[0], 0) + 1
        # formed-address replay
        fields = ft._fields(st_on)
        image, pokes = ft.build_case(st_on, "count2",
                                     ft.PROFILES[2][1], IMG)
        for (a, o), fv in sorted(fields.items()):
            if not fv["pointer"]:
                continue
            base = ft.ARG_BASE[a]
            stored = int.from_bytes(
                image[base - ft.SCRATCH + o:
                      base - ft.SCRATCH + o + 4], "little")
            want = ft._formed_addr_pf(st_on, a, o)
            assert stored == want, \
                f"{addr_s} pf({a},{o}): {stored:#x} != {want:#x}"
        for gkey, gv in sorted(st_on["globals"].items()):
            if not gv["pointer"]:
                continue
            g = int(gkey, 16)
            stored = int.from_bytes(pokes[g], "little")
            want = ft._formed_addr_pg(st_on, g)
            assert stored == want, \
                f"{addr_s} pg({g:#x}): {stored:#x} != {want:#x}"
        print(f"{addr_s}: struct stable, addresses replay OK")
    print("site operand forms seen:", dict(sorted(
        forms_seen.items(), key=lambda kv: -kv[1])))
    # targeted form checks
    ft.GI_EXT = True
    for addr_s, want in (("0x0820e358", "rld"),
                         ("0x08241dc0", "garr")):
        rec = next(r for r in POP if r["address"] == addr_s)
        sites = []
        ft.derive(int(addr_s, 16), rec["size"], IMG, sites=sites)
        got = {op[0] for s in sites for op in
               (s.get("lhs"), s.get("rhs"))
               if isinstance(op, tuple)}
        assert want in got, f"{addr_s}: {want} not in {got}"
        print(f"{addr_s}: form {want} present")
    # _operand_form classification
    st = ft.derive(0x0820e358, POP[0]["size"] if False else
                   next(r for r in POP
                        if r["address"] == "0x0820e358")["size"],
                   IMG)
    fields = ft._fields(st)
    _, loc, form = ft._operand_form(
        ("rld", 0x08200000, 0x0820e360, 8, 1, False), st, fields)
    assert loc[0] == "R" and form == "callret-field", (loc, form)
    _, loc, form = ft._operand_form(
        ("fld+", 0, 0, 4), st, fields)
    print("operand_form rld -> R ok; fld+ ->", loc, form)
    print("GI SMOKE OK")


if __name__ == "__main__":
    main()
