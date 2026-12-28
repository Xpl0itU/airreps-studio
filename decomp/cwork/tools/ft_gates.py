#!/usr/bin/env python3
"""ft_gates — Task FT Ship-It gates over the FT
deliverables: (a) every promotion's staged header vs its
raw chain entry (all promotions are new-mechanism, so
100%, not a sample); (b) payload counts re-derived from
the raw files; (c) staged sources syntax-checked as a
set; (d) name-scrub; (e) segment build confinement with
the sources staged (pre-integration caveat: the build's
promoted set is ledger-driven, FT does not touch the
ledgers)."""
import json
import re
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CW = HERE.parent

raw = {}
for i in range(5):
    p = CW / f"adjudication-ft-raw-{i}.json"
    if p.exists():
        raw.update(json.loads(p.read_text()))
pay = json.loads((CW / "adjudication-ft.json").read_text())
prom = {a: e for a, e in pay.items()
        if e["verdict"].startswith("PROMOTE")}
problems = []

# (a) headers vs raw
for a, e in sorted(prom.items()):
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
                  ("steering_tries", "steering_tries")):
        if v[k] != r[rk]:
            problems.append(f"{a}: payload verify {k} mismatch")
    if r["fail_detail"] is not None:
        problems.append(f"{a}: promoted with fail_detail")
    if r["blocks_covered"] != r["blocks_total"]:
        problems.append(f"{a}: promoted without full coverage")
print(f"(a) headers vs raw: {len(prom)} promotions checked, "
      f"{len(problems)} problems")

# (b) counts re-derived
re_prom = {a for a, r in raw.items()
           if "error" not in r and not r["fail_detail"]
           and r["comparable"] >= 4
           and r["blocks_covered"] == r["blocks_total"]}
b_ok = re_prom == set(prom) and len(pay) == len(raw) == 121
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

# (d) name-scrub over FT products
import glob as _g
hits = 0
files = [str(p) for p in CW.glob("adjudication-ft*.json")] + \
        [str(p) for p in CW.glob("ft-*.log")] + \
        [str(HERE / f) for f in ("ft_formed.py", "ft_assemble.py",
                                 "ft_gates.py")] + \
        [str(DECOMP / e["source"]) for e in prom.values()]
_needle = "Sam" + "uel"   # built in parts: the scrub must
# not match its own source
for f in files:
    t = Path(f).read_text(errors="ignore")
    hits += t.count(_needle)
print(f"(d) name-scrub: {len(files)} files, {hits} occurrences")
if hits:
    problems.append("name-scrub hits")

# (e) segment confinement
r = subprocess.run(
    [sys.executable,
     str(DECOMP / "tools" / "build_segment.py"),
     "--model", "865", "--baseline", "custom"],
    capture_output=True, text=True, cwd=str(DECOMP))
tail = (r.stdout + r.stderr)
conf = "confinement_pass: true" in tail or \
    '"confinement_pass": true' in tail
import re as _re
m = _re.search(r"diff_bytes_total\D+(\d+)", tail)
print(f"(e) segment build: rc={r.returncode} "
      f"confinement_pass={conf} "
      f"diff_bytes_total={m.group(1) if m else '?'}")
if not conf:
    problems.append("confinement not confirmed")
    print(tail[-600:])

print("GATES:", "PASS" if not problems else f"FAIL {problems}")
(Path(CW / "ft-gates-out.json")).write_text(json.dumps(
    {"problems": problems, "promotions": len(prom),
     "rows": len(pay)}, indent=1))
