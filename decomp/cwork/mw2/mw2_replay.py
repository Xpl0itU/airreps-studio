#!/usr/bin/env python3
"""mw2_replay — Task MW Spike 2: daemon replay of the
fuzz loop's winning seeds.

A seed scores (pre-registered rule, RESULTS-MW
Spike 2) only if it replays GREEN through the daemon
gate: ft_formed.run_case — the chain's per-case runner,
adjudicating in the native ae2run daemon only —
returns "pass" (candidate-vs-stock comparable, no
failure) AND the daemon coverage runner
(verify_band._run_cov, ae2run_cover) confirms the
original enters the seed's target block under the same
case. This script orchestrates and reports; it never
adjudicates in Python.

Chain configuration mirrors hm_run.py (the run that
produced the sample's standing figures): GU/HB build
fixes, FRAME_RELATIVIZE, ENTRY_APSR=0, JOINT_STEERING,
GI_EXT, HA_EXT with the per-record ha_produce table,
HM frame shifts. Candidate compilation mirrors
gi_formed.adjudicate_sized (same cfg, same symbol
derivation incl. the name registry).

Usage: mw2_replay.py [--seeds seed.json ...]
       (default: every seed in mw2/seeds/)
Writes mw2/replay-results.json. Run with the
decomp-tools venv python, TMPDIR on the workspace.
"""
import base64
import json
import re
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
TOOLS = DECOMP / "cwork" / "tools"
sys.path.insert(0, str(TOOLS))
sys.path.insert(0, str(DECOMP / "tools"))

import fw_readjudicate as fwr  # noqa: E402
import gi_formed  # noqa: E402
import ha_produce  # noqa: E402
import ft_formed as ft  # noqa: E402
import verify_band as vb  # noqa: E402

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
ft.HA_EXT = True

_shifts = DECOMP / "cwork" / "hm-frame-shift.json"
if _shifts.exists():
    ft.S_FRAME_SHIFT = {int(a, 16): int(d) for a, d in
                        json.loads(_shifts.read_text()).items()
                        if d}

MD = fwr.MD
FLASH = ft.FLASH


def compile_for(addr, prior, size):
    """gi_formed.adjudicate_sized's candidate compile,
    verbatim derivation."""
    src = DECOMP / prior["probe_source"]
    cname, opt = prior["probe_semantic_build"].split("@")
    cfg = dict(ft.cprobe.COMPILERS[cname])
    cfg["extra"] = list(cfg.get("extra", [])) + \
        ["-include", str(TOOLS / "ghidra_types.h")] + \
        list(ft.BUILD_EXTRA_FLAGS)
    symbol = f"fn_{addr:08x}"
    _m = re.search(r"^uint32_t ((?:fn|func)_[0-9a-f]{8})"
                   r"\(uint32_t \w+", src.read_text(), re.M)
    if _m:
        symbol = _m.group(1)
    else:
        for _m2 in re.finditer(
                r"^(?:uint32_t|void) (\w+)\(uint32_t \w+",
                src.read_text(), re.M):
            if _m2.group(1).endswith(f"_{addr:08x}"):
                symbol = _m2.group(1)
                break
    _nr = None
    try:
        import name_registry as _nr
    except Exception:
        _nr = None
    if _nr is not None:
        _ent = _nr.entry_for(addr)
        if _ent is not None:
            try:
                _defs = _nr.definition_names(src)
            except Exception:
                _defs = set()
            if _ent["symbol"] in _defs:
                symbol = _ent["symbol"]
            elif _ent["clean_name"] in _defs:
                symbol = _ent["clean_name"]
    return ft.compile_candidate(cfg, src, opt, symbol, addr,
                                size, f"ft_{symbol}_{cname}")


def main():
    args = sys.argv[1:]
    if args and args[0] == "--seeds":
        seed_paths = [Path(p) for p in args[1:]]
    else:
        seed_paths = sorted((HERE / "seeds").glob("seed_*.json"))
    hm = json.loads(
        (DECOMP / "cwork" / "adjudication-hm.json").read_text())
    led = json.loads((DECOMP / "ledger.json").read_text())
    img = ft.IMAGE.read_bytes()
    out_path = HERE / "replay-results.json"
    results = {}
    if out_path.exists():
        results = json.loads(out_path.read_text())
    cand_cache = {}
    for sp in seed_paths:
        seed = json.loads(sp.read_text())
        key = f"{seed['record']}:{seed['target_block']}"
        if key in results:
            continue
        t0 = time.process_time()
        addr_s = seed["record"]
        addr = int(addr_s, 16)
        size = led[addr_s]["size"]
        orig = img[addr - FLASH: addr - FLASH + size]
        if addr not in cand_cache:
            table, _paths, _ex = ha_produce.analyse(
                addr, size, img)
            ft.HA_ENTRY = table
            cand_cache[addr] = compile_for(
                addr, hm[addr_s], size)
        cand = cand_cache[addr]
        image = base64.b64decode(seed["image_b64"])
        pokes = {int(a, 16): bytes.fromhex(d)
                 for a, d in seed["pokes"].items()}
        st, detail = ft.run_case(
            orig, cand, addr, seed["regs"], image, pokes,
            seed["case_id"])
        # daemon coverage confirmation on the original
        hit = set()
        done = vb._run_cov(orig, addr, seed["regs"], image,
                           seed["case_id"], False, hit,
                           pokes=pokes,
                           lo=ft.UNIT_LO_RECORDS.get(addr))
        tgt = int(seed["target_block"], 16)
        # block end from the chain block map
        import gen_band
        fn = None
        for growth in (0, 64, 256, 512, 1024, 2048, 4096):
            try:
                fn = gen_band.Func(addr, size + growth, MD)
                break
            except Exception:
                continue
        bend = None
        if fn is not None and tgt in fn.blocks:
            blk = fn.blocks[tgt]
            bend = blk[-1].address + blk[-1].size
        block_hit = bend is not None and any(
            tgt <= h < bend for h in hit)
        scored = bool(st == "pass" and block_hit)
        results[key] = {
            "record": addr_s,
            "target_block": seed["target_block"],
            "seed_file": str(sp),
            "run_case_status": st,
            "run_case_detail": detail,
            "cov_done": bool(done),
            "cov_block_hit": bool(block_hit),
            "scored": scored,
            "cpu_min": round(
                (time.process_time() - t0) / 60, 2),
        }
        out_path.write_text(json.dumps(results, indent=1))
        print(key, st, "block_hit" if block_hit else "no-hit",
              "SCORED" if scored else "not-scored",
              flush=True)
    n = sum(1 for r in results.values() if r["scored"])
    print(f"replayed {len(results)} seeds, {n} scored")


if __name__ == "__main__":
    main()
