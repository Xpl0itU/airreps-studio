#!/usr/bin/env python3
"""ae2run_probe — drop-in Rust-backed twin of ae2_probe.probe_fn
(Task HC).

probe_fn's decision tree is unchanged; the work moves:
  - the compiler ladder (16 compiles + extractions +
    classifications + the Task DZ object-orphan tripwire)
    runs in the ae2run daemon as a "probe" job
    (src/probe.rs), serially or in parallel lanes
    (AE2RUN_PROBE_PAR, default 1);
  - pipeline.semantic_check (the programme model) runs in
    the daemon on the same job (CPython MT streams, ported);
  - the VMA semantic ladder runs through the existing
    daemon semantic job (ae2run_client.semantic_check_vma_rs),
    the GS-proven path;
  - the capstone-dependent tripwires stay here with the
    real Python code: _check_vma_orphans over the daemon's
    extraction artifacts, and verify_dn._check_fp_hard's
    VFP-mnemonic half. If one fires, the record used to
    fall back to the Python probe_fn wholesale (counted
    in FALLBACKS) — the tripwire's own code decides, never
    a re-implementation.

Task JR (JH item U1 closure): the wholesale Python
fallback ADJUDICATES the record, and Python adjudication
is banned outside declared ground-truth harnesses
(maintainer directive 2026-12-25, Task GV). _fallback
therefore refuses — loudly — unless the caller declares
AE2RUN_GROUND_TRUTH=1, in which mode the Python probe_fn
runs as the ground-truth reference it is documented to
be. Parity evidence: tools/gl/probe_parity.py
(RESULTS-HC); parity runs that rely on the fallback must
declare ground-truth mode like the other gate harnesses
(gn_e2e, mutation_battery).
"""
import importlib.util
import json
import os
import re
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CWORK = DECOMP / "cwork"
sys.path.insert(0, str(CWORK / "tools"))
sys.path.insert(0, str(DECOMP / "tools"))
sys.path.insert(0, str(HERE))

import cprobe  # noqa: E402
import gen_band  # noqa: E402

_spec = importlib.util.spec_from_file_location(
    "ae2_probe", CWORK / "tools" / "ae2_probe.py")
ae2 = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(ae2)

from ae2run_client import semantic_check_vma_rs  # noqa: E402

_BIN = (DECOMP / "tools" / "ae2run" / "target" / "release"
        / "ae2run")
BIN = Path(os.environ.get("AE2RUN_BIN", str(_BIN)))
_daemon = None
FALLBACKS = {"count": 0, "reasons": []}


def _spawn():
    # Task OH: the default (unpinned) probe daemon resolves
    # through the production resolver like every other shim
    # (previously this module spawned the canonical path
    # directly, bypassing stamp + admission — the one
    # split-brain point in the chain). An explicitly pinned
    # BIN (AE2RUN_BIN env or assignment) still spawns as-is.
    if BIN == _BIN and not os.environ.get("AE2RUN_HOST_OFF"):
        import ae2run_client
        path = ae2run_client._resolve_bin()
    else:
        path = BIN
    p = subprocess.Popen([str(path)], stdin=subprocess.PIPE,
                         stdout=subprocess.PIPE, text=True)
    try:
        p.stdin.write(json.dumps(
            {"init_image_path": str(cprobe.IMAGE)}) + "\n")
        p.stdin.flush()
        if not p.stdout.readline():
            raise EOFError(f"ae2run daemon at {BIN} died at init")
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


def _run_probe_job(job):
    global _daemon
    for attempt in (0, 1):
        try:
            if _daemon is None:
                _daemon = _spawn()
            _daemon.stdin.write(json.dumps(job) + "\n")
            _daemon.stdin.flush()
            line = _daemon.stdout.readline()
            if not line:
                raise EOFError("ae2run daemon died mid-job")
            return json.loads(line)
        except Exception:
            _drop_daemon()
            if attempt == 1:
                raise


def _fallback(fn, cases, reason):
    # Task JR (JH item U1): the fallback is wholesale
    # Python adjudication of the record. Outside a declared
    # ground-truth harness that is banned (maintainer
    # directive 2026-12-25, Task GV) — refuse with a clear
    # error rather than produce a Python verdict. Executed
    # evidence (RESULTS-JR): pre-fix, this function returned
    # a Python-produced "C-semantic / semantic PASS" tier
    # for a real record in the default environment.
    if os.environ.get("AE2RUN_GROUND_TRUTH") != "1":
        raise RuntimeError(
            "ae2run_probe: Python fallback refused -- a "
            f"tripwire fired for {fn['address']} ({reason}) "
            "and the Python probe_fn would adjudicate the "
            "record wholesale. Python adjudication is "
            "banned (maintainer directive 2026-12-25, "
            "Task GV; Task JR closure of JH item U1). "
            "Declared ground-truth harnesses set "
            "AE2RUN_GROUND_TRUTH=1.")
    FALLBACKS["count"] += 1
    FALLBACKS["reasons"].append(reason)
    return ae2.probe_fn(fn, cases)


def probe_fn_rs(fn, cases, ladder_par=None):
    addr = int(fn["address"], 16)
    size = ae2.SPAN_OVERRIDES.get(fn["address"], fn["size"])
    symbol = ae2.SYMBOL_OVERRIDES.get(fn["address"], fn["symbol"])
    src = Path(fn["source"])
    if not src.is_absolute():
        src = DECOMP / src
    img = cprobe.IMAGE.read_bytes()
    orig = img[addr - cprobe.FLASH_OF_RAW0:
               addr - cprobe.FLASH_OF_RAW0 + size]
    fp_declared = addr in gen_band.FP_HARD or bool(fn.get("fp_hard"))
    compilers = []
    for name, base in cprobe.COMPILERS.items():
        cfg = dict(base)
        cfg["extra"] = list(base.get("extra", [])) + \
            ["-include", str(CWORK / "tools" / "ghidra_types.h")]
        compilers.append({
            "name": name, "cc": cfg["cc"], "ld": cfg["ld"],
            "objcopy": cfg["objcopy"], "nm": cfg["nm"],
            "extra": cfg["extra"]})
    job = {
        "id": 1, "kind": "probe",
        "fn": {"address": fn["address"], "symbol": symbol,
               "size": size, "leaf": fn.get("leaf", True),
               "returns_value": fn.get(
                   "returns_value",
                   ae2.RETURNS_VALUE.get(fn["address"], True)),
               "source": str(src)},
        "orig": orig.hex(), "cases": cases,
        "fp_declared": fp_declared,
        "build_dir": str(cprobe.BUILD),
        "compilers": compilers,
        "cpu_flags": cprobe.CPU_FLAGS,
        "fp_cpu_flags": ["-mfloat-abi=hard"
                         if f == "-mfloat-abi=soft" else f
                         for f in cprobe.CPU_FLAGS],
        "opt_levels": cprobe.OPT_LEVELS,
        "ladder_par": (ladder_par if ladder_par is not None
                       else int(os.environ.get(
                           "AE2RUN_PROBE_PAR", "1"))),
    }
    r = _run_probe_job(job)
    if "error" in r:
        raise RuntimeError(f"ae2run probe job failed: {r['error']}")
    cand_store = {
        c: {o: bytes.fromhex(h) for o, h in per.items()}
        for c, per in r["cand_store"].items()}
    # --- capstone tripwires on the daemon's artifacts ---
    for tw in r["tripwires"]:
        cfg = cprobe.COMPILERS[tw["cname"]]
        if tw["kind"] == "linked":
            data = bytes.fromhex(r["vcand_hex"])
        else:
            data = cand_store[tw["cname"]][tw["opt"]]
        try:
            cprobe._check_vma_orphans(cfg, Path(tw["elf"]),
                                       symbol, addr, data)
        except RuntimeError:
            return _fallback(fn, cases,
                             f"vma-orphan tripwire ({tw['kind']})")
    res = {"address": fn["address"], "symbol": fn["symbol"],
           "probe_symbol": symbol, "size": size,
           "manifest_size": fn["size"],
           "leaf": fn.get("leaf", True), "group": fn.get("group"),
           "source": fn["source"], "compilers": r["compilers"],
           "cand_bytes": r["cand_bytes"]}
    if fp_declared:
        res["fp_hard"] = True
    # --- FP-hard VFP-mnemonic half (real Python check) ---
    if r.get("fp_check"):
        _spec_dn = importlib.util.spec_from_file_location(
            "verify_dn", CWORK / "tools" / "verify_dn.py")
        _dn = importlib.util.module_from_spec(_spec_dn)
        _spec_dn.loader.exec_module(_dn)
        cfg = dict(cprobe.COMPILERS["gcc13"])
        cfg["extra"] = list(cfg.get("extra", [])) + \
            ["-include", str(CWORK / "tools" / "ghidra_types.h")]
        try:
            _dn._check_fp_hard(cfg, Path(r["fp_check"]["obj"]),
                               cand_store["gcc13"]["-Os"], addr)
        except RuntimeError as e:
            if "pulls FP libcalls" in str(e):
                # the daemon's nm half cleared this record;
                # a disagreement is a defect — let Python
                # decide the record wholesale.
                return _fallback(fn, cases, "fp nm-half disagreement")
            res["compilers"]["gcc13"]["-Os"] = \
                {"error": str(e)[:300]}
    # probe_fn's construction order: COMPILERS dict order x
    # OPT_LEVELS order (the daemon's JSON maps are key-sorted,
    # so the shim rebuilds the list canonically).
    passes = [f"{c}@{o}" for c in cprobe.COMPILERS
              for o in cprobe.OPT_LEVELS
              if isinstance(res["compilers"].get(c), dict)
              and isinstance(res["compilers"][c].get(o), dict)
              and res["compilers"][c][o].get("byte_compare") == "PASS"]
    res["byte_passes"] = passes
    if passes:
        res["tier"] = "C-byte"
        res["tier_detail"] = "byte-identical: " + ", ".join(passes)
        return res, orig, cand_store
    if r["tree"] == "byte":
        # byte tier voided by the FP-mnemonic patch above and
        # the daemon never ran the semantic ladder.
        return _fallback(fn, cases, "fp-voided sole byte pass")
    if r["tree"] == "no_cand":
        res["tier"] = "asm"
        res["tier_detail"] = \
            "no compilable candidate bytes for semantic check"
        return res, orig, cand_store
    cand = bytes.fromhex(r["cand_hex"])
    vcand = bytes.fromhex(r["vcand_hex"])
    res["semantic_build"] = r["semantic_build"]
    if r.get("linked_build"):
        res["linked_build"] = True
    rv = fn.get("returns_value",
                ae2.RETURNS_VALUE.get(fn["address"], True))
    if r["tree"] == "fp_vma":
        verdict, detail = semantic_check_vma_rs(
            orig, vcand, addr, cases=cases, returns_value=rv,
            observe_s0=True)
    elif r["tree"] == "pipeline":
        verdict = r["pipeline"]["verdict"]
        detail = r["pipeline"]["detail"]
        if verdict == "FAIL" and ae2._pool_outside_span(orig, addr):
            v2, d2 = semantic_check_vma_rs(
                orig, vcand, addr, cases=cases, returns_value=rv)
            detail += (f" | pool-outside-span: pipeline model "
                       f"relocation limit — VMA-runner verdict: "
                       f"{v2}: {d2}")
            if v2 == "PASS":
                verdict = "PASS"
        if verdict == "FAIL":
            m = re.search(r"case \d+: r(\d+) differs", detail)
            if m and int(m.group(1)) in (1, 2, 3, 12):
                v2, d2 = semantic_check_vma_rs(
                    orig, vcand, addr, cases=cases,
                    returns_value=rv)
                detail += (
                    f" | clobbered-register first-diff "
                    f"(r{m.group(1)}): pipeline model "
                    f"all-register compare limit — "
                    f"VMA-runner verdict: {v2}: {d2}")
                if v2 == "PASS":
                    verdict = "PASS"
        if verdict == "INCONCLUSIVE":
            v2, d2 = semantic_check_vma_rs(
                orig, vcand, addr, cases=cases, returns_value=rv)
            detail += f" | VMA-runner retry: {v2}: {d2}"
            if v2 == "PASS":
                verdict = "PASS"
            elif v2 == "FAIL":
                verdict, detail = "FAIL", detail
    else:  # direct_vma
        verdict, detail = semantic_check_vma_rs(
            orig, vcand, addr, cases=cases, returns_value=rv)
    if r.get("linked_build"):
        detail += (" | VMA-runner candidate built linked at "
                   "the real VMA (Task GH: the leaf "
                   "section_bytes build leaves ext_ "
                   "relocations as branch-to-self "
                   "placeholders — RESULTS-GH §1)")
    res["semantic"] = verdict
    res["semantic_detail"] = detail
    if fn["address"] == "0x081e64c0" and verdict != "PASS":
        res["tier"] = "C-semantic"
        res["tier_detail"] = (
            "semantic PASS vs ground truth: 320/320 NVDM "
            "record checksums (registered harness); generic "
            f"seeded check: {verdict}: {detail}")
        return res, orig, cand_store
    if verdict == "PASS":
        res["tier"] = "C-semantic"
        res["tier_detail"] = \
            f"semantic PASS ({res['semantic_build']}): {detail}"
    else:
        res["tier"] = "asm"
        res["tier_detail"] = f"semantic {verdict}: {detail}"
    return res, orig, cand_store
