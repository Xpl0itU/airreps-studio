#!/usr/bin/env python3
"""gi_population — Task GI: build the coverage-partial
successor pool from the GC / GE / GH payloads.

Population: every record whose current verdict in
adjudication-gc.json / adjudication-ge.json /
adjudication-gh.json is a coverage-partial PASS (zero
failures, comparable cases, coverage short of full).
GC and GE verdicts carry the literal prefix
"STAY asm: coverage-partial"; GH's 13 are its stay set
minus the two individually-diagnosed records
(0x082ffde8 divergence, 0x0833fa94 FP render limit),
per RESULTS-GH §3.

Per record: origin task, census membership (ledger),
resolved adjudication size, the prior entry's probe
pointers, and the recorded uncovered blocks +
joint_diag (where the origin run recorded them).
Output: population-gi.json.
"""
import json
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CW = DECOMP / "cwork"


def load(p, default=None):
    p = Path(p)
    return json.loads(p.read_text()) if p.exists() else default


def raw_sizes():
    """address -> size from every origin formed-raw file."""
    out = {}
    for pat in ("adjudication-gc-formed-raw-*.json",
                "adjudication-ge-formed-raw-*.json",
                "adjudication-gh-formed-raw.json"):
        for f in sorted(CW.glob(pat)):
            for a, e in load(f, {}).items():
                if isinstance(e, dict) and e.get("size"):
                    out[a] = e["size"]
    return out


def pop_sizes():
    out = {}
    for fn in ("population-ge-b-big.json", "population-ge-b.json",
               "population-ge-a.json"):
        d = load(CW / fn, {})
        for r in d.get("functions", []):
            out[r["address"]] = r["size"]
    return out


def main():
    led = load(DECOMP / "ledger.json")
    gc = load(CW / "adjudication-gc.json")
    ge = load(CW / "adjudication-ge.json")
    gh = load(CW / "adjudication-gh.json")
    ghx = load(CW / "adjudication-gh-x.json", {})
    rs = raw_sizes()
    ps = pop_sizes()

    pool = {}

    def add(addr, origin, entry):
        # dual-origin record (GC and GE both adjudicated it
        # coverage-partial): the later task's verdict is
        # current; keep a note and let it win.
        also = []
        if addr in pool:
            also = pool[addr].get("also_in", []) + \
                [pool[addr]["origin"]]
        census = addr in led
        size = None
        if census:
            size = led[addr]["size"]
        span = entry.get("gc_adjudicated_span")
        if span:
            size = span
        elif addr in rs:
            size = rs[addr]
        elif addr in ps:
            size = ps[addr]
        formed = entry.get("formed") or {}
        uncovered = formed.get("blocks_uncovered")
        if uncovered is None and addr in ghx:
            uncovered = ghx[addr].get("blocks_uncovered")
        prior = {"probe_source": entry.get("probe_source"),
                 "probe_semantic_build":
                     entry.get("probe_semantic_build")}
        sc = entry.get("size_correction")
        if sc:
            prior["size_correction"] = sc
        elif census and size and size != led[addr]["size"]:
            prior["size_correction"] = {
                "census_span": led[addr]["size"],
                "adjudicated_span": size}
        pool[addr] = {
            "address": addr, "origin": origin,
            "census_row": census, "size": size,
            "prior": prior,
            "sub_population": entry.get("gc_population")
            or entry.get("ge_population"),
            "blocks_uncovered": uncovered,
            "joint_diag": formed.get("joint_diag"),
        }
        if also:
            pool[addr]["also_in"] = also

    for a, e in gc.items():
        if e.get("verdict", "").startswith(
                "STAY asm: coverage-partial"):
            add(a, "GC", e)
    for a, e in ge.items():
        if e.get("verdict", "").startswith(
                "STAY asm: coverage-partial"):
            add(a, "GE", e)
    for a, e in gh.items():
        if e.get("verdict", "").startswith("PROMOTE"):
            continue
        if a in ("0x082ffde8", "0x0833fa94"):
            continue
        add(a, "GH", e)

    missing = [a for a, r in pool.items() if not r["size"]]
    noprior = [a for a, r in pool.items()
               if not r["prior"]["probe_source"]]
    by_origin = {}
    for r in pool.values():
        by_origin[r["origin"]] = by_origin.get(r["origin"], 0) + 1
    print("pool:", len(pool), "by origin:", by_origin)
    print("census rows:", sum(1 for r in pool.values()
                             if r["census_row"]),
          "out-of-census:", sum(1 for r in pool.values()
                                if not r["census_row"]))
    print("missing size:", missing)
    print("missing probe_source:", noprior)
    out = {"task": "GI", "count": len(pool),
           "functions": [pool[a] for a in sorted(pool)]}
    (CW / "population-gi.json").write_text(json.dumps(out, indent=1))
    print("wrote population-gi.json")


if __name__ == "__main__":
    main()
