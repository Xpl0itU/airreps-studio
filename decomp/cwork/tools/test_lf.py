#!/usr/bin/env python3
"""test_lf — Task LF regression tests for the frame-address
caveat closure in cp_recovery.py and steer_recovery.py (the
JR/LD treatment applied to the main track's recovery runners).

Covers:
  T1  cp_recovery, normal mode, seeded caveat case:
      0x082776ec — a Task CP standing whose recovery counted
      1 caveat case (constant delta 0x418) toward its steered
      differential agreement (adjudication-cp.json: 15 compared,
      1 caveat, verdict "recovered C-semantic"). Post-fix the
      fixed runner must refuse it: verdict "stays asm: steered
      differential FAIL" on the frame-address divergence
      itself, the caveat case NOT counted as agreement, and
      no research-mode logging.
  T2  cp_recovery, research mode
      (CP_RECOVERY_CAVEAT_RESEARCH=1): the same run
      reproduces the era diagnosis (caveat cases counted as
      diagnosis, frame_delta 1048) but the verdict is
      "inconclusive: caveat research (not a standing)", the
      loud per-case log line is emitted, and the result can
      never be written as a standing.
  T3  steer_recovery, normal mode, seeded caveat case:
      0x08277490 — the Task CA standing recovered by
      steer_recovery's own Phase D with 7 caveat cases
      (adjudication-recovery-ca.json). Post-fix: verdict
      "stays asm: steered differential FAIL".
  T4  Route control, cp_recovery normal mode: 0x0828db40 —
      a Task CP recovery whose differential was caveat-clean
      (16 compared, 0 caveat cases) still adjudicates
      normally through the fixed runner: verdict
      "recovered C-semantic", diff_caveat_cases 0.

Run with the decomp-tools venv python, from anywhere:
  python3 test_lf.py [--only T1,T4] [--keep]
Scratch lives under LF_SCRATCH (default /tmp/lf-tests).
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
TOOLCHAIN = [
    str(Path.home() / "workspace" / "airreps" / "decomp-tools"
        / "llvm-et-arm-19.1.5" / "bin"),
    str(Path.home() / "workspace" / "airreps" / "decomp-tools"
        / "arm-gnu-toolchain-13.2.Rel1-x86_64-arm-none-eabi"
        / "bin"),
]
SCRATCH = Path(os.environ.get("LF_SCRATCH", "/tmp/lf-tests"))

RESULTS = []


def report(name, ok, detail=""):
    RESULTS.append((name, ok, detail))
    print(f"[{'PASS' if ok else 'FAIL'}] {name} {detail}",
          flush=True)


def run(args, env_extra=None, timeout=1800):
    env = dict(os.environ)
    env["PATH"] = ":".join(TOOLCHAIN) + ":" + env["PATH"]
    # CQ's reproducibility configuration for the recovery
    # runners (hash-order pinning).
    env.setdefault("PYTHONHASHSEED", "0")
    env.pop("CP_RECOVERY_CAVEAT_RESEARCH", None)
    env.pop("STEER_RECOVERY_CAVEAT_RESEARCH", None)
    if env_extra:
        env.update(env_extra)
    p = subprocess.run(args, capture_output=True, text=True,
                       env=env, cwd=str(DECOMP), timeout=timeout)
    return p.returncode, p.stdout, p.stderr


def verdict_of(stdout):
    for line in reversed(stdout.strip().splitlines()):
        line = line.strip()
        if line.startswith("{"):
            try:
                rec = json.loads(line)
            except json.JSONDecodeError:
                continue
            if "verdict" in rec:
                return rec
    return None


def t1():
    rc, out, err = run([str(VENV_PY),
                        str(HERE / "cp_recovery.py"),
                        "0x082776ec",
                        "--merged", "cwork/results-band2.json",
                        "--baseline-uncovered",
                        "cwork/baseline-uncovered-cp-ca.json"])
    rec = verdict_of(out)
    ok = (rec is not None
          and rec["verdict"] == "stays asm: steered "
                                "differential FAIL"
          and "frame-address" in (rec.get("diff_fail") or "")
          and rec.get("diff_caveat_cases", 0) >= 1
          and "CAVEAT RESEARCH MODE" not in err)
    report("T1 cp_recovery caveat case refuses (normal mode)",
           ok, f"(rc={rc}, verdict="
               f"{rec and rec.get('verdict')!r}, caveat_cases="
               f"{rec and rec.get('diff_caveat_cases')})")


def t2():
    rc, out, err = run([str(VENV_PY),
                        str(HERE / "cp_recovery.py"),
                        "0x082776ec",
                        "--merged", "cwork/results-band2.json",
                        "--baseline-uncovered",
                        "cwork/baseline-uncovered-cp-ca.json"],
                       env_extra={
                           "CP_RECOVERY_CAVEAT_RESEARCH": "1"})
    rec = verdict_of(out)
    ok = (rec is not None
          and rec["verdict"] == "inconclusive: caveat research "
                                "(not a standing)"
          and rec.get("caveat_research") is True
          and rec.get("diff_caveat_cases", 0) >= 1
          and rec.get("frame_delta") == 1048
          and "[LF] CAVEAT RESEARCH MODE" in err
          and "NOT a standing" in err)
    report("T2 cp_recovery research mode cannot stand", ok,
           f"(rc={rc}, verdict={rec and rec.get('verdict')!r}, "
           f"frame_delta={rec and rec.get('frame_delta')})")


def t3():
    rc, out, err = run([str(VENV_PY),
                        str(HERE / "steer_recovery.py"),
                        "0x08277490",
                        "--merged", "cwork/results-band2.json",
                        "--baseline-uncovered",
                        "cwork/baseline-uncovered-ca.json"])
    rec = verdict_of(out)
    ok = (rec is not None
          and rec["verdict"] == "stays asm: steered "
                                "differential FAIL"
          and "frame-address" in (rec.get("diff_fail") or "")
          and rec.get("diff_caveat_cases", 0) >= 1
          and "CAVEAT RESEARCH MODE" not in err)
    report("T3 steer_recovery caveat case refuses (normal "
           "mode)", ok,
           f"(rc={rc}, verdict="
           f"{rec and rec.get('verdict')!r}, caveat_cases="
           f"{rec and rec.get('diff_caveat_cases')})")


def t4():
    rc, out, err = run([str(VENV_PY),
                        str(HERE / "cp_recovery.py"),
                        "0x0828db40",
                        "--merged", "cwork/results-band3.json",
                        "--baseline-uncovered",
                        "cwork/baseline-uncovered-cp-band3.json"])
    rec = verdict_of(out)
    ok = (rec is not None
          and rec["verdict"] == "recovered C-semantic"
          and rec.get("diff_caveat_cases") == 0
          and rec.get("frame_delta") is None)
    report("T4 cp_recovery caveat-clean route control still "
           "recovers", ok,
           f"(rc={rc}, verdict={rec and rec.get('verdict')!r}, "
           f"compared={rec and rec.get('diff_compared')})")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--only", default=None)
    ap.add_argument("--keep", action="store_true")
    args = ap.parse_args()
    SCRATCH.mkdir(parents=True, exist_ok=True)
    tests = {"T1": t1, "T2": t2, "T3": t3, "T4": t4}
    only = (set(args.only.split(",")) if args.only
            else set(tests))
    for name in sorted(only):
        tests[name]()
    failed = [n for n, ok, _ in RESULTS if not ok]
    print(f"test_lf: {len(RESULTS) - len(failed)}/"
          f"{len(RESULTS)} PASS")
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
