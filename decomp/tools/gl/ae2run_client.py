#!/usr/bin/env python3
"""ae2run_client — drop-in Rust-backed twin of
ae2_probe.semantic_check_vma (Task GL).

Same signature and verdict/detail strings; the work runs in
the native ae2run daemon (decomp/tools/ae2run), which ports
_run_vma + the compare rules behaviour-identically (A/B parity
evidence: decomp/tools/gl/parity-results.json, RESULTS-GL.md).

Task OH (2026-12-31): the canonical chain binary is the
Blood port (tools/ae2run/target-blood/release/ae2run);
ae2run_host.ensure_binary() serves it by default and the
Rust daemon only under the deliberate AE2RUN_DAEMON=rust
switch. _CANONICAL_BIN below is that Blood path — the
managed-vs-pinned test compares against it, so it must
match ae2run_host.BLOOD_BIN.

Task PQ (2027-01-01): production reverts to the Rust
daemon; the canonical chain binary is the tail-exec
x86-64-v2 Rust build (tools/ae2run/target-v2/release/
ae2run), which ae2run_host.ensure_binary() serves by
default. _CANONICAL_BIN below is that Rust v2 path — the
managed-vs-pinned test compares against it, so it must
match ae2run_host.V2_BIN.
"""
import json
import os
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CWORK = DECOMP / "cwork"
sys.path.insert(0, str(CWORK / "tools"))

import cprobe  # noqa: E402
import gen_band  # noqa: E402
import itstate_fix  # noqa: E402

_CANONICAL_BIN = (DECOMP / "tools" / "ae2run" / "target-v2"
                  / "release" / "ae2run")
BIN = Path(os.environ.get("AE2RUN_BIN", str(_CANONICAL_BIN)))
_daemon = None
_daemon_path = None  # binary the live daemon was spawned from


def _resolve_bin():
    if BIN != _CANONICAL_BIN or os.environ.get("AE2RUN_HOST_OFF"):
        return BIN
    import ae2run_host
    return ae2run_host.ensure_binary()


def _spawn():
    global _daemon_path
    path = _resolve_bin()
    _daemon_path = path
    p = subprocess.Popen([str(path)], stdin=subprocess.PIPE,
                         stdout=subprocess.PIPE, text=True)
    try:
        p.stdin.write(json.dumps(
            {"init_image_path": str(cprobe.IMAGE)}) + "\n")
        p.stdin.flush()
        if not p.stdout.readline():
            raise EOFError(f"ae2run daemon at {path} died at init")
    except Exception:
        p.kill()
        raise
    return p


def _drop_daemon():
    global _daemon
    if _daemon is not None:
        try:
            _daemon.kill()
        except Exception:
            pass
        _daemon = None


def _get_daemon():
    global _daemon
    if _daemon is None:
        try:
            _daemon = _spawn()
        except Exception:
            # A spawn failure on the managed path can mean
            # the host moved under a previously resolved
            # binary: re-resolve once (ae2run_host re-checks
            # signatures and self-heals), then give up loud.
            if BIN != _CANONICAL_BIN or \
                    os.environ.get("AE2RUN_HOST_OFF"):
                raise
            _daemon = _spawn()
    return _daemon


def run_job(job):
    """Send one job, return the parsed reply. On daemon
    death the daemon is respawned through the resolver and
    the job retried exactly once; a second failure raises
    RuntimeError naming the daemon."""
    err = None
    for _ in range(2):
        p = _get_daemon()
        try:
            p.stdin.write(json.dumps(job) + "\n")
            p.stdin.flush()
            line = p.stdout.readline()
            if not line:
                raise EOFError("ae2run daemon closed the job channel")
            return json.loads(line)
        except Exception as e:
            err = e
            _drop_daemon()
    raise RuntimeError(
        f"ae2run daemon died mid-job and recovery failed: {err!r}. "
        "No verdict was taken from the killed run; Python "
        "adjudication is banned (Task GV).")


def _spec_json(spec):
    if isinstance(spec, dict):
        return {
            "ret": spec.get("ret", 0),
            "writes": [[r, o, bytes(d).hex()]
                       for r, o, d in spec.get("writes", [])],
            "abs_writes": [[a, bytes(d).hex()]
                           for a, d in spec.get("abs_writes", [])],
        }
    return spec


def semantic_check_vma_rs(orig, cand, addr, cases=32,
                          returns_value=True, cap=40000, lo=None,
                          relativize_frame=False, call_model=None,
                          env_advance=None, callees=None,
                          saved_push=None, std_pokes=None,
                          cand_sp_shift=0, observe_s0=False):
    job = {
        "id": 1, "orig": bytes(orig).hex(), "cand": bytes(cand).hex(),
        "addr": addr, "cases": cases, "returns_value": returns_value,
        "cap": cap, "lo": lo, "relativize_frame": relativize_frame,
        "cand_sp_shift": cand_sp_shift, "observe_s0": observe_s0,
        "it_arms_orig": sorted(itstate_fix.it_arm_addresses(orig, addr)),
        "it_arms_cand": sorted(itstate_fix.it_arm_addresses(cand, addr)),
    }
    if callees:
        job["callees"] = list(callees)
    if saved_push:
        job["saved_push"] = list(saved_push)
    if env_advance is not None:
        job["env_advance"] = list(env_advance)
    if std_pokes:
        job["std_pokes"] = {f"0x{a:08x}": bytes(d).hex()
                            for a, d in std_pokes.items()}
    if call_model:
        job["call_model"] = {
            (k if isinstance(k, str) else f"0x{k:08x}"):
                [_spec_json(s) for s in v]
            for k, v in call_model.items()}
    if addr in gen_band.ENTRY_REGS:
        job["entry_regs_addr"] = gen_band.ENTRY_REGS_ADDR
    r = run_job(job)
    return r["verdict"], r["detail"]
