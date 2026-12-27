#!/usr/bin/env python3
"""Task HL experiment 2 -- the HB trio's deciding evidence:
caller-executed slot values in an in-image caller run.

harvest mode (AE2RUN_CHAIN=0; self-declaring gate harness --
Python is evidence capture only):
  * adjudicate each target's real caller(s) (GU config) with
    a VMA spy; re-run every original call with the unicorn
    factory patched (HE precedent) to harvest regs + stack
    at each BL site to the target;
  * standalone run of callee 0x08252500 over the harvested
    arg1 values (its byte-split store semantics);
  * linked original runs (target + real callee bytes in one
    image slice) at harvested entry states, recording the
    produced slot values at the divergence points; for
    0x0824f230 also the real veneer body 0x08221b84's
    return on the produced word.
evidence mode (daemon chain): re-adjudicate each target
under the HB configuration with ft._joint_case intercepted
so the failing joint draws are replaced by the
harvested/produced values; the intercepted daemon
run_case outcomes are the verdict-grade evidence.
"""
import json
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
MODE = sys.argv[1]
if MODE == "harvest":
    os.environ["AE2RUN_CHAIN"] = "0"
    os.environ["AE2RUN_GROUND_TRUTH"] = "1"

TRIO = {
    0x08223954: dict(size=74, callers=[
        (0x082239a0, 172, "cwork/fp-band1/sim/fn_082239a0__082239a0.c",
         "gcc13@-Os"),
        (0x08223b58, 178, "cwork/fp-band1/sim/fn_08223b58__08223b58.c",
         "gcc13@-Os"),
        (0x08223f6c, 2008, "cwork/fp-band1/sim/fn_08223f6c__08223f6c.c",
         "gcc13@-Os"),
        (0x08224794, 340, "cwork/fp-band1/sim/fn_08224794__08224794.c",
         "gcc13@-Os")]),
    0x0824cec0: dict(size=172, callers=[
        (0x0824c12c, 1928, "cwork/dp/func_0824c12c__0824c12c.c",
         "gcc13@-Os")]),
    0x0824f230: dict(size=112, callers=[
        (0x0824f324, 318, "cwork/fp-band1/sim/fn_0824f324__0824f324.c",
         "gcc13@-Os")]),
}
SITES = {0x082239a0: 0x08223a06, 0x08223b58: 0x08223bba,
         0x08223f6c: 0x082431e, 0x08224794: 0x082483c,
         0x0824c12c: 0x0824c312, 0x0824f324: 0x0824f45c}
GU = dict(probe_depth=1, max_cases=32,
          flags={"STD_CAPS", "ENV_MODEL", "SP_SHIFT", "STD_POKES",
                 "FRAME_POKES", "ENTRY_APSR", "ITSTATE_GUARD",
                 "WINDOW_CALLEES", "GEN_DROP"},
          fp_hard=False, entry_regs=False)


def _factory(state):
    import unicorn
    from unicorn import UC_HOOK_CODE
    from unicorn.arm_const import (UC_ARM_REG_R0, UC_ARM_REG_R1,
                                   UC_ARM_REG_R2, UC_ARM_REG_R3,
                                   UC_ARM_REG_SP)
    real = unicorn.Uc

    def factory(*a, **kw):
        uc = real(*a, **kw)
        orig_add = uc.hook_add

        def hook_add(htype, cb, *ha, **hkw):
            if htype == UC_HOOK_CODE:
                def wrapped(u, address, size_, user, _cb=cb):
                    if state.get("site") == address:
                        sp = u.reg_read(UC_ARM_REG_SP)
                        state["hits"].append(dict(
                            regs=[u.reg_read(r) for r in
                                  (UC_ARM_REG_R0, UC_ARM_REG_R1,
                                   UC_ARM_REG_R2, UC_ARM_REG_R3)],
                            sp=sp,
                            stack=bytes(u.mem_read(
                                sp - 0x40, 0x88)).hex()))
                    fn = (state.get("probes") or {}).get(address)
                    if fn is not None:
                        fn(u)
                    return _cb(u, address, size_, user)
                return orig_add(htype, wrapped, *ha, **hkw)
            return orig_add(htype, cb, *ha, **hkw)
        uc.hook_add = hook_add
        return uc
    return factory, real


def harvest():
    assert os.environ.get("AE2RUN_CHAIN") == "0"
    import unicorn
    import ft_formed as ft
    import gi_formed
    IMAGE = ft.IMAGE.read_bytes()
    FLASH = ft.FLASH
    out = {"callers": {}, "callee_08252500": [], "linked": {}}
    real_run = ft.ae2._run_vma
    calls = []

    def spy(code, addr, regs_in, scratch_in, case, **kw):
        calls.append((bytes(code), addr, list(regs_in),
                      bytes(scratch_in), case, dict(kw)))
        return real_run(code, addr, regs_in, scratch_in, case,
                        **kw)
    state = {"site": None, "hits": [], "probes": None}
    factory, real_uc = _factory(state)

    def traced(call, site=None, probes=None):
        state["site"] = site
        state["hits"] = []
        state["probes"] = probes
        unicorn.Uc = factory
        try:
            r = real_run(call[0], call[1], call[2], call[3],
                         call[4], **call[5])
        finally:
            unicorn.Uc = real_uc
            state["site"] = None
            state["probes"] = None
        return r, list(state["hits"])

    import fw_readjudicate as fwr
    # Caller runs: the callers' own adjudications barely
    # cover them (e.g. 0x0824f324: 3/27 blocks -- a TBB
    # dispatcher on r1 whose arms the formed cases never
    # enter), so drive the REAL caller code directly: base
    # formed case (count2) plus a bounded sweep of each
    # entry register over small scalars, harvesting every
    # execution that reaches the call site. Every harvested
    # state is a real execution of the real caller.
    for tgt, spec in TRIO.items():
        for (caller, size, src, build) in spec["callers"]:
            structd = ft.derive(caller, size, IMAGE)
            regs0 = gi_formed.base_regs(structd)
            image, pokes = ft.build_case(
                structd, "count2", ft.PROFILES[2][1], IMAGE)
            code = IMAGE[caller - FLASH:caller - FLASH + size]
            hits = []
            seen_states = set()
            plan = [("base", list(regs0))]
            for ri in range(4):
                for v in (0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10,
                          12, 14, 16, 0x10, 0x20, 0x53, 0x100):
                    r = list(regs0)
                    r[ri] = v
                    plan.append((f"r{ri}={v:#x}", r))
            for label, regs in plan:
                call = (code, caller, regs, image, 1000,
                        {"pokes": pokes, "cap": 40000})
                _r, hh = traced(call, site=SITES[caller])
                for g in hh:
                    key = (tuple(g["regs"]), g["stack"])
                    if key in seen_states:
                        continue
                    seen_states.add(key)
                    g["case"] = label
                    hits.append(g)
                if len(hits) >= 40:
                    break
            out["callers"][f"{caller:#x}"] = dict(
                target=f"{tgt:#x}",
                site=f"{SITES[caller]:#x}", hits=hits)
            with open("hl-exp2-harvest.json", "w") as f:
                json.dump(out, f, indent=1, default=str)
            print("caller", hex(caller), "hits", len(hits),
                  flush=True)

    # callee 0x08252500 standalone over harvested arg1 values
    code = IMAGE[0x08252500 - FLASH:0x08252500 - FLASH + 12]
    arg1s = []
    for h in out["callers"]["0x824c12c"]["hits"]:
        if h["regs"][1] not in arg1s:
            arg1s.append(h["regs"][1])
    for a1 in arg1s:
        regs = [a1, 0x30004000, 0x30004004] + [0] * 10
        r = real_run(code, 0x08252500, regs, bytes(0x10000), 0,
                     cap=1000)
        snap = r[1]
        scr = snap["mem"]["scratch"] if snap else b""
        out["callee_08252500"].append(dict(
            arg1=f"{a1:#x}", err=r[0],
            byte_at_r1=scr[0x4000] if len(scr) > 0x4000 else None,
            byte_at_r2=scr[0x4004] if len(scr) > 0x4004 else None,
            expect_r1=a1 & 0xFF, expect_r2=(a1 >> 16) & 0xFF))
    print("callee 0x08252500 runs:", len(out["callee_08252500"]),
          flush=True)

    def fake_call(tgt, slice_hi, entry):
        code = IMAGE[tgt - FLASH:slice_hi - FLASH]
        return (code, tgt, list(entry), bytes(0x10000), 0, {})

    # linked 0x0824cec0: probe the divergence store
    # 0x0824cf04 (strb r0, [r5, #3]).
    runs = []
    done = set()
    for h in out["callers"]["0x824c12c"]["hits"]:
        key = tuple(h["regs"])
        if key in done or len(runs) >= 12:
            continue
        done.add(key)
        probe = {}

        def mk():
            def f(u):
                from unicorn.arm_const import (
                    UC_ARM_REG_R0, UC_ARM_REG_R5)
                probe["r5"] = u.reg_read(UC_ARM_REG_R5)
                probe["byte"] = u.reg_read(UC_ARM_REG_R0) & 0xFF
            return f
        r, _hh = traced(fake_call(0x0824cec0, 0x08252500 + 12,
                                  h["regs"] + [0] * 9),
                        probes={0x0824cf04: mk()})
        runs.append(dict(
            entry=[f"{v:#x}" for v in h["regs"]], err=r[0],
            exit_r0=(f"{r[1]['regs'][0]:#x}" if r[1] else None),
            store_probe=probe))
    out["linked"]["0x824cec0"] = runs
    print("linked 0x0824cec0:", len(runs), flush=True)

    # linked 0x0824f230: probe out words at 0x0824f252
    runs = []
    done = set()
    ora = json.load(open("extent-oracle-gz.json"))["extents"]
    vspan = ora["0x08221b84"]["span"]
    vcode = IMAGE[0x08221b84 - FLASH:0x08221b84 - FLASH + vspan]
    for h in out["callers"]["0x824f324"]["hits"]:
        key = tuple(h["regs"])
        if key in done or len(runs) >= 12:
            continue
        done.add(key)
        state2 = {}

        def mkentry():
            def f(u):
                from unicorn.arm_const import UC_ARM_REG_SP
                state2["esp"] = u.reg_read(UC_ARM_REG_SP)
            return f

        def mkwords():
            def f(u):
                esp = state2.get("esp")
                if esp is None:
                    return
                state2["w10"] = int.from_bytes(
                    u.mem_read(esp - 0x20, 4), "little")
                state2["w14"] = int.from_bytes(
                    u.mem_read(esp - 0x1c, 4), "little")
                state2["w18"] = int.from_bytes(
                    u.mem_read(esp - 0x18, 4), "little")
            return f
        r, _hh = traced(
            fake_call(0x0824f230, 0x08255704 + 70,
                      h["regs"] + [0] * 9),
            probes={0x0824f230: mkentry(),
                    0x0824f252: mkwords()})
        rec = dict(entry=[f"{v:#x}" for v in h["regs"]],
                   err=r[0],
                   exit_r0=(f"{r[1]['regs'][0]:#x}"
                            if r[1] else None),
                   w10=state2.get("w10"), w14=state2.get("w14"),
                   w18=state2.get("w18"))
        if state2.get("w18") is not None:
            vr = real_run(vcode, 0x08221b84,
                          [state2["w18"]] + [0] * 12,
                          bytes(0x10000), 0, cap=40000)
            rec["veneer_err"] = vr[0]
            rec["veneer_ret"] = (f"{vr[1]['regs'][0]:#x}"
                                 if vr[1] else None)
        runs.append(rec)
    out["linked"]["0x824f230"] = runs
    print("linked 0x0824f230:", len(runs), flush=True)

    with open("hl-exp2-harvest.json", "w") as f:
        json.dump(out, f, indent=1, default=str)
    print("wrote hl-exp2-harvest.json")


FAILING = {
    0x08223954: {("S", 4, 4, False): 0x0,
                 ("S", 8, 4, False): 0xFFFFFFFF},
    0x0824cec0: {("S", -18, 1, False): 0x3},
    0x0824f230: {("S", -32, 4, False): 0x1,
                 ("S", -28, 4, False): 0x56,
                 ("r", 0x81FDB00): 0x20},
}


def evidence():
    import ft_formed as ft
    import gi_formed
    import ha_produce
    import fw_readjudicate as fwr
    linked = json.load(open("hl-exp2-linked.json"))
    pops = json.load(open("population-hb.json"))["functions"]
    hb = {int(r["address"], 16): r for r in pops}
    IMAGE = ft.IMAGE.read_bytes()
    # GU/HB configuration globals (hl_readjudicate).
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

    evidenced = {}
    pr = linked["cec0"]["probe"]
    evidenced[0x0824cec0] = [
        {("S", -18, 1): pr["byte_m12"],
         ("S", -17, 1): pr["byte_m11"]}]
    pr = linked["f230"]["probe"]
    evidenced[0x0824f230] = [
        {("S", -32, 4): pr["w10"],
         ("S", -28, 4): pr["w14"],
         ("r", 0x81FDB00): pr["veneer_ret"]}]

    out = {}
    real_jc = gi_formed._joint_case
    for tgt, sets in evidenced.items():
        rec = hb[tgt]
        size = rec["size"]
        prior = rec["prior"]
        table, _p, _e = ha_produce.analyse(tgt, size, IMAGE)
        ft.HA_ENTRY = table
        captured = {}

        def jc(struct_, assignments, regs0, img, gi=False,
               m1v=None):
            r = real_jc(struct_, assignments, regs0, img,
                        gi=gi, m1v=m1v)
            want = FAILING[tgt]
            if all(assignments.get(k) == v
                   for k, v in want.items()) and \
                    r[0] is not None:
                captured["case"] = (list(r[0]), r[1],
                                    dict(r[2]), r[3])
            return r
        gi_formed._joint_case = jc
        try:
            res = gi_formed.adjudicate_sized(
                f"{tgt:#x}", prior, IMAGE, fwr.MD, size)
        finally:
            gi_formed._joint_case = real_jc
        entry = dict(capture_fail=res["fail_detail"],
                     capture_comparable=res["comparable"],
                     failing_case_captured="case" in captured,
                     runs=[])
        if "case" in captured:
            regs, image, pokes0, cm0 = captured["case"]
            orig = IMAGE[tgt - ft.FLASH:tgt - ft.FLASH + size]
            # candidate bytes: rebuild via gi's own path
            import re as _re
            src = ft.DECOMP / prior["probe_source"]
            cname, opt = prior["probe_semantic_build"].split("@")
            cfg = dict(ft.cprobe.COMPILERS[cname])
            cfg["extra"] = list(cfg.get("extra", [])) + \
                ["-include", str(ft.HERE / "ghidra_types.h")] + \
                list(ft.BUILD_EXTRA_FLAGS)
            symbol = f"fn_{tgt:08x}"
            m = _re.search(r"^uint32_t ((?:fn|func)_[0-9a-f]{8})"
                           r"\(uint32_t a0",
                           src.read_text(), _re.M)
            if m:
                symbol = m.group(1)
            cand = ft.compile_candidate(
                cfg, src, opt, symbol, tgt, size,
                f"ft_{symbol}_{cname}")
            for i, asg in enumerate(sets):
                pokes = dict(pokes0)
                cm = dict(cm0) if cm0 else {}
                for k, v in asg.items():
                    if k[0] == "S":
                        w = k[2] if len(k) > 2 else 4
                        pokes[ft.STACK_ENTRY_SP + k[1]] = \
                            (v & ((1 << (8 * w)) - 1)).to_bytes(
                                w, "little")
                    elif k[0] == "r":
                        cm[k[1]] = [v]
                st, detail = ft.run_case(
                    orig, cand, tgt, regs, image, pokes,
                    30000 + i, cap=300000,
                    call_model=cm or None)
                entry["runs"].append(dict(
                    assignments={str(k): v for k, v in
                                 asg.items()},
                    status=st, detail=detail))
                print(hex(tgt), i, st, flush=True)
        out[f"{tgt:#x}"] = entry
    ft.HA_ENTRY = {}
    ft.HA_EXT = False
    with open("hl-exp2-evidence.json", "w") as f:
        json.dump(out, f, indent=1, default=str)
    print("wrote hl-exp2-evidence.json")


if MODE == "harvest":
    harvest()
elif MODE == "evidence":
    evidence()
