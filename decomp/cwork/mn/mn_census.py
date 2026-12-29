#!/usr/bin/env python3
"""Task MN census — re-derive Task ML's callee-closed 25.

Task ML's census (ml_census2.py, RESULTS-ML §1) split the
named, unmigrated, C-form pool into 94 callee-blocked
records (published per-record in ml-census2.json's
blocked_detail) and 25 callee-closed records (the pool
minus the blocked; never published as a list). This script
recomputes the split with ml_census2.py's definitions
verbatim, on ML's own base state (ledger + registry at
dd9ad2e25, the commit RESULTS-ML was based on; source
texts from the current tree — no pool source has changed
since ML, which the faithfulness check below proves):
the recomputed blocked set must equal ml-census2.json's
blocked_detail exactly, and the pool must count 119.
The closed 25 are the batch; each is then re-verified
against the CURRENT tree by mn_select.py.
"""
import json
import re
import subprocess
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
ROOT = DECOMP.parent
BASE = "dd9ad2e25"
CONVERTED = {"C-byte", "C-semantic", "C-semantic (out-of-census)"}
EXTTOK = re.compile(r"ext_([0-9a-f]{8})")
IDENT = re.compile(r"[A-Za-z_][A-Za-z0-9_]*")


def git_show(rel):
    p = subprocess.run(["git", "show", f"{BASE}:{rel}"],
                       cwd=ROOT, capture_output=True, text=True)
    assert p.returncode == 0, (rel, p.stderr[-200:])
    return json.loads(p.stdout)


led = git_show("decomp/ledger.json")
reg = git_show("decomp/cleanup/name-registry.json")
entries = reg["entries"]
by_clean = reg["by_clean_name"]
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
    a = addr.lower()
    e = entries.get(a)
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
        if t:
            token_owner.setdefault(t, set()).add(a)
for a, e in entries.items():
    for t in (e["symbol"], e["clean_name"]):
        if t:
            token_owner.setdefault(t, set()).add(a)

refd = {}
for x, t in src_text.items():
    refs = {"0x" + h for h in EXTTOK.findall(t)}
    for tok in set(IDENT.findall(t)):
        refs |= token_owner.get(tok, set())
    refs.discard(x)
    refd[x] = refs

pool, blocked = {}, {}
for a, r in pop.items():
    if r["is_rust"] or not r["named"] or r["migrated"] \
            or not r["src_present"]:
        continue
    pool[a] = r
    bad = sorted(c for c in refd.get(a, set()) if not bindable(c))
    if bad:
        blocked[a] = bad

closed = sorted(a for a in pool if a not in blocked)

recorded = json.loads(
    (DECOMP / "cwork" / "ml" / "ml-census2.json").read_text())
rec_blocked = recorded["blocked_detail"]
faithful = {a: blocked[a] for a in sorted(blocked)} == rec_blocked

out = {
    "base_commit": BASE,
    "pool": len(pool),
    "blocked": len(blocked),
    "closed": len(closed),
    "blocked_faithful_to_ml_census2": faithful,
    "closed_records": [
        {"address": a, "form": pool[a]["form"],
         "source": pool[a]["source"],
         "symbol": pool[a]["symbol"],
         "clean_name": pool[a]["clean_name"]}
        for a in closed],
}
(HERE / "mn-census.json").write_text(
    json.dumps(out, indent=1, sort_keys=True))
print(f"pool={len(pool)} blocked={len(blocked)} "
      f"closed={len(closed)} faithful={faithful}")
for r in out["closed_records"]:
    print(" ", r["address"], r["symbol"], "->", r["clean_name"],
          r["source"])
assert len(pool) == 119, len(pool)
assert len(blocked) == 94, len(blocked)
assert faithful, "blocked set differs from ml-census2.json"
assert len(closed) == 25, len(closed)
print("census OK: ML's 25 re-derived, blocked set faithful")
