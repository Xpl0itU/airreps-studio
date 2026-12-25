#!/usr/bin/env python3
"""gu_gates — Task GU Ship-It gates over
adjudication-gu.json:
(a) promotion headers vs raw chain output (>=10%
    sample + every fix-set promotion): the staged
    source's header comparable/coverage numbers must
    equal the raw run's; the staged body must equal
    the candidate source's body.
(b) counts re-derived from the raw files.
(c) staged sources syntax-checked as a set.
(d) name-scrub over payload + staged sources +
    RESULTS-GU.md.
(e) confinement is run separately (build_segment).
"""
import glob
import json
import re
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
CW = HERE.parent
DECOMP = CW.parent
GCC = (DECOMP.parent.parent / "decomp-tools" /
       "arm-gnu-toolchain-13.2.Rel1-x86_64-arm-none-eabi" /
       "bin" / "arm-none-eabi-gcc")
NAME = "Sam" + "uel"  # split so this file stays clean


def load(p, default=None):
    p = Path(p)
    return json.loads(p.read_text()) if p.exists() else default


payload = load(CW / "adjudication-gu.json")
raw = {}
for f in ("gu-formed-raw-0.json", "gu-formed-raw-1.json",
          "gu-noprior-raw.json"):
    raw.update(load(CW / f, {}))
for f in glob.glob(str(CW / "gu-fix-one-*.json")):
    raw.update(load(f, {}))
raw.update(load(CW / "gu-fix-redo-0x0820ca18.json", {}))

promotes = {a: e for a, e in payload.items()
            if e["verdict"].startswith("PROMOTE")}
print(f"promotions in payload: {len(promotes)}")

# (a) headers vs raw
fix_addrs = set(load(CW / "population-gu-fix.json")
                ["functions"][i]["address"] for i in range(16))
sample = sorted(promotes)
import random
random.Random(7).shuffle(sample)
check = set(sample[: max(10, len(sample) // 10)]) | \
    (set(promotes) & fix_addrs)
bad = []
for a in sorted(check):
    e = promotes[a]
    staged = (DECOMP / e["source"]).read_text()
    r = raw[a]
    flat = re.sub(r"\s*\*\s*", " ", staged)
    m1 = re.search(r"(\d+) formed cases completed", flat)
    m2 = re.search(r"Block coverage (\d+)/(\d+)", flat)
    if not m1 or int(m1.group(1)) != r["comparable"]:
        bad.append((a, "comparable mismatch"))
        continue
    if not m2 or (int(m2.group(1)), int(m2.group(2))) != \
            (r["blocks_covered"], r["blocks_total"]):
        bad.append((a, "coverage mismatch"))
        continue
    cand = (DECOMP / e["probe_source"]).read_text()
    body = cand.split("*/", 1)[1].lstrip("\n")
    if not staged.endswith(body):
        bad.append((a, "body mismatch"))
print(f"(a) header check over {len(check)} promotions "
      f"(incl. all {len(set(promotes) & fix_addrs)} fix-set): "
      f"{'PASS' if not bad else 'FAIL ' + str(bad[:5])}")

# (b) counts re-derived
from collections import Counter
kinds = Counter()
for a, e in payload.items():
    v = e["verdict"]
    if v.startswith("PROMOTE"):
        kinds["promote"] += 1
    elif "coverage-partial" in v:
        kinds["partial"] += 1
    elif v.startswith("DIVERGENCE CONVICTED"):
        kinds["item3"] += 1
    elif "unit —" in v:
        kinds['unit'] += 1
    elif v.startswith("STAY asm: divergence"):
        kinds["fail"] += 1
    elif "no-comparable" in v:
        kinds["no-comparable"] += 1
    elif "tooling-limit" in v or "run error" in v:
        kinds["error/timeout"] += 1
    else:
        kinds["other:" + v[:40]] += 1
raw_promotes = {a for a, r in raw.items()
                if r["verdict"] in ("C-semantic", "C-byte")}
pay_promotes = set(promotes)
print(f"(b) payload entries: {len(payload)}; kinds: "
      f"{dict(kinds)}")
print(f"    raw promotions: {len(raw_promotes)}; payload "
      f"promotions: {len(pay_promotes)}; symmetric diff: "
      f"{sorted(raw_promotes ^ pay_promotes)}")
missing_raw = [a for a in payload
               if payload[a].get("census_row")
               and a not in raw
               and 'unit —' not in payload[a]['verdict']
               and "class standing" not in payload[a]["verdict"]]
print(f"    census payload entries without a raw run "
      f"(expected only the contained timeout + unit/"
      f"standing classes): {sorted(missing_raw)}")

# (c) staged sources as a set
srcs = sorted({e["source"] for e in promotes.values()})
fails = []
for s in srcs:
    r = subprocess.run(
        [str(GCC), "-mcpu=cortex-m4", "-mthumb",
         "-fsyntax-only", "-mfloat-abi=soft",
         str(DECOMP / s)], capture_output=True, text=True)
    if r.returncode != 0:
        fails.append((s, r.stderr[:120]))
print(f"(c) syntax check over {len(srcs)} staged sources: "
      f"{'PASS' if not fails else 'FAIL ' + str(fails[:3])}")

# (d) name-scrub
hits = []
for a, e in promotes.items():
    if NAME in (DECOMP / e["source"]).read_text():
        hits.append(e["source"])
if NAME in (CW / "adjudication-gu.json").read_text():
    hits.append("adjudication-gu.json")
res = CW / "RESULTS-GU.md"
if res.exists() and NAME in res.read_text():
    hits.append("RESULTS-GU.md")
print(f"(d) name-scrub: {'PASS (0 hits)' if not hits else hits}")
