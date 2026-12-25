#!/usr/bin/env python3
"""gu_population — Task GU populations.

Item 2 pool: every S865 ledger row whose CURRENT
c_conversion is an asm stay whose recorded reason carries
the coverage-partial class token (the class name every
tranche from FH on used verbatim: "coverage-partial",
incl. "formed-input coverage-partial" and "Stays asm
(coverage-partial)"). Rows already promoted since (form
C-*) and dissolved rows are excluded by construction
(form filter). Priors (probe_source / probe_semantic_build
/ size_correction) are harvested from the payload of the
tranche named in the row's `by` field — the entry that
produced the current verdict.

Item 1 regression set: the deterministic tooling-error
records convicted by GJ section 6 and GT section 5,
deduplicated by address (16 records: 7 __aeabi ext-binding,
6 negative-literal parse, 2 UC_ERR_WRITE_UNMAPPED, 1
runaway), priors from the GJ/GT payloads.

Output: population-gu.json {"functions": [...]},
population-gu-fix.json likewise. Run with the
decomp-tools venv python.
"""
import json
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CW = DECOMP / "cwork"

PAYLOADS = {
    "Task GJ": "adjudication-gj.json",
    "Task GT": "adjudication-gt.json",
    "Task GI": "adjudication-gi.json",
    "Task GC": "adjudication-gc.json",
    "Task GE": "adjudication-ge.json",
    "Task GH": "adjudication-gh.json",
    "Task FZ": "adjudication-fz.json",
    "Task FX": "adjudication-fx.json",
    "Task FS": "adjudication-fs.json",
    "Task FH": "adjudication-fh.json",
    "Task FR": "adjudication-fr.json",
    "Task FQ": "adjudication-fq.json",
    "Task FT": "adjudication-ft.json",
    "Task FW": "adjudication-fw.json",
    "Task EW": "adjudication-ew.json",
    "Task FI2": "adjudication-fi2.json",
}

_cache = {}


def payload(name):
    if name not in _cache:
        d = json.loads((CW / name).read_text())
        _cache[name] = d.get("adjudications", d)
    return _cache[name]


def prior_for(addr_s, by):
    """The formed-chain prior for a ledger row, from its
    origin tranche's payload entry; None if the entry or
    the fields are missing."""
    name = PAYLOADS.get(by or "")
    if not name:
        return None
    try:
        rows = payload(name)
    except (OSError, json.JSONDecodeError):
        return None
    e = rows.get(addr_s)
    if not e:
        return None
    ps, pb = e.get("probe_source"), e.get("probe_semantic_build")
    if not ps or not pb:
        return None
    return {"probe_source": ps, "probe_semantic_build": pb,
            "size_correction": e.get("size_correction")}


def main():
    led = json.loads((DECOMP / "ledger.json").read_text())
    pool, noprior = [], []
    for addr_s, row in sorted(led.items()):
        cc = row.get("c_conversion")
        if not isinstance(cc, dict) or cc.get("form") != "asm":
            continue
        reason = cc.get("reason") or cc.get("proof") or ""
        if "coverage-partial" not in reason:
            continue
        prior = prior_for(addr_s, cc.get("by"))
        entry = {"address": addr_s, "size": row["size"],
                 "census_row": True,
                 "origin": cc.get("by"),
                 "prior": prior}
        (pool if prior else noprior).append(entry)
    out = {"task": "GU", "kind": "coverage-partial pool",
           "count": len(pool), "no_prior": len(noprior),
           "functions": pool,
           "no_prior_addrs": [e["address"] for e in noprior]}
    (CW / "population-gu.json").write_text(json.dumps(out, indent=1))
    from collections import Counter
    print("pool with prior:", len(pool),
          Counter(e["origin"] for e in pool))
    print("no prior:", len(noprior),
          Counter(e["origin"] for e in noprior))

    fix_addrs = {
        # __aeabi ext-binding class
        "0x081dd6e8": "Task GJ", "0x081e1900": "Task GJ",
        "0x082440f8": "Task GJ", "0x082452a4": "Task GJ",
        "0x0825f434": "Task GJ", "0x082613ec": "Task GJ",
        "0x0833f590": "Task GT",
        # negative-literal parse class
        "0x0823ae2a": "Task GJ", "0x0823d41c": "Task GJ",
        "0x08246e18": "Task GJ", "0x082c3a3c": "Task GJ",
        "0x081f3d74": "Task GT", "0x0830fb50": "Task GT",
        # UC_ERR_WRITE_UNMAPPED class
        "0x0820ca18": "Task GJ", "0x08303d38": "Task GT",
        # runaway (GJ section 6)
        "0x08294f04": "Task GJ",
    }
    fix = []
    for addr_s, by in sorted(fix_addrs.items()):
        row = led[addr_s]
        prior = prior_for(addr_s, by)
        assert prior, (addr_s, by)
        fix.append({"address": addr_s, "size": row["size"],
                    "census_row": True, "origin": by,
                    "prior": prior})
    out = {"task": "GU", "kind": "tooling-fix regression set",
           "count": len(fix), "functions": fix}
    (CW / "population-gu-fix.json").write_text(json.dumps(out, indent=1))
    print("fix set:", len(fix))


if __name__ == "__main__":
    main()
