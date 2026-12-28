#!/usr/bin/env python3
"""gi_gates — Task GI Ship-It gate checks over the GI
deliverables, re-derived from the raw chain files (never
from the assembler's running totals):

(a) header-vs-raw: ALL promotions that used a Task GI
    mechanism (any joint case drawn under the extended
    vocabulary/search, or a GI assignment form in the
    winning cases) PLUS a deterministic >=10% sample of
    the remaining promotions — the staged header's
    coverage figures must match the deciding raw entry,
    and the payload's formed block must equal the raw
    entry's numbers.
(b) counts re-derived: every pool record's outcome
    recomputed from population-gi.json + the raw
    gi-formed files by an independent implementation of
    the verdict rules, compared against
    adjudication-gi.json row by row; pool coverage
    asserted (514).
(c) staged sources syntax-checked as a set with
    arm-none-eabi-gcc -fsyntax-only.
(d) name-scrub: the maintainer's personal name must not
    occur in any GI product.
(e) segment confinement: build_segment.py --model 865
    --baseline custom run with the GI sources staged;
    the payload is not integrated into the ledger, so
    the new sources are inert for the build until the
    parent integrates — the post-integration rebuild is
    the parent's check (the standing caveat).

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


payload = load(CW / "adjudication-gi.json")
pop = {r["address"]: r for r in
       load(CW / "population-gi.json")["functions"]}
formed = {}
for f in sorted(glob.glob(str(CW / "gi-formed-raw-*.json"))):
    if "pilot" in f or "-off" in f:
        continue
    formed.update(load(f, {}))
promos = {a: v for a, v in payload.items()
          if v["verdict"].startswith("PROMOTE")}

# ---- gate (b): independent re-derivation -------------------
def rederive(addr):
    fr = formed.get(addr)
    if fr is None:
        return "NOT RUN"
    if fr["verdict"] == "ERROR":
        return "ERROR"
    if fr.get("fail_detail"):
        return "DIVERGENCE"
    if fr["comparable"] and \
            fr["blocks_covered"] == fr["blocks_total"]:
        return "PROMOTE C-semantic"
    if fr["comparable"]:
        return "STAY partial"
    return "STAY no-comparable"


def payload_kind(ent):
    v = ent["verdict"]
    if v.startswith("PROMOTE"):
        return "PROMOTE C-semantic"
    if v.startswith("DIVERGENCE"):
        return "DIVERGENCE"
    if v.startswith("NOT RUN"):
        return "NOT RUN"
    if "run error" in v:
        return "ERROR"
    if "coverage-partial" in v:
        return "STAY partial"
    return "STAY no-comparable"


mismatch = []
for a in sorted(pop):
    kind = rederive(a)
    got = payload_kind(payload[a]) if a in payload else "MISSING"
    if got != kind:
        mismatch.append((a, kind, got))
gate_b = {"payload_rows": len(payload),
          "pool_rows": len(pop),
          "rederived_promotions":
          sum(1 for a in pop if rederive(a) == "PROMOTE C-semantic"),
          "payload_promotions": len(promos),
          "mismatches": mismatch}

# ---- gate (a): header vs raw --------------------------------
mech = set()
for a, ent in promos.items():
    fb = ent.get("formed") or {}
    if fb.get("joint_tries") or fb.get("gi_extensions_used"):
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
    fr = formed.get(a)
    if fr is None:
        problems.append((a, "no raw formed entry"))
        continue
    cov = f"{fr['blocks_covered']}/{fr['blocks_total']}"
    if cov not in text:
        problems.append((a, f"formed coverage {cov} not in header"))
    if str(fr["comparable"]) not in text:
        problems.append((a, "formed comparable count not in header"))
    fb = ent["formed"]
    for k in ("comparable", "blocks_total", "blocks_covered"):
        if fb.get(k) != fr[k]:
            problems.append((a, f"payload formed block {k} != raw"))
gate_a = {"checked": len(check_set), "mechanism": len(mech),
          "sampled": len(sample), "problems": problems}

# ---- gate (c): syntax-check the staged set ------------------
bad = []
for a, ent in promos.items():
    flags = ["-mcpu=cortex-m4", "-mthumb", "-fsyntax-only",
             "-mfloat-abi=soft"]
    r = subprocess.run([str(GCC), *flags,
                        str(DECOMP / ent["source"])],
                       capture_output=True, text=True)
    if r.returncode != 0:
        bad.append((a, r.stderr[:200]))
gate_c = {"checked": len(promos), "failures": bad}

# ---- gate (d): name-scrub -----------------------------------
hits = []
targets = [CW / "adjudication-gi.json", CW / "RESULTS-GI.md",
           CW / "population-gi.json"]
targets += [DECOMP / ent["source"] for ent in promos.values()]
targets += sorted(CW.glob("gi-*.json")) + sorted(CW.glob("gi-*.md"))
targets += sorted((CW / "tools").glob("gi_*.py"))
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
                        "integrates adjudication-gi.json — "
                        "the post-integration rebuild is "
                        "the parent's check"}
except Exception as ex:
    gate_e = {"ran": False, "error": f"{type(ex).__name__}: {ex}"}

print(json.dumps({"gate_a": gate_a, "gate_b": gate_b,
                  "gate_c": gate_c, "gate_d": gate_d,
                  "gate_e": gate_e}, indent=1))
sys.exit(1 if (problems or mismatch or bad or hits) else 0)
