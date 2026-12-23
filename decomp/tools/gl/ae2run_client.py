#!/usr/bin/env python3
"""ae2run_client — drop-in Rust-backed twin of
ae2_probe.semantic_check_vma (Task GL).

Same signature and verdict/detail strings; the work runs in
the native ae2run daemon (decomp/tools/ae2run), which ports
_run_vma + the compare rules behaviour-identically (A/B parity
evidence: decomp/tools/gl/parity-results.json, RESULTS-GL.md).

Opt-in only: callers choose this explicitly (the parent wires
it behind a flag, default OFF); the Python path stays intact.
The daemon is spawned lazily per process and reused.
"""
import json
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

BIN = DECOMP / "tools" / "ae2run" / "target" / "release" / "ae2run"
_daemon = None


def _get_daemon():
    global _daemon
    if _daemon is None:
        p = subprocess.Popen([str(BIN)], stdin=subprocess.PIPE,
                             stdout=subprocess.PIPE, text=True)
        p.stdin.write(json.dumps(
            {"init_image_path": str(cprobe.IMAGE)}) + "\n")
        p.stdin.flush()
        p.stdout.readline()
        _daemon = p
    return _daemon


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
    p = _get_daemon()
    p.stdin.write(json.dumps(job) + "\n")
    p.stdin.flush()
    r = json.loads(p.stdout.readline())
    return r["verdict"], r["detail"]
