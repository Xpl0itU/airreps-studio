#!/usr/bin/env python3
"""test_ld — Task LD regression tests for the boot track's
frame-address caveat closure (the JR treatment applied to
bootregion_probe.py).

Covers:
  T1  Seeded caveat case, normal mode: 0x08004a00 — the one
      boot standing the caveat ever promoted (Task CE, delta
      0x418; convicted by Task KV's daemon re-adjudication).
      Pre-fix behaviour, re-verified on this tree before the
      fix: tier C-semantic, verdict PASS, coverage
      frame_caveat_delta 1048. Post-fix the fixed tool must
      refuse it: verdict FAIL on the r0 divergence itself,
      tier asm, no research-mode logging.
  T2  Research mode (BOOTREGION_CAVEAT_RESEARCH=1): the same
      candidate reproduces the era diagnosis (constant delta
      0x418, full coverage) but the verdict is INCONCLUSIVE —
      which never counts in this tool's gate discipline — the
      run logs loudly per accepted case, and the tier stays
      asm, so the result can never be written as a standing.
  T3  Route control, normal mode: 0x08005dc6 (Task CN plain
      PASS, 16/16 blocks, no steering, no caveat) still
      adjudicates normally through the fixed tool: verdict
      PASS, tier C-semantic, frame_caveat_delta null.

Run with the decomp-tools venv python, from anywhere:
  python3 test_ld.py [--only T1,T3] [--keep]
Scratch lives under LD_SCRATCH (default /tmp/ld-tests).
Exit 0 iff every selected check passes.
"""
import argparse
import json
import os
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
VENV_PY = Path.home() / "workspace" / "airreps" / \
    "decomp-tools" / "venv" / "bin" / "python"
SCRATCH = Path(os.environ.get("LD_SCRATCH", "/tmp/ld-tests"))

RESULTS = []

DRIVER = r"""
import importlib.util
import json
import sys
from pathlib import Path
DECOMP = Path(%r)
spec = importlib.util.spec_from_file_location(
    "bootregion_probe", DECOMP / "tools" / "bootregion_probe.py")
bp = importlib.util.module_from_spec(spec)
spec.loader.exec_module(bp)
FNS = {
    "0x08004a00": {"address": "0x08004a00",
                   "symbol": "boot_08004a00",
                   "source": "src/boot/boot_08004a00.c", "size": 62,
                   "leaf": False,
                   "callees": [0x0800495A, 0x080049B0],
                   "returns_value": True},
    "0x08005dc6": {"address": "0x08005dc6",
                   "symbol": "boot_08005dc6",
                   "source": "src/boot/boot_08005dc6.c", "size": 130,
                   "leaf": False,
                   "callees": [0x080045E0, 0x08005118, 0x08005658],
                   "returns_value": True},
}
baseline = bp.BASELINE.read_bytes()
for addr in sys.argv[1:]:
    r = bp.probe(FNS[addr], ["gcc13"], True, baseline)
    sem = r.get("semantic") or {}
    cov = sem.get("coverage") or {}
    print(json.dumps({
        "address": addr, "tier": r["tier"],
        "verdict": sem.get("verdict"), "detail": sem.get("detail"),
        "frame_caveat_delta": cov.get("frame_caveat_delta"),
        "blocks": [cov.get("blocks_covered"),
                   cov.get("blocks_total")],
        "steered_plans": cov.get("steered_plans")}), flush=True)
"""


def report(name, ok, detail=""):
    RESULTS.append((name, ok, detail))
    print(f"[{'PASS' if ok else 'FAIL'}] {name} {detail}",
          flush=True)


def run_driver(scratch, addrs, env_extra=None, timeout=1200):
    drv = scratch / "ld_driver.py"
    drv.write_text(DRIVER % str(DECOMP))
    env = dict(os.environ)
    env.pop("BOOTREGION_CAVEAT_RESEARCH", None)
    if env_extra:
        env.update(env_extra)
    p = subprocess.run([str(VENV_PY), str(drv), *addrs],
                       capture_output=True, text=True, env=env,
                       cwd=str(DECOMP), timeout=timeout)
    rows = {}
    for line in p.stdout.splitlines():
        line = line.strip()
        if line.startswith("{"):
            row = json.loads(line)
            rows[row["address"]] = row
    return p.returncode, rows, p.stdout + p.stderr


def t1_t3(scratch):
    rc, rows, txt = run_driver(scratch, ["0x08004a00", "0x08005dc6"])
    r = rows.get("0x08004a00", {})
    ok = (rc == 0 and r.get("verdict") == "FAIL"
          and r.get("tier") == "asm"
          and "r0 differs" in (r.get("detail") or "")
          and r.get("frame_caveat_delta") is None
          and "CAVEAT RESEARCH MODE" not in txt)
    report("T1 caveat case 0x08004a00 refuses in normal mode", ok,
           f"(verdict={r.get('verdict')}, tier={r.get('tier')}, "
           f"detail={r.get('detail')!r})")
    r = rows.get("0x08005dc6", {})
    ok = (rc == 0 and r.get("verdict") == "PASS"
          and r.get("tier") == "C-semantic"
          and r.get("blocks") == [16, 16]
          and r.get("frame_caveat_delta") is None)
    report("T3 route control 0x08005dc6 adjudicates normally", ok,
           f"(verdict={r.get('verdict')}, tier={r.get('tier')}, "
           f"blocks={r.get('blocks')})")


def t2(scratch):
    rc, rows, txt = run_driver(
        scratch, ["0x08004a00"],
        env_extra={"BOOTREGION_CAVEAT_RESEARCH": "1"})
    r = rows.get("0x08004a00", {})
    ok = (rc == 0 and r.get("verdict") == "INCONCLUSIVE"
          and r.get("tier") == "asm"
          and r.get("frame_caveat_delta") == 1048
          and r.get("blocks") == [6, 6]
          and "[LD] CAVEAT RESEARCH MODE" in txt
          and "NOT a standing" in txt
          and "never a standing" in (r.get("detail") or ""))
    report("T2 research mode diagnoses but can never stand", ok,
           f"(verdict={r.get('verdict')}, tier={r.get('tier')}, "
           f"delta={r.get('frame_caveat_delta')})")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--only", default=None)
    ap.add_argument("--keep", action="store_true")
    args = ap.parse_args()
    only = set(args.only.split(",")) if args.only else None
    SCRATCH.mkdir(parents=True, exist_ok=True)
    if only is None or "T1" in only or "T3" in only:
        t1_t3(SCRATCH)
    if only is None or "T2" in only:
        t2(SCRATCH)
    bad = [n for n, ok, _ in RESULTS if not ok]
    print(f"\n{len(RESULTS) - len(bad)}/{len(RESULTS)} "
          f"checks passed")
    if bad:
        print("FAILED:", ", ".join(bad))
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
