#!/usr/bin/env python3
"""merge_ek — Task EK/EO: merge probe shards into
results-<model>-full.json ({"functions": {addr: rec}}), resolving
any quarantined addresses (s705: the 17 intrinsic originals; s605:
none): both variants were probed; the winner is the higher ladder
tier (C-byte > C-semantic > asm), tie broken to the out/
(no-builtins) variant. The choice + both tiers are recorded in
cwork/quarantine-choices-ek.json (s705 only). Also emits
dispositions-<model>.json with recheck_vma for every non-C-byte
record that has a semantic_build (the CV/CX verify_band
adjudication pattern: every non-C-byte candidate gets the 128-case
VMA differential + coverage adjudication).

Model selected by LADDER_MODEL env (default s705).
"""
import json
import os
from pathlib import Path

CW = Path(__file__).resolve().parent.parent
RANK = {"C-byte": 3, "C-semantic": 2, "asm": 1}
MODEL = os.environ.get("LADDER_MODEL", "s705")


def load_results(p):
    if not p.exists():
        return []
    return json.loads(p.read_text())["results"]


def main():
    funcs = {}
    for i in range(6):
        for r in load_results(CW / f"results-{MODEL}-shard{i}.json"):
            funcs[r["address"]] = r
    quar = {r["address"]: r
            for r in load_results(CW / f"results-{MODEL}-quarantine.json")}
    choices = {}
    for addr, qr in sorted(quar.items()):
        main = funcs.get(addr)
        if main is None:
            funcs[addr] = qr
            choices[addr] = {"winner": "quarantine",
                             "reason": "no out/ result"}
            continue
        if RANK[qr["tier"]] > RANK[main["tier"]]:
            funcs[addr] = qr
            choices[addr] = {
                "winner": "quarantine",
                "reason": f"quarantine tier {qr['tier']} beats "
                          f"out/ tier {main['tier']}",
                "quarantine_tier": qr["tier"],
                "out_tier": main["tier"]}
        else:
            choices[addr] = {
                "winner": "out",
                "reason": f"out/ tier {main['tier']} >= quarantine "
                          f"tier {qr['tier']}",
                "quarantine_tier": qr["tier"],
                "out_tier": main["tier"]}
    if choices:
        (CW / "quarantine-choices-ek.json").write_text(
            json.dumps(choices, indent=1))
    out = {"functions": {a: funcs[a] for a in sorted(funcs)}}
    (CW / f"results-{MODEL}-full.json").write_text(json.dumps(out, indent=1))
    disp = {}
    for a, r in funcs.items():
        if r["tier"] != "C-byte" and r.get("semantic_build"):
            disp[a] = {"recheck_vma": True}
    (CW / f"dispositions-{MODEL}.json").write_text(json.dumps(disp, indent=1))
    tiers = {}
    for r in funcs.values():
        tiers[r["tier"]] = tiers.get(r["tier"], 0) + 1
    print("merged", len(funcs), tiers, "rechecks", len(disp))


if __name__ == "__main__":
    main()
