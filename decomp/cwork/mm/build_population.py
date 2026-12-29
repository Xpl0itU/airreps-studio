#!/usr/bin/env python3
"""Task MM: build the recipe-sensitivity union population from the
cited tranche artefacts. Read-only over the sources; writes
mm/population.json. Every set is reconstructed from its tranche's
own machine artefacts where they exist, else from the RESULTS text
(named addresses), and the provenance is recorded per record."""
import json
from pathlib import Path

HERE = Path(__file__).resolve().parent
CW = HERE.parent
DECOMP = CW.parent

led = json.loads((DECOMP / "ledger.json").read_text())

pop = {}  # addr -> entry


def add(addr, source_tranche, mechanism, recorded):
    e = pop.setdefault(addr, {"address": addr, "sources": [],
                              "mechanisms": [], "recorded": {}})
    if source_tranche not in e["sources"]:
        e["sources"].append(source_tranche)
    m = {"tranche": source_tranche, "mechanism": mechanism,
         "recorded": recorded}
    if m not in e["mechanisms"]:
        e["mechanisms"].append(m)


def builds_from_base_tables(prefix):
    """ij-style base tables: {rows:[{address, build, baseline,...}]}"""
    out = {}
    for f in sorted(CW.glob(f"{prefix}/base-table-*.json")):
        d = json.loads(f.read_text())
        for r in d.get("rows", []):
            out[r["address"]] = r.get("build")
    return out


# --- IJ2 / IJ3 / IJ4 baseline exclusions -------------------------------
ij_builds = {}
for t in ("ij2", "ij3", "ij4"):
    ij_builds.update(builds_from_base_tables(t))
for t, label in (("ij2", "IJ2"), ("ij3", "IJ3"), ("ij4", "IJ4")):
    d = json.loads((CW / t / "baseline-excluded.json").read_text())
    for r in d:
        addr = r["address"]
        meas = r.get("measured_verdict") or r.get("baseline_verdict")
        add(addr, label,
            "baseline measured coverage-partial under the standing "
            "fw-opt recipe (IJ baseline exclusion); ledger standing "
            "not reproduced, coverage shortfall only",
            {"measured_verdict": meas,
             "comparable": r.get("comparable"),
             "failures": r.get("failures"),
             "blocks": r.get("blocks"),
             "build": ij_builds.get(addr)})

# --- IS2 pair -----------------------------------------------------------
add("0x0836457c", "IS2",
    "caller baseline via the IS driver route measured "
    "coverage-partial (98 comparable, 0 failures, blocks 13/24) "
    "against a C-semantic standing (Task GJ); shortfall is "
    "coverage only",
    {"measured_verdict": "coverage-partial", "comparable": 98,
     "failures": 0, "blocks": "13/24"})
add("0x0834f110", "IS2",
    "driver-route baseline never completed: the record stalled "
    "the IS daemon for 24 min and its IS2 run was still in flight "
    "at report time; no verdict ever taken via the driver route "
    "against its C-semantic standing (Task GJ)",
    {"measured_verdict": None})

# --- JR coverage drift --------------------------------------------------
jr_blocks = {"0x081fa320": "block 0x081fa378 unexercised",
             "0x0821e264": "1/9 blocks unexercised",
             "0x08274ef8": "block 0x08274f14 unexercised",
             "0x0828b074": "1/3 blocks unexercised"}
for addr, blk in jr_blocks.items():
    gt = addr in ("0x081fa320", "0x08274ef8")
    add(addr, "JR",
        "coverage drift: semantic PASS in both engines, but the "
        "current coverage case set leaves one block unexercised "
        f"({blk}) where the band2-era standing recorded full "
        "coverage; " + ("the Python ground-truth reference "
        "reproduces the new result identically, so the drift is "
        "engine-independent (standing-vs-current-tooling)"
        if gt else "recorded by JR as the same drift class"),
        {"measured_verdict": "C-semantic (coverage-partial)",
         "ground_truth_reproduced": gt})

# --- IT2 baseline refusals ----------------------------------------------
rows = {}
for line in (CW / "it2" / "it2-rows.jsonl").read_text().splitlines():
    if line.strip():
        r = json.loads(line)
        rows[r["address"]] = r  # last wins
it2_build = {}
for f in sorted((CW / "it2").glob("chunk-*.json")):
    d = json.loads(f.read_text())
    for r in d.get("records", []):
        it2_build[r["address"]] = r.get("build")
for addr, r in rows.items():
    if r.get("status") != "validation-failed":
        continue
    probs = "; ".join(r.get("problems", []))
    b = r.get("baseline") or {}
    add(addr, "IT2",
        f"baseline-leg refusal in clean-name migration gate: "
        f"{probs} (driver route, before any rename question)",
        {"measured_verdict": b.get("verdict"),
         "comparable": b.get("comparable"),
         "failures": b.get("failures"),
         "blocks": (f"{b.get('blocks_covered')}/{b.get('blocks_total')}"
                    if b.get("blocks_total") is not None else None),
         "build": it2_build.get(addr)})

# --- MF pair --------------------------------------------------------------
mf_batch = {r["address"]: r
            for r in json.loads((CW / "mf" / "mf-batch.json")
                                .read_text())["records"]}
add("0x0825c4bc", "MF",
    "baseline-leg refusal in clean-name migration gate: baseline "
    "verdict FAIL (34 comparable, 1 failure, blocks 4/5) against "
    "a C-semantic standing under the recorded build; baseline == "
    "variant on every field (rename neutral) — the IT2 "
    "recipe-sensitivity shape",
    {"measured_verdict": "FAIL", "comparable": 34, "failures": 1,
     "blocks": "4/5",
     "build": mf_batch.get("0x0825c4bc", {}).get("build")})
add("0x08238184", "MF",
    "recorded build llvm-et@-Os (pool-harvest) is unbuildable "
    "through the driver route: the route's clang rejects the "
    "GCC-only flag '-fno-isolate-erroneous-paths-dereference' at "
    "the baseline leg's compile; deterministic error across two "
    "runs; no verdict exists to hold against",
    {"measured_verdict": None,
     "build": mf_batch.get("0x08238184", {}).get("build")})

# --- JD batch-1 baseline exclusions ---------------------------------------
jd_mech = {"0x081fb38c": "coverage-partial", "0x08219c40": "coverage-partial",
           "0x0821a79c": "coverage-partial", "0x082375c4": "coverage-partial",
           "0x0828c26c": "coverage-partial", "0x082b2a1c": "coverage-partial",
           "0x08225e0c": "no-comparable"}
# figures from the jd C tables where present
jd_fig = {}
for f in sorted((CW / "jd").glob("table-c*.json")) + \
         [CW / "jd" / "table-probe-c.json"]:
    if not f.exists():
        continue
    d = json.loads(f.read_text())
    items = d if isinstance(d, list) else d.get("rows", [])
    for r in items:
        a = r.get("address")
        if a in jd_mech:
            b = r.get("baseline") or r
            jd_fig[a] = {"measured_verdict": b.get("verdict"),
                         "comparable": b.get("comparable"),
                         "failures": b.get("failures"),
                         "blocks": (f"{b.get('blocks_covered')}/"
                                    f"{b.get('blocks_total')}"
                                    if b.get("blocks_total") is not None
                                    else None),
                         "build": r.get("build")}
for addr, mv in jd_mech.items():
    rec = jd_fig.get(addr) or {"measured_verdict": mv}
    add(addr, "JD",
        f"baseline exclusion in shared-helpers batch 1: baseline "
        f"measured {mv} under the chain recipe, standing not "
        f"reproduced; variant never run",
        rec)

# --- IV4 keep-rule case ---------------------------------------------------
add("0x081fcf2c", "IV4",
    "keep-rule comparability case (not a standing defect): the "
    "v2 restatement variant measured strictly stronger evidence "
    "(89 comparable, 0 failures, blocks 12/12) than its baseline "
    "(80 comparable, 0 failures, blocks 12/12) but was discarded "
    "because the exact-hold keep rule requires comparable EQUAL; "
    "standing port unchanged",
    {"baseline": {"comparable": 80, "failures": 0, "blocks": "12/12"},
     "variant": {"comparable": 89, "failures": 0, "blocks": "12/12"}})

# --- HG 117 config-sensitive ----------------------------------------------
sweep = json.loads((CW / "hg-sweep-results.json").read_text())
toggle = json.loads((CW / "hg-toggle-results.json").read_text())
hgpop = {r["address"]: r
         for r in json.loads((CW / "population-hg.json")
                             .read_text())["functions"]}
hg_excl = {"0x081cad98": "re-classed FAIL by HG itself (chain-fix "
                         "effect, ext-target half of HE's fix)",
           "0x081d719c": "genuine callees effect, promoted by HG "
                         "itself"}
hg117 = [a for a in toggle if a not in hg_excl]
assert len(hg117) == 117, len(hg117)
for addr in hg117:
    hp = hgpop.get(addr, {})
    sw = sweep.get(addr, {})
    tg = toggle.get(addr, {})
    add(addr, "HG",
        "config-sensitive: verdict class changed between the era "
        "chain and HG's post-GI sweep configuration identically "
        "with the callees declaration declared and suppressed "
        "(toggle control), so the change is a sweep-config vs "
        "era-chain artefact, not a callees effect; HG took no "
        "standing action on sweep evidence alone",
        {"era_config": hp.get("config"),
         "era_form": hp.get("form"),
         "prior_build": (hp.get("prior") or {})
                        .get("probe_semantic_build"),
         "prior_source": (hp.get("prior") or {}).get("probe_source"),
         "sweep_verdict": sw.get("verdict"),
         "sweep_comparable": sw.get("comparable"),
         "sweep_blocks": (f"{sw.get('blocks_covered')}/"
                          f"{sw.get('blocks_total')}"
                          if sw.get("blocks_total") is not None
                          else None),
         "toggle_suppressed_verdict": tg.get("verdict")})

# --- attach current ledger standing ---------------------------------------
for addr, e in pop.items():
    r = led.get(addr)
    if r is None:
        e["ledger_row"] = False
        e["standing"] = None
        continue
    e["ledger_row"] = True
    cc = r.get("c_conversion") or {}
    e["standing"] = cc.get("form")  # None => asm stay
    e["standing_by"] = cc.get("by")
    e["source"] = cc.get("source")
    e["size"] = r.get("size")
    psb = cc.get("probe_semantic_build")
    if psb:
        e["ledger_probe_semantic_build"] = psb
    # recorded build resolution: tranche artefact > ledger psb > default
    rb = None
    for m in e["mechanisms"]:
        b = (m["recorded"] or {}).get("build") or \
            (m["recorded"] or {}).get("prior_build")
        if b:
            rb = b
            break
    e["recorded_build"] = rb or psb or "gcc13@-Os"
    e["recorded_build_src"] = ("tranche-artefact" if rb else
                               "ledger" if psb else "chain-default")

out = {"task": "MM",
       "rule": "union of the recipe-sensitivity sets cited in the "
               "MM brief, deduplicated by address; HG set = the "
               "119 toggle-control records minus the 2 HG resolved "
               "itself (0x081cad98, 0x081d719c) = 117",
       "hg_excluded": hg_excl,
       "count": len(pop),
       "records": [pop[a] for a in sorted(pop)]}
(HERE / "population.json").write_text(json.dumps(out, indent=1))

from collections import Counter
print("union count:", len(pop))
print("per-source memberships:",
      dict(Counter(s for e in pop.values() for s in e["sources"])))
print("multi-source records:",
      {a: e["sources"] for a, e in pop.items() if len(e["sources"]) > 1})
print("standings:", dict(Counter(str(e.get("standing"))
                                 for e in pop.values())))
print("recorded builds:", dict(Counter(e["recorded_build"]
                                       for e in pop.values())))
print("no ledger row:", [a for a, e in pop.items()
                         if not e.get("ledger_row")])
print("no source:", [a for a, e in pop.items()
                     if e.get("ledger_row") and not e.get("source")])
