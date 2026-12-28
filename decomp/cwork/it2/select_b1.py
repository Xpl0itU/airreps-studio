#!/usr/bin/env python3
"""Task IT2 selection: B1 part 1.

B1 (RESULTS-IT §4) = named, callee-closed rows of the shipped
registry. This script recomputes the set from the CURRENT
registry + ledger + sources, with the batch's exclusions:

  * C records only (Rust migrates in a later batch);
  * not already migrated (registry symbol != clean name);
  * source present on disk and identical to the ledger path;
  * source not shared with another converted row (shared-file
    groups are B4-entangled: member rows cannot be repointed
    without their own gates);
  * not in the derivation-diff 101 (B4 class);
  * not in a running tranche's active set (IJ6 drawn, IR5
    pool+draw, IV2 selections) and source not git-dirty;
  * callee-closed in the bindable sense: every ext_<addr>
    token in the source names a registry entry that is named
    AND whose clean name is in by_clean_name (an ambiguous
    clean name refuses binding, so a caller binding it cannot
    migrate yet — stricter than the closure census, which
    counted named-ness only; both counts are reported).

Order (§4 B1 order): subsystem bt, then reference / startup /
ultra / nvdm, then any other subsystem alphabetically, then
app; address ascending inside a subsystem. The batch is the
first 150 of that order.
"""
import json
import re
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
ROOT = DECOMP.parent
sys.path.insert(0, str(DECOMP / "cwork" / "tools"))
import name_registry as nr  # noqa: E402

CONVERTED = {"C-byte", "C-semantic", "C-semantic (out-of-census)"}
BATCH_N = 150
SUB_ORDER = ["bt", "reference", "startup", "ultra", "nvdm"]


def load(p):
    return json.loads((DECOMP / p).read_text())


def addr_set(list_of_dicts):
    return {d["address"].lower() for d in list_of_dicts
            if isinstance(d, dict) and "address" in d}


def main():
    led = load("ledger.json")
    reg = load("cleanup/name-registry.json")
    entries = reg["entries"]
    by_clean = reg["by_clean_name"]
    sweep = load("cwork/it/derivation-sweep.json")
    diff_addrs = {d["address"].lower() for d in sweep["diffs"]}

    active = {}
    for a in addr_set(load("cwork/ij6/attempt-drawn.json")):
        active[a] = "ij6-drawn"
    for f in ("cwork/ir5/pool.json", "cwork/ir5/draw.json"):
        for a in addr_set(load(f)):
            active[a] = "ir5"
    for f in ("cwork/iv2/sel-b1.json", "cwork/iv2/sel-b2.json",
              "cwork/iv2/sel-b3.json", "cwork/iv2/sel-b4.json",
              "cwork/iv2/sel-batch2.json"):
        for a in addr_set(load(f)):
            active[a] = "iv2"

    dirty = subprocess.run(
        ["git", "status", "--porcelain", "--", "decomp/src"],
        capture_output=True, text=True, cwd=ROOT).stdout
    dirty_src = {ln[3:].split(" -> ")[-1][len("decomp/"):]
                 for ln in dirty.splitlines() if ln.strip()}

    # build-config index: ledger probe_semantic_build wins,
    # then harvested pool/population files, then the default.
    build_idx = {}
    import glob as globmod
    for pat in ("cwork/ij2/population.json", "cwork/ij3/population.json",
                "cwork/ij4/population.json", "cwork/ij5/population.json",
                "cwork/ij5/pool.json", "cwork/ij7/population.json",
                "cwork/ij8/population.json", "cwork/ir5/pool.json",
                "cwork/ir4/pool.json", "cwork/ir3/pool.json",
                "cwork/ir2/pool.json", "cwork/ir/pool.json",
                "cwork/it/pilot-pool.json"):
        for f in globmod.glob(str(DECOMP / pat)):
            try:
                d = json.loads(Path(f).read_text())
            except Exception:
                continue
            rows = d.values() if isinstance(d, dict) else d
            for r in rows:
                if isinstance(r, dict) and "address" in r \
                        and "build" in r:
                    build_idx.setdefault(r["address"].lower(),
                                         r["build"])

    def build_for(addr, cc):
        psb = cc.get("probe_semantic_build")
        if isinstance(psb, str):
            return psb, "ledger-probe_semantic_build"
        if addr in build_idx:
            return build_idx[addr], "pool-harvest"
        return "gcc13@-Os", "default"

    # source -> converted rows sharing it
    src_rows = {}
    for addr_s, row in led.items():
        cc = row.get("c_conversion")
        if isinstance(cc, dict) and cc.get("form") in CONVERTED:
            src_rows.setdefault(cc.get("source"), []).append(
                addr_s.lower())

    ext_re = re.compile(r"ext_([0-9a-f]{8})")
    addrtok_re = re.compile(r"_[0-9a-f]{8}\b")
    ambiguous_names = {a["clean_name"]
                       for a in reg["ambiguous_clean_names"]}

    def callees(src_rel):
        text = (DECOMP / src_rel).read_text(errors="ignore")
        return {"0x" + m.group(1) for m in ext_re.finditer(text)}

    def fully_migrated(ent):
        """Entry symbol already clean is not enough: the file
        must also carry the clean name and the source must be
        free of address-shaped tokens (the pilot's grep gate)."""
        if ent["symbol"] != ent["clean_name"]:
            return False
        if Path(ent["source"]).stem != ent["clean_name"]:
            return False
        text = (DECOMP / ent["source"]).read_text(errors="ignore")
        return not addrtok_re.search(text) \
            and not ext_re.search(text)

    eligible, rejected, census_closed = [], {}, 0
    named_rows = 0
    for addr, ent in sorted(entries.items()):
        if not ent["named"]:
            continue
        named_rows += 1
        row = led.get(addr)
        cc = row.get("c_conversion") if row else None
        reason = None
        if not isinstance(cc, dict) or cc.get("form") not in CONVERTED:
            reason = "not-a-converted-ledger-row"
        elif ent["source"] != cc.get("source"):
            reason = "registry-source-differs-from-ledger"
        elif not ent["source"].endswith(".c"):
            reason = "rust-source (later batch)"
        elif ent["clean_name"] in ambiguous_names:
            reason = "ambiguous-clean-name"
        elif fully_migrated(ent):
            reason = "already-migrated"
        elif not (DECOMP / ent["source"]).exists():
            reason = "source-missing"
        elif len(src_rows.get(ent["source"], [])) > 1:
            reason = "shared-source"
        elif addr in diff_addrs:
            reason = "derivation-diff (B4)"
        elif addr in active:
            reason = f"active-set:{active[addr]}"
        elif ent["source"] in dirty_src:
            reason = "git-dirty"
        else:
            cs = callees(ent["source"])
            census_unnamed = [c for c in cs
                              if c not in entries
                              or not entries[c]["named"]]
            if not census_unnamed:
                census_closed += 1
            unbindable = [c for c in cs
                          if c not in entries
                          or not entries[c]["named"]
                          or entries[c]["clean_name"] not in by_clean]
            if unbindable:
                reason = f"callee-not-bindable {sorted(unbindable)[:3]}"
            elif ent["symbol"] not in nr.definition_names(
                    DECOMP / ent["source"]):
                reason = "symbol-not-defined-in-source"
        if reason:
            rejected[addr] = reason
            continue
        build, build_src = build_for(addr, cc)
        eligible.append({
            "address": addr, "size": row["size"],
            "src": ent["source"], "build": build,
            "build_src": build_src,
            "symbol_base": ent["symbol"],
            "symbol_var": ent["clean_name"],
            "kind": "c", "form": cc["form"],
            "subsystem": ent["source"].split("/")[1],
        })

    def order_key(r):
        sub = r["subsystem"]
        if sub in SUB_ORDER:
            grp = (0, SUB_ORDER.index(sub))
        elif sub == "app":
            grp = (2, 0)
        else:
            grp = (1, sub)
        return (grp, r["address"])

    eligible.sort(key=order_key)
    batch = eligible[:BATCH_N]
    rest = eligible[BATCH_N:]
    out = {
        "named_rows_in_registry": named_rows,
        "callee_closed_census_definition": census_closed,
        "eligible_bindable": len(eligible),
        "batch_n": len(batch),
        "remaining_after_batch": len(rest),
        "batch_by_subsystem": {},
        "rejected": rejected,
    }
    for r in batch:
        out["batch_by_subsystem"][r["subsystem"]] = \
            out["batch_by_subsystem"].get(r["subsystem"], 0) + 1
    (HERE / "b1-order.json").write_text(json.dumps(
        {"batch": batch, "rest": rest}, indent=1, sort_keys=True))
    (HERE / "selection.json").write_text(json.dumps(
        out, indent=1, sort_keys=True))
    print(json.dumps(out, indent=1)[:1200])
    from collections import Counter
    print("rejection classes:",
          dict(Counter(v.split(" ")[0].split(":")[0]
                       for v in rejected.values())))
    return 0


if __name__ == "__main__":
    sys.exit(main())
