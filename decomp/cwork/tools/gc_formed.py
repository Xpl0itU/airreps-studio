#!/usr/bin/env python3
"""gc_formed — Task GC: ft_formed.adjudicate with the size
passed in, for unit heads that are NOT census rows (the
Ghidra-headed merged units of population A).
ft_formed.adjudicate reads the size from ledger.json, which
has no row for a Ghidra entry. This module is a mechanical
extraction of that one function with the ledger read
replaced by a parameter; every helper (derive, build_case,
run_case, the joint solver, compile_candidate) is imported
from ft_formed itself, and the module flags (FW build
fixes, FRAME_RELATIVIZE, ENTRY_APSR, JOINT_STEERING) are
read from the ft_formed module at call time, so the GC
runner configures them exactly as the FT/FW/FY/FZ runners
did. A smoke check in gc_formed_run.py requires identical
outcomes to ft_formed.adjudicate on a census record before
any GC formed verdict is trusted.
"""
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))

import ft_formed as ft  # noqa: E402
from ft_formed import (  # noqa: E402,F401
    BUILD_EXTRA_FLAGS, DECOMP, FLASH, JOINT_BUDGET,
    JOINT_MAX_DEPTH, JOINT_STEERING, PROFILES, _block_graph,
    _fields, _joint_case, _loc_str, _paths_to, _solve_reqs,
    _solve_site, base_regs, build_case, compile_candidate,
    cprobe, derive, gen_band, run_case, scalar_arg_values, vb)


def adjudicate_sized(addr_s, prior, img, md, size):
    addr = int(addr_s, 16)
    sc = prior.get("size_correction")
    if sc:
        size = sc.get("adjudicated_span") or size
    orig = img[addr - FLASH: addr - FLASH + size]
    src = DECOMP / prior["probe_source"]
    cname, opt = prior["probe_semantic_build"].split("@")
    cfg = dict(cprobe.COMPILERS[cname])
    cfg["extra"] = list(cfg.get("extra", [])) + \
        ["-include", str(HERE / "ghidra_types.h")] + \
        list(ft.BUILD_EXTRA_FLAGS)
    symbol = f"fn_{addr:08x}"
    cand = compile_candidate(cfg, src, opt, symbol, addr, size,
                             f"ft_{symbol}_{cname}")
    struct = derive(addr, size, img)
    fn = None
    span_growth = 0
    for growth in (0, 64, 256, 512, 1024, 2048, 4096):
        try:
            fn = gen_band.Func(addr, size + growth, md)
            span_growth = growth
            break
        except Exception:
            continue
    if fn is None:
        raise RuntimeError("gen_band.Func failed at all span growths")
    # blocks are counted only inside the adjudicated span;
    # span growth exists solely so tbb/tbh table bytes past
    # the span do not abort the Func construction
    fn_blocks = {b: blk for b, blk in fn.blocks.items()
                 if b < addr + size}
    total_blocks = len(fn_blocks)
    regs0 = base_regs(struct)
    fields = _fields(struct)

    cases = []        # {name, regs, image, pokes}
    for name, prof in PROFILES:
        image, pokes = build_case(struct, name, prof, img)
        cases.append({"name": name, "regs": list(regs0),
                      "image": image, "pokes": pokes})
    ptr_fields = [(a, o) for (a, o), v in fields.items()
                  if v["pointer"]]
    if ptr_fields:
        image, pokes = build_case(struct, "count2", PROFILES[2][1],
                                  img, null_fields={ptr_fields[0]})
        cases.append({"name": "null-first-ptr", "regs": list(regs0),
                      "image": image, "pokes": pokes})
    image, pokes = build_case(struct, "count2", PROFILES[2][1], img,
                              str_variant=True)
    cases.append({"name": "string", "regs": list(regs0),
                  "image": image, "pokes": pokes})
    # scalar-arg sweep variants (args with no pointer accesses)
    ptr_args = {a for (a, _) in fields} | \
        {int(k) for k in struct["args"]}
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

    hit = set()
    results = []
    comparable = 0
    fail_detail = None
    nonreturn_detail = None

    def run_all(case_list, cap, tag, start_idx):
        nonlocal comparable, fail_detail, nonreturn_detail
        for i, cs in enumerate(case_list):
            idx = start_idx + i
            st, detail = run_case(orig, cand, addr, cs["regs"],
                                  cs["image"], cs["pokes"], idx,
                                  cap=cap)
            results.append({"case": cs["name"] + tag,
                            "status": st, "detail": detail})
            if st == "pass":
                comparable += 1
                vb._run_cov(orig, addr, cs["regs"], cs["image"],
                            idx, False, hit, )
            elif st == "fail" and fail_detail is None:
                fail_detail = f"case {cs['name']}{tag}: {detail}"
            elif st == "nonreturn" and nonreturn_detail is None:
                nonreturn_detail = \
                    f"case {cs['name']}{tag}: {detail}"

    run_all(cases, 40000, "", 1000)
    if comparable == 0 and fail_detail is None:
        # high-cap retry of the whole set (slow formed walks)
        run_all(cases, 300000, "@300k", 5000)
    if nonreturn_detail is not None and fail_detail is None:
        # candidate nonreturn at base cap: retry those cases
        # at the raised cap before calling it a divergence
        nr = [r for r in results if r["status"] == "nonreturn"]
        still = 0
        for j, r in enumerate(nr):
            cs = cases[j] if j < len(cases) else None
            if cs is None:
                continue
            st, detail = run_case(orig, cand, addr, cs["regs"],
                                  cs["image"], cs["pokes"],
                                  9000 + j, cap=300000)
            if st == "nonreturn":
                still += 1
        if still:
            fail_detail = (f"candidate did not return at cap "
                           f"300000 where the original completed "
                           f"({still} case(s); first: "
                           f"{nonreturn_detail})")

    def covered_now():
        cov = []
        for baddr, blk in sorted(fn_blocks.items()):
            bend = blk[-1].address + blk[-1].size
            if any(baddr <= h < bend for h in hit):
                cov.append(baddr)
        return cov

    covered = covered_now()
    steered = 0
    if comparable and fail_detail is None and \
            len(covered) < total_blocks:
        tries = []
        for (a, off), fv in sorted(fields.items()):
            if fv["pointer"]:
                tries.append(("null", (a, off), None))
            elif fv["scalar"]:
                for v in (0, 1, 3, 5, 8, 16, 32):
                    tries.append(("scalar", (a, off), v))
        for gkey, gv in sorted(struct["globals"].items()):
            if not gv["pointer"] and gv["scalar"]:
                for v in (0, 1, 2, 3, 4, 5, 6, 8, 16):
                    tries.append(("gscalar", int(gkey, 16), v))
        for ti, (kind, key, val) in enumerate(tries):
            if len(covered) >= total_blocks:
                break
            if kind == "null":
                image, pokes = build_case(
                    struct, "count2", PROFILES[2][1], img,
                    null_fields={key})
                cs = {"name": f"steer-null{key}", "regs": list(regs0),
                      "image": image, "pokes": pokes}
            elif kind == "scalar":
                image, pokes = build_case(
                    struct, "count2", PROFILES[2][1], img,
                    scalar_overrides={key: val})
                cs = {"name": f"steer-scalar{key}={val}",
                      "regs": list(regs0), "image": image,
                      "pokes": pokes}
            else:
                image, pokes = build_case(
                    struct, "count2", PROFILES[2][1], img,
                    scalar_overrides={("g", key): val})
                cs = {"name": f"steer-gscalar{key:#x}={val}",
                      "regs": list(regs0), "image": image,
                      "pokes": pokes}
            st, detail = run_case(orig, cand, addr, cs["regs"],
                                  cs["image"], cs["pokes"],
                                  7000 + ti)
            steered += 1
            results.append({"case": cs["name"], "status": st,
                            "detail": detail})
            if st == "fail":
                fail_detail = f"steering {cs['name']}: {detail}"
                break
            if st == "nonreturn":
                st2, detail2 = run_case(orig, cand, addr, cs["regs"],
                                        cs["image"], cs["pokes"],
                                        7000 + ti, cap=300000)
                if st2 == "nonreturn":
                    fail_detail = (f"steering {cs['name']}: "
                                   f"candidate did not return at "
                                   f"cap 300000")
                    break
                st = st2
            if st == "pass":
                comparable += 1
                vb._run_cov(orig, addr, cs["regs"], cs["image"],
                            7000 + ti, False, hit)
                covered = covered_now()
    joint_tries = 0
    joint_diag = {}
    if ft.JOINT_STEERING and comparable and fail_detail is None and \
            len(covered) < total_blocks:
        sites = []
        derive(addr, size, img, sites=sites)
        graph = _block_graph(fn, fn_blocks)
        pred = {}
        for s, outs in graph.items():
            for (t, e) in outs:
                pred.setdefault(t, []).append((s, e))
        site_by_addr = {s["at"]: s for s in sites}

        def gov_site(block_start, branch_addr):
            cand = [s for s in sites
                    if block_start <= s["at"] < branch_addr]
            return cand[-1] if cand else None

        def edge_req(src, e):
            """-> (direct, reqs, reason) for one graph edge."""
            if e is None:
                return {}, [], None
            if e[0] == "br":
                site = gov_site(src, e[1])
                if site is None:
                    return None, None, "no flag-setting site " \
                        "governs the gate branch"
                return _solve_site(site, e[2], struct, fields,
                                   regs0)
            if e[0] == "cbz":
                site = site_by_addr.get(e[1])
                if site is None:
                    return None, None, "no compare site at " \
                        "the gate branch"
                return _solve_site(
                    dict(site, kind="cmp", rhs=("imm", 0)),
                    1 if e[2] else 2, struct, fields, regs0)
            if e[0] == "tbb":
                site = site_by_addr.get(e[1])
                if site is None or site["kind"] != "tbb":
                    return None, None, "no dispatch-index site"
                return _solve_site(
                    dict(site, kind="cmp", rhs=("imm", e[2])),
                    1, struct, fields, regs0)
            return None, None, f"unknown edge {e[0]}"

        seen_specs = set()
        attempted = {}
        while len(covered) < total_blocks and \
                joint_tries < ft.JOINT_BUDGET and \
                fail_detail is None:
            progressed = False
            for B in [b for b in sorted(fn_blocks)
                      if b not in covered]:
                if joint_tries >= ft.JOINT_BUDGET or \
                        fail_detail is not None:
                    break
                paths = _paths_to(pred, {addr}, B,
                                  ft.JOINT_MAX_DEPTH, 3)
                if not paths:
                    attempted[B] = ("no path of <= "
                                    f"{ft.JOINT_MAX_DEPTH} edges "
                                    "from the entry block")
                    continue
                for path in paths:
                    direct = {}
                    reqs = []
                    reason = None
                    for (src, e, dst) in path:
                        d2, r2, rsn = edge_req(src, e)
                        if d2 is None:
                            reason = rsn
                            break
                        for k2, v2 in d2.items():
                            if k2 in direct and \
                                    direct[k2] != v2:
                                reason = "path constraints " \
                                    "conflict on one location"
                                break
                            direct[k2] = v2
                        if reason:
                            break
                        reqs.extend(r2)
                    if reason:
                        attempted[B] = reason
                        continue
                    solved, rsn = _solve_reqs(reqs, struct,
                                              fields, regs0)
                    if solved is None:
                        attempted[B] = rsn
                        continue
                    assignments = dict(direct)
                    conflict = False
                    for k2, v2 in solved.items():
                        if k2 in assignments and \
                                assignments[k2] != v2:
                            conflict = True
                            break
                        assignments[k2] = v2
                    if conflict:
                        attempted[B] = "path constraints " \
                            "conflict on one location"
                        continue
                    key = frozenset(assignments.items())
                    if key in seen_specs:
                        attempted.setdefault(
                            B, "joint assignment already drawn")
                        continue
                    seen_specs.add(key)
                    regs_j, image_j, pokes_j, cm_j = \
                        _joint_case(struct, assignments, regs0, img)
                    parts = []
                    for k2, v2 in sorted(
                            assignments.items(),
                            key=lambda kv: str(kv[0])):
                        if k2[0] in ("null", "gn", "pa"):
                            parts.append(_loc_str(k2))
                        else:
                            parts.append(f"{_loc_str(k2)}={v2:#x}")
                    name = f"joint@{B:08x}:" + ",".join(parts)
                    idx_j = 20000 + joint_tries
                    st, detail = run_case(orig, cand, addr, regs_j,
                                          image_j, pokes_j, idx_j,
                                          call_model=cm_j)
                    joint_tries += 1
                    entry = {"case": name, "status": st,
                             "detail": detail, "joint": True,
                             "target": f"0x{B:08x}",
                             "assignments": {
                                 _loc_str(k2): (
                                     "NULL" if k2[0] in
                                     ("null", "gn", "pa")
                                     else f"{v2:#x}")
                                 for k2, v2 in
                                 assignments.items()}}
                    results.append(entry)
                    if st == "fail":
                        fail_detail = (f"joint steering {name}: "
                                       f"{detail}")
                        break
                    if st == "nonreturn":
                        st2, detail2 = run_case(
                            orig, cand, addr, regs_j, image_j,
                            pokes_j, idx_j, cap=300000,
                            call_model=cm_j)
                        if st2 == "nonreturn":
                            fail_detail = (
                                f"joint steering {name}: "
                                f"candidate did not return at "
                                f"cap 300000")
                            break
                        st = st2
                        entry["status"] = st
                    if st == "pass":
                        comparable += 1
                        vb._run_cov(orig, addr, regs_j, image_j,
                                    idx_j, False, hit,
                                    pokes=pokes_j,
                                    call_model=cm_j)
                        covered = covered_now()
                        progressed = True
                        if B not in covered:
                            attempted[B] = "joint case " \
                                "satisfied its derived " \
                                "predicates and passed, but " \
                                "the target block was not " \
                                "entered — a further condition " \
                                "on the path is not modelled"
                        break
                    attempted[B] = "joint assignment drawn " \
                        "but the original does not complete " \
                        "on it (not completable under the " \
                        "full contract)"
            if not progressed:
                break
        for b in sorted(fn_blocks):
            if b not in covered:
                joint_diag[f"0x{b:08x}"] = attempted.get(
                    b, "joint case budget exhausted"
                    if joint_tries >= ft.JOINT_BUDGET else
                    "no joint case drawn")
    uncovered = [f"0x{baddr:08x}" for baddr, blk in
                 sorted(fn_blocks.items()) if baddr not in covered]
    return {"address": addr_s, "size": size,
            "coverage_span_growth": span_growth,
            "structure": struct, "cases": results,
            "comparable": comparable, "fail_detail": fail_detail,
            "blocks_total": total_blocks,
            "blocks_covered": len(covered),
            "blocks_uncovered": uncovered,
            "steering_tries": steered,
            "joint_tries": joint_tries, "joint_diag": joint_diag,
            "symbol": symbol}
