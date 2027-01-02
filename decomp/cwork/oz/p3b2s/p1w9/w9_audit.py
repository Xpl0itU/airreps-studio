#!/usr/bin/env python3
"""W9 Step 2: population-wide source audit.
For each of the 573 placed records (placed-w7.json), resolve the
build's source exactly as build_segment does (ledger c_conversion.source,
in-tree under decomp/) on oz-wt, and the landed form on origin/main
(ledger + file from git). Divergence = resolved path differs, or the
file bytes differ."""
import json, subprocess, hashlib, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[5]  # repo root
DECOMP = ROOT / "decomp"
P3 = DECOMP / "cwork/oz/p3b2s"

def sha(b): return hashlib.sha256(b).hexdigest()

def git_show(ref, path):
    r = subprocess.run(["git", "-C", str(ROOT), "show", f"{ref}:{path}"],
                       capture_output=True)
    return r.stdout if r.returncode == 0 else None

placed = json.loads((P3 / "placed-w7.json").read_text())
addrs = [r["addr"] for r in placed["in_span"]] + [r["addr"] for r in placed["relocated"]]
assert len(addrs) == 573, len(addrs)

led_wt = json.loads((DECOMP / "ledger.json").read_text())
led_main_raw = git_show("origin/main", "decomp/ledger.json")
led_main = json.loads(led_main_raw)

rows, divergent = [], []
for a in addrs:
    key = a.lower()
    src_wt = ((led_wt.get(key) or {}).get("c_conversion") or {}).get("source") or ""
    src_main = ((led_main.get(key) or {}).get("c_conversion") or {}).get("source") or ""
    f_wt = (DECOMP / src_wt).read_bytes() if src_wt and (DECOMP / src_wt).exists() else None
    f_main = git_show("origin/main", f"decomp/{src_main}") if src_main else None
    sha_wt = sha(f_wt) if f_wt is not None else None
    sha_main = sha(f_main) if f_main is not None else None
    div = (src_wt != src_main) or (sha_wt != sha_main)
    row = {"addr": a, "src_wt": src_wt, "src_main": src_main,
           "sha_wt": sha_wt, "sha_main": sha_main, "divergent": div}
    rows.append(row)
    if div: divergent.append(row)

out = {"placed": len(addrs), "divergent_count": len(divergent),
       "divergent": divergent, "rows": rows}
(P3 / "p1w9/w9-source-audit.json").write_text(json.dumps(out, indent=1))
print(f"placed={len(addrs)} divergent={len(divergent)}")
for d in divergent:
    print(d["addr"], d["src_wt"], (d["sha_wt"] or "-")[:12], "->", (d["sha_main"] or "-")[:12])
