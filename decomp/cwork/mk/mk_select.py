#!/usr/bin/env python3
"""Task MK selection: B1 FINAL batch.

The pool is Task IT2's never-in-batch remainder: the 216
records of it2/b1-order.json's "rest" (all app subsystem),
in IT2's established order. Eligibility is RE-VERIFIED fresh
on the current tree (post-MF registry, fixed generator)
with select_b1.py's criteria unchanged, plus the
currently-running tranches' active sets (IR8/IR9 draws and
selections, which postdate IT2's selection). The batch is
every still-eligible record NOT in Task MF's batch — the
66 never-in-batch records of RESULTS-MF §7. MF's two
baseline-leg refusals remain in the MF batch set and are
excluded with it: they are the re-certification tranche's
property and are never touched here. Every pool record
that fails re-verification is classified with its reason
and stays in the B1 remainder.
"""
import glob as globmod
import json
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
ROOT = DECOMP.parent
sys.path.insert(0, str(DECOMP / "cwork" / "tools"))
import name_registry as nr  # noqa: E402

CONVERTED = {"C-byte", "C-semantic", "C-semantic (out-of-census)"}
BATCH_N = 66


def load(p):
    return json.loads((DECOMP / p).read_text())


def collect_addrs(obj, out):
    if isinstance(obj, dict):
        a = obj.get("address")
        if isinstance(a, str):
            out.add(a.lower())
        for v in obj.values():
            collect_addrs(v, out)
    elif isinstance(obj, list):
        for v in obj:
            collect_addrs(v, out)


def active_sets():
    active = {}
    pats = ("cwork/ir8/draw8.json", "cwork/ir8/sel-*.json",
            "cwork/ir8/port-meta-*.json",
            "cwork/ir9/draw9.json", "cwork/ir9/sel-*.json",
            "cwork/ir9/port-meta-*.json")
    for pat in pats:
        for f in sorted(globmod.glob(str(DECOMP / pat))):
            s = set()
            try:
                collect_addrs(json.loads(Path(f).read_text()), s)
            except Exception:
                continue
            tag = str(Path(f).relative_to(DECOMP))
            for a in s:
                active.setdefault(a, tag)
    return active


def main():
    led = load("ledger.json")
    reg = load("cleanup/name-registry.json")
    entries = reg["entries"]
    by_clean = reg["by_clean_name"]
    sweep = load("cwork/it/derivation-sweep.json")
    diff_addrs = {d["address"].lower() for d in sweep["diffs"]}
    rest = load("cwork/it2/b1-order.json")["rest"]
    assert len(rest) == 216, len(rest)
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
    for row216 in rest:
        addr = row216["address"].lower()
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

    # MK is the B1 FINAL batch: every still-eligible record
    # NOT in Task MF's batch (MF's 148 migrated now fail the
    # already-migrated check anyway; its 2 baseline-leg
    # refusals stay eligible by criteria but are the
    # re-certification tranche's — excluded here by name via
    # the MF batch set, never touched).
    mf_batch = {r["address"].lower() for r in json.loads(
        (DECOMP / "cwork" / "mf" / "mf-batch.json")
        .read_text())["records"]}
    batch = [r for r in eligible
             if r["address"] not in mf_batch]
    deferred = [r for r in batch[BATCH_N:]]
    batch = batch[:BATCH_N]
    out = {
        "pool_216": len(rest),
        "still_eligible": len(eligible),
        "batch_n": len(batch),
        "eligible_deferred_beyond_batch": len(deferred),
        "rejected_from_pool": rejected,
    }
    (HERE / "mk-batch.json").write_text(json.dumps(
        {"records": batch}, indent=1, sort_keys=True))
    (HERE / "mk-selection.json").write_text(json.dumps(
        out, indent=1, sort_keys=True))
    cands = {r["address"]: r["symbol_var"] for r in batch}
    (HERE / "mk-candidates.json").write_text(json.dumps(
        cands, indent=1, sort_keys=True))
    from collections import Counter
    print(json.dumps({k: v for k, v in out.items()
                      if k != "rejected_from_pool"}, indent=1))
    print("rejection classes:", dict(Counter(
        v.split(" ")[0].split(":")[0]
        for v in rejected.values())))
    for a, r in sorted(rejected.items()):
        print(" ", a, r)
    return 0


if __name__ == "__main__":
    sys.exit(main())
