#!/usr/bin/env python3
"""fy_gates — Task FY Ship-It gates over the FY
deliverables:
  (a) headers vs raw chain output — ALL promotions (the
      mechanisms are new): each staged header's comparable
      count and block coverage must match
      adjudication-fy-raw.json; each payload verify block
      must equal its raw entry; no promotion carries a
      fail_detail or partial coverage.
  (b) counts re-derived from the raw file: payload rows,
      promotions under the standing bar, agreement exact.
  (c) staged sources syntax-clean as a set
      (arm-none-eabi-gcc -fsyntax-only).
  (d) name-scrub over the FY product files.
  (e) segment build confinement with the FY sources
      staged (pre-integration caveat: the build's promoted
      set is ledger-driven and FY does not touch the
      ledgers, so the new sources are inert for the build
      until the parent integrates the payload).
Output: fy-gates-out.json. Run with the decomp-tools
venv python (system python3 also works except where the
build needs the toolchain env)."""
import json
import re
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))

PROMOTE_BAR = 4
NAME = "Sam" + "uel"   # built in parts: the scrub must
# not match its own source


def main():
    raw = json.loads((HERE.parent / "adjudication-fy-raw.json")
                     .read_text())
    pay = json.loads((HERE.parent / "adjudication-fy.json")
                     .read_text())
    out = {}

    # (a) headers vs raw, all promotions
    problems = []
    prom_addrs = [a for a, e in pay.items()
                  if e["verdict"].startswith("PROMOTE")]
    for a in prom_addrs:
        e = pay[a]
        r = raw[a]
        src = DECOMP / e["source"]
        text = src.read_text()
        m = re.search(r"(\d+) formed cases\s*(?:\*\s*)?completed",
                      text)
        if not m or int(m.group(1)) != r["comparable"]:
            problems.append(f"{a}: header comparable mismatch")
        m = re.search(r"Block coverage (\d+)/(\d+)", text)
        if not m or (int(m.group(1)), int(m.group(2))) != \
                (r["blocks_covered"], r["blocks_total"]):
            problems.append(f"{a}: header coverage mismatch")
        v = e["verify"]["formed"]
        if v["comparable_cases"] != r["comparable"] or \
                v["blocks_covered"] != r["blocks_covered"] or \
                v["blocks_total"] != r["blocks_total"] or \
                v["fail_detail"] != r["fail_detail"]:
            problems.append(f"{a}: payload verify != raw")
        if r["fail_detail"] is not None or \
                r["blocks_covered"] != r["blocks_total"] or \
                r["comparable"] < PROMOTE_BAR:
            problems.append(f"{a}: promotion below the bar")
    out["a_headers_vs_raw"] = {
        "checked": len(prom_addrs), "problems": problems,
        "pass": not problems}

    # (b) counts re-derived
    raw_prom = [a for a, r in raw.items()
                if "error" not in r and not r["fail_detail"]
                and r["comparable"] >= PROMOTE_BAR
                and r["blocks_covered"] == r["blocks_total"]]
    out["b_counts"] = {
        "raw_rows": len(raw), "payload_rows": len(pay),
        "raw_promotions": len(raw_prom),
        "payload_promotions": len(prom_addrs),
        "agreement": len(raw) == len(pay)
        and sorted(raw_prom) == sorted(prom_addrs)}
    out["b_counts"]["pass"] = out["b_counts"]["agreement"]

    # (c) syntax as a set
    cc = None
    for cand in ("/home/hatch/workspace/airreps/decomp-tools/"
                 "arm-gnu-toolchain-13.2.Rel1-x86_64-arm-none-eabi/"
                 "bin/arm-none-eabi-gcc",):
        if Path(cand).exists():
            cc = cand
    fails = []
    if cc is None:
        fails.append("toolchain gcc not found")
    else:
        for a in prom_addrs:
            src = DECOMP / pay[a]["source"]
            r = subprocess.run(
                [cc, "-fsyntax-only", "-mcpu=cortex-m4",
                 "-mthumb", str(src)],
                capture_output=True, text=True)
            if r.returncode != 0:
                fails.append(f"{a}: {r.stderr[:200]}")
    out["c_syntax"] = {"checked": len(prom_addrs),
                       "failures": fails, "pass": not fails}

    # (d) name-scrub over FY products
    files = []
    for p in (HERE.parent.glob("adjudication-fy*.json"),
              HERE.parent.glob("fy-*.json"),
              HERE.parent.glob("RESULTS-FY.md"),
              HERE.glob("fy_*.py"),
              (HERE.parent / "fy").rglob("*")):
        if isinstance(p, Path):
            files.append(p)
        else:
            files.extend(p)
    for a in prom_addrs:
        files.append(DECOMP / pay[a]["source"])
    hits = []
    for p in files:
        if p.is_file():
            try:
                if NAME in p.read_text(errors="ignore"):
                    hits.append(str(p))
            except OSError:
                pass
    # the scrub word itself appears in this tool's source by
    # construction; exclude fy_gates.py from its own scan
    hits = [h for h in hits if not h.endswith("fy_gates.py")]
    out["d_name_scrub"] = {"files": len(files), "hits": hits,
                           "pass": not hits}

    # (e) segment confinement with sources staged
    r = subprocess.run(
        [sys.executable,
         str(DECOMP / "tools" / "build_segment.py"),
         "--model", "865", "--baseline", "custom"],
        capture_output=True, text=True, cwd=str(DECOMP))
    conf = '"confinement_pass": true' in r.stdout or \
        '"confinement_pass":true' in r.stdout
    m = re.search(r'"diff_bytes_total":\s*(\d+)', r.stdout)
    out["e_confinement"] = {
        "rc": r.returncode, "confinement_pass": conf,
        "diff_bytes_total": int(m.group(1)) if m else None,
        "caveat": "pre-integration: the build's promoted set "
                  "is ledger-driven; FY sources are staged "
                  "but inert until the parent integrates "
                  "adjudication-fy.json",
        "pass": conf and r.returncode == 0}

    out["all_pass"] = all(out[k]["pass"] for k in
                          ("a_headers_vs_raw", "b_counts",
                           "c_syntax", "d_name_scrub",
                           "e_confinement"))
    (HERE.parent / "fy-gates-out.json").write_text(
        json.dumps(out, indent=1))
    print(json.dumps(out, indent=1))


if __name__ == "__main__":
    main()
