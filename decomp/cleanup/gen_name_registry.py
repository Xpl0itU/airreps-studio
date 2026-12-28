#!/usr/bin/env python3
"""gen_name_registry — build decomp/cleanup/name-registry.json.

Task IT (2026-12-28): the maintainer directed clean names with
no addresses. The chain used to read addresses out of symbol
text (gi_formed's derivation, cprobe/ft_formed's ext_<addr>
binding rule); the registry replaces that: clean name <->
address <-> source path for every converted S865 record in
the main ledger (C-byte / C-semantic rows; the boot-region
ledger is a separate track and is not covered).

Per record the registry carries the entry symbol its source
actually defines (extracted by a tolerant definition scan —
the tree holds gen_band renders, hand-written module sources
and evidence-named files with real vendor signatures), and
the symbol's clean name:

  * descriptive symbols (Task IS / IR names, names.json
    pattern names, bare evidence names) strip their
    __<addr8> suffix; a rename-map evidence/pattern name is
    the fallback source for the base name;
  * collisions resolve deterministically: base name, then
    base + subsystem (first path component under src/), then
    a numeric suffix in address order (last resort, counted
    in the census);
  * ASSIGNED NAMES ARE STATEFUL (Task LK, 2026-12-28): a
    clean name once written to the registry is carried for
    its address on every later regeneration, as long as the
    record's current symbol still derives from the same
    name family. Task IT2 proved the stateless rule unsafe:
    deriving a migrated symbol's base from its clean name
    makes the symbol leave its collision group, the group
    renumbers its survivors, and a survivor inherits the
    migrated name (generation then fails on the duplicate).
    With carried names, a member leaving a group — by
    migration, Rust port or reclassification — can never
    renumber the survivors. A trailing numeric suffix is
    stripped when deriving a fresh symbol's family root
    (only when the stripped prefix is another symbol's
    base), so a migrated numeric name rejoins its group at
    its own position instead of founding a singleton group.
    Fresh symbols (new addresses, genuinely renamed bases)
    are assigned around the carried names and can never
    take one; a state inconsistency (one symbol's rows
    carrying two different names) FAILS generation;
  * records with no evidence name keep their current symbol
    as the registry placeholder, flagged named=false — the
    registry still resolves them, and a later naming pass
    can rename them without breaking resolution;
  * rows sharing one source file (shared-body / unit rows)
    share that file's entry symbol and its clean name; the
    by_clean_name index records the symbol's defining
    address, and a clean name defined at more than one
    address is flagged ambiguous (binding resolution must
    refuse it, never guess).

Generation FAILS (nonzero exit, nothing written) on: an
entry symbol that cannot be extracted from an existing
source, a duplicate clean name across distinct symbols, or
a clean name that is not a plain lowercase snake identifier.
Ledger rows whose source file is absent on disk (sources
removed by in-flight tranches whose ledger repoint has not
been integrated yet) are skipped and listed in the census —
they resolve through the chain's legacy text derivation
until they land. Deterministic output: entries sorted by
address, disambiguation in address order.

Usage: gen_name_registry.py [--census <path>]
"""
import json
import re
import sys
from collections import Counter, defaultdict
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent
LEDGER = DECOMP / "ledger.json"
RENAME_MAP = HERE / "rename-map-s865.json"
OUT = HERE / "name-registry.json"

CONVERTED = {"C-byte", "C-semantic", "C-semantic (out-of-census)"}
HEX = r"[0-9a-f]{8}"
ADDR_SHAPED = re.compile(r"(?:fn|func|app_fn)_(?:" + HEX + r")$")
DEF_RE = re.compile(
    r"([A-Za-z_][\w\s\*.]*?)\s*\(([^()]*(?:\([^()]*\)[^()]*)*)\)"
    r"\s*\{")
KEYWORDS = {"if", "while", "for", "switch", "return", "sizeof"}


def strip_comments_strings(text):
    text = re.sub(r"/\*.*?\*/", " ", text, flags=re.S)
    text = re.sub(r"//[^\n]*", " ", text)
    text = re.sub(r'"(?:\\.|[^"\\])*"', '""', text)
    text = re.sub(r"'(?:\\.|[^'\\])'", "' '", text)
    return text


def definitions(text):
    """Top-level function definitions: [(name, is_static)]."""
    clean = strip_comments_strings(text)
    depths = [0] * (len(clean) + 1)
    d = 0
    for i, ch in enumerate(clean):
        depths[i] = d
        if ch == "{":
            d += 1
        elif ch == "}":
            d -= 1
    out = []
    for m in DEF_RE.finditer(clean):
        if depths[m.start()] != 0:
            continue
        head = m.group(1).split()
        if len(head) < 2:
            continue
        name = head[-1].lstrip("*")
        if name in KEYWORDS or not re.fullmatch(r"[A-Za-z_][\w.]*",
                                                name):
            continue
        # `static` may sit before an __attribute__((...)) the
        # head pattern cannot span; look back to the previous
        # statement boundary.
        seg_start = max(clean.rfind(";", 0, m.start()),
                        clean.rfind("}", 0, m.start())) + 1
        is_static = "static" in head[:-1] or \
            "static" in clean[seg_start:m.start()].split()
        out.append((name, is_static))
    return out


def extract_symbol_c(text, addr_hex, stem, map_ent):
    defs = definitions(text)
    if not defs:
        return None, None
    nonstatic = [n for n, s in defs if not s] or [n for n, _ in defs]
    # 1. a definition carrying this record's address
    for n in nonstatic:
        if addr_hex in n:
            return n, "addr-name"
    # 2. a definition named by the file stem
    for n in nonstatic:
        if stem == n or stem.startswith(n + "__") \
                or stem.startswith(n + "_alt") or n in stem:
            return n, "file-stem"
    # 3. the rename map's name for this record
    if map_ent:
        for cand in (map_ent.get("current_symbol"),
                     map_ent.get("proposed_name")):
            if cand and cand in nonstatic:
                return cand, "map-name"
            if cand:
                base = strip_suffix(cand, addr_hex)
                if base in nonstatic:
                    return base, "map-name"
    # 4. sole non-static definition
    if len(nonstatic) == 1:
        return nonstatic[0], "sole-definition"
    return None, None


def extract_symbol_rs(text):
    m = re.search(r"pub extern \"C\" fn (\w+)\s*\(", text)
    return (m.group(1), "rs-entry") if m else (None, None)


def strip_suffix(name, addr_hex):
    for suf in ("__" + addr_hex, "_" + addr_hex):
        if name.endswith(suf):
            return name[: -len(suf)]
    return name


def derive_base(symbol, def_addr, rmap):
    """(base, basis) for one symbol: its own text with the
    address suffix stripped, else the rename map's
    evidence/pattern name for the defining record."""
    base, basis = None, None
    if not ADDR_SHAPED.fullmatch(symbol):
        stripped = strip_suffix(
            symbol, def_addr[2:] if def_addr else "")
        if stripped and not ADDR_SHAPED.fullmatch(stripped) \
                and re.fullmatch(r"[a-z_][a-z0-9_]*", stripped):
            base, basis = stripped, "symbol"
    if base is None and def_addr is not None:
        ent = rmap.get(def_addr)
        if ent and ent.get("basis_class") in ("evidence",
                                              "pattern"):
            cand = strip_suffix(ent["proposed_name"],
                                def_addr[2:])
            if cand and not ADDR_SHAPED.fullmatch(cand) \
                    and re.fullmatch(r"[a-z_][a-z0-9_]*", cand):
                base, basis = cand, "map-" + ent["basis_class"]
    return base, basis


def root_and_claimed(base, all_bases):
    """Family root of a base name, plus the numeric suffix
    it claims, if any. A trailing _<digits> is a
    disambiguator (not part of the name) only when the
    stripped prefix is another symbol's base in the same
    population — a genuinely numeric name with no family
    present keeps its full text as its root."""
    m = re.fullmatch(r"(.+)_([0-9]+)", base)
    if m and m.group(1) in all_bases and m.group(1) != base:
        return m.group(1), int(m.group(2))
    return base, None


def assign_clean_names(rows, sym_info, previous):
    """Assign every symbol its clean name. `previous` maps
    address -> clean name from the registry as last written
    ({} on a first-ever generation). Returns (disamb census
    Counter over entry labels, conflicts, carried_count):
    conflicts lists (clean_name, symbol, symbol) triples
    the caller must refuse on.

    Carried names are assigned first and occupy their
    names; fresh symbols are assigned around them."""
    disamb = Counter()
    conflicts = []
    carried_count = 0
    all_bases = {i["base"] for i in sym_info.values()
                 if i["base"] is not None}
    for info in sym_info.values():
        if info["base"] is not None:
            info["root"], info["claimed"] = root_and_claimed(
                info["base"], all_bases)
        else:
            info["root"], info["claimed"] = None, None
    family_size = Counter(i["root"] for i in sym_info.values()
                          if i["base"] is not None)

    def shape_label(info):
        """The disambiguation label a name's own shape
        implies — used for carried names so the label is a
        property of the name, not of the run that assigned
        it (regeneration stays byte-idempotent)."""
        cn, root = info["clean_name"], info["root"]
        sub = rows[info["rows"][0]]["subsystem"]
        stem = f"{root}_{sub}"
        if cn == stem:
            return "subsystem"
        if cn == root:
            return "clean" if family_size[root] == 1 \
                else "numeric"
        for pre in (stem, root):
            if cn.startswith(pre + "_") and \
                    cn[len(pre) + 1:].isdigit():
                return "numeric"
        return "subsystem"

    occupied = {}
    # 1. carried names: one per symbol, from the previous
    # registry entries of the symbol's own rows, kept while
    # the symbol still derives from the same name family.
    for symbol, info in sym_info.items():
        prev = {previous[a] for a in info["rows"]
                if a in previous}
        if not prev or info["base"] is None:
            continue
        if len(prev) > 1:
            conflicts.append(("<inconsistent-state>", symbol,
                              sorted(prev)))
            continue
        carried = prev.pop()
        fam = info["root"]
        if not (carried == fam or
                carried.startswith(fam + "_")):
            continue
        if carried in occupied:
            conflicts.append((carried, occupied[carried],
                              symbol))
            continue
        info["clean_name"] = carried
        info["disambiguation"] = shape_label(info)
        occupied[carried] = symbol
        disamb[info["disambiguation"]] += 1
        carried_count += 1

    # 2. fresh symbols, grouped by family root. A symbol
    # whose base already carries its numeric disambiguator
    # (a migrated name seen without state for its address)
    # reclaims that exact name when it is free.
    all_by_root = defaultdict(list)
    for symbol, info in sym_info.items():
        if info["base"] is not None:
            all_by_root[info["root"]].append(symbol)
    groups = defaultdict(list)
    for symbol, info in sym_info.items():
        if info["base"] is not None and \
                "clean_name" not in info:
            groups[info["root"]].append(symbol)

    def cascade(members, stem, group_size):
        n = 1
        for s in members:
            while True:
                name = stem if n == 1 else f"{stem}_{n}"
                n += 1
                if name not in occupied:
                    break
            sym_info[s]["clean_name"] = name
            sym_info[s]["disambiguation"] = \
                "clean" if name == stem and n == 2 and \
                group_size == 1 else "numeric"
            occupied[name] = s
            disamb[sym_info[s]["disambiguation"]] += 1

    for root, symbols in groups.items():
        symbols.sort(key=lambda s: sym_info[s]
                     ["defining_address"]
                     or sym_info[s]["rows"][0])
        pool = []
        for s in symbols:
            info = sym_info[s]
            if info["claimed"] is not None and \
                    info["base"] not in occupied:
                info["clean_name"] = info["base"]
                info["disambiguation"] = "numeric"
                occupied[info["base"]] = s
                disamb["numeric"] += 1
            else:
                pool.append(s)
        if not pool:
            continue
        # naming style follows the WHOLE family (carried
        # members included): one subsystem -> numeric
        # cascade on the root, continuing past carried
        # names; several -> a cascade per subsystem.
        all_subs = {f"{root}_"
                    f"{rows[sym_info[s]['rows'][0]]['subsystem']}"
                    for s in all_by_root[root]}
        if len(all_subs) == 1:
            cascade(pool, root, len(all_by_root[root]))
        else:
            subs = {}
            for s in pool:
                sub = rows[sym_info[s]["rows"][0]]["subsystem"]
                subs.setdefault(f"{root}_{sub}", []).append(s)
            for cand, members in subs.items():
                cascade(members, cand, len(all_by_root[root]))
                # first holder of a subgroup stem is the
                # subsystem disambiguation, not numeric
                first = members[0]
                if sym_info[first]["clean_name"] == cand:
                    sym_info[first]["disambiguation"] = \
                        "subsystem"
                    disamb["numeric"] -= 1
                    disamb["subsystem"] += 1
    for symbol, info in sym_info.items():
        if info["base"] is None and "clean_name" not in info:
            info["clean_name"] = symbol
            info["disambiguation"] = "placeholder"
            if symbol in occupied:
                conflicts.append((symbol, occupied[symbol],
                                  symbol))
            occupied[symbol] = symbol
    # duplicate sweep over the final assignment
    seen = {}
    for symbol, info in sym_info.items():
        cn = info.get("clean_name")
        if cn is None:
            conflicts.append(("<unassigned>", symbol, ""))
        elif cn in seen and seen[cn] != symbol:
            conflicts.append((cn, seen[cn], symbol))
        else:
            seen[cn] = symbol
    return disamb, conflicts, carried_count


def main():
    census_path = None
    if "--census" in sys.argv:
        census_path = sys.argv[sys.argv.index("--census") + 1]
    # --ledger <path>: read an overlay ledger instead of the
    # tree ledger. Used at migration staging time, when sources
    # have been renamed in the tree but the ledger repoint is
    # still a pending restatement payload: the overlay is the
    # ledger with the payload's source paths applied, so the
    # generated registry describes the post-integration state.
    ledger_path = LEDGER
    if "--ledger" in sys.argv:
        ledger_path = Path(sys.argv[sys.argv.index("--ledger") + 1])

    led = json.loads(ledger_path.read_text())
    rmap = {e["address"].lower(): e
            for e in json.loads(RENAME_MAP.read_text())["entries"]}

    rows = {}
    problems = []
    missing = []
    extract_how = Counter()
    for addr_s, row in sorted(led.items()):
        cc = row.get("c_conversion")
        if not isinstance(cc, dict) or cc.get("form") not in CONVERTED:
            continue
        addr_s = addr_s.lower()
        addr_hex = addr_s[2:]
        src_rel = cc.get("source")
        if not src_rel:
            problems.append(f"{addr_s}: no source in ledger")
            continue
        path = DECOMP / src_rel
        if not path.exists():
            missing.append({"address": addr_s, "source": src_rel,
                            "by": cc.get("by")})
            continue
        text = path.read_text(errors="ignore")
        if src_rel.endswith(".rs"):
            symbol, how = extract_symbol_rs(text)
        else:
            symbol, how = extract_symbol_c(
                text, addr_hex, Path(src_rel).stem,
                rmap.get(addr_s))
        if symbol is None:
            problems.append(f"{addr_s}: no entry symbol in {src_rel}")
            continue
        extract_how[how] += 1
        subsystem = src_rel.split("/")[1] if "/" in src_rel else ""
        rows[addr_s] = {"symbol": symbol, "source": src_rel,
                        "subsystem": subsystem}

    if problems:
        print("GENERATION FAILED — unresolved rows:")
        for p in problems:
            print(" ", p)
        return 1

    # Base names are a property of the SYMBOL: rows sharing a
    # source file share its entry symbol and clean name.
    by_symbol = defaultdict(list)
    for addr_s, r in rows.items():
        by_symbol[r["symbol"]].append(addr_s)
    sym_info = {}
    for symbol, addrs in by_symbol.items():
        addrs.sort()
        m = re.search(r"(" + HEX + r")$", symbol)
        def_addr = ("0x" + m.group(1)) if m else None
        if def_addr not in addrs:
            def_addr = addrs[0] if len(addrs) == 1 else None
        base, basis = derive_base(symbol, def_addr, rmap)
        sym_info[symbol] = {"base": base, "basis": basis,
                            "defining_address": def_addr,
                            "rows": addrs}

    # Carried state: the registry as last written. Names in
    # it are kept for their addresses (see the header);
    # without it (first generation) every name is fresh.
    previous = {}
    if OUT.exists():
        prev_doc = json.loads(OUT.read_text())
        previous = {a: e["clean_name"] for a, e in
                    prev_doc["entries"].items()}
    disamb, conflicts, carried_count = assign_clean_names(
        rows, sym_info, previous)
    if conflicts:
        print("GENERATION FAILED — name assignment "
              "conflicts:")
        for cn, s1, s2 in conflicts:
            print(f"  {cn}: {s1} vs {s2}")
        return 1

    # Validation: shape of every assigned clean name.
    for symbol, info in sorted(sym_info.items()):
        cn = info["clean_name"]
        if info["base"] is not None and not re.fullmatch(
                r"[a-z_][a-z0-9_]*", cn):
            print(f"GENERATION FAILED — clean name {cn} "
                  f"(symbol {symbol}) is not a lowercase "
                  f"snake identifier")
            return 1

    entries = {}
    for addr_s, r in sorted(rows.items()):
        info = sym_info[r["symbol"]]
        entries[addr_s] = {
            "clean_name": info["clean_name"],
            "symbol": r["symbol"],
            "source": r["source"],
            "named": info["base"] is not None,
            "basis": info["basis"],
            "disambiguation": info["disambiguation"],
        }
    by_clean = {}
    ambiguous = []
    for symbol, info in sorted(sym_info.items()):
        if info["base"] is None:
            continue
        if info["defining_address"] is None:
            ambiguous.append({"clean_name": info["clean_name"],
                              "symbol": symbol,
                              "rows": info["rows"]})
        else:
            by_clean[info["clean_name"]] = info["defining_address"]
    doc = {
        "model": "S865",
        "generated": "decomp/cleanup/gen_name_registry.py "
                     "(Task IT, 2026-12-28; carried-name "
                     "state Task LK, 2026-12-28)",
        "count": len(entries),
        "entries": entries,
        "by_clean_name": by_clean,
        "ambiguous_clean_names": ambiguous,
    }
    OUT.write_text(json.dumps(doc, indent=1, sort_keys=True) + "\n")

    # collision groups over family roots, for the census
    root_groups = defaultdict(list)
    for symbol, info in sym_info.items():
        if info["base"] is not None:
            root_groups[info["root"]].append(symbol)
    named_rows = sum(1 for r in entries.values() if r["named"])
    census = {
        "total_rows": len(entries),
        "named_rows": named_rows,
        "unnamed_placeholder_rows": len(entries) - named_rows,
        "distinct_symbols": len(sym_info),
        "named_symbols": sum(1 for i in sym_info.values()
                             if i["base"] is not None),
        "collision_groups": sum(1 for g in root_groups.values()
                                if len(g) > 1),
        "symbols_in_collision_groups": sum(
            len(g) for g in root_groups.values() if len(g) > 1),
        "disambiguation": dict(disamb),
        "carried_names": carried_count,
        "ambiguous_clean_names": ambiguous,
        "missing_source_rows": missing,
        "extract_how": dict(extract_how),
    }
    print(json.dumps(census, indent=1))
    if census_path:
        full = dict(census)
        full["collision_detail"] = {
            base: [{"symbol": s,
                    "clean_name": sym_info[s]["clean_name"],
                    "disambiguation":
                        sym_info[s]["disambiguation"],
                    "defining_address":
                        sym_info[s]["defining_address"],
                    "rows": sym_info[s]["rows"]}
                   for s in sorted(members)]
            for base, members in sorted(root_groups.items())
            if len(members) > 1}
        Path(census_path).write_text(
            json.dumps(full, indent=1, sort_keys=True) + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(main())
