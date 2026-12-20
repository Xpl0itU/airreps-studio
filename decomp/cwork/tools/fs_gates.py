#!/usr/bin/env python3
"""fs_gates — Task FS Ship-It gate checks (a)-(d) over the FS
deliverables, re-derived from the raw chain files (never from
the assembler's running totals):

(a) header-vs-raw sample: every promotion that used a new FS
    mechanism (merged extent heads, FP_HARD promotions) PLUS
    a deterministic >=10% sample of the remaining promotions —
    for each, the staged header's build string and coverage
    numbers must match the raw verify/steer entry, and the
    payload's verify block must equal the raw entry.
(b) counts re-derived: promotions/stays recomputed from the
    raw probe + verify + steer files and compared against
    adjudication-fs.json row by row.
(c) staged sources syntax-checked as a set with
    arm-none-eabi-gcc -fsyntax-only (hard-float flag for
    fp_hard promotions).
(d) name-scrub: the maintainer's personal name must not occur
    in any FS product (payload, RESULTS, staged sources, FS
    cwork files).

Gate (e) — segment confinement build — is run separately and
reported in RESULTS-FS §gates.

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


payload = load(CW / "adjudication-fs.json")
probe = {}
for s in ("a", "b", "c"):
    probe.update(load(CW / f"results-fs-band3-{s}.json",
                      {"functions": {}})["functions"])
for s in ("d1", "hand", "fp", "slow", "a1", "a2"):
    probe.update(load(CW / f"results-fs-{s}.json",
                      {"functions": {}})["functions"])
verify = {}
for f in sorted(glob.glob(str(CW / "adjudication-fs-raw-*.json"))):
    verify.update(load(f, {"adjudications": {}})["adjudications"])
steer = {}
for f in sorted(glob.glob(str(CW / "adjudication-fs-steer*.json"))):
    steer.update(load(f, {"adjudications": {}})["adjudications"])
extent = load(CW / "extent-fs.json")["adjudications"]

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
mech |= {a for a in promos
         if extent.get(a, {}).get("kind") == "merged"}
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
targets = [CW / "adjudication-fs.json", CW / "RESULTS-FS.md"]
targets += [DECOMP / ent["source"] for ent in promos.values()]
targets += sorted(CW.glob("*fs*.json")) + sorted(CW.glob("*fs*.md"))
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
sys.exit(1 if (problems or mismatch or bad or hits) else 0)
