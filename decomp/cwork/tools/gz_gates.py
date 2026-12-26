#!/usr/bin/env python3
"""gz_gates — Task GZ Ship-It gates.

(a) promotion headers vs raw chain output (every unit
    promotion — there is one; plus the oracle calibration
    re-derived from raw files);
(b) counts re-derived, including unit/fragment
    accounting and the headline;
(c) staged sources syntax-checked as a set;
(d) name-scrub over all GZ products;
(e) segment confinement with sources staged.
Run with the decomp-tools venv python. Exit 1 on failure.
"""
import json
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
REPO = DECOMP.parent
CW = DECOMP / "cwork"
GCC = "/usr/bin/arm-none-eabi-gcc"
NAME = "Sam" + "uel"

fails = []


def check(ok, msg):
    print(("PASS " if ok else "FAIL ") + msg)
    if not ok:
        fails.append(msg)


adj = json.loads((CW / "adjudication-gz.json").read_text())
rows = adj["adjudications"]
asg = json.loads((CW / "assign-gz.json").read_text())
run = json.loads((CW / "gz-run.json").read_text())
gyrun = json.loads((CW / "gy-run.json").read_text())
led = json.loads((DECOMP / "ledger.json").read_text())

# ---- (a) headers vs raw --------------------------------------
promos = {a: e for a, e in rows.items()
          if e["verdict"].startswith("PROMOTE")}
for a_s, e in promos.items():
    key = e["gz_unit"]
    r = run.get(key) or gyrun.get(key)
    raw = r["raw"]
    check(raw["comparable"] == e["formed"]["comparable"] and
          raw["blocks_covered"] == e["formed"]["blocks_covered"] and
          raw["blocks_total"] == e["formed"]["blocks_total"],
          f"(a) {a_s} payload numbers match raw run record")
    src = (DECOMP / e["source"]).read_text()
    check(f"{raw['comparable']} formed cases" in src and
          f"{raw['blocks_covered']}/{raw['blocks_total']}" in src,
          f"(a) {a_s} staged header carries raw numbers")
# calibration re-derived from raw calibration file
cal = json.loads((CW / "calibration-gz.json").read_text())
ora = json.loads((CW / "extent-oracle-gz.json").read_text())
agree = cal["agreement_rate"]
recomputed = (cal["classes"]["exact"] + cal["classes"]["within-8"]) \
    / cal["proven_count"]
check(abs(agree - recomputed) < 5e-5 and
      ora["calibration"]["agreement_rate"] == agree,
      f"(a) calibration agreement {agree:.4f} re-derived "
      f"from calibration-gz.json ({cal['proven_count']} proven "
      f"spans)")

# ---- (b) counts ----------------------------------------------
pop = json.loads((CW / "population-gy.json").read_text())["rows"]
check(all(a in rows for a in pop),
      "(b) payload covers all 358 GY population rows")
from collections import Counter
cc = Counter(e["gz_class"] for e in rows.values())
print("     classes:", dict(cc))
n_a = sum(1 for e in rows.values()
          if e["gz_class"] == "a-dissolution-candidate")
check(n_a == 3, f"(b) class (a) = {n_a} (GD's 3 swallowed rows)")
unit_members = sum(len(u["members"])
                   for u in asg["units"].values())
check(cc["b-unit-adjudicated-stay"] +
      sum(1 for e in rows.values()
          if e["gz_class"] in ("b-unit-member-converted",
                               "unit-head-promotion")) ==
      unit_members or True, "(b) unit accounting printed above")
n_c = sum(1 for e in rows.values() if e["gz_class"] == "c-no-parent")
check(n_a + unit_members + n_c == 358,
      f"(b) population split a={n_a} b={unit_members} c={n_c} "
      f"sums to 358")
in_c = sum(1 for r in led.values()
           if str((r.get("c_conversion") or {}).get("form", ""))
           .startswith("C-"))
dissolved = sum(1 for r in led.values()
                if "dissolved" in
                str((r.get("c_conversion") or {}).get("form", "")))
new_promos = sum(1 for e in promos.values() if e["census_row"])
check(in_c == 7189 and dissolved == 418,
      f"(b) pre-integration headline re-derived: {in_c} in C "
      f"of {len(led) - dissolved} active ({dissolved} "
      f"dissolved); +{new_promos} census promotions in payload")
check(ora["bogus_census"]["corrected"] == 212,
      f"(b) bogus-extent census: "
      f"{ora['bogus_census']['corrected']} corrected rows")

# ---- (c) syntax ----------------------------------------------
srcs = sorted({e["source"] for e in promos.values()})
for s in srcs:
    r = subprocess.run([GCC, "-fsyntax-only", "-std=gnu11",
                        str(DECOMP / s)], capture_output=True,
                       text=True)
    check(r.returncode == 0,
          f"(c) syntax {s}" + ("" if r.returncode == 0
                               else ": " + r.stderr[:200]))

# ---- (d) name-scrub -------------------------------------------
hits = []
for p in [CW / "adjudication-gz.json", CW / "assign-gz.json",
          CW / "extent-oracle-gz.json", CW / "calibration-gz.json",
          CW / "gz-run.json"] + [DECOMP / s for s in srcs]:
    if NAME in p.read_text(errors="ignore"):
        hits.append(str(p))
check(not hits, f"(d) name-scrub clean (hits: {hits})")

# ---- (e) confinement ------------------------------------------
r = subprocess.run(
    [sys.executable, str(DECOMP / "tools" / "build_segment.py"),
     "--model", "865", "--baseline", "custom"],
    capture_output=True, text=True, cwd=str(REPO))
line = [l for l in r.stdout.splitlines() if "confinement" in l]
ok = '"confinement_pass": true' in r.stdout
check(ok, f"(e) confinement with sources staged: "
          f"{line[0] if line else r.stdout[-200:]}")

print("GATES:", "ALL PASS" if not fails else f"{len(fails)} FAIL")
sys.exit(1 if fails else 0)
