#!/usr/bin/env python3
"""Task IT pilot selection.

A pilot source may only be migrated if it can become fully
clean: its entry has a registry clean name AND every callee
it binds (ext_<addr> in the source) has one too. Candidates
must also be: segment-unplaced, legacy-derivable (their
standing reproduces through the driver route today), and
outside every running tranche's active set (IJ6 drawn, IR4
pool/draw, IS2 review pool, git-dirty sources).
"""
import json
import re
import subprocess
import sys
from pathlib import Path

DECOMP = Path(__file__).resolve().parents[2]
REPO = DECOMP.parent


def load(p):
    return json.loads((DECOMP / p).read_text())


def main():
    reg = load("cleanup/name-registry.json")
    entries = reg["entries"]
    led = load("ledger.json")
    sweep = load("cwork/it/derivation-sweep.json")
    diff_addrs = {d["address"] for d in sweep["diffs"]}

    placed = {r["address"] for r in
              load("cwork/size-ledger-s865.json")["rows"]
              if r.get("evidence") == "segment-placed"}

    excl = {}
    for a in (x["address"] for x in load("cwork/ij6/attempt-drawn.json")):
        excl[a] = "ij6-drawn"
    for f in ("cwork/ir4/pool.json", "cwork/ir4/draw.json"):
        for x in load(f):
            excl[x["address"]] = "ir4"
    for x in load("cwork/is2/review-pool.json"):
        excl[x["address"]] = "is2-pool"
    dirty = subprocess.run(
        ["git", "status", "--porcelain", "--", "decomp/src"],
        capture_output=True, text=True, cwd=REPO).stdout
    dirty_files = {ln[3:] for ln in dirty.splitlines() if ln.strip()}

    iu_done = set()
    iu_rows = DECOMP / "cwork/iu/iu-rows.jsonl"
    if iu_rows.exists():
        for ln in iu_rows.read_text().splitlines():
            if ln.strip():
                iu_done.add(json.loads(ln)["address"])

    def callees(src_rel):
        text = (DECOMP / src_rel).read_text(errors="ignore")
        return {"0x" + m.group(1) for m in re.finditer(
            r"ext_([0-9a-f]{8})", text)}

    def ok(addr, ent, need_iu=False):
        if not ent["named"]:
            return "unnamed"
        if addr in placed:
            return "placed"
        if addr in diff_addrs:
            return "derivation-diff-class"
        if addr in excl:
            return excl[addr]
        if ("decomp/" + ent["source"]) in dirty_files:
            return "git-dirty"
        if need_iu and addr not in iu_done:
            return "iu-unmeasured"
        cs = callees(ent["source"])
        unnamed = [c for c in cs
                   if c not in entries or not entries[c]["named"]]
        if unnamed:
            return f"unnamed-callees {sorted(unnamed)[:3]}"
        return None

    cand_c, cand_rs, rejected = [], [], {}
    for addr, ent in sorted(entries.items()):
        if ent["source"].endswith(".rs"):
            r = ok(addr, ent, need_iu=True)
            (cand_rs if r is None else rejected.setdefault(
                addr, r))
            if r is None:
                cand_rs.append(addr)
        elif ent["source"].endswith(".c"):
            r = ok(addr, ent)
            if r is None:
                cand_c.append(addr)
            else:
                rejected[addr] = r
    # callers among candidates (in-tree caller = another
    # converted record whose source binds this address)
    callers_of = {}
    for addr in cand_c:
        for c in callees(entries[addr]["source"]):
            callers_of.setdefault(c, []).append(addr)
    print(f"C candidates: {len(cand_c)}  Rust candidates: "
          f"{len(cand_rs)}")
    print("Rust candidates:", cand_rs)
    with_caller = [a for a in cand_c if a in callers_of]
    print(f"C candidates with an in-candidate-set caller: "
          f"{len(with_caller)}")
    for a in with_caller[:20]:
        print(" ", a, entries[a]["clean_name"], "<- called by",
              [(x, entries[x]["clean_name"]) for x in callers_of[a]])
    json.dump({"cand_c": cand_c, "cand_rs": cand_rs,
               "rejected_named": {a: r for a, r in
                                  rejected.items()}},
              open(DECOMP / "cwork/it/pilot-candidates.json", "w"),
              indent=1)
    return 0


if __name__ == "__main__":
    sys.exit(main())
