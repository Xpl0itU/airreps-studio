#!/usr/bin/env python3
"""nb2_run — Task NB-S2 (Programme NB Stage 2) driver.

Rust-port counterpart of nb1_run.py: adjudicates the Rust
port of 0x081e672c against stock on the exact NB1 route —
the 3 entry states harvested from a genuine-SoC stock
boot (cwork/nb1/harvest-soc3.json) plus the 6
modelled-callee variants (alloc-fail / strcmp-eq, Task
DZ/GW M1 call models) — and, for the Stage 4 snapshot,
also re-runs the NB1 C candidate (the staged
src/app/081e/app_fn_081e672c.c — verified byte-identical
from `#include` on to NB1's fp-band1 sim source of
record) on the same cases with
the daemon's opt-in instruction counting (Task IU shape:
"count": true on pair jobs), so each case yields
stock/C/RS executed-instruction counts alongside the
pass/fail verdicts. Both candidate legs use the SAME
case id per case (the daemon seeds its RAM-window fills
from the case id, so different ids are different
inputs). Adjudication is the daemon's native pair shape
throughout (ft_formed.run_case); this driver only
orchestrates and reports.

Usage:
  nb2_run.py --harvest harvest-soc3.json [--out r.json]
Run with PYTHONPATH=/home/hatch/.local/lib/python3.12/site-packages.
"""
import argparse
import importlib.util
import json
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))
sys.path.insert(0, str(DECOMP / "tools" / "fw-opt"))
sys.path.insert(0, str(DECOMP / "tools" / "gl"))

import fn_diff_test as fdt  # noqa: E402  (sets the standing ft config)
import nb1_run as nb1  # noqa: E402  (trace_cases_nb, blocks_for)

ft = fdt.ft
vb = ft.vb

ADDR = 0x081E672C
SIZE = 290
C_SRC = "src/app/081e/app_fn_081e672c.c"
RS_SRC = "src/rust/fn_081e672c.rs"
RS_SYMBOL = "fn_081e672c"
BUILD = "gcc13@-Os"
CASE0 = 900000

COUNTS = {}


def _install_counting():
    """Wrap the daemon client's run_job (both module
    references, the IU pattern) so pair jobs request
    instruction counts and replies are captured by
    case id."""
    import ae2run_client
    import ae2run_formed

    def wrap(run_job):
        def wrapped(job):
            kind = job.get("kind")
            if kind != "pair":
                return run_job(job)
            r = run_job(dict(job, count=True))
            COUNTS[job.get("case", 0)] = {
                "o_insns": r.get("o_insns"),
                "c_insns": r.get("c_insns"),
            }
            return r
        return wrapped

    ae2run_client.run_job = wrap(ae2run_client.run_job)
    ae2run_formed.run_job = wrap(ae2run_formed.run_job)


def _load_rs_driver():
    spec = importlib.util.spec_from_file_location(
        "fw_opt_driver_rs", DECOMP / "tools" / "fw-opt" /
        "fw_opt_driver_rs.py")
    m = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(m)
    return m


def compile_rs():
    import cprobe
    RS = _load_rs_driver()
    RS.RS_ENTRY_SYMBOL = RS_SYMBOL
    cname, opt = BUILD.split("@")
    cfg = dict(cprobe.COMPILERS[cname])
    cfg["extra"] = list(cfg.get("extra", [])) + \
        ["-include", str(HERE / "ghidra_types.h")] + \
        list(ft.BUILD_EXTRA_FLAGS)
    return RS.rs_compile_candidate(
        cfg, DECOMP / RS_SRC, opt, RS_SYMBOL, ADDR, SIZE,
        f"nb2_r_{ADDR:08x}")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--harvest", required=True)
    ap.add_argument("--out")
    args = ap.parse_args()
    _install_counting()
    harvest = json.loads(Path(args.harvest).read_text())
    img = ft.IMAGE.read_bytes()
    orig = img[ADDR - ft.FLASH: ADDR - ft.FLASH + SIZE]
    rec = {"size": SIZE, "src": C_SRC, "build": BUILD}
    _o, c_cand = nb1.compile_c(ADDR, rec)
    r_cand = compile_rs()
    if c_cand is None or r_cand is None:
        print(f"compile failure: C={c_cand is not None} "
              f"RS={r_cand is not None}")
        return 1
    print(f"cand_len: C={len(c_cand)} RS={len(r_cand)}",
          flush=True)
    cases, why = nb1.trace_cases_nb(ADDR, harvest)
    if why:
        print(f"untestable: {why}")
        return 1
    fn_blocks = nb1.blocks_for(ADDR, SIZE, img)
    hit_c, hit_r = set(), set()
    rows = []
    cid = CASE0 + (ADDR & 0xFFF) * 1000
    empty = bytes(0x10000)

    def run_both(case, cap=None, call_model=None):
        nonlocal cid
        cid += 1
        kw = {}
        if cap is not None:
            kw["cap"] = cap
        if call_model is not None:
            kw["call_model"] = call_model
        COUNTS.pop(cid, None)
        st_c, det_c = ft.run_case(orig, c_cand, ADDR,
                                  case["regs"], empty,
                                  case["pokes"], cid, **kw)
        cnt_c = COUNTS.get(cid, {})
        COUNTS.pop(cid, None)
        st_r, det_r = ft.run_case(orig, r_cand, ADDR,
                                  case["regs"], empty,
                                  case["pokes"], cid, **kw)
        cnt_r = COUNTS.get(cid, {})
        return st_c, det_c, cnt_c, st_r, det_r, cnt_r

    def record(case_name, case, st_c, det_c, cnt_c, st_r,
               det_r, cnt_r, model=None, model_dict=None):
        row = {"case": case_name,
               "c_status": st_c, "c_detail": det_c[:300],
               "r_status": st_r, "r_detail": det_r[:300],
               "o_insns_c": cnt_c.get("o_insns"),
               "c_insns": cnt_c.get("c_insns"),
               "o_insns_r": cnt_r.get("o_insns"),
               "r_insns": cnt_r.get("c_insns"),
               "cycle": case.get("cycle"), "model": model}
        rows.append(row)
        if st_c == "pass":
            vb._run_cov(orig, ADDR, case["regs"], empty, cid,
                        False, hit_c, pokes=case["pokes"],
                        lo=ft.UNIT_LO_RECORDS.get(ADDR),
                        call_model=model_dict)
        if st_r == "pass":
            vb._run_cov(orig, ADDR, case["regs"], empty, cid,
                        False, hit_r, pokes=case["pokes"],
                        lo=ft.UNIT_LO_RECORDS.get(ADDR),
                        call_model=model_dict)
        return row

    t0 = time.time()
    for case in cases:
        st_c, det_c, cnt_c, st_r, det_r, cnt_r = run_both(case)
        if "skip" in (st_c, st_r) or "nonreturn" in (st_c, st_r):
            st_c, det_c, cnt_c, st_r, det_r, cnt_r = run_both(
                case, cap=300000)
            det_c = f"cap40000+300000 retry: {det_c}"
            det_r = f"cap40000+300000 retry: {det_r}"
        record(case["name"], case, st_c, det_c, cnt_c,
               st_r, det_r, cnt_r)
    MODELS = [
        ("alloc-fail", {0x081E6234: [("r", 0)]}),
        ("strcmp-eq", {0x081CB170: [("r", 0)]}),
    ]
    for mname, model in MODELS:
        for ci, case in enumerate(cases):
            st_c, det_c, cnt_c, st_r, det_r, cnt_r = run_both(
                case, cap=300000, call_model=model)
            record(f"c-trace-{ci}-{mname}", case, st_c, det_c,
                   cnt_c, st_r, det_r, cnt_r, model=mname,
                   model_dict=model)

    def covered(hit):
        out = []
        for baddr, blk in sorted(fn_blocks.items()):
            bend = blk[-1].address + blk[-1].size
            if any(baddr <= h < bend for h in hit):
                out.append(f"0x{baddr:08x}")
        return out

    cov_c, cov_r = covered(hit_c), covered(hit_r)
    res = {
        "address": f"0x{ADDR:08x}", "size": SIZE,
        "c_source": C_SRC, "rs_source": RS_SRC,
        "build": BUILD,
        "c_cand_len": len(c_cand), "rs_cand_len": len(r_cand),
        "cases": rows,
        "c": {"comparable": sum(1 for r in rows
                                if r["c_status"] == "pass"),
              "failures": sum(1 for r in rows
                              if r["c_status"] == "fail"),
              "blocks_total": len(fn_blocks),
              "blocks_covered": len(cov_c)},
        "rs": {"comparable": sum(1 for r in rows
                                 if r["r_status"] == "pass"),
               "failures": sum(1 for r in rows
                               if r["r_status"] == "fail"),
               "blocks_total": len(fn_blocks),
               "blocks_covered": len(cov_r)},
        "secs": round(time.time() - t0, 1),
    }
    for r in rows:
        print(f"{r['case']} C:{r['c_status']} RS:{r['r_status']} "
              f"o={r['o_insns_c']}/{r['o_insns_r']} "
              f"c={r['c_insns']} rs={r['r_insns']}", flush=True)
    print(f"0x{ADDR:08x} trace: C comparable="
          f"{res['c']['comparable']} fail={res['c']['failures']} "
          f"blocks={res['c']['blocks_covered']}/"
          f"{res['c']['blocks_total']} | RS comparable="
          f"{res['rs']['comparable']} fail={res['rs']['failures']} "
          f"blocks={res['rs']['blocks_covered']}/"
          f"{res['rs']['blocks_total']} ({res['secs']}s)",
          flush=True)
    if args.out:
        Path(args.out).write_text(json.dumps(
            {"tool": "nb2_run", "results": [res]}, indent=1))
    bad = res["rs"]["failures"] or \
        res["rs"]["comparable"] != len(rows)
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
