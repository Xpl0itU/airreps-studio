#!/usr/bin/env python3
"""gh_gates — Task GH Ship-It gate checks over the GH
deliverables, re-derived from the raw chain files (never
from the assembler's running totals):

(a) header-vs-raw: ALL promotions (the brief's bar for a
    new mechanism) — the staged header's coverage figures
    must match the deciding raw stage entry, and the
    payload's stage blocks must equal the raw entries.
(b) counts re-derived: every record's outcome recomputed
    from the raw probe + verify + steer + formed + driver
    files by an independent implementation of the GH
    precedence rules, compared against adjudication-gh.json
    row by row; population coverage asserted.
(c) staged sources syntax-checked as a set with
    arm-none-eabi-gcc -fsyntax-only.
(d) name-scrub: the maintainer's personal name must not
    occur in any GH product.
(e) segment confinement: build_segment.py --model 865
    --baseline custom run with the GH sources staged; the
    payload is not integrated into the ledger, so the new
    sources are inert for the build until the parent
    integrates adjudication-gh.json — the post-integration
    rebuild is the parent's check (the standing caveat).

Prints a JSON summary; exit 1 on any failure.
Run with the decomp-tools venv python.
"""
import json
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


payload = load(CW / "adjudication-gh.json")
cls = load(CW / "gh-classify.json")
probe = load(CW / "results-gh-probe.json")["functions"]
verify = load(CW / "adjudication-gh-verify-raw.json",
              {"adjudications": {}})["adjudications"]
steer = load(CW / "adjudication-gh-steer.json",
             {"adjudications": {}})["adjudications"]
formed = load(CW / "adjudication-gh-formed-raw.json", {})
x = load(CW / "adjudication-gh-x.json", {})
x.update(load(CW / "adjudication-gh-x2.json", {}))
led = load(DECOMP / "ledger.json")

promos = {a: v for a, v in payload.items()
          if v["verdict"].startswith("PROMOTE")}

# ---- gate (b): independent re-derivation -------------------
def rederive(addr):
    if probe[addr]["tier"] == "C-byte":
        return "PROMOTE"
    v = verify.get(addr)
    if v and v["adjudication"].startswith("confirmed"):
        return "PROMOTE"
    s = steer.get(addr)
    if s and s["adjudication"].startswith("confirmed"):
        return "PROMOTE"
    f = formed.get(addr)
    if f and f.get("comparable", 0) >= 4 and \
            not f.get("fail_detail") and \
            not f.get("blocks_uncovered"):
        return "PROMOTE"
    xx = x.get(addr)
    if xx and xx["extended_verdict"] == "PASS" and \
            not xx["blocks_uncovered"]:
        return "PROMOTE"
    return "STAY"


mismatch = []
for a in sorted(cls):
    kind = rederive(a)
    got = payload[a]["verdict"].split(" ")[0]
    if got != kind:
        mismatch.append((a, kind, got))
gate_b = {"payload_rows": len(payload),
          "class_rows": len(cls),
          "rederived_promotions":
          sum(1 for a in cls if rederive(a) == "PROMOTE"),
          "payload_promotions": len(promos),
          "popA_promotions":
          sum(1 for a in promos if a in led),
          "popB_promotions":
          sum(1 for a in promos if a not in led),
          "mismatches": mismatch}

# ---- gate (a): header vs raw, ALL promotions ----------------
problems = []
for a, ent in sorted(promos.items()):
    text = (DECOMP / ent["source"]).read_text()
    via = ent["verdict"]
    if "verify_band" in via:
        raw = verify[a]
        cov = f"{raw['blocks_covered']}/{raw['blocks_total']}"
        if cov not in text:
            problems.append((a, f"verify coverage {cov} "
                                  f"not in header"))
        vb_ = ent.get("verify") or {}
        for k in ("blocks_total", "blocks_covered"):
            if vb_.get(k) != raw[k]:
                problems.append((a, f"payload verify {k} "
                                      f"!= raw"))
        if raw["extended_verdict"] != "PASS":
            problems.append((a, "raw verify verdict not PASS"))
    elif "FQ steering" in via:
        raw = steer[a]
        cov = f"{raw['blocks_covered']}/{raw['blocks_total']}"
        if cov not in text:
            problems.append((a, f"steer coverage {cov} "
                                  f"not in header"))
        sb = ent.get("steer") or {}
        for k in ("blocks_total", "blocks_covered"):
            if sb.get(k) != raw[k]:
                problems.append((a, f"payload steer {k} "
                                      f"!= raw"))
    elif "formed chain" in via:
        raw = formed[a]
        cov = f"{raw['blocks_covered']}/{raw['blocks_total']}"
        if cov not in text:
            problems.append((a, f"formed coverage {cov} "
                                  f"not in header"))
        if str(raw["comparable"]) not in text:
            problems.append((a, "formed comparable not in "
                                  "header"))
        fb = ent.get("formed") or {}
        for k in ("comparable", "blocks_total",
                  "blocks_covered"):
            if fb.get(k) != raw[k]:
                problems.append((a, f"payload formed {k} "
                                      f"!= raw"))
    elif "raised-cap" in via:
        raw = x[a]
        cov = f"{raw['blocks_covered']}/{raw['blocks_total']}"
        if cov not in text:
            problems.append((a, f"driver coverage {cov} "
                                  f"not in header"))
        if str(raw["cap"]) not in text.replace(",", ""):
            problems.append((a, "driver cap not in header"))
    else:
        problems.append((a, f"unrecognised via: {via}"))
    if probe[a].get("semantic_build", "") and \
            probe[a]["semantic_build"] not in text:
        problems.append((a, "semantic_build not in header"))
gate_a = {"checked": len(promos), "problems": problems}

# ---- gate (c): syntax-check the staged set ------------------
bad = []
for a, ent in sorted(promos.items()):
    e = probe[a]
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
targets = [CW / "adjudication-gh.json", CW / "RESULTS-GH.md"]
targets += [DECOMP / ent["source"] for ent in promos.values()]
targets += sorted(CW.glob("gh-*.json"))
targets += sorted((CW / "tools").glob("gh_*.py"))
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
                        "integrates adjudication-gh.json — "
                        "the post-integration rebuild is "
                        "the parent's check"}
except Exception as ex:
    gate_e = {"ran": False, "error": str(ex)[:200]}

summary = {"gate_a_headers_vs_raw": gate_a,
           "gate_b_counts_rederived": gate_b,
           "gate_c_syntax": gate_c,
           "gate_d_name_scrub": gate_d,
           "gate_e_confinement": gate_e}
print(json.dumps(summary, indent=1))
ok = not gate_a["problems"] and not gate_b["mismatches"] \
    and gate_b["payload_rows"] == gate_b["class_rows"] \
    and not gate_c["failures"] and not gate_d["hits"] \
    and gate_e.get("confinement_pass") is True
print("ALL GATES PASS" if ok else "GATE FAILURE")
sys.exit(0 if ok else 1)
