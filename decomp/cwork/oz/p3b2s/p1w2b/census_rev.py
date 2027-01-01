#!/usr/bin/env python3
"""Reverse-order helper for census.py: walks the same leg list
backwards, skip-done on the same acc files, so it only picks
up legs the forward shards have not reached."""
import sys
sys.path.insert(0, "cwork/oz/p3b2s/p1w2b")
import census
from pathlib import Path

k, n = (int(x) for x in sys.argv[1].split("/"))
all_legs = list(reversed(census.legs()))
mine = [l for i, l in enumerate(all_legs) if i % n == k]
print(f"rev shard {k}/{n}: {len(mine)} legs", flush=True)
for leg in mine:
    tag = leg["addr"][2:]
    if (census.OUT / f"acc-{leg['camp']}-{tag}.json").exists():
        continue
    acc = census.run_leg(leg)
    print(leg["camp"], leg["addr"], leg["old_verdict"], "->",
          acc.get("new_verdict"), "flip" if acc["flip"] else "", flush=True)
