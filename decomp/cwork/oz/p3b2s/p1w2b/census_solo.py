#!/usr/bin/env python3
"""PR-P1-W2C census solo re-runs: serial, one leg at a time, no
concurrent shards. Usage: census_solo.py camp:addr [camp:addr...]
Backs the previous acc up to census/acc-concurrent/ before re-running
(only if that backup does not already exist). With no args, runs every
unique leg that lacks a final verdict (missing acc or acc without
new_verdict), plus the timeout legs."""
import json, shutil, sys
sys.path.insert(0, "cwork/oz/p3b2s/p1w2b")
import census
from pathlib import Path

OUT = census.OUT
BK = OUT / "acc-concurrent"
BK.mkdir(exist_ok=True)


def todo():
    seen, out = set(), []
    for leg in census.legs():
        if not leg.get("cave"):
            continue
        key = (leg["camp"], leg["addr"])
        if key in seen:
            continue
        seen.add(key)
        accp = OUT / f"acc-{leg['camp']}-{leg['addr'][2:]}.json"
        if accp.exists():
            a = json.load(open(accp))
            if a.get("new_verdict"):
                continue
        out.append(leg)
    return out


def main():
    if len(sys.argv) > 1:
        want = {tuple(x.split(":")) for x in sys.argv[1:]}
        seen, legs = set(), []
        for leg in census.legs():
            key = (leg["camp"], leg["addr"])
            if key in want and key not in seen:
                seen.add(key)
                legs.append(leg)
    else:
        legs = todo()
    print(f"solo: {len(legs)} legs", flush=True)
    for leg in legs:
        tag = leg["addr"][2:]
        accp = OUT / f"acc-{leg['camp']}-{tag}.json"
        if accp.exists() and not (BK / accp.name).exists():
            shutil.copy(accp, BK / accp.name)
        if accp.exists():
            accp.unlink()
        raw = OUT / f"{leg['camp']}-{tag}.json"
        if raw.exists():
            raw.unlink()
        acc = census.run_leg(leg)
        print(leg["camp"], leg["addr"], leg["old_verdict"], "->",
              acc.get("new_verdict"), "flip" if acc["flip"] else "",
              acc.get("secs"), "s", flush=True)


if __name__ == "__main__":
    main()
