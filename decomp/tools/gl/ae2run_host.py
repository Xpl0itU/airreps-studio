#!/usr/bin/env python3
"""ae2run_host — host-proof daemon resolution (Task GV).

The ae2run daemon is built -march=native (+ C-side PGO), so
a binary is only valid on hosts whose ISA covers the build
host's. This VM migrates hosts without notice; in Task GT a
shipped binary SIGILLed (AVX512-VBMI gone) and 137 records
fell back to the Python chain. The maintainer's ruling
(2026-12-25): never fall back to Python for adjudication —
detect, recover at daemon speed, or fail loud.

What lives here:
- CPU signature: the ISA-relevant subset of /proc/cpuinfo
  flags (the extensions a -march=native build may emit).
- Build stamp: build.sh writes <binary>.hostsig.json with
  the flags the binary REQUIRES (native build: the build
  host's ISA flags; x86-64-v2 build: the fixed v2 set).
  A binary runs only if required ⊆ current host flags.
- ensure_binary(): the chain's one resolution path.
  Order: native variant -> v2 variant -> on-host rebuild
  (build.sh --pgo) -> on-host v2 build. A variant is used
  only after the admission gate (gv_admit.py: parity
  sample + fail probe vs the Python ground truth, zero
  mismatches) has passed for this binary on this host;
  admissions are cached in admitted.json keyed by
  (binary md5, host signature). Recovery is serialised
  with an flock so concurrent chain processes heal once.
  Total failure raises RuntimeError naming the daemon
  problem — adjudication never silently degrades.

AE2RUN_HOST_OFF=1 disables all of this (build.sh's PGO
training step and the gate harnesses use it to spawn an
explicitly chosen binary). Binaries without a stamp are
harness property and are never resolved through here.

Task OH (2026-12-31, the maintainer's decision): the
production daemon is the Blood port (tools/ae2run-blood,
binary at tools/ae2run/target-blood/release/ae2run,
stamped "v2" — its Unicorn is the chain's x86-64-v2 set).
By default ensure_binary() serves ONLY the Blood binary:
usable + admitted, else an on-host rebuild via
ae2run-blood/build.sh (which hash-pins its output), else
RuntimeError. There is no silent fallback to Rust. The
Rust daemon remains intact as the verifier and as the
deliberate rollback: AE2RUN_DAEMON=rust selects the
original native -> v2 -> rebuild resolution below. That
env var is the only flavour switch, and setting it is a
deliberate operator act, documented in RESULTS-OH.md.

Task PQ (2027-01-01, the maintainer's decision): the
Blood line is scrapped; production reverts to the Rust
daemon. flavour() now defaults to "rust": by default
ensure_binary() serves ONLY the Rust daemon via the
original native -> v2 -> rebuild resolution below, and
the production binary is the tail-exec x86-64-v2 build
(tools/ae2run/target-v2/release/ae2run; runner.rs carries
the Task OC tail-arrival repair, landed on main by PQ —
see RESULTS-PQ.md for the admission/control/shadow
proofs). AE2RUN_DAEMON=blood remains as the deliberate
selection of the outgoing daemon until the cleanup
removes it; it is never a silent fallback.
"""
import fcntl
import hashlib
import json
import os
import subprocess
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CRATE = DECOMP / "tools" / "ae2run"
NATIVE_BIN = CRATE / "target" / "release" / "ae2run"
V2_BIN = CRATE / "target-v2" / "release" / "ae2run"
BLOOD_BIN = CRATE / "target-blood" / "release" / "ae2run"
BLOOD_CRATE = DECOMP / "tools" / "ae2run-blood"
ADMITTED = CRATE / "admitted.json"
LOCK = CRATE / ".recover.lock"

_ISA_PREFIXES = ("sse", "avx", "bmi", "fma", "f16c", "aes",
                 "sha", "xsave", "amx")
_ISA_EXACT = {"popcnt", "lzcnt", "movbe", "pclmulqdq",
              "rdrand", "rdseed", "adx", "clflushopt",
              "clwb", "clzero", "pni", "ssse3"}
# x86-64-v2 baseline as named in /proc/cpuinfo flags.
V2_REQUIRED = ["pni", "ssse3", "sse4_1", "sse4_2", "popcnt"]


def isa_flags():
    """ISA-relevant flags of the current host (first CPU)."""
    for line in Path("/proc/cpuinfo").read_text().splitlines():
        if line.startswith("flags"):
            raw = line.split(":", 1)[1].split()
            return sorted(f for f in raw
                          if f.startswith(_ISA_PREFIXES)
                          or f in _ISA_EXACT)
    return []


def hostsig(flags=None):
    return hashlib.sha256(
        " ".join(flags if flags is not None else isa_flags())
        .encode()).hexdigest()[:16]


def _md5(path):
    h = hashlib.md5()
    with open(path, "rb") as f:
        for chunk in iter(lambda: f.read(1 << 20), b""):
            h.update(chunk)
    return h.hexdigest()


def stamp_path(binpath):
    return Path(str(binpath) + ".hostsig.json")


def read_stamp(binpath):
    p = stamp_path(binpath)
    if not p.exists():
        return None
    try:
        return json.loads(p.read_text())
    except Exception:
        return None


def write_stamp(binpath, variant):
    binpath = Path(binpath)
    required = isa_flags() if variant == "native" else V2_REQUIRED
    stamp = {"variant": variant, "required_flags": required,
             "md5": _md5(binpath), "hostsig": hostsig(),
             "built_at": time.strftime("%Y-%m-%dT%H:%M:%S%z")}
    stamp_path(binpath).write_text(json.dumps(stamp, indent=1))
    return stamp


def usable(binpath):
    """(ok, reason): binary exists, is stamped, the stamp's
    md5 matches the file, and this host covers its ISA."""
    binpath = Path(binpath)
    if not binpath.exists():
        return False, "missing"
    stamp = read_stamp(binpath)
    if stamp is None:
        return False, "no build stamp"
    if stamp.get("md5") != _md5(binpath):
        return False, "binary differs from its build stamp"
    missing = [f for f in stamp.get("required_flags", [])
               if f not in isa_flags()]
    if missing:
        return False, f"host lacks ISA flags {missing}"
    return True, stamp.get("variant", "?")


def _admitted_md5s():
    if not ADMITTED.exists():
        return set()
    try:
        data = json.loads(ADMITTED.read_text())
    except Exception:
        return set()
    sig = hostsig()
    return {e["md5"] for e in data.get("entries", [])
            if e.get("hostsig") == sig}


def _record_admission(binpath, variant):
    data = {"entries": []}
    if ADMITTED.exists():
        try:
            data = json.loads(ADMITTED.read_text())
        except Exception:
            pass
    data["entries"] = [e for e in data.get("entries", [])
                       if e["md5"] != _md5(binpath)]
    data["entries"].append(
        {"md5": _md5(binpath), "hostsig": hostsig(),
         "variant": variant,
         "at": time.strftime("%Y-%m-%dT%H:%M:%S%z")})
    ADMITTED.write_text(json.dumps(data, indent=1))


def admit(binpath):
    """Run the admission gate (gv_admit.py) on a binary.
    Returns (ok, tail-of-output)."""
    r = subprocess.run(
        [sys.executable, str(HERE / "gv_admit.py"), str(binpath)],
        capture_output=True, text=True, timeout=3600)
    tail = (r.stdout + r.stderr).strip().splitlines()[-3:]
    if r.returncode == 0:
        stamp = read_stamp(binpath) or {}
        _record_admission(binpath, stamp.get("variant", "?"))
        return True, tail
    return False, tail


def _build(mode):
    r = subprocess.run(["./build.sh", mode], cwd=CRATE,
                       capture_output=True, text=True,
                       timeout=7200)
    if r.returncode != 0:
        raise RuntimeError(
            f"ae2run rebuild ({mode}) failed: "
            + "\n".join((r.stdout + r.stderr).splitlines()[-5:]))


def _build_blood():
    r = subprocess.run(["./build.sh"], cwd=BLOOD_CRATE,
                       capture_output=True, text=True,
                       timeout=7200)
    if r.returncode != 0:
        raise RuntimeError(
            "ae2run-blood rebuild failed: "
            + "\n".join((r.stdout + r.stderr).splitlines()[-5:]))


def flavour():
    """Daemon flavour: "rust" (production default, Task PQ)
    or "blood" (deliberate selection of the outgoing
    daemon via AE2RUN_DAEMON=blood). Anything else is a
    configuration error and fails loud."""
    f = os.environ.get("AE2RUN_DAEMON", "rust").lower()
    if f not in ("blood", "rust"):
        raise RuntimeError(
            f"AE2RUN_DAEMON={f!r}: expected 'rust' or 'blood'")
    return f


def _ensure_blood():
    """Resolve the Blood daemon, recovering automatically.
    Blood only: no Rust candidate is ever substituted."""
    admitted = _admitted_md5s()
    ok, why = usable(BLOOD_BIN)
    if ok and _md5(BLOOD_BIN) in admitted:
        return BLOOD_BIN
    with open(LOCK, "w") as lf:
        fcntl.flock(lf, fcntl.LOCK_EX)
        admitted = _admitted_md5s()
        problems = []
        ok, why = usable(BLOOD_BIN)
        if not ok:
            problems.append(f"{BLOOD_BIN}: {why}")
        elif _md5(BLOOD_BIN) in admitted:
            return BLOOD_BIN
        else:
            ok, tail = admit(BLOOD_BIN)
            if ok:
                return BLOOD_BIN
            problems.append(
                f"{BLOOD_BIN}: admission gate failed {tail}")
        try:
            _build_blood()
        except RuntimeError as e:
            problems.append(str(e))
        else:
            ok, why = usable(BLOOD_BIN)
            if not ok:
                problems.append(f"rebuilt {BLOOD_BIN}: {why}")
            else:
                ok, tail = admit(BLOOD_BIN)
                if ok:
                    return BLOOD_BIN
                problems.append(
                    f"rebuilt {BLOOD_BIN}: gate failed {tail}")
        raise RuntimeError(
            "ae2run Blood daemon unavailable on this host "
            f"(hostsig {hostsig()}): " + "; ".join(problems)
            + ". No fallback was taken: the Rust daemon is "
              "reachable only via the deliberate "
              "AE2RUN_DAEMON=rust switch (Task OH); Python "
              "adjudication is banned (Task GV); no record "
              "was adjudicated.")


def ensure_binary():
    """Resolve the daemon binary for this host, recovering
    automatically. Raises RuntimeError if no daemon can be
    made available — the caller must fail loud, never fall
    back to Python adjudication."""
    if os.environ.get("AE2RUN_HOST_OFF"):
        return BLOOD_BIN if flavour() == "blood" else NATIVE_BIN
    if flavour() == "blood":
        return _ensure_blood()
    admitted = _admitted_md5s()
    for cand in (NATIVE_BIN, V2_BIN):
        ok, why = usable(cand)
        if ok and _md5(cand) in admitted:
            return cand
    with open(LOCK, "w") as lf:
        fcntl.flock(lf, fcntl.LOCK_EX)
        admitted = _admitted_md5s()
        problems = []
        for cand in (NATIVE_BIN, V2_BIN):
            ok, why = usable(cand)
            if not ok:
                problems.append(f"{cand}: {why}")
                continue
            if _md5(cand) in admitted:
                return cand
            ok, tail = admit(cand)
            if ok:
                return cand
            problems.append(f"{cand}: admission gate failed {tail}")
        for mode, cand in (("--pgo", NATIVE_BIN), ("--v2", V2_BIN)):
            try:
                _build(mode)
            except RuntimeError as e:
                problems.append(str(e))
                continue
            ok, why = usable(cand)
            if not ok:
                problems.append(f"rebuilt {cand}: {why}")
                continue
            ok, tail = admit(cand)
            if ok:
                return cand
            problems.append(f"rebuilt {cand}: gate failed {tail}")
        raise RuntimeError(
            "ae2run daemon unavailable on this host "
            f"(hostsig {hostsig()}): " + "; ".join(problems)
            + ". Python adjudication is banned (Task GV); "
              "no record was adjudicated.")


if __name__ == "__main__":
    if sys.argv[1] == "stamp":
        print(json.dumps(write_stamp(sys.argv[2], sys.argv[3])))
    elif sys.argv[1] == "sig":
        print(hostsig(), isa_flags())
    elif sys.argv[1] == "ensure":
        t0 = time.perf_counter()
        p = ensure_binary()
        print(p, f"({time.perf_counter() - t0:.3f}s)")
    else:
        sys.exit(f"usage: {sys.argv[0]} stamp|sig|ensure ...")
