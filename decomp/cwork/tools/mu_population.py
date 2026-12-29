#!/usr/bin/env python3
"""mu_population — Task MU population: the coverage-partial
1–2-uncovered-block tail, fresh-censused from the live
ledger, excluding every record already re-adjudicated on
the current (post-KZ-fix) chain by Task KZ (pilot + reach
sample) or Task LN (the poisoned-derivation population).

Class rule (the row's OWN class token, per RESULTS-KS):
the class named in the row's own "STAY asm: <class>"
verdict phrase — a unit row whose reason embeds its head's
coverage-partial outcome is a unit row, not a tail record.

Priors are harvested from the payload of the tranche
named in the row's `by` field (gu_population pattern),
falling back to any adjudication payload carrying a
complete prior for the address. JR provenance discipline:
entries whose prior cannot be harvested carry no row
(they are counted, not silently dropped).

Outputs (decomp/cwork/):
  population-mu.json     — the full population
  population-mu-a.json   — even indices of the
  population-mu-b.json     odd indices, the population
                           sorted by (uncovered, address)
  mu/census-mu.json      — the full asm class census +
                           tail accounting
  mu/borrowed-candidates.json — sha256 of every candidate
                           file the population's priors
                           name, read from the shared
                           tree's uncommitted stratum
                           (the copies are inputs, never
                           committed — MM precedent)
Run with the decomp-tools venv python.
"""
import hashlib
import json
import re
from collections import Counter
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CW = DECOMP / "cwork"
SHARED = (Path.home() / "workspace/airreps/fork-rewrite/decomp")


def own_class(reason):
    m = re.search(r"STAY asm:\s*([a-z\- ]+?)(?:\s—|\s\(|:)", reason)
    tok = m.group(1).strip() if m else ""
    for name in ("coverage-partial", "no-candidate",
                 "no-comparable", "fragment"):
        if tok.startswith(name):
            return name
    if tok.startswith("unit"):
        return "unit-alternate"
    if tok.startswith("divergence"):
        return "divergence-convicted"
    if tok:
        return "other:" + tok
    if "CONVICTED" in reason:
        return "divergence-convicted"
    return "other:unparsed"


_payloads = {}


def payload(path):
    if path not in _payloads:
        d = json.loads(path.read_text())
        _payloads[path] = d.get("adjudications", d)
    return _payloads[path]


def all_payloads():
    for p in sorted(CW.glob("adjudication-*.json")):
        try:
            rows = payload(p)
        except (OSError, json.JSONDecodeError):
            continue
        if isinstance(rows, dict):
            yield p.name, rows


def prior_for(addr_s, by):
    """Standing prior from the `by` tranche's payload,
    else any payload carrying a complete one."""
    want = None
    if by:
        tag = by.replace("Task ", "").lower()
        want = f"adjudication-{tag}.json"
    fallback = None
    for name, rows in all_payloads():
        e = rows.get(addr_s)
        if not isinstance(e, dict):
            continue
        ps, pb = e.get("probe_source"), \
            e.get("probe_semantic_build")
        if not ps or not pb:
            continue
        prior = {"probe_source": ps,
                 "probe_semantic_build": pb,
                 "size_correction": e.get("size_correction")}
        if name == want:
            return prior
        if fallback is None:
            fallback = prior
    return fallback


def main():
    led = json.loads((DECOMP / "ledger.json").read_text())
    classes, cbytes = Counter(), Counter()
    tail = []
    for addr_s, row in sorted(led.items()):
        cc = row.get("c_conversion")
        if not isinstance(cc, dict) or cc.get("form") != "asm":
            continue
        reason = cc.get("reason") or cc.get("proof") or ""
        c = own_class(reason)
        classes[c] += 1
        cbytes[c] += row.get("size", 0)
        if c != "coverage-partial":
            continue
        m = re.search(r"(?:coverage|blocks)\s+(\d+)/(\d+)",
                      reason)
        if not m:
            continue
        cov, tot = int(m.group(1)), int(m.group(2))
        if tot - cov not in (1, 2):
            continue
        mc = re.search(r"(\d+) comparable", reason)
        unc_m = re.search(r"\(uncovered ([^)]*)\)", reason)
        tail.append({
            "address": addr_s, "size": row["size"],
            "census_row": True, "origin": cc.get("by"),
            "uncovered_n": tot - cov,
            "old_formed": {
                "comparable": int(mc.group(1)) if mc else None,
                "blocks_total": tot, "blocks_covered": cov,
                "blocks_uncovered": (
                    re.findall(r"0x[0-9a-f]+", unc_m.group(1))
                    if unc_m else None)},
        })

    ln_pop = {e["address"] for e in json.loads(
        (CW / "population-ln.json").read_text())["functions"]}
    kz_pilot = {e["address"] for e in json.loads(
        (CW / "population-kz-pilot.json").read_text())
        ["functions"]}
    kz_reach = set(json.loads(
        (CW / "kz-reach-raw.json").read_text()).keys())
    done = ln_pop | kz_pilot | kz_reach
    fresh = [t for t in tail if t["address"] not in done]

    pool, noprior = [], []
    for t in fresh:
        prior = prior_for(t["address"], t["origin"])
        t["prior"] = prior
        (pool if prior else noprior).append(t)
    pool.sort(key=lambda t: (t["uncovered_n"], t["address"]))

    cand = {}
    for t in pool:
        rel = t["prior"]["probe_source"]
        p = SHARED / rel
        if p.exists():
            cand[rel] = hashlib.sha256(
                p.read_bytes()).hexdigest()
        else:
            cand[rel] = None
    (CW / "mu").mkdir(exist_ok=True)
    (CW / "mu" / "borrowed-candidates.json").write_text(
        json.dumps(cand, indent=1, sort_keys=True))
    missing_files = [k for k, v in cand.items() if v is None]

    base = {"task": "MU", "kind": "coverage-partial tail "
            "(1-2 uncovered), not re-run on the fixed chain",
            "count": len(pool)}
    (CW / "population-mu.json").write_text(json.dumps(
        {**base, "functions": pool}, indent=1))
    for tag, part in (("a", pool[0::2]), ("b", pool[1::2])):
        (CW / f"population-mu-{tag}.json").write_text(
            json.dumps({**base, "count": len(part),
                        "functions": part}, indent=1))
    census = {
        "ledger_rows": len(led),
        "asm_total": sum(classes.values()),
        "classes": {c: {"n": classes[c], "census_bytes":
                        cbytes[c]} for c in classes},
        "tail_ledger_figures": len(tail),
        "tail_already_on_fixed_chain": len(tail) - len(fresh),
        "tail_fresh": len(fresh),
        "tail_fresh_with_prior": len(pool),
        "tail_fresh_no_prior": [t["address"] for t in noprior],
        "strata": dict(Counter(t["uncovered_n"]
                               for t in pool)),
        "candidate_files": len(cand),
        "candidate_files_missing_in_shared": missing_files,
    }
    (CW / "mu" / "census-mu.json").write_text(
        json.dumps(census, indent=1))
    print(json.dumps(census, indent=1))


if __name__ == "__main__":
    main()
