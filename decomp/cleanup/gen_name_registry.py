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
        sym_info[symbol] = {"base": base, "basis": basis,
                            "defining_address": def_addr,
                            "rows": addrs}

    # Collision resolution over distinct symbols, in
    # defining-address order: base, base_subsystem, numeric.
    groups = defaultdict(list)
    for symbol, info in sym_info.items():
        if info["base"] is not None:
            groups[info["base"]].append(symbol)
    disamb = Counter()
    for base, symbols in groups.items():
        symbols.sort(key=lambda s: sym_info[s]["defining_address"]
                     or sym_info[s]["rows"][0])
        if len(symbols) == 1:
            sym_info[symbols[0]]["clean_name"] = base
            sym_info[symbols[0]]["disambiguation"] = "clean"
            disamb["clean"] += 1
            continue
        subs = {}
        for s in symbols:
            sub = rows[sym_info[s]["rows"][0]]["subsystem"]
            subs.setdefault(f"{base}_{sub}", []).append(s)
        if len(subs) == 1:
            # every member shares one subsystem: the subsystem
            # word cannot disambiguate — numeric on the base.
            members = next(iter(subs.values()))
            for i, s in enumerate(members):
                sym_info[s]["clean_name"] = \
                    base if i == 0 else f"{base}_{i + 1}"
                sym_info[s]["disambiguation"] = "numeric"
                disamb["numeric"] += 1
            continue
        for cand, members in subs.items():
            for i, s in enumerate(members):
                if i == 0:
                    sym_info[s]["clean_name"] = cand
                    sym_info[s]["disambiguation"] = "subsystem"
                    disamb["subsystem"] += 1
                else:
                    sym_info[s]["clean_name"] = f"{cand}_{i + 1}"
                    sym_info[s]["disambiguation"] = "numeric"
                    disamb["numeric"] += 1
    for symbol, info in sym_info.items():
        if info["base"] is None:
            info["clean_name"] = symbol
            info["disambiguation"] = "placeholder"

    # Validation: one clean name per distinct symbol; shape.
    seen = {}
    for symbol, info in sorted(sym_info.items()):
        cn = info["clean_name"]
        if cn in seen:
            print(f"GENERATION FAILED — duplicate clean name "
                  f"{cn}: symbols {seen[cn]} and {symbol}")
            return 1
        seen[cn] = symbol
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
                     "(Task IT, 2026-12-28)",
        "count": len(entries),
        "entries": entries,
        "by_clean_name": by_clean,
        "ambiguous_clean_names": ambiguous,
    }
    OUT.write_text(json.dumps(doc, indent=1, sort_keys=True) + "\n")

    named_rows = sum(1 for r in entries.values() if r["named"])
    census = {
        "total_rows": len(entries),
        "named_rows": named_rows,
        "unnamed_placeholder_rows": len(entries) - named_rows,
        "distinct_symbols": len(sym_info),
        "named_symbols": sum(1 for i in sym_info.values()
                             if i["base"] is not None),
        "collision_groups": sum(1 for g in groups.values()
                                if len(g) > 1),
        "symbols_in_collision_groups": sum(
            len(g) for g in groups.values() if len(g) > 1),
        "disambiguation": dict(disamb),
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
            for base, members in sorted(groups.items())
            if len(members) > 1}
        Path(census_path).write_text(
            json.dumps(full, indent=1, sort_keys=True) + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(main())
