#!/usr/bin/env python3
"""Task ML census refinement: widen the blocked test to token
references (a direct fn_<addr>/symbol-token reference to an
unbindable entry blocks a variant exactly as an ext_ token does:
make_variants2 leaves it as an address-shaped leftover), and add
per-hub total direct callers + closure-size distribution."""
import json, re
from collections import defaultdict, deque
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CONVERTED = {"C-byte", "C-semantic", "C-semantic (out-of-census)"}
EXTTOK = re.compile(r"ext_([0-9a-f]{8})")
IDENT = re.compile(r"[A-Za-z_][A-Za-z0-9_]*")

led = json.loads((DECOMP / "ledger.json").read_text())
reg = json.loads((DECOMP / "cleanup/name-registry.json").read_text())
entries = reg["entries"]; by_clean = reg["by_clean_name"]
ambig = {d["clean_name"] for d in (reg.get("ambiguous_clean_names") or [])
         if isinstance(d, dict)}

def bindable(addr):
    e = entries.get(addr)
    return bool(e and e["named"] and e["clean_name"] in by_clean
                and e["clean_name"] not in ambig)

pop = {}
for addr, row in led.items():
    cc = row.get("c_conversion")
    if not isinstance(cc, dict) or cc.get("form") not in CONVERTED:
        continue
    a = addr.lower(); e = entries.get(a)
    pop[a] = {"form": cc["form"], "source": cc.get("source"),
              "named": bool(e and e["named"]),
              "symbol": e["symbol"] if e else None,
              "clean_name": e["clean_name"] if e else None,
              "migrated": bool(e and e["symbol"] == e["clean_name"]),
              "is_rust": str(cc.get("source") or "").endswith(".rs")}

src_text = {}
for a, r in pop.items():
    p = DECOMP / r["source"] if r["source"] else None
    r["src_present"] = bool(p and p.exists())
    if r["src_present"]:
        src_text[a] = p.read_text(errors="replace")

token_owner = {}
for a, r in pop.items():
    for t in (r["symbol"], r["clean_name"]):
        if t: token_owner.setdefault(t, set()).add(a)
# also placeholder-style tokens for entries NOT in pop (asm callees etc.)
for a, e in entries.items():
    for t in (e["symbol"], e["clean_name"]):
        if t: token_owner.setdefault(t, set()).add(a)

refd = {}   # addr -> set of referenced entry addrs (ext_ + token)
callers_of = defaultdict(set)
for x, t in src_text.items():
    refs = {"0x" + h for h in EXTTOK.findall(t)}
    for tok in set(IDENT.findall(t)):
        refs |= token_owner.get(tok, set())
    refs.discard(x)
    refd[x] = refs
    for m in refs:
        callers_of[m].add(x)

def unbind(a):
    return not bindable(a)

blocked, blocked_ext_only = {}, {}
for a, r in pop.items():
    if r["is_rust"] or not r["named"] or r["migrated"] or not r["src_present"]:
        continue
    bad = sorted(c for c in refd.get(a, set()) if unbind(c))
    bad_ext = sorted(c for c in
                     {"0x" + h for h in EXTTOK.findall(src_text[a])}
                     if unbind(c))
    if bad: blocked[a] = bad
    if bad_ext: blocked_ext_only[a] = bad_ext

hub_direct = defaultdict(list)
for a, bads in blocked.items():
    for h in bads: hub_direct[h].append(a)

def closure(hub):
    seen = {hub}; dq = deque([hub])
    while dq:
        m = dq.popleft()
        for c in callers_of.get(m, ()):
            if c not in seen: seen.add(c); dq.append(c)
    return seen

rows = []
for h, recs in hub_direct.items():
    cl = closure(h)
    rows.append({"hub": h,
                 "hub_named": entries.get(h, {}).get("named"),
                 "direct_blocked": len(recs),
                 "direct_callers_total": len(callers_of.get(h, ())),
                 "alone": sum(1 for a in recs if blocked[a] == [h]),
                 "closure": len(cl),
                 "closure_members": sorted(cl),
                 "closure_migratable": sum(
                     1 for a in cl if a in pop and not pop[a]["is_rust"]
                     and pop[a]["named"] and not pop[a]["migrated"])})
rows.sort(key=lambda r: -r["direct_blocked"])

sizes = sorted(r["closure"] for r in rows)
def bucket(n):
    for b in (1, 5, 10, 20, 40, 60, 100, 200, 500, 1000, 10**9):
        if n <= b: return f"<={b}"
dist = defaultdict(int)
for s in sizes: dist[bucket(s)] += 1

out = {"blocked_widened": len(blocked), "blocked_ext_only": len(blocked_ext_only),
       "hubs": len(rows), "closure_size_distribution": dict(dist),
       "closures_le_60": [r for r in rows if r["closure"] <= 60],
       "top_hubs": rows[:15],
       "blocked_detail": {a: blocked[a] for a in sorted(blocked)}}
(HERE / "ml-census2.json").write_text(json.dumps(out, indent=1, sort_keys=True))
print(f"blocked widened={len(blocked)} ext-only={len(blocked_ext_only)} hubs={len(rows)}")
print("closure size distribution:", dict(dist))
print(f"closures <=60: {len(out['closures_le_60'])}")
for r in out["closures_le_60"][:20]:
    print(f'  {r["hub"]} direct_blocked={r["direct_blocked"]} alone={r["alone"]} '
          f'closure={r["closure"]} migratable_in_closure={r["closure_migratable"]} '
          f'hub_named={r["hub_named"]}')
print("top hubs:")
for r in rows[:10]:
    print(f'  {r["hub"]} direct_blocked={r["direct_blocked"]} total_callers={r["direct_callers_total"]} '
          f'alone={r["alone"]} closure={r["closure"]}')
