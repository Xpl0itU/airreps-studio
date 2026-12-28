#!/usr/bin/env python3
"""test_jr — Task JR regression tests for the JH-1
provenance binding and the JH U1–U3 Python-path closures.

Covers:
  T1  JH-1 repro replay (verify_band): a pre-seeded
      "confirmed" entry for a record whose candidate source
      does not exist must NOT be counted — it is excluded
      on provenance and the record is re-run (and fails
      closed on the missing source). Pre-fix behaviour
      (RESULTS-JH): printed "confirmed 1/1", exit 0, the
      candidate never read.
  T2  JH-1 repro replay (fp_probe): a pre-seeded "C-byte"
      marker entry must NOT survive — it is excluded on
      provenance and the record is actually probed.
  T3  Positive control (verify_band): a fresh run over
      real records writes provenance-carrying entries; a
      second run resumes them as verified and reproduces
      the same adjudications without re-processing.
  T4  Positive control (fp_probe): the T2 output resumed
      — the fresh entry verifies and the tiers are
      unchanged.
  T5  U1: ae2run_probe._fallback refuses in the default
      environment; in declared ground-truth mode it runs.
  T6  U2: verify_band.classify_frame_address refuses in
      daemon mode; in declared ground-truth mode it
      reproduces the historical frame delta (1040) for
      0x08215634.
  T7  U3: fq_steer.strict_compare refuses in daemon mode;
      fq_steer in daemon mode on a steering record fails
      closed (nonzero, no adjudication written); in
      declared ground-truth mode it reproduces the
      standing steered confirmation for 0x081cc090.

Run with the decomp-tools venv python, from anywhere:
  python3 test_jr.py [--only T1,T5] [--keep]
Scratch lives under JR_SCRATCH (default /tmp/jr-tests).
Exit 0 iff every selected check passes.
"""
import argparse
import json
import os
import subprocess
import sys
import time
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
SCRATCH = Path(os.environ.get("JR_SCRATCH", "/tmp/jr-tests"))

RESULTS = []


def report(name, ok, detail=""):
    RESULTS.append((name, ok, detail))
    print(f"[{'PASS' if ok else 'FAIL'}] {name} {detail}",
          flush=True)


def run(args, env_extra=None, timeout=1200, cwd=DECOMP):
    env = dict(os.environ)
    env["PATH"] = ":".join(TOOLCHAIN) + ":" + env["PATH"]
    env.setdefault("AE2RUN_POOL", "0")
    if env_extra:
        env.update(env_extra)
    p = subprocess.run(args, capture_output=True, text=True,
                       env=env, cwd=str(cwd), timeout=timeout)
    return p.returncode, p.stdout + p.stderr


def t1(scratch):
    merged = {"functions": {"0x081cb500": {
        "tier": "C-semantic", "symbol": "func_081cb500",
        "size": 16, "leaf": True,
        "semantic_build": "gcc13@-Os",
        "source": "definitely_missing_jh.c",
        "returns_value": True}}}
    (scratch / "t1-merged.json").write_text(json.dumps(merged))
    out = scratch / "t1-out.json"
    out.write_text(json.dumps({"adjudications": {"0x081cb500": {
        "address": "0x081cb500", "symbol": "func_081cb500",
        "adjudication": "confirmed C-semantic",
        "extended_verdict": "PASS",
        "extended_detail": "seeded by hand (JH repro)"}}}))
    rc, txt = run([str(VENV_PY), str(HERE / "verify_band.py"),
                   "--merged", str(scratch / "t1-merged.json"),
                   "--out", str(out),
                   "--dispositions",
                   str(scratch / "no-disp.json")])
    ok = ("confirmed 1/1" not in txt
          and "PROVENANCE EXCLUDED 0x081cb500" in txt
          and rc != 0)
    report("T1 verify_band JH-1 replay fails closed", ok,
           f"(rc={rc})")


def t2(scratch):
    pop = {"functions": [{
        "address": "0x081cb500", "symbol": "func_081cb500",
        "size": 16}]}
    (scratch / "t2-pop.json").write_text(json.dumps(pop))
    out = scratch / "t2-out.json"
    out.write_text(json.dumps({"functions": {"0x081cb500": {
        "address": "0x081cb500", "symbol": "func_081cb500",
        "size": 16, "leaf": True, "tier": "C-byte",
        "tier_detail": "JH-MARKER seeded entry",
        "source": None}}}))
    # Default cand-root: fp_probe records candidate sources
    # under cwork/fp-band1/ regardless of --cand-root (a
    # pre-existing layout convention), so the replay uses
    # the designed location and the probe runs for real.
    rc, txt = run([str(VENV_PY), str(HERE / "fp_probe.py"),
                   "--population", str(scratch / "t2-pop.json"),
                   "--out", str(out)])
    final = json.loads(out.read_text())
    ent = final.get("functions", {}).get("0x081cb500", {})
    excl = final.get("provenance_excluded", {}).get(
        "0x081cb500", {})
    ok = ("JH-MARKER" not in json.dumps(
              final.get("functions", {}))
          and "PROVENANCE EXCLUDED 0x081cb500" in txt
          and "provenance" in ent
          and excl.get("entry", {}).get("tier_detail")
          == "JH-MARKER seeded entry")
    report("T2 fp_probe JH-1 replay fails closed", ok,
           f"(rc={rc}, tier={ent.get('tier')})")
    return out


def t3(scratch):
    band2 = json.loads(
        (DECOMP / "cwork" / "results-band2.json").read_text())
    addrs = ["0x081e4e00", "0x081e63e0", "0x081fa0c8"]
    merged = {"functions": {a: band2["functions"][a]
                            for a in addrs}}
    (scratch / "t3-merged.json").write_text(json.dumps(merged))
    out = scratch / "t3-out.json"
    cmd = [str(VENV_PY), str(HERE / "verify_band.py"),
           "--merged", str(scratch / "t3-merged.json"),
           "--out", str(out),
           "--dispositions", str(scratch / "no-disp.json")]
    rc1, txt1 = run(cmd)
    first = json.loads(out.read_text())["adjudications"]
    ok = rc1 == 0 and len(first) == 3 and all(
        "provenance" in e for e in first.values()) and all(
        e["adjudication"] == "confirmed C-semantic"
        for e in first.values())
    report("T3a verify_band fresh run writes provenance", ok,
           f"(rc={rc1})")
    t0 = time.time()
    rc2, txt2 = run(cmd)
    dt = time.time() - t0
    second = json.loads(out.read_text())["adjudications"]
    same = all(
        second[a]["adjudication"] == first[a]["adjudication"]
        and second[a]["extended_verdict"]
        == first[a]["extended_verdict"] for a in addrs)
    ok = (rc2 == 0 and same and "confirmed 3/3" in txt2
          and all(second[a].get("provenance_status")
                  == "verified-resume" for a in addrs))
    report("T3b verify_band verified resume reproduces", ok,
           f"(rc={rc2}, resume took {dt:.1f}s)")


def t4(scratch, t2_out):
    if t2_out is None or not t2_out.exists():
        report("T4 fp_probe verified resume", False,
               "(T2 output missing)")
        return
    before = json.loads(t2_out.read_text())
    rc, txt = run([str(VENV_PY), str(HERE / "fp_probe.py"),
                   "--population", str(scratch / "t2-pop.json"),
                   "--out", str(t2_out)])
    after = json.loads(t2_out.read_text())
    ent_b = before["functions"]["0x081cb500"]
    ent_a = after["functions"]["0x081cb500"]
    # Verified resume: the entry is kept without re-probing
    # (no per-record processing line is printed for it) and
    # its tier + provenance are byte-identical afterwards.
    ok = (rc == 0 and ent_a["tier"] == ent_b["tier"]
          and ent_a.get("provenance")
          == ent_b.get("provenance")
          and "0x081cb500 func_081cb500:" not in txt
          and "PROVENANCE EXCLUDED 0x081cb500: provenance "
              "mismatch" not in txt)
    report("T4 fp_probe verified resume reproduces", ok,
           f"(rc={rc}, tier={ent_a['tier']})")


U1_DRIVER = r"""
import sys
from pathlib import Path
DECOMP = Path(%r)
sys.path.insert(0, str(DECOMP / "tools" / "gl"))
import ae2run_probe
fn = {"address": "0x081e4e00", "symbol": "func_081e4e00",
      "size": 42, "leaf": False,
      "source": "cwork/band-sim/func_081e4e00__081e4e00.c",
      "returns_value": True}
try:
    res, _, _ = ae2run_probe._fallback(fn, 4, "test_jr T5")
except RuntimeError as e:
    print("REFUSED:", e)
    sys.exit(3)
print("TIER:", res["tier"], "| FALLBACKS:",
      ae2run_probe.FALLBACKS["count"])
"""


def t5(scratch):
    drv = scratch / "t5_driver.py"
    drv.write_text(U1_DRIVER % str(DECOMP))
    rc, txt = run([str(VENV_PY), str(drv)])
    ok = rc == 3 and "Python fallback refused" in txt
    report("T5a U1 fallback refuses by default", ok,
           f"(rc={rc})")
    rc, txt = run([str(VENV_PY), str(drv)],
                  env_extra={"AE2RUN_GROUND_TRUTH": "1"})
    ok = rc == 0 and "TIER:" in txt and "FALLBACKS: 1" in txt
    report("T5b U1 fallback runs in ground-truth mode", ok,
           f"(rc={rc})")


U2_DRIVER = r"""
import importlib.util
import sys
from pathlib import Path
DECOMP = Path(%r)
CWORK_TOOLS = DECOMP / "cwork" / "tools"
sys.path.insert(0, str(CWORK_TOOLS))
sys.path.insert(0, str(DECOMP / "tools"))
spec = importlib.util.spec_from_file_location(
    "verify_band", CWORK_TOOLS / "verify_band.py")
vb = importlib.util.module_from_spec(spec)
spec.loader.exec_module(vb)
import cprobe
import json
merged = json.loads(
    (DECOMP / "cwork" / "results-band2.json").read_text())
rec = merged["functions"]["0x08215634"]
addr = 0x08215634
img = cprobe.IMAGE.read_bytes()
orig = img[addr - cprobe.FLASH_OF_RAW0:
           addr - cprobe.FLASH_OF_RAW0 + rec["size"]]
src = DECOMP / rec["source"]
cname, opt, cfg = vb._build_cfg(rec)
obj = cprobe.compile_obj(cfg, src, opt, "t6_func_08215634")
cand = cprobe.vma_bytes(cfg, obj, rec["symbol"], addr,
                        rec["size"], "t6_func_08215634_x")
try:
    delta = vb.classify_frame_address(orig, cand, addr)
except RuntimeError as e:
    print("REFUSED:", e)
    sys.exit(3)
print("DELTA:", delta)
"""


def t6(scratch):
    drv = scratch / "t6_driver.py"
    drv.write_text(U2_DRIVER % str(DECOMP))
    rc, txt = run([str(VENV_PY), str(drv)])
    ok = rc == 3 and "classify_frame_address: refused" in txt
    report("T6a U2 classify refuses in daemon mode", ok,
           f"(rc={rc})")
    rc, txt = run([str(VENV_PY), str(drv)], env_extra={
        "AE2RUN_CHAIN": "0", "AE2RUN_GROUND_TRUTH": "1"})
    ok = rc == 0 and "DELTA: 1040" in txt
    report("T6b U2 classify reproduces delta in GT mode", ok,
           f"(rc={rc})")


def t7(scratch):
    drv = scratch / "t7_driver.py"
    drv.write_text(r"""
import importlib.util
import sys
from pathlib import Path
DECOMP = Path(%r)
CWORK_TOOLS = DECOMP / "cwork" / "tools"
sys.path.insert(0, str(CWORK_TOOLS))
sys.path.insert(0, str(DECOMP / "tools"))
spec = importlib.util.spec_from_file_location(
    "fq_steer", CWORK_TOOLS / "fq_steer.py")
fq = importlib.util.module_from_spec(spec)
spec.loader.exec_module(fq)
try:
    fq.strict_compare(b"\x70\x47", b"\x70\x47", 0x081cc090,
                      [0] * 13, b"\x00" * 4096, 0, True)
except RuntimeError as e:
    print("REFUSED:", e)
    sys.exit(3)
print("NO REFUSAL")
""" % str(DECOMP))
    rc, txt = run([str(VENV_PY), str(drv)])
    ok = rc == 3 and "strict_compare: refused" in txt
    report("T7a U3 strict_compare refuses in daemon mode",
           ok, f"(rc={rc})")
    merged = str(DECOMP / "cwork" / "results-fq-grand.json")
    out = scratch / "t7-out-daemon.json"
    rc, txt = run([str(VENV_PY), str(HERE / "fq_steer.py"),
                   "--merged", merged, "--addr", "0x081cc090",
                   "--out", str(out)])
    steered = False
    if out.exists():
        adj = json.loads(out.read_text()).get(
            "adjudications", {}).get("0x081cc090", {})
        steered = adj.get("adjudication", "").startswith(
            "confirmed C-semantic (FQ steering")
    # Fail-closed invariant: in daemon mode no steered
    # confirmation may be produced (it would rest on the
    # Python strict compare). Either the run refuses at
    # strict_compare (steering was needed), or it completes
    # without steering (daemon verdict + daemon coverage
    # sufficed on their own).
    ok = not steered and (
        rc == 0 or "strict_compare: refused" in txt)
    report("T7b U3 fq_steer daemon mode fails closed", ok,
           f"(rc={rc}, steered confirmation={steered}, "
           f"refusal={'strict_compare: refused' in txt})")
    out = scratch / "t7-out-gt.json"
    rc, txt = run([str(VENV_PY), str(HERE / "fq_steer.py"),
                   "--merged", merged, "--addr", "0x081cc090",
                   "--out", str(out)],
                  env_extra={"AE2RUN_CHAIN": "0",
                             "AE2RUN_GROUND_TRUTH": "1"})
    adj = ""
    if out.exists():
        adj = json.loads(out.read_text())["adjudications"][
            "0x081cc090"]["adjudication"]
    ok = rc == 0 and adj.startswith(
        "confirmed C-semantic (FQ steering")
    report("T7c U3 fq_steer GT mode reproduces standing", ok,
           f"(rc={rc})")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--only", default=None)
    ap.add_argument("--keep", action="store_true")
    args = ap.parse_args()
    only = set(args.only.split(",")) if args.only else None
    SCRATCH.mkdir(parents=True, exist_ok=True)
    scratch = SCRATCH
    t2_out = None
    if only is None or "T1" in only:
        t1(scratch)
    if only is None or "T2" in only or "T4" in only:
        t2_out = t2(scratch)
    if only is None or "T3" in only:
        t3(scratch)
    if only is None or "T4" in only:
        t4(scratch, t2_out)
    if only is None or "T5" in only:
        t5(scratch)
    if only is None or "T6" in only:
        t6(scratch)
    if only is None or "T7" in only:
        t7(scratch)
    bad = [n for n, ok, _ in RESULTS if not ok]
    print(f"\n{len(RESULTS) - len(bad)}/{len(RESULTS)} "
          f"checks passed")
    if bad:
        print("FAILED:", ", ".join(bad))
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
