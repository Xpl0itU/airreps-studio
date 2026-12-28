#!/usr/bin/env python3
"""gd_gates — Task GD Ship-It gates over the GD
deliverables. (a) promotion header vs raw chain output;
(b) counts re-derived from gd-classify / gd-units /
gd-run / adjudication-gc; (c) staged source syntax;
(d) name scrub over GD products; (e) segment confinement
with the source staged (pre-integration caveat).
Output: cwork/gd-gates-out.json."""
import json
import re
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CW = DECOMP / "cwork"
sys.path.insert(0, str(HERE))

out = {}

pay = json.loads((CW / "adjudication-gd.json").read_text())
cls = json.loads((CW / "gd-classify.json").read_text())
units = json.loads((CW / "gd-units.json").read_text())
run = json.loads((CW / "gd-run.json").read_text())
gc = json.loads((CW / "adjudication-gc.json").read_text())
led = json.loads((DECOMP / "ledger.json").read_text())

# (a) header vs raw ---------------------------------------------------
raw = run["0x08311728+188"]["raw"]
hdr = (DECOMP / pay["0x08311728"]["source"]).read_text()
a_problems = []
m = re.search(r"(\d+) formed cases completed", hdr)
if not m or int(m.group(1)) != raw["comparable"]:
    a_problems.append("header comparable != raw comparable")
m = re.search(r"Block coverage\s*(?:\n\s*\*)?\s*(\d+)/(\d+)",
              hdr)
if not m or (int(m.group(1)), int(m.group(2))) != \
        (raw["blocks_covered"], raw["blocks_total"]):
    a_problems.append("header coverage != raw coverage")
fv = pay["0x08311728"]["formed"]
if (fv["comparable"], fv["blocks_covered"],
        fv["blocks_total"]) != (raw["comparable"],
                                raw["blocks_covered"],
                                raw["blocks_total"]):
    a_problems.append("payload formed block != raw")
if raw["fail_detail"] is not None or \
        raw["blocks_covered"] != raw["blocks_total"] or \
        raw["comparable"] < 4:
    a_problems.append("raw does not meet the promotion bar")
out["a_header_vs_raw"] = {"checked": 1, "problems": a_problems}

# (b) counts re-derived ----------------------------------------------
frag45 = {a for a, r in cls.items()
          if r["class"] == "fragment-exit-state"}
parents46 = frag45 | {"0x08286b30"}
children = {gc[p]["gc_fragment"] for p in parents46}
lo, hi = 0x08311728, 0x08311728 + 188
swallowed = {a for a, r in led.items()
             if lo <= r["address"] < hi}
expected = parents46 | children | swallowed | \
    {"0x0831828a", "0x0831800e"}
promos = {a for a, e in pay.items()
          if e["verdict"].startswith("PROMOTE")}
unit_rows = {a for a, e in pay.items()
             if "unit —" in e["verdict"]}
b_problems = []
if set(pay) != expected:
    b_problems.append(
        f"row set mismatch: extra {sorted(set(pay) - expected)}"
        f" missing {sorted(expected - set(pay))}")
if promos != {"0x08311728"}:
    b_problems.append(f"promotions {sorted(promos)}")
if unit_rows != swallowed - {"0x08311728"}:
    b_problems.append(
        f"unit rows {sorted(unit_rows)} != swallowed "
        f"{sorted(swallowed - {'0x08311728'})}")
# every unit adjudication outcome accounted for
unit_outcomes = {}
for k, r in run.items():
    unit_outcomes[k] = r["outcome"]
if set(unit_outcomes) != set(units["units"]):
    b_problems.append("gd-run does not cover gd-units")
n_promoted_units = sum(1 for r in run.values()
                       if r["outcome"] == "PROMOTE")
if n_promoted_units != 1:
    b_problems.append(f"{n_promoted_units} promoted units")
out["b_counts"] = {"payload_rows": len(pay),
                   "expected_rows": len(expected),
                   "promotions": len(promos),
                   "unit_rows": len(unit_rows),
                   "problems": b_problems}

# (c) syntax ----------------------------------------------------------
cc = "/usr/bin/arm-none-eabi-gcc"
r = subprocess.run([cc, "-fsyntax-only",
                    str(DECOMP / pay["0x08311728"]["source"])],
                   capture_output=True, text=True)
out["c_syntax"] = {"checked": 1,
                   "failures": [] if r.returncode == 0
                   else [r.stderr[:400]]}

# (d) name scrub ------------------------------------------------------
import os
bad = []
products = [CW / "adjudication-gd.json", CW / "gd-classify.json",
            CW / "gd-units.json", CW / "gd-run.json",
            CW / "gd-wide-retry.json", CW / "gd-gates-out.json",
            CW / "tools" / "gd_diag.py",
            CW / "tools" / "gd_classify.py",
            CW / "tools" / "gd_units.py",
            CW / "tools" / "gd_run.py",
            CW / "tools" / "gd_assemble.py",
            CW / "tools" / "gd_gates.py",
            DECOMP / pay["0x08311728"]["source"]]
NAME = "Sam" + "uel"
for p in products:
    if p.exists() and NAME in p.read_text(errors="ignore"):
        bad.append(str(p))
res = CW / "RESULTS-GD.md"
if res.exists() and NAME in res.read_text(errors="ignore"):
    bad.append(str(res))
out["d_name_scrub"] = {"files": len(products) + 1, "hits": bad}

# (e) segment confinement --------------------------------------------
env = dict(os.environ)
env["TMPDIR"] = str(CW / "gd-tmp")
r = subprocess.run(
    [sys.executable, str(DECOMP / "tools" / "build_segment.py"),
     "--model", "865", "--baseline", "custom"],
    capture_output=True, text=True, cwd=DECOMP, env=env)
conf = '"confinement_pass": true' in r.stdout
diff = re.search(r'"diff_bytes_total":\s*(\d+)', r.stdout)
out["e_confinement"] = {
    "rc": r.returncode, "confinement_pass": conf,
    "diff_bytes_total": int(diff.group(1)) if diff else None,
    "caveat": "payload not integrated into the ledger; the "
              "staged source is inert for the build until "
              "the parent integrates adjudication-gd.json"}

(CW / "gd-gates-out.json").write_text(json.dumps(out, indent=1))
print(json.dumps(out, indent=1))
