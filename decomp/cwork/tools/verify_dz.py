#!/usr/bin/env python3
"""verify_dz — Task DZ: the func_082b506c FAIL root-caused
(orphan helper clones dropped by candidate extraction; fix =
gen_band always_inline helpers + cprobe extraction tripwires),
the harness-completion class (0x081d9428: a self-armed poll
flag cleared by the environment — modelled via the Task DZ
call_model/abs_writes environment model in the std runner and
the directed runners), the gen_asm_vma ledger reader fix, and
the next coverage-partial steering batch.

Modes: run <addr> [--no-bespoke] [--std-cap N] [--mine]
Output: adjudication-dz.json (incremental, one entry per run).
"""
import importlib.util
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))


def _load(name, fn):
    spec = importlib.util.spec_from_file_location(name, HERE / fn)
    m = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(m)
    return m


import cprobe  # noqa: E402
import gen_band  # noqa: E402
vdn = _load("verify_dn", "verify_dn.py")
vdo = _load("verify_do", "verify_do.py")
vdp = _load("verify_dp", "verify_dp.py")
vdr = _load("verify_dr", "verify_dr.py")
vdw = _load("verify_dw", "verify_dw.py")
gdp = _load("gen_dp", "gen_dp.py")
ae2 = vdp.ae2

IMG = cprobe.IMAGE.read_bytes()
LED = json.loads((DECOMP / "ledger.json").read_text())
import os
OUT = Path(os.environ["DZ_OUT"]) if "DZ_OUT" in os.environ \
    else DECOMP / "cwork/adjudication-dz.json"

BUILDERS = {}
for _m in (vdn, vdo, vdp, vdr, vdw):
    BUILDERS.update(getattr(_m, "BUILDERS", {}))

SPAN = {}
for _m in (vdp, vdr, vdw):
    SPAN.update(getattr(_m, "SPAN", {}))
for _a, _e in vdn.ENTRIES.items():
    SPAN[_a] = _e[4]
# verify_dq's span table lives in spans-do.json (present in the
# work tree; verify_dq itself does not load in the fork tree).
for _p in (DECOMP / "cwork/spans-do.json",
           DECOMP.parent.parent / "work/decomp/cwork/spans-do.json"):
    if _p.exists():
        for _a, _v in json.loads(_p.read_text()).items():
            SPAN.setdefault(_a, _v["span"])
        break
LO = dict(getattr(vdw, "LO", {}))
CAPS = dict(getattr(vdw, "CAPS", {}))
STD_CAPS = dict(getattr(vdw, "STD_CAPS", {}))
# Task DZ: 0x081d9428 arms a flag byte in the struct at
# G = 0x1420A264 (literal at flash 0x081d9694) and polls it,
# calling ext_081d9250 (a wait/yield) every iteration; in the
# firmware the peer task clears the flag while it waits. The
# environment model below is that peer: every ext_081d9250 call
# clears the eight flag bytes G+0x108..G+0x10F. Declared per
# record, applied identically to original and candidate, in
# the std runner (semantic_check_vma call_model) and the
# directed corpora (merged into each case's call_model).
G_081D9428 = 0x1420A264
ENV_MODEL = {
    "0x081d9428": {
        0x081D9250: [{"ret": 0,
                      "abs_writes": [(G_081D9428 + 0x108,
                                      b"\x00" * 8)]}],
    },
    # Task FI2: 0x08279c4c's only loop (0x08279c5e) exits
    # iff ext_08282d38 returns 0; under the pure callee
    # abstraction the return register keeps its entry
    # value (the ldrh at [r5+4] ORred with 0x14000000 —
    # never 0), so the original completes on no seeded
    # std input (FH: 0/128 comparable, generic corpora
    # 74+32 zero-failure at 4/4 blocks). The model is
    # the DZ environment shape: the callee answers
    # nonzero once (the loop body executes) then 0
    # (the loop exits), identically for both sides.
    "0x08279c4c": {
        0x08282D38: [{"ret": 1}, {"ret": 0}],
    },
    # Task FI2: 0x08344e98 gates on ext_08366a38 twice
    # (r0 = 0x17, then 0x1a on the zero branch). Under
    # the pure abstraction both calls keep r0 nonzero,
    # so every std input takes the 0x08344ea8 arm, which
    # executes wfi — the core waits for an interrupt the
    # runner never raises and the run hits the cap
    # (probe, Task FI2: no model -> did not return;
    # model [0, 0] -> completes; [1, 0] -> still the
    # wfi arm). The zero answer is the environment's
    # idle case (no event pending), and it routes the
    # function down its non-waiting arm, identically
    # for both sides.
    "0x08344e98": {
        0x08366A38: [{"ret": 0}, {"ret": 0}],
    },
    # Task FL: 0x0826e178 (completion class, FI2: the
    # original completes on 0/128 seeded std inputs).
    # ext_082757a0(buf, 4) fills the caller's 4-word id
    # array and returns the count; under the pure
    # abstraction the count is the entry r0 (an arbitrary
    # seeded value), so the processing loop at
    # 0x0826e1a0 runs far past the 4 formed entries over
    # unformed stack and never reaches its exit. The
    # model is the environment's ordinary answer: the
    # enumeration returns 2 entries (the array stays
    # zero-filled from the entry memset, so both take
    # the [r4] == 0 arm), and the closing status query
    # ext_0826dfa0 returns 0 (nothing pending), taking
    # the normal exit at 0x0826e1aa. Identical for both
    # sides.
    "0x0826e178": {
        0x082757A0: [{"ret": 2}],
        0x0826DFA0: [{"ret": 0}],
    },
}

# Task DZ: the second completion-class shape — a delay loop
# over a free-running environment counter (0x0834328e watches
# the word at [r0+0x18]). env_advance = (regidx, off, step)
# for the std runner; the directed corpora get the same model
# as an absolute {"addr", "step"} per case, resolved from
# each case's own r0.
ENV_ADVANCE = {"0x0834328e": (0, 0x18, 1 << 22)}

# Task FJ: records adjudicated under the fault-equivalence
# model (ae2_probe.fault_check_vma; std corpus only). The
# declared shape: the function never returns — it performs
# a faulting access at the declared (addr, access) and the
# core faults there. The std runner refuses the declared
# fault page (it is never demand-mapped, so the fault is
# deterministic — under the plain hook the page IS mapped,
# the store lands, and the trailing spin burns the cap,
# which is why the plain chain can only report
# INCONCLUSIVE for this shape). A case compares when the
# original faults exactly at the declaration: the
# candidate must fault at the same (addr, access),
# neither side may complete, and the compared memory at
# the fault (non-stack — scratch, RAM windows, written
# demand pages) must be identical; any other outcome
# FAILS the case. Machine registers/SP are not compared
# at the fault (a compiled candidate's registers
# mid-function are compiler temporaries, not the
# function's logical registers — see fault_check_vma).
# Explicit per-record, like ENV_MODEL / RELATIVIZE.
FAULT_EQ = {
    # 0x08342928: strd r5, r4, [r3, #8]; mvn r3, #0xe;
    # str r2, [r3] (0xFFFFFFF1); b . — a deliberate fault
    # stub. Its strd stores the ENTRY r4/r5 as data, so
    # the record is also declared for the entry-register
    # model (gen_band.ENTRY_REGS, in verify_ej.py).
    "0x08342928": {"addr": 0xFFFFFFF1, "access": "write"},
    # Task FJ census: the two fatal-error handlers —
    # the same fault store (str to 0xFFFFFFF1, then
    # b .) at the end of their fatal path, but each also
    # has a completing path (the ext_081e4f7a gate
    # returns 0 -> pop + tail-branch out). Mixed
    # declaration: completing cases compare under the
    # standard state compare, faulting cases under the
    # fault compare, and the sides may never disagree
    # on which class a case is in. Their fatal-record
    # strd stores are of the argument registers (moved
    # into r4-r6 at entry), not entry callee-saved
    # values, so no ENTRY_REGS declaration applies.
    "0x08267dd4": {"addr": 0xFFFFFFF1, "access": "write",
                   "mixed": True},
    "0x08267e20": {"addr": 0xFFFFFFF1, "access": "write",
                   "mixed": True},
}

# Records adjudicated under the frame-pointer relativization
# rule (item 2). Membership is explicit and per-record: the
# rule stays off everywhere else.
RELATIVIZE = set()

# Task ES: records adjudicated under the saved-register
# slot model (verify_dp._slot_explains; directed corpora
# only): the original's own in-frame writes overwrite its
# saved callee-saved slots, so its exit registers are the
# clobbered pops while the compiled candidate's are
# ABI-restored entry values. Explicit per-record, like
# RELATIVIZE; the model additionally requires the entry
# push list to be derivable from the decoded entry insn.
# Task FJ: the same model now also serves the std corpus
# (ae2_probe.semantic_check_vma's saved_push parameter,
# predicate _slot_explains_std — the same conditions);
# run_unit passes the derived push list to both runners.
SAVED_SLOT = set()

# Task FB: records adjudicated under the indirect-call
# model (verify_dp.dn_run_cap / trace_run): the record's
# code calls through a register-held function pointer
# (blx rN) whose target is not a direct callee, so the
# address-keyed call_model cannot name it. The registry
# maps the record to the ONE callback target address its
# bespoke cases may declare (via the case call_model key
# "indirect_call"); the runner intercepts an arrival at
# that address only from a case declaring the key, and
# only after mechanism-checking the arrival (the call
# site at LR-2 decodes to blx rN and rN holds target|1 —
# an even pointer faults both sides at the ARM-state
# switch, Task FB diagnosis). Arrivals from cases that
# do not declare the key keep the legacy plain
# abstraction, so the model is inert everywhere else.
# Explicit per-record, like RELATIVIZE / SAVED_SLOT.
INDIRECT_CALL = {}

# Task FE: per-record generic-corpus case exclusions
# {addr_s: {"gen": (indices...), "gen2": (indices...)}}.
# A case may be dropped ONLY with caller evidence on
# record in the declaring tranche's RESULTS that the
# case's input is impossible for every real caller (the
# exclusion standard: proof, not convenience). Dropped
# indices are reported in the corpus output as
# "dropped_cases"; fail indices in a corpus with drops
# refer to positions in the filtered list. Explicit
# per-record, like RELATIVIZE / SAVED_SLOT.
GEN_DROP = {}

# Task EG: records adjudicated under frame-base alignment
# (directed corpora only): the candidate's compiled frame
# is larger than the render model's, so caller-placed
# stack arguments land inside the candidate's zeroed
# _frame at a constant displacement; the candidate runs
# with its stack base shifted by the declared delta so
# the argument addresses coincide (RESULTS-EG, the
# 0x082eca14 audit). Explicit per-record, like RELATIVIZE.
SP_SHIFT = {}

# Task FM: per-record environment preconditions for the
# std corpus: {addr_s: {absolute_addr: bytes}}. Some
# functions run only inside an initialised system and
# check that state at a designed trap (0x082686a4's exit
# gate: [0x142412c0] == 0xDEADAAAA else spin at
# 0x0826934c); the seeded std corpora cannot draw that
# state, so every case traps and the std verdict is
# vacuous (0 comparable). A declaration names the exact
# environment writes (applied after seeding, identically
# for original and candidate -- the state models the
# ENVIRONMENT, never the unit under test). Declared per
# record, default-off, like ENV_MODEL.
STD_POKES = {}

# Records whose bespoke corpus is seed-mined (item 4): a
# deterministic random search over the standard corpus's
# register families, keeping the cases that cover new blocks
# (greedy set cover over the base ladder's hit set). The
# mined specs are recorded in the adjudication output, so
# the corpus is reproducible exactly.
MINE = set()


def span_of(addr_s):
    if addr_s in SPAN:
        return SPAN[addr_s]
    return LED[addr_s]["size"]


def mine_cases(addr, span, orig, cand, base_hit, lo=None, cap=150000,
               budget=260, barren_stop=60, callees=None):
    """Deterministic seed mining: random cases from the
    standard corpus's register families; a case is kept if
    the original completes, the candidate matches (strict
    compare; a mismatch is a real failure and aborts), and
    its hit set covers at least one block the running set
    lacks. Stops early after `barren_stop` consecutive
    cases add nothing. Returns (cases, fail, hit)."""
    import random as _r
    S = ae2.VMA_SCRATCH
    rng = _r.Random(addr * 7919 + 0xD15E)
    have = set(base_hit)
    kept, kept_specs = [], []
    fail = None
    barren = 0
    for n in range(budget):
        if barren >= barren_stop:
            break
        family = n % 3
        if family == 0:
            regs = [rng.randrange(0, 256) for _ in range(13)]
        elif family == 1:
            base = S + 0x100
            offs = sorted(rng.randrange(0, 0x40) * 4 for _ in range(4))
            regs = [base + o for o in offs] + \
                [rng.randrange(0, 256) for _ in range(9)]
        else:
            regs = []
            for _ in range(13):
                kind = rng.randrange(4)
                if kind == 0:
                    regs.append(rng.randrange(0, 64))
                elif kind == 1:
                    regs.append(S + rng.randrange(0, 0x800) * 4)
                elif kind == 2:
                    regs.append(rng.randrange(0, 2 ** 32))
                else:
                    regs.append(S + rng.randrange(0, 0x1000))
        zero_ram = (n % 4 == 3)
        scratch = b"\x00" * 0x10000 if zero_ram else \
            bytes(rng.randrange(256) for _ in range(4096)) + \
            b"\x00" * (0x10000 - 4096)
        case = {"regs": regs, "scratch_in": scratch,
                "case": 20000 + n, "zero_ram": zero_ram,
                "pokes": None, "call_model": None}
        h = set()
        o, oe, _ = vdp.dn_run_cap(orig, addr, regs, scratch,
                                  20000 + n, zero_ram=zero_ram,
                                  hit=h, cap=cap, lo=lo,
                                  callees=callees)
        if o is None:
            barren += 1
            continue
        new_blocks = h - have
        if not new_blocks:
            barren += 1
            continue
        barren = 0
        c, ce, _ = vdp.dn_run_cap(cand, addr, regs, scratch,
                                  20000 + n, zero_ram=zero_ram,
                                  cap=cap, lo=lo, callees=callees)
        if c is None:
            fail = f"mined case {n}: candidate {ce} where " \
                   "original completed"
            break
        why = vdn.compare(o, c, True)
        if why:
            fail = f"mined case {n}: {why}"
            break
        kept.append(case)
        kept_specs.append({"regs": regs, "case": 20000 + n,
                           "zero_ram": zero_ram,
                           "scratch": "zero" if zero_ram
                           else "rng4096"})
        have |= h
    return kept, kept_specs, fail, have


def run_unit(addr_s, bespoke=True, std_cap=None):
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
    addr = int(addr_s, 16)
    span = span_of(addr_s)
    orig = IMG[addr - cprobe.FLASH_OF_RAW0:
               addr - cprobe.FLASH_OF_RAW0 + span]
    lo = LO.get(addr_s)
    gdp.gen(addr, span, lo=lo)
    cand = vdn.build_cand(
        f"func_{addr:08x}", f"cwork/dp/func_{addr:08x}__{addr:08x}.c",
        addr, span, False)
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    fn = gen_band.Func(addr, span, md, lo=lo)
    rel = addr_s in RELATIVIZE
    sps = SP_SHIFT.get(addr_s, 0)
    out = {"address": addr_s, "span": span}
    if sps:
        out["sp_shift"] = sps
    # Task EB: the original's external call targets (bl/blx
    # immediates outside the span). The runners abstract
    # these even when a longer compiled candidate's window
    # covers the address (callee/window collision,
    # RESULTS-EA). window_callees records the subset whose
    # treatment actually changes (inside the candidate
    # blob's range but outside the span).
    _slo = lo if lo is not None else addr
    callees = frozenset(
        (i.operands[0].imm & ~1)
        for i in fn.insns.values()
        if i.mnemonic.replace(".w", "") in ("bl", "blx")
        and i.operands and i.operands[0].type == 2
        and not (_slo <= (i.operands[0].imm & ~1) < addr + span))
    _coll = sorted(t for t in callees
                   if addr + span <= t < addr + len(cand))
    if _coll:
        out["window_callees"] = [f"0x{t:08x}" for t in _coll]
    if rel:
        out["relativize_frame"] = True
    push = None
    if addr_s in SAVED_SLOT:
        e0 = fn.insns.get(addr)
        if e0 is not None and \
                e0.mnemonic.replace(".w", "") == "push":
            _names = {"sb": 9, "sl": 10, "fp": 11, "sp": 13,
                      "lr": 14, "pc": 15}
            push = []
            for tok in e0.op_str.strip("{}").split(","):
                tok = tok.strip()
                if tok:
                    push.append(_names.get(tok)
                                if tok in _names
                                else int(tok[1:]))
        out["saved_slot_model"] = push is not None
    hit = set()
    itgt = INDIRECT_CALL.get(addr_s)
    if itgt is not None:
        out["indirect_call"] = f"0x{itgt:08x}"
    scap = std_cap if std_cap is not None else STD_CAPS.get(addr_s, 40000)
    env = ENV_MODEL.get(addr_s)
    if addr_s in FAULT_EQ:
        # Task FJ: the std verdict for a fault-equivalence
        # record is the fault check, not the completion
        # check (the function never completes by design).
        verdict, detail = ae2.fault_check_vma(
            orig, cand, addr, FAULT_EQ[addr_s], cases=128,
            cap=scap, lo=lo, callees=callees)
    else:
        verdict, detail = ae2.semantic_check_vma(
            orig, cand, addr, cases=128, returns_value=True, cap=scap,
            lo=lo, relativize_frame=rel, call_model=env,
            env_advance=ENV_ADVANCE.get(addr_s), callees=callees,
            saved_push=push, std_pokes=STD_POKES.get(addr_s),
            cand_sp_shift=sps)
    out["std"] = verdict
    out["std_detail"] = detail
    out["std_cap"] = scap
    shit, comp = vdn.std_coverage_hit(fn, orig)
    hit |= shit
    out["std_completed"] = comp
    cap = CAPS.get(addr_s, 300000)
    for name, cases in (("gen", vdo.generic_cases(addr, span)),
                        ("gen2", vdo.generic_cases2(addr, span))):
        if env:
            cases = [dict(c, call_model={**env,
                                         **(c.get("call_model")
                                            or {})})
                     for c in cases]
        if addr_s in ENV_ADVANCE:
            _, eoff, estep = ENV_ADVANCE[addr_s]
            cases = [dict(c, env_advance={
                "addr": (c["regs"][0] + eoff) & 0xFFFFFFFF,
                "step": estep}) for c in cases]
        drops = GEN_DROP.get(addr_s, {}).get(name, ())
        if drops:
            cases = [c for i, c in enumerate(cases)
                     if i not in drops]
        vdn.frame_deltas_used.clear()
        vdp.saved_slot_explained.clear()
        comp, fail, h = vdp.directed_run_cap(
            orig, cand, addr, cases, cap=cap, lo=lo,
            relativize_frame=rel, callees=callees,
            cand_sp_shift=sps, saved_push=push,
            indirect_target=itgt)
        out[name] = {"compared": comp, "fail": fail}
        if drops:
            out[name]["dropped_cases"] = sorted(drops)
        if rel and vdn.frame_deltas_used:
            out[name]["frame_deltas"] = sorted(
                {hex(d) for d in vdn.frame_deltas_used})
        if push and vdp.saved_slot_explained:
            out[name]["saved_slot_cases"] = list(
                vdp.saved_slot_explained)
        hit |= h
        if fail:
            break
    if addr_s in MINE and \
            out.get("gen", {}).get("fail") is None and \
            out.get("gen2", {}).get("fail") is None:
        kept, specs, mfail, mhit = mine_cases(addr, span, orig,
                                              cand, hit, lo=lo,
                                              cap=cap,
                                              callees=callees)
        out["mined"] = {"compared": len(kept), "fail": mfail,
                        "cases": specs}
        hit |= mhit
    if bespoke and addr_s in BUILDERS and \
            out.get("gen", {}).get("fail") is None and \
            out.get("gen2", {}).get("fail") is None:
        vdn.frame_deltas_used.clear()
        vdp.saved_slot_explained.clear()
        comp, fail, h = vdp.directed_run_cap(
            orig, cand, addr, BUILDERS[addr_s](), cap=cap, lo=lo,
            relativize_frame=rel, callees=callees,
            cand_sp_shift=sps, saved_push=push,
            indirect_target=itgt)
        out["bespoke"] = {"compared": comp, "fail": fail}
        if push and vdp.saved_slot_explained:
            out["bespoke"]["saved_slot_cases"] = list(
                vdp.saved_slot_explained)
        if rel and vdn.frame_deltas_used:
            out["bespoke"]["frame_deltas"] = sorted(
                {hex(d) for d in vdn.frame_deltas_used})
        hit |= h
    covered, uncovered = vdn.blocks_of(fn, hit)
    out["blocks"] = f"{len(covered)}/{len(fn.blocks)}"
    out["uncovered"] = [f"0x{b:08x}" for b in uncovered]
    print(json.dumps(out))
    data = {}
    if OUT.exists():
        data = json.loads(OUT.read_text())
    data[addr_s] = out
    OUT.write_text(json.dumps(data, indent=1) + "\n")
    return out


# ---------------------------------------------------------- item 1 scan

def _eff_sets_flags(fn, i):
    """render_insn's flag-suppression rule, replicated: does
    this arm's render write the live flags?"""
    sf = gen_band.sets_flags(i)
    if sf and i.address in fn.eff_cc and i.size == 2 and \
            gen_band.base_mnemonic(i) not in ("cmp", "cmn", "tst",
                                              "teq"):
        sf = False
    return sf


def it_blocks(fn):
    """Yield (it_addr, [arm insns]) for each IT block in the
    decoded map."""
    addrs = sorted(fn.insns)
    idx = {a: k for k, a in enumerate(addrs)}
    for a in addrs:
        i = fn.insns[a]
        m = i.mnemonic.replace(".w", "")
        if m in gen_band.IT_MNS:
            n = len(m) - 1
            arms = []
            for k in range(1, n + 1):
                if idx[a] + k < len(addrs):
                    arms.append(fn.insns[addrs[idx[a] + k]])
            yield a, arms


def scan_it():
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    promoted = [a for a, fn in sorted(LED.items())
                if (fn.get("c_conversion") or {}).get("form")
                in ("C-semantic", "C-byte")]
    affected, it_bearing, undecodable = [], [], []
    for addr_s in promoted:
        addr = int(addr_s, 16)
        span = span_of(addr_s)
        try:
            fn = gen_band.Func(addr, span, md, lo=LO.get(addr_s))
        except Exception as e:
            undecodable.append((addr_s, str(e)))
            continue
        blocks = list(it_blocks(fn))
        if not blocks:
            continue
        it_bearing.append(addr_s)
        for it_addr, arms in blocks:
            if any(_eff_sets_flags(fn, arm) for arm in arms[:-1]):
                affected.append({
                    "address": addr_s,
                    "it_block": f"0x{it_addr:08x}",
                    "flag_arm": f"0x{next(arm.address for arm in arms[:-1] if _eff_sets_flags(fn, arm)):08x}",
                })
                break
    print(json.dumps({"promoted_scanned": len(promoted),
                      "it_bearing": it_bearing,
                      "affected": affected,
                      "undecodable": undecodable}, indent=1))


def cases_08200e04():
    """0x08200e04 (span 576): DW base ladder 27/36, mining
    +1. The uncovered chain hangs off block 0x08200eca with
    r7 == 0 (r7 = a2): -> ef8 (ext_081ff740 on a frame
    buffer) -> cbz f3a / else f06 -> f10 -> the f32/f16
    counted loop -> f38. Gates: byte[P1] >= a0 at entry
    (P1 = word[0x14231f4c], poked to scratch); the
    ext_0822002c result must be exactly 2 — otherwise block
    0x08200e4c runs and clobbers byte[P2] with r4, forcing
    the e74 compare equal and the fc4/bhs exit; fp =
    ext_08221b84 modelled 0x41 so the e7e arithmetic leaves
    fp = 0 and the loop count [sp+0x10] = byte[P1+1] = 7.
    ext_081ff740's three calls (e7e, eca, ef8) take the
    spec list in order. Block 0x0820103c: byte[P2] < r4 at
    e74 (P2 = word[0x14231f50], poked; the ==2 path skips
    the clobber) -> fc8 -> fda with sl = a3 = 1 -> fee ->
    ffa -> ext_0820c214 == 0 -> cbz."""
    import struct as _st
    S = ae2.VMA_SCRATCH
    P1V, P2V = 0x14231F4C, 0x14231F50
    OBJ, OBJ2, A1 = S + 0x2000, S + 0x2800, S + 0x3000

    def mk(a0, a3, cm, b0=0, b1=7, p2=3, seed=37001):
        base = {0x08221B84: [0x41], 0x081FF2DC: [0],
                0x0822002C: [2]}
        base.update(cm or {})
        return vdw._case(
            vdw._regs(a0, A1, 0, a3), seed=seed, call_model=base,
            pokes={P1V: _st.pack("<I", OBJ),
                   P2V: _st.pack("<I", OBJ2)},
            scratch=vdw.scr_with(vdw.B(OBJ - S, b0),
                                 vdw.B(OBJ - S + 1, b1),
                                 vdw.B(OBJ2 - S, p2)))

    out = []
    out.append(mk(0, 0, {0x081FF740: [0, 0, 0]}))       # f3a path
    out.append(mk(0, 0, {0x081FF740: [0, 0, 5]},
                  seed=37002))                          # f06 path
    out.append(mk(0xFF, 1, {0x0820C214: [0]}, b0=0xFF,
                  seed=37003))                          # 0x0820103c
    return out


def cases_08252600_r3():
    """0x08252600 round 3 (on top of DR's rounds 1-2): the
    remaining blocks are the per-message case bodies, each
    gated on field state of the object ext_081f424a returns.
    Sweep the dispatch set x several found-object contents
    patterns (zero, ones, graded, three seeded-random), both
    byte gates for a subset. The DR builder's FND layout
    (S+0x3800) and message layout are reused."""
    import random as _r
    S = ae2.VMA_SCRATCH
    OBJ, AUX1, AUX2, FND = S + 0x2000, S + 0x2800, S + 0x3000, \
        S + 0x3800
    out = []
    seed = 38001
    hws = (0x2C15, 0x2C16, 0x2C17, 0x2C18, 0x2C40, 0x2C7F,
           0x2C80, 0x2C81, 0x2C82, 0x2C83, 0x2C84, 0x2C85)

    def pattern(k):
        if k == 0:
            return bytes(0x100)
        if k == 1:
            return b"\xff" * 0x100
        if k == 2:
            return bytes((i * 7 + 3) & 0xFF for i in range(0x100))
        rng = _r.Random(9000 + k)
        return bytes(rng.randrange(256) for _ in range(0x100))

    for hw in hws:
        for k in range(6):
            scr = bytearray(0x10000)
            scr[OBJ - S + 1] = 0x5A
            scr[OBJ - S + 4:OBJ - S + 6] = hw.to_bytes(2, "little")
            scr[FND - S:FND - S + 0x100] = pattern(k)
            out.append(vdw._case(
                vdw._regs(OBJ, AUX1, AUX2, 0), seed=seed,
                call_model={0x081F424A: [FND]},
                scratch=bytes(scr)))
            seed += 1
    for hw in (0x2C15, 0x2C17, 0x2C80, 0x2C83):
        for k in (0, 3):
            scr = bytearray(0x10000)
            scr[OBJ - S + 1] = 0x5C
            scr[OBJ - S + 4:OBJ - S + 6] = hw.to_bytes(2, "little")
            scr[FND - S:FND - S + 0x100] = pattern(k)
            out.append(vdw._case(
                vdw._regs(OBJ, AUX1, AUX2, 0), seed=seed,
                call_model={0x081F424A: [FND]},
                scratch=bytes(scr)))
            seed += 1
    return out


DY_BUILDERS = {"0x08200e04": cases_08200e04,
               "0x08252600": lambda: vdr.BUILDERS["0x08252600"]()
               + cases_08252600_r3()}
BUILDERS.update(DY_BUILDERS)


def cases_081d9428():
    """0x081d9428 (span 614): command-code dispatcher + self-
    armed poll loop (RESULTS-DZ §2). One case per dispatch
    arm: a0 = command code, a3 = 1 (enter the dispatch); the
    environment model (ENV_MODEL, merged under each case's own
    model) clears the armed flag at the first ext_081d9250
    yield, so the poll loop exits on its second check.
    ext_081d6c00's first return steers the r6 gate (<= K =
    0x2615F: the 0x2202/0x2402/0x2702 commands take the r6=1
    path; > K: the 0x081d9498 r6=0 arm). The delayed case
    keeps the flag armed for 1000 yields so the sl == 1000
    reporting path (0x081d9666..9680) executes before the
    clear lands."""
    S = ae2.VMA_SCRATCH
    A1, A2 = S + 0x2000, S + 0x2800
    CLEAR = {"ret": 0,
             "abs_writes": [(G_081D9428 + 0x108, b"\x00" * 8)]}

    def cm(first_ret, delayed=False):
        y = ([{"ret": 0}] * 1000 + [CLEAR]) if delayed else [CLEAR]
        return {0x081D6C00: [first_ret, 0],
                0x081D6B70: [0],
                0x081D92F8: [0],
                0x081D9250: y,
                0x08309260: [0],
                0x081E0CC4: [0],
                0x08267E20: [0]}

    out = []
    seed = 39001
    arms = [0x2202, 0x2402, 0x2702,
            0x0010,
            0x0027, 0x0028,
            0x0200, 0x0201, 0x2201, 0x2203,
            0x0300, 0x0301, 0x0308, 0x0309,
            0x0400, 0x0401, 0x0407, 0x0408,
            0x0600, 0x0601, 0x0620,
            0x0700, 0x0701, 0x0780, 0x0781,
            0x0D05,
            0x2302, 0x2303, 0x2401, 0x2403,
            0x2602, 0x2603, 0x2701, 0x2703,
            0x2782, 0x2783,
            0x1000]
    for a0 in arms:
        out.append(vdw._case(vdw._regs(a0, A1, A2, 1), seed=seed,
                             call_model=cm(0)))
        seed += 1
    out.append(vdw._case(vdw._regs(0x2202, A1, A2, 1), seed=seed,
                         call_model=cm(0x2615F + 1)))   # r6=0 gate
    seed += 1
    out.append(vdw._case(vdw._regs(0x2202, A1, A2, 0), seed=seed,
                         call_model=cm(0)))             # a3 == 0
    seed += 1
    out.append(vdw._case(vdw._regs(0x0028, A1, A2, 1), seed=seed,
                         call_model=cm(0, delayed=True)))
    return out


def cases_0834328e():
    """0x0834328e (span 16): delay loop over the environment
    counter at [r0+0x18] (RESULTS-DZ §2). env_advance models
    the free-running counter; step 1 with small limits makes
    the final counter value an exact read-count check on both
    sides."""
    S = ae2.VMA_SCRATCH
    OBJ = S + 0x2000
    out = []
    seed = 39501
    for a1, step in ((0, 1), (1, 1), (5, 1), (1000, 1),
                     (0x100000, 1 << 10)):
        out.append(dict(
            vdw._case(vdw._regs(OBJ, a1, 0, 0), seed=seed),
            env_advance={"addr": OBJ + 0x18, "step": step}))
        seed += 1
    return out


DZ_BUILDERS = {"0x081d9428": cases_081d9428,
               "0x0834328e": cases_0834328e}
BUILDERS.update(DZ_BUILDERS)

if __name__ == "__main__":
    if sys.argv[1] == "run":
        sc = None
        if "--std-cap" in sys.argv:
            sc = int(sys.argv[sys.argv.index("--std-cap") + 1])
        if "--mine" in sys.argv:
            MINE.add(sys.argv[2])
        run_unit(sys.argv[2], bespoke="--no-bespoke" not in sys.argv,
                 std_cap=sc)
    elif sys.argv[1] == "scan-it":
        scan_it()
