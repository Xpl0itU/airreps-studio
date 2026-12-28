#!/usr/bin/env python3
"""Task IS finalisation: evaluate app-out-{a,b}.json against the
exact-hold rule, stage keeps (git mv + variant content), extend
the rename map, and emit adjudication-is.json.

Exact hold: variant verdict tier == baseline tier, comparable
equal, failures equal (and 0), blocks covered equal, candidate
.text bytes equal. Anything else is a DISCARD: source untouched,
recorded with the differing figures.

Usage: finalize_is.py [--stage]   (without --stage: dry report)
"""
import json
import subprocess
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[3]
DECOMP = REPO / "decomp"
IS = DECOMP / "cwork" / "is"


def figures(row):
    if row is None or "error" in row:
        return None
    return {
        "verdict": row.get("formed_verdict") or row.get("verdict"),
        "comparable": row.get("comparable"),
        "failures": row.get("failures"),
        "blocks": (row.get("blocks_covered"), row.get("blocks_total")),
        "text": row.get("cand_text_bytes") or row.get("candidate_text_bytes"),
    }


def main():
    stage = "--stage" in sys.argv
    dec = json.load(open(IS / "decisions.json"))
    pool = {p["address"]: p for p in json.load(open(IS / "app-pool.json"))}
    out = {}
    for suf in ("a", "c", "d"):
        out.update(json.load(open(IS / f"app-out-{suf}.json")))
    keeps, discards = {}, {}
    for addr, p in sorted(pool.items()):
        row = out.get(addr)
        if row is None:
            discards[addr] = "no result row"
            continue
        b, v = figures(row.get("baseline")), figures(row.get("variant"))
        if b is None or v is None:
            discards[addr] = f"driver error: {row}"
            continue
        if b == v and b["failures"] == 0:
            keeps[addr] = (b, p)
        else:
            discards[addr] = f"baseline {b} != variant {v}"
    print(f"keeps {len(keeps)} discards {len(discards)}")
    for a, why in sorted(discards.items()):
        print("DISCARD", a, why)
    json.dump({"keeps": sorted(keeps), "discards": discards},
              open(IS / "app-verdicts.json", "w"), indent=1)
    if not stage:
        return
    # stage keeps: git mv old path -> <new symbol>.c in same dir, variant content
    staged = []
    for addr, (b, p) in sorted(keeps.items()):
        old_rel = p["src"]
        new_rel = str(Path(old_rel).parent / (p["symbol_var"] + ".c"))
        subprocess.run(["git", "mv", "decomp/" + old_rel,
                        "decomp/" + new_rel], cwd=REPO, check=True)
        (DECOMP / new_rel).write_bytes(
            (IS / "variants" / (addr + ".c")).read_bytes())
        staged.append((addr, old_rel, new_rel, b, p))
    # rename map entries
    rm = json.load(open(DECOMP / "cleanup" / "rename-map-s865.json"))
    have = {e["address"] for e in rm["entries"]}
    for addr, old_rel, new_rel, b, p in staged:
        if addr in have:
            continue
        rm["entries"].append({
            "address": addr, "source": new_rel, "form": "C-semantic",
            "current_symbol": p["symbol_base"],
            "proposed_name": p["symbol_var"], "basis_class": "pattern",
            "module": "app",
            "evidence": "Task IS (2026-12-28): " + dec["names"][addr][1],
        })
    rm["count"] = len(rm["entries"])
    json.dump(rm, open(DECOMP / "cleanup" / "rename-map-s865.json", "w"),
              indent=1)
    # payload
    payload = {}
    for addr, old_rel, new_rel, b, p in staged:
        cov = f"{b['blocks'][0]}/{b['blocks'][1]}"
        payload[addr] = {
            "verdict": (
                f"PROMOTE C-semantic (gcc13@-Os formed chain via "
                f"fw_opt_driver.py, Task IS entry rename): entry symbol "
                f"renamed {p['symbol_base']} -> {p['symbol_var']} under "
                f"the Task IS naming standard (descriptive__<addr>, "
                f"pattern class; evidence in RESULTS-IS.md and "
                f"decomp/cwork/is/decisions.json). Rename is an exact "
                f"hold: baseline and renamed variant both C-semantic, "
                f"{b['comparable']} comparable, {b['failures']} failures, "
                f"blocks {cov}, candidate .text {b['text']} B both. "
                f"Callers bind by ext_<addr> (cprobe ABI) and are "
                f"unchanged. Source moved to {new_rel}."),
            "census_row": True,
            "source": new_rel,
        }
    json.dump(payload, open(DECOMP / "cwork" / "adjudication-is.json", "w"),
              indent=1)
    print("staged", len(staged), "map count", rm["count"],
          "payload rows", len(payload))


if __name__ == "__main__":
    main()
