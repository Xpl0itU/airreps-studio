#!/usr/bin/env python3
"""ae2run_cover — Rust-backed twins of verify_band._run_cov
and verify_band.block_coverage (Task GM iteration 1).

Same signatures and results; the runs execute in the ae2run
daemon (kind="cover" jobs), which ports _run_cov's
environment + hit-recording code hook behaviour-identically
(A/B parity evidence: decomp/tools/gm/cover-parity.json,
RESULTS-GM.md §1).

Opt-in only: callers choose these explicitly; the Python
path stays intact. Shares GL's daemon process.
"""
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CWORK = DECOMP / "cwork"
sys.path.insert(0, str(CWORK / "tools"))
sys.path.insert(0, str(HERE))

from ae2run_client import _get_daemon, _spec_json  # noqa: E402


def _job_cases(cases):
    out = []
    for cs in cases:
        e = {"regs": [int(r) for r in cs["regs"]],
             "zero_ram": bool(cs["zero_ram"]),
             "seed": int(cs["seed"])}
        if cs.get("scratch") is not None:
            e["scratch"] = bytes(cs["scratch"]).hex()
        elif cs.get("scratch_seed") is not None:
            e["scratch_seed"] = int(cs["scratch_seed"])
        out.append(e)
    return out


def cover_batch(code, addr, cases, lo=None, pokes=None,
                call_model=None):
    """cases: [{regs, zero_ram, seed, scratch|scratch_seed}]
    -> [(completed, hits_set)] in case order."""
    job = {"kind": "cover", "id": 1, "code": bytes(code).hex(),
           "addr": addr, "cases": _job_cases(cases)}
    if lo is not None:
        job["lo"] = lo
    if pokes:
        job["pokes"] = {f"0x{a:08x}": bytes(d).hex()
                        for a, d in pokes.items()}
    if call_model:
        job["call_model"] = {
            (k if isinstance(k, str) else f"0x{k:08x}"):
                [_spec_json(s) for s in v]
            for k, v in call_model.items()}
    p = _get_daemon()
    p.stdin.write(json.dumps(job) + "\n")
    p.stdin.flush()
    r = json.loads(p.stdout.readline())
    return [(bool(res["completed"]), set(res["hits"]))
            for res in r["results"]]


def run_cov_rs(code, addr, regs_in, scratch_in, case, zero_ram,
               lo=None, pokes=None, call_model=None):
    """_run_cov twin: -> (completed, hits_set)."""
    res = cover_batch(code, addr,
                      [{"regs": regs_in, "zero_ram": zero_ram,
                        "seed": case, "scratch": scratch_in}],
                      lo=lo, pokes=pokes, call_model=call_model)
    return res[0]


def block_coverage_rs(fn, orig):
    """block_coverage twin: -> (covered, uncovered, completed)
    with fn a gen_band.Func. All 128 coverage cases go in one
    daemon job; scratch is seed-derived daemon-side exactly
    as verify_band.block_coverage builds it."""
    import verify_band as vb
    cases = []
    for idx, (regs, zero_ram) in enumerate(vb.coverage_cases(fn.addr)):
        cases.append({"regs": regs, "zero_ram": zero_ram,
                      "seed": idx,
                      "scratch_seed": idx * 7919 + fn.addr})
    hit = set()
    completed = 0
    for done, hits in cover_batch(orig, fn.addr, cases):
        hit.update(hits)
        completed += bool(done)
    covered, uncovered = [], []
    for baddr, blk in sorted(fn.blocks.items()):
        bend = blk[-1].address + blk[-1].size
        (covered if any(baddr <= h < bend for h in hit)
         else uncovered).append(baddr)
    return covered, uncovered, completed
