#!/usr/bin/env python3
"""GM iteration 2 parity + benchmark: ft_formed.run_case
(Python) vs ae2run_formed.run_case_rs (the daemon `pair`
job) on real formed cases built by the chains' own helpers
— the adjudicate_sized construction (derive + build_case
over PROFILES + null-first-ptr + string + scalar sweeps),
candidates compiled by compile_candidate from the GI/FX
payloads' probe_source/probe_semantic_build.

Every case runs under both flag configurations the chains
use: A) FRAME_RELATIVIZE off, ENTRY_APSR unset (FT/FX
default); B) FRAME_RELATIVIZE on, ENTRY_APSR=0 (FY/GI).
Base set at idx 1000+, cap 40000; when the Python base set
yields no comparable case and no fail, the chains' @300k
retry set (idx 5000+, cap 300000) runs too. (status,
detail) must match exactly, per case.

Usage:
  formed_parity.py            parity over the 44-record sample
  formed_parity.py --bench    6 records x 3 repeats, full base
                              case set, config B, wall medians
"""
import json
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
TOOLS = DECOMP / "cwork" / "tools"
sys.path.insert(0, str(TOOLS))
sys.path.insert(0, str(DECOMP / "tools"))
sys.path.insert(0, str(DECOMP / "tools" / "gl"))

import cprobe  # noqa: E402
import ft_formed as ft  # noqa: E402
from ft_formed import (PROFILES, base_regs, build_case,  # noqa: E402
                       compile_candidate, derive, run_case,
                       scalar_arg_values, _fields)
from ae2run_formed import run_case_rs  # noqa: E402

import os as _os
# Gate harness (Task GV): the Python runners are the
# ground-truth reference for this harness's comparisons,
# so it self-declares ground-truth mode -- the only mode
# in which the chain modules will run Python (adjudication
# on them is banned; see verify_band._rs_enabled).
_os.environ.setdefault("AE2RUN_CHAIN", "0")
_os.environ.setdefault("AE2RUN_GROUND_TRUTH", "1")


CWORK = DECOMP / "cwork"


def load_sample():
    ledger = json.loads((DECOMP / "ledger.json").read_text())
    sizes = {int(a, 16): r["size"] for a, r in ledger.items()}
    corrections = {}
    for f in ("adjudication-gc.json", "adjudication-ge.json"):
        p = CWORK / f
        if p.exists():
            for a, e in json.loads(p.read_text()).items():
                if not isinstance(e, dict):
                    continue
                sc = e.get("size_correction")
                if sc and sc.get("adjudicated_span"):
                    corrections[a] = sc["adjudicated_span"]
                elif e.get("gc_adjudicated_span"):
                    # population-B (out-of-census) unit heads
                    # carry their span on the GC/GE record
                    corrections[a] = e["gc_adjudicated_span"]
    sample = []
    for fname, nprom, nstay in (("adjudication-gi.json", 11, 11),
                                ("adjudication-fx.json", 11, 11)):
        d = json.loads((CWORK / fname).read_text())
        prom, stay = [], []
        for a, e in d.items():
            if not (e.get("probe_source") and e.get("probe_semantic_build")):
                continue
            (prom if e["verdict"].startswith("PROMOTE") else stay).append(a)
        sample += [(a, fname) for a in sorted(prom)[:nprom]]
        sample += [(a, fname) for a in sorted(stay)[:nstay]]
    priors = {}
    for fname in ("adjudication-gi.json", "adjudication-fx.json"):
        priors.update(json.loads((CWORK / fname).read_text()))
    return sample, priors, sizes, corrections


def build_record(addr_s, prior, sizes, corrections, img):
    addr = int(addr_s, 16)
    size = corrections.get(addr_s) or sizes[addr]
    orig = img[addr - cprobe.FLASH_OF_RAW0:
               addr - cprobe.FLASH_OF_RAW0 + size]
    src = DECOMP / prior["probe_source"]
    cname, opt = prior["probe_semantic_build"].split("@")
    cfg = dict(cprobe.COMPILERS[cname])
    cfg["extra"] = list(cfg.get("extra", [])) + \
        ["-include", str(TOOLS / "ghidra_types.h")] + \
        list(ft.BUILD_EXTRA_FLAGS)
    symbol = f"fn_{addr:08x}"
    cand = compile_candidate(cfg, src, opt, symbol, addr, size,
                             f"ft_{symbol}_{cname}")
    struct = derive(addr, size, img)
    regs0 = base_regs(struct)
    fields = _fields(struct)
    cases = []
    for name, prof in PROFILES:
        image, pokes = build_case(struct, name, prof, img)
        cases.append({"name": name, "regs": list(regs0),
                      "image": image, "pokes": pokes})
    ptr_fields = [(a, o) for (a, o), v in fields.items() if v["pointer"]]
    if ptr_fields:
        image, pokes = build_case(struct, "count2", PROFILES[2][1],
                                  img, null_fields={ptr_fields[0]})
        cases.append({"name": "null-first-ptr", "regs": list(regs0),
                      "image": image, "pokes": pokes})
    image, pokes = build_case(struct, "count2", PROFILES[2][1], img,
                              str_variant=True)
    cases.append({"name": "string", "regs": list(regs0),
                  "image": image, "pokes": pokes})
    ptr_args = {a for (a, _) in fields} | {int(k) for k in struct["args"]}
    sweep_vals = scalar_arg_values(struct, img)
    for k in range(4):
        if k in ptr_args:
            continue
        for v in sweep_vals[:24]:
            r = list(regs0)
            r[k] = v
            image, pokes = build_case(struct, "count2",
                                      PROFILES[2][1], img)
            cases.append({"name": f"arg{k}={v:#x}", "regs": r,
                          "image": image, "pokes": pokes})
    return orig, cand, addr, cases


CONFIGS = [("A-default", False, None), ("B-fy-gi", True, 0)]


PROGRESS = HERE / "formed-parity-progress.json"


def _run_record_configs(addr_s, orig, cand, addr, cases):
    """Both flag configurations over the base case set
    (plus the chains' @300k retry set when the base set
    yields no comparable case and no fail). Returns
    (rec_total, rec_mism, rec_status, t_py, t_rs, bad).
    A Python-side exception propagates with the partial
    counters attached as e.partials."""
    rec_total = rec_mism = 0
    rec_status = {}
    t_py = t_rs = 0.0
    bad = []
    try:
        for cname, relativize, apsr in CONFIGS:
            ft.FRAME_RELATIVIZE = relativize
            ft.ENTRY_APSR = apsr
            comparable = 0
            fail_seen = False
            sets = [(cases, 40000, 1000)]
            for case_list, cap, base in sets:
                for i, cs in enumerate(case_list):
                    idx = base + i
                    t0 = time.perf_counter()
                    py = run_case(orig, cand, addr, cs["regs"],
                                  cs["image"], cs["pokes"], idx,
                                  cap=cap)
                    t_py += time.perf_counter() - t0
                    t0 = time.perf_counter()
                    rs = run_case_rs(orig, cand, addr, cs["regs"],
                                     cs["image"], cs["pokes"], idx,
                                     cap=cap, entry_apsr=apsr,
                                     frame_relativize=relativize)
                    t_rs += time.perf_counter() - t0
                    rec_total += 1
                    rec_status[py[0]] = rec_status.get(py[0], 0) + 1
                    if py[0] == "pass":
                        comparable += 1
                    if py[0] == "fail":
                        fail_seen = True
                    if py != rs:
                        rec_mism += 1
                        if len(bad) < 10:
                            bad.append((addr_s, cname, cs["name"],
                                        py, rs))
                if comparable == 0 and not fail_seen and base == 1000:
                    sets.append((cases, 300000, 5000))
    except Exception as e:
        e.partials = (rec_total, rec_mism, rec_status,
                      t_py, t_rs, bad)
        raise
    return rec_total, rec_mism, rec_status, t_py, t_rs, bad


def parity():
    sample, priors, sizes, corrections = load_sample()
    img = cprobe.IMAGE.read_bytes()
    # resumable: per-record results checkpointed to PROGRESS;
    # records already there are skipped on a re-run
    done = {}
    if PROGRESS.exists():
        for e in json.loads(PROGRESS.read_text()):
            done[e["addr"]] = e
    bad = []
    per_record = [done[a] for a, _ in sample if a in done]

    def checkpoint(entry):
        per_record.append(entry)
        done[entry["addr"]] = entry
        PROGRESS.write_text(json.dumps(list(done.values()),
                                       indent=1))

    for addr_s, fname in sample:
        if addr_s in done:
            print(f"{addr_s}: checkpointed, skipped", flush=True)
            continue
        try:
            orig, cand, addr, cases = build_record(
                addr_s, priors[addr_s], sizes, corrections, img)
        except Exception as e:
            # the chains' drivers record a per-record error
            # and move on; a record Python cannot build
            # cannot serve parity either way
            checkpoint({"addr": addr_s, "src": fname, "cases": 0,
                        "mismatches": 0, "comparisons": 0,
                        "by_status": {}, "py_s": 0.0, "rs_s": 0.0,
                        "build_error": f"{type(e).__name__}: {e}"})
            print(f"{addr_s} ({fname}): BUILD ERROR "
                  f"{type(e).__name__}: {e}", flush=True)
            continue
        try:
            (rec_total, rec_mism, rec_status,
             t_py, t_rs, rec_bad) = _run_record_configs(
                addr_s, orig, cand, addr, cases)
        except Exception as e:
            # Python-side failure mid-record (e.g. _run_vma's
            # unguarded scratch write when build_case emits a
            # >64 KB case image): the chains' drivers record
            # such records as errors too. The partial counts
            # stay out of the totals; they are kept on the
            # entry for the report.
            pt, pm, _ps, ptpy, ptrs, _pb = e.partials
            checkpoint({"addr": addr_s, "src": fname,
                        "cases": len(cases), "mismatches": 0,
                        "comparisons": 0, "by_status": {},
                        "py_s": round(ptpy, 2),
                        "rs_s": round(ptrs, 2),
                        "python_error":
                            f"{type(e).__name__}: {e}",
                        "partial_comparisons_exact": pt,
                        "partial_mismatches": pm})
            print(f"{addr_s} ({fname}): PYTHON ERROR "
                  f"{type(e).__name__}: {e} (partial {pt} "
                  f"comparisons, {pm} mismatches, excluded)",
                  flush=True)
            continue
        bad += rec_bad
        checkpoint({"addr": addr_s, "src": fname,
                    "cases": len(cases), "mismatches": rec_mism,
                    "comparisons": rec_total,
                    "by_status": rec_status,
                    "py_s": round(t_py, 2),
                    "rs_s": round(t_rs, 2)})
        print(f"{addr_s} ({fname}): cases={len(cases)} "
              f"mism={rec_mism} py={t_py:.1f}s rs={t_rs:.1f}s",
              flush=True)
    total = sum(e["comparisons"] for e in per_record)
    mism = sum(e["mismatches"] for e in per_record)
    by_status = {}
    for e in per_record:
        for k, v in e["by_status"].items():
            by_status[k] = by_status.get(k, 0) + v
    out = {"records": len(sample), "comparisons": total,
           "mismatches": mism, "by_status": by_status,
           "build_errors": [e["addr"] for e in per_record
                            if e.get("build_error")],
           "python_errors": [e["addr"] for e in per_record
                             if e.get("python_error")],
           "first_mismatches": [str(b) for b in bad],
           "per_record": per_record}
    (HERE / "formed-parity.json").write_text(json.dumps(out,
                                                        indent=1))
    print(json.dumps({k: v for k, v in out.items()
                      if k not in ("per_record",
                                   "first_mismatches")}, indent=1))
    if bad:
        print("FIRST MISMATCHES:")
        for b in bad:
            print(" ", b)


def bench():
    sample, priors, sizes, corrections = load_sample()
    img = cprobe.IMAGE.read_bytes()
    ft.FRAME_RELATIVIZE = True
    ft.ENTRY_APSR = 0
    for addr_s, fname in sample[:6]:
        orig, cand, addr, cases = build_record(
            addr_s, priors[addr_s], sizes, corrections, img)
        tp, tr = [], []
        for _ in range(3):
            t0 = time.perf_counter()
            for i, cs in enumerate(cases):
                run_case(orig, cand, addr, cs["regs"], cs["image"],
                         cs["pokes"], 1000 + i, cap=40000)
            tp.append(time.perf_counter() - t0)
            t0 = time.perf_counter()
            for i, cs in enumerate(cases):
                run_case_rs(orig, cand, addr, cs["regs"], cs["image"],
                            cs["pokes"], 1000 + i, cap=40000,
                            entry_apsr=0, frame_relativize=True)
            tr.append(time.perf_counter() - t0)
        tp.sort()
        tr.sort()
        print(f"{addr_s}: cases={len(cases)} py {tp[1]:.2f}s "
              f"rs {tr[1]:.2f}s {tp[1] / tr[1]:.1f}x", flush=True)


if __name__ == "__main__":
    if "--bench" in sys.argv:
        bench()
    else:
        parity()
