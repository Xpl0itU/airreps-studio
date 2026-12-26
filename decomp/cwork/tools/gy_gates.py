#!/usr/bin/env python3
"""gy_gates — Task GY Ship-It gates:
(a) promotion header vs raw chain output (the 1 unit-head
    promotion — every unit promotion is checked);
(b) counts re-derived from the raw files, including the
    unit/fragment accounting;
(c) staged sources syntax-checked as a set;
(d) name scrub over GY products;
(e) segment confinement with sources staged.
Output: gy-gates-out.json. Run with the venv python.
"""
import json
import re
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CW = DECOMP / "cwork"

pop = json.loads((CW / "population-gy.json").read_text())
cont = json.loads((CW / "containment-gy.json").read_text())["rows"]
asg = json.loads((CW / "assign-gy.json").read_text())
run = json.loads((CW / "gy-run.json").read_text())
adj = json.loads((CW / "adjudication-gy.json").read_text())
led = json.loads((DECOMP / "ledger.json").read_text())
out = {}

# (a) header vs raw ------------------------------------------------
raw = run["0x0828d720+15748"]["raw"]
src = (DECOMP / "src/app/0828/app_fn_0828d720.c").read_text()
problems = []
m = re.search(r"(\d+) formed cases", src)
if not m or int(m.group(1)) != raw["comparable"]:
    problems.append("comparable mismatch")
m = re.search(r"Block coverage[\s*]+(\d+)/(\d+)", src)
if not m or (int(m.group(1)), int(m.group(2))) != \
        (raw["blocks_covered"], raw["blocks_total"]):
    problems.append("coverage mismatch")
pay = adj["adjudications"]["0x0828d720"]
if pay["formed"]["comparable"] != raw["comparable"] or \
        pay["formed"]["blocks_covered"] != raw["blocks_covered"]:
    problems.append("payload formed block != raw")
if raw["comparable"] < 4 or raw["fail_detail"] is not None \
        or raw["blocks_covered"] != raw["blocks_total"]:
    problems.append("raw does not meet the formed bar")
out["a_header_vs_raw"] = {"checked": 1, "problems": problems}

# (b) counts re-derived ---------------------------------------------
rows = adj["adjudications"]
pop_rows = set(pop["rows"])
pay_pop = {a for a in rows if a in pop_rows}
from collections import Counter
classes = Counter(v["gy_class"] for v in rows.values())
b_units = {v["gy_unit"] for v in rows.values()
           if v["gy_class"] == "b-unit-adjudicated-stay"}
b_ok = all(k in run for k in b_units)
a_ok = True
for a, v in rows.items():
    if v["gy_class"] == "a-dissolution-candidate":
        c = cont[a]
        lo = int(a, 16)
        if not (c["container_span"][0] <= lo and
                lo + pop["rows"][a]["size"] <=
                c["container_span"][1]):
            a_ok = False
promoted = [a for a, v in rows.items()
            if v["verdict"].startswith("PROMOTE")]
out["b_counts"] = {
    "population": len(pop_rows),
    "payload_rows": len(rows),
    "population_covered": len(pay_pop),
    "classes": dict(classes),
    "promotions": promoted,
    "b_units_all_in_run": b_ok,
    "a_rows_inside_containers": a_ok,
    "units_adjudicated": len(run),
    "unit_promotions": sum(1 for r in run.values()
                           if r["outcome"] == "PROMOTE")}

# (c) syntax ---------------------------------------------------------
staged = [DECOMP / "src/app/0828/app_fn_0828d720.c"]
fails = []
for p in staged:
    r = subprocess.run(
        ["arm-none-eabi-gcc", "-fsyntax-only", str(p)],
        capture_output=True, text=True)
    if r.returncode != 0:
        fails.append((str(p), r.stderr[:200]))
out["c_syntax"] = {"files": len(staged), "fails": fails}

# (d) name scrub -----------------------------------------------------
NAME = "Sam" + "uel"
products = [CW / "adjudication-gy.json", CW / "population-gy.json",
            CW / "containment-gy.json", CW / "gy-units.json",
            CW / "parents-gy.json", CW / "assign-gy.json",
            CW / "gy-run.json",
            CW / "tools" / "gy_population.py",
            CW / "tools" / "gy_contain.py",
            CW / "tools" / "gy_units.py",
            CW / "tools" / "gy_parents.py",
            CW / "tools" / "gy_assign.py",
            CW / "tools" / "gy_run.py",
            CW / "tools" / "gy_assemble.py",
            CW / "tools" / "gy_gates.py",
            DECOMP / "src/app/0828/app_fn_0828d720.c"]
hits = [str(p) for p in products
        if p.exists() and NAME in p.read_text(errors="ignore")]
res = CW / "RESULTS-GY.md"
if res.exists() and NAME in res.read_text(errors="ignore"):
    hits.append(str(res))
out["d_name_scrub"] = {"files": len(products) + 1, "hits": hits}

# (e) confinement ----------------------------------------------------
r = subprocess.run(
    [sys.executable, str(DECOMP / "tools" / "build_segment.py"),
     "--model", "865", "--baseline", "custom"],
    capture_output=True, text=True, cwd=DECOMP)
conf = '"confinement_pass": true' in r.stdout
out["e_confinement"] = {"confinement_pass": conf,
                        "rc": r.returncode}
(CW / "gy-gates-out.json").write_text(json.dumps(out, indent=1))
print(json.dumps(out, indent=1))
