#!/usr/bin/env python3
"""Task MN selection: ML's callee-closed 25, re-verified fresh.

The pool is Task ML's callee-closed set as re-derived by
mn_census.py (pool 119 - blocked 94 = 25, blocked set
faithful to ml-census2.json). Eligibility is RE-VERIFIED
record by record on the CURRENT tree with select_b1.py's
criteria as Task MK applied them (registry source ==
ledger source, C source, unambiguous clean name, not
already migrated, source present and unshared, not a
derivation-diff record, not in a tranche active set,
callees bindable, entry symbol defined in the source).
The tree has moved since ML: Task MQ integrated Task
MM's payload (41 promotions, 6 demotions) after ML's
census. Any of the 25 whose standing changed there is
classified with its current state and is NOT touched by
this batch — a migration restates a C standing, and a
record that no longer holds one has nothing to restate.
"""
import glob as globmod
import json
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(DECOMP / "cwork" / "tools"))
import name_registry as nr  # noqa: E402
from mk_select import collect_addrs, active_sets  # noqa: E402

CONVERTED = {"C-byte", "C-semantic", "C-semantic (out-of-census)"}


def load(p):
    return json.loads((DECOMP / p).read_text())


def main():
    led = load("ledger.json")
    reg = load("cleanup/name-registry.json")
    entries = reg["entries"]
    by_clean = reg["by_clean_name"]
    sweep = load("cwork/it/derivation-sweep.json")
    diff_addrs = {d["address"].lower() for d in sweep["diffs"]}
    census = json.loads((HERE / "mn-census.json").read_text())
    pool = census["closed_records"]
    assert len(pool) == 25
    active = active_sets()

    build_idx = {}
    pats = ["cwork/ij2/population.json", "cwork/ij3/population.json",
            "cwork/ij4/population.json", "cwork/ij5/population.json",
            "cwork/ij5/pool.json", "cwork/ij7/population.json",
            "cwork/ij8/population.json", "cwork/ir5/pool.json",
            "cwork/ir4/pool.json", "cwork/ir3/pool.json",
            "cwork/ir2/pool.json", "cwork/ir/pool.json",
            "cwork/it/pilot-pool.json"]
    extra = sorted(
        globmod.glob(str(DECOMP / "cwork" / "*" / "pool.json")) +
        globmod.glob(str(DECOMP / "cwork" / "*" / "population.json")))
    pats += [str(Path(p).relative_to(DECOMP)) for p in extra
             if str(Path(p).relative_to(DECOMP)) not in pats]
    for pat in pats:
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
        if ent["symbol"] != ent["clean_name"]:
            return False
        if Path(ent["source"]).stem != ent["clean_name"]:
            return False
        text = (DECOMP / ent["source"]).read_text(errors="ignore")
        return not addrtok_re.search(text) \
            and not ext_re.search(text)

    eligible, rejected = [], {}
    for crec in pool:
        addr = crec["address"].lower()
        ent = entries.get(addr)
        row = led.get(addr)
        cc = row.get("c_conversion") if row else None
        reason = None
        if ent is None:
            reason = "no-registry-entry"
        elif not ent["named"]:
            reason = "no-longer-named"
        elif not isinstance(cc, dict) \
                or cc.get("form") not in CONVERTED:
            form = cc.get("form") if isinstance(cc, dict) else None
            reason = f"not-a-converted-ledger-row (form={form})"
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
        else:
            cs = callees(ent["source"])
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

    out = {
        "pool_25": len(pool),
        "batch_n": len(eligible),
        "rejected_from_pool": rejected,
    }
    (HERE / "mn-batch.json").write_text(json.dumps(
        {"records": eligible}, indent=1, sort_keys=True))
    (HERE / "mn-selection.json").write_text(json.dumps(
        out, indent=1, sort_keys=True))
    cands = {r["address"]: r["symbol_var"] for r in eligible}
    (HERE / "mn-candidates.json").write_text(json.dumps(
        cands, indent=1, sort_keys=True))
    print(json.dumps({k: v for k, v in out.items()
                      if k != "rejected_from_pool"}, indent=1))
    for a, r in sorted(rejected.items()):
        print(" REJECT", a, r)
    for r in eligible:
        print(" BATCH", r["address"], r["symbol_base"], "->",
              r["symbol_var"], r["build"], f'({r["build_src"]})',
              r["src"])
    return 0


if __name__ == "__main__":
    sys.exit(main())
