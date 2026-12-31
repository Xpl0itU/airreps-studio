#!/usr/bin/env python3
"""ae2run_formed — Rust-backed twin of ft_formed.run_case
(Task GM iteration 2).

Same (status, detail) contract; both runs execute in the
ae2run daemon (kind="pair" jobs) under the sparse wire
contract: the formed scratch image goes in (64 KB, bounded)
and only the status + detail string come back — no memory
snapshots cross the wire. ft_formed's module globals
FRAME_RELATIVIZE / ENTRY_APSR become explicit kwargs with
the same defaults (False / None).

Opt-in only; the Python path stays intact. Shares GL's
daemon process.
"""
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CWORK = DECOMP / "cwork"
sys.path.insert(0, str(CWORK / "tools"))
sys.path.insert(0, str(HERE))

import itstate_fix  # noqa: E402
from ae2run_client import run_job, _spec_json  # noqa: E402


def run_case_rs(orig, cand, addr, regs, image, pokes, case,
                cap=40000, call_model=None, entry_apsr=None,
                frame_relativize=False, call_model_cand=None,
                callees=None, entry_regs_addr=None,
                cand_sp_shift=0, lo=None, cand_addr=None):
    """run_case twin: -> (status, detail). call_model_cand
    (Task GW): the candidate-side call model (per-callsite
    specs translated to the candidate's own callsites);
    None = the shared call_model for both sides. callees /
    entry_regs_addr (Task HE): the out-of-span callee
    declaration and the entry-register page, forwarded to
    the pair job (which honours both since HE).
    cand_sp_shift (Task HM item 2): candidate frame-base
    alignment, forwarded to the pair job (which honours
    it since HM); 0 = unshifted, as before. lo (Task HW):
    the original's extent floor, forwarded to the pair
    job (which honours it for the original side since
    HW); None = entry-anchored span, as before."""
    job = {
        "kind": "pair", "id": 1,
        "orig": bytes(orig).hex(), "cand": bytes(cand).hex(),
        "addr": addr, "regs": [int(r) for r in regs],
        "scratch": bytes(image).hex(), "case": int(case),
        "cap": cap, "frame_relativize": bool(frame_relativize),
        "it_arms_orig": sorted(itstate_fix.it_arm_addresses(orig, addr)),
        "it_arms_cand": sorted(itstate_fix.it_arm_addresses(
            cand, addr if cand_addr is None else cand_addr)),
    }
    if cand_addr is not None:
        # Task OA: candidate relocation — the candidate blob
        # executes at its link VMA (cand_addr), the original
        # at addr. Absent = in-place, as before.
        job["cand_addr"] = int(cand_addr)
    if cand_sp_shift:
        job["cand_sp_shift"] = int(cand_sp_shift)
    if lo is not None:
        job["lo"] = int(lo)
    if pokes:
        job["pokes"] = {f"0x{a:08x}": bytes(d).hex()
                        for a, d in pokes.items()}
    if entry_apsr is not None:
        job["entry_apsr"] = int(entry_apsr)
    if callees:
        job["callees"] = [int(t) for t in callees]
    if entry_regs_addr is not None:
        job["entry_regs_addr"] = int(entry_regs_addr)
    if call_model:
        job["call_model"] = {
            (k if isinstance(k, str) else f"0x{k:08x}"):
                [_spec_json(s) for s in v]
            for k, v in call_model.items()}
    if call_model_cand:
        job["call_model_cand"] = {
            (k if isinstance(k, str) else f"0x{k:08x}"):
                [_spec_json(s) for s in v]
            for k, v in call_model_cand.items()}
    r = run_job(job)
    if "error" in r:
        # The daemon surfaces Python's unguarded-write
        # UcError (oversize scratch) as a job error; the
        # Python run_case raises it the same way.
        raise RuntimeError(r["error"])
    return r["status"], r["detail"]


def run_cases_rs(orig, cand, addr, case_list, cap=40000,
                 call_model=None, entry_apsr=None,
                 frame_relativize=False, call_model_cand=None,
                 callees=None, entry_regs_addr=None, lo=None,
                 cand_addr=None):
    """Batched run_case twin (Task HF): case_list is a list
    of (regs, image, pokes, case) tuples sharing orig/cand/
    addr and the call options. One "pair_batch" daemon job;
    returns [(status, detail)] in list order — each exactly
    run_case_rs's result for that case, except that a
    per-case job error (oversize scratch) comes back as
    ("error", message) instead of raising, so a list caller
    can apply run_case's own error conversion per case.
    callees / entry_regs_addr (Task HE, forwarded by Task
    HH): the shared options run_case_rs already carries —
    the batch job's pair_opts honours both, so a batched
    case sees the same declaration as a serial one.
    lo (Task HW): the original's extent floor, forwarded
    exactly as in run_case_rs; None = entry-anchored."""
    job = {
        "kind": "pair_batch", "id": 1,
        "orig": bytes(orig).hex(), "cand": bytes(cand).hex(),
        "addr": addr, "cap": cap,
        "frame_relativize": bool(frame_relativize),
        "it_arms_orig": sorted(itstate_fix.it_arm_addresses(orig, addr)),
        "it_arms_cand": sorted(itstate_fix.it_arm_addresses(
            cand, addr if cand_addr is None else cand_addr)),
        "cases": [],
    }
    if cand_addr is not None:
        job["cand_addr"] = int(cand_addr)
    for regs, image, pokes, case in case_list:
        entry = {"regs": [int(r) for r in regs],
                 "scratch": bytes(image).hex(), "case": int(case)}
        if pokes:
            entry["pokes"] = {f"0x{a:08x}": bytes(d).hex()
                              for a, d in pokes.items()}
        job["cases"].append(entry)
    if entry_apsr is not None:
        job["entry_apsr"] = int(entry_apsr)
    if callees:
        job["callees"] = [int(t) for t in callees]
    if entry_regs_addr is not None:
        job["entry_regs_addr"] = int(entry_regs_addr)
    if lo is not None:
        job["lo"] = int(lo)
    if call_model:
        job["call_model"] = {
            (k if isinstance(k, str) else f"0x{k:08x}"):
                [_spec_json(s) for s in v]
            for k, v in call_model.items()}
    if call_model_cand:
        job["call_model_cand"] = {
            (k if isinstance(k, str) else f"0x{k:08x}"):
                [_spec_json(s) for s in v]
            for k, v in call_model_cand.items()}
    r = run_job(job)
    if "error" in r:
        raise RuntimeError(r["error"])
    out = []
    for res in r["results"]:
        if "error" in res:
            out.append(("error", res["error"]))
        else:
            out.append((res["status"], res["detail"]))
    return out
