#!/usr/bin/env python3
"""OZ P3-B2S blob gate driver: oa_gate_driver with the candidate
compile replaced by a fixed blob (the record's packaged
build-form bytes, extracted from the B2 segment). The exact
bytes that ship are adjudicated: ft_formed/gi_formed receive
the blob as the candidate and execute it at the cave
(ft.CAND_ADDR), original at the entry, everything else the
standing chain (ha_produce analysis, gi_formed.adjudicate_sized,
verdict_of, exact-hold comparison is the caller's).

Usage: blob_gate_driver.py <addr> <size> <source-rel> \
    <semantic-build> <entry-symbol> <cave> <blob-file>
Emits oa_gate_driver's flat JSON (cand_blob_bytes = blob len).
"""
import importlib.util
import json
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parents[2]
sys.path.insert(0, str(DECOMP / "cwork/tools"))
sys.path.insert(0, str(DECOMP / "tools"))


def _load_rs_driver():
    spec = importlib.util.spec_from_file_location(
        "fw_opt_driver_rs", DECOMP / "tools" / "fw-opt" /
        "fw_opt_driver_rs.py")
    m = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(m)
    return m


RS = _load_rs_driver()
ft = RS.ft
gi_formed = RS.gi_formed
ha_produce = RS.ha_produce
fwr = RS.fwr

BLOB = b""


def blob_compile(cfg, src, opt, symbol, addr, span, tag):
    return BLOB


def main():
    global BLOB
    addr_s, size_s, src_rel, build, symbol, cave_s, blob_f = \
        sys.argv[1:8]
    cave = int(cave_s, 16)
    BLOB = Path(blob_f).read_bytes()
    RS.RS_ENTRY_SYMBOL = symbol
    ft.compile_candidate = blob_compile
    gi_formed.compile_candidate = blob_compile
    ft.CAND_ADDR = cave

    size = int(size_s)
    src = DECOMP / src_rel
    img = ft.IMAGE.read_bytes()
    addr = int(addr_s, 16)
    orig = img[addr - ft.FLASH: addr - ft.FLASH + size]

    try:
        table, _paths, _ex = ha_produce.analyse(addr, size, img)
    except Exception:
        table = {}
    ft.HA_ENTRY = table
    ft.HA_EXT = True

    prior = {"probe_source": src_rel,
             "probe_semantic_build": build}
    t0 = time.time()
    res = gi_formed.adjudicate_sized(addr_s, prior, img, fwr.MD,
                                     size)
    secs_adj = time.time() - t0
    formed_verdict = RS.verdict_of(res)
    failures = sum(1 for c in res["cases"]
                   if c.get("status") == "fail")
    blob = BLOB
    byte_identical = blob == orig
    if byte_identical and formed_verdict == "FAIL":
        verdict = "FAIL"
    elif byte_identical:
        verdict = "C-byte"
    else:
        verdict = formed_verdict
    out = {
        "address": addr_s,
        "cave": cave_s,
        "verdict": verdict,
        "formed_verdict": formed_verdict,
        "byte_identical": byte_identical,
        "comparable": res["comparable"],
        "failures": failures,
        "fail_detail": res["fail_detail"],
        "blocks_total": res["blocks_total"],
        "blocks_covered": res["blocks_covered"],
        "cand_blob_bytes": len(blob),
        "orig_bytes": size,
        "secs": round(time.time() - t0, 1),
        "secs_adjudicate": round(secs_adj, 1),
        "candidate_form": "segment-extracted build-form bytes",
    }
    print(json.dumps(out))


if __name__ == "__main__":
    main()
