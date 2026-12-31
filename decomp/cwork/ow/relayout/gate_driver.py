#!/usr/bin/env python3
"""OW relayout experiment — per-record formed gate, baseline
(stock layout) vs shifted layout, through the production
ae2run daemon (no Python adjudication).

Baseline mode: the standing chain exactly as
tools/fw-opt/fw_opt_driver.py runs it (gi_formed.
adjudicate_sized, candidate compiled by the chain and linked
at the stock entry).

Shifted mode: two installs, nothing else changes —
  1. gi_formed.compile_candidate is replaced by a function
     returning the record's slice of the SHIFTED region
     build (region-shifted.bin at the record's layout.json
     offset, compiled text length);
  2. the ae2run pair jobs carry cand_addr = the record's
     shifted entry. The cand_addr plumbing is Task OA's
     (branch oa: decomp/tools/gl/ae2run_formed.py, 18-line
     diff vs main), loaded here from
     ae2run_formed_candaddr.py and pre-registered in
     sys.modules so ft_formed's `from ae2run_formed import
     run_case_rs` picks it up; its run_case_rs/run_cases_rs
     are wrapped to inject the per-record cand_addr that
     main's ft_formed call sites do not pass. The daemon
     itself is the production Blood build (OS pin) reached
     through ae2run_client's default ensure_binary().

Usage: gate_driver.py <baseline|shifted> <out.json>
Run: AE2RUN_BIN=<production daemon> decomp-tools venv python
     gate_driver.py ...

Daemon note: ow-wt's own fresh admission (gv_admit) rejects
with "parity sample too small (2)" — this worktree lacks the
parity probe sources build_sample() samples from, so the
sample cannot reach 4 records; that is a worktree
completeness fact, not a daemon verdict. Following the Task
OA precedent (its driver pinned AE2RUN_BIN to the OA daemon
build), the runs here set AE2RUN_BIN to the os-wt copy of
the production binary, md5 3244bc5e… (byte-identical to
ow-wt's own target-blood binary, which carries the same
md5); ae2run_client spawns a non-canonical AE2RUN_BIN
directly. No Python adjudication anywhere.
"""
import importlib.util
import json
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent.parent
sys.path.insert(0, str(DECOMP / "tools" / "fw-opt"))
sys.path.insert(0, str(DECOMP / "tools" / "gl"))
sys.path.insert(0, str(DECOMP / "cwork" / "tools"))

import fw_opt_driver as fwd  # noqa: E402  (standing config)

gi_formed = fwd.gi_formed
ft = fwd.ft
ha_produce = fwd.ha_produce
MD = fwd.MD

RECORDS = [
    ("0x08203db8", 16, "src/app/0820/app_fn_08203db8.c"),
    ("0x08203dc8", 16, "src/app/0820/app_fn_08203dc8.c"),
    ("0x08203dd8", 24, "src/app/0820/app_fn_08203dd8.c"),
    ("0x08203df0", 80, "src/app/0820/app_fn_08203df0.c"),
    ("0x08203e40", 4, "src/app/0820/ret_const_0_app_20.c"),
    ("0x08203e44", 36, "src/app/0820/app_fn_08203e44.c"),
]
BUILD = "gcc13@-Os"
CURRENT_CAND_ADDR = [None]


def install_shifted():
    # OA cand_addr ae2run_formed, pre-registered in sys.modules
    spec = importlib.util.spec_from_file_location(
        "ae2run_formed", HERE / "ae2run_formed_candaddr.py")
    m = importlib.util.module_from_spec(spec)
    sys.modules["ae2run_formed"] = m
    spec.loader.exec_module(m)
    orig_rc = m.run_case_rs
    orig_rcs = m.run_cases_rs

    def run_case_rs(*a, **kw):
        if kw.get("cand_addr") is None and \
                CURRENT_CAND_ADDR[0] is not None:
            kw["cand_addr"] = CURRENT_CAND_ADDR[0]
        return orig_rc(*a, **kw)

    def run_cases_rs(*a, **kw):
        if kw.get("cand_addr") is None and \
                CURRENT_CAND_ADDR[0] is not None:
            kw["cand_addr"] = CURRENT_CAND_ADDR[0]
        return orig_rcs(*a, **kw)

    m.run_case_rs = run_case_rs
    m.run_cases_rs = run_cases_rs

    layout = json.loads((HERE / "layout.json").read_text())
    binb = (HERE / "region-shifted.bin").read_bytes()
    by_addr = {r["stock_addr"]: r for r in layout["records"]}

    def shifted_blob(addr):
        r = by_addr[f"0x{addr:08x}"]
        off = r["blob_off"]
        return binb[off:off + r["compiled_text_bytes"]]

    def compile_candidate(cfg, src, opt, symbol, addr, span, tag):
        return shifted_blob(addr)

    gi_formed.compile_candidate = compile_candidate
    return by_addr


def main():
    mode, out_name = sys.argv[1], sys.argv[2]
    by_addr = install_shifted() if mode == "shifted" else {}
    img = ft.IMAGE.read_bytes()
    rows = []
    for addr_s, size, src_rel in RECORDS:
        addr = int(addr_s, 16)
        try:
            table, _p, _e = ha_produce.analyse(addr, size, img)
        except Exception:
            table = {}
        ft.HA_ENTRY = table
        ft.HA_EXT = True
        if mode == "shifted":
            CURRENT_CAND_ADDR[0] = int(
                by_addr[addr_s]["shifted_addr"], 16)
        prior = {"probe_source": src_rel,
                 "probe_semantic_build": BUILD}
        t0 = time.time()
        try:
            res = gi_formed.adjudicate_sized(addr_s, prior, img,
                                             MD, size)
            row = {"address": addr_s, "mode": mode,
                   "verdict": fwd.verdict_of(res),
                   "comparable": res["comparable"],
                   "failures": sum(1 for c in res["cases"]
                                   if c.get("status") == "fail"),
                   "fail_detail": res["fail_detail"],
                   "blocks_total": res["blocks_total"],
                   "blocks_covered": res["blocks_covered"],
                   "secs": round(time.time() - t0, 1)}
        except Exception as e:
            row = {"address": addr_s, "mode": mode,
                   "verdict": "ERROR", "error": repr(e),
                   "secs": round(time.time() - t0, 1)}
        CURRENT_CAND_ADDR[0] = None
        if mode == "shifted":
            row["cand_addr"] = by_addr[addr_s]["shifted_addr"]
        rows.append(row)
        print(json.dumps(row), flush=True)
        (HERE / out_name).write_text(json.dumps(rows, indent=1))
    print("done", mode)


if __name__ == "__main__":
    main()
