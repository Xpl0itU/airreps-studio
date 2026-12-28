#!/usr/bin/env python3
"""iu_driver — one-record adjudication with per-case
executed-instruction capture (Task IU).

A wrapper over the two standing fw-opt drivers, chosen by
mode: `c` = fw_opt_driver.py (the C leg, exactly IR's
baseline route), `rs` = fw_opt_driver_rs.py (the Rust
leg). It changes nothing about the adjudication: before
invoking the driver's main() it wraps the daemon client's
run_job (in both ae2run_client and ae2run_formed, which
holds its own imported reference) so that every pair /
pair_batch job is recorded — per case: case number, regs,
scratch digest, status, detail — and, when IU_COUNT=1,
sent with "count": true so the daemon (an AE2RUN_BIN-
pinned counting build of ae2run) also returns per-side
in-span executed-instruction counts, which are recorded
alongside. The chain reads only status/detail from the
replies, so the verdict path is untouched; IU validates
that claim by comparing captured statuses and the driver
aggregates against the production-daemon runs (see
RESULTS-IU).

Env:
  AE2RUN_BIN  daemon binary (the counting build for
              IU_COUNT=1 runs; unset = production resolver)
  IU_COUNT    "1" requests counts from the daemon
  IU_CAPTURE  path for the capture JSON (written at exit)

Usage:
  iu_driver.py c|rs <addr> <size> <source-rel-to-decomp> \
      <semantic-build> <entry-symbol>
Emits the wrapped driver's flat JSON object on stdout.
"""
import atexit
import hashlib
import json
import os
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CWTOOLS = DECOMP / "cwork" / "tools"
sys.path.insert(0, str(CWTOOLS))
sys.path.insert(0, str(DECOMP / "tools"))
sys.path.insert(0, str(DECOMP / "tools" / "gl"))
sys.path.insert(0, str(HERE))

CAPTURE = []
_COUNT = os.environ.get("IU_COUNT") == "1"


def _case_key(case_no, regs, scratch_hex):
    h = hashlib.sha1(scratch_hex.encode()).hexdigest()[:16]
    return f"{case_no}|{','.join(str(r) for r in regs)}|{h}"


def _wrap(run_job):
    def wrapped(job):
        kind = job.get("kind")
        if kind not in ("pair", "pair_batch"):
            return run_job(job)
        send = dict(job, count=True) if _COUNT else job
        r = run_job(send)
        if kind == "pair":
            CAPTURE.append({
                "kind": kind,
                "key": _case_key(job.get("case", 0),
                                 job.get("regs", []),
                                 job.get("scratch", "")),
                "status": r.get("status"),
                "detail": r.get("detail"),
                "o_insns": r.get("o_insns"),
                "c_insns": r.get("c_insns"),
            })
        else:
            results = r.get("results", [])
            for entry, res in zip(job.get("cases", []), results):
                CAPTURE.append({
                    "kind": kind,
                    "key": _case_key(entry.get("case", 0),
                                     entry.get("regs", []),
                                     entry.get("scratch", "")),
                    "status": res.get("status",
                                      "error" if "error" in res
                                      else None),
                    "detail": res.get("detail",
                                      res.get("error")),
                    "o_insns": res.get("o_insns"),
                    "c_insns": res.get("c_insns"),
                })
        return r
    return wrapped


def _install_patch():
    import ae2run_client
    import ae2run_formed
    ae2run_client.run_job = _wrap(ae2run_client.run_job)
    ae2run_formed.run_job = _wrap(ae2run_formed.run_job)


def _dump_capture():
    path = os.environ.get("IU_CAPTURE")
    if path:
        Path(path).write_text(json.dumps(CAPTURE, indent=1) + "\n")


def main():
    mode = sys.argv[1]
    _install_patch()
    atexit.register(_dump_capture)
    sys.argv = [sys.argv[0]] + sys.argv[2:]
    if mode == "c":
        import fw_opt_driver
        fw_opt_driver.main()
    elif mode == "rs":
        import fw_opt_driver_rs
        fw_opt_driver_rs.main()
    else:
        raise SystemExit(f"unknown mode {mode!r} (want c|rs)")


if __name__ == "__main__":
    main()
