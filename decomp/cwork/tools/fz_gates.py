#!/usr/bin/env python3
"""fz_gates — Task FZ Ship-It gates over the FZ
deliverables: (a) staged headers vs raw chain entries —
ALL promotions whose adjudication used joint steering
(the new mechanism) plus a deterministic sample of at
least 10% of the remaining promotions; (b) payload
counts re-derived from the raw shard files; (c) staged
sources syntax-checked as a set; (d) name-scrub over FZ
products (payload, raws, logs, tools — including the
shared ft_formed.py / verify_band.py the FZ hooks were
added to — RESULTS-FZ and staged sources); (e) segment
build confinement with the sources staged
(pre-integration caveat: the build's promoted set is
ledger-driven, FZ does not touch the ledgers)."""
import json
import re
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CW = HERE.parent

raw = {}
for k in range(7):
    p = CW / f"adjudication-fz-raw-{k}.json"
    if p.exists():
        raw.update(json.loads(p.read_text()))
pay = json.loads((CW / "adjudication-fz.json").read_text())
prom = {a: e for a, e in pay.items()
        if e["verdict"].startswith("PROMOTE")}
problems = []

# (a) headers vs raw
joint_prom = {a for a in prom
              if raw[a].get("joint_tries", 0) > 0}
rest = sorted(a for a in prom if a not in joint_prom)
step = max(1, len(rest) // max(1, len(prom) // 10)) if rest \
    else 1
sample = set(rest[::step]) | joint_prom
checked = 0
for a in sorted(sample):
    e = prom[a]
    r = raw[a]
    src = (DECOMP / e["source"]).read_text()
    flat = re.sub(r"\s*\*\s*", " ", src)
    m = re.search(r"(\d+) formed cases completed", flat)
    if not m or int(m.group(1)) != r["comparable"]:
        problems.append(f"{a}: header comparable mismatch")
    m = re.search(r"Block coverage (\d+)/(\d+)", flat)
    if not m or (int(m.group(1)), int(m.group(2))) != \
            (r["blocks_covered"], r["blocks_total"]):
        problems.append(f"{a}: header coverage mismatch")
    v = e["verify"]["formed"]
    for k, rk in (("comparable_cases", "comparable"),
                  ("blocks_total", "blocks_total"),
                  ("blocks_covered", "blocks_covered"),
                  ("steering_tries", "steering_tries"),
                  ("joint_tries", "joint_tries")):
        if v[k] != r.get(rk, 0):
            problems.append(f"{a}: payload verify {k} mismatch")
    if r["fail_detail"] is not None:
        problems.append(f"{a}: promoted with fail_detail")
    if r["blocks_covered"] != r["blocks_total"]:
        problems.append(f"{a}: promoted without full coverage")
    checked += 1
print(f"(a) headers vs raw: {checked} of {len(prom)} "
      f"promotions checked (all {len(joint_prom)} "
      f"joint-steering promotions + sample), "
      f"{len(problems)} problems")

# (b) counts re-derived
re_prom = {a for a, r in raw.items()
           if "error" not in r and not r["fail_detail"]
           and r["comparable"] >= 4
           and r["blocks_covered"] == r["blocks_total"]}
b_ok = re_prom == set(prom) and len(pay) == len(raw) == 1074
print(f"(b) counts re-derived: payload {len(pay)} rows, "
      f"{len(prom)} promotions; raw-derived promotions "
      f"{len(re_prom)}; agreement: {b_ok}")
if not b_ok:
    problems.append("count mismatch")

# (c) syntax as a set
gcc = str(Path.home() / "workspace/airreps/decomp-tools" /
          "arm-gnu-toolchain-13.2.Rel1-x86_64-arm-none-eabi" /
          "bin" / "arm-none-eabi-gcc")
fails = []
for a, e in sorted(prom.items()):
    r = subprocess.run([gcc, "-fsyntax-only",
                        str(DECOMP / e["source"])],
                       capture_output=True, text=True)
    if r.returncode != 0:
        fails.append((a, r.stderr[:120]))
print(f"(c) syntax: {len(prom)} staged sources, "
      f"{len(fails)} failures {fails[:2]}")
problems += [f"syntax {a}" for a, _ in fails]

# (d) name-scrub over FZ products
files = [str(p) for p in CW.glob("adjudication-fz*.json")] + \
        [str(p) for p in CW.glob("fz-*.json")] + \
        [str(p) for p in (CW / "logs").glob("fz-*.log")] + \
        [str(HERE / f) for f in ("fz_run.py", "fz_assemble.py",
                                 "fz_gates.py", "fz_sweep.py",
                                 "ft_formed.py",
                                 "verify_band.py")] + \
        [str(CW / "RESULTS-FZ.md")] + \
        [str(DECOMP / e["source"]) for e in prom.values()]
_needle = "Sam" + "uel"   # built in parts: the scrub must
# not match its own source
hits = 0
scanned = 0
for f in files:
    p = Path(f)
    if not p.exists():
        continue
    scanned += 1
    hits += p.read_text(errors="ignore").count(_needle)
print(f"(d) name-scrub: {scanned} files, {hits} occurrences")
if hits:
    problems.append("name-scrub hits")

# (e) segment confinement
r = subprocess.run(
    [sys.executable,
     str(DECOMP / "tools" / "build_segment.py"),
     "--model", "865", "--baseline", "custom"],
    capture_output=True, text=True, cwd=str(DECOMP))
tail = r.stdout + r.stderr
conf = "confinement_pass: true" in tail or \
    '"confinement_pass": true' in tail
m = re.search(r"diff_bytes_total\D+(\d+)", tail)
print(f"(e) segment build: rc={r.returncode} "
      f"confinement_pass={conf} "
      f"diff_bytes_total={m.group(1) if m else '?'}")
if not conf:
    problems.append("confinement not confirmed")
    print(tail[-600:])

print("GATES:", "PASS" if not problems else f"FAIL {problems}")
(CW / "fz-gates-out.json").write_text(json.dumps(
    {"problems": problems, "promotions": len(prom),
     "rows": len(pay), "headers_checked": checked,
     "joint_promotions": len(joint_prom)}, indent=1))
