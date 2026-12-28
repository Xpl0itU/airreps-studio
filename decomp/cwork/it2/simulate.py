#!/usr/bin/env python3
"""Task IT2 migration simulator.

Recomputes the registry model (stability.build_model,
asserted faithful to the shipped registry) under a
hypothetical migration set: each migrated record's symbol
is replaced by its assigned clean name and its base is
re-derived from that name exactly as the generator would
derive it from the migrated source. Reports:

  * duplicates: clean names produced for >1 symbol;
  * not_landing: migrated records whose computed clean
    name differs from the assigned name;
  * renamed_others: NON-migrated records whose computed
    clean name differs from the shipped registry.

A migration set is stageable iff all three are empty.
Used as the staging pre-check (stage_chunk) and as the
batch-level measurement of the stability class.
"""
import json
import re
import sys
from collections import defaultdict
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "cleanup"))
import gen_name_registry as gen  # noqa: E402
from stability import build_model  # noqa: E402

_cache = None


def model():
    global _cache
    if _cache is not None:
        return _cache
    import hashlib
    reg_bytes = (DECOMP / "cleanup" / "name-registry.json") \
        .read_bytes()
    led_bytes = (DECOMP / "ledger.json").read_bytes()
    key = hashlib.sha256(
        b"model-v3-carried-task-lk" + reg_bytes + led_bytes
    ).hexdigest()
    cache_path = HERE / "model-cache.json"
    if cache_path.exists():
        c = json.loads(cache_path.read_text())
        if c.get("key") == key:
            _cache = (c["rows"], c["sym_info"], c["shipped"])
            return _cache
    rows, sym_info, _ = build_model()
    reg = json.loads(reg_bytes)
    shipped = {a: e["clean_name"]
               for a, e in reg["entries"].items()}
    cache_path.write_text(json.dumps(
        {"key": key, "rows": rows, "sym_info": sym_info,
         "shipped": shipped}, indent=1, sort_keys=True))
    _cache = (rows, sym_info, shipped)
    return _cache


def base_of(symbol, def_addr):
    base, _ = gen.derive_base(symbol, def_addr, {})
    return base


def simulate(migrated):
    """migrated: {addr: assigned_clean_name}. Returns the
    three violation lists. Task LK: the assignment itself
    is the generator's own assign_clean_names, run with
    the shipped registry as carried-name state — the same
    code the generator runs, so the simulation cannot
    drift from it."""
    rows, sym_info, shipped = model()
    # effective symbol + base per symbol-group: overrides
    # apply per defining record; a symbol's rows may span
    # several addresses — overrides here are per-symbol in
    # practice (batch records have distinct symbols).
    eff = {}
    for symbol, info in sym_info.items():
        eff[symbol] = {"base": info["base"],
                       "defining_address":
                           info["defining_address"],
                       "rows": list(info["rows"])}
    # apply overrides: the migrated record's symbol becomes
    # its clean name; model it as a NEW symbol entry whose
    # rows are the migrated addresses, removed from the old
    # symbol's rows.
    for addr, clean in migrated.items():
        old = rows[addr]["symbol"]
        if old == clean:
            continue
        eff[old]["rows"] = [a for a in eff[old]["rows"]
                            if a != addr]
        key = clean
        if key not in eff:
            eff[key] = {"base": base_of(clean, addr),
                        "defining_address": addr, "rows": []}
        eff[key]["rows"].append(addr)
    eff = {s: i for s, i in eff.items() if i["rows"]}
    _, conflicts, _ = gen.assign_clean_names(rows, eff,
                                             shipped)
    clean_of = {s: i["clean_name"] for s, i in eff.items()}
    duplicates = [tuple(c) for c in conflicts
                  if c[0] not in ("<unassigned>",
                                  "<inconsistent-state>")]
    not_landing, renamed_others = [], []
    for symbol, info in eff.items():
        for addr in info["rows"]:
            if addr not in migrated and addr not in shipped:
                # converted after the shipped registry was
                # generated: no on-disk name to preserve.
                # (It still takes part in the duplicate
                # computation via clean_of.)
                continue
            want = migrated.get(addr, shipped.get(addr))
            if clean_of[symbol] != want:
                if addr in migrated:
                    not_landing.append(
                        (addr, want, clean_of[symbol]))
                else:
                    renamed_others.append(
                        (addr, want, clean_of[symbol]))
    return {"duplicates": duplicates,
            "not_landing": not_landing,
            "renamed_others": renamed_others}


def greedy_stageable(candidates):
    """candidates: {addr: clean_name} in staging order.
    Returns (stageable dict, refused {addr: reason})."""
    staged = {}
    refused = {}
    for addr, clean in candidates.items():
        trial = dict(staged)
        trial[addr] = clean
        v = simulate(trial)
        if not v["duplicates"] and not v["not_landing"] \
                and not v["renamed_others"]:
            staged = trial
        else:
            refused[addr] = {k: v[k] for k in v if v[k]}
        print(f"greedy {addr}: "
              f"{'staged' if addr in staged else 'refused'} "
              f"({len(staged)}/{len(candidates)})", flush=True)
    return staged, refused


if __name__ == "__main__":
    rows, sym_info, shipped = model()
    reg = json.loads(
        (DECOMP / "cleanup" / "name-registry.json").read_text())
    # Task LK faithfulness: the model (the generator's own
    # code over the shipped registry as carried state) must
    # never rename a BYSTANDER — an entry whose symbol text
    # is unchanged since the registry was written. Entries
    # whose own symbol changed (ported / renamed by a later
    # tranche) are first-party and are reported, not
    # asserted against.
    bad, first_party, missing = [], [], 0
    for a, e in reg["entries"].items():
        if not (DECOMP / e["source"]).exists():
            missing += 1
            continue
        info = sym_info.get(e["symbol"])
        if info is not None and \
                info["clean_name"] == e["clean_name"]:
            continue
        cur = rows.get(a, {}).get("symbol")
        if cur == e["symbol"]:
            bad.append(a)
        else:
            first_party.append(a)
    print(f"faithfulness: {len(bad)} bystander mismatches, "
          f"{len(first_party)} first-party (symbol changed), "
          f"{missing} missing-source entries skipped",
          flush=True)
    if bad:
        print(bad[:5])
        sys.exit(1)
    if first_party:
        print("first-party:", first_party[:10], flush=True)
    if len(sys.argv) > 1:
        cand = json.loads(Path(sys.argv[1]).read_text())
        out_name = sys.argv[2] if len(sys.argv) > 2 \
            else "stageable-out.json"
    else:
        b1 = json.loads((HERE / "b1-order.json").read_text())
        # reverse order: tail-first within collision
        # subgroups — a subgroup migrates safely from its
        # tail backwards, so the greedy sees the tail
        # members already staged when it reaches the head.
        cand = {r["address"]: r["symbol_var"]
                for r in reversed(b1["batch"])}
        out_name = "batch-stageable.json"
    staged, refused = greedy_stageable(cand)
    print(f"candidates {len(cand)}: stageable {len(staged)}, "
          f"refused {len(refused)}", flush=True)
    (HERE / out_name).write_text(json.dumps(
        {"stageable": staged, "refused": refused},
        indent=1, sort_keys=True))
