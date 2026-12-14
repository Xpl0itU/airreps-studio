#!/usr/bin/env python3
"""merge_band — combine the band NAT and SIM probe results.

Winner rule: C-byte beats C-semantic beats asm; NAT preferred at
equal tier (readable source). Emits results-band2.json with the
fields verify_band.py and the staging step consume.
"""
import argparse
import json
from pathlib import Path

RANK = {"C-byte": 3, "C-semantic": 2, "asm": 1}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--nat", required=True)
    ap.add_argument("--sim", required=True)
    ap.add_argument("--out", required=True)
    ap.add_argument("--nat-manifest",
                    default="cwork/band-nat-manifest.json")
    ap.add_argument("--sim-manifest",
                    default="cwork/band-sim-manifest.json")
    args = ap.parse_args()
    def load(path):
        d = json.loads(Path(path).read_text())
        if "functions" in d:
            return d["functions"]
        return {r["address"]: r for r in d["results"]}
    nat = load(args.nat)
    sim = load(args.sim)
    rv = {}
    extent = {}
    for mp in (args.nat_manifest, args.sim_manifest):
        try:
            for f in json.loads(Path(mp).read_text())["functions"]:
                rv[f["address"]] = f.get("returns_value", True)
                if f.get("extent_extended"):
                    extent[f["address"]] = f
        except FileNotFoundError:
            pass
    for table in (nat, sim):
        for addr, rec in table.items():
            if addr in extent:
                rec.setdefault("ledger_size",
                               extent[addr].get("ledger_size"))
                rec.setdefault("extent_extended", True)
    for table in (nat, sim):
        for addr, rec in table.items():
            rec.setdefault("returns_value", rv.get(addr, True))
    funcs = {}
    for addr in sorted(set(nat) | set(sim)):
        cands = []
        for backend, table in (("nat", nat), ("sim", sim)):
            if addr in table:
                r = dict(table[addr])
                r["backend"] = backend
                cands.append(r)
        cands.sort(key=lambda r: (RANK[r["tier"]],
                                  1 if r["backend"] == "nat" else 0),
                   reverse=True)
        win = cands[0]
        funcs[addr] = {
            "address": addr, "symbol": win["symbol"],
            "size": win["size"], "leaf": win["leaf"],
            "returns_value": win.get("returns_value", True),
            "tier": win["tier"], "backend": win["backend"],
            "source": win["source"],
            "byte_passes": win["byte_passes"],
            "semantic_build": win.get("semantic_build"),
            "semantic_detail": win.get("semantic_detail"),
            "detail": win.get("tier_detail"),
            "ledger_size": win.get("ledger_size"),
            "extent_extended": win.get("extent_extended", False),
            "both": {c["backend"]: c["tier"] for c in cands},
        }
    import collections
    tiers = collections.Counter(f["tier"] for f in funcs.values())
    Path(args.out).write_text(json.dumps(
        {"functions": funcs,
         "summary": {"total": len(funcs), "tiers": dict(tiers)}},
        indent=1))
    print(dict(tiers), "total", len(funcs))


if __name__ == "__main__":
    main()
