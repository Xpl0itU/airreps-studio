#!/usr/bin/env python3
"""fv_gates — Task FV Ship-It gate checks (a)-(d) over the FV
deliverables, re-derived from the raw chain files (never from
the assembler's running totals):

(a) header-vs-raw: EVERY ghidra-won promotion (the adapter
    path is new this tranche) PLUS every fp_hard promotion
    PLUS a deterministic >=10% sample of the remaining
    promotions — for each, the staged header's build string
    and coverage numbers must match the raw verify/steer
    entry, and the payload's verify block must equal the
    raw entry.
(b) counts re-derived: promotions/stays recomputed from the
    raw probe + verify + steer files and compared against
    adjudication-fv.json row by row; won_by tallies
    recomputed from the raw probe file.
(c) staged sources syntax-checked as a set with
    arm-none-eabi-gcc -fsyntax-only (hard-float flag for
    fp_hard promotions).
(d) name-scrub: the maintainer's personal name must not
    occur in any FV product.

Gate (e) — segment confinement build — is run separately
and reported in RESULTS-FV §gates.

Prints a JSON summary. Run with any python3.
"""
import glob
import json
import random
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


payload = load(CW / "adjudication-fv.json")
probe = load(CW / "fv/results-fv-probe.json",
             {"functions": {}})["functions"]
verify = load(CW / "adjudication-fv-raw.json",
              {"adjudications": {}})["adjudications"]
steer = load(CW / "adjudication-fv-steer.json",
             {"adjudications": {}})["adjudications"]

promos = {a: v for a, v in payload.items()
          if v["verdict"].startswith("PROMOTE")}
stays = {a: v for a, v in payload.items()
         if v["verdict"].startswith("STAY")}

# ---- gate (b): independent re-derivation --------------------
rederived = {}
for a, e in probe.items():
    if e["tier"] == "C-byte":
        rederived[a] = "PROMOTE C-byte"
    elif e["tier"] == "C-semantic":
        s, v = steer.get(a), verify.get(a)
        if s and s["adjudication"].startswith("confirmed"):
            rederived[a] = "PROMOTE C-semantic"
        elif v and v["adjudication"].startswith("confirmed"):
            rederived[a] = "PROMOTE C-semantic"
        else:
            rederived[a] = "STAY asm"
    else:
        rederived[a] = "STAY asm"
mismatch = []
for a, kind in rederived.items():
    if a not in payload:
        mismatch.append((a, kind, "missing from payload"))
        continue
    got = payload[a]["verdict"].split(":")[0]
    if got != kind:
        mismatch.append((a, kind, got))
for a in payload:
    if a not in rederived:
        mismatch.append((a, "not in probe", payload[a]["verdict"]))
won_mismatch = []
for a in promos:
    raw_won = probe.get(a, {}).get("won_by")
    if payload[a].get("won_by") != raw_won:
        won_mismatch.append((a, raw_won, payload[a].get("won_by")))
from collections import Counter
gate_b = {"payload_rows": len(payload),
          "rederived_promotions":
              sum(1 for k in rederived.values()
                  if k.startswith("PROMOTE")),
          "payload_promotions": len(promos),
          "mismatches": mismatch,
          "won_by_mismatches": won_mismatch,
          "won_by_tally": dict(Counter(
              payload[a].get("won_by") for a in promos))}

# ---- gate (a): header vs raw --------------------------------
mech = {a for a in promos if payload[a].get("won_by") == "ghidra"}
mech |= {a for a in promos if probe.get(a, {}).get("fp_hard")}
rest = sorted(set(promos) - mech)
rng = random.Random(20261220)
sample = set(rng.sample(rest, max(1, len(promos) // 10))) \
    if rest else set()
check_set = sorted(mech | sample)
problems = []
for a in check_set:
    ent = payload[a]
    staged = DECOMP / ent["source"]
    text = staged.read_text()
    e = probe[a]
    if ent["verdict"].startswith("PROMOTE C-byte"):
        for bp in e.get("byte_passes", []):
            if bp not in text:
                problems.append((a, f"byte pass {bp} not in header"))
        continue
    v = ent.get("verify") or {}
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
targets = [CW / "adjudication-fv.json", CW / "RESULTS-FV.md",
           CW / "population-fv-band4.json"]
targets += [DECOMP / ent["source"] for ent in promos.values()]
targets += sorted((CW / "fv").glob("*.json"))
targets += sorted(CW.glob("tools/fv_*.py"))
seen = set()
for t in targets:
    if str(t) in seen:
        continue
    seen.add(str(t))
    if t.exists() and NAME in t.read_text(errors="ignore"):
        hits.append(str(t))
gate_d = {"files_scanned": len(seen), "hits": hits}

print(json.dumps({"gate_a": gate_a, "gate_b": gate_b,
                  "gate_c": gate_c, "gate_d": gate_d}, indent=1))
sys.exit(1 if (problems or mismatch or won_mismatch or bad
               or hits) else 0)
