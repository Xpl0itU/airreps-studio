#!/usr/bin/env python3
"""oa_gate_driver — Task OA relocated full gate.

fw_opt_driver_rs.py with exactly two changes, both in
oa_reloc / ft_formed.CAND_ADDR:

  1. the Rust candidate is LINKED at the record's cave
     address (oa_reloc.make_relocated_compile) instead of
     at its stock entry;
  2. the ae2run pair jobs execute the candidate at the
     cave (ft.CAND_ADDR) while the original executes at
     the entry, as in the deployed entry-thunk image.

Everything else is the standing chain: same configuration
(hm_run's, via fw_opt_driver_rs's import-time setup), same
ha_produce analysis, same gi_formed.adjudicate_sized, same
verdict_of. The exact-hold comparison against the record's
ledger baseline is the caller's (the pilot runner reads
this JSON next to the baseline it parsed from the ledger
proof text).

Usage:
  oa_gate_driver.py <addr> <size> <source-rel-to-decomp> \
      <semantic-build> <entry-symbol> <cave>
Emits exactly one flat JSON object on stdout (the driver's
fields plus cave / cand_blob_bytes).
"""
import importlib.util
import json
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))

import oa_reloc  # noqa: E402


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


def main():
    addr_s, size_s, src_rel, build, symbol, cave_s = sys.argv[1:7]
    cave = int(cave_s, 16)
    RS.RS_ENTRY_SYMBOL = symbol
    compile_relocated = oa_reloc.make_relocated_compile(RS, cave)
    ft.compile_candidate = compile_relocated
    gi_formed.compile_candidate = compile_relocated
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

    # The relocated candidate blob itself (text + rodata at
    # linked offsets), compiled once more through the same
    # patched compile the adjudication used.
    cname, opt = build.split("@")
    cfg = dict(ft.cprobe.COMPILERS[cname])
    cfg["extra"] = list(cfg.get("extra", [])) + \
        ["-include", str(HERE / "ghidra_types.h")] + \
        list(ft.BUILD_EXTRA_FLAGS)
    blob = compile_relocated(cfg, src, opt, symbol, addr, size,
                             f"oagate_{symbol}_{cname}")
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
    }
    print(json.dumps(out))


if __name__ == "__main__":
    main()
