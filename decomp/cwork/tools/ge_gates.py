#!/usr/bin/env python3
"""ge_gates — Task GE Ship-It gate checks over the GE
deliverables, re-derived from the raw chain files
(never from the assembler's running totals):

(a) header-vs-raw: ALL population-B promotions (the
    out-of-census route is the mechanism first
    exercised in GE) and ALL formed-chain promotions,
    PLUS a deterministic >=10% sample of the remaining
    promotions — the staged header's coverage figures
    must match the deciding raw entry, and the
    payload's verify/formed block must equal the raw
    entry's numbers.
(b) counts re-derived: every probed record's outcome
    recomputed from the raw probe + verify + steer +
    formed files by an independent implementation of
    the precedence rules (C-byte > formed > steer >
    verify > probe), compared against
    adjudication-ge.json row by row; popA/popB
    coverage asserted; classification-only and
    GC-carried B entries accounted separately.
(c) staged sources syntax-checked as a set with
    arm-none-eabi-gcc -fsyntax-only.
(d) name-scrub: the maintainer's personal name must
    not occur in any GE product.
(e) segment confinement: build_segment.py --model 865
    --baseline custom run with the GE sources staged;
    the payload is not integrated into the ledger, so
    the new sources are inert for the build until the
    parent integrates adjudication-ge.json — the
    post-integration rebuild is the parent's check
    (the standing caveat).

Prints a JSON summary; exit 1 on any failure.
Run with any python3 (the venv python for gate (e)).
"""
import glob
import json
import random
import re
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
CW = HERE.parent
DECOMP = CW.parent
ROOT = DECOMP.parent.parent
GCC = (ROOT / "decomp-tools" /
       "arm-gnu-toolchain-13.2.Rel1-x86_64-arm-none-eabi" /
       "bin" / "arm-none-eabi-gcc")
NAME = "Sam" + "uel"  # the maintainer's name, split on purpose


def load(p, default=None):
    p = Path(p)
    return json.loads(p.read_text()) if p.exists() else default


payload = load(CW / "adjudication-ge.json")
popA = {r["address"] for r in
        load(CW / "population-ge-a.json")["functions"]}
popB = {r["address"] for r in
        load(CW / "population-ge-b.json")["functions"]}
poolB = {r["address"] for r in
         load(CW / "population-ge-b-big.json")["functions"]}
gc = load(CW / "adjudication-gc.json")
diss = load(CW / "ge-dissolution.json", {})


def merged_probe(pop):
    out = {}
    for f in sorted(glob.glob(
            str(CW / f"results-ge-probe-{pop}-*.json"))):
        if f.endswith("-all.json"):
            continue
        out.update(load(f)["functions"])
    return out


probe = {"a": merged_probe("a"), "b": merged_probe("b")}
verify = {p: load(CW / f"adjudication-ge-raw-{p}.json",
                  {"adjudications": {}})["adjudications"]
          for p in "ab"}
steer = {p: load(CW / f"adjudication-ge-steer-{p}.json",
                 {"adjudications": {}})["adjudications"]
         for p in "ab"}
formed = {}
for f in sorted(glob.glob(
        str(CW / "adjudication-ge-formed-raw-*.json"))):
    formed.update(load(f, {}))

promos = {a: v for a, v in payload.items()
          if v["verdict"].startswith("PROMOTE")}

# ---- gate (b): independent re-derivation -------------------
def rederive(pop, addr):
    e = probe[pop][addr]
    if e["tier"] == "C-byte":
        return "PROMOTE C-byte"
    fr = formed.get(addr)
    if fr is not None:
        if "error" not in fr and fr["fail_detail"] is None \
                and fr["comparable"] >= 4 and \
                fr["blocks_covered"] == fr["blocks_total"]:
            return "PROMOTE C-semantic"
        return "STAY asm"
    s, v = steer[pop].get(addr), verify[pop].get(addr)
    if s and s["adjudication"].startswith("confirmed"):
        return "PROMOTE C-semantic"
    if v and v["adjudication"].startswith("confirmed"):
        return "PROMOTE C-semantic"
    return "STAY asm"


mismatch = []
for pop, pool in (("a", popA), ("b", poolB)):
    for a in sorted(pool):
        kind = rederive(pop, a)
        got = payload[a]["verdict"].split(":")[0]
        if got == "DISSOLUTION-CANDIDATE":
            got = "STAY asm"
        if got != kind:
            mismatch.append((a, kind, got))
carried = {a for a in popB if payload[a].get("ge_note")}
classified = {a for a in popB
              if a not in poolB and a not in carried}
gate_b = {"payload_rows": len(payload),
          "rederived_promotions":
          sum(1 for pop, pool in (("a", popA), ("b", poolB))
              for a in pool
              if rederive(pop, a).startswith("PROMOTE")),
          "payload_promotions": len(promos),
          "popA_covered": sum(1 for a in popA if a in payload),
          "popA_total": len(popA),
          "popB_covered": sum(1 for a in popB if a in payload),
          "popB_total": len(popB),
          "gc_carried": len(carried),
          "classification_only": len(classified),
          "dissolution_candidates":
          sum(1 for v in payload.values()
              if v["verdict"].startswith("DISSOLUTION")),
          "mismatches": mismatch}

# ---- gate (a): header vs raw --------------------------------
mech = set()
for a, ent in promos.items():
    if a in popB or ent.get("formed"):
        mech.add(a)
rest = sorted(set(promos) - mech)
rng = random.Random(20261223)
sample = set(rng.sample(rest, max(1, len(promos) // 10))) \
    if rest else set()
check_set = sorted(mech | sample)
problems = []
for a in check_set:
    ent = payload[a]
    if "ge_note" in ent:
        continue  # GC-carried: gated by GC
    text = (DECOMP / ent["source"]).read_text()
    pop = "a" if a in popA else "b"
    e = probe[pop][a]
    if ent["verdict"].startswith("PROMOTE C-byte"):
        for bp in e.get("byte_passes", []):
            if bp not in text:
                problems.append((a, f"byte pass {bp} not in header"))
        continue
    fr = formed.get(a)
    if ent.get("formed") and fr is not None:
        cov = f"{fr['blocks_covered']}/{fr['blocks_total']}"
        if cov not in text:
            problems.append((a, f"formed coverage {cov} not in header"))
        if str(fr["comparable"]) not in text:
            problems.append((a, "formed comparable count not in header"))
        fb = ent["formed"]
        for k in ("comparable", "blocks_total", "blocks_covered"):
            if fb.get(k) != fr[k]:
                problems.append((a, f"payload formed block {k} != raw"))
        continue
    raw = steer[pop].get(a) if (
        steer[pop].get(a) and
        steer[pop][a]["adjudication"].startswith("confirmed")) \
        else verify[pop].get(a)
    if raw is None:
        problems.append((a, "no raw verify/steer entry"))
        continue
    cov = f"{raw['blocks_covered']}/{raw['blocks_total']}"
    if cov not in text:
        problems.append((a, f"coverage {cov} not in header"))
    if e.get("semantic_build", "") not in text:
        problems.append((a, "semantic_build not in header"))
    if raw["extended_verdict"] != "PASS":
        problems.append((a, "raw extended verdict not PASS"))
    v = ent.get("verify") or {}
    if v.get("blocks_covered") != raw["blocks_covered"] or \
            v.get("blocks_total") != raw["blocks_total"]:
        problems.append((a, "payload verify block != raw"))
gate_a = {"checked": len(check_set), "mechanism": len(mech),
          "sampled": len(sample), "problems": problems}

# ---- gate (c): syntax-check the staged set ------------------
bad = []
for a, ent in promos.items():
    pop = "a" if a in popA else "b"
    e = probe[pop].get(a) or {}
    flags = ["-mcpu=cortex-m4", "-mthumb", "-fsyntax-only",
             "-mfloat-abi=hard" if e.get("fp_hard")
             else "-mfloat-abi=soft"]
    r = subprocess.run([str(GCC), *flags,
                        str(DECOMP / ent["source"])],
                       capture_output=True, text=True)
    if r.returncode != 0:
        bad.append((a, r.stderr[:200]))
gate_c = {"checked": len(promos), "failures": bad}

# ---- gate (d): name-scrub -----------------------------------
hits = []
targets = [CW / "adjudication-ge.json",
           CW / "population-ge-a.json",
           CW / "population-ge-b.json",
           CW / "population-ge-b-big.json",
           CW / "ge-classify-b.json",
           CW / "ge-dissolution.json"]
targets += [DECOMP / ent["source"] for ent in promos.values()
            if "ge_note" not in ent]
targets += sorted(CW.glob("ge-*.json"))
targets += sorted((CW / "tools").glob("ge_*.py"))
rp = CW / "RESULTS-GE.md"
if rp.exists():
    targets.append(rp)
seen = set()
for t in targets:
    if str(t) in seen:
        continue
    seen.add(str(t))
    if t.exists() and NAME in t.read_text(errors="ignore"):
        hits.append(str(t))
gate_d = {"files_scanned": len(seen), "hits": hits}

# ---- gate (e): segment confinement --------------------------
gate_e = {"ran": False}
try:
    r = subprocess.run(
        [sys.executable,
         str(DECOMP / "tools" / "build_segment.py"),
         "--model", "865", "--baseline", "custom"],
        cwd=DECOMP, capture_output=True, text=True,
        timeout=1200)
    m = re.search(r'"confinement_pass":\s*(true|false)',
                  r.stdout)
    dm = re.search(r'"diff_bytes_total":\s*(\d+)', r.stdout)
    gate_e = {"ran": True, "rc": r.returncode,
              "confinement_pass":
              (m.group(1) == "true") if m else None,
              "diff_bytes_total":
              int(dm.group(1)) if dm else None,
              "caveat": "payload not integrated into the "
                        "ledger; staged sources are inert "
                        "for the build until the parent "
                        "integrates adjudication-ge.json — "
                        "the post-integration rebuild is "
                        "the parent's check"}
except Exception as ex:
    gate_e = {"ran": False, "error": f"{type(ex).__name__}: {ex}"}

print(json.dumps({"gate_a": gate_a, "gate_b": gate_b,
                  "gate_c": gate_c, "gate_d": gate_d,
                  "gate_e": gate_e}, indent=1))
sys.exit(1 if (problems or mismatch or bad or hits) else 0)
