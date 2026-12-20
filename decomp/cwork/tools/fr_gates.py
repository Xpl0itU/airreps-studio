#!/usr/bin/env python3
"""fr_gates — Task FR Ship-It gate checks (a)-(d) over the FR
deliverables, re-derived from the raw chain files (never from
the assembler's running totals):

(a) header-vs-raw sample: every promotion that used a new FR
    mechanism (D1 clobbered-register winners, the FP hand pair,
    the FP manual adjudication, merged extent heads) PLUS a
    deterministic >=10% sample of the remaining promotions —
    for each, the staged header's build string and coverage
    numbers must match the raw verify/steer entry, and the
    payload's source path must be the staged file.
(b) counts re-derived: promotions/stays recomputed from the
    raw probe + verify + steer files and compared against
    adjudication-fr.json row by row.
(c) staged sources syntax-checked as a set with
    arm-none-eabi-gcc -fsyntax-only (hard-float flag for
    fp_hard promotions).
(d) name-scrub: the maintainer's personal name must not occur
    in any FR product (payload, RESULTS, staged sources, FR
    cwork files).

Prints a JSON summary. Run with any python3 (gcc on PATH via
the toolchain path constant below).
"""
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


payload = load(CW / "adjudication-fr.json")
probe = {}
for s in ("a", "b"):
    probe.update(load(CW / f"results-fr-band2-{s}.json",
                      {"functions": {}})["functions"])
d1 = load(CW / "results-fr-d1.json", {"functions": {}})["functions"]
hand = load(CW / "results-fr-hand.json",
            {"functions": {}})["functions"]
probe.update(d1)
probe.update(hand)
verify = {}
for s in ("a", "b", "c", "hand", "fp"):
    verify.update(load(CW / f"adjudication-fr-raw-{s}.json",
                       {"adjudications": {}})["adjudications"])
steer = {}
for s in "abc":
    steer.update(load(CW / f"adjudication-fr-steer-{s}.json",
                      {"adjudications": {}})["adjudications"])
extent = load(CW / "extent-fr.json")["adjudications"]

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
    got = payload[a]["verdict"].split(":")[0]
    if got != kind:
        mismatch.append((a, kind, got))
gate_b = {"payload_rows": len(payload),
          "rederived_promotions": sum(1 for k in rederived.values()
                                      if k.startswith("PROMOTE")),
          "payload_promotions": len(promos),
          "mismatches": mismatch}

# ---- gate (a): header vs raw --------------------------------
mech = set()
mech |= {a for a in promos if a in d1}
mech |= {a for a in promos if a in hand}
mech |= {"0x0825db00"} & set(promos)
mech |= {a for a in promos
         if extent.get(a, {}).get("kind") == "merged"}
rest = sorted(set(promos) - mech)
rng = random.Random(20261220)
sample = set(rng.sample(rest, max(1, len(promos) // 10)))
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
targets = [CW / "adjudication-fr.json", CW / "RESULTS-FR.md"]
targets += [DECOMP / ent["source"] for ent in promos.values()]
targets += sorted(CW.glob("*fr*.json")) + sorted(CW.glob("*fr*.md"))
for t in targets:
    if t.exists() and NAME in t.read_text(errors="ignore"):
        hits.append(str(t))
gate_d = {"files_scanned": len(targets), "hits": hits}

print(json.dumps({"gate_a": gate_a, "gate_b": gate_b,
                  "gate_c": gate_c, "gate_d": gate_d}, indent=1))
sys.exit(1 if (problems or mismatch or bad or hits) else 0)
