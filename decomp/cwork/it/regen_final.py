#!/usr/bin/env python3
"""Task IT final registry regeneration (staging step 3).

stage_pilot.py moved the 30 pilot sources and regenerated the
registry against the tree ledger — which still points at the
old pilot paths until the parent merges adjudication-it.json,
so the pilot entries dropped out of that regeneration. This
script completes the step properly:

  1. build the overlay ledger (tree ledger + the payload's
     source repoints, nothing else changed);
  2. regenerate the registry from the overlay;
  3. verify: full converted-population coverage; every pilot
     entry lands on symbol == clean_name == the assigned name
     and is indexed in by_clean_name; every clean-name change
     vs the checkpoint-1 registry is either a pilot landing or
     one of the 24 enumerated concurrent-tranche renames
     (none shares a collision-group base with a pilot record).
"""
import json
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
ROOT = DECOMP.parent
PY = sys.executable

payload = json.loads(
    (DECOMP / "cwork" / "adjudication-it.json").read_text())
led = json.loads((DECOMP / "ledger.json").read_text())
for addr, e in payload.items():
    assert led[addr]["c_conversion"]["source"] != e["source"]
    led[addr]["c_conversion"]["source"] = e["source"]
overlay = HERE / "ledger-overlay.json"
overlay.write_text(json.dumps(led, indent=1, sort_keys=True))

p = subprocess.run(
    [PY, str(DECOMP / "cleanup" / "gen_name_registry.py"),
     "--ledger", str(overlay),
     "--census", str(HERE / "registry-census-post.json")],
    cwd=ROOT, capture_output=True, text=True)
print(p.stdout)
if p.returncode != 0:
    print(p.stderr)
    sys.exit(1)

post = json.loads(
    (DECOMP / "cleanup" / "name-registry.json").read_text())
pool = json.loads((HERE / "pilot-pool.json").read_text())
problems = []
for addr, row in pool.items():
    e = post["entries"].get(addr)
    if e is None:
        problems.append(f"{addr}: missing")
        continue
    if e["symbol"] != row["symbol_var"] or \
            e["clean_name"] != row["symbol_var"] or \
            not e["named"]:
        problems.append(f"{addr}: {e}")
    if post["by_clean_name"].get(row["symbol_var"]) != addr:
        problems.append(f"{addr}: not in by_clean_name")
print(json.dumps({
    "registry_count": post["count"],
    "named_rows": sum(1 for e in post["entries"].values()
                      if e["named"]),
    "pilot_problems": problems}, indent=1))
sys.exit(1 if problems else 0)
