#!/usr/bin/env python3
"""Task ML step 1: B2 hub caller-closure census, recomputed fresh
from the current tree + registry + ledger (origin/main state).

Definitions (IT/IT2 discipline, stated in RESULTS-ML):
  * converted record: ledger c_conversion.form in CONVERTED.
  * bindable callee: registry entry exists, named=true, clean_name
    in by_clean_name, clean_name not in ambiguous_clean_names.
  * blocked (B2) record: converted, C form, registry named=true,
    not already migrated (symbol != clean_name), source present,
    whose source references >=1 unbindable callee by ext_ token.
  * hub: an unbindable callee address referenced by >=1 blocked
    record (direct blocked-caller count = yield if named alone).
  * caller closure of a hub: transitive closure of the caller
    relation over ALL converted records with on-disk sources
    (references by ext_<addr> token, by the member's placeholder
    symbol token, or by its clean name token), hub included.
"""
import json, re, sys
from collections import defaultdict, deque
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CONVERTED = {"C-byte", "C-semantic", "C-semantic (out-of-census)"}
EXTTOK = re.compile(r"ext_([0-9a-f]{8})")

led = json.loads((DECOMP / "ledger.json").read_text())
reg = json.loads((DECOMP / "cleanup/name-registry.json").read_text())
entries = reg["entries"]; by_clean = reg["by_clean_name"]
ambig = {d["clean_name"] for d in (reg.get("ambiguous_clean_names") or [])
         if isinstance(d, dict)}

def bindable(addr):
    e = entries.get(addr)
    return bool(e and e["named"] and e["clean_name"] in by_clean
                and e["clean_name"] not in ambig)

# converted population with sources
pop = {}   # addr -> {form, source, named, migrated, symbol, clean_name}
for addr, row in led.items():
    cc = row.get("c_conversion")
    if not isinstance(cc, dict) or cc.get("form") not in CONVERTED:
        continue
    a = addr.lower()
    e = entries.get(a)
    pop[a] = {
        "form": cc["form"], "source": cc.get("source"),
        "named": bool(e and e["named"]),
        "symbol": e["symbol"] if e else None,
        "clean_name": e["clean_name"] if e else None,
        "migrated": bool(e and e["symbol"] == e["clean_name"]),
        "is_rust": str(cc.get("source") or "").endswith(".rs"),
    }

# read sources, extract ext_ callees + token references
src_text = {}
for a, r in pop.items():
    p = DECOMP / r["source"] if r["source"] else None
    r["src_present"] = bool(p and p.exists())
    if r["src_present"]:
        src_text[a] = p.read_text(errors="replace")

ext_callees = {a: {"0x" + h for h in EXTTOK.findall(t)}
               for a, t in src_text.items()}

# B2 blocked set (B1 discipline: C form only)
blocked = {}
for a, r in pop.items():
    if r["is_rust"] or not r["named"] or r["migrated"] or not r["src_present"]:
        continue
    bad = {c for c in ext_callees.get(a, set()) if not bindable(c)}
    if bad:
        blocked[a] = sorted(bad)

hub_direct = defaultdict(list)   # hub -> blocked records it blocks
for a, bads in blocked.items():
    for h in bads:
        hub_direct[h].append(a)

# caller relation over the whole converted population, via an
# inverted token index: caller X references member M if X's
# source contains ext_<M>, M's symbol token, or M's clean_name
# token (whole-token; identifier tokens are maximal \w+ runs).
IDENT = re.compile(r"[A-Za-z_][A-Za-z0-9_]*")
token_owner = {}   # token -> set of member addrs (symbol/clean_name)
for a, r in pop.items():
    for t in (r["symbol"], r["clean_name"]):
        if t:
            token_owner.setdefault(t, set()).add(a)

callers_of = defaultdict(set)   # member -> direct callers (converted pop)
for x, t in src_text.items():
    for m in ext_callees[x]:
        if m != x and m in pop:
            callers_of[m].add(x)
    for tok in set(IDENT.findall(t)):
        for m in token_owner.get(tok, ()):
            if m != x:
                callers_of[m].add(x)

def closure(hub):
    seen = {hub}; dq = deque([hub])
    while dq:
        m = dq.popleft()
        for c in callers_of.get(m, ()):
            if c not in seen:
                seen.add(c); dq.append(c)
    return seen

hub_rows = []
for h, recs in sorted(hub_direct.items(), key=lambda kv: -len(kv[1])):
    cl = closure(h)
    unblocks_alone = [a for a in recs if blocked[a] == [h]]
    hub_rows.append({
        "hub": h,
        "hub_named": pop.get(h, {}).get("named"),
        "hub_form": pop.get(h, {}).get("form"),
        "hub_in_population": h in pop,
        "direct_blocked_callers": len(recs),
        "unblocks_alone": len(unblocks_alone),
        "closure_size": len(cl),
        "closure_c": sum(1 for a in cl
                         if not pop.get(a, {}).get("is_rust", True)),
        "closure_rust": sum(1 for a in cl
                            if pop.get(a, {}).get("is_rust")),
        "closure_not_converted": sum(1 for a in cl if a not in pop),
        "closure_named_unmigrated_c": sum(
            1 for a in cl if a in pop and not pop[a]["is_rust"]
            and pop[a]["named"] and not pop[a]["migrated"]),
        "closure": sorted(cl),
    })

out = {
    "population": {
        "converted": len(pop),
        "named": sum(1 for r in pop.values() if r["named"]),
        "migrated": sum(1 for r in pop.values() if r["migrated"]),
    },
    "b2_blocked_records": len(blocked),
    "b2_blocked_detail": {a: blocked[a] for a in sorted(blocked)},
    "hub_count": len(hub_rows),
    "hubs": hub_rows,
    "blocked_by_n_hubs": dict(sorted(
        {str(n): sum(1 for b in blocked.values() if len(b) == n)
         for n in {len(b) for b in blocked.values()}}.items(),
        key=lambda kv: int(kv[0]))),
}
(HERE / "ml-census.json").write_text(json.dumps(out, indent=1, sort_keys=True))
print(f"converted={len(pop)} blocked(B2,C-discipline)={len(blocked)} hubs={len(hub_rows)}")
print("blocked by #hubs:", out["blocked_by_n_hubs"])
for r in hub_rows:
    print(f'{r["hub"]} direct={r["direct_blocked_callers"]:3d} alone={r["unblocks_alone"]:3d} '
          f'closure={r["closure_size"]:4d} (C={r["closure_c"]}, named-unmig-C in closure={r["closure_named_unmigrated_c"]})')
