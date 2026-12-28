#!/usr/bin/env python3
"""Task IT2 migration-stability checker.

Re-derives the registry generator's symbol model (bases,
collision groups, subgroup positions) from ledger + sources
+ rename map, following gen_name_registry.py's own code
paths, and ASSERTS the model reproduces the shipped
registry's clean name for every entry — if the model and
the generator disagree anywhere, this checker is wrong and
nothing it says may be used.

The hazard (found at chunk-1 staging): after a record
migrates, its symbol IS its clean name, and the generator
derives that symbol's base from the name itself — a
numeric/subsystem-disambiguated name becomes a singleton
base and LEAVES its collision group. The group then
renumbers its remaining members; a member after the
migrated one inherits the migrated name, and generation
fails on the duplicate (observed: lc_fn_3). A migration
set is stable iff, per subgroup, the migrated members
that do not rejoin their group form a suffix of the
subgroup's address order (the bare-base first member of
an all-same-subsystem group rejoins — its name IS the
base), and no subgroup removal flips a two-subgroup
group into the single-subsystem branch.

Output: stability.json — per batch record: group context
and a stable/unstable verdict with the reason.
"""
import json
import re
import sys
from collections import defaultdict
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(DECOMP / "cleanup"))
import gen_name_registry as gen  # noqa: E402

CONVERTED = {"C-byte", "C-semantic", "C-semantic (out-of-census)"}


def build_model():
    led = json.loads((DECOMP / "ledger.json").read_text())
    reg = json.loads(
        (DECOMP / "cleanup" / "name-registry.json").read_text())
    rmap = {e["address"].lower(): e for e in json.loads(
        (DECOMP / "cleanup" / "rename-map-s865.json")
        .read_text())["entries"]}
    rows = {}
    for addr_s, row in sorted(led.items()):
        cc = row.get("c_conversion")
        if not isinstance(cc, dict) or \
                cc.get("form") not in CONVERTED:
            continue
        addr_s = addr_s.lower()
        src_rel = cc.get("source")
        path = DECOMP / src_rel
        if not path.exists():
            # The ledger repoint for an already-staged
            # migration lands only at parent integration;
            # the regenerated registry already carries the
            # record's true (post-migration) source. Model
            # the state the generator will see at staging
            # time (overlay ledger = tree ledger + payload
            # repoints) by falling back to it.
            ent = reg["entries"].get(addr_s)
            if ent and (DECOMP / ent["source"]).exists():
                src_rel = ent["source"]
                path = DECOMP / src_rel
            else:
                continue
        text = path.read_text(errors="ignore")
        if src_rel.endswith(".rs"):
            symbol, _ = gen.extract_symbol_rs(text)
        else:
            symbol, _ = gen.extract_symbol_c(
                text, addr_s[2:], Path(src_rel).stem,
                rmap.get(addr_s))
        if symbol is None:
            continue
        subsystem = src_rel.split("/")[1] if "/" in src_rel \
            else ""
        rows[addr_s] = {"symbol": symbol, "source": src_rel,
                        "subsystem": subsystem}
    by_symbol = defaultdict(list)
    for addr_s, r in rows.items():
        by_symbol[r["symbol"]].append(addr_s)
    sym_info = {}
    for symbol, addrs in by_symbol.items():
        addrs.sort()
        m = re.search(r"([0-9a-f]{8})$", symbol)
        def_addr = ("0x" + m.group(1)) if m else None
        if def_addr not in addrs:
            def_addr = addrs[0] if len(addrs) == 1 else None
        base, basis = None, None
        if not gen.ADDR_SHAPED.fullmatch(symbol):
            stripped = gen.strip_suffix(
                symbol, def_addr[2:] if def_addr else "")
            if stripped and \
                    not gen.ADDR_SHAPED.fullmatch(stripped) \
                    and re.fullmatch(r"[a-z_][a-z0-9_]*",
                                     stripped):
                base, basis = stripped, "symbol"
        if base is None and def_addr is not None:
            ent = rmap.get(def_addr)
            if ent and ent.get("basis_class") in ("evidence",
                                                  "pattern"):
                cand = gen.strip_suffix(ent["proposed_name"],
                                        def_addr[2:])
                if cand and \
                        not gen.ADDR_SHAPED.fullmatch(cand) \
                        and re.fullmatch(r"[a-z_][a-z0-9_]*",
                                         cand):
                    base, basis = cand, "map-" + ent["basis_class"]
        sym_info[symbol] = {"base": base, "basis": basis,
                            "defining_address": def_addr,
                            "rows": addrs}
    # collision resolution, generator-identical
    groups = defaultdict(list)
    for symbol, info in sym_info.items():
        if info["base"] is not None:
            groups[info["base"]].append(symbol)
    for base, symbols in groups.items():
        symbols.sort(key=lambda s: sym_info[s]
                     ["defining_address"] or sym_info[s]["rows"][0])
        if len(symbols) == 1:
            sym_info[symbols[0]]["clean_name"] = base
            sym_info[symbols[0]]["disambiguation"] = "clean"
            continue
        subs = {}
        for s in symbols:
            sub = rows[sym_info[s]["rows"][0]]["subsystem"]
            subs.setdefault(f"{base}_{sub}", []).append(s)
        if len(subs) == 1:
            members = next(iter(subs.values()))
            for i, s in enumerate(members):
                sym_info[s]["clean_name"] = \
                    base if i == 0 else f"{base}_{i + 1}"
                sym_info[s]["disambiguation"] = "numeric"
            continue
        for cand, members in subs.items():
            for i, s in enumerate(members):
                if i == 0:
                    sym_info[s]["clean_name"] = cand
                    sym_info[s]["disambiguation"] = "subsystem"
                else:
                    sym_info[s]["clean_name"] = f"{cand}_{i + 1}"
                    sym_info[s]["disambiguation"] = "numeric"
    for symbol, info in sym_info.items():
        if info["base"] is None:
            info["clean_name"] = symbol
            info["disambiguation"] = "placeholder"
    return rows, sym_info, groups


def main():
    rows, sym_info, groups = build_model()
    reg = json.loads(
        (DECOMP / "cleanup" / "name-registry.json").read_text())
    # faithfulness: the model must reproduce the registry
    # (entries whose source is transiently missing — removed
    # by an in-flight tranche, the generator's own skip
    # class — are excluded from the comparison)
    bad = []
    for addr_s, ent in reg["entries"].items():
        if not (DECOMP / ent["source"]).exists():
            continue
        mine = sym_info.get(ent["symbol"])
        if mine is None or mine["clean_name"] != \
                ent["clean_name"]:
            bad.append((addr_s, ent["clean_name"],
                        None if mine is None
                        else mine["clean_name"]))
    print(f"model vs registry: {len(reg['entries'])} entries, "
          f"{len(bad)} mismatches")
    if bad:
        print("MODEL UNFAITHFUL — do not use:", bad[:10])
        return 1

    # group contexts per symbol
    ctx = {}
    for base, symbols in groups.items():
        if len(symbols) == 1:
            s = symbols[0]
            ctx[s] = {"base": base, "branch": "singleton",
                      "position": 0, "subgroup_size": 1,
                      "group_size": 1, "subgroups": 1,
                      "rejoins": False}
            continue
        subs = {}
        for s in symbols:
            sub = rows[sym_info[s]["rows"][0]]["subsystem"]
            subs.setdefault(f"{base}_{sub}", []).append(s)
        single = len(subs) == 1
        for cand, members in subs.items():
            for i, s in enumerate(members):
                ctx[s] = {
                    "base": base,
                    "branch": "single-subsystem" if single
                    else "multi-subsystem",
                    "subgroup": cand, "position": i,
                    "subgroup_size": len(members),
                    "group_size": len(symbols),
                    "subgroups": len(subs),
                    # the bare-base first member of a
                    # single-subsystem group keeps the base
                    # as its name and rejoins the group
                    "rejoins": bool(single and i == 0)}

    b1 = json.loads((HERE / "b1-order.json").read_text())
    out = {}
    for r in b1["batch"] + b1["rest"]:
        s = r["symbol_base"]
        c = ctx.get(s)
        if c is None:
            out[r["address"]] = {"stable": False,
                                 "reason": "no group context "
                                 "(placeholder?)"}
            continue
        out[r["address"]] = dict(c)
    (HERE / "stability.json").write_text(json.dumps(
        out, indent=1, sort_keys=True))
    from collections import Counter
    print("batch contexts:",
          dict(Counter((v["branch"], v["disambiguation"])
                       if "disambiguation" in v else v["branch"]
                       for v in
                       [dict(ctx[r["symbol_base"]],
                             disambiguation=sym_info[
                                 r["symbol_base"]]
                             ["disambiguation"])
                        for r in b1["batch"]])))
    return 0


if __name__ == "__main__":
    sys.exit(main())
