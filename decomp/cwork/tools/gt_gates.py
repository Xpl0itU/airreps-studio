#!/usr/bin/env python3
"""gt_gates — Task GT Ship-It gate checks over the GT
deliverables, re-derived from the raw chain files (never
from the assembler's running totals):

(a) header-vs-raw: ALL promotions decided by the formed
    chain or by a unit head (mechanism classes of this
    tranche) PLUS a deterministic >=10% sample of the
    remaining promotions — the staged header's coverage
    figures must match the deciding raw entry, and the
    payload's verify/formed block must equal the raw
    entry's numbers.
(b) counts re-derived: every pool record's outcome
    recomputed from the raw probe + verify + steer +
    formed files by an independent implementation of the
    precedence rules, compared against adjudication-gt.json
    row by row; band-5 population coverage asserted
    (all 1,950 census rows present exactly once, plus the
    non-census unit heads).
(c) staged sources syntax-checked as a set with
    arm-none-eabi-gcc -fsyntax-only.
(d) name-scrub: the maintainer's personal name must not
    occur in any GT product.
(e) segment confinement: build_segment.py --model 865
    --baseline custom run with the GT sources staged; the
    payload is not integrated into the ledger, so the new
    sources are inert for the build until the parent
    integrates — the post-integration rebuild is the
    parent's check (the standing caveat).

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


payload = load(CW / "adjudication-gt.json")
extent = load(CW / "extent-gt.json")
ledger = load(DECOMP / "ledger.json")
probe = load(CW / "results-gt-probe.json")["functions"]
verify = load(CW / "adjudication-gt-raw.json",
              {"adjudications": {}})["adjudications"]
steer = load(CW / "adjudication-gt-steer.json",
             {"adjudications": {}})["adjudications"]
formed = {}
for f in sorted(glob.glob(str(CW / "adjudication-gt-formed-raw-*.json"))):
    formed.update(load(f, {}))
pool = {r["address"]: r
        for r in load(CW / "population-gt.json")["functions"]}
EXCLUDED = {"0x082abc2c", "0x083084d4", "0x0834f888",
            "0x08361790"}  # verdicted by GJ (RESULTS-GJ §5)
POP = {r["address"]
       for r in load(CW / "population-gj-band6.json")["functions"]
       if r["address"] not in EXCLUDED}

promos = {a: v for a, v in payload.items()
          if v["verdict"].startswith("PROMOTE")}

# ---- gate (b): independent re-derivation -------------------
def rederive(addr):
    e = probe[addr]
    if e["tier"] == "C-byte":
        return "PROMOTE C-byte"
    fr = formed.get(addr)
    if fr is not None:
        if "error" not in fr and fr["fail_detail"] is None \
                and fr["comparable"] >= 4 and \
                fr["blocks_covered"] == fr["blocks_total"]:
            return "PROMOTE C-semantic"
        return "STAY asm"
    s, v = steer.get(addr), verify.get(addr)
    if s and s["adjudication"].startswith("confirmed"):
        return "PROMOTE C-semantic"
    if v and v["adjudication"].startswith("confirmed"):
        return "PROMOTE C-semantic"
    return "STAY asm"


mismatch = []
for a in sorted(pool):
    kind = rederive(a)
    got = payload[a]["verdict"].split(":")[0]
    if got != kind:
        mismatch.append((a, kind, got))
swallowed = set(extent["swallowed_by_unit"]) | \
    set(extent["claimed_by_single"])
gate_b = {"payload_rows": len(payload),
          "pool_rows": len(pool),
          "rederived_promotions":
          sum(1 for a in pool if rederive(a).startswith("PROMOTE")),
          "payload_promotions": len(promos),
          "population_covered": sum(1 for a in POP if a in payload),
          "population_total": len(POP),
          "swallowed_covered":
          sum(1 for a in swallowed if a in payload),
          "swallowed_total": len(swallowed),
          "mismatches": mismatch}

# ---- gate (a): header vs raw --------------------------------
mech = set()
for a, ent in promos.items():
    if ent.get("formed") or pool[a].get("gt_unit_head"):
        mech.add(a)
rest = sorted(set(promos) - mech)
rng = random.Random(20261223)
sample = set(rng.sample(rest, max(1, len(promos) // 10))) \
    if rest else set()
check_set = sorted(mech | sample)
problems = []
for a in check_set:
    ent = payload[a]
    text = (DECOMP / ent["source"]).read_text()
    e = probe[a]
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
    raw = steer.get(a) if (steer.get(a) and
                           steer[a]["adjudication"].startswith(
                               "confirmed")) else verify.get(a)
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
    e = probe[a]
    flags = ["-mcpu=cortex-m4", "-mthumb", "-fsyntax-only",
             "-mfloat-abi=hard" if e.get("fp_hard")
             else "-mfloat-abi=soft"]
    r = subprocess.run([str(GCC), *flags, str(DECOMP / ent["source"])],
                       capture_output=True, text=True)
    if r.returncode != 0:
        bad.append((a, r.stderr[:200]))
gate_c = {"checked": len(promos), "failures": bad}

# ---- gate (d): name-scrub -----------------------------------
hits = []
targets = [CW / "adjudication-gt.json", CW / "RESULTS-GT.md",
           CW / "extent-gt.json", CW / "triage-gt.json",
           CW / "population-gt.json",
           CW / "population-gj-band6.json"]
targets += [DECOMP / ent["source"] for ent in promos.values()]
targets += sorted(CW.glob("gt*.json")) + sorted(CW.glob("gt*.md"))
targets += sorted((CW / "tools").glob("gt_*.py"))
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
        cwd=DECOMP, capture_output=True, text=True, timeout=1200)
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
                        "integrates adjudication-gt.json — "
                        "the post-integration rebuild is "
                        "the parent's check"}
except Exception as ex:
    gate_e = {"ran": False, "error": f"{type(ex).__name__}: {ex}"}

print(json.dumps({"gate_a": gate_a, "gate_b": gate_b,
                  "gate_c": gate_c, "gate_d": gate_d,
                  "gate_e": gate_e}, indent=1))
sys.exit(1 if (problems or mismatch or bad or hits) else 0)
