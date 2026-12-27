#!/usr/bin/env python3
"""xtensa_rs_host — host-proof resolution + admission for the
xtensa-rs binary (Task IA; mirrors decomp/tools/gl/
ae2run_host.py, Task GV).

The binary is built -C target-cpu=native, so it is only valid
on hosts whose ISA covers the build host's. Resolution order:
native variant -> v2 variant -> on-host rebuild (build.sh,
then build.sh --v2). A variant is used only after the
ADMISSION GATE passes for this binary on this host:

- run the binary's `drives` mode on the pinned stock DSP0
  segment and compare the FULL record (every drive outcome,
  the assumption counts and both full-state digests) against
  admission-pinned.json, which was generated from the TS core
  (the semantics of record) at gate time;
- fail probe: the same run over a copy of the segment with
  one byte flipped must produce a DIFFERENT record — an
  admission check that cannot fail admits nothing.

Admissions are cached in admitted.json keyed by (binary md5,
host signature). Recovery is serialised with an flock. Total
failure raises RuntimeError: the harness backend refuses,
loudly — it never falls back to the TS core silently (the
TS core stays selectable explicitly, XTENSA_RS unset).

Usage:
  xtensa_rs_host.py stamp <binary> <native|v2>
  xtensa_rs_host.py resolve          (prints the binary path)
"""
import fcntl
import hashlib
import json
import os
import subprocess
import sys
import tempfile
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
REPO = HERE.parents[2]
NATIVE_BIN = HERE / "target" / "release" / "xtensa-rs"
V2_BIN = HERE / "target-v2" / "release" / "xtensa-rs"
ADMITTED = HERE / "admitted.json"
LOCK = HERE / ".recover.lock"
PINNED = HERE / "admission-pinned.json"
SEGMENT = (
    REPO.parent
    / "firmware"
    / "dsp0_s865_V310.1.865.10.CC.bin"
)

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
        return False, "stamp md5 mismatch (stale or rebuilt)"
    missing = [f for f in stamp.get("required_flags", [])
               if f not in isa_flags()]
    if missing:
        return False, f"host lacks ISA flags {missing}"
    return True, "ok"


def _run_drives(binpath, segment_bytes):
    with tempfile.NamedTemporaryFile(
            suffix=".bin", delete=False) as f:
        f.write(segment_bytes)
        tmp = f.name
    try:
        out = subprocess.run(
            [str(binpath), "drives", "--segment", tmp,
             "--assumptions", "default"],
            capture_output=True, text=True, timeout=600)
        if out.returncode != 0:
            raise RuntimeError(
                f"xtensa-rs drives failed: {out.stderr.strip()}")
        return json.loads(out.stdout)
    finally:
        os.unlink(tmp)


def admit(binpath):
    """The admission gate described in the module docstring.
    Returns (ok, reason); caches successes in admitted.json."""
    binpath = Path(binpath)
    key = f"{_md5(binpath)}:{hostsig()}"
    try:
        cache = json.loads(ADMITTED.read_text())
    except Exception:
        cache = {}
    if cache.get(key):
        return True, "cached admission"
    if not SEGMENT.exists():
        return False, f"pinned segment missing: {SEGMENT}"
    if not PINNED.exists():
        return False, f"admission pin missing: {PINNED}"
    pinned = json.loads(PINNED.read_text())
    segment = SEGMENT.read_bytes()
    try:
        record = _run_drives(binpath, segment)
    except Exception as e:
        return False, f"drives run failed: {e}"
    if record != pinned:
        diff = [k for k in set(record) | set(pinned)
                if record.get(k) != pinned.get(k)]
        return False, f"record differs from the TS pin in {diff}"
    flipped = bytes([segment[0] ^ 0xFF]) + segment[1:]
    try:
        probe = _run_drives(binpath, flipped)
    except Exception:
        probe = None  # a crash on the flipped input also differs
    if probe == pinned:
        return False, "fail probe: flipped segment gave the pinned record"
    cache[key] = time.strftime("%Y-%m-%dT%H:%M:%S%z")
    ADMITTED.write_text(json.dumps(cache, indent=1))
    return True, "admitted"


def ensure_binary():
    """The harness's one resolution path. Raises RuntimeError
    on total failure — never a silent substitute."""
    for cand in (NATIVE_BIN, V2_BIN):
        ok, _ = usable(cand)
        if ok:
            ok, reason = admit(cand)
            if ok:
                return cand
            print(f"xtensa_rs_host: {cand}: {reason}",
                  file=sys.stderr)
    with open(LOCK, "w") as lock:
        fcntl.flock(lock, fcntl.LOCK_EX)
        for cand in (NATIVE_BIN, V2_BIN):
            ok, _ = usable(cand)
            if ok:
                ok, _ = admit(cand)
                if ok:
                    return cand
        for variant in ([], ["--v2"]):
            r = subprocess.run(
                [str(HERE / "build.sh"), *variant],
                capture_output=True, text=True)
            if r.returncode != 0:
                print(f"xtensa_rs_host: rebuild {variant} failed:\n"
                      f"{r.stdout}\n{r.stderr}", file=sys.stderr)
                continue
            for cand in (NATIVE_BIN, V2_BIN):
                ok, _ = usable(cand)
                if ok:
                    ok, reason = admit(cand)
                    if ok:
                        return cand
                    print(f"xtensa_rs_host: {cand}: {reason}",
                          file=sys.stderr)
    raise RuntimeError(
        "xtensa-rs: no usable binary (native/v2 unusable and "
        "on-host rebuild failed admission); refusing to run — "
        "the TS core remains available with XTENSA_RS unset")


def main():
    if len(sys.argv) >= 2 and sys.argv[1] == "stamp":
        write_stamp(Path(sys.argv[2]), sys.argv[3])
        return
    if len(sys.argv) >= 2 and sys.argv[1] == "resolve":
        print(ensure_binary())
        return
    print(__doc__)
    sys.exit(2)


if __name__ == "__main__":
    main()
