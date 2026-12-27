#!/usr/bin/env python3
"""Task IG Ship-It gates (a)-(e).  Run from the repo root.

(a) every figure cited in adjudication-ig.json re-derived from
    the raw fw-opt tables / driver JSON;
(b) census + payload counts re-derived from ig-census.json;
(c) the three staged sources syntax-checked as a set under
    gcc13 and gcc15 with -Werror=implicit-function-declaration,
    and byte-compared against the measured ig-variants files;
(d) name scrub over the IG artefacts (the name is read from
    ~/USER.md at runtime, never embedded);
(e) segment confinement with the corrected sources staged.
"""
import json
import re
import subprocess
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[3]
DECOMP = REPO / "decomp"
CW = DECOMP / "cwork"
FAIL = []


def check(cond, label):
    print(("PASS " if cond else "FAIL ") + label)
    if not cond:
        FAIL.append(label)


def table(name):
    d = json.loads((CW / name).read_text())
    assert d["complete"] is True and d["tree_restored"] is True, name
    return d["rows"][0]


def meas(row, key="variant"):
    m = row[key]
    return (m["verdict"], m["comparable"], m["failures"],
            m["blocks_covered"], m["blocks_total"], m["cand_text_bytes"])


# (a) figures vs raw
r = table("fw-opt-ig-359f4c-gcc13-Os-table.json")
check(meas(r, "baseline") == ("C-semantic", 36, 0, 6, 6, 3760)
      and meas(r) == ("C-semantic", 36, 0, 6, 6, 3760),
      "(a) 0x08359f4c gcc13@-Os corrected = baseline figures exactly")
r = table("fw-opt-ig-359f4c-gcc15-Os-table.json")
check(meas(r) == ("C-semantic", 36, 0, 6, 6, 3756)
      and r["decision"] == "keep",
      "(a) 0x08359f4c gcc15@-Os 3,756 B, keep")
r = table("fw-opt-ig-359f4c-gcc13-O2-table.json")
check(meas(r) == ("C-semantic", 36, 0, 6, 6, 3888)
      and r["decision"] == "discard", "(a) 0x08359f4c gcc13@-O2 discard")
r = table("fw-opt-ig-359f4c-gcc15-O2-table.json")
check(meas(r) == ("C-semantic", 36, 0, 6, 6, 3812)
      and r["decision"] == "discard", "(a) 0x08359f4c gcc15@-O2 discard")
for cfg in ("gcc13-Os", "gcc15-Os"):
    r = table(f"fw-opt-ig-081dd6e8-{cfg}-table.json")
    check(meas(r, "baseline") == ("C-semantic", 118, 0, 18, 18, 456)
          and meas(r) == ("C-semantic", 118, 0, 18, 18, 456)
          and r["decision"] == "no-change",
          f"(a) 0x081dd6e8 {cfg} corrected = standing figures exactly")
drv = json.loads((CW / "ig-979b8-driver.json").read_text())["runs"]
for run in drv[:2]:
    check((run["verdict"], run["comparable"], run["failures"],
           run["blocks_covered"], run["blocks_total"],
           run["cand_text_bytes"]) == ("FAIL", 6, 1, 9, 12, 116),
          f"(a) 0x082197b8 formed driver {run['config']} figures as cited")
check("thunk_FUN_08309de0 is not an ext_<addr> binding"
      in drv[2]["baseline_link_check"],
      "(a) 0x082197b8 shipped source link-refused by the formed chain")

# (b) counts re-derived
cen = json.loads((CW / "ig-census.json").read_text())
for name in ("gcc13", "gcc15"):
    c = cen["compilers"][name]
    check(c["distinct_file_callee_hits"] == 12
          and c["files_affected"] == 5
          and c["self_call_prefix_hits"] == 2,
          f"(b) census {name}: 12 hits / 5 files / 2 self-call class")
check(cen["comparison"]["union_distinct_file_callee_hits"] == 12
      and cen["comparison"]["intersection_distinct_file_callee_hits"] == 12,
      "(b) census identical under both compilers")
pay = json.loads((CW / "adjudication-ig.json").read_text())
check(sorted(pay) == ["0x081dd6e8", "0x082197b8", "0x08359f4c"],
      "(b) payload carries exactly the 3 shipped-source records")

# (c) staged sources: syntax as a set + byte-identity to measured variants
pairs = [
    ("src/app/0835/app_fn_08359f4c.c", "ig-variants/app_fn_08359f4c.c"),
    ("src/app/081d/app_fn_081dd6e8.c", "ig-variants/app_fn_081dd6e8.c"),
    ("src/app/0821/app_fn_082197b8.c", "ig-variants/app_fn_082197b8.c"),
]
for staged, variant in pairs:
    check((DECOMP / staged).read_bytes() == (CW / variant).read_bytes(),
          f"(c) staged {staged} byte-identical to the measured variant")
FLAGS = ["-mcpu=cortex-m4", "-mthumb", "-mfloat-abi=soft", "-fno-builtin",
         "-ffunction-sections", "-fdata-sections", "-nostdlib", "-Wall",
         "-Wno-unused", "-Wno-parentheses", "-Wno-misleading-indentation",
         "-Wno-format", "-Wno-sign-compare", "-Wno-unused-result",
         "-Werror=implicit-function-declaration", "-fsyntax-only"]
CCS = {
    "gcc13": Path.home() / "workspace/airreps/decomp-tools/arm-gnu-toolchain-13.2.Rel1-x86_64-arm-none-eabi/bin/arm-none-eabi-gcc",
    "gcc15": Path.home() / "workspace/airreps/mp-build/toolchains/gcc15/bin/arm-none-eabi-gcc",
}
for name, cc in CCS.items():
    files = [str(DECOMP / s) for s, _ in pairs]
    r = subprocess.run([str(cc), *FLAGS, *files],
                       capture_output=True, text=True)
    check("implicit declaration" not in r.stderr and r.returncode == 0,
          f"(c) staged set syntax-clean under {name} (rc={r.returncode})")

# (d) name scrub
user = (Path.home() / "USER.md").read_text()
m = re.search(r"\*\*Name:\*\*\s*(\S+)", user)
name = m.group(1)
artefacts = [CW / "ig-census.json", CW / "adjudication-ig.json",
             CW / "RESULTS-IG.md", CW / "ig-979b8-driver.json",
             CW / "tools/ig_census.py", CW / "tools/ig_gates.py"]
for f in artefacts:
    if f.exists():
        check(name not in f.read_text(errors="ignore"),
              f"(d) name scrub: {f.name}")
for s, _ in pairs:
    check(name not in (DECOMP / s).read_text(errors="ignore"),
          f"(d) name scrub: {s}")

# (e) confinement with sources staged
r = subprocess.run(
    ["python3", str(DECOMP / "tools/build_segment.py"),
     "--model", "865", "--baseline", "custom"],
    capture_output=True, text=True, cwd=REPO)
rep = json.loads((DECOMP / "build/segment/865-custom/report.json").read_text())
check(rep["stock_confinement"]["confinement_pass"] is True,
      "(e) confinement_pass: true with corrected sources staged")
print("built_sha256:", rep["built_sha256"])

print("\nGATES:", "ALL PASS" if not FAIL else f"{len(FAIL)} FAILURES: {FAIL}")
sys.exit(1 if FAIL else 0)
