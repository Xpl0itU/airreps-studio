#!/usr/bin/env python3
"""fw_opt_driver — one-record adjudication for fw-opt (Task IB).

Configures the formed chain exactly as hm_run.py does (the
standing GU/HB + HM configuration: HA_EXT on, per-record
ha_produce analysis, HM frame-shift calibration loaded when
present) and adjudicates ONE record through
gi_formed.adjudicate_sized. All execution runs on the ae2run
daemon through the chain's default wiring — the GV guard in
the chain refuses Python adjudication, so a daemon/admission
failure surfaces here as an exception and a nonzero exit,
never as a substitute verdict.

Also compiles the candidate standalone (the chain's own
section-form build, ft_formed.compile_candidate with
VMA_LINK off) to measure its emitted .text bytes and test
byte identity against the original span (the C-byte tier).
Byte identity is only claimed when the compiled object has
no undefined symbols (otherwise the section carries
relocation placeholders and the comparison is meaningless).

Usage:
  fw_opt_driver.py <addr> <size> <source-rel-to-decomp> \
      <semantic-build> <entry-symbol>
Emits exactly one flat JSON object on stdout.
"""
import json
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CWTOOLS = DECOMP / "cwork" / "tools"
sys.path.insert(0, str(CWTOOLS))
sys.path.insert(0, str(DECOMP / "tools"))

import fw_readjudicate as fwr  # noqa: E402
import gi_formed  # noqa: E402
import ha_produce  # noqa: E402

ft = gi_formed.ft

# hm_run standing configuration (RESULTS-HM/HW/HX/HY runs).
ft.BUILD_EXTRA_FLAGS = [
    "-fno-isolate-erroneous-paths-dereference",
    "-fno-delete-null-pointer-checks"]
ft.PREFIX_MOD4_2 = True
ft.VMA_LINK = True
ft.FRAME_RELATIVIZE = True
ft.ENTRY_APSR = 0
ft.JOINT_STEERING = True
ft.JOINT_MAX_DEPTH = 12
ft.JOINT_BUDGET = 48
ft.GI_EXT = True
ft.M1 = False

_shifts = DECOMP / "cwork" / "hm-frame-shift.json"
if _shifts.exists():
    ft.S_FRAME_SHIFT = {
        int(a, 16): int(d) for a, d in
        json.loads(_shifts.read_text()).items() if d}

MD = fwr.MD


def verdict_of(res):
    if res["fail_detail"]:
        return "FAIL"
    if res["comparable"] == 0:
        return "no-comparable"
    if res["blocks_covered"] >= res["blocks_total"]:
        return "C-semantic"
    return "coverage-partial"


def main():
    addr_s, size_s, src_rel, build, symbol = sys.argv[1:6]
    size = int(size_s)
    src = DECOMP / src_rel
    img = ft.IMAGE.read_bytes()
    addr = int(addr_s, 16)
    orig = img[addr - ft.FLASH: addr - ft.FLASH + size]

    # Per-record HA analysis (hm_run: an analysis error leaves
    # an empty table, it does not abort the adjudication).
    try:
        table, _paths, _ex = ha_produce.analyse(addr, size, img)
    except Exception:
        table = {}
    ft.HA_ENTRY = table
    ft.HA_EXT = True

    prior = {"probe_source": src_rel,
             "probe_semantic_build": build}
    t0 = time.time()
    res = gi_formed.adjudicate_sized(addr_s, prior, img, MD,
                                     size)
    secs_adj = time.time() - t0
    formed_verdict = verdict_of(res)
    failures = sum(1 for c in res["cases"]
                   if c.get("status") == "fail")

    # Standalone section-form compile for size + byte tier:
    # the same compile compile_candidate performs in its
    # section branch (its mod4-2 nop prefix is stripped
    # before use there, so the plain section bytes are the
    # candidate bytes of record).
    cname, opt = build.split("@")
    cfg = dict(ft.cprobe.COMPILERS[cname])
    cfg["extra"] = list(cfg.get("extra", [])) + \
        ["-include", str(CWTOOLS / "ghidra_types.h")] + \
        list(ft.BUILD_EXTRA_FLAGS)
    tag = f"fwopt_{symbol}_{cname}"
    obj = ft.cprobe.compile_obj(
        cfg, src, opt, tag,
        flags=ft._fp_hard_flags(src))
    cand = ft.cprobe.section_bytes(cfg, obj, symbol,
                                   f"{tag}_x")
    undef = ft.cprobe.undefined_symbols(cfg, obj)
    byte_identical = (not undef) and cand == orig

    if byte_identical and formed_verdict == "FAIL":
        verdict = "FAIL"  # byte-identical yet the differential
        # failed: a chain anomaly, surfaced, never hidden.
    elif byte_identical:
        verdict = "C-byte"
    else:
        verdict = formed_verdict

    out = {
        "address": addr_s,
        "verdict": verdict,
        "formed_verdict": formed_verdict,
        "byte_identical": byte_identical,
        "comparable": res["comparable"],
        "failures": failures,
        "fail_detail": res["fail_detail"],
        "blocks_total": res["blocks_total"],
        "blocks_covered": res["blocks_covered"],
        "cand_text_bytes": len(cand),
        "orig_bytes": size,
        "secs": round(time.time() - t0, 1),
        "secs_adjudicate": round(secs_adj, 1),
    }
    print(json.dumps(out))


if __name__ == "__main__":
    main()
