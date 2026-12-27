#!/usr/bin/env python3
"""Task IH Ship-It gates, re-derived from the raw artefacts:
(a) every figure quoted in RESULTS-IH / adjudication-ih.json
    against the driver JSONs and ih-bytecmp.json;
(b) counts re-derived (census pairs/files, payload entries);
(c) staged sources byte-identical (cmp) to the measured
    variants and syntax-clean under both compilers with
    strict prototype diagnostics on;
(d) name scrub over the IH artefacts;
(e) confinement build with the corrected sources staged.
"""
import hashlib
import json
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
REPO = DECOMP.parent
CW = DECOMP / "cwork"

GCC13 = Path.home() / "workspace/airreps/decomp-tools/arm-gnu-toolchain-13.2.Rel1-x86_64-arm-none-eabi/bin/arm-none-eabi-gcc"
GCC15 = Path.home() / "workspace/airreps/mp-build/toolchains/gcc15/bin/arm-none-eabi-gcc"
FLAGS = ["-mcpu=cortex-m4", "-mthumb", "-mfloat-abi=soft",
         "-fno-builtin", "-ffunction-sections", "-fdata-sections",
         "-nostdlib", "-Wall", "-Wno-unused", "-Wno-parentheses",
         "-Wno-misleading-indentation", "-Wno-format",
         "-Wno-sign-compare", "-Wno-unused-result", "-fsyntax-only"]

ok = True


def check(name, cond, detail=""):
    global ok
    print(f"[{'PASS' if cond else 'FAIL'}] {name} {detail}")
    ok = ok and cond


def drv(name):
    return json.loads((CW / name).read_text())


# (a) figures vs raw
bc = json.loads((CW / "ih-bytecmp.json").read_text())
for addr, sym, short in (("0x08285538", "fn_08285538", "85538"),
                         ("0x082b2a48", "fn_082b2a48", "2a48")):
    s13 = drv(f"ih-{short}-shipped-gcc13.json")
    c13 = drv(f"ih-{short}-corrected-gcc13.json")
    c15 = drv(f"ih-{short}-corrected-gcc15.json")
    keys = ("verdict", "comparable", "failures", "blocks_total",
            "blocks_covered", "cand_text_bytes")
    same13 = all(s13[k] == c13[k] for k in keys)
    same15 = all(c13[k] == c15[k] for k in keys)
    check(f"(a) {addr} formed figures shipped==corrected gcc13",
          same13, json.dumps({k: c13[k] for k in keys}))
    check(f"(a) {addr} formed figures corrected gcc13==gcc15",
          same15)
    check(f"(a) {addr} verdict C-semantic, 0 failures, full cov",
          c13["verdict"] == "C-semantic" and c13["failures"] == 0
          and c13["blocks_covered"] == c13["blocks_total"])
    check(f"(a) {addr} .text byte-identical gcc13 (bytecmp)",
          bc[addr]["gcc13_identical"] is True,
          bc[addr]["gcc13_corrected"]["sha256"][:16])
    check(f"(a) {addr} shipped source fails gcc15 compile",
          "error" in bc[addr]["gcc15_shipped"])

# (b) counts re-derived
cen = json.loads((CW / "ih-census.json").read_text())
check("(b) census in-class pairs == 3",
      len(cen["summary"]["in_class_pairs"]) == 3,
      str(cen["summary"]["in_class_pairs"]))
check("(b) census files affected == 2",
      len(cen["summary"]["files_affected"]) == 2)
check("(b) pattern/probe sets identical",
      cen["summary"]["pattern_only"] == []
      and cen["summary"]["probe_only"] == [])
check("(b) census scope counts",
      cen["method"]["files_checked"] == 11244
      and cen["method"]["headers_checked"] == 6)
pay = json.loads((CW / "adjudication-ih.json").read_text())
check("(b) payload entries == 2 PROMOTE restatements",
      len(pay["adjudications"]) == 2 and all(
          e["verdict"].startswith("PROMOTE")
          for e in pay["adjudications"].values()))
led = json.loads((DECOMP / "ledger.json").read_text())
inc = sum(1 for r in led.values()
          if isinstance(r.get("c_conversion"), dict)
          and r["c_conversion"].get("form", "").startswith("C-"))
check("(b) ledger in-C count unchanged at 7,238", inc == 7238,
      str(inc))

# (c) staged sources: cmp vs variants + strict syntax, both cc
for rel, var in (("src/app/0828/app_fn_08285538.c",
                  "cwork/ih-variants/app_fn_08285538.c"),
                 ("src/app/082b/app_fn_082b2a48.c",
                  "cwork/ih-variants/app_fn_082b2a48.c")):
    a = (DECOMP / rel).read_bytes()
    b = (DECOMP / var).read_bytes()
    check(f"(c) staged == measured variant: {rel}", a == b)
    for cc, extra in ((GCC13, ["-Werror=strict-prototypes"]),
                      (GCC15, ["-std=gnu17",
                               "-Werror=strict-prototypes"]),
                      (GCC15, [])):
        r = subprocess.run([str(cc), *FLAGS, *extra,
                            str(DECOMP / rel)],
                           capture_output=True, text=True)
        check(f"(c) strict syntax clean: {rel} "
              f"{cc.parent.parent.name} extra={extra}",
              r.returncode == 0, r.stderr.strip().splitlines()[-1]
              if r.returncode else "")

# (d) name scrub (needle assembled so this checker does
# not itself carry the literal)
NEEDLE = "Sam" + "uel"
bad = []
for p in [CW / "adjudication-ih.json", CW / "RESULTS-IH.md",
          CW / "ih-census.json", CW / "ih-bytecmp.json",
          CW / "ih-variants/app_fn_08285538.c",
          CW / "ih-variants/app_fn_082b2a48.c",
          DECOMP / "src/app/0828/app_fn_08285538.c",
          DECOMP / "src/app/082b/app_fn_082b2a48.c",
          HERE / "ih_census.py", HERE / "ih_bytecmp.py",
          HERE / "ih_gates.py"]:
    if p.exists() and NEEDLE in p.read_text(errors="ignore"):
        bad.append(str(p))
check("(d) name scrub (maintainer's personal name)", not bad,
      str(bad))

# (e) confinement with corrected sources staged
r = subprocess.run(
    [sys.executable, str(DECOMP / "tools/build_segment.py"),
     "--model", "865", "--baseline", "custom"],
    capture_output=True, text=True, cwd=REPO)
seg = json.loads(r.stdout)
conf = seg["stock_confinement"]["confinement_pass"] is True
check("(e) confinement_pass with staged sources", conf,
      f"built_sha256={seg['built_sha256']}")
check("(e) built sha == standing build of record 3996c307...",
      seg["built_sha256"] ==
      "3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148")

print("ALL GATES PASS" if ok else "GATES FAILED")
sys.exit(0 if ok else 1)
