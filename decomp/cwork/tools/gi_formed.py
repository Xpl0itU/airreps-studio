#!/usr/bin/env python3
"""gi_formed — Task GI: gc_formed.adjudicate_sized with
the steering-vocabulary tranche-2 loop deltas, all of
which read the ft_formed module flags at call time:

  * E-DEPTH: the joint search runs at the runner's
    JOINT_MAX_DEPTH (12 under GI) with up to 6 paths per
    target and a node-visit budget on the path search
    (_paths_to_gi), so deep targets are attempted rather
    than refused at 6 edges;
  * the joint solver is ft_formed._solve_reqs_gi when
    GI_EXT is on (transform reqs, pointer-value
    locations, representability filtering) and the FZ
    _solve_reqs when it is off;
  * 'A' (global-array) assignments are materialised as
    an absolute poke at the base-case index, and
    same-base pointer-value conflicts fail the draw;
  * E-GOVX: a gate branch whose own block has no
    flag-setting site falls back to the nearest
    predecessor block's last site along the current path;
  * _joint_case runs with gi=True under GI_EXT, so
    pointer overrides, callret return buffers and pokes
    materialise;
  * the recorded stay reason is the one from the path
    that progressed furthest.

Everything else — case formation, the steering sweep,
run_case, the differential — is gc_formed's, unchanged.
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
    _solve_reqs_gi, _solve_site, base_regs, build_case,
    compile_candidate, cprobe, derive, gen_band, run_case,
    scalar_arg_values, vb)


def _paths_to_gi(pred, reached, target, maxdepth, maxpaths,
                 budget=20000):
    """ft_formed._paths_to (iterative deepening, shortest
    paths first) with a node-visit budget shared across
    the deepening rounds: at depth 12 an unbounded DFS
    can explode on wide graphs. The budget only truncates
    the enumeration's tail."""
    found = []
    visits = [0]

    def dfs(node, depth, acc, seen):
        if len(found) >= maxpaths or visits[0] > budget:
            return
        visits[0] += 1
        if acc and node in reached:
            found.append(list(reversed(acc)))
            return
        if depth == 0:
            return
        for (s, e) in pred.get(node, []):
            if s in seen:
                continue
            acc.append((s, e, node))
            seen.add(s)
            dfs(s, depth - 1, acc, seen)
            acc.pop()
            seen.discard(s)

    for d in range(1, maxdepth + 1):
        dfs(target, d, [], {target})
        if found:
            break
    return found


def _gi_post(assignments, regs0):
    """Task GI post-solve materialisation checks:
    'A' (global-array) assignments become absolute pokes
    at the base-case index (the index argument itself
    must not be steered on the same path); two
    pointer-value assignments on one base with different
    values conflict. Mutates assignments; returns a stay
    reason or None."""
    pv = {}
    for k2, v2 in assignments.items():
        if k2[0] == "pv":
            if k2[1] in pv and pv[k2[1]] != v2:
                return "path constraints conflict on one " \
                    "location"
            pv[k2[1]] = v2
    for k2 in [k for k in assignments if k[0] == "A"]:
        _, base, ak, scale, off, w, sgn = k2
        if ("a", ak) in assignments:
            return "global-array index is itself steered " \
                "on the same path"
        pk = ("poke", base + regs0[ak] * scale + off, w)
        v2 = assignments.pop(k2)
        if pk in assignments and assignments[pk] != v2:
            return "path constraints conflict on one location"
        assignments[pk] = v2
    return None


def adjudicate_sized(addr_s, prior, img, md, size, trace=None):
    """trace (Task GI diagnosis, default None): when a
    list is passed, every joint case appends
    {target, path, assignments, status, hits} so a caller
    can walk the intended path against the blocks the
    steered execution actually reached."""
    addr = int(addr_s, 16)
    sc = prior.get("size_correction")
    if sc:
        size = sc.get("adjudicated_span") or size
    ft.CURRENT_FN = (addr, size)
    orig = img[addr - FLASH: addr - FLASH + size]
    src = DECOMP / prior["probe_source"]
    cname, opt = prior["probe_semantic_build"].split("@")
    cfg = dict(cprobe.COMPILERS[cname])
    cfg["extra"] = list(cfg.get("extra", [])) + \
        ["-include", str(HERE / "ghidra_types.h")] + \
        list(ft.BUILD_EXTRA_FLAGS)
    symbol = f"fn_{addr:08x}"
    # Task GU: older generator vintages (the dp/ backend)
    # name the entry func_<addr> instead of fn_<addr>;
    # honour the candidate's own definition name when it
    # differs (the entry definition carries the a0..a3
    # signature; ext_ declarations do not).
    import re as _re
    _m = _re.search(r"^uint32_t ((?:fn|func)_[0-9a-f]{8})"
                    r"\(uint32_t \w+",
                    src.read_text(), _re.M)
    if _m:
        symbol = _m.group(1)
    else:
        # Task IJ5: descriptive-name candidates (the C-byte
        # population) define their entry under the names-registry
        # name, which ends __<addr>. Honour the definition whose
        # name carries this record's address, with the same
        # a0..a3 entry signature (or a void entry). Fires only
        # when the fn_/func_ pattern above did not match, so no
        # existing derivation changes.
        for _m2 in _re.finditer(
                r"^(?:uint32_t|void) (\w+)\(uint32_t \w+",
                src.read_text(), _re.M):
            if _m2.group(1).endswith(f"_{addr:08x}"):
                symbol = _m2.group(1)
                break
    # Task IT: the name registry (cleanup/name-registry.json)
    # is authoritative when it covers this record. The
    # registered symbol wins when the source defines it (the
    # unmigrated tree); the registered clean name wins when
    # the source defines that instead (a migrated source).
    # Anything else keeps the text derivation above — and a
    # symbol the source does not actually define still fails
    # loudly at section extraction, never verdicts.
    _nr = None
    try:
        import name_registry as _nr
    except Exception:
        _nr = None
    if _nr is not None:
        # A present-but-corrupt registry raises here, loudly
        # (name_registry's contract); a missing one returns
        # None and the text derivation stands.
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
    # Task HT: directed entry-register cases (declared
    # per record in ft_formed.DIRECTED_REGS; absent =
    # none added).
    for dname, dregs in ft.DIRECTED_REGS.get(addr, []):
        r = list(regs0)
        r[0:4] = dregs
        image, pokes = build_case(struct, "count2",
                                  PROFILES[2][1], img)
        cases.append({"name": dname, "regs": r,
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
                            idx, False, hit,
                            lo=ft.UNIT_LO_RECORDS.get(addr))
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
                            7000 + ti, False, hit,
                            lo=ft.UNIT_LO_RECORDS.get(addr))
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

        def gov_site_path(src, branch_addr, prefix):
            site = gov_site(src, branch_addr)
            if site is not None or not ft.GI_EXT:
                return site
            # E-GOVX: the branch's own block has no site —
            # fall back to the nearest predecessor block's
            # last site along the current path (flags set
            # in an earlier block, consumed here).
            for p in reversed(prefix):
                blk = fn_blocks.get(p)
                if blk is None:
                    continue
                pend = blk[-1].address + blk[-1].size
                site = gov_site(p, pend)
                if site is not None:
                    return site
            return None

        def edge_req(src, e, prefix=()):
            """-> (direct, reqs, reason) for one graph edge."""
            if e is None:
                return {}, [], None
            if e[0] == "br":
                site = gov_site_path(src, e[1], prefix)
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
        attempted_len = {}

        def note(B, reason, plen):
            # the recorded stay reason is the one from the
            # path that progressed furthest
            if plen >= attempted_len.get(B, -2):
                attempted[B] = reason
                attempted_len[B] = plen

        while len(covered) < total_blocks and \
                joint_tries < ft.JOINT_BUDGET and \
                fail_detail is None:
            progressed = False
            for B in [b for b in sorted(fn_blocks)
                      if b not in covered]:
                if joint_tries >= ft.JOINT_BUDGET or \
                        fail_detail is not None:
                    break
                paths = _paths_to_gi(pred, {addr}, B,
                                     ft.JOINT_MAX_DEPTH, 6)
                if not paths:
                    note(B, "no path of <= "
                         f"{ft.JOINT_MAX_DEPTH} edges "
                         "from the entry block", -1)
                    continue
                for path in paths:
                    direct = {}
                    reqs = []
                    reason = None
                    for ei, (src, e, dst) in enumerate(path):
                        d2, r2, rsn = edge_req(
                            src, e, [p[0] for p in path[:ei]])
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
                        note(B, reason, len(path))
                        continue
                    solver = _solve_reqs_gi if ft.GI_EXT \
                        else _solve_reqs
                    solved, rsn = solver(reqs, struct, fields,
                                         regs0)
                    if solved is None:
                        note(B, rsn, len(path))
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
                        note(B, "path constraints conflict "
                             "on one location", len(path))
                        continue
                    if ft.GI_EXT:
                        bad = _gi_post(assignments, regs0)
                        if bad:
                            note(B, bad, len(path))
                            continue
                    key = frozenset(assignments.items())
                    if key in seen_specs:
                        attempted.setdefault(
                            B, "joint assignment already drawn")
                        continue
                    seen_specs.add(key)
                    # Task GW additive M1 (see ft_formed):
                    # per-target variant first (pre-GW
                    # semantics), per-callsite variant
                    # second when the draw carries
                    # callee-return locations and M1 is on.
                    variants = [_joint_case(
                        struct, assignments, regs0, img,
                        gi=ft.GI_EXT, m1v=False)]
                    if ft.M1 and any(
                            k2[0] in ("r", "R")
                            for k2 in assignments):
                        variants.append(_joint_case(
                            struct, assignments, regs0, img,
                            gi=ft.GI_EXT, m1v=True))
                    if all(v[1] is None for v in variants):
                        note(B, "joint assignment not "
                             "materialisable (callret "
                             "return-buffer space or seed "
                             "conflict)", len(path))
                        continue
                    parts = []
                    for k2, v2 in sorted(
                            assignments.items(),
                            key=lambda kv: str(kv[0])):
                        if k2[0] in ("null", "gn", "pa"):
                            parts.append(_loc_str(k2))
                        else:
                            parts.append(f"{_loc_str(k2)}={v2:#x}")
                    name = f"joint@{B:08x}:" + ",".join(parts)
                    passed_any = False
                    hit_b = False
                    for vi, (regs_j, image_j, pokes_j,
                             cm_j) in enumerate(variants):
                        if image_j is None:
                            continue
                        vname = name if vi == 0 else \
                            name + " [per-callsite]"
                        idx_j = 20000 + joint_tries
                        st, detail = run_case(
                            orig, cand, addr, regs_j, image_j,
                            pokes_j, idx_j, call_model=cm_j)
                        joint_tries += 1
                        entry = {"case": vname, "status": st,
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
                            fail_detail = (
                                f"joint steering {vname}: "
                                f"{detail}")
                            break
                        if st == "nonreturn":
                            st2, detail2 = run_case(
                                orig, cand, addr, regs_j,
                                image_j, pokes_j, idx_j,
                                cap=300000, call_model=cm_j)
                            if st2 == "nonreturn":
                                fail_detail = (
                                    f"joint steering {vname}: "
                                    f"candidate did not return "
                                    f"at cap 300000")
                                break
                            st = st2
                            entry["status"] = st
                        if st == "pass":
                            passed_any = True
                            comparable += 1
                            vb._run_cov(orig, addr, regs_j,
                                        image_j, idx_j, False,
                                        hit, pokes=pokes_j,
                                        call_model=cm_j,
                                        lo=ft.UNIT_LO_RECORDS.get(addr))
                            if trace is not None:
                                trace.append({
                                    "target": f"0x{B:08x}",
                                    "path": [[f"0x{s:08x}",
                                              f"0x{d:08x}"]
                                             for (s, e, d)
                                             in path],
                                    "assignments": {
                                        _loc_str(k2): (
                                            "NULL" if k2[0] in
                                            ("null", "gn", "pa")
                                            else f"{v2:#x}")
                                        for k2, v2 in
                                        assignments.items()},
                                    "status": st,
                                    "hits": sorted(
                                        f"0x{h:08x}"
                                        for h in hit)})
                            covered = covered_now()
                            progressed = True
                            if B in covered:
                                hit_b = True
                                break
                            note(B, "joint case satisfied "
                                 "its derived predicates "
                                 "and passed, but the "
                                 "target block was not "
                                 "entered — a further "
                                 "condition on the path "
                                 "is not modelled",
                                 len(path))
                        else:
                            note(B, "joint assignment drawn "
                                 "but the original does not "
                                 "complete on it (not "
                                 "completable under the full "
                                 "contract)", len(path))
                    if fail_detail is not None or passed_any:
                        break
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
