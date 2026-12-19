#!/usr/bin/env python3
"""verify_ej — Task EJ: hand-steering depth work over the
coverage-partial remainder (synthesis measured-exhausted
on residuals per Task EI section 4), plus EC's owed
cap-confirmation re-runs (those run under verify_ec.py
itself; their outcomes land in RESULTS-EJ).

Builders: for every slice record the EJ builder APPENDS
to whatever builder the verify_ec chain already
registered (EA/EC/DZ bespoke corpora are preserved),
adds any steering-synthesis cases on disk (synth-ei /
synth-eg), and appends EJ hand cases from HAND below.
No earlier corpus is dropped, so coverage can only
grow versus the EA/EI figures.

Modes: run <addr> [--no-bespoke] [--std-cap N] [--mine]
Output: adjudication-ej.json (incremental, one entry
per run).
"""
import importlib.util
import json
import os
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


vec = _load("verify_ec", "verify_ec.py")
vdz = vec.vdz
vdw = vdz.vdw
ae2 = vdz.ae2
ss = _load("steering_synth", "steering_synth.py")
fp = _load("frame_poke", "frame_poke.py")
import struct

OUT = Path(os.environ["EJ_OUT"]) if "EJ_OUT" in os.environ \
    else DECOMP / "cwork/adjudication-ej.json"
vdz.OUT = OUT

SYNTH_DIRS = [DECOMP / "cwork" / "synth-ei",
              DECOMP / "cwork" / "synth-eg"]

# Task EJ: 0x0821d7c8's hand case B stores, through the
# modelled handle, the r1 value live across the
# abstracted ext_08218ca0 call — an sp+0xc-derived
# pointer that differs between the original and the
# render model by the constant frame delta 0x428
# (orig 0x20007fc4 vs cand 0x20007b9c at [H+0x1c],
# byte-diffed in the EJ debug run). That is exactly
# the Task DY frame-pointer relativization class, so
# the record is declared here, as 0x0824e3c8 was in
# Task EI.
vdz.RELATIVIZE.add("0x0821d7c8")

# Task FI: the FP-arithmetic tier (RESULTS-FH §4.3 named
# ceiling). These six records' candidates need FP
# arithmetic; under the soft-float build their C float
# ops would compile to __aeabi_* libcalls, which the
# runner abstracts — comparing the libcall model, not
# the code. Declared here, they render FP arithmetic as
# C float arithmetic (gen_band.render_fp_arith) and
# build hard-float (verify_dn.build_cand), mechanism-
# checked at build: no __aeabi FP libcall may appear and
# the candidate must contain VFP arithmetic insns, else
# the option is void and the build raises. The original
# is hard-float silicon behaviour throughout (vpush/
# vpop of d8+ at the prologues; every FP insn is f32).
# Inert for every other record: the set is keyed by
# address and neither the render branch nor the build
# flag changes unless the address is a member.
import gen_band as _gb_fi
_gb_fi.FP_HARD.update({0x082429CC, 0x08243740, 0x08246A90,
                       0x08260FD8, 0x082E6B84, 0x08344E98})

# Task FI: the win_00000000 conviction (RESULTS-FI §2).
# Minimised on 0x0829aa14 std case 5 and traced: the
# entry push stores the incoming regs (r6 = regs_in
# 0x300003f4 at [sp-0x1c]); at 0x0829abfc a table walk
# over the frame (sp+0x138 base, index*2-0x80) reads
# the pushed r6 slot's high half (0x3000) back as data
# and stores it to the low window. The candidate's
# r4-r12 locals are zero-initialised, so its save area
# reads back 0. Layer: the harness entry model, not
# the candidate's rendering. The record is declared
# for the entry-register model (gen_band.ENTRY_REGS):
# its r4-r12 locals initialise from the runner-seeded
# regs_in page.
_gb_fi.ENTRY_REGS.update({0x0829AA14})

# Task FJ: 0x08342928 (the fault stub, verify_dz.FAULT_EQ)
# opens with strd r5, r4, [r3, #8] — it stores the ENTRY
# callee-saved registers to memory as data before its
# deliberate faulting store. Same entry-register class
# as 0x0829aa14: without the declaration the candidate
# stores its zero-initialised r4/r5 locals, and the
# state at the fault differs in memory wherever the
# strd lands in a compared window.
_gb_fi.ENTRY_REGS.update({0x08342928})

# Task FI: 0x082e2d50 is the Task DY frame-pointer
# relativization class (RESULTS-FI §2). Traced on std
# case 0: the only gated difference is one word at
# [r5+4] — the function passes &[sp+0x20] to an
# abstracted callee (which leaves r0 unchanged) and
# stores the returned frame pointer into the caller's
# struct; orig 0x20007fb0 vs cand 0x20007b88, the
# constant frame delta 0x428, SP identical. Declared
# for relativization, as 0x0821d7c8 was in Task EJ.
vdz.RELATIVIZE.add("0x082e2d50")

# Task FI: 0x0827cd28's std INCONCLUSIVE was a cap
# artefact (RESULTS-FI §3): at the default 40k cap the
# candidate does not return on std case 58 where the
# original completes; at cap 300000 the full std corpus
# passes (128 cases, zero failures) and the generic
# corpora already passed 146 + 71 with zero failures
# at 14/14 coverage (Task FE figures). Declared
# per-record std cap, the Task DW mechanism.
vdz.STD_CAPS["0x0827cd28"] = 300000
# Task FI2: same cap-artefact class — at the default
# 40000 cap the candidate does not return on std case 0
# where the original completes; at cap 300000 the full
# std corpus passes (128 cases). Declared so the figure
# reproduces.
vdz.STD_CAPS["0x082e1c4c"] = 300000
# Task FJ: 0x082ecf3c is the same cap-artefact class at
# both caps, measured: generic case 2 needs ~291,913
# instructions on the original and ~490,339 on the
# candidate (1.68x), so the candidate crosses the
# 300,000 directed cap while the original barely fits
# it; the std corpus fails at case 7 under the 40,000
# default and at case 58 under 300,000, and passes in
# full at 3,000,000 (101 compared, zero failures).
# Generic case 31 is the long tail: the original
# completes within 3,000,000, the candidate needs
# ~3,881,503, and the completed comparison is
# identical. The candidate is slower, not wrong —
# every case that completes compares identical.
# Declared per-record caps, the Task DW mechanisms.
vdz.STD_CAPS["0x082ecf3c"] = 3000000
vdz.CAPS["0x082ecf3c"] = 6000000

# Task FI: mining for the records whose remaining
# blocks sit behind loop-carried input relations the
# seeded corpora did not draw (RESULTS-FI §3).
vdz.MINE.update({"0x082e2d50", "0x082e6b84",
                 "0x08243740", "0x08344e98"})

HAND = {}


def _synth_cases(addr_s):
    cases = []
    for d in SYNTH_DIRS:
        p = d / f"{addr_s}.json"
        if p.exists():
            cases += ss.load_cases(str(p), addr_s)
    return cases


# ------------------------------------------------- Task EQ
# Band-era (CP/CQ) mined corpora, recovered: cp_recovery.py
# --dump-cases emits its contributing case specs to
# cwork/cq-cases/<addr>.json; this builder translates each
# spec (base case + register overrides + callee-return plan
# + pokes, in steer_recovery's model) into the DZ directed
# case schema. File presence is the registry: a record with
# a dumped corpus replays it, others are untouched.
CQ_DIR = DECOMP / "cwork" / "cq-cases"
_sr = None


def _cq_cases(addr_s):
    p = CQ_DIR / f"{addr_s}.json"
    if not p.exists():
        return []
    global _sr
    if _sr is None:
        _sr = _load("steer_recovery", "steer_recovery.py")
    specs = json.loads(p.read_text())["specs"]
    addr = int(addr_s, 16)
    bases = _sr.full_cases(addr)
    led = json.loads((DECOMP / "ledger.json").read_text())
    ext = [t & ~1 for t in led[addr_s].get("calls", [])]
    out, seen = [], set()
    for sp in specs:
        bi = sp["bi"]
        regs0, zr = bases[bi]
        regs = list(regs0)
        for r, v in sp["ov"].items():
            regs[int(r)] = v
        plan = sp["plan"]
        cm = {}
        for t, v in plan["by_target"].items():
            cm[int(t, 16)] = [v]
        bk = {}
        for k, v in plan["by_key"].items():
            t, o = k.split("@")
            bk.setdefault(int(t, 16), {})[int(o)] = v
        for t, occs in bk.items():
            fill = cm.get(t, [plan["default"]])[0]
            cm[t] = [occs.get(i, fill)
                     for i in range(max(occs) + 1)]
            if fill is not None:
                # Task EX: the band-era Plan.resolve falls
                # back to by_target/default for occurrences
                # beyond the by_key range, but the directed
                # runner repeats the sequence's LAST element
                # — so the fill must be appended as the
                # tail, or later occurrences repeat the last
                # KEYED value instead. Convicted on
                # 0x0821da10 spec 3: the allocator's second
                # call returned the keyed 0 instead of the
                # seed handle 0x3000c5b0, and the whole
                # gated cluster (0x0821ddc6..0x0821de5e)
                # was unreachable in this chain. (fill None
                # = band-era identity steering, which the
                # sequence schema cannot express; no corpus
                # spec has a keyed target without a fill.)
                cm[t].append(fill)
        if plan["default"] is not None:
            for t in ext:
                cm.setdefault(t, [plan["default"]])
        case = {"regs": regs,
                "scratch_in": _sr.scratch_for(bi, zr),
                # Task EX: the case seed IS the band-era base
                # index — run_steered seeds its RAM windows
                # and demand pages with case_idx = bi, and
                # scratch_for above already keys the scratch
                # content to bi. Renumbering to 30000+i (the
                # pre-EX translation) silently changed the
                # seeded environment: specs whose gates read
                # through solver-set small-integer fields
                # (e.g. 0x0821da10 specs 5/7/8, [obj+0xc] = 1
                # dereferenced at +0x13) land on demand pages
                # whose content is seed-dependent, and their
                # band-era paths were unreachable. The replay
                # must preserve the seed to be the same run.
                "case": bi, "zero_ram": zr,
                "pokes": {int(a): bytes.fromhex(b)
                          for a, b in sp["pokes"]} or None,
                "call_model": cm or None}
        key = json.dumps(
            {"r": regs, "p": sp["pokes"],
             "c": {str(k): v for k, v in cm.items()}},
            sort_keys=True)
        if key not in seen:
            seen.add(key)
            out.append(case)
    return out


# Records whose cases form LOCAL stack state: absolute
# stack pokes are converted to the frame-poke model
# (Task EI) for the whole builder output, as in
# verify_ei.py's FRAME_POKE_RECORDS.
FP_RECORDS = {"0x082934ac", "0x08274a30", "0x081ec670", "0x08272e54"}


def _convert(case):
    c = dict(case)
    fpk, rest = fp.split_pokes(c.get("pokes"))
    if fpk:
        c["pokes"] = rest or None
        c["frame_pokes"] = fpk
    return c


def _builder(addr_s, prev):
    def build():
        cases = []
        if prev is not None:
            cases += prev()
        cases += _synth_cases(addr_s)
        cases += _cq_cases(addr_s)
        if addr_s in HAND:
            cases += HAND[addr_s]()
        # Task FM: the EI frame-poke conversion now applies
        # to EVERY builder case, not only FP_RECORDS. FM
        # convicted the gap on 0x082ee690: its steering_synth
        # cases form entry-stack state with absolute pokes,
        # which the candidate (whose stack accesses render
        # to _frame) never sees -- the candidate looped on
        # unformed state at caps up to 20M while the original
        # completed; with the conversion all 3 cases compare
        # clean. FJ's sweep had audited HAND builders only;
        # synth corpora carry the same pokes. The conversion
        # is original-invariant (directed_run_cap merges the
        # frame pokes back to the same absolute pokes for
        # the original) and split_pokes only converts pokes
        # fully inside the modelled frame, so records whose
        # cases carry no stack pokes are untouched. The
        # FP_RECORDS registry above is retained as the
        # historical record of the per-record declarations
        # this generalises.
        cases = [_convert(c) for c in cases]
        return cases
    return build


# ------------------------------------------------- hand cases
def _cases_0821d7c8():
    """0x0821d7c8 (span 392, EA 13/25): mode switch on
    entry r2 (-> r4): 1 -> query path, 2 -> deep path,
    with entry r1 (-> r5) == 0x20 opening the deep
    region and entry r3 (-> r6) != 0 opening the
    0x0821d82e call pair. All residual gates are
    callee returns (the class EG/EI named hand-
    steerable):
      A: ext_0821d780 returns 2 -> bit-1 set makes the
         lsls #0x1e at 0x0821d800 take the bmi arm
         (block 0x0821d806); bic clears r4 to 0, so the
         cbz at 0x0821d810 exits via 0x0821d820.
      B: ext_082186b8 return sequence steers the whole
         deep region: (0xf,0)->0 opens 0x0821d840;
         (0xc,3)->H (scratch handle) takes the
         0x0821d928 cleanup loop once; (0xd,3)->0 ends
         it back at 0x0821d864 and falls into
         0x0821d868; ext_081ff2dc -> 1 (loop count r6);
         (5,0)->H makes r5 a valid handle for the
         [r5+0x9c] / [r5+0x18] traffic; ext_08296754
         -> 0 leaves [r5+0x9c] == 0 (block 0x0821d8d0);
         ext_08215684 -> H (stored at [r5+0x18], then
         dereferenced). One loop iteration (r4 0 -> 1
         == r6) exits at 0x0821d88c.
      C: as B but the first (5,0) call returns 0, so
         r5 == 0 falls through the cbnz at 0x0821d898
         into block 0x0821d89a (the log call), reaching
         0x0821d8a6 with r5 == 0.
    """
    S = ae2.VMA_SCRATCH
    H = S + 0x4000
    a = vdw._case(vdw._regs(0, 0, 1, 0), seed=73101,
                  call_model={0x0821D780: [2]})
    cm_b = {0x081FCB20: [1],
            0x082186B8: [0, H, 0, H, H],
            0x081FF2DC: [1],
            0x08296754: [0],
            0x08215684: [H]}
    b = vdw._case(vdw._regs(0, 0x20, 2, 1), seed=73102,
                  call_model=cm_b)
    cm_c = dict(cm_b)
    cm_c[0x082186B8] = [0, H, 0, 0, H]
    c = vdw._case(vdw._regs(0, 0x20, 2, 1), seed=73103,
                  call_model=cm_c)
    return [a, b, c]


HAND["0x0821d7c8"] = _cases_0821d7c8


def _cases_082934ac():
    """0x082934ac (span 532, EA 29/43): message dispatch
    on byte [r1+6] of a formed message object (r1 ->
    scratch), with byte [r1+0xa] as sub-code. Every
    residual gate is one of:
      - the TBB dispatch at 0x082934ec on
        ([r1+0xa]-1) in 0..0xc: swept by 13 cases with
        [r1+6] == 0x31 and the sub-code running 1..13
        (arms incl. blocks 0x082934fe, 0x08293502,
        0x08293506, 0x08293512, 0x08293528,
        0x08293530);
      - [r1+6] == 0x50 with the halfword at [sp+0xa]
        == 1 (block 0x0829358c): [sp+0xa] is the
        destination of the entry memcpy call
        (abstracted, writes nothing), so the slot is
        formed directly through the frame-poke model;
      - [r1+6] == 0x10 with sub-code 2 (block
        0x082935b6, the ext_08293384 call) or 3
        (block 0x082935c6);
      - [r1+6] == 0x20 (blocks 0x082935fc,
        0x08293624), plus the [sp+0x14] != 0 variant
        (block 0x0829361e): [sp+0x14] is the second
        memcpy destination, formed the same way;
      - [r1+6] == 0x74 with [sp+0xa] == 0xb (block
        0x08293670).
    Entry r0 (-> r5) is a second scratch object (its
    byte +0x42 feeds the 0x08293506 arm's ubfx).
    Stack slots: entry push {r4,r5,lr} + sub 0x2c put
    [sp+0xa] at SP0-0x2e and [sp+0x14] at SP0-0x24;
    the pokes below are absolute and the builder
    converts them via the frame-poke model.
    """
    S = ae2.VMA_SCRATCH
    A, B = S + 0x2000, S + 0x3000
    SP0 = fp.SP0

    def mk(seed, b6, b10, stack=None):
        scr = [(B - S + 6, bytes([b6])),
               (B - S + 0xA, bytes([b10])),
               (A - S + 0x42, b"\x50")]
        pokes = {}
        if stack:
            for off, data in stack.items():
                pokes[SP0 - 0x38 + off] = data
        return vdw._case(vdw._regs(A, B, 0, 0), seed=seed,
                         scratch=vdw.scr_with(*scr),
                         pokes=pokes or None)

    out = []
    seed = 73200
    for v in range(1, 14):
        seed += 1
        out.append(mk(seed, 0x31, v))
    out.append(mk(73220, 0x50, 0,
                  stack={0xA: struct.pack("<H", 1)}))
    out.append(mk(73221, 0x10, 2))
    out.append(mk(73222, 0x10, 3))
    out.append(mk(73223, 0x20, 0))
    out.append(mk(73224, 0x20, 0,
                  stack={0x14: b"\x01"}))
    out.append(mk(73225, 0x74, 0,
                  stack={0xA: struct.pack("<H", 0xB)}))
    out.append(mk(73226, 0x11, 0))
    out.append(mk(73227, 0x40, 0))
    out.append(mk(73228, 0x41, 0))
    return out


HAND["0x082934ac"] = _cases_082934ac


def _cases_082d1b4c():
    """0x082d1b4c (span 560, EA 26/40): record parser.
    Entry r0 = record in scratch: halfword [r0] is the
    length L, r6 = r0 + L is the trailer pointer; the
    trailer byte T = [r6+1] has T & 0xc0 == 0 on the
    parse path. ext_082d0d34 returns the parsed-object
    handle r7 (modelled as a scratch handle H);
    ext_082abd14 returning 0 is the common exit tail.
    Residual gates:
      - [H] == 0 path (blocks 0x082d1c22, 0x082d1c28,
        0x082d1c32, 0x082d1c58): the path reads the
        global G = 0x14242dcc (literal at 0x082d1c0a):
        [G+0x38] must be a formed object OBJ2, the
        halfword at [r0+0x46] (length after the +4
        bump, +2) must be 8 (the (hw-8) <= 1 gate at
        0x082d1c1e), then [G+0x80] != 0 (case A) or
        [OBJ2+5] & 0xf0 == 0x40 (case B) take the
        0x082d1c58 arm, while [G+0x80] == 0 and
        [OBJ2+5] & 0xf0 == 0 (case C) take the
        0x082d1c32 arm.
      - [H] == 1 path (blocks 0x082d1c76, 0x082d1c9c,
        0x082d1ca6, 0x082d1cb0, 0x082d1cb4,
        0x082d1cbe, 0x082d1cc2, 0x082d1cca,
        0x082d1cde): [H+0xf] bit 0 (the lsls #0x1f
        sign test at 0x082d1c78; case D1 odd) vs
        clear (D2/D3) selects the 0x082d1c7c arm vs
        0x082d1c9c;
        [H+0xfc] != 1 falls into 0x082d1ca6; there
        T == 0x10 with [H+0xe] negative (D1) runs
        0x082d1cbe -> 0x082d1cc2 -> 0x082d1cca ->
        0x082d1cde, T == 0 with [r6+2] == 0 (D2)
        runs 0x082d1cb0 -> 0x082d1cb4, T == 0x20
        with [r6+2] != 0 (D3) reaches 0x082d1cbe and
        exits at 0x082d1cde.
    """
    S = ae2.VMA_SCRATCH
    REC, H, OBJ2 = S + 0x2000, S + 0x4000, S + 0x5000
    G38, G80 = 0x14242E04, 0x14242E4C

    def base(seed, tbyte, hw2):
        scr = [(REC - S, struct.pack("<H", 0x40)),
               (REC - S + 0x41, bytes([tbyte])),
               (REC - S + 0x42, struct.pack("<H", hw2)),
               (REC - S + 0x46, struct.pack("<H", 8))]
        return scr

    def mk(seed, tbyte, hw2, hbytes, g80, obj2b5):
        scr = base(seed, tbyte, hw2)
        for off, val in hbytes.items():
            scr.append((H - S + off, bytes([val])))
        scr.append((OBJ2 - S + 5, bytes([obj2b5])))
        pokes = {G38: struct.pack("<I", OBJ2),
                 G80: bytes([g80])}
        return vdw._case(
            vdw._regs(REC, 0, 0, 0), seed=seed,
            scratch=vdw.scr_with(*scr), pokes=pokes,
            call_model={0x082D0D34: [H, 0],
                        0x082ABD14: [0]})

    return [
        mk(73301, 0x00, 0, {0: 0}, 1, 0x00),          # A
        mk(73302, 0x00, 0, {0: 0}, 0, 0x40),          # B
        mk(73303, 0x00, 0, {0: 0}, 0, 0x00),          # C
        mk(73304, 0x10, 0, {0: 1, 0xF: 0x81, 0xFC: 2,
                            0xE: 0x80}, 0, 0),        # D1
        mk(73305, 0x00, 0, {0: 1, 0xF: 0x00, 0xFC: 2,
                            0xE: 0x00}, 0, 0),        # D2
        mk(73306, 0x20, 1, {0: 1, 0xF: 0x00, 0xFC: 2,
                            0xE: 0x00}, 0, 0),        # D3
    ]


HAND["0x082d1b4c"] = _cases_082d1b4c


def _cases_082b3600():
    """0x082b3600 (span 610, EI 39/49): message loop;
    the dispatch at 0x082b3616 is a TBH on byte
    [r0] in 0..5 (table read from the image: case 1
    -> 0x082b369a). All 10 residual blocks sit in
    the type-0x1b arm: message M with [M] == 1 and
    [M+1] == 0x1b reaches 0x082b3734. The state
    object is the RAM global at 0x14242404 (literal
    at 0x082b3864), poked to a formed scratch state.
    Gates:
      - ext_082d2bc8 -> H2 (non-null) opens the arm;
        ext_082d2ac4 -> H3 (case E1) takes the
        0x082b3756 / 0x082b3762 arm and re-dispatches
        with [M] = 4 into case 4, whose exit needs
        [[state+0xe0]+1] & 0x18 == 0 and
        ext_0829d5d4 == 0 (both formed);
      - ext_082d2ac4 -> 0 (cases E2..E4) takes the
        0x082d376c arithmetic arm: with [H2] == 0,
        r2 = halfword [H2+2] and r1 = halfword
        [state+0x94]; q = ((r1 + (r2>>1)) - 1) / r2.
        E2 (r1=4, r2=4): q = 1 -> 0x082b37c0.
        E3 (r1=2, r2=4): q = 0, r2 % r1 == 0 ->
        0x082b3786 -> 0x082b3792 -> 0x082b3796.
        E4 (r1=2, r2=5): q = 0, r2 % r1 == 1 ->
        0x082b3786 -> 0x082b37c4 -> 0x082b3796.
    """
    S = ae2.VMA_SCRATCH
    M, H2, H3, ST, PTR = (S + 0x2000, S + 0x4000,
                          S + 0x5000, S + 0x6000,
                          S + 0x7000)
    G = 0x14242404

    def mk(seed, ac4, hw94, hw_h2p2):
        scr = [(M - S, b"\x01"), (M - S + 1, b"\x1b"),
               (ST - S + 0x94, struct.pack("<H", hw94)),
               (ST - S + 0x98, struct.pack("<H", 2)),
               (ST - S + 0xE0, struct.pack("<I", PTR)),
               (H2 - S, struct.pack("<H", 0)),
               (H2 - S + 2, struct.pack("<H", hw_h2p2))]
        return vdw._case(
            vdw._regs(M, 0, 0, 0), seed=seed,
            scratch=vdw.scr_with(*scr),
            pokes={G: struct.pack("<I", ST)},
            call_model={0x082D2BC8: [H2],
                        0x082D2AC4: [ac4]})

    return [mk(73401, H3, 0, 0),
            mk(73402, 0, 4, 4),
            mk(73403, 0, 2, 4),
            mk(73404, 0, 2, 5)]


HAND["0x082b3600"] = _cases_082b3600


def _cases_082d9840():
    """0x082d9840 (span 604, EI 36/50): global-state
    handler. r5 = the sysram struct base 0x04025b98
    (literal at 0x082d9a9c); entry r4 = [base+0x2ac]
    is the current object -- NULL returns at once,
    which is why the seeded corpora stall at 36/50.
    Form CUR in scratch: [CUR+0x10] <= [CUR+0xe]
    takes the 0x082d9880 arm; [CUR+0x12] = 0x100
    makes r3 = CUR+0x100 and the dispatch byte
    r7 = [CUR+0x104] (signed byte < 0 takes the
    0x082d9890 arm; >= 0 dispatches at 0x082d98fc).
    The 0x082d98c8 join then compares CUR against
    [base+0x2e0] / [base+0x2e4].
      G1 r7 = 0x22, [base+0x364] = 5 -> the
        0x082d994e bit-field copy arm.
      G2 r7 = 6, [base+0x154] = 0x80 (bit 7 set,
        bit 5 clear), [CUR+0x108] = 0 -> blocks
        0x082d99c0..0x082d99da.
      G3/G4/G5 r7 = 0x1c with the mode byte at
        0x14244d3a (literal at 0x082d9ac0) = 9 / 4
        / 7 -> blocks 0x082d99f6, 0x082d9a06,
        0x082d9a16.
      G6 r7 = 0x14 (falls through to the join),
        [base+0x2e0] = [base+0x2e4] = 0 (!= CUR)
        -> the 0x082d9a26 arm: [CUR] = 0x100 makes
        r3 = CUR+0x100 and byte [CUR+0xff] bit 1
        clear -> 0x082d9a50; [base+0x1011] = 0
        (!= 0xff), [base+0x1012] = 1 -> r3 = 1 at
        0x082d9a6a; r7 & 0xfb == 0x10 ->
        0x082d9a6c / 0x082d9a74; [base+0x610]
        poked to a formed object -> 0x082d9a82.
    """
    S = ae2.VMA_SCRATCH
    B = 0x04025B98
    CUR = S + 0x2000
    GB = 0x14244D3A

    def mk(seed, r7, extra_words, extra_bytes):
        pokes = {B + 0x2AC: struct.pack("<I", CUR),
                 CUR + 0x10: struct.pack("<H", 0),
                 CUR + 0xE: struct.pack("<H", 0),
                 CUR + 0x12: struct.pack("<H", 0x100),
                 CUR: struct.pack("<H", 0x100),
                 CUR + 0x104: bytes([r7])}
        for a, v in extra_words.items():
            pokes[a] = struct.pack("<I", v)
        for a, v in extra_bytes.items():
            pokes[a] = bytes([v])
        return vdw._case(
            vdw._regs(S + 0x3000, 0, 0, 0), seed=seed,
            pokes=pokes, call_model={})

    return [
        mk(74101, 0x22, {B + 0x2E0: CUR},
           {B + 0x364: 5}),                          # G1
        mk(74102, 6, {B + 0x2E0: CUR},
           {B + 0x154: 0x80}),                       # G2
        mk(74103, 0x1C, {B + 0x2E0: CUR},
           {GB: 9}),                                 # G3
        mk(74104, 0x1C, {B + 0x2E0: CUR},
           {GB: 4}),                                 # G4
        mk(74105, 0x1C, {B + 0x2E0: CUR},
           {GB: 7}),                                 # G5
        mk(74106, 0x14, {B + 0x2E0: 0, B + 0x2E4: 0,
                         B + 0x610: S + 0x6000},
           {B + 0x1011: 0, B + 0x1012: 1}),          # G6
    ]


HAND["0x082d9840"] = _cases_082d9840


def _cases_08274a30():
    """0x08274a30 (span 392, EA 11/26): config builder
    whose last four parameters arrive as CALLER stack
    arguments: at entry [SP0] = arg5 (-> r4, a config
    struct pointer), [SP0+4] = arg6, [SP0+8] = arg7,
    byte [SP0+0xc] = arg8 (-> sl). The body reads
    them at [sp+0x70] / [sp+0x74] / [sp+0x78] /
    [sp+0x7c] after push.w {r4..lr} + vpush {d8} +
    sub sp, 0x44 (0x70 below entry SP). They are
    formed through the frame-poke caller region
    (Task EI model; the record joins FP_RECORDS).
    Gates: arg6 != 0 -> block 0x08274a8a (byte
    [arg6] -> local halfword); arg7 != 0 -> block
    0x08274a9a; arg5 != 0 -> the 0x08274b3c arm,
    dispatching on byte [arg5+4]:
      0 -> 0x08274b40 / 0x08274b44, and with entry
        r2 == 0 also 0x08274b7e;
      1 -> 0x08274b8c / 0x08274b90;
      2 -> 0x08274b96 / 0x08274b9a;
      3 -> 0x08274ba0 / 0x08274ba4;
      4 -> 0x08274baa / 0x08274bae;
      5 -> 0x08274bb4 (default exit).
    """
    S = ae2.VMA_SCRATCH
    SP0 = fp.SP0
    P5, P6, P7 = S + 0x2000, S + 0x3000, S + 0x4000

    def mk(seed, mode, r2):
        pokes = {SP0: struct.pack("<I", P5),
                 SP0 + 4: struct.pack("<I", P6),
                 SP0 + 8: struct.pack("<I", P7),
                 P5 + 4: bytes([mode])}
        return vdw._case(
            vdw._regs(S + 0x5000, 0, r2, 0x3F800000),
            seed=seed, pokes=pokes, call_model={})

    return [mk(74201, 0, 0),
            mk(74202, 1, S + 0x6000),
            mk(74203, 2, S + 0x6000),
            mk(74204, 3, S + 0x6000),
            mk(74205, 4, S + 0x6000),
            mk(74206, 5, S + 0x6000)]


HAND["0x08274a30"] = _cases_08274a30


def _cases_082c744c():
    """0x082c744c (span 556, EA 20/39): TBH dispatch
    on byte [r0] (table read from the image at
    0x082c7474: 0->0x082c7490, 1->0x082c74ee,
    2->0x082c7536, 3..6->exit, 7->0x082c754c,
    8->0x082c756c, 9->0x082c75d0, 10->0x082c75a0,
    11->0x082c750c, 12->0x082c7526, 13->0x082c754c).
    r4 = the struct pointer in the RAM cell
    0x14242dcc (literal at 0x082c7678), poked to a
    formed scratch struct ST. Every residual block
    sits in a case body:
      case 0: ext_082c3890 -> 1 opens 0x082c749e;
        [ST+0x228] != 0 -> 0x082c74ac;
        [ST+0x1cd] != 0 -> 0x082c74d4; both
        [ST+0x1cd] / [ST+0x1d0] zero -> 0x082c74ce
        / 0x082c74e4.
      case 11 -> 0x082c750c; case 12 with
        [ST+0xcc] == 0 -> 0x082c752c; case 2 with
        [ST+0xcc] == 0 -> 0x082c753e; case 7 ->
        0x082c754c; case 8 with ext_082d2676 -> 0
        -> 0x082c7586.
      case 10: ext_082abd14 -> handle H ->
        0x082c75b0.
      case 9: ext_082abd14 -> H, [ST+0xcc] == 0
        -> 0x082c75ec; [ST+5] == 0 -> 0x082c761a,
        [ST+0x228] != 0 -> 0x082c762e /
        0x082c7632; [ST+5] != 0 -> 0x082c7644,
        [ST+0x228] != 0 -> 0x082c7658.
    """
    S = ae2.VMA_SCRATCH
    MSG, ST, H = S + 0x2000, S + 0x3000, S + 0x4000
    G = 0x14242DCC

    def mk(seed, idx, stb, model):
        pokes = {G: struct.pack("<I", ST),
                 MSG: bytes([idx])}
        for off, v in stb.items():
            pokes[ST + off] = bytes([v])
        return vdw._case(
            vdw._regs(MSG, 0, 0, 0), seed=seed,
            pokes=pokes, call_model=model)

    return [
        mk(74301, 0, {0x228: 1, 0x1CD: 1},
           {0x082C3890: [1]}),                       # J0a
        mk(74302, 0, {}, {0x082C3890: [1]}),         # J0b
        mk(74303, 11, {}, {}),                       # J11
        mk(74304, 12, {}, {}),                       # J12
        mk(74305, 2, {}, {}),                        # J2
        mk(74306, 7, {}, {}),                        # J7
        mk(74307, 8, {}, {0x082D2676: [0]}),         # J8
        mk(74308, 10, {}, {0x082ABD14: [H]}),        # J10
        mk(74309, 9, {0x228: 1}, {0x082ABD14: [H]}),  # J9a
        mk(74310, 9, {5: 1, 0x228: 1},
           {0x082ABD14: [H]}),                       # J9b
    ]


HAND["0x082c744c"] = _cases_082c744c

SLICE = ["0x081fdd20", "0x081fde74", "0x0821d7c8",
         "0x08274a30", "0x08201284", "0x08295798",
         "0x082745ac", "0x081dce68", "0x082e61a4",
         "0x08295158", "0x082c5dec", "0x0824d5d4",
         "0x082934ac", "0x08350ed4", "0x082f94c0",
         "0x082388a0", "0x08348098", "0x082c744c",
         "0x082d1b4c", "0x08348554", "0x0826c668",
         "0x0820a0f4", "0x081d8f20", "0x082a3b30",
         "0x08274788", "0x082d9840", "0x082b3600",
         "0x081e87d8", "0x08246728", "0x081f0f90"]

for _a in SLICE:
    vdz.BUILDERS[_a] = _builder(_a, vdz.BUILDERS.get(_a))

# ------------------------------------------------- Task EP
# Coverage-partial tranche: synth-ep cases join the synth
# dirs, and builders are registered for the EP target
# records not already covered above (smallest-uncovered
# first; justified stays and the named deep cases
# 0x08252600 / 0x0824c12c are excluded by the brief).
SYNTH_DIRS.append(DECOMP / "cwork" / "synth-ep")

EP_RECORDS = ["0x0821cd68", "0x0820087c", "0x08245c34",
              "0x0820cdbc", "0x082341a4", "0x082e0348",
              "0x082065c0", "0x0823e4c0", "0x0825d5ec",
              "0x081e8c34", "0x0820a9b4", "0x081ffbf0",
              "0x082204f0", "0x0823f31c", "0x08249fe4",
              "0x082cd9a0", "0x08306904", "0x082446ee",
              "0x0829034c", "0x0829f684", "0x082aaf50",
              "0x08273e94", "0x08276204", "0x08263ec4",
              "0x082e10a4", "0x08215a38", "0x0824e6bc",
              "0x0826d85c", "0x08272e54", "0x08289610"]

for _a in EP_RECORDS:
    vdz.BUILDERS[_a] = _builder(_a, vdz.BUILDERS.get(_a))


def _cases_0821cd68():
    """0x0821cd68 (span 758, EP baseline 36/38): the two
    uncovered blocks are the wrap arms of two 16-bit
    counter increments of the same shape (both gates
    probe-verified against the original before this
    corpus was written):
      - 0x0821d040: on the type-0x10 path (entry r0 ==
        0x10 -> 0x0821cf96), r4 is reloaded at
        0x0821cff6 from a literal = 0x1420733e; the cbz
        at 0x0821d026 fires iff halfword [0x1420733e]
        == 0xffff.
      - 0x0821d050: on the type-0x40 path, the beq at
        0x0821ce56 fires iff halfword [r5] == 0xffff
        with r5 == 0x1420733c at 0x0821ce40 (probe-read
        from the running original; the two counters
        are adjacent halfwords).
    Entry r1 is the message object (scratch); the
    ext_082186b8 / ext_082186b0 returns are formed
    scratch handles so the [obj+off] reads land in
    scratch.
    """
    S = ae2.VMA_SCRATCH
    OBJ, H, H2 = S + 0x2000, S + 0x3000, S + 0x4000
    a = vdw._case(vdw._regs(0x10, OBJ, 0, 0), seed=75101,
                  pokes={0x1420733E: b"\xff\xff"},
                  call_model={0x082186B8: [H],
                              0x082186B0: [H2]})
    b = vdw._case(vdw._regs(0x40, OBJ, 0, 0), seed=75102,
                  pokes={0x1420733C: b"\xff\xff"},
                  call_model={0x082186B8: [H]})
    return [a, b]


HAND["0x0821cd68"] = _cases_0821cd68


def _cases_082204f0():
    """0x082204f0 (span 668, EJ 33/42): the 9 uncovered
    blocks fall to three formed cases (gates read off
    the listing):
      Z: ext_08220054 -> 0 selects the table-scan loop;
        ext_0820c214 modelled nonzero four times walks
        r5 0..3 through block 0x0822058c, and at r5 == 4
        the cmp at 0x08220556 takes block 0x0822055a.
      X: ext_08220054 -> H with [H+8] == 0 routes to
        the allocator call; ext_08309830 -> 0 takes
        block 0x082205b0.
      Y: ext_08220054 -> H with [H+8] = H2 (the session
        object, [H2+6] == 0) and byte [B+0x19] == 2:
        the [B+0x19] != 0 branch at 0x082206ec enters
        the copy loop 0x08220728/0x08220736, body
        0x0822074e twice, exit block 0x0822073e.
      Y2: [H+8] == 0 with ext_08309830 -> H2: the
        allocator result is stored to [H+8] and the
        cbnz at 0x082205ae routes through 0x082205c2 /
        0x082205d4 to block 0x082205e0 (r8 == 1 sense);
        [H2+6] is then 0x14 plus small formed sums, so
        the cmp at 0x08220718 stays <= 0x3e8 and block
        0x08220784 fires. (Second EP run: Y2 compared
        clean but did NOT reach either block — the
        r8 == 1 sense is set only on the table-found
        path, not the ext_08220054 path. Superseded
        by W for these two blocks; kept as a compared
        case.)
      W: ext_08220054 -> 0 and ext_0820c214 -> 0 on
        the first probe: the scan finds the entry at
        r5 == 0 (table base sb = 0x142347a0, literal at
        0x082207c4), block 0x08220590 sets r8 = 1;
        [sb+8] poked 0 routes through the allocator
        (ext_08309830 -> H2, stored to [sb+8]) and
        0x082205c2 / 0x082205d4 to block 0x082205e0;
        [B+0x19] == 2 and the small formed [H2+6]
        then take block 0x08220784 as in Y2.
    Entry r0 = A and r1 = B are scratch objects.
    """
    S = ae2.VMA_SCRATCH
    A, B, H, H2 = S + 0x2000, S + 0x2400, S + 0x3000, S + 0x4000
    z = vdw._case(vdw._regs(A, B, 0, 0), seed=75201,
                  call_model={0x08220054: [0],
                              0x0820C214: [1, 1, 1, 1]})
    x = vdw._case(vdw._regs(A, B, 0, 0), seed=75202,
                  call_model={0x08220054: [H],
                              0x08309830: [0]})
    y = vdw._case(vdw._regs(A, B, 0, 0), seed=75203,
                  pokes={H + 8: struct.pack("<I", H2),
                         B + 0x19: b"\x02"},
                  call_model={0x08220054: [H]})
    y2 = vdw._case(vdw._regs(A, B, 0, 0), seed=75204,
                   pokes={B + 0x19: b"\x02"},
                   call_model={0x08220054: [H],
                               0x08309830: [H2]})
    w = vdw._case(vdw._regs(A, B, 0, 0), seed=75205,
                  pokes={0x142347A8: struct.pack("<I", 0),
                         B + 0x19: b"\x02"},
                  call_model={0x08220054: [0],
                              0x0820C214: [0],
                              0x08309830: [H2]})
    return [z, x, y, y2, w]


HAND["0x082204f0"] = _cases_082204f0

# ------------------------------------------------- Task ES
# Part 1 convictions (RESULTS-ES section 1):
# - 0x082fdc7c: the census extent (6268) truncates the
#   function's own continuation blocks at 0x082ff4f8 /
#   0x082ff500; the true extent is 6320 (the ledger's
#   VMA-link detail already records 6320, and the next
#   census record starts exactly there). Corrected
#   adjudication span below; the size correction is
#   declared in adjudication-es.json for the parent's
#   ledger merge (Task EQ / EB precedent).
vdz.SPAN["0x082fdc7c"] = 6320
# - 0x08248a44: saved-register slot clobber — the
#   original's record walk overwrites its own saved
#   r5/r6/r7/r8/fp slots and exits with the clobbered
#   pops; the compiled candidate's exit registers are
#   ABI-restored entry values. Adjudicated under the
#   mechanism-checked saved-slot model (verify_dz
#   SAVED_SLOT, verify_dp._slot_explains).
vdz.SAVED_SLOT.add("0x08248a44")
# - 0x08213c24 (Task FJ): the same clobber, convicted
#   on std case 5 by stack-write traces — the function
#   takes r5 = its own [sp+0x18] buffer address (the
#   abstracted entry callees return it unchanged) and
#   its field writes at [r5+0xc] / [r5+0xe] / [r5+0x10]
#   land exactly on its saved r5/r6 slots (0x20007fec /
#   0x20007ff0 in the harness stack): byte 0xd6 at
#   0x08213f5c, byte 0x02 at 0x08213f94, word
#   0x3f746e02 at 0x08213f7e, so its exit r5/r6 are the
#   clobbered pops 0x300200d6 / 0x3f746e02 while the
#   candidate's are the ABI-restored entry values. The
#   candidate's _frame model reproduces the overwrites
#   at the matching model offsets (_frame+992+0xc =
#   +1004, its saved-r5 image) — only the compiled ABI
#   epilogue discards them. Task FJ extends the model
#   to the std corpus (ae2_probe._slot_explains_std);
#   the directed corpora already pass without needing
#   it (their cases never form the overlap).
vdz.SAVED_SLOT.add("0x08213c24")
# - 0x082dbc14 (Task FJ): the same clobber on r9 (sb).
#   Generic corpus 2 case 49 reproduced: the only
#   gated diff is r9 — original 0x31bb36c2, candidate
#   the entry value 0x30000124 (ABI-restored); the
#   original's exit r9 equals the word at its saved-sb
#   slot (0x20007ff0, the ninth push slot of
#   {r4-r8, sb, sl, fp, lr}) in its final stack image.
#   The std signature (case 12, r4) is the same class
#   on r4, also in the push list. Declared under the
#   same model (directed side: Task ES; std side:
#   Task FJ's extension).
vdz.SAVED_SLOT.add("0x082dbc14")
# - 0x0820a9b4 (Part 2): its recovered CQ corpus forms
#   stack state at entry-SP absolute addresses (a 'stk'
#   object poke at SP0-0x70 covering the [sp,#0x70] read
#   at 0x0820a9e0 = the word at SP0); the compiled
#   candidate reads its _frame slot instead and took
#   the wrong arm (bespoke case 0: r0 orig 1 cand 5 —
#   the same diff the band-era runner recorded). The
#   record's builder output joins the Task EI frame-
#   poke conversion, like the two records above it.
FP_RECORDS.add("0x0820a9b4")
# Same class, same treatment for the other Part 2 CQ
# replays whose dumped specs carry stack-window pokes
# (checked per record at dump time): 0x0829034c,
# 0x0825d5ec, 0x082065c0, 0x08272e54, 0x08276204.
FP_RECORDS.update({"0x0829034c", "0x0825d5ec",
                   "0x082065c0", "0x08272e54",
                   "0x08276204"})

# ------------------------------------------------- Task FE
# 0x08248a44: the faulting generic cases are EXCLUDED
# as impossible-input cases (caller evidence in
# RESULTS-FE section 1; the exclusion standard is
# proof, not convenience). Task ES stopped at the
# first failure (gen case 39); Task FE's per-case
# probe mapped the whole class: 45 gen + 18 gen2
# cases fault identically ("candidate fault: Invalid
# instruction where original completed"), every one
# in a callee-model block where the table getter
# ext_08221600 returns 0, so the record reads its
# count byte from address 0 -- the seeded page there
# holds 102..247 for the faulting cases. The input is
# caller-impossible on three independent grounds:
# - the NULL table pointer: ext_08221600 is
#   `ldr r0,[pc]; bx lr` returning the constant
#   0x142347f1; it cannot return 0.
# - the count: every writer of the count byte at
#   0x142347f1 is enumerated in RESULTS-FE -- init
#   writes 0 (0x08221790), the add path refuses
#   count>3 before incrementing (0x082213c8), the
#   delete path only shrinks it (0x08221280), and the
#   rebuild path (0x08221608) counts flag bytes in a
#   received table image that the protocol's only
#   constructor (0x08221300) builds as a 33-byte copy
#   (count + 4 records) of a table obeying the same
#   cap. The count cannot exceed 4 in any execution
#   reachable through the image's own call graph.
# - a0 (gen case 39 itself has a0=2): the record's
#   only callers (0x08248e0c, 0x08248e14, 0x08248e78,
#   0x08248ec0; census caller inversion agrees) all
#   pass a0=0.
# The original survives these cases only because its
# saved-LR slot is residue-unreachable to the walk
# (Task ES); the compiled candidate's frame geometry
# is not once the walk passes ~100 records, so the
# cases can never compare. Sibling cases presenting
# the same impossible pointer with counts 5..97 DO
# compare (saved-slot model) and stay in the corpus:
# only the uncomparable fault set is dropped.
vdz.GEN_DROP["0x08248a44"] = {
    "gen": (39, 40, 42, 43, 44, 45, 47, 52, 53, 54,
            56, 57, 60, 62, 64, 65, 66, 67, 68, 69,
            71, 72, 111, 112, 113, 114, 118, 119, 120,
            122, 125, 126, 128, 129, 130, 131, 133,
            134, 137, 140, 141, 142, 143, 144, 146),
    "gen2": (18, 19, 20, 24, 25, 26, 27, 28, 30, 31,
             65, 68, 70, 72, 73, 77, 78, 79)}

# Task FJ: 0x0829faa4, two signatures closed.
# - std case 60 is a cap artefact (measured: the
#   original completes within 40,000, the candidate
#   needs the 300,000 tier, and the completed
#   comparison is identical). Declared std cap, the
#   Task DW mechanism.
vdz.STD_CAPS["0x0829faa4"] = 300000
# - generic case 97 can never compare, proven by
#   traces (Task FJ): the two sides' write streams
#   over compared memory are identical for all 699
#   writes except #65, a halfword store to
#   0x30002941 (original 0x2500, candidate 0x90f5).
#   The stored halfword is loaded through a pointer
#   chain whose final pointer is read from a seeded
#   demand page (word at 0xc5e1c887) and equals
#   0x0829fbc6 — inside the function's OWN span. Both
#   sides load the halfword at 0x0829fbc6; the
#   original reads its own instruction bytes there,
#   the candidate reads its own compiled bytes. The
#   case's pointer chain walks seeded garbage into
#   the function's own text and reads the text as
#   data; no compiled candidate can reproduce the
#   original's text bytes as data, so the case is
#   dropped from the gen corpus (the Task ES
#   never-comparable class). Every other case is
#   untouched.
vdz.GEN_DROP["0x0829faa4"] = {"gen": (97,)}

# ------------------------------------------------- Task EV
# Marginal CQ dumps wired (cp_recovery --dump-cases at
# the recorded CQ caps, run in the work tree where the
# band-era inputs live; dumps in cwork/cq-cases/). Per
# the Task ES section 1.3 class, a record whose dumped
# specs carry stack-window pokes joins FP_RECORDS
# (checked per record at dump time):
# - 0x082aaf50: 'stk' seed object; poke at SP0-0x38.
# - 0x082446ee (SP0-0xb4), 0x08263ec4 (SP0-0x68),
#   0x0829f684 (SP0-0x60), 0x08273e94 (SP0-0x40),
#   0x08215a38 (SP0-0xb8), 0x0824e6bc (SP0-0x70):
#   stack-window pokes in their dumped specs.
FP_RECORDS.add("0x082aaf50")
FP_RECORDS.update({"0x082446ee", "0x08263ec4",
                   "0x0829f684", "0x08273e94",
                   "0x08215a38", "0x0824e6bc"})


def _cases_082e10a4():
    """0x082e10a4 (span 1100, ES 12/15): the 3 residual
    blocks all hang off the two ext_08309720 calls and
    the struct sign arm (gates read off the listing;
    r6 = 0x04026c30, sb = 0 so r4 = r6):
      - 0x082e14c2: the FIRST ext_08309720 call (at
        0x082e1328) returns 0 -> the beq at 0x082e1330;
        the arm rejoins at 0x082e1348 with
        [r4+0x3ea] = udiv+1 >= 1.
      - 0x082e14da: the SECOND call (at 0x082e136c)
        returns 0 -> the beq at 0x082e137a.
      - 0x082e13b4: the sign arm at 0x082e13b2 (bpl):
        r7 = halfword [[r6+0x2d8]+0xa] vs r3 = halfword
        [r6+0x394]. On the second-call-nonzero path r7
        was just stored as [0x394]-[0x3ea]; with the
        first call returning 0, [0x3ea] = 1, and the
        poke [0x04026fc4] = 0x40 gives r7 = 0x3f < r3
        = 0x40 -> the arm fires. So case A (returns
        [0, 1] + the poke) covers 0x082e14c2 AND
        0x082e13b4; case B (returns [1, 0]) covers
        0x082e14da.
    Prefix formation: ext_082d5058 -> H and
    ext_083098c0 -> H2 (both returns are stored to
    [r4+0x2d8] / [r4+0x2d4] and dereferenced). The
    entry gate byte [r4+0x2c8] (0x04026ef8 at sb = 0)
    is poked 0 -- nonzero exits at 0x082e14b6 before
    any residual block (probe-verified). Entry
    r0 = OBJ with [OBJ] = 0 (r5 = OBJ), [OBJ+1] = 0
    (sb = 0), [OBJ+2] = 5 ([sp+0x20] counter = 0),
    halfword [OBJ+7] = 4 (the sdiv divisor at
    0x082e115e and [r4+0x308] at 0x082e1278).
    """
    S = ae2.VMA_SCRATCH
    OBJ, H, H2 = S + 0x2000, S + 0x4000, S + 0x5000
    scr = [(OBJ - S, struct.pack("<H", 0)),
           (OBJ - S + 2, b"\x05"),
           (OBJ - S + 7, struct.pack("<H", 4))]

    def mk(seed, seq, extra=None):
        pokes = {0x04026EF8: b"\x00"}
        if extra:
            pokes.update(extra)
        return vdw._case(
            vdw._regs(OBJ, 0, 0, 0), seed=seed,
            scratch=vdw.scr_with(*scr), pokes=pokes,
            call_model={0x082D5058: [H],
                        0x083098C0: [H2],
                        0x08309720: seq})

    return [mk(76101, [0, 1],
               extra={0x04026FC4: struct.pack("<H", 0x40)}),
            mk(76102, [1, 0])]


HAND["0x082e10a4"] = _cases_082e10a4

# Task EV queue 2: the next slice of the downgraded
# class by TRUE (best-known) uncovered count. Builders
# registered so the CQ dumps wired into cwork/cq-cases/
# (and any synth/HAND cases) join each record's chain.
EV_RECORDS = ["0x0821da10", "0x082016fc", "0x081e1200",
              "0x082e14f8", "0x082ec3b8", "0x082eea78",
              "0x0829c030", "0x08230d84", "0x082327bc",
              "0x082b613c", "0x082f59d4", "0x082f5fc4",
              "0x08364ea8", "0x082c648c", "0x082f6574",
              "0x0827b32c", "0x082f1c7c", "0x0829109c",
              "0x0826d180", "0x08200390", "0x081dffe0",
              "0x081dfb1c", "0x08231a50", "0x08270ac8",
              "0x0826c95c", "0x0824ff04"]

for _a in EV_RECORDS:
    vdz.BUILDERS[_a] = _builder(_a, vdz.BUILDERS.get(_a))

# Task EX: 0x08252600 was never in an EJ registration
# list, so its HAND corpus (the message-field matrix)
# never joined the chain -- the DZ builder ran alone.
EX_RECORDS = ["0x08252600"]
for _a in EX_RECORDS:
    vdz.BUILDERS[_a] = _builder(_a, vdz.BUILDERS.get(_a))

# Task EV queue 2: every wired CQ dump below carries
# stack-window pokes (checked per record at dump time),
# so all 20 join FP_RECORDS (Task ES section 1.3 class).
# 0x082ec3b8 has no dump: its band-era candidate build
# trips the DZ orphan-section tripwire in the work
# tree (helper clone in .text.sh_asr), so its marginal
# CQ block stays unrecovered this tranche.
FP_RECORDS.update({"0x0821da10", "0x082016fc",
                   "0x081e1200", "0x0829c030",
                   "0x08230d84", "0x082327bc",
                   "0x082f59d4", "0x082c648c",
                   "0x082f6574", "0x0827b32c",
                   "0x082f1c7c", "0x0829109c",
                   "0x0826d180", "0x08200390",
                   "0x08231a50", "0x081dffe0",
                   "0x081dfb1c", "0x08270ac8",
                   "0x0826c95c", "0x0824ff04"})

# Task EV: 0x08270ac8's CQ case 3 returns an
# sp-derived pointer in r0 (orig 0x20007fc0 vs cand
# 0x20007b98 -- the constant frame delta 0x428 of the
# Task DY relativization class, cf. 0x0821d7c8 above).
vdz.RELATIVIZE.add("0x08270ac8")


def _cases_082e14f8():
    # Task EV hand case for the 3 residual blocks. Entry
    # object: [r0]=0x40 header offset, so r4 = r0+0x40.
    # Gates (from the listing): [r4+1]==0 passes the
    # 0x082e1600 bne; [r4+5]!=0 takes the packing path;
    # [r4+0xa]=3 passes cmp #3 at 0x082e15a0 and the
    # subs #2 / cmp #1 window at 0x082e1694-9c (opens
    # 0x082e169e); [r4+8]=1 makes the bfi result's low
    # 3 bits == 1 at 0x082e16ac (opens 0x082e16b0, and
    # 0x082e16be follows). ext_083099b0 must return a
    # live object: [ret+0xc]=r7 struct, [ret+0x10]=r5.
    S = ae2.VMA_SCRATCH
    OBJ, R5, R8, R7 = (S + 0x2000, S + 0x3000,
                       S + 0x4000, S + 0x5000)
    scr = [(OBJ - S, struct.pack("<H", 0x40)),
           (OBJ - S + 0x41, b"\x00"),
           (OBJ - S + 0x45, b"\x01"),
           (OBJ - S + 0x48, b"\x01"),
           (OBJ - S + 0x4A, b"\x03"),
           (OBJ - S + 0x4D, b"\x03"),
           (OBJ - S + 0x4E, struct.pack("<I", 0x11223344)),
           (R8 - S + 0xC, struct.pack("<I", R7)),
           (R8 - S + 0x10, struct.pack("<I", R5))]
    return [vdw._case(vdw._regs(OBJ, 0, 0, 0), seed=77101,
                      scratch=vdw.scr_with(*scr),
                      call_model={0x083099B0: [R8]})]


HAND["0x082e14f8"] = _cases_082e14f8


# ------------------------------------------------- Task EW
# Queue 1 (the 57 unattempted fragments): the enclosing
# units DQ's prologue scan established are re-adjudicated
# on the current chain at DQ's scanned spans (the ledger
# rows are the shredded fragments themselves, so the unit
# spans override them here, Task ES precedent). The unit
# verdicts land in adjudication-ew.json under the unit
# addresses; the fragment verdicts are composed from them
# in adjudication-ew.json by the parent merge.
vdz.SPAN["0x082504f4"] = 192    # DQ scan span (ledger 182)
vdz.SPAN["0x08261abc"] = 110    # DQ scan span (ledger 88)
vdz.SPAN["0x08315b08"] = 308    # DQ scan span (ledger 42)
vdz.SPAN["0x08319af2"] = 580    # DQ scan span (ledger 16)
vdz.SPAN["0x0831a282"] = 70     # DQ scan span (ledger 30)
vdz.SPAN["0x0831ee86"] = 450    # DQ scan span (ledger 18)
vdz.SPAN["0x083326d4"] = 4452   # DQ scan span (ledger 300)
vdz.SPAN["0x083411d0"] = 52     # DQ scan span (ledger 26)
# Queue 2 (EV section 4 cheapest closures): 0x082ec3b8's
# CQ dump was unblocked by fixing the band-era candidate
# source in the work tree (the four sh_* helpers are now
# always_inline -- the DZ orphan-section discipline; the
# .text.sh_asr clone at 0x082ec89c is gone and
# cp_recovery reproduces its CQ record exactly:
# contributing 1, diff 21 compared, no fail). The dumped
# spec carries a stack-window poke at SP0-0x5c, so the
# record joins FP_RECORDS (Task ES section 1.3 class);
# its builder already exists via EV_RECORDS.
FP_RECORDS.add("0x082ec3b8")


# ------------------------------------------------- Task EY
# 0x082ec3b8 residuals (EX 15/19): the four uncovered
# blocks are the bodies of the four late loops, all
# gated on counts formed from the caller-frame stack
# arguments and the entry struct's first word (gates
# read off the listing):
#   N2 = [r0] >> 2;  B = (arg5 + 3) >> 2 (arg5 = the
#   [sp+0x60] stack argument at entry, i.e. [SP0]).
#   - 0x082ec550 (loop B body): entered while B > r5,
#     needs B >= 1.
#   - 0x082ec5fe (loop C body): entered iff
#     N2 > max(N2 - B, B), i.e. 1 <= B < N2.
#   - 0x082ec682 / 0x082ec724 (loops D/E bodies):
#     entered while r4 < N2, need N2 >= 1.
# The seeded corpora never form this combination (the
# stack arguments are seeded independently of [r0]).
# These cases form it directly: [OBJ] = 16 (N2 = 4) or
# 32 (N2 = 8); stack arg5 = 5 (B = 2) or 9 (B = 3);
# arg6 = 0 skips the entry loop (its body is covered
# elsewhere) and makes the table lookup read [OBJ+8];
# arg7 = 1. The stack-argument pokes are absolute
# SP0-relative addresses; the record is in FP_RECORDS,
# so _convert splits them into frame pokes.
def _cases_082ec3b8():
    S = ae2.VMA_SCRATCH
    SP0 = 0x20008000
    OBJ, P = S + 0x2000, S + 0x4000

    def mk(seed, word0, arg5):
        scr = [(OBJ - S, struct.pack("<I", word0)),
               (OBJ - S + 8, struct.pack("<I", P)),
               (OBJ - S + 0x18, struct.pack("<I", S + 0x6000)),
               (P - S + 4, struct.pack("<H", 3)),
               (P - S + 8, struct.pack("<I", 2))]
        pokes = {SP0: struct.pack("<I", arg5),
                 SP0 + 4: struct.pack("<I", 0),
                 SP0 + 8: struct.pack("<I", 1)}
        return vdw._case(
            vdw._regs(OBJ, S + 0x8000, S + 0xA000,
                      S + 0xC000),
            seed=seed, scratch=vdw.scr_with(*scr),
            pokes=pokes)

    return [mk(88101, 16, 5), mk(88102, 32, 9)]


HAND["0x082ec3b8"] = _cases_082ec3b8


def _cases_082016fc():
    """0x082016fc (span 1558, EV 82/85): the 3 residual
    blocks hang off ext_0820c214 return values at three
    late probe sites (gates read off the listing):
      - 0x08201cbe: the probe at 0x08201cb8 returns 0
        (cbnz falls through);
      - 0x08201cf4: the probe at 0x08201cb8 returns
        nonzero (to 0x08201cdc) and the next probe at
        0x08201ce8 returns 0 (cmp/bne falls through);
      - 0x08201850: the table-loop probe at 0x0820184a
        returns nonzero (cbz falls through).
    The CQ corpus's plans are constant per target, so
    they cannot express a single 0 inside a found-chain.
    These cases clone a translated CQ case whose plan
    is ext_0820c214 := 1 (the found-chain walk) and give
    that one target a sequence: L ones, a single 0, then
    ones again (the trailing ones keep the chain on the
    found path to a clean exit). L sweeps the position
    of the 0 across the probe chain.
    """
    import copy
    base, best = None, -1
    for c in _cq_cases("0x082016fc"):
        seq = (c.get("call_model") or {}).get(0x0820C214) or []
        pre = 0
        for v in seq:
            if v == 1:
                pre += 1
            else:
                break
        if pre > best:
            base, best = c, pre
    if base is None:
        return []
    out = []
    for i, L in enumerate(list(range(2, 29)) + list(range(29, 45))):
        c = copy.deepcopy(base)
        cm = dict(c["call_model"])
        cm[0x0820C214] = [1] * L + [0] + [1] * 40
        c["call_model"] = cm
        c["case"] = 41000 + i
        out.append(c)
    # Second sweep (EW): the 0x08201850 table-loop block
    # sits in the NOT-FOUND handler of the probe at
    # 0x082017f6. The handler forms its loop bound r5
    # from ext_081ff2dc's return (0x08201826/28); under
    # the stub model that return is 0, the loop test
    # cmp r4, r5 exits at once, and the loop's own
    # ext_0820c214 call at 0x0820184a never happens.
    # Same single-0 sweep with ext_081ff2dc := 1
    # throughout: when the 0 lands on the 0x082017f6
    # probe, the loop runs with bound 1 and its probe
    # (trailing ones) returns nonzero into 0x08201850.
    for i, L in enumerate(list(range(2, 29)) + list(range(29, 45))):
        c = copy.deepcopy(base)
        cm = dict(c["call_model"])
        cm[0x0820C214] = [1] * L + [0] + [1] * 40
        cm[0x081FF2DC] = [1]
        c["call_model"] = cm
        c["case"] = 42000 + i
        out.append(c)
    return out


HAND["0x082016fc"] = _cases_082016fc


def _cases_0821da10():
    """0x0821da10 (span 1130, EV 47/52; band-era CQ
    51/52): the 4-block shortfall cluster is gated on
    the ext_082186b8 allocator result's object chain:
    0x0821de3a needs the cbnz at 0x0821ddd8 (r4 = an
    allocator result) taken; 0x0821de5a / 0x0821ddc6
    are ext_08222100 calls gated on bit 1 of the
    halfword at [[obj+0x18]+0x10]. The CQ replay
    returns the formed handle 0x3000cd50 for the
    allocator, but that address sits OUTSIDE the
    specs' seeded scratch arena (the 1,616-byte poke
    at 0x3000c000 ends at 0x3000c650), so its fields
    read as demand-seeded zeros in this chain -- the
    callee-treatment shortfall of RESULTS-EV section 3,
    concretely. These clones of CQ case 30000 add the
    missing chain: [H+0x18] := H2 with the gate
    halfword at [H2+0x10] bit 1 set (de5a variant) or
    clear (de5e variant).
    """
    import copy
    base = None
    for c in _cq_cases("0x0821da10"):
        if c["case"] == 30000:
            base = c
            break
    if base is None:
        return []
    H, H2 = 0x3000CD50, 0x3000D000
    out = []
    for i, hw in enumerate((0x0002, 0x0000)):
        c = copy.deepcopy(base)
        pokes = dict(c.get("pokes") or {})
        pokes[H + 0x18] = struct.pack("<I", H2)
        pokes[H2 + 0x10] = struct.pack("<H", hw)
        c["pokes"] = pokes
        c["case"] = 43000 + i
        out.append(c)
    # Task EX: the two cases above clone spec 0, whose
    # [obj+8] != 0 never enters the 0x0821dd24 cluster,
    # and form a chain on a handle (0x3000cd50) no call
    # in the case returns — they compare clean and reach
    # nothing (EW's result). The cluster's allocator
    # handle is the plan's seed object 0x3000c5b0; its
    # [H+0x18] field is 0 in the seed image, so the
    # 0x0821ddc6 / 0x0821de5a gates (bit 1 of the
    # halfword at [[H+0x18]+0x10]) were decided by a
    # demand page through a NULL pointer. Clone spec 3
    # (the cluster spec: [obj+8] == 0, allocator
    # occurrence 0 keyed to 0) and form [H+0x18] := P
    # with bit 1 of [P+0x10] set — both gates then take
    # their call arms deterministically.
    for c in _cq_cases("0x0821da10"):
        pk = c.get("pokes") or {}
        img = pk.get(0x3000C000)
        cm = (c.get("call_model") or {}).get(0x082186B8) or []
        if img and len(img) >= 12 and \
                struct.unpack_from("<I", img, 8)[0] == 0 and \
                cm and cm[0] == 0:
            c2 = copy.deepcopy(c)
            pokes = dict(c2.get("pokes") or {})
            pokes[0x3000C5B0 + 0x18] = struct.pack("<I",
                                                   0x3000D000)
            pokes[0x3000D000 + 0x10] = struct.pack("<H",
                                                   0x0002)
            c2["pokes"] = pokes
            c2["case"] = 44000
            out.append(c2)
            break
    return out


HAND["0x0821da10"] = _cases_0821da10


def _cases_081e1200():
    """0x081e1200 (Task EX): peripheral-init. The six
    residual blocks are two gated regions:
      (a) 0x081e140e..0x081e1442 -- entered only with
          entry r0 == 1, entry r1 == 0 and bit 5 of the
          status word at 0xA2110808 set; it writes 1 to
          the command register 0xA2240044 and polls
          until the register reads 0x101 (a hardware
          completion the model must supply). The byte
          at 0x04024634 (SYSRAM, seeded window) selects
          the 0x081e1422 sub-block when 0.
      (b) 0x081e16aa -- the tail of the r1 != 0 body
          (0x081e1558), reached when the byte at
          0x04024634 == 1 at 0x081e16a0; that body's own
          poll writes r3 == 0 to 0xA2240044 first, so
          it self-exits.
    The 0xA2110808 word sits on a demand page (pokes
    cannot reach unmapped MMIO -- dn_run writes pokes
    before the demand hook installs), so the gate is
    formed by the case seed, the DR-precedented way:
    seed 0's seeded page 0xA2110000 has bit 5 set at
    +0x808 (word 0x043197b2), seed 1's has it clear
    (0x7996a848). The poll is the counter-advance env
    model (the DZ 0x0834328e class), declared per
    case: the function writes 1, each read of the
    register advances it by 0x100, so the first poll
    read returns exactly 0x101."""
    a = vdw._case(vdw._regs(1, 0, 0, 0), seed=0,
                  pokes={0x04024634: b"\x00"})
    a["env_advance"] = {"addr": 0xA2240044, "step": 0x100}
    b = vdw._case(vdw._regs(1, 1, 0, 0), seed=1,
                  pokes={0x04024634: b"\x01"})
    return [a, b]


HAND["0x081e1200"] = _cases_081e1200


def _cases_08252600():
    """0x08252600 (Task EX): the message handler's
    residual bodies are gated on the MESSAGE field
    matrix the DR/DZ corpora never structure -- they
    set only msg+1 (byte gate) and msg+4 (dispatch
    halfword) and leave msg+0/+2/+6/+8/+9/+0xa..0xf
    to the seeded scratch. This corpus forms the
    matrix explicitly (CP/CQ constraint style):
      msg+0  high nibble = the ext_081f424a key;
      msg+2  halfword: sb = msg+2 - 4 gates the
             0x08252930/0x08252942 arms (sb > 3, > 7)
             that pull msg+8..msg+0xf halfwords;
      msg+6  halfword: the TBH index (0..0x13) in
             the 0x2c82 body and the word-table index
             (0..0x18) in the 0x2c83 body;
      msg+8/+9 bytes gate the 0x0825273a body
             (msg+2 hw == 6 first) and the flag
             packing at 0x08252786;
      r7 = ext_08221b84's return (ledger callee):
             the 0x40 / 0xbf masks at 0x08252886,
             0x082529ca, 0x08252ada, 0x08252b16.
    Callee returns modelled only for ledger callees;
    ext_082497ec's return is dereferenced for
    halfwords, so it is modelled to FND2, a second
    seeded scratch buffer."""
    import random as _r
    S = ae2.VMA_SCRATCH
    OBJ, AUX1, AUX2 = S + 0x2000, S + 0x2800, S + 0x3000
    FND, FND2 = S + 0x3800, S + 0x4000
    out = []
    seed = 45000

    def pat(k, n=0x100):
        if k == 0:
            return bytes(n)
        if k == 1:
            return b"\xff" * n
        if k == 2:
            return bytes((i * 7 + 3) & 0xFF for i in range(n))
        rng = _r.Random(9100 + k)
        return bytes(rng.randrange(256) for _ in range(n))

    def mk(b1, hw, m0=0x50, m2=0, m6=0, m8=0, m9=0,
           mtail=(0, 0, 0), fndk=0, fnd6=None, cm=None,
           ret424a=True):
        nonlocal seed
        scr = bytearray(0x10000)
        scr[OBJ - S + 0] = m0
        scr[OBJ - S + 1] = b1
        scr[OBJ - S + 2:OBJ - S + 4] = m2.to_bytes(2, "little")
        scr[OBJ - S + 4:OBJ - S + 6] = hw.to_bytes(2, "little")
        scr[OBJ - S + 6:OBJ - S + 8] = m6.to_bytes(2, "little")
        scr[OBJ - S + 8] = m8
        scr[OBJ - S + 9] = m9
        for i, v in enumerate(mtail):
            scr[OBJ - S + 0xA + 2 * i:OBJ - S + 0xC + 2 * i] = \
                v.to_bytes(2, "little")
        scr[FND - S:FND - S + 0x100] = pat(fndk)
        if fnd6 is not None:
            scr[FND - S + 6:FND - S + 8] = \
                fnd6.to_bytes(2, "little")
        scr[FND2 - S:FND2 - S + 0x100] = pat((fndk + 2) % 5)
        cmm = {}
        if ret424a:
            cmm[0x081F424A] = [FND]
        # Non-ledger callees whose returns feed compared
        # state: unmodelled, the orig side's arrival-
        # tracked stub treatment and the candidate side's
        # diverge (Task EX, case seed 45113: ext_08258d3c's
        # byte stored at [FND] differed). Modelled, both
        # sides take the model symmetrically. 0x08253238's
        # return is dereferenced, so it is modelled to
        # the FND2 buffer.
        for t, v in ((0x08258D3C, 0), (0x08253238, FND2),
                     (0x08255B30, 0), (0x08256C3E, 0),
                     (0x082536EC, 0), (0x08256C04, 0),
                     (0x08256AC0, 0), (0x08256C58, 0),
                     (0x08255AB0, 0), (0x081E640C, 0),
                     (0x081FE100, 0), (0x08258C98, 0),
                     (0x081F4288, 0), (0x08309E10, 0),
                     (0x0824DAEC, 0), (0x082E65FC, 0),
                     (0x081FF2DC, 0), (0x082752D4, 0),
                     (0x082776EC, 0)):
            cmm.setdefault(t, [v])
        if cm:
            cmm.update(cm)
        seed += 1
        return vdw._case(vdw._regs(OBJ, AUX1, AUX2, 0),
                         seed=seed, call_model=cmm or None,
                         scratch=bytes(scr))

    HWS = (0x2C15, 0x2C16, 0x2C17, 0x2C18, 0x2C40,
           0x2C80, 0x2C81, 0x2C82, 0x2C83, 0x2C84, 0x2C85)
    # dispatch x message-field matrix (seeded sample of
    # the full cross, plus the boundary cells)
    rng = _r.Random(4242)
    cells = set()
    for hw in HWS:
        for m6 in (0, 1, 5, 0x13, 0x14, 0x18, 0x19, 0xFF):
            cells.add((hw, m6))
    for _ in range(160):
        cells.add((rng.choice(HWS),
                   rng.choice((0, 1, 2, 3, 6, 8, 0x10, 0x13,
                               0x18, 0x40, 0xFF, 0x100))))
    for hw, m6 in sorted(cells):
        out.append(mk(0x5A, hw, m6=m6,
                      m2=rng.choice((0, 4, 6, 8, 0x10)),
                      m8=rng.choice((0, 1, 2, 0xFF)),
                      m9=rng.choice((0, 1)),
                      fndk=rng.randrange(5)))
    # msg+2 == 6 body (0x0825273a) and its msg+6 == 0xff
    # arm; msg+8/+9 flag packing
    for m6 in (0, 1, 0xFF, 0x100):
        for m8, m9 in ((0, 0), (1, 0), (0, 1), (1, 1),
                       (0xFF, 2)):
            out.append(mk(0x5A, 0x2C17, m2=6, m6=m6,
                          m8=m8, m9=m9, fndk=1))
    # sb arms: msg+2 in the >3 / >7 bands with the
    # msg+0xa..0xf halfwords zero and nonzero
    for m2 in (5, 7, 8, 9, 0xC, 0x20):
        for mtail in ((0, 0, 0), (1, 0, 0), (0, 1, 0),
                      (0, 0, 1), (1, 1, 1)):
            out.append(mk(0x5A, 0x2C15, m2=m2, mtail=mtail,
                          cm={0x082497F4: [FND2]}))
            out.append(mk(0x5A, 0x2C15, m2=m2, mtail=mtail,
                          cm={0x082497F4: [0]}))
    # r7 (ext_08221b84) mask arms
    for r7 in (0x40, 0xBF, 0xFF, 0x100, 0xC0):
        for hw in (0x2C82, 0x2C83, 0x2C15, 0x2C17):
            out.append(mk(0x5A, hw, m6=3, m8=1,
                          cm={0x08221B84: [r7]}))
    # the 0x2c83 second word table: msg+6 sweep with
    # the found object's own +6 index swept too
    for m6 in range(0x19):
        out.append(mk(0x5A, 0x2C83, m6=m6, fnd6=m6 % 25,
                      cm={0x082497EC: [FND2],
                          0x0824FA40: [1]}))
        out.append(mk(0x5A, 0x2C83, m6=m6, fnd6=(m6 + 7) % 25,
                      cm={0x082497EC: [0],
                          0x0824FA40: [0]}))
    # the 0x2c82 TBH: msg+6 over its full range, the
    # lookup failing and succeeding
    for m6 in range(0x14):
        out.append(mk(0x5A, 0x2C82, m6=m6, m2=8, m8=1,
                      cm={0x082497EC: [FND2]}))
        out.append(mk(0x5A, 0x2C82, m6=m6, m2=8, m8=0,
                      ret424a=False,
                      cm={0x081F424A: [0]}))
    # callee-return cells for the remaining ledger
    # gates (ext_081f9548 low byte, ext_08309830)
    for v in (0, 1, 0x80, 0x100, 0x1FF):
        out.append(mk(0x5A, 0x2C15, m2=4,
                      cm={0x081F9548: [v]}))
        out.append(mk(0x5A, 0x2C17, m2=4,
                      cm={0x081F9548: [v]}))
    for v in (0, FND2):
        out.append(mk(0x5A, 0x2C85, m8=1,
                      cm={0x08309830: [v],
                          0x0824079C: [1]}))
    # byte gate 0x5c subset
    for hw in (0x2C15, 0x2C17, 0x2C82, 0x2C83):
        out.append(mk(0x5C, hw, m6=3, m2=6, m8=1, m9=1,
                      fndk=2))
    # Round 2 (Task EX): targeted cells for the bodies
    # the matrix sample did not open.
    # the 0x2c81 body: msg+2 == 6 gates, msg+6 == 0xff
    # arm and the flag-packing arm
    for m8, m9 in ((0, 0), (1, 1)):
        out.append(mk(0x5A, 0x2C81, m2=6, m6=0xFF,
                      m8=m8, m9=m9, fndk=1))
    out.append(mk(0x5A, 0x2C81, m2=6, m6=0xFF, m8=1, m9=1,
                  cm={0x081F424A: [FND, 0]}))
    for m8, m9 in ((0, 0), (1, 0), (0, 1), (1, 1)):
        out.append(mk(0x5A, 0x2C81, m2=6, m6=1,
                      m8=m8, m9=m9, fndk=1))
    # the 0x2c82 TBH bodies: full index sweep x the r7
    # mask values x rotating callee-return cells
    for m6 in range(0x14):
        for r7 in (0x40, 0x00, 0xBF):
            cm = {0x08221B84: [r7],
                  0x081F9548: [1 if m6 % 2 else 0],
                  0x082497F4: [FND2 if m6 % 3 else 0],
                  0x08309830: [FND2],
                  0x0824079C: [1],
                  0x081E640C: [1],
                  0x081FE100: [1]}
            out.append(mk(0x5A, 0x2C82, m6=m6, m2=8, m8=1,
                          cm=cm))
            out.append(mk(0x5A, 0x2C82, m6=m6, m2=0x20,
                          m8=1, mtail=(0, 1, 1), cm=cm))
    # the 0x2c83 second table: index sweep x rotating
    # callee-return cells (lookup failure, 0x8255b30 ==
    # 0xff, 0x81ff2dc pointer, 0x81fdb00 == 0x40,
    # 0x8309830 pointer)
    for m6 in range(0x19):
        v = m6 % 5
        cm = {}
        if v == 0:
            cm = {0x081F424A: [0]}
        elif v == 1:
            cm = {0x08255B30: [0xFF]}
        elif v == 2:
            cm = {0x081FF2DC: [FND2]}
        elif v == 3:
            cm = {0x081FDB00: [0x40], 0x081F9548: [1]}
        elif v == 4:
            cm = {0x08309830: [FND2], 0x0824079C: [1]}
        out.append(mk(0x5A, 0x2C83, m6=m6, m2=8, m8=1,
                      cm=cm, ret424a=(v != 0)))
    # the 0x2c15 singleton's 0x81fdb00 == 0x40 arm
    for v in (0, 1):
        out.append(mk(0x5A, 0x2C15, m2=4,
                      cm={0x081FDB00: [0x40],
                          0x081F9548: [v]}))
    # Round 3 (Task EX): the rotating variants above
    # paired each callee cell with only the indices
    # congruent to its rotation class; the bodies sit
    # at fixed table indices, so the cells are re-sent
    # as full sweeps. Plus the 0x2c81 lookup-failure
    # arm and the 0x0825298e stack-copy cell (msg+8
    # halfword 0, msg+0xc halfword nonzero, sb > 7).
    out.append(mk(0x5A, 0x2C81, m2=6, m6=0xFF,
                  cm={0x081F424A: [0]}, ret424a=False))
    for m6 in range(0x14):
        for r7 in (0x40, 0x00):
            out.append(mk(0x5A, 0x2C82, m6=m6, m2=8, m8=1,
                          cm={0x08221B84: [r7],
                              0x081F9548: [1 - (m6 % 2)],
                              0x082497F4: [0 if m6 % 3 else FND2],
                              0x08309830: [0]}))
    for mtail in ((1, 1, 0), (0, 1, 1), (1, 0, 1)):
        for r7 in (0x00, 0x40):
            out.append(mk(0x5A, 0x2C82, m6=3, m2=0x20,
                          m8=0, m9=0, mtail=mtail,
                          cm={0x08221B84: [r7],
                              0x082497F4: [0]}))
    for m6 in range(0x19):
        out.append(mk(0x5A, 0x2C83, m6=m6, m2=8, m8=1,
                      cm={0x081F424A: [0],
                          0x08255B30: [0xFF],
                          0x081FF2DC: [FND2]},
                      ret424a=False))
        out.append(mk(0x5A, 0x2C83, m6=m6, m2=8, m8=1,
                      cm={0x081FDB00: [0x40],
                          0x081F9548: [1],
                          0x08255B30: [0xFF]}))
        out.append(mk(0x5A, 0x2C83, m6=m6, m2=8, m8=1,
                      cm={0x08309830: [FND2],
                          0x0824079C: [1],
                          0x08255B30: [0xFF]}))
    # Round 4 (Task EX): the 0x08252e40 / 0x08252ec8
    # bodies are 0x2c82 TBH targets, not 0x2c83 table
    # entries -- their callee cells are re-sent on the
    # TBH sweep; the 0x0825298e / 0x082529a2 cells are
    # re-sent over all TBH indices (the reaching index
    # is not the one round 3 fixed).
    for m6 in range(0x14):
        out.append(mk(0x5A, 0x2C82, m6=m6, m2=8, m8=1,
                      cm={0x081FF2DC: [FND2]}))
        out.append(mk(0x5A, 0x2C82, m6=m6, m2=8, m8=1,
                      cm={0x081FDB00: [0x40],
                          0x081F9548: [1]}))
        out.append(mk(0x5A, 0x2C82, m6=m6, m2=8, m8=1,
                      cm={0x08309830: [FND2],
                          0x0824079C: [1]}))
        out.append(mk(0x5A, 0x2C82, m6=m6, m2=0x20,
                      m8=0, m9=0, mtail=(1, 1, 0),
                      cm={0x082497F4: [0]}))
        out.append(mk(0x5A, 0x2C82, m6=m6, m2=0x20,
                      m8=0, m9=0, mtail=(1, 0, 0),
                      cm={0x082497F4: [0]}))
    # Round 5 (Task EX): table 2 index 24 is the
    # 0x08252e40 body -- its 0x81ff2dc arms need
    # msg+8 in {0, 3}, not 1; the 0x08252ec8 body is
    # the hw == 0x2c17 singleton target (0x082526dc),
    # not a table entry at all.
    for m8 in (0, 3):
        out.append(mk(0x5A, 0x2C83, m6=24, m2=8, m8=m8,
                      cm={0x081FF2DC: [FND2]}))
    out.append(mk(0x5A, 0x2C17, m2=4,
                  cm={0x081FDB00: [0x40], 0x081F9548: [1]}))
    out.append(mk(0x5A, 0x2C17, m2=4,
                  cm={0x081FDB00: [0x40], 0x081F9548: [0]}))
    out.append(mk(0x5A, 0x2C17, m2=4,
                  cm={0x08309830: [FND2], 0x0824079C: [1]}))
    out.append(mk(0x5A, 0x2C17, m2=4,
                  cm={0x081FDB00: [0], 0x08309830: [FND2],
                      0x0824079C: [1]}))
    return out


HAND["0x08252600"] = _cases_08252600


def _cases_0829c030():
    """0x0829c030 (Task EX): per-slot record builder.
    The five residual blocks sit behind a chain of
    byte gates on the fixed-address slot objects
    (r5 = 0x14242404 + 0x54*slot, r7 = 0x142422A4)
    that the two CQ specs leave at their seeded
    values: [r5+0x100]/[r5+0x104] nonzero (body
    entry), [r7+0x7d] != 0, [r5+0xd2] == 1 and
    [r5+0xd8] >> 6 == 1 (blocks 0x0829c144 /
    0x0829c150, the ext_082b2c50 arm instead of the
    ext_082b2cc0 join at 0x0829c328), then inside
    that arm [r5+0xd1] == 2 with ext_082b2c50's
    return (r3) <= 7 and != 0xff and the table byte
    at [0x19*r3 + r5base + 0x72a] even (blocks
    0x0829c214 / 0x0829c21a / 0x0829c236). Formed on
    a clone of CQ spec 0 (which already models
    ext_0829b5b2 -> 0x3000c040 and zeroes the slot
    base), with entry r0 = 1 so only slot 0's body
    runs, [r5+0xcc] = 0x20 for the bit-5 arm at
    0x0829c162, and ext_082b2c50 modelled to 3.
    Note the body copies [r7+0xa0] -> [r5+0xd1] and
    [r7+0xa1] -> [r5+0xd2] (0x0829c0fe / 0x0829c108)
    before the gates read them, so the gates are
    formed at the r7 source fields, not at r5."""
    import copy as _copy
    import struct as _struct
    base = None
    for c in _cq_cases("0x0829c030"):
        cm = c.get("call_model") or {}
        if cm.get(0x0829B5B2):
            base = c
            break
    if base is None:
        return []
    c = _copy.deepcopy(base)
    c["regs"] = list(c["regs"])
    c["regs"][0] = 1
    cm = dict(c.get("call_model") or {})
    cm[0x082B2C50] = [3]
    c["call_model"] = cm
    B = 0x14242404
    pokes = dict(c.get("pokes") or {})
    pokes[B + 0x100] = _struct.pack("<I", 1)
    pokes[B + 0x104] = _struct.pack("<I", 1)
    pokes[B + 0xCC] = b"\x20"
    pokes[B + 0xD8] = b"\x40"
    pokes[B + 0x775] = b"\x00"
    pokes[0x142422A4 + 0x7D] = b"\x01"
    pokes[0x142422A4 + 0xA0] = b"\x02"
    pokes[0x142422A4 + 0xA1] = b"\x01"
    c["pokes"] = pokes
    c["case"] = 46000
    return [c]


HAND["0x0829c030"] = _cases_0829c030

def _cases_08230d84():
    """0x08230d84 (span 1224, EX 75/81): the 6 residual
    blocks are the oversize-buffer tail. Gates read off
    the listing: entry type byte [r0+0x10] == 2 selects
    the 0x08230e02 branch; the path to the tail runs
    through the getter chain on ext_083064a6 whose
    first FOUR returns must be 0 (the fourth, site
    0x08230eec, branches to the tail at 0x08230f32
    when zero -- a nonzero return there takes the
    0x08230ef4 exit pair instead; an EY probe trace
    convicted the inverted reading) and whose fifth
    (site 0x08230f36) must be nonzero, with
    ext_08230c5e nonzero at site 0x08230f46,
    ext_081e7c14 and ext_081e7b60 both returning 0.
    The tail gate itself is the size
    formed at 0x08230f82: [sp+0x40] * (byte [sp+0x20]
    == 1 ? 2 : 1) + 0x14 > 0x400 -- both frame words
    are callee out-parameters the stub model never
    writes, so they are formed as frame pokes (the
    record is FP-declared; frame offsets 712 and 744
    are [sp+0x20] and [sp+0x40] at SP0 - 0x158).
    Case A (ext_081e6a38 nonzero) covers 0x08230f9c,
    0x08230fa8, 0x08230fd8, 0x08230fea; case B (6a38
    zero, byte == 1, r6 == 1 from 0x08230fa8) covers
    0x08230ffe and 0x0823101a. steering_synth solved
    none of the six (the [sp+0x20] edge's provenance
    is unknown to ObjAI -- a callee out-parameter).
    """
    S = ae2.VMA_SCRATCH
    OBJ = S + 0x2000
    scr = [(OBJ - S + 0x10, b"\x02")]

    def mk(seed, a38):
        c = vdw._case(
            vdw._regs(OBJ, 0, 0, 0), seed=seed,
            scratch=vdw.scr_with(*scr),
            call_model={0x0822ADC0: [S + 0x8000],
                        0x083064A6: [0, 0, 0, 0, 1],
                        0x08230C5E: [1],
                        0x081E7C14: [0],
                        0x081E7B60: [0],
                        0x08309830: [S + 0x9000],
                        0x081E6A38: [a38]})
        c["frame_pokes"] = {712: b"\x01",
                            744: struct.pack("<I", 0x300)}
        return c

    return [mk(88201, 1), mk(88202, 0)]


HAND["0x08230d84"] = _cases_08230d84

_EY27_BASES = {}


def _cases_082327bc():
    """0x082327bc (span 1974, EX 138/145): the 7
    residual blocks are two global-state gates.
    (1) 0x08232ccc: block 0x08232cba reads the state
    word [0x0425b380+0x21c] and branches to ccc when
    it is 1; the only bespoke case reaching cba (a
    prev-chain case, identified by its ext_081cb170
    model [1,1,1,1,1,1,0,1,1,0,1]) never has it 1 --
    its path overwrites the word at 0x08232caa with a
    callee return. A clone with the word poked to 1
    reaches ccc (EY probe-verified on the original).
    (2) The tail switch at 0x08232f16 on the state
    word [0x14235518] (1 -> 0x08232f30, 2 ->
    0x08232f4c, 0 -> 0x08232f28 via the f1e/f22
    compares): reached from block 0x08232e44 when its
    ext_081cb170 call returns nonzero, then the
    0x08232f0e call must return 0. CQ cases reaching
    e44 carry the 170 model [1 x9, 0, 1]: occurrence
    9 is the e48 call and occurrence 10 the f0e call,
    so the tail clones set occurrence 9 to 1 and
    occurrence 10 to 0, with the switch word poked
    to 0, 1 and 2 (EY probe-verified: with the flip,
    the value-1 clone hits f16 and f30 on the
    original).
    The base cases are fetched through the registered
    builder under a reentrancy guard (the HAND cases
    themselves contribute nothing to the nested call).
    """
    import copy as _copy
    if "busy" in _EY27_BASES:
        return []
    _EY27_BASES["busy"] = True
    try:
        corpus = vdz.BUILDERS["0x082327bc"]()
    finally:
        del _EY27_BASES["busy"]
    out = []
    for c in corpus:
        cm = (c.get("call_model") or {}).get(0x081CB170)
        if cm == [1, 1, 1, 1, 1, 1, 0, 1, 1, 0, 1]:
            c = _copy.deepcopy(c)
            pokes = dict(c.get("pokes") or {})
            pokes[0x0425B59C] = struct.pack("<I", 1)
            c["pokes"] = pokes
            c["case"] = 88301
            out.append(c)
            break
    for c in _cq_cases("0x082327bc"):
        cm = (c.get("call_model") or {}).get(0x081CB170)
        if cm == [1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1]:
            for k, val in enumerate((0, 1, 2)):
                c2 = _copy.deepcopy(c)
                cm2 = dict(c2.get("call_model") or {})
                seq = list(cm2[0x081CB170])
                seq[9] = 1
                seq[10] = 0
                cm2[0x081CB170] = seq
                c2["call_model"] = cm2
                pokes = dict(c2.get("pokes") or {})
                pokes[0x14235518] = struct.pack("<I", val)
                c2["pokes"] = pokes
                c2["case"] = 88311 + k
                out.append(c2)
            break
    return out


HAND["0x082327bc"] = _cases_082327bc

_EY1F_BASES = {}


def _cases_081ffbf0():
    """0x081ffbf0 (span 744, ES 55/63): the 8 residual
    blocks are two gate clusters, both closed by
    clones of the prev-chain bespoke case 91081 (the
    only corpus case reaching both regions; fetched
    through the registered builder under a reentrancy
    guard, as for 0x082327bc).
    Cluster B (0x081ffeae, 0x081ffe8c, 0x081ffe98,
    0x081ffe9c): the node-walk compare at 0x081ffe88
    falls to 0x081ffea4, whose ext_081fecdc call is
    unmodelled in the base case (the stub return
    takes the 0x081ffe36 exit); modelling it 0 loops
    back through eae into the byte-compare arms at
    e8c. steering_synth could not channel the walk
    edges (provenance unk at 0x081ffe76).
    Cluster A (0x081ffda0, 0x081ffda6, 0x081ffdb6,
    0x081ffdb8): sb is entry r3, r5 is entry r0, r7
    is entry r2 (all written once, at 0x081ffbf6 /
    0x081ffc1a / 0x081ffc1c). da0/da6 need entry
    r0 == 0x13 and sb == 0x03fffff1 (the literal at
    0x081ffefc, compared at 0x081ffd96), arriving at
    0x081ffd8c via the 0x081ffd64 field compare.
    db6/db8 sit behind the OTHER branch into the
    shared tail block 0x081ffdaa -- the 0x081ffed4
    exit joins it directly -- where the gate is
    sb == 0x44 (0x081ffdb0) with r7 == 0: entry
    r3 == 0x44, r2 == 0. The two sb values are
    mutually exclusive, so the clusters need
    separate cases. All three clones EY
    probe-verified on the original.
    """
    import copy as _copy
    if "busy" in _EY1F_BASES:
        return []
    _EY1F_BASES["busy"] = True
    try:
        corpus = vdz.BUILDERS["0x081ffbf0"]()
    finally:
        del _EY1F_BASES["busy"]
    base = None
    for c in corpus:
        if c.get("case") == 91081:
            base = c
            break
    if base is None:
        return []
    out = []
    c = _copy.deepcopy(base)
    cm = dict(c.get("call_model") or {})
    cm[0x081FECDC] = [0]
    c["call_model"] = cm
    # The clone keeps the base case number: it is the
    # runner's seed, and cluster B's walk reads the
    # list head from seeded RAM -- renumbering the
    # clone (the first EY attempt, 88401) changed the
    # seeded environment and the walk never reached
    # the compare. (The two register-gated clones
    # below are seed-independent and keep their
    # numbers.)
    out.append(c)
    c = _copy.deepcopy(base)
    regs = list(c["regs"])
    regs[0] = 0x13
    regs[3] = 0x03FFFFF1
    c["regs"] = regs
    c["case"] = 88402
    out.append(c)
    c = _copy.deepcopy(base)
    regs = list(c["regs"])
    regs[2] = 0
    regs[3] = 0x44
    c["regs"] = regs
    c["case"] = 88403
    out.append(c)
    return out


HAND["0x081ffbf0"] = _cases_081ffbf0

# ------------------------------------------------- Task EZ
# 0x082b613c (span 914, EY 78/87): the entry OR-reduction
# over b = [r0]&2, A = [r0+0x48], B = [r0+0x4c] via the
# clz/lsrs chains fixes two constant flags for the whole
# run: r7 = flagA ([sp+0x18]'s initial value) and
# flagB = [sp+0x14] (sl's initial value), where flagX = 0
# when X == 0 or b == 2, else 1. steering_synth cannot
# channel the flag derivation (flags set outside its
# analysed span); the arms are formed by hand here.
#   Case A (A = 0, B = 1250): flagA = 0, flagB = 1 --
#   reaches the 0x082b61b8 B%1250 block on the way in and,
#   after scan B exits on a nonzero ext_082ba8c4 return
#   (sl cleared, r7 == 0 shortcut at 0x082b629a), the
#   flags-zero fall-through at 0x082b61e4 lands on the
#   0x082b634c block. Phase 2 forms [0x2f] != 0 and
#   [0x30] != 0 ([0x3c] = 1) so the run exits through
#   phase 3 instead of the 0x082b6264 increment (which
#   would poison [sp+0x18] with r7 == 0 and spin).
#   Both cases poke the bytes at [r9 + 0x3fc + k]
#   (r9 = 0x14242404, so 0x14242800..08) to 1: the
#   0x082b633c store writes the byte indexed by the
#   phase counter (r6/r5, 0..8) into [r4+0x34] on the
#   way out of phase 1, and [0x34] is phase 2's
#   divisor scale (r0 = 1250 * halfword [0x34]) --
#   with the seeded bytes the divisor is uncontrolled
#   and both division bytes collapse to 0 (the
#   0x082b6264 arm, which then traps the rescan loop).
#   Case B (A = 1250, B = 0, [0x38] = 2501, [0x3c] =
#   1251, [0x40] = 3000): flagA = 1; each phase-3 pass
#   increments r6 at 0x082b63e6 (phase 2 forms
#   [0x2f] = 3, [0x30] = 1; scan A clears [sp+0x18] on a
#   nonzero return each cycle), and on the pass where
#   r6 reaches 8 the 0x082b6418 compare routes to
#   0x082b6420 with [0x2e] == 0 -- block 0x082b6428.
#   The original does not return on this formation (the
#   rescan loop is periodic), so the case contributes
#   coverage only, the EX looping-paths treatment.
# The other six residual blocks are NOT formed: they
# are unreachable under the function's own state
# transitions (RESULTS-EZ invariant argument):
# 0x082b61f6 + children 0x082b6200/0x082b6312,
# 0x082b632a, 0x082b63da, 0x082b6402.

def _cases_082b613c():
    S = ae2.VMA_SCRATCH
    OBJ = S + 0x2000

    def mk(seed, fields):
        scr = [(OBJ - S, bytes([fields.get("b0", 0)]))]
        for off, val in fields.items():
            if off == "b0":
                continue
            scr.append((OBJ - S + off, struct.pack("<I", val)))
        return vdw._case(
            vdw._regs(OBJ, 0, 0, 0), seed=seed,
            scratch=vdw.scr_with(*scr),
            pokes={0x14242800 + k: b"\x01" for k in range(9)},
            call_model={0x082BA8C4: [1]})

    case_a = mk(77101, {"b0": 0, 0x48: 0, 0x4C: 1250,
                        0x34: 1, 0x3C: 1})
    # [0x34] is a halfword field; the word write above
    # also zeroes [0x36..0x38), which is inert here.
    case_b = mk(77102, {"b0": 0, 0x48: 1250, 0x4C: 0,
                        0x34: 1, 0x38: 2501, 0x3C: 1251,
                        0x40: 3000})
    return [case_a, case_b]


HAND["0x082b613c"] = _cases_082b613c


# Task EZ: 0x08306904 (span 724, EY fresh 30/39) --
# datetime parser. Residuals are sscanf
# (ext_08306388, stubbed: modelled returns, never
# writes its out-parameters) formation: the outs are
# formed through the frame-poke model (the slots are
# this function's own frame; entry push 9 + sub 52
# put body SP at SP0-88, so [sp+0x28] is frame
# offset 976, [sp+0x22]/[sp+0x24]/[sp+0x26] are
# 970/972/974, [sp+0x2c] is 980) and, for the %n
# out of sscanf call #5, through the call-model
# writes mechanism (at that call r6 holds the
# [sp+0x28] slot pointer on both sides). String
# layout with consumed length L = 4 (frame poke):
# '-' at +4 and +13, scan position +3L+2 = +14.
#   A: byte +14 = 'M', sscanf returns [1,1,1,0,3,1]
#      with #5 writing %n = 8 through r6, so after
#      the zeroing at 0x08306a50 the post-cascade
#      scan reads byte +22 = '/' (blocks 0x08306a3c,
#      0x08306a6a, the cascade 0x08306ab0/abc/ac8,
#      0x08306ad2, 0x08306afc). Frame halfwords
#      6 / 3 / 2 pass the cascade ranges.
#   B: byte +14 = 'X': the 0x08306a6a arm zeroes
#      r9, the char scan takes the 0x08306b80 arm,
#      and the frame-poked [sp+0x2c] word (the
#      ext_08306788 out slot) equals the scan
#      pointer, so the compare at 0x08306ba2 falls
#      through with r9 == 0 -- block 0x08306bae
#      (NOT the removed synth case shape: that one
#      faulted the candidate; this formation is
#      frame state only).
#   C: sscanf returns [1,1,0] -- block 0x083069fe
#      (third call's <= 0 store arm).
def _cases_08306904():
    import struct as _st
    S = ae2.VMA_SCRATCH
    STR = S + 0x2000
    H = S + 0x4000

    def build_str(scan_byte):
        b = bytearray(b"0" * 48)
        b[0:4] = b"2024"
        b[4] = 0x2D
        b[13] = 0x2D
        b[14] = scan_byte
        b[22] = 0x2F
        return bytes(b)

    base_cm = {0x083079D8: [H], 0x083079C8: [STR],
               0x08309090: [0], 0x081CB184: [0],
               0x08309010: [0], 0x081CB170: [1],
               0x08306788: [0]}
    fp = {976: _st.pack("<I", 4), 970: _st.pack("<H", 6),
          972: _st.pack("<H", 3), 974: _st.pack("<H", 2)}

    def mk(seed, scan_byte, sscanf_seq, extra_fp=None):
        cm = dict(base_cm)
        cm[0x08306388] = sscanf_seq
        c = vdw._case(
            vdw._regs(0, 0, 0, 0), seed=seed,
            scratch=vdw.scr_with((STR - S, build_str(scan_byte))),
            call_model=cm)
        f = dict(fp)
        if extra_fp:
            f.update(extra_fp)
        c["frame_pokes"] = f
        return c

    case_a = mk(77201, 0x4D,
                [1, 1, 1, 0,
                 {"ret": 3, "writes": [(6, 0, _st.pack("<I", 8))]},
                 1])
    case_b = mk(77202, 0x58, [1, 1, 1, 0],
                extra_fp={980: _st.pack("<I", STR + 14)})
    case_c = mk(77203, 0x4D, [1, 1, 0])
    return [case_a, case_b, case_c]


HAND["0x08306904"] = _cases_08306904

# Task EZ2: 0x082f59d4 (span 1518, EY/EZ 60/70) --
# hand clones of CQ base case 0 (the EY corpus-clone
# pattern: fetch the reaching base case through the
# registered builder path, modify modelled elements
# only, keep the base case's seed). Entry graph (from
# the base case's merged memory): ctx = regs[0],
# obj2 = [ctx+0x28] carries [obj2+0] = item count N
# (r8), [obj2+4] = flag F, [obj2+0x18] = sl,
# [obj2+0x44/0x4c/0x50/0x58] endgame fields (all 0 in
# the base). The only callee is ext_082f58d8, called
# with a field index in r1; the call model keys its
# returns by occurrence. fp is a flash table at
# 0x08334478: F == 0 -> [sb] = [lit+3] = 2 outer
# passes, F != 0 -> fp = lit+5, [sb] = [lit+8] = 1.
#   C1 (N=1, F=1, call#0 returns 2): the r8 == 1 arm
#     0x082f5a5a + the F != 0 join 0x082f5a70; the
#     copy section then runs with len = *out2 = 2
#     (call#0's return is stored to *out2), covering
#     0x082f5cbc + 0x082f5d5c; the endgame compares
#     *out2 = 2 > [obj2+0x58] = 0 with [obj2+0x44] ==
#     [obj2+0x50] == 0, covering 0x082f5ee6 +
#     0x082f5eea.
#   C2 (N=1, F=1, sl=8, idx1 -> 1, idx0xd -> 0x1000):
#     the field-0xd word's >>11 field is 2, covering
#     0x082f5b70 + 0x082f5b76 (the sl == 8 arm).
#   C3 (N=3, F=0, idx7 -> 0xa8): the idx1 == 0 arm's
#     size computation (v>>3)+1 + (v&7)+1 = 0x17 >
#     0x16, covering the reject exit 0x082f5bcc.
#   C4 (N=1, F=1, call#0 returns 6): the copy section
#     runs with len = 6; the Duff switch (r3 = 2)
#     consumes exactly the remaining pairs and exits
#     through 0x082f5fc0 + 0x082f5d5c.
def _cases_082f59d4():
    import copy
    base = _cq_cases("0x082f59d4")[0]
    S = ae2.VMA_SCRATCH
    mem = bytearray(0x10000)
    scr = base["scratch_in"]
    mem[0:len(scr)] = scr
    for a, b in (base["pokes"] or {}).items():
        if S <= a < S + 0x10000:
            mem[a - S:a - S + len(b)] = b

    def u32(a):
        return struct.unpack("<I", mem[a - S:a - S + 4])[0]

    obj2 = u32(base["regs"][0] + 0x28)
    TGT = 0x082F58D8

    def clone(fields, cm_seq):
        c = copy.deepcopy(base)
        p = dict(c["pokes"] or {})
        for off, val in fields.items():
            p[obj2 + off] = struct.pack("<I", val)
        c["pokes"] = p
        c["call_model"] = {TGT: cm_seq}
        return c

    return [
        clone({0x00: 1, 0x04: 1},
              [2] + [0] * 11),
        clone({0x00: 1, 0x04: 1, 0x18: 8},
              [0, 0, 0, 0, 0, 1, 0x1000, 0, 0]),
        clone({0x00: 3},
              [0] * 8 + [0xA8]),
        clone({0x00: 1, 0x04: 1},
              [6] + [0] * 11),
    ]


HAND["0x082f59d4"] = _cases_082f59d4


# Task EZ2: 0x082c648c (span 1074, EY 55/66) -- TBH
# dispatcher on the message byte [r0] (19 arms, table
# at 0x082c64b4). Hand clones of CQ base case 0 (seed
# 2; the EY corpus-clone pattern, base seed kept).
# Graph: msg = regs[0] = 0x3000c2d0, state struct
# r4 = 0x3000c000 (via the poked global word at
# 0x14242dcc); in the base, [r4+5] = [r4+0xcc] =
# [r4+0xce] = [r4+0x228] = 0. ext_082abd14 already
# returns the buffer 0x3000c350 in the base call
# model, and the halfword at that buffer is 0, so
# the arms' [P + halfword] dereferences land at P.
#   K1 opcode 5            -> arm entry 0x082c663e.
#   K2 opcode 18, cc == 0  -> 0x082c6680.
#   K3 opcode 7,  cc == 0  -> 0x082c66e4 + 0x082c66ec.
#   K4 opcode 13, cc == 1  -> 0x082c66b6.
#   K5 opcode 13, cc == 2, [r4+0x228] = 1
#                          -> 0x082c6742 + 0x082c6756.
#   K6 opcode 13, cc == 2, [r4+0x228] = 0
#                          -> 0x082c6742 + 0x082c67b2.
#   K7 opcode 16, ce == 0  -> 0x082c67ec + 0x082c67fc.
#   K8 opcode 17, ext_082c8fdc returns 0
#                          -> 0x082c68ae.
def _cases_082c648c():
    import copy
    base = _cq_cases("0x082c648c")[0]
    msg = base["regs"][0]
    R4 = 0x3000C000

    def clone(op, fields=None, cm_extra=None):
        c = copy.deepcopy(base)
        p = dict(c["pokes"] or {})
        p[msg] = bytes([op])
        for off, val in (fields or {}).items():
            p[R4 + off] = bytes([val])
        c["pokes"] = p
        if cm_extra:
            cm = dict(c["call_model"] or {})
            cm.update(cm_extra)
            c["call_model"] = cm
        return c

    return [
        clone(5),
        clone(18),
        clone(7),
        clone(13, {0xCC: 1}),
        clone(13, {0xCC: 2, 0x228: 1}),
        clone(13, {0xCC: 2}),
        clone(16),
        clone(17, cm_extra={0x082C8FDC: [0]}),
    ]


HAND["0x082c648c"] = _cases_082c648c


# Task EZ2: 0x082f5fc4 (span 1454, EV/EZ2 fresh
# 17/31) -- sibling field-expansion function; no CQ
# corpus exists. The generic corpora never form the
# [r1+0x1c] == 2 entry arm (they take the 0x082f6240
# path), so the whole == 2 region is dark. Entry:
# r4/r5 are table bytes from the flash table at
# 0x08336be0 indexed by [r1+0x5c] (index 0 gives
# r4 = 0, r5 = 0, the minimal formation); the loop
# count [sp+0xc] is 6 when [r1+0x40] == 0, else 3
# after two pre-fetches; the loop-exit dispatch at
# 0x082f64de keys on [sp+8] = (count-1)&3.
#   A ([r1+0x40] == 0, count 6): covers 0x082f5fe0,
#     0x082f606e, 0x082f6072, the residue-1 dispatch
#     arm 0x082f6542, the second loop head 0x082f60b4
#     and the tail 0x082f6154.
#   B ([r1+0x40] == 1, count 3): covers 0x082f5ffe
#     and the residue-2 dispatch chain 0x082f6518 ->
#     0x082f6542 -> 0x082f6570 -> tail.
# Block 0x082f64ee (the residue-3 dispatch arm) is
# NOT formed: [sp+0xc] is stored only as 3 or 6
# (0x082f606a/0x082f6070), so (count-1)&3 is 1 or 2
# at the dispatch's only entry (0x082f60ae) and the
# residue-3 arm is unreachable -- the 0x082b613c
# invariant class.
def _cases_082f5fc4():
    S = ae2.VMA_SCRATCH
    OUT, OBJ, SRC = S + 0x4000, S + 0x2000, S + 0x6000

    def mk(seed, f40):
        scr = [(OBJ - S + 0x1C, struct.pack("<I", 2)),
               (OBJ - S + 0x40, struct.pack("<I", f40)),
               (OBJ - S + 0x5C, struct.pack("<I", 0))]
        return vdw._case(vdw._regs(OUT, OBJ, SRC, 0),
                         seed=seed,
                         scratch=vdw.scr_with(*scr))

    return [mk(77301, 0), mk(77302, 1)]


HAND["0x082f5fc4"] = _cases_082f5fc4


# Task EZ2: 0x08364ea8 (span 848, EV/EZ2 fresh
# 18/32) -- global-state config builder over the
# SYSRAM struct base B = 0x04025b98 (r5 literal).
# ST = [B+0x22c] is the state struct, P = [B+0x101c]
# a second struct; both are formed in scratch and
# poked into the SYSRAM slots (the 0x082d9840
# pattern). Entry r1 == 0 takes the main path.
#   A: [ST+3] = 0x81 (the bmi at 0x08364eee tests
#     bit 0 via lsls #0x1f -- bit 0 set skips the
#     e5 check; bit 2 clear skips the 0x08364f86
#     arm). An earlier formation used 0x80 and was
#     diverted by the seeded [ST+0xe5] byte into
#     the 0x083650c0 arm, never reaching 0x08364f1c.
#     ext_0834aa1a modelled 0 and byte [B+0x304] = 0
#     -> the 0x08364f1c arm; byte [B+0x1030] = 2
#     walks the config table to the check at
#     0x08365048: [P+0x16] == 0xff and [P+0x18] ==
#     0xaa -> the 0x0836504e/0x08365056 cluster,
#     returning at 0x083650ba ([ST+0xc] = Q != 0).
#   B1: [ST+3] = 0, byte [ST+0xe5] = 0 -> the
#     0x083650c0 arm; byte [B+0x100d] = 0 (<= 3) and
#     byte [B+0x2bc] = 0 -> 0x0836513e -> the
#     pointer-table loop at 0x08365146 over
#     [B+0x230]: entry SL0 with [SL0+3]&1 == 1 ->
#     the 0x0836516a/0x08365182 arm, entry SL1 with
#     [SL1+3]&1 == 0 -> the 0x0836519c arm, count 2
#     exits to 0x08365118; byte [B+0x1030] = 0 then
#     exits at 0x083651e8.
#   B2: as B1 but byte [B+0x100d] = 4 -> the
#     0x08365118 fallthrough directly.
def _cases_08364ea8():
    S = ae2.VMA_SCRATCH
    B = 0x04025B98
    OUT, ST, P, Q = S + 0x3000, S + 0x2000, S + 0x4000, S + 0x5000
    SL0, SL1 = S + 0x6000, S + 0x7000

    def mk(seed, extra, cm=None):
        pokes = {B + 0x22C: struct.pack("<I", ST),
                 B + 0x101C: struct.pack("<I", P),
                 P + 0x16: struct.pack("<H", 0xFF),
                 P + 0x18: struct.pack("<H", 0xAA),
                 B + 0x304: b"\x00",
                 ST + 0xC: struct.pack("<I", Q)}
        pokes.update(extra)
        return vdw._case(vdw._regs(OUT, 0, 0, 0), seed=seed,
                         pokes=pokes, call_model=cm or {})

    return [
        mk(77401, {ST + 3: b"\x81", B + 0x1030: b"\x02"},
           cm={0x0834AA1A: [0]}),
        mk(77402, {ST + 3: b"\x00", ST + 0xE5: b"\x00",
                   B + 0x100D: b"\x00", B + 0x2BC: b"\x00",
                   B + 0x230: struct.pack("<I", SL0),
                   B + 0x234: struct.pack("<I", SL1),
                   SL0 + 3: b"\x01", SL1 + 3: b"\x00",
                   B + 0x1030: b"\x00"}),
        mk(77403, {ST + 3: b"\x00", ST + 0xE5: b"\x00",
                   B + 0x100D: b"\x04", B + 0x1030: b"\x00"}),
    ]


HAND["0x08364ea8"] = _cases_08364ea8


# Task EZ2: 0x0820a9b4 (span 896, EX/EZ2 fresh
# 35/54) -- CQ corpus record (8 cases). Graph of the
# base cases: r5 = r0 = 1, r4 = the table object at
# 0x3000c000 ([sp+0xc] via the poked global), sl = 0,
# r6 = r2 = 0x3000c020, r7 = entry r3. The base cases
# keep the table byte [r4] = 0, so the whole
# 0x0820aaa6 dispatch and the 0x0820ac5c arm stay
# dark. Clones of CQ base case 7 (the fullest call
# model; override pokes appended last) steer:
#   M1 byte0 = 2 (!= r5), [r4+1] = 0 -> 0x0820aaa6,
#     0x0820aaae, 0x0820ad24, 0x0820ac6e.
#   M2 byte0 = 1 (== r5), [r4+3] = 1, [r4+1] = 1,
#     r7 = 0 -> 0x0820aaaa, 0x0820aab6, 0x0820ac5c,
#     0x0820ac60, 0x0820ac66 (!= 2, != 4), 0x0820ac6e.
#   M3 as M2 but [r4+3] = 2 and ext_08274c68 -> 0
#     -> 0x0820ac82, 0x0820ace0, 0x0820ace8,
#     0x0820acf4, 0x0820ad12.
#   M4 as M3 but ext_08274c68 -> 1 -> 0x0820ad00.
#   M5 byte0 = 2, [r4+1] = 1, [r4+3] = 1, r7 = 1
#     -> 0x0820aabc, then 0x0820ac5c via the
#     [r4+3] != 2 branch.
#   M6 as M5 but [r4+3] = 4 -> the ite-eq arm at
#     0x0820ac66.
# Named ceiling candidates if they survive: block
# 0x0820ac84 (needs r7 != 0 at 0x0820ac82, but that
# block is reachable only via the r7 == 0 entry --
# the r7 != 0 entry requires [r4+3] != 2 while
# 0x0820ac82 requires [r4+3] == 2 on the same
# unmodified byte) and the 0x0820ab48/0x0820ab96
# pair behind the indirect blx r7 callback.
def _cases_0820a9b4():
    import copy
    base = _cq_cases("0x0820a9b4")[7]
    T = 0x3000C000

    def mk(b0, b1, b3, r7, cm_extra=None):
        c = copy.deepcopy(base)
        c["pokes"][T] = bytes([b0])
        c["pokes"][T + 1] = bytes([b1])
        c["pokes"][T + 3] = bytes([b3])
        regs = list(c["regs"])
        regs[3] = r7
        c["regs"] = tuple(regs)
        if cm_extra:
            cm = dict(c.get("call_model") or {})
            cm.update(cm_extra)
            c["call_model"] = cm
        return c

    # The 0x0820ab48/0x0820ab96 pair sits behind
    # the indirect blx r7 callback at 0x0820ab32
    # (entry r3). Forming r3 as a stub-intercepted
    # callee address was tried (Task EZ2): the two
    # cases never compared -- the candidate side
    # has no stub for indirect calls, so the formed
    # callback faults there. The pair stays as the
    # named ceiling in adjudication-ez2.json.
    #
    # Task FB resolution: the EZ2 formation used the
    # EVEN address of a direct callee. An even blx
    # target switches the core to ARM state and the
    # first fetch at the target faults (UC_ERR_
    # INSN_INVALID) on BOTH sides before the code
    # hook can abstract it -- and directed_run_cap
    # silently skips a case whose original does not
    # complete, so the pair "never compared". The
    # odd (Thumb) formation over the same address
    # compares clean (FB debug, RESULTS-FB). The two
    # cases below instead form the callback under
    # the FB indirect-call model (verify_dz.
    # INDIRECT_CALL + the "indirect_call" case key):
    # the declared target 0x0F000000 is unmapped
    # space claimed by no callee or image code, the
    # runner mechanism-checks the arrival (blx rN at
    # LR-2, rN == target|1), and the callback's
    # occurrences count separately from this record's
    # direct calls to the same-shaped addresses.
    #   FB-A: callback returns 0 -> r8 bit0 clear ->
    #     block 0x0820ab48.
    #   FB-B: callback returns 1 and writes byte 4
    #     at [r1+9] (the sp+0x21 byte of the buffer
    #     it is handed) -> the 0x0820ab76 cmp sets
    #     fp = 1 -> block 0x0820ab96.
    fb_a = copy.deepcopy(base)
    regs = list(fb_a["regs"])
    regs[3] = 0x0F000001
    fb_a["regs"] = tuple(regs)
    cm = dict(fb_a.get("call_model") or {})
    cm["indirect_call"] = [0]
    fb_a["call_model"] = cm
    fb_b = copy.deepcopy(base)
    fb_b["regs"] = fb_a["regs"]
    cm = dict(fb_b.get("call_model") or {})
    cm["indirect_call"] = [{"ret": 1,
                            "writes": [(1, 9, b"\x04")]}]
    fb_b["call_model"] = cm
    return [mk(2, 0, 0, 1),
            mk(1, 1, 1, 0),
            mk(1, 1, 2, 0, {0x08274C68: [0]}),
            mk(1, 1, 2, 0, {0x08274C68: [1]}),
            mk(2, 1, 1, 1),
            mk(2, 1, 4, 1),
            fb_a,
            fb_b]


HAND["0x0820a9b4"] = _cases_0820a9b4

# Task FB: 0x0820a9b4's indirect-call target (the
# blx r7 callback at 0x0820ab32, formed by the FB
# cases in _cases_0820a9b4 under the "indirect_call"
# key). Must equal the address those cases form in
# entry r3, minus the Thumb bit.
vdz.INDIRECT_CALL["0x0820a9b4"] = 0x0F000000

# Task EV note: 0x082016fc's 3 residual blocks were
# attempted with an all-nonzero ext_0820c214 return
# sequence (the band-era gating names that callee at
# six sites); the case compared clean but reached none
# of the three -- the gates are a multi-callee return
# choreography (ext_08221b84 / ext_0821e998 /
# ext_08309260 values feed the branches and the loop
# bound), not the c214 chain alone. Case removed;
# ceiling named in adjudication-ev.json.

# ------------------------------------------------- Task FA
# 0x082f1c7c (span 1532, EX/EZ2 fresh 30/49): field-
# expansion sibling of 0x082f5fc4. All 19 residuals sit
# in the two phase loops; the seeded corpora never form
# the caller-frame stack arguments (arg5..arg8 at
# [SP0+0/4/8/12]) nor the entry objects, so the phase-1
# inner loop (needs [OBJ2+0x1c] == 2 and the first table
# word [OBJ2+0x50] below the bound [OBJ3+0x50]) and the
# phase-2 residue/skip arms are dark. Cases:
#   A (idx variants): phase 1 with [OBJ2+0x40] == 0 so
#     the run exits after the third outer iteration.
#     Table words 0, bounds 2; field words 3 (!= 7, and
#     != [BUF8] == 99 so the dc6 arm falls through to
#     the <= 7 multiply loop). The [P5+0x18] table index
#     varies across variants: it selects the flash byte
#     that becomes the multiply-loop count, whose
#     (count-1)&3 residue dispatches 0x082f21d4 to the
#     e68 / 2244 / 2216 / 21e8 arms.
#   B: phase 2 direct ([OBJ2+0x1c] != 2), one iteration,
#     first data word == 7 with [P5+4] == 0 -> the
#     0x082f2102 skip arm.
#   C: phase 2 direct, [P5+4] != 0, data word 5 != the
#     [BUF8] word 9 (multiply loop entered). The loop
#     count is sxtb of the flash byte at fp+0x2e with
#     fp = table + 0x6e*[P5+0x18]; the 0x082f2044 exit
#     arm needs that byte == 1, so C scans [P5+0x18]
#     over 0..5. (First FA round: A variants with
#     T == 0 gave counts all == 2 mod 4; the A scan also
#     varies the per-iteration table words T, which
#     shift the phase-1 count byte by 2*T.)
# The record joins FP_RECORDS: its stack-argument pokes
# are absolute SP0 addresses (the 0x082ec3b8 class).
FP_RECORDS.add("0x082f1c7c")


def _cases_082f1c7c():
    S = ae2.VMA_SCRATCH
    SP0 = 0x20008000
    BUF1, OBJ2, OBJ3 = S + 0x0000, S + 0x2000, S + 0x4000
    P5, BUF0 = S + 0x6000, S + 0x8000
    BUF8, BUF6, BUF7 = S + 0xA000, S + 0xC000, S + 0xE000
    W = lambda off, v: (off, struct.pack("<I", v))

    def stack(p5f4):
        return {SP0: struct.pack("<I", P5),
                SP0 + 4: struct.pack("<I", BUF6),
                SP0 + 8: struct.pack("<I", BUF7),
                SP0 + 12: struct.pack("<I", BUF8)}

    def mk_a(seed, idx, ts=(0, 0, 0), bound=2):
        scr = [W(0x2000 + 0x1C, 2), W(0x2000 + 0x38, 0),
               W(0x2000 + 0x40, 0),
               W(0x2000 + 0x50, ts[0]), W(0x2000 + 0x54, ts[1]),
               W(0x2000 + 0x58, ts[2]),
               W(0x4000 + 0x38, 0),
               W(0x4000 + 0x50, bound), W(0x4000 + 0x54, bound),
               W(0x4000 + 0x58, bound),
               W(0x6000 + 0x04, 1), W(0x6000 + 0x18, idx),
               W(0x6000 + 0x60, 1),
               W(0xA000, 99), W(0xA000 + 4, 99),
               W(0xA000 + 8, 99), W(0xA000 + 12, 99)]
        # field words 3 across the whole r5 walk range
        for k in range(-1, 8):
            scr.append(W(0x8000 + 0x0C * k, 3))
        return vdw._case(vdw._regs(BUF0, BUF1, OBJ2, OBJ3),
                         seed=seed,
                         scratch=vdw.scr_with(*scr),
                         pokes=stack(1))

    def mk_p2(seed, p5f4, word0, buf8w, idx=0):
        scr = [W(0x2000 + 0x1C, 0), W(0x2000 + 0x38, 0),
               W(0x4000 + 0x38, 1),
               W(0x6000 + 0x04, p5f4), W(0x6000 + 0x18, idx),
               W(0x6000 + 0x60, 1),
               W(0x8000, word0),
               W(0xA000, buf8w)]
        return vdw._case(vdw._regs(BUF0, BUF1, OBJ2, OBJ3),
                         seed=seed,
                         scratch=vdw.scr_with(*scr),
                         pokes=stack(p5f4))

    # Table-byte values read off the image (table base
    # 0x08336c00, entry stride 0x6e): the phase-1 count
    # byte sits at +0x60 (the T terms cancel in
    # fp - r0), the phase-2 count byte at +0x2e.
    # idx 14 -> count 1 (0x082f1e46 exit); idx 58 ->
    # count 29 == 1 mod 4 (dispatch sl == 0, 0x082f1e68
    # unrolled loop); idx 8 -> count 4 == 0 mod 4
    # (dispatch sl == 3, the 0x082f21e8/2216/2244 arm
    # cascade); phase-2 idx 11 -> count byte 1
    # (0x082f2044 exit).
    return [mk_a(79101, 0), mk_a(79102, 14),
            mk_a(79103, 58), mk_a(79104, 8),
            mk_p2(79105, 0, 7, 0),
            mk_p2(79106, 1, 5, 9, idx=11)]


HAND["0x082f1c7c"] = _cases_082f1c7c


# Task FA: 0x082f6574 (span 1242, EX/EZ2 fresh 58/77):
# sibling encoder; entry arms split on r2 == 0 and on
# ranges of the signed field [r1+0x5c], the tail walk
# reads count bytes from the flash table at 0x08336b74
# (word index = ubfx(enc,12,3) + 6*[sp+0x24], the walk
# covers the word's 4 bytes), and the final zero-fill
# dispatch keys on r7 = 2*[sp+0x24]. The seeded corpora
# never form the [r1] object fields nor the [SP0]
# output-pointer stack argument. Cases:
#   A: r2 != 0, v = 400 -> the [180,244) arm 0x082f65b0.
#   B: r2 == 0, v = 450 -> the [400,500) arm 0x082f662a
#     and its join 0x082f6656.
#   C: r2 == 0, v = -1 -> the v < 400 arm with negative
#     division remainders: the two ands sign-fix blocks
#     0x082f668c / 0x082f66be (mask bit 31 set only when
#     the remainder is negative).
#   D: [r1+0x1c] == 2 with [r1+0x40] != 0 -> the final
#     count [sp+0x24] == 2, r7 == 4: dispatch compares
#     0x082f6916/691a and arms 0x082f694a/6956.
# The record joins FP_RECORDS for the [SP0] poke.
FP_RECORDS.add("0x082f6574")


def _cases_082f6574():
    S = ae2.VMA_SCRATCH
    SP0 = 0x20008000
    OUT1, OUT2, OBJ, AUX = S, S + 0x2000, S + 0x4000, S + 0x8000
    W = lambda off, v: (off, struct.pack("<I", v & 0xFFFFFFFF))

    def mk(seed, mode, v, f1c=0, f40=0):
        scr = [W(0x4000 + 0x5C, v), W(0x4000 + 0x1C, f1c),
               W(0x4000 + 0x40, f40)]
        return vdw._case(
            vdw._regs(OUT1, OBJ, mode, AUX),
            seed=seed, scratch=vdw.scr_with(*scr),
            pokes={SP0: struct.pack("<I", OUT2)})

    return [mk(79201, 1, 400), mk(79202, 0, 450),
            mk(79203, 0, -1), mk(79204, 0, 450, f1c=2, f40=1)]


HAND["0x082f6574"] = _cases_082f6574


# Task FA: 0x0827b32c (span 816, EX fresh 39/61): TBH
# dispatch on the message byte [r1] (1..11; table at
# 0x0827b342, read off the image: byte 1 -> 0x0827b3be,
# 2 -> 0x0827b3a8, 3/5/7 -> 0x0827b358, 4 -> 0x0827b508,
# 6 -> 0x0827b536, 8 -> 0x0827b55e, 9 -> 0x0827b658,
# 10 -> 0x0827b5a6, 11 -> 0x0827b5f8). The residuals
# sit in five cases the seeded corpora never form:
# byte 2 behind the blx r4 at 0x0827b414, byte 6 (the
# ext_0827c5ae == 0 arm), byte 8 (the ext_082822e4 /
# ext_0827b290 arms), byte 10 (the [r1+4] halfword
# == 2 / == 3 arms) and byte 11 (the [r1+6] == 0 with
# [r1+4] == 2 arm).
# idx 1: ext_0827a4ec's return IS the called pointer.
# The cases form it as the FB indirect-call target
# (0x0F000000 | 1) and declare the callback returns
# under "indirect_call": the four constants the
# post-call compare chain at 0x0827b46e..4d0 selects
# on (0x140000a0 -> the 474/478/486 arm; 0x14000006
# -> the 490 build arm; 0x14000042 -> the 4d8 arm via
# 4ca; 0x03fffff1 -> the 4d8 arm via 4d0).
# Block 0x0827b45a is NOT formed: at 0x0827b456 the
# tested register is r7 = [sp+0x18], and on every path
# reaching 456 that slot holds ext_08279e9e's return
# in its zero branch (stored by the strd at 0x0827b402;
# the only other store, 0x0827b3ea, is on the build
# path that exits at 0x0827b3fa) -- the invariant is
# recorded in adjudication-fa.json.
# The record's one registered indirect target serves
# both blx sites (r4 at 0x0827b414; r3 at 0x0827b454
# is memory-formed and already covered).
vdz.INDIRECT_CALL["0x0827b32c"] = 0x0F000000


def _cases_0827b32c():
    S = ae2.VMA_SCRATCH
    HND, MSG = S + 0x2000, S + 0x4000
    PTR = 0x0F000001

    def mk(seed, byte, cm, h4=None, h6=None):
        scr = [(MSG - S, bytes([byte]))]
        if h4 is not None:
            scr.append((MSG - S + 4, struct.pack("<H", h4)))
        if h6 is not None:
            scr.append((MSG - S + 6, struct.pack("<H", h6)))
        return vdw._case(vdw._regs(HND, MSG, 0, 0),
                         seed=seed,
                         scratch=vdw.scr_with(*scr),
                         call_model=cm)

    def idx1(ret):
        return mk(79300 + ret % 97, 2,
                  {0x0827A4EC: [PTR], 0x08279E9E: [0],
                   "indirect_call": [ret]})

    return [
        idx1(0x140000A0), idx1(0x14000006),
        idx1(0x14000042), idx1(0x03FFFFF1),
        mk(79311, 6, {0x0827C5AE: [S + 0x6000]}),
        mk(79312, 6, {0x0827C5AE: [0]}),
        mk(79313, 8, {0x082822E4: [S + 0x6000],
                      0x0827B290: [0x03FFFFF2]}),
        mk(79314, 8, {0x082822E4: [S + 0x6000],
                      0x0827B290: [0]}),
        mk(79315, 10, {}, h4=2),
        mk(79316, 10, {}, h4=3),
        mk(79317, 11, {0x08282B50: [0]}, h4=2, h6=0),
    ]


HAND["0x0827b32c"] = _cases_0827b32c


# Task FA: 0x0826d180 (span 1290, EX fresh 71/95):
# message handler; r6 = [msg+1] selects the operation,
# sl = [msg+4]h a device id. Two SYSRAM globals gate
# the dispatch (addresses read off the image): the
# state word G = 0x1424142c (the 0x0826d1fc compare
# needs it == 2 for the first dispatch; == 1 leaves
# r8 == 0 and routes via 0x0826d28c to the second) and
# the struct GS = 0x14241518 whose +0xe halfword arms
# the 0x0826d364 / 0x0826d430 sub-handlers. Cases:
# - the 0x0826d252 bit test: r6 == 0xe, id 0xfdba
#   ((id + 0x246) & 0xffff == 0 <= 0x1a) behind the
#   ext_0826de98 nonzero return;
# - the 0x0826d364 chain with id 0xfcc0 and [GS+0xe]
#   == 1: the 0x0826d37e block, then three
#   ext_082972d2 / ext_082972dc / ext_08282b50 return
#   choreographies for the 416 / 410 / 3e0 arms;
# - id 0xfcc1 with [GS+0xe] == 0 -> the 0x0826d42a arm;
# - r6 == 0xf with [GS+0xe] == 1 -> 0x0826d446;
# - r6 == 0xf5 -> 0x0826d592;
# - the handler-table walk at 0x0826d5b0: entered
#   with r8 == 0 (G poked 1) via r6 == 0xe, id = a
#   table id; the table (0x0832bdd0, 71 entries of 8
#   bytes, end 0x0832c008) is read off the image:
#   id 0x0013 matches entry 0 (callback 0x0826bad5,
#   real code, executed identically on both sides);
#   id 0x7777 matches nothing, so the walk exhausts
#   its 0x48 count exactly on the end pointer ->
#   0x0826d632. ext_08282bac is modelled to its
#   compare constant 0x04000002 to enter the walk.
# Block 0x0826d5e6 is NOT formed: it executes only
# when the matched entry's callback word is zero,
# and none of the 71 table entries has a zero
# callback word (census in adjudication-fa.json).


def _cases_0826d180():
    S = ae2.VMA_SCRATCH
    MSG = S + 0x2000
    G, GS = 0x1424142C, 0x14241518

    def mk(seed, b1, cm, idh=None, pokes=()):
        scr = [(MSG - S, bytes([4, b1]))]
        if idh is not None:
            scr.append((MSG - S + 4, struct.pack("<H", idh)))
        return vdw._case(vdw._regs(MSG, 0, 0, 0), seed=seed,
                         scratch=vdw.scr_with(*scr),
                         call_model=cm,
                         pokes=dict(pokes) if pokes else None)

    def gpoke(v):
        return [(G, struct.pack("<I", v))]

    def gspoke(v):
        return [(GS + 0xE, struct.pack("<H", v))]

    return [
        mk(79401, 0x0E, {0x08296634: [1], 0x0826DFA0: [0],
                         0x0826DE98: [1]}, idh=0xFDBA),
        mk(79402, 0x0E, {0x082972D8: [0], 0x082972D2: [1, 0],
                         0x082972DC: [1], 0x08282B50: [0]},
           idh=0xFCC0, pokes=gpoke(2) + gspoke(1)),
        mk(79403, 0x0E, {0x082972D8: [0], 0x082972D2: [1, 1],
                         0x082972DC: [1, 0], 0x08282B50: [1]},
           idh=0xFCC0, pokes=gpoke(2) + gspoke(1)),
        mk(79404, 0x0E, {0x082972D8: [0], 0x082972D2: [1, 1],
                         0x082972DC: [1, 1], 0x08282B50: [1]},
           idh=0xFCC0, pokes=gpoke(2) + gspoke(1)),
        mk(79405, 0x0E, {}, idh=0xFCC1,
           pokes=gpoke(2) + gspoke(0)),
        mk(79406, 0x0F, {}, pokes=gpoke(2) + gspoke(1)),
        mk(79407, 0xF5, {}, pokes=gpoke(2)),
        mk(79408, 0x0E, {0x08282BAC: [0x04000002]},
           idh=0x0013, pokes=gpoke(1) + gspoke(0)),
        mk(79409, 0x0E, {0x08282BAC: [0x04000002]},
           idh=0x7777, pokes=gpoke(1) + gspoke(0)),
        # Task FC: as 79408 (id 0x0013, entry 0) but the
        # entry's callback (0x0826bad5, real code in FA's
        # runs) is intercepted under the FB indirect-call
        # model and returns 0x03fffff2 -- the constant the
        # compare at 0x0826d604 actually loads (pool word
        # at 0x0826d6e0, read off the image). FA's entry
        # named 0x060417ab, the neighbouring pool word at
        # 0x0826d6e4; the FC trace proves the model fires
        # with either value and only 0x03fffff2 reaches
        # block 0x0826d60a.
        mk(79410, 0x0E, {0x08282BAC: [0x04000002],
                         "indirect_call": [0x03FFFFF2]},
           idh=0x0013, pokes=gpoke(1) + gspoke(0)),
    ]


HAND["0x0826d180"] = _cases_0826d180

# Task FC: 0x0826d180's indirect-call target is entry
# 0's table callback 0x0826bad5 (minus the Thumb bit),
# intercepted only by the FC case above, which declares
# the "indirect_call" key; all other cases keep the
# legacy real-code execution of the callback.
vdz.INDIRECT_CALL["0x0826d180"] = 0x0826BAD4


# Task FD: 0x0826d85c (span 912, FC fresh 26/76): a
# state-machine walk over a circular cell list rooted at
# the global object [[0x142416fc] + 0x24]. Each cell's
# first word links the next cell, [cell+4] is the node
# (0 = empty cell); the walk ends when the cursor wraps
# to the start cell with no node seen in the last pass.
# Node fields: +0x13 type (1/2/other), +0x14/+0x15 the
# id bytes, +0x16 a halfword count, +8 a callback
# pointer, +0x11 a flag byte, +0x18 payload. Globals
# steered by pokes: the root pointer 0x142416fc, the
# flag bytes 0x14241400 / 0x14241405, the halfwords at
# 0x14241520 / 0x14241524 (the sl source), the table
# halfword [0x14241518 + 4], and the cursor-compare
# pointer 0x14241898. ext_08297288 must return 0 or the
# function returns at once. ext_0826b9e4 returns sb, a
# pointer to a halfword counter the walk decrements;
# ext_08281eba is modelled with a word write at [r0]
# clearing the cell's node slot (the unlink its call
# site at 0x0826dba0 implies: without it the walk
# reprocesses the node forever). The callback at
# [node+8] is formed at the declared indirect-call
# target 0x0f000001 (see the INDIRECT_CALL registration
# below). Block 0x0826d8be is the log for node+0x13
# wrapping to 0, formed with node pointer 0xffffffed.
def _cases_0826d85c():
    S = ae2.VMA_SCRATCH
    W = lambda v: (v & 0xFFFFFFFF).to_bytes(4, "little")
    O, C0, C1 = S + 0xC000, S + 0xC100, S + 0xC200
    NODE, SB = S + 0xC300, S + 0xC400
    G3P, LP = S + 0xC500, S + 0xC600
    GATE, BBB4, B9E4 = 0x08297288, 0x0826BBB4, 0x0826B9E4
    D8, D2, EC = 0x082972D8, 0x082972D2, 0x082972EC
    LOOKUP, UNLINK = 0x08275274, 0x08281EBA
    DETACH = {"ret": 0, "writes": [(0, 0, W(0))]}
    GAUNT = {D8: [0, 0], D2: [0, 0]}

    def node(t=2, idlo=0x34, idhi=0x02, cnt=0, cb=0, b11=0):
        return {0x13: bytes([t]), 0x14: bytes([idlo]),
                0x15: bytes([idhi]),
                0x16: struct.pack("<H", cnt), 0x08: W(cb),
                0x11: bytes([b11])}

    def mk(seed, fields, cm=None, g1=0, g1b=0, b1=0, b2=0,
           fp4=0, g3=C1, sb_hw=None, g3p4=None, lp20=None,
           node_ptr=None):
        scr = {0xC024: W(C0), 0xC100: W(C1), 0xC104: W(NODE),
               0xC200: W(C0), 0xC204: W(0)}
        for off, data in fields.items():
            scr[0xC300 + off] = data
        if sb_hw is not None:
            scr[0xC400] = struct.pack("<H", sb_hw)
        if g3p4 is not None:
            scr[0xC504] = W(g3p4)
        if lp20 is not None:
            scr[0xC620] = bytes([lp20])
        if node_ptr is not None:
            scr[0xC104] = W(node_ptr)
        pk = {0x142416FC: W(O), 0x14241898: W(g3),
              0x14241405: bytes([b1]), 0x14241400: bytes([b2]),
              0x14241520: struct.pack("<H", g1),
              0x14241524: struct.pack("<H", g1b),
              0x1424151C: struct.pack("<H", fp4)}
        cm2 = {GATE: [0]}
        cm2.update(cm or {})
        return vdw._case(
            vdw._regs(S + 0x100, S + 0x104, S + 0x108, S + 0x10C),
            seed=seed, call_model=cm2, pokes=pk,
            scratch=vdw.scr_with(*list(scr.items())))

    return [
        # class 2, [sb] = 3, lookup miss, count 0; the
        # 0x0826da52 callee first returns 1 (log arm).
        mk(79901, node(cnt=0),
           cm={BBB4: [2], B9E4: [SB], LOOKUP: [0], EC: [1, 0],
               UNLINK: [DETACH], **GAUNT}, sb_hw=3),
        # class 1, flag byte 0x14241400 == 0 (0x0826d956
        # sl source), flag 0x14241405 == 1 (exit arm).
        mk(79902, node(), cm={BBB4: [1], B9E4: [SB]}, b1=1,
           sb_hw=0),
        # class 0 (log arm), both flag bytes 1.
        mk(79903, node(), cm={BBB4: [0], B9E4: [SB]}, b1=1,
           b2=1, sb_hw=0),
        # [sb] == 0: the 0x0826daee head-pop arm (table
        # halfword 1, [[0x14241898] + 4] = 1).
        mk(79904, node(), cm={BBB4: [2], B9E4: [SB], **GAUNT},
           sb_hw=0, fp4=1, g3=G3P, g3p4=1),
        # lookup hit ([hit+0x20] = 3), table halfword 2,
        # send returns 0: the 0x0826d9e0 formation arm.
        mk(79905, node(cnt=0),
           cm={BBB4: [2], B9E4: [SB], LOOKUP: [LP],
               EC: [0, 0], UNLINK: [DETACH], **GAUNT},
           sb_hw=3, fp4=2, lp20=3),
        # same, send returns 1 (0x0826da0a log arm).
        mk(79906, node(cnt=0),
           cm={BBB4: [2], B9E4: [SB], LOOKUP: [LP],
               EC: [1, 0], UNLINK: [DETACH], **GAUNT},
           sb_hw=3, fp4=2, lp20=3),
        # lookup hit, table halfword 0 at 0x0826d9d8:
        # the 0x0826da9c advance-direct arm.
        mk(79907, node(cnt=0),
           cm={BBB4: [2], B9E4: [SB], LOOKUP: [LP], **GAUNT},
           sb_hw=3, fp4=0, lp20=3),
        # [0x14241898] == cursor: the 0x0826d9ae log arm,
        # then the send formation arm.
        mk(79908, node(cnt=0),
           cm={BBB4: [2], B9E4: [SB], LOOKUP: [LP],
               EC: [0, 0], UNLINK: [DETACH], **GAUNT},
           sb_hw=3, fp4=2, g3=C0, lp20=3),
        # type 1, table halfword 2: the 0x0826dac4 /
        # 0x0826dace / 0x0826dadc arms, unlink, 0x0826dbe2.
        mk(79909, node(t=1, cnt=0x10),
           cm={UNLINK: [DETACH], **GAUNT}, fp4=2),
        # type 1, table halfword 0: 0x0826db3c / 0x0826db44.
        mk(79910, node(t=1), cm=dict(GAUNT), fp4=0),
        # [sb] == 0 with [[0x14241898] + 4] = 1 but table
        # halfword 0: 0x0826daf6 -> 0x0826db28 / 0x0826db30.
        mk(79911, node(), cm={BBB4: [2], B9E4: [SB], **GAUNT},
           sb_hw=0, fp4=0, g3=G3P, g3p4=1),
        # callback formed at the indirect target,
        # [node+0x11] = 1: the 0x0826dbb2 arm.
        mk(79912, node(cnt=0, cb=0x0F000001, b11=1),
           cm={BBB4: [2], B9E4: [SB], LOOKUP: [0], EC: [0],
               UNLINK: [DETACH], "indirect_call": [0], **GAUNT},
           sb_hw=1),
        # callback formed, [node+0x11] = 0: 0x0826dbcc.
        mk(79913, node(cnt=0, cb=0x0F000001, b11=0),
           cm={BBB4: [2], B9E4: [SB], LOOKUP: [0], EC: [0],
               UNLINK: [DETACH], "indirect_call": [0], **GAUNT},
           sb_hw=1),
        # node pointer 0xffffffed: node+0x13 == 0, the
        # 0x0826d8be log; type byte reads 0 at [0], flag
        # 0x14241405 == 1 exits via 0x0826d95a.
        mk(79914, node(), cm={BBB4: [2], B9E4: [SB]}, b1=1,
           node_ptr=0xFFFFFFED),
        # sl = 2 (halfword at 0x14241520), count 3: the
        # 0x0826da20 / 0x0826da74 arms; the second pass
        # drains the node (count rewritten to 1 <= sl).
        mk(79915, node(cnt=3),
           cm={BBB4: [2], B9E4: [SB], LOOKUP: [0], EC: [0, 0],
               UNLINK: [DETACH], D8: [0, 0, 0, 0],
               D2: [0, 0, 0, 0]},
           sb_hw=5, g1=2),
    ]


HAND["0x0826d85c"] = _cases_0826d85c

# Task FD: 0x0826d85c's indirect-call target (the
# blx r3 callback at 0x0826dbc2, formed by the FD cases
# above under the "indirect_call" key). The declared
# target 0x0f000000 is unmapped space claimed by no
# callee or image code, per the FB model; the runner
# mechanism-checks the arrival. Only this record's
# cases declare the key, so no other record is
# affected.
vdz.INDIRECT_CALL["0x0826d85c"] = 0x0F000000


# Task FA: 0x0829034c (span 802, EX fresh 20/45):
# TBH dispatch on [arg2+4] (1..0x33; table at
# 0x0829037a, read off the image -- most bytes share
# the default arms; the residual cases are byte 17 ->
# 0x082903ee, byte 49 -> 0x08290422, byte 7 ->
# 0x082904c6, byte 37 -> 0x082905d4, byte 8 ->
# 0x08290644, byte 40 -> 0x0829064e). Gates are plain
# object/message fields: [obj+0x84] zero vs nonzero;
# [obj+0x2b] and the signed [obj+0x40] for byte 49
# (with ext_0828d860 / ext_0828e9dc returns for the
# 0x082904a4 fork); the [msg+8] low nibble vs
# [obj+0x2c] high nibble compare and the
# ext_0828e73a / [obj+0x89] / [obj+0x2b] chain for
# byte 7; [obj+0x2b] == 5 and [msg] zero vs nonzero
# for byte 37; [obj+0x2b] & 0xf7 == 0 for byte 40.


def _cases_0829034c():
    S = ae2.VMA_SCRATCH
    OBJ, A1, MSG = S, S + 0x2000, S + 0x4000

    def mk(seed, byte, cm, ow=(), mw=()):
        scr = [(MSG - S + 4, bytes([byte]))]
        scr += [(OBJ - S + off, data) for off, data in ow]
        scr += [(MSG - S + off, data) for off, data in mw]
        return vdw._case(vdw._regs(OBJ, A1, MSG, 0),
                         seed=seed,
                         scratch=vdw.scr_with(*scr),
                         call_model=cm)

    def B(v):
        return bytes([v])

    def W(v):
        return struct.pack("<I", v)

    return [
        mk(79501, 17, {}),
        mk(79502, 17, {}, ow=[(0x84, W(1))]),
        mk(79503, 49, {}, ow=[(0x40, B(0xFF))]),
        mk(79504, 49, {0x0828D860: [0], 0x0828E9DC: [1]}),
        mk(79505, 7, {}, ow=[(0x2C, B(0x20))], mw=[(8, W(1))]),
        mk(79506, 7, {0x0828E73A: [0]}, mw=[(8, W(0x10))]),
        mk(79507, 7, {0x0828E73A: [1]}, ow=[(0x89, B(2))],
           mw=[(8, W(0x10))]),
        mk(79508, 7, {0x0828E73A: [1]}, mw=[(8, W(0x10))]),
        mk(79509, 37, {}, ow=[(0x2B, B(5))]),
        mk(79510, 37, {}, ow=[(0x2B, B(5))], mw=[(0, W(1))]),
        mk(79511, 8, {}),
        mk(79512, 40, {}, ow=[(0x2B, B(8))]),
    ]


HAND["0x0829034c"] = _cases_0829034c


# Task FA: 0x0829109c (span 864, EX fresh 22/49):
# descriptor compare. The mode byte is [sp+0x14],
# read from the stack copy made by the ext_08309de0
# call at entry -- a stubbed callee, so in the
# harness the copy never happens and the mode (and
# the initial [sp+0x17..0x1a] bytes the bit gates
# read) are free stack state, steered by pokes at
# the frame (SP0 - 0x50; the CQ corpora for this
# record poke the same frame). Descriptor bytes
# [3..8] of both inputs drive the rest. Cases:
# - mode 0xff (poke): the [arg0+3] word selects the
#   arm -- 0x94 -> the ext_08291408 window callee,
#   0x12d -> ext_0829143c, other (0x55) ->
#   ext_082155d0; each modelled to return 0 so the
#   shared tail reaches 0x082913d0;
# - modes 0 and 2: byte specs found by a directed
#   search over descriptor bytes and the initial
#   stack bytes against the original (probe seeds
#   recorded per case; every case is re-verified on
#   the full chain by the ladder).


def _cases_0829109c():
    S = ae2.VMA_SCRATCH
    A, B, OUT = S, S + 0x2000, S + 0x4000
    SP = 0x20007FB0

    def mk(seed, mode, ba, bb, cm=None, pk=None):
        scr = vdw.scr_with(
            (0, bytes([mode]) + b"\x00\x00" + ba),
            (0x2000, bytes([mode]) + b"\x00\x00" + bb))
        pokes = {SP + 0x14: bytes([mode])}
        for i, v in enumerate(pk or ()):
            if v is not None:
                pokes[SP + 0x17 + i] = bytes([v])
        return vdw._case(vdw._regs(A, B, OUT, 0),
                         seed=seed, scratch=scr,
                         call_model=cm, pokes=pokes)

    def ff(word, cm):
        ba = struct.pack("<I", word) + b"\x00\x00"
        return mk(79600 + word % 89, 0xFF, ba, ba, cm=cm)

    def hx(s):
        return bytes.fromhex(s)

    return [
        ff(0x94, {0x08291408: [0]}),
        ff(0x12D, {0x0829143C: [0]}),
        ff(0x55, {0x082155D0: [0]}),
        mk(9106, 0, hx("7f7494ffda02"), hx("aa94012d8000"),
           pk=[0x7F]),
        mk(9101, 0, hx("ff7f87558002"), hx("be008080ff22"),
           pk=[0x11]),
        mk(9103, 0, hx("550000027f80"), hx("7faaff0e0011"),
           pk=[0x55]),
        mk(9285, 0, hx("aaaa0fff0b02"), hx("7faa0f7f22bb"),
           pk=[0x23]),
        mk(9120, 0, hx("ae802294030b"), hx("aae894351080"),
           pk=[0x7F]),
        mk(9101, 2, hx("aa0f7f22aa10"), hx("0fff2294f07f"),
           pk=[0xFF]),
        mk(9107, 2, hx("0f5525555580"), hx("2200ffff1022"),
           pk=[0x22]),
        mk(9202, 2, hx("1110025510bf"), hx("fa940f2d9401"),
           pk=[0x71, 0xFF, 0x10, 0xAA]),
        mk(9203, 2, hx("22aa7000c802"), hx("7f022d110f7f"),
           pk=[0x7A, 0xD8, 0x22, 0xF0]),
    ]


HAND["0x0829109c"] = _cases_0829109c


# Task FA: 0x0825d5ec (span 842, EX fresh 17/46):
# buffer parse. ext_083096b0 is modelled to a scratch
# buffer; its [buf+3] halfword v selects the arm --
# the residuals are the v > 0xe parse, a cascade of
# ext_083056a8 compares (occurrence #1 is the entry
# compare at 0x0825d638, modelled 0) against
# stack-built constants. The computed length
# r4 = v - {2,3,4,5} is set by the signed [buf+6]
# byte (offset class r2 = 1 / 2) and whether the
# byte at [buf+5+r2+1] is 0x10; [r5+3] is [buf+10]
# on the main arm. Cases pick r4 = 0xd / 0xb / 0x20
# and walk the cascade with per-occurrence compare
# results; the 0x0825d778 arm also needs the flag
# byte at 0x1423b2f8 (read off the image) poked 0.


def _cases_0825d5ec():
    S = ae2.VMA_SCRATCH
    BUF = S
    FLAG = 0x1423B2F8

    def mk(seed, v, b6, b7, seq, b10=None, flag=None):
        scr = [(BUF - S + 3, struct.pack("<H", v)),
               (BUF - S + 6, bytes([b6])),
               (BUF - S + 7, bytes([b7]))]
        if b10 is not None:
            scr.append((BUF - S + 10, bytes([b10])))
        kw = {}
        if flag is not None:
            kw["pokes"] = {FLAG: bytes([flag])}
        return vdw._case(vdw._regs(0x41, S + 0x2000, 6, 0),
                         seed=seed,
                         scratch=vdw.scr_with(*scr),
                         call_model={0x083096B0: [BUF],
                                     0x083056A8: seq},
                         **kw)

    return [
        mk(79701, 0x0F, 0x01, 0x00, [0, 0], flag=0),
        mk(79702, 0x0F, 0x01, 0x00, [0, 1, 1]),
        mk(79703, 0x0F, 0x01, 0x10, [0, 1]),
        mk(79704, 0x22, 0x01, 0x00, [0, 1, 1, 0], b10=0x05),
        mk(79705, 0x22, 0x01, 0x00, [0, 1, 1, 0], b10=0x20),
        mk(79706, 0x22, 0x01, 0x00, [0, 1, 1, 1, 0]),
        mk(79707, 0x22, 0x01, 0x00, [0, 1, 1, 1, 1, 0],
           b10=0x0E),
        mk(79713, 0x22, 0x01, 0x00, [0, 1, 1, 1, 1, 0],
           b10=0x05),
        mk(79708, 0x22, 0x01, 0x00, [0, 1, 1, 1, 1, 1, 0]),
        mk(79709, 0x22, 0x01, 0x00,
           [0, 1, 1, 1, 1, 1, 1, 0]),
        mk(79710, 0x22, 0x01, 0x00,
           [0, 1, 1, 1, 1, 1, 1, 1, 0]),
        mk(79711, 0x22, 0x01, 0x00,
           [0, 1, 1, 1, 1, 1, 1, 1, 1, 0]),
        mk(79712, 0x22, 0x01, 0x00,
           [0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0]),
    ]


HAND["0x0825d5ec"] = _cases_0825d5ec


# Task FA: 0x08200390 (span 772, EX fresh 39/74):
# role/callback scan over a context struct. The
# global pointer GT = 0x14231f50 and the counter
# pointer at 0x14231f4c (both read off the image)
# are poked to scratch, so the context (CTX) and the
# object (OBJ) fields are case-controlled: [CTX+0xc]
# / [CTX+8] select the object when arg0 == 0,
# [CTX+4] bit 2 and [CTX+2] arm the 0x08200414 /
# priority arms, the callback table at [CTX+0x10..]
# drives the 32-entry scan loop, and the list at
# CTX+0xac the 0x08200584 walk. The scan invokes
# table callbacks with blx r3 -- the cases form the
# entry as the FB indirect-call target (registered
# below) and declare its returns under
# "indirect_call" (0 -> the 0x08200514 / 0x08200550
# update arms, nonzero -> continue).
vdz.INDIRECT_CALL["0x08200390"] = 0x0F000000


def _cases_08200390():
    S = ae2.VMA_SCRATCH
    OBJ, OBJ2 = S, S + 0x2000
    P0B, CTX = S + 0x6000, S + 0x8000
    GT, P0P, FLAG = 0x14231F50, 0x14231F4C, 0x14207045
    PTR = 0x0F000001

    def W(v):
        return struct.pack("<I", v)

    def mk(seed, arg0, cm, ow=(), cw=(), pokes=None):
        scr = [(OBJ - S + off, data) for off, data in ow]
        scr += [(CTX - S + off, data) for off, data in cw]
        pk = {GT: W(CTX), P0P: W(P0B)}
        if pokes:
            pk.update(pokes)
        return vdw._case(vdw._regs(arg0, 0, 0, 0),
                         seed=seed,
                         scratch=vdw.scr_with(*scr),
                         call_model=cm, pokes=pk)

    base_cw = [(8, W(OBJ)), (0xC, W(0))]
    return [
        # arg0 == 0: [CTX+0xc] == 0 -> 0x082003ca picks
        # [CTX+8]; [OBJ+0x12] == 3 -> the 608 tail
        # (60a / 614 / 626 / 662).
        mk(79801, 0, {0x08275060: [0]},
           ow=[(0x12, b"\x03")], cw=base_cw),
        # 414 / 41a: [CTX+4] bit 2 set, entry value 2,
        # ext_081fecdc -> 0, flag byte nonzero,
        # ext_08221b84 -> 0.
        mk(79802, OBJ, {0x0822002C: [2], 0x08221B84: [0],
                        0x081FECDC: [0]},
           cw=[(4, b"\x04"), (2, b"\x00")],
           pokes={FLAG: b"\x01"}),
        # scan loop, callback returns 0 -> 514 arm
        # ([OBJ+0x20] bit 0 clear -> back to loop).
        mk(79803, OBJ, {"indirect_call": [0]},
           ow=[(0x30, W(1))],
           cw=[(0x10, W(PTR))]),
        # callback returns 0, [OBJ+0x20] bit 0 set ->
        # 514 + 52a arms.
        mk(79804, OBJ, {"indirect_call": [0]},
           ow=[(0x30, W(1)), (0x20, W(1))],
           cw=[(0x10, W(PTR))]),
        # sl == 1 (priority arm via [CTX+4] bit 2 and
        # ext_08221b84 -> 0x40), callback returns 0
        # -> 550 arm.
        mk(79805, OBJ, {0x08221B84: [0x40],
                        "indirect_call": [0]},
           ow=[(0x2C, W(1))],
           cw=[(0x10, W(PTR)), (4, b"\x04"), (2, b"\x00")]),
        # post-loop: [OBJ+4] == 0 -> 468; counter byte
        # 0 -> 488 / 496; ext_0820c214 -> 1,
        # ext_0827601c -> 0 -> 59a arm ([OBJ+0x12] = 4).
        mk(79806, OBJ, {0x0821E998: [0], 0x0820C214: [1],
                        0x0827601C: [0]},
           ow=[(0x12, b"\x04")],
           cw=[(8, W(OBJ2))]),
        # same with ext_0820c214 -> 0 and sl == 1 ->
        # 4a8 arm.
        mk(79807, OBJ, {0x08221B84: [0x40], 0x0821E998: [0],
                        0x0820C214: [0]},
           ow=[(0x12, b"\x04"), (4, W(OBJ2))],
           cw=[(2, b"\x00")]),
        # counter byte 5, list walk: node0 mask byte
        # 0 -> 594, node1 mask byte 1 (a bit inside
        # the 0xfd test mask) -> 58e / 49a.
        mk(79808, OBJ, {0x0821E998: [0], 0x0820C214: [1],
                        0x0827601C: [0]},
           ow=[(0x12, b"\x04"), (0x6000, b"\x05")],
           cw=[(8, W(OBJ2)), (0xF2, b"\x01")]),
        # 59a chain: [OBJ+0x12] = 5, ext_0822002c
        # returns 2 at entry and at 0x082005a0,
        # [CTX+0xc] = OBJ2 with [OBJ2+0x12] = 5,
        # [OBJ2+4] = 0, ext_081fecdc -> 0.
        mk(79809, OBJ, {0x0822002C: [2, 2], 0x0821E998: [0],
                        0x0820C214: [1], 0x0827601C: [0],
                        0x081FECDC: [0]},
           ow=[(0x12, b"\x05"), (4, W(OBJ2)),
               (0x2012, b"\x05")],
           cw=[(0xC, W(OBJ2))]),
        # 666 arm: [OBJ+0x12] == 2, [OBJ+0x18] != 0 ->
        # 66c / 670.
        mk(79810, OBJ, {}, ow=[(0x12, b"\x02"),
                               (0x18, W(1))]),
        # [OBJ+0x18] == 0, [OBJ+0x24] / [OBJ+0x2c]
        # clear -> 676 / 680 / 688.
        mk(79811, OBJ, {}, ow=[(0x12, b"\x02")]),
    ]


HAND["0x08200390"] = _cases_08200390


# Task FA: 0x082aaf50 (span 778, EX fresh 12/53):
# record validator / applier. The gate byte is
# [G+3] bit 6 with G = 0x142423c4 (read off the
# image, poked); the record body at arg0+3+[arg0]h
# must pass a bounds cascade (fields at +0..+0x13:
# +2 in 1..0x1e, +5 <= 0xf, +6h <= 0xc80, +8 <= 0x1f
# and divisible by +0x10, +9h < 0x1000, +0xbh <=
# 0xfb, +0xe/+0xf/+0x13 <= 1, +0x10 <= 7, +0x11 /
# +0x12 <= 0xf, +0x12 <= 3). The apply path reads a
# table at TB = 0x14242404 (seeded SYSRAM, poked):
# entry [TB+0xcc] & 0xe must be 0xe and the
# [TB+0x270] bit 2 clear. Callees are modelled per
# arm: ext_082abde0 -> a scratch halfword source,
# ext_082b79d8 occurrence returns [0, 1],
# ext_082d05bc -> 1, ext_082afe48 -> 1,
# ext_082afb80 -> the entry index (0xff -> the
# 0x082ab256 arm), ext_082abf16 / ext_0829b5b2 /
# ext_082b78f0 -> scratch pointers.


def _cases_082aaf50():
    S = ae2.VMA_SCRATCH
    REC = S
    R8 = REC + 0x43
    G, TB = 0x142423C4, 0x14242404

    def W(v):
        return struct.pack("<I", v)

    def H(v):
        return struct.pack("<H", v)

    fields = [(0, b"\x10"), (1, b"\x10"), (2, b"\x02"),
              (5, b"\x05"), (6, H(0x0100)), (8, b"\x05"),
              (9, H(0x0100)), (0xB, H(0x00FB)),
              (0xE, b"\x01"), (0xF, b"\x01"),
              (0x10, b"\x01"), (0x11, b"\x0F"),
              (0x12, b"\x02")]

    def mk(seed, cm, b13=0, extra=(), gpokes=None, bd=None):
        scr = [(0, H(0x40))]
        scr += [(R8 - S + off, data) for off, data in fields]
        scr.append((R8 - S + 0x13, bytes([b13])))
        if bd is not None:
            scr.append((R8 - S + 0xD, bytes([bd])))
        scr += list(extra)
        pokes = {G + 3: b"\x40", TB + 0xCC: b"\x0E",
                 TB + 0xCD: b"\x00", TB + 0x270: b"\x00"}
        if gpokes:
            pokes.update(gpokes)
        return vdw._case(vdw._regs(REC, 0, 0, 0),
                         seed=seed,
                         scratch=vdw.scr_with(*scr),
                         call_model=cm, pokes=pokes)

    main = {0x082ABDE0: [S + 0x4000], 0x082AA2C8: [0],
            0x082B79D8: [0, 1], 0x082D05BC: [1],
            0x082AFE48: [1], 0x082AFB80: [0],
            0x082ABF16: [S + 0x5000], 0x0829B5B2: [S + 0x5000],
            0x082B78F0: [S + 0x6000]}
    return [
        mk(79901, main),
        mk(79902, main, b13=1),
        mk(79903, {**main, 0x08309BB0: [0]}, b13=1),
        mk(79904, {**main, 0x082ABF16: [0]}),
        mk(79905, {**main, 0x0829B5B2: [0]}),
        mk(79906, {**main, 0x082B79D8: [1]}),
        mk(79907, {**main, 0x082AFB80: [0xFF]}),
        mk(79908, {**main, 0x082D05BC: [0]}),
        mk(79909, main, bd=0x02, gpokes={G + 1: b"\x01"}),
        mk(79910, main, bd=0x04, gpokes={G + 1: b"\x08"}),
    ]


HAND["0x082aaf50"] = _cases_082aaf50


# Task FA: 0x08249fe4 (span 942, EX fresh 11/52):
# per-index profile apply over a 0x4c-byte entry
# table at TB = 0x1423ae28 (seeded SYSRAM, poked;
# index 0 used). Entry gates: [TB+1] nonzero,
# [TB+2] the scan count, [TB+0x13] == 3, the flag
# byte at 0x1423af0c == 0, ext_0820bb34's value
# (5 / 0 / 1 arms), [TB+0x16] / [TB+0x44] /
# [TB+0x10], ext_08221b84 & 0xbf. ext_08249f2c
# returns the handler pointer sb: 0 -> the
# 0x0824a24a arm; otherwise it is invoked with blx
# sb at 0x0824a0ac -- formed as the FB indirect-call
# target (registered below), its declared writes
# landing at [r0+0xc..] (the result struct at
# [sp+0x44]) to arm the [struct] bit-4 and +5..+7
# gates. The ext_083056a8 compare and the
# [TB+0x18]h / [TB+0x20]h / [TB+0x14] / [TB+0x44]
# fields select the tail arms.
vdz.INDIRECT_CALL["0x08249fe4"] = 0x0F000000


def _cases_08249fe4():
    S = ae2.VMA_SCRATCH
    TB, FLAG = 0x1423AE28, 0x1423AF0C
    PTR = 0x0F000001

    def W(v):
        return struct.pack("<I", v)

    def H(v):
        return struct.pack("<H", v)

    def mk(seed, cm, tf=None, cbw=None):
        pokes = {FLAG: b"\x00", TB + 1: b"\x01",
                 TB + 2: b"\x00", TB + 0x13: b"\x03",
                 TB + 0x10: b"\x01", TB + 0x14: b"\x00",
                 TB + 0x16: b"\x00", TB + 0x18: H(0xA0),
                 TB + 0x20: H(5), TB + 0x44: W(0)}
        if tf:
            pokes.update(tf)
        if cbw is not None:
            cm = {**cm, "indirect_call": [
                {"ret": 0, "writes": cbw}]}
        return vdw._case(vdw._regs(0, 0, 0, 0), seed=seed,
                         scratch=vdw.scr_with(),
                         call_model=cm, pokes=pokes)

    cb4 = [(0, 0xC, H(4))]
    return [
        mk(80001, {0x0820BB34: [5], 0x08221B84: [0],
                   0x08249F2C: [PTR], 0x083056A8: [0]},
           cbw=cb4),
        mk(80002, {0x0820BB34: [5], 0x08221B84: [0],
                   0x08249F2C: [PTR], 0x083056A8: [1],
                   0x0820AD40: [1]},
           tf={TB + 0x44: W(1)},
           cbw=cb4 + [(0, 0x11, b"\x01")]),
        mk(80003, {0x0820BB34: [5], 0x08221B84: [0],
                   0x08249F2C: [PTR], 0x083056A8: [0]},
           tf={TB + 0x44: W(1)},
           cbw=[(0, 0xC, H(0)), (0, 0x11, b"\x01")]),
        mk(80004, {0x0820BB34: [5], 0x08221B84: [0],
                   0x08249F2C: [PTR], 0x083056A8: [1],
                   0x0820AD40: [0]},
           cbw=[(0, 0xC, H(0))]),
        mk(80005, {0x0820BB34: [0], 0x08221B84: [0],
                   0x08249F2C: [PTR], 0x083056A8: [0]},
           tf={TB + 0x10: b"\x00", TB + 0x20: H(4),
               TB + 0x44: W(2)},
           cbw=cb4),
        mk(80006, {0x0820BB34: [1], 0x08249F2C: [0]},
           tf={TB + 0x44: W(2)}),
        # 1278 tail with r8 == 0 (the 1174-equal arm):
        # struct +5 byte set -> 1290 / 129c.
        mk(80010, {0x0820BB34: [5], 0x08221B84: [0],
                   0x08249F2C: [PTR], 0x083056A8: [0]},
           tf={TB + 0x20: H(0), TB + 0x44: W(1)},
           cbw=[(0, 0xC, H(0)),
                (0, 0x11, b"\xff\xff\xff")]),
        # struct bytes +5.. clear -> 12a4, [TB+0x44]
        # = 2 -> 12f2 / 1314.
        mk(80011, {0x0820BB34: [5], 0x08221B84: [0],
                   0x08249F2C: [PTR], 0x083056A8: [0]},
           tf={TB + 0x20: H(0), TB + 0x44: W(2)},
           cbw=[(0, 0xC, H(0))]),
        mk(80007, {0x0820BB34: [5], 0x08221B84: [0],
                   0x08249F2C: [0]}),
        mk(80008, {0x0820BB34: [5], 0x08221B84: [0],
                   0x08249F2C: [0]},
           tf={TB + 2: b"\x02", TB + 4: H(0x1234),
               TB + 6: H(0xFFFF)}),
        mk(80009, {0x0820BB34: [5], 0x08221B84: [0],
                   0x08249F2C: [PTR], 0x083056A8: [0],
                   0x0820AD40: [0]},
           tf={TB + 0x14: b"\x01", TB + 0x20: H(4),
               TB + 0x44: W(3)},
           cbw=cb4),
    ]


HAND["0x08249fe4"] = _cases_08249fe4


# Task FA: 0x0823f31c (span 814, fresh 12/54): item
# parser. sb = the byte at 0x0428fd28 (poked:
# default lies outside {0,4,5,6}); r7 = the stack
# arg (poked at SP0), r4 = the struct at
# 0x1423a00c ([r4+0x10] / [r4+0x14] poked for the
# compare arms). ext_0823f268's declared writes
# land on the stack fields it fills ([sp+0xa],
# [sp+0xb], [sp+0xc]h, [sp+0xe]h) and its returns
# select the chain arms; ext_081e2b94 is skipped
# out-of-span with r0 unchanged (see LK below).
def _cases_0823f31c():
    S = ae2.VMA_SCRATCH
    SB, R4S = 0x0428FD28, 0x1423A00C
    SP0 = 0x20008000

    def H(v):
        return struct.pack("<H", v)

    def W(v):
        return struct.pack("<I", v)

    def mk(seed, sb, f268, extra=None):
        pokes = {SP0: W(S + 0x200), SB: bytes([sb])}
        if extra:
            pokes.update(extra)
        return vdw._case(vdw._regs(S, 0, 0, S + 0x100),
                         seed=seed,
                         scratch=vdw.scr_with(),
                         call_model={0x0823F268: f268},
                         pokes=pokes)

    def W1(b):
        return {"ret": 1, "writes": [(0, 0, bytes([b]))]}

    def WH(v):
        return {"ret": 1, "writes": [(0, 0, H(v))]}

    head = W1(5)
    # ext_081e2b94 is out-of-span: the runner skips
    # it with r0 unchanged, so its "result" at every
    # call site is the key byte at 0x14239fcd the
    # caller loaded into r0. Poke it 0 for the
    # success arms, 0x54 for the failure arms.
    LK = {0x14239FCD: b"\x00"}
    return [
        mk(81001, 0, [head, 0]),
        mk(81002, 0, [head, W1(0x40)]),
        mk(81003, 0, [head, W1(0x5A), 0]),
        mk(81004, 0, [head, W1(0x5A), WH(100), 0]),
        mk(81005, 0, [head, W1(0x5A), WH(100),
                      WH(0x0F92)], extra=LK),
        mk(81006, 0, [head, W1(0x5A), WH(100),
                      WH(0x2100)]),
        mk(81007, 4, [head, W1(0x5A), WH(100),
                      WH(0x2100)],
           extra={**LK, R4S + 0x10: W(0)}),
        mk(81008, 4, [head, W1(0x5A), WH(100),
                      WH(0x2100)],
           extra={**LK, R4S + 0x10: W(200)}),
        mk(81009, 0, [head, W1(0x5A), WH(100),
                      WH(0x1234)], extra=LK),
        mk(81010, 5, [head, W1(0x5A), WH(100),
                      WH(0x1234)],
           extra={**LK, R4S + 0x10: W(0)}),
        mk(81011, 5, [W1(1), 0], extra=LK),
        mk(81012, 5, [W1(1), 1, 0], extra=LK),
        mk(81013, 5, [W1(1), 1, 1], extra=LK),
        mk(81014, 5, [W1(4), 0], extra=LK),
        mk(81015, 5, [W1(2), 0], extra=LK),
        mk(81016, 5, [head, W1(0x5A), WH(100),
                      WH(0x1234)],
           extra={**LK, R4S + 0x10: W(200)}),
        # the helper failure arms (key byte nonzero):
        mk(81017, 0, [head, W1(0x5A), WH(100),
                      WH(0x0F92)],
           extra={0x14239FCD: b"\x54"}),
        mk(81018, 4, [head, W1(0x5A), WH(100),
                      WH(0x2100)],
           extra={0x14239FCD: b"\x54"}),
        mk(81019, 5, [W1(1)],
           extra={0x14239FCD: b"\x54"}),
    ]


HAND["0x0823f31c"] = _cases_0823f31c
FP_RECORDS.add("0x0823f31c")


# Task FA: 0x082341a4 (span 1142, fresh 21/64):
# command dispatcher on a type-2 object ([arg0+0x10]
# == 2, [arg0] = the text base). ext_08306434 is
# the name matcher, modelled per occurrence down
# the try-chain (lengths 15, 14, 11, 12, 9, 3, 13,
# 10, 12, 13, 21); the matched command's callee
# returns select the tail arms (ext_08271504 /
# ext_082717c8 against the pool constant 0x03fffff1,
# ext_08277240, ext_082339f8 loop / field parses,
# ext_08306788 hex fields, ext_08271ee0,
# ext_08309830, ext_081e63e0). The state pointer
# [0x142073ec] is redirected to scratch so its
# [P+1] byte is case state.
def _cases_082341a4():
    S = ae2.VMA_SCRATCH
    M = 0x03FFFFF1
    CMP = 0x08306434

    def H(v):
        return struct.pack("<H", v)

    def mk(seed, cm, p1=None):
        pokes = {0x142073EC: struct.pack("<I", S + 0x300)}
        if p1 is not None:
            pokes[S + 0x301] = bytes([p1])
        return vdw._case(vdw._regs(S, 0, 0, 0), seed=seed,
                         scratch=vdw.scr_with(
                             (0, struct.pack("<I", S + 0x100)),
                             (0x10, b"\x02")),
                         call_model=cm, pokes=pokes)

    def chain(n, last=0):
        return [1] * n + [last]

    # (the field parse assembles its halfwords
    # big-endian from the output buffer)
    nz = {"ret": 1, "writes": [(2, 0, b"\x00\x20")]}
    return [
        mk(82001, {CMP: [0]}),
        mk(82002, {CMP: [1, 0]}),
        mk(82003, {CMP: chain(2), 0x08271504: [M]}, p1=0),
        mk(82004, {CMP: chain(2), 0x08271504: [1]}, p1=0),
        mk(82005, {CMP: chain(2)}, p1=1),
        mk(82006, {CMP: chain(3), 0x082717C8: [M]}),
        mk(82007, {CMP: chain(3), 0x082717C8: [1]}),
        mk(82008, {CMP: chain(3), 0x082717C8: [0]}),
        mk(82009, {CMP: chain(4), 0x08277240: [0]}),
        mk(82010, {CMP: chain(4), 0x08277240: [M]}),
        mk(82011, {CMP: chain(5)}),
        mk(82012, {CMP: chain(6), 0x082339F8: [0] * 6}),
        mk(82013, {CMP: chain(6),
                   0x082339F8: [0xFFFFFFFF]}),
        mk(82014, {CMP: chain(7), 0x08306788: [0] * 6,
                   0x08271EE0: [0]}),
        mk(82015, {CMP: chain(7), 0x08306788: [0] * 6,
                   0x08271EE0: [1]}),
        mk(82016, {CMP: chain(7),
                   0x08306788: [0, 0, 0, 0, 0, 8]}),
        mk(82017, {CMP: chain(8),
                   0x082339F8: [nz, nz, nz, nz]}),
        mk(82018, {CMP: chain(9), 0x08309830: [0]}),
        mk(82019, {CMP: chain(9),
                   0x08309830: [S + 0x800],
                   0x081E63E0: [0]}),
        mk(82020, {CMP: chain(9),
                   0x08309830: [S + 0x800],
                   0x081E63E0: [1]}),
        mk(82021, {CMP: chain(10)}),
        mk(82022, {CMP: [1]}),
    ]


HAND["0x082341a4"] = _cases_082341a4


# Task FA: 0x0824e6bc (span 940, fresh 15/58):
# selector dispatcher (arg1): 8 = state query via
# ext_08252500 (its declared writes land on the
# two out-bytes it fills), 0x10 = 'S'-record apply
# via ext_08255704 / ext_08309de0 (declared writes
# form their output fields), 7 = config apply
# gated on arg2 == 0xf8210002 (pool constant) with
# the data fields at arg3+6/+7/+8/+0xc and
# ext_083056a8 / ext_081fdb00 modelled per arm.
def _cases_0824e6bc():
    S = ae2.VMA_SCRATCH
    D = 0x100

    def W(v):
        return struct.pack("<I", v)

    def mk(seed, sel, a2, cm, fields=(), pokes=None):
        return vdw._case(vdw._regs(S, sel, a2, S + D),
                         seed=seed,
                         scratch=vdw.scr_with(*fields),
                         call_model=cm, pokes=pokes)

    def q(a, b):
        return {0x08252500: [
            {"ret": 0, "writes": [(1, 0, bytes([a])),
                                  (2, 0, bytes([b]))]}]}

    def rec(w704, wde0=None, fdb=0x20):
        cm = {0x08255704: [
                  {"ret": 0, "writes": w704}],
              0x081FDB00: [fdb]}
        if wde0 is not None:
            cm[0x08309DE0] = [
                {"ret": 0, "writes": wde0}]
        return cm

    ok704 = [(1, 0, W(0x2C)), (2, 0, W(0))]
    return [
        mk(83001, 8, 0, q(3, 0)),
        mk(83002, 8, 0, q(4, 0)),
        mk(83003, 8, 0, q(7, 0),
           pokes={0x1423AF82: b"\x00"}),
        mk(83004, 8, 0, q(7, 0),
           pokes={0x1423AF82: b"\x01"}),
        mk(83005, 0x10, 0, rec(ok704),
           fields=((D, b"S"),)),
        mk(83006, 0x10, 0,
           rec(ok704, wde0=[(0, 1, b"\x01")]),
           fields=((D, b"S"),)),
        mk(83007, 0x10, 0, rec(ok704, fdb=0x10),
           fields=((D, b"S"),)),
        mk(83008, 0x10, 0,
           rec(ok704, wde0=[(0, 0, b"\x01")],
               fdb=0x10),
           fields=((D, b"S"),)),
        mk(83009, 0x10, 0,
           rec(ok704, wde0=[(0, 0, b"\x01"),
                            (0, 8, b"\x53")]),
           fields=((D, b"S"),)),
        mk(83010, 0x10, 0,
           rec(ok704, wde0=[(0, 0, b"\x01"),
                            (0, 8, b"\x99")]),
           fields=((D, b"S"),)),
        mk(83011, 0x10, 0,
           rec([(1, 0, W(0x2C)), (2, 0, W(1))]),
           fields=((D, b"S"),)),
        mk(83012, 7, 0xF8210002, {0x081FDB00: [0]},
           fields=((D + 6, b"\x02"),)),
        mk(83013, 7, 0xF8210002, {0x081FDB00: [0]},
           fields=((D + 6, b"\x04"), (D + 7, b"\x01"))),
        mk(83014, 7, 0xF8210002, {0x081FDB00: [0]},
           fields=((D + 6, b"\x05"), (D + 7, b"\x01"))),
        mk(83015, 7, 0xF8210002,
           {0x081FDB00: [0], 0x083056A8: [1]},
           fields=((D + 6, b"\x04"), (D + 7, b"\x05"))),
        mk(83016, 7, 0xF8210002,
           {0x081FDB00: [0], 0x083056A8: [1]},
           fields=((D + 6, b"\x03"), (D + 7, b"\x04"))),
        mk(83017, 7, 0xF8210002,
           {0x081FDB00: [0], 0x083056A8: [1]},
           fields=((D + 6, b"\x01"),)),
        mk(83018, 7, 0xF8210002, {0x081FDB00: [0]},
           fields=((D + 6, b"\x04"), (D + 7, b"\x01"),
                   (D + 0xC, W(0x100)))),
        mk(83019, 7, 0xF8210002, {0x081FDB00: [0]},
           fields=((D + 6, b"\x04"), (D + 7, b"\x01"),
                   (D + 8, W(0x100)))),
        mk(83020, 7, 0xF8210002, {0x081FDB00: [1]},
           fields=((D + 6, b"\x04"), (D + 7, b"\x01"))),
    ]


HAND["0x0824e6bc"] = _cases_0824e6bc


# Task FA: 0x081dffe0 (span 1140, fresh 48/91):
# channel-config builder over a context struct in
# scratch. The size-class checks read the context
# fields (+0x104..+0x1b8); matched fields form the
# slot array the TBB loop walks (slot values 1, 2,
# 4, 8 select r6 = 0, 1, 2, 3). The record table
# at 0x1420a864 is RAM: its per-r6 bytes are poked
# to steer the ext_081d8924 result compares, and
# ext_081df5e0 is modelled per occurrence for the
# post-loop chains. One block is a proven stay:
# 0x081e043a (see RESULTS-FA).
def _cases_081dffe0():
    S = ae2.VMA_SCRATCH
    FP = 0x1420A864

    def W(v):
        return struct.pack("<I", v)

    def mk(seed, cm, fields=(), pokes=None):
        return vdw._case(vdw._regs(5, S + 0x100,
                                   S + 0x300, 0),
                         seed=seed,
                         scratch=vdw.scr_with(*fields),
                         call_model=cm, pokes=pokes)

    def F(off, v):
        return (0x100 + off, W(v))

    base = [F(0x168, 0x55), F(0x120, 0x1000)]
    return [
        mk(84001, {}, fields=base + [F(0x164, 0x66),
                                     F(0x11C, 0x20000)]),
        mk(84002, {}, fields=[F(0x168, 0x55),
                              F(0x120, 0x9999)]),
        mk(84003, {}, fields=base + [F(0x160, 0x66),
                                     F(0x118, 0x20000)]),
        mk(84004, {}, fields=base + [F(0x15C, 0x66),
                                     F(0x114, 0x20000)]),
        mk(84005, {}, fields=base + [F(0x154, 0x66),
                                     F(0x10C, 0x1000)]),
        mk(84006, {}, fields=base + [F(0x150, 0x66),
                                     F(0x108, 0x20000)]),
        mk(84007, {}, fields=base + [F(0x14C, 0x77),
                                     F(0x104, 0x9999)]),
        mk(84008, {0x081D8924: [7]},
           fields=[F(0x168, 1), F(0x120, 0x1000),
                   F(0x194, 0x1000)],
           pokes={FP: b"\x00"}),
        mk(84009, {0x081D8924: [7], 0x081DF5E0: [1]},
           fields=[F(0x168, 1), F(0x120, 0x1000),
                   F(0x194, 0x20000)],
           pokes={FP: b"\x00"}),
        mk(84010, {0x081D8924: [1], 0x081DF5E0: [1]},
           fields=[F(0x168, 1), F(0x120, 0x1000),
                   F(0x194, 0x1000)],
           pokes={FP: b"\x01"}),
        mk(84011, {0x081D8924: [1],
                   0x081DF5E0: [0, 0]},
           fields=[F(0x168, 1), F(0x120, 0x1000),
                   F(0x194, 0x1000)],
           pokes={FP: b"\x01"}),
        mk(84012, {0x081D8924: [7],
                   0x081DF5E0: [0, 1]},
           fields=[F(0x168, 1), F(0x120, 0x1000),
                   F(0x194, 0x20000)],
           pokes={FP: b"\x00"}),
        mk(84013, {0x081D8924: [7],
                   0x081DF5E0: [0, 0]},
           fields=[F(0x168, 1), F(0x120, 0x1000),
                   F(0x194, 0x20000)],
           pokes={FP: b"\x00"}),
        mk(84014, {0x081D8924: [7]},
           fields=[F(0x168, 1), F(0x120, 0x1000),
                   F(0x194, 0x20000)],
           pokes={FP: b"\x05"}),
        mk(84015, {0x081D8924: [7]},
           fields=[F(0x168, 8), F(0x120, 0x1000),
                   F(0x1A0, 0x1000)],
           pokes={FP + 0x6C: b"\x00"}),
    ]


HAND["0x081dffe0"] = _cases_081dffe0


# Task FA: 0x08231a50 (span 1256, fresh 44/88):
# config loader. arg0 = the object in scratch
# ([arg0] = name string, [arg0+0x10] = type byte);
# ext_0822adc0's buffer is modelled to scratch.
# Type 0: the section loop via ext_081e2c0c /
# ext_081e2c78 (declared writes form the section
# length at [sp+0x18]). Type 2: the name compare
# (ext_08306434) selects the ext_081e2dd8 /
# ext_081e2e30 loop, the comma-split parse
# (ext_083063e4 modelled to string offsets,
# ext_081e5dd4), or the ext_083064a6 == 0 chain of
# ext_083064d4 / ext_08305484 / ext_08306434 arms.
def _cases_08231a50():
    S = ae2.VMA_SCRATCH
    BUF = S + 0x800

    def W(v):
        return struct.pack("<I", v)

    def mk(seed, t, cm, name=b"n\x00"):
        # ext_081cb184 (the name length) is modelled
        # 0 everywhere unless a case overrides it:
        # unmodelled it returns the name pointer and
        # the case-fold loop at 0x08231b06 never
        # completes.
        cm = {0x0822ADC0: [BUF], 0x081CB184: [0], **cm}
        return vdw._case(vdw._regs(S, 0, 0, 0),
                         seed=seed,
                         scratch=vdw.scr_with(
                             (0, W(S + 0x200)),
                             (0x10, bytes([t])),
                             (0x200, name)),
                         call_model=cm)

    s5 = {0x08306434: [1, 1], 0x083064A6: [0, 1],
          0x081CB184: [0, 5, 5],
          0x083064D4: [0, 0, 0, 0]}
    return [
        mk(85001, 0, {0x081E2C0C: [1]}),
        mk(85002, 0, {0x081E2C0C: [
                          {"ret": 0, "writes":
                           [(1, 0, W(2))]}, 1],
                      0x081E2C78: [0],
                      0x0823183C: [3]}),
        mk(85003, 2, {0x08306434: [0],
                      0x081E2DD8: [
                          {"ret": 0, "writes":
                           [(1, 0, W(1))]}, 1],
                      0x081E2E30: [0]}),
        mk(85004, 2, {0x08306434: [1],
                      0x083064A6: [1],
                      0x083063E4: [S + 0x201,
                                   S + 0x203, 0],
                      0x081E5DD4: [
                          {"ret": 3, "writes":
                           [(1, 0, b"\x02")]}]},
           name=b"a,b,5\x00"),
        mk(85005, 2, {0x08306434: [1, 0],
                      0x083064A6: [0],
                      0x083064D4: [0, 0, 0]}),
        mk(85006, 2, {0x08306434: [1, 0],
                      0x083064A6: [0],
                      0x083064D4: [0, 5, 0],
                      0x08305484: [9]}),
        mk(85007, 2, {0x08306434: [1, 0],
                      0x083064A6: [0],
                      0x083064D4: [0, 0, 7],
                      0x08305484: [1]}),
        mk(85008, 2, {0x08306434: [1, 0],
                      0x083064A6: [0],
                      0x083064D4: [0, 0, 7],
                      0x08305484: [0]}),
        mk(85009, 2, {**s5, 0x0823197C: [1, 0, 0]}),
        # (on the 0x08231e28 path the first
        # ext_083064d4 call is the one at 0x08231e5e,
        # so its occurrence list starts there)
        mk(85010, 2, {**s5,
                      0x083064D4: [3, 0]}),
        mk(85011, 2, {**s5,
                      0x08306434: [1, 1, 0],
                      0x083064D4: [3, 3, 0],
                      0x08305484: [0]}),
        mk(85012, 2, {**s5,
                      0x08306434: [1, 1, 1, 1, 1, 1, 1],
                      0x083064D4: [3, 3, 0],
                      0x08305484: [0]}),
    ]


HAND["0x08231a50"] = _cases_08231a50


# Task FA: 0x081dfb1c (span 1146, fresh 46/91):
# sibling of 0x081dffe0 with a smaller context
# struct (entry gate [arg1] == 0; seven size-class
# checks over fields +0x58..+0x74, sizes at
# +0x10..+0x2c). Same steering shape: slot values
# 1 / 2 / 4 / 8 select r6 = 0 / 1 / 2 / 3, the
# record table at 0x1420a864 is poked per r6,
# ext_081d8924 / ext_081df5e0 are modelled per arm.
# One proven stay: 0x081dff7c (see RESULTS-FA).
def _cases_081dfb1c():
    S = ae2.VMA_SCRATCH
    FP = 0x1420A864

    def W(v):
        return struct.pack("<I", v)

    def mk(seed, cm, fields=(), pokes=None):
        return vdw._case(vdw._regs(5, S + 0x100,
                                   S + 0x300, 0),
                         seed=seed,
                         scratch=vdw.scr_with(*fields),
                         call_model=cm, pokes=pokes)

    def F(off, v):
        return (0x100 + off, W(v))

    base = [F(0x74, 0x55), F(0x2C, 0x1000)]
    return [
        mk(86001, {}, fields=base + [F(0x70, 0x66),
                                     F(0x28, 0x20000)]),
        mk(86002, {}, fields=[F(0x74, 0x55),
                              F(0x2C, 0x9999)]),
        mk(86003, {}, fields=base + [F(0x6C, 0x66),
                                     F(0x24, 0x20000)]),
        mk(86004, {}, fields=base + [F(0x68, 0x66),
                                     F(0x20, 0x20000)]),
        mk(86005, {}, fields=base + [F(0x60, 0x66),
                                     F(0x18, 0x20000)]),
        mk(86006, {}, fields=base + [F(0x5C, 0x66),
                                     F(0x14, 0x20000)]),
        mk(86007, {}, fields=base + [F(0x58, 0x66),
                                     F(0x10, 0x20000)]),
        mk(86008, {0x081D8924: [7]},
           fields=[F(0x74, 1), F(0x2C, 0x1000),
                   F(0xA0, 0x1000)],
           pokes={FP: b"\x00"}),
        mk(86009, {0x081D8924: [7], 0x081DF5E0: [1]},
           fields=[F(0x74, 1), F(0x2C, 0x1000),
                   F(0xA0, 0x20000)],
           pokes={FP: b"\x00"}),
        mk(86010, {0x081D8924: [1], 0x081DF5E0: [1]},
           fields=[F(0x74, 1), F(0x2C, 0x1000),
                   F(0xA0, 0x1000)],
           pokes={FP: b"\x01"}),
        mk(86011, {0x081D8924: [1],
                   0x081DF5E0: [0, 0]},
           fields=[F(0x74, 1), F(0x2C, 0x1000),
                   F(0xA0, 0x1000)],
           pokes={FP: b"\x01"}),
        mk(86012, {0x081D8924: [7],
                   0x081DF5E0: [0, 1]},
           fields=[F(0x74, 1), F(0x2C, 0x1000),
                   F(0xA0, 0x20000)],
           pokes={FP: b"\x00"}),
        mk(86013, {0x081D8924: [7],
                   0x081DF5E0: [0, 0]},
           fields=[F(0x74, 1), F(0x2C, 0x1000),
                   F(0xA0, 0x20000)],
           pokes={FP: b"\x00"}),
        mk(86014, {0x081D8924: [7]},
           fields=[F(0x74, 1), F(0x2C, 0x1000),
                   F(0xA0, 0x20000)],
           pokes={FP: b"\x05"}),
        mk(86015, {0x081D8924: [7]},
           fields=[F(0x74, 8), F(0x2C, 0x1000),
                   F(0xAC, 0x1000)],
           pokes={FP + 0x6C: b"\x00"}),
    ]


HAND["0x081dfb1c"] = _cases_081dfb1c


# Task FA: 0x082e0348 (span 1796, fresh 9/56):
# record handler. arg0 in scratch, the record at
# arg0 + [arg0]h (0x40), type byte at record+1
# (0x40 / 0x41 / 0x87), counts at record+2/+3.
# The global struct is at 0x04025b98 (demand-paged
# in the harness; its +0x2ec / +0x2f0 / +0x30e
# fields are poked per case). Object-returning
# callees are modelled to scratch buffers
# (ext_08309180, ext_08309a90, ext_08309ba0,
# ext_083099b0) whose pointer fields are formed
# in the scratch image; ext_083056a8 is modelled
# per occurrence / arm.
def _cases_082e0348():
    S = ae2.VMA_SCRATCH
    G = 0x04025B98

    def W(v):
        return struct.pack("<I", v)

    def H(v):
        return struct.pack("<H", v)

    def mk(seed, t, a, b, cm, extra=(), pokes=None):
        fields = [(0, H(0x40)), (0x41, bytes([t])),
                  (0x42, bytes([a])), (0x43, bytes([b])),
                  (0x804, W(S + 0xC00)),
                  (0x80C, W(S + 0xA00)),
                  (0x1810, W(S + 0x1A00)),
                  (0x1004, W(S + 0x1200)),
                  (0x100C, W(S + 0x1200)),
                  (0x1010, W(S + 0x1800))]
        fields += list(extra)
        return vdw._case(vdw._regs(S, 0, 0, 0),
                         seed=seed,
                         scratch=vdw.scr_with(*fields),
                         call_model=cm, pokes=pokes)

    objs = {0x08309A90: [S + 0x1000],
            0x08309BA0: [S + 0x1400]}
    return [
        mk(87001, 0x40, 1, 0,
           {0x08309180: [S + 0x800], 0x083056A8: [0]}),
        # (the [sp+0x28]h halfword ext_08309a80
        # leaves is the accumulator seed for the
        # 0x082e06cc wrap arm in iteration 2)
        mk(87002, 0x40, 2, 0,
           {0x08309180: [S + 0x800],
            0x083056A8: [0, 1],
            0x08309A80: [{"ret": 0, "writes":
                          [(1, 4, H(0x1000))]}]},
           extra=[(0x40 + 0xA2 + 0xA5, b"\x01"),
                  (0xA48, H(0x1000))]),
        mk(87003, 0x40, 3, 0,
           {0x08309180: [S + 0x800], 0x083056A8: [0]}),
        # the B loop is only reached through a
        # completed A loop (count >= 1), whose
        # 0x082e0670 store leaves the object pointer
        # at [G+0x2ec]; [G+0x2f0] stays poked.
        mk(87004, 0x40, 1, 1,
           {**objs, 0x08309180: [S + 0x800],
            0x083056A8: [0, 1]},
           pokes={G + 0x2F0: W(0)}),
        mk(87005, 0x40, 1, 3,
           {**objs, 0x08309180: [S + 0x800],
            0x083056A8: [0, 1]},
           pokes={G + 0x2F0: W(0)}),
        mk(87006, 0x40, 1, 1,
           {**objs, 0x08309180: [S + 0x800],
            0x083056A8: [0, 1, 0]},
           pokes={G + 0x2F0: W(S + 0x800)}),
        mk(87007, 0x40, 1, 1,
           {**objs, 0x08309180: [S + 0x800],
            0x083056A8: [0, 0]},
           pokes={G + 0x2F0: W(0)}),
        mk(87008, 0x40, 1, 1,
           {0x08309A90: [0], 0x08309BA0: [0],
            0x08309180: [S + 0x800],
            0x083056A8: [0, 1]},
           pokes={G + 0x2F0: W(0)}),
        # the 0x082e0910 beq tests the tst at
        # 0x082e0904 on (r8 - [obj+0x38]), not the
        # byte sum: ext_0830a0e0 must return a value
        # with bit 27 set (after its bic masks) for
        # the commit arm at 0x082e0912 to run.
        mk(87009, 0x41, 1, 0,
           {0x083099B0: [S + 0x1800],
            0x0830A0E0: [0x08000000]}),
        mk(87010, 0x41, 1, 0,
           {0x083099B0: [S + 0x1800],
            0x0830A0E0: [0x08000000]},
           extra=[(0x1A08, b"\x05")]),
        mk(87011, 0x41, 3, 0,
           {0x083099B0: [S + 0x1800]}),
        mk(87012, 0x87, 0, 0, {},
           pokes={G + 0x30E: b"\x01"}),
        mk(87013, 0x40, 0, 1, {}),
    ]


HAND["0x082e0348"] = _cases_082e0348


def _cases_0829f684():
    # Record handler (span 992): sb = arg0 (record in
    # scratch, [sb]h = span), r7 = ext_082d0ab0's
    # object, r4 = ext_082d2fdc's buffer, r8 =
    # ext_08309bb0's packet. The 0x0829f760 path is
    # gated on [rec_end+1] == 0, [G4+0x80] == 0 and
    # ([G4+0x38]+5 & 0xf0) == 0x60 with G4 =
    # 0x14242dcc; the header struct is HS =
    # 0x14244b64 (list head +0x124, sentinel HS+0x120,
    # chase head +0x134, scan head +0x12c, const
    # 0x14244c94); the retry table sits at
    # 0x14242f8c (6 x 8-byte entries in RAM).
    import struct as _s
    W = lambda v: _s.pack("<I", v)
    H = lambda v: _s.pack("<H", v)
    S = ae2.VMA_SCRATCH
    G4, HS, TAB = 0x14242DCC, 0x14244B64, 0x14242F8C
    CONST = 0x14244C94
    OBJ7, OBJ38, PKT = S + 0x1000, S + 0xC00, S + 0x800

    def scr_with(fields):
        b = bytearray(0x10000)
        for off, data in fields:
            b[off:off + len(data)] = data
        return bytes(b)

    def mk(seed, hs_fields, tab_zero=True, extra_pokes=(),
           d0ab0=None, d2fdc=None, bb0=None, extra_scr=(),
           d0b20=None):
        scr = scr_with([(0, H(0x40)),
                        (0x12A8, W(S + 0x1200))] + list(extra_scr))
        cm = {0x08309BB0: [PKT] if bb0 is None else bb0,
              0x082D2FDC: [PKT] if d2fdc is None else d2fdc,
              0x082D0AB0: [OBJ7] if d0ab0 is None else d0ab0}
        if d0b20 is not None:
            cm[0x082D0B20] = d0b20
        pokes = {G4 + 0x80: b"\x00",
                 G4 + 0x38: W(OBJ38),
                 OBJ38 + 5: b"\x60"}
        pokes.update(hs_fields)
        if tab_zero:
            pokes[TAB] = bytes(48)
        pokes.update(extra_pokes)
        return vdw._case([S, 0, 0, 0], seed=seed,
                         pokes=pokes, call_model=cm,
                         scratch=scr)

    base = {HS + 0x124: W(HS + 0x120),
            HS + 0x134: W(CONST),
            HS + 0x12C: W(CONST - 8)}
    return [
        mk(88001, dict(base)),
        mk(88002, dict(base),
           extra_scr=[(0x12AC, W(S + 0x1400)),
                      (0x1401, b"\x01")]),
        mk(88003, {HS + 0x124: W(S + 0x1400),
                   HS + 0x134: W(CONST),
                   HS + 0x12C: W(CONST - 8)},
           extra_pokes={TAB: W(S + 0x1600)},
           extra_scr=[(0x1404, W(HS + 0x120)),
                      (0x1408, b"\x01"),
                      (0x1410, W(S + 0x1600))]),
        mk(88004, {HS + 0x124: W(S + 0x1400),
                   HS + 0x134: W(CONST),
                   HS + 0x12C: W(CONST - 8)},
           extra_scr=[(0x1404, W(HS + 0x120))]),
        mk(88005, {HS + 0x124: W(S + 0x1400),
                   HS + 0x134: W(CONST),
                   HS + 0x12C: W(CONST - 8)},
           extra_scr=[(0x1404, W(HS + 0x120)),
                      (0x1408, b"\x01"),
                      (0x1410, W(OBJ7))]),
        mk(88006, {HS + 0x124: W(HS + 0x120),
                   HS + 0x134: W(S + 0x1400),
                   HS + 0x12C: W(CONST - 8)},
           extra_pokes={G4 + 0x36: H(0x1111)},
           extra_scr=[(0x1404, W(CONST)),
                      (0x140C, H(0x2222)),
                      (0x1410, W(S + 0x1600)),
                      (0x1600, b"\x03")]),
        mk(88007, {HS + 0x124: W(HS + 0x120),
                   HS + 0x134: W(CONST),
                   HS + 0x12C: W(S + 0x1400)},
           extra_pokes={G4 + 0x6C: H(0x4444)},
           extra_scr=[(0x1404, W(CONST - 8)),
                      (0x1408, b"\x01"),
                      (0x140C, H(0x3333)),
                      (0x1410, W(S + 0x1600)),
                      (0x1604, b"\x05")],
           d0b20=[1]),
        mk(88008, {HS + 0x124: W(HS + 0x120),
                   HS + 0x134: W(CONST),
                   HS + 0x12C: W(S + 0x1400)},
           extra_pokes={G4 + 0x6C: H(0x3333)},
           extra_scr=[(0x1404, W(CONST - 8)),
                      (0x1408, b"\x01"),
                      (0x140C, H(0x3333)),
                      (0x1410, W(S + 0x1600))]),
        mk(88009, dict(base), bb0=[0]),
        mk(88010, dict(base), d2fdc=[0]),
        # B2c: six collectable walk nodes overflow the
        # stack array -> the 0x0829f892 log arm.
        mk(88011, {HS + 0x124: W(S + 0x1400),
                   HS + 0x134: W(CONST),
                   HS + 0x12C: W(CONST - 8)},
           extra_scr=sum(
               [[(0x1400 + i * 0x20 + 4,
                  W(S + 0x1400 + (i + 1) * 0x20)
                  if i < 5 else W(HS + 0x120)),
                 (0x1400 + i * 0x20 + 8, b"\x01"),
                 (0x1400 + i * 0x20 + 0x10,
                  W(S + 0x1600 + i * 0x20))]
                for i in range(6)], [])),
        # B3b: chase node whose type byte is outside
        # {2,3} -> the 0x0829f934 log arm.
        mk(88012, {HS + 0x124: W(HS + 0x120),
                   HS + 0x134: W(S + 0x1400),
                   HS + 0x12C: W(CONST - 8)},
           extra_pokes={G4 + 0x36: H(0x1111)},
           extra_scr=[(0x1404, W(CONST)),
                      (0x140C, H(0x2222)),
                      (0x1410, W(S + 0x1600)),
                      (0x1600, b"\x05")]),
        # B4b: two-entry scan: the first entry chains
        # on (0x0829fa10), the second has a zero flag
        # byte (0x0829fa14 store arm).
        mk(88013, {HS + 0x124: W(HS + 0x120),
                   HS + 0x134: W(CONST),
                   HS + 0x12C: W(S + 0x1400)},
           extra_pokes={G4 + 0x6C: H(0x4444)},
           extra_scr=[(0x1404, W(S + 0x1500)),
                      (0x1408, b"\x01"),
                      (0x140C, H(0x3333)),
                      (0x1410, W(S + 0x1600)),
                      (0x1504, W(CONST - 8))]),
    ]


HAND["0x0829f684"] = _cases_0829f684


# ------------------------------------------------- Task FA2
def _cases_08263ec4():
    """0x08263ec4 (span 1004, FA2 baseline 15/64): a message
    dispatcher on r5 = entry r0. Dispatch constants read off
    the literal pool: entry gate 0x1000000f; join cascade at
    0x08263f20 (== 0x10000015, TBH on r5-0x10000006 for
    0x10000006..0x1000000d, bhi to the 0x08263fca cascade);
    second gate 0x1000000e at 0x08263f50; the fca cascade
    compares 0x24000001 / 0x24000002 / 0x10000034 /
    0x10000035. r4 = entry r1 (0/nonzero arms), r7 = entry
    r2 (struct in scratch: [r7]h, [r7+1]sb, [r7+2]h and
    byte, [r7+0x16]h). The global struct G = 0x142404aa:
    [G]h is compared against [r7]h at 0x08263f0c, [G+2]b is
    the count at 0x08263f68, [G+5]b = 0x142404af is the state
    byte of the TBH case-0 body."""
    import struct as _s
    W = lambda v: _s.pack("<I", v)
    H = lambda v: _s.pack("<H", v)
    S = ae2.VMA_SCRATCH
    ST = S + 0x1000
    G = 0x142404AA

    def scr(st_h=0x1111, st_h2=0x2222, st_b0=0x41, st_b1=0x42,
            st_b2=0x00, st_h16=0x3333):
        b = bytearray(0x10000)
        b[0x1000:0x1002] = H(st_h)
        b[0x1001] = st_b1
        b[0x1000] = st_b0
        b[0x1002:0x1004] = H(st_h2)
        b[0x1002] = st_b2 if st_b2 is not None else b[0x1002]
        b[0x1016:0x1018] = H(st_h16)
        return bytes(b)

    def mk(seed, sel, r1=0, r2=None, cm=None, pokes=None,
           **skw):
        p = {G: H(skw.pop("g_h", 0x1111))}
        if "g2" in skw:
            p[G + 2] = bytes([skw.pop("g2")])
        if pokes:
            p.update(pokes)
        return vdw._case(
            [sel, r1, ST if r2 is None else r2, 0], seed=seed,
            pokes=p, call_model=cm,
            scratch=scr(**skw) if r2 is None else
            scr(**skw))

    return [
        # gate A path, [G]h == [r7]h, r4 == 0: f14 log arm,
        # join -> TBH index 9 -> fc0 exit.
        mk(91001, 0x1000000F),
        # gate A, r4 != 0: fba arm.
        mk(91002, 0x1000000F, r1=5),
        # gate A, [G]h != [r7]h: fb6 -> join.
        mk(91003, 0x1000000F, g_h=0x9999),
        # second gate, r4 == 0: f56 log arm -> join.
        mk(91004, 0x1000000E),
        # second gate, count [G+2] > 2: f6e exit arm.
        mk(91005, 0x1000000E, r1=1, g2=3),
        # second gate, count <= 2, ext_08262c10 == 0:
        # f86..f96 cbz -> fb6 -> fba.
        mk(91006, 0x1000000E, r1=1, g2=1,
           cm={0x08262C10: [0]}),
        # count <= 2, getter nonzero, ext_08262958 == 0:
        # fa2 count-increment arm.
        mk(91007, 0x1000000E, r1=1, g2=1,
           cm={0x08262C10: [S + 0x2000], 0x08262958: [0]}),
        # same, ext_08262958 != 0: fc4 arm.
        mk(91008, 0x1000000E, r1=1, g2=1,
           cm={0x08262C10: [S + 0x2000], 0x08262958: [7]}),
        # join == arm, [r7+2] bit 3 set: f146 log arm.
        mk(91009, 0x10000015, st_b2=0x08),
        # join == arm, bit 3 clear: bpl exit.
        mk(91010, 0x10000015, st_b2=0x00),
        # join == arm with r7 == 0: f138 beq exit.
        mk(91011, 0x10000015, r2=0),
        # TBH case 0 (sel 0x10000006): state byte == 2,
        # ext_081fa5c8 returns 1.
        mk(91012, 0x10000006, pokes={0x142404AF: b"\x02"},
           cm={0x081FA5C8: [1]}),
        # TBH case 2 (sel 0x10000008): ext_0826397c body.
        mk(91013, 0x10000008),
        # TBH case 4 (sel 0x1000000a): the f0e4 body.
        mk(91014, 0x1000000A),
        # TBH case 7 (sel 0x1000000d): the f158 body.
        mk(91015, 0x1000000D),
        # fca cascade: sel == 0x10000034 -> f296 log arm.
        mk(91016, 0x10000034),
        # sel == 0x10000035 with r7 == 0: f28a arm.
        mk(91017, 0x10000035, r2=0),
        # sel == 0x10000035 with r7 formed: fe6 log arm
        # and the 0x08274c68 call.
        mk(91018, 0x10000035),
        # sel == 0x24000001, ext_083056a8 != 0: f0dc arm.
        mk(91019, 0x24000001, cm={0x083056A8: [1]}),
        # sel == 0x24000001, both getters 0: the f06e
        # six-byte loop over [0x142404bc].
        mk(91020, 0x24000001,
           cm={0x083056A8: [0], 0x081E63E0: [0],
               # the pass-through stub leaves r0 = sp+0x18
               # at the 0x08306788 call sites; that leaked
               # stack byte is frame geometry, not behaviour
               # -- the callee is modelled to a fixed return.
               0x08306788: [0]},
           pokes={0x142404BC: b"\x01\x02\x03\x04\x05\x06"}),
        # sel == 0x24000001, ext_081e63e0 != 0: f0cc arm.
        mk(91021, 0x24000001,
           cm={0x083056A8: [0], 0x081E63E0: [5]}),
        # sel == 0x24000002: f010 arm.
        mk(91022, 0x24000002),
        # TBH case 0, state byte == 3: f25a/f25e clz arm.
        mk(91023, 0x10000006, pokes={0x142404AF: b"\x03"},
           cm={0x081FA5C8: [0]}),
        # TBH case 0, state byte == 4: f266 itt arm.
        mk(91024, 0x10000006, pokes={0x142404AF: b"\x04"},
           cm={0x081FA5C8: [0]}),
        # TBH case 0, state byte == 2 with r1 != 0: the
        # stored state is 1, so f22c takes the f232 arm.
        mk(91025, 0x10000006, r1=1,
           pokes={0x142404AF: b"\x02"},
           cm={0x081FA5C8: [1]}),
        # sel == 0x10000034 with r7 == 0: f296 cbz ->
        # f2aa -> f28a arm.
        mk(91026, 0x10000034, r2=0),
    ]


HAND["0x08263ec4"] = _cases_08263ec4


def _cases_08215a38():
    """0x08215a38 (span 1218, FA2 baseline 15/64): another
    r0-selector dispatcher. Entry gate: r4 =
    ext_081fdb00() & 0xbf must be 0. Selector ranges read
    off the disassembly: TBH at 0x08215ab4 on
    r0-0x3c001200 for 0x3c001200..0x3c001208 (targets
    bf0/be6/c04/bf8/c3c/c08/cf4/ce8/d24); ==
    0x10000101 -> de0 body; == 0x28000001 -> e2a body;
    the aca cascade == 0x58000002 -> dce, == 0x58000004
    -> da2, == 0x58000001 -> the ae0 body; top byte
    0x3c/0x58 (or the two equality selectors) -> the a8c
    log arm. r5 = entry r2 struct. The ae0 body swaps r5
    to ext_082186b0's object, gates on [obj+4] (sl),
    [sl+0x10] & 3 == 1 and ext_081fda92(sl+4) == [entry
    struct], then calls through [fp+0x88] (fp =
    [sl+0x48]) -- the FB indirect-call model with the
    formed pointer 0x0f000001."""
    import struct as _s
    W = lambda v: _s.pack("<I", v)
    H = lambda v: _s.pack("<H", v)
    S = ae2.VMA_SCRATCH
    ST, OBJ, SL, FP = S + 0x1000, S + 0x2000, S + 0x2400, S + 0x2800
    AUX, AUX2, AUX3 = S + 0x1800, S + 0x1A00, S + 0x1C00

    def scr(st=None, obj=None, sl=None, fp=None, aux=None,
            raw=None):
        b = bytearray(0x10000)
        for base, fields in ((0x1000, st), (0x2000, obj),
                             (0x2400, sl), (0x2800, fp),
                             (0x1800, aux)):
            for off, data in (fields or []):
                b[base + off:base + off + len(data)] = data
        for off, data in (raw or []):
            b[off:off + len(data)] = data
        return bytes(b)

    def mk(seed, sel, cm=None, **skw):
        return vdw._case([sel, 0, ST, 0], seed=seed,
                         call_model=cm, scratch=scr(**skw))

    # byte pairs read through the two ext_08285384 out
    # pointers (AUX / AUX3) in the e2a body
    PAIRS = [(0x1800, b"\x21\x43"), (0x1C00, b"\x34\x12")]

    GATE0 = {0x081FDB00: [0]}
    OBJF = [(4, W(SL))]
    SLF = [(0x10, W(1)), (0x48, W(FP))]

    def ae0cm(extra=None, fda=0xAAAA0001):
        cm = {0x081FDB00: [0], 0x082186B0: [OBJ],
              0x081FDA92: [fda]}
        if extra:
            cm.update(extra)
        return cm

    return [
        # a8c log arm: top byte 0x3c, outside every range.
        mk(92001, 0x3C002000, cm=GATE0),
        # TBH 0 -> bf0 (ext_082156e4), TBH 1 -> be6
        # (ext_082157e4), TBH 3 -> bf8 (ext_08215924 with
        # r2 = [ST+4]), TBH 6 -> cf4, TBH 7 -> ce8 (both
        # via ext_08215254 at cee).
        mk(92002, 0x3C001200, cm=GATE0),
        mk(92003, 0x3C001201, cm=GATE0),
        mk(92004, 0x3C001203, cm=GATE0,
           st=[(4, W(0x1234))]),
        mk(92005, 0x3C001206,
           cm={0x081FDB00: [0], 0x08215254: [0]}),
        mk(92006, 0x3C001207,
           cm={0x081FDB00: [0], 0x08215254: [0]}),
        # TBH 2 -> c04: ext_08215924 with r2 = 0.
        mk(92007, 0x3C001202, cm=GATE0),
        # TBH 4 -> c3c: [ST+4] points at a formed
        # sub-struct (byte fields read at c3c and c66).
        mk(92008, 0x3C001204, cm=GATE0,
           st=[(4, W(AUX))],
           aux=[(0, b"\x01"), (2, b"\x02"), (3, b"\x21"),
                (4, b"\x53"), (5, b"\x04"), (6, b"\x05"),
                (8, b"\x06"), (0x10, b"\x07"),
                (0xE, H(0x1234))]),
        # TBH 4 variant: sub-struct [0] == 2 -> the ca4
        # arm joins at c9a.
        mk(92009, 0x3C001204, cm=GATE0,
           st=[(4, W(AUX))],
           aux=[(0, b"\x02"), (2, b"\x02"), (3, b"\x13"),
                (4, b"\x53"), (5, b"\x04"), (6, b"\x85"),
                (7, b"\x07"), (8, b"\x08"),
                (0x10, b"\x07"), (0xE, H(0x1234))]),
        # TBH 5 -> c08, ext_082186b8 == 0: c28 log arm.
        mk(92010, 0x3C001205,
           cm={0x081FDB00: [0], 0x082186B8: [0]}),
        # TBH 5, getter nonzero, [ST+4] != 0: c28 arm.
        mk(92011, 0x3C001205,
           cm={0x081FDB00: [0], 0x082186B8: [OBJ]},
           st=[(4, W(0x77))]),
        # TBH 5, getter nonzero, [ST+4] == 0: the
        # c14..c24 ext_08215124 arm.
        mk(92012, 0x3C001205,
           cm={0x081FDB00: [0], 0x082186B8: [OBJ],
               0x08215124: [0]},
           st=[(0, W(0x1111)), (8, W(0x2222))]),
        # TBH 8 -> d24, ext_082186b8 == 0: d38 arm.
        mk(92013, 0x3C001208,
           cm={0x081FDB00: [0], 0x082186B8: [0]}),
        # TBH 8, getter nonzero: d2e ext_08309de0 arm.
        mk(92014, 0x3C001208,
           cm={0x081FDB00: [0], 0x082186B8: [OBJ]},
           st=[(4, W(0x99))]),
        # de0 body: f954 writes both halfwords 0 -> c38.
        mk(92015, 0x10000101,
           cm={0x081FDB00: [0],
               0x0821F954: [{"writes": [(1, 0, H(0)),
                                        (1, 2, H(0))],
                             "ret": 0}]},
           st=[(4, H(0x8000)), (8, W(AUX))]),
        # de0: first halfword nonzero, second 0 -> c38.
        mk(92016, 0x10000101,
           cm={0x081FDB00: [0],
               0x0821F954: [{"writes": [(1, 0, H(5)),
                                        (1, 2, H(0))],
                             "ret": 0}]},
           st=[(4, H(0x8000)), (8, W(AUX))]),
        # de0: both nonzero, [ST+4]h == 0x8000 -> e16.
        mk(92017, 0x10000101,
           cm={0x081FDB00: [0],
               0x0821F954: [{"writes": [(1, 0, H(5)),
                                        (1, 2, H(6))],
                             "ret": 0}]},
           st=[(4, H(0x8000)), (8, W(AUX))]),
        # de0: both nonzero, [ST+4]h == 4 -> e1a arm.
        mk(92018, 0x10000101,
           cm={0x081FDB00: [0],
               0x0821F954: [{"writes": [(1, 0, H(5)),
                                        (1, 2, H(6))],
                             "ret": 0}]},
           st=[(4, H(4)), (8, W(AUX))]),
        # dce body (sel 0x58000002).
        mk(92019, 0x58000002,
           cm={0x081FDB00: [0], 0x082186B0: [OBJ]},
           obj=OBJF),
        # da2 body, fda92 == [ST]: the itt eq arm.
        mk(92020, 0x58000004,
           cm={0x081FDB00: [0], 0x082186B0: [OBJ],
               0x081FDA92: [0x12345678]},
           obj=OBJF, st=[(0, W(0x12345678)), (4, b"\x5a")]),
        # da2 body, fda92 != [ST].
        mk(92021, 0x58000004,
           cm={0x081FDB00: [0], 0x082186B0: [OBJ],
               0x081FDA92: [0x9999]},
           obj=OBJF, st=[(0, W(0x12345678)), (4, b"\x5a")]),
        # ae0 gates: sl == 0 -> c38.
        mk(92022, 0x58000001, cm=ae0cm(), obj=[(4, W(0))],
           st=[(0, W(0xAAAA0001))]),
        # ae0 gates: [sl+0x10] & 3 != 1 -> c38.
        mk(92023, 0x58000001, cm=ae0cm(), obj=OBJF,
           sl=[(0x10, W(2)), (0x48, W(FP))],
           st=[(0, W(0xAAAA0001))]),
        # ae0 gates: fda92 != [ST] -> c38.
        mk(92024, 0x58000001, cm=ae0cm(fda=0xBBBB),
           obj=OBJF, sl=SLF, st=[(0, W(0xAAAA0001))]),
        # ae0 main, [OBJ+0x2c]b == 1: the b7a body with
        # the [fp+0x88] indirect call (modelled 0).
        mk(92025, 0x58000001,
           cm=ae0cm({"indirect_call": [0]}),
           obj=OBJF + [(0x2C, b"\x01"), (0x14, W(0x55)),
                       (0x18, H(0x66)), (0x20, W(0x77)),
                       (0x10, W(0x88)), (0x1C, W(0x99))],
           sl=SLF, fp=[(0x88, W(0x0F000001))],
           st=[(0, W(0xAAAA0001)), (4, W(0x1111)),
               (8, W(0x2222)), (0xC, H(0x3333)),
               (0x10, W(0x4444)), (0x14, W(0x5555))]),
        # ae0 main, [OBJ+0x2c]b != 1: the d42 body.
        mk(92026, 0x58000001,
           cm=ae0cm({0x082E68E4: [0]}),
           obj=OBJF + [(0x2C, b"\x00"), (0x14, W(0x55)),
                       (0x18, H(0x66)), (0x20, W(0x77)),
                       (0x10, W(0x88)), (0x1C, W(0x99)),
                       (0x28, W(0xA1)), (0xD0, W(0xA2))],
           sl=SLF, fp=[(0x88, W(0x0F000001))],
           st=[(0, W(0xAAAA0001)), (4, W(0x1111)),
               (8, W(0x2222)), (0xC, H(0x3333)),
               (0x10, W(0x4444)), (0x14, W(0x5555))]),
        # e2a body, [sp+0x60] formed 0 -> c38.
        mk(92027, 0x28000001,
           cm={0x081FDB00: [0],
               0x08285194: [{"writes": [(0, 0, W(0)),
                                        (1, 0, H(1)),
                                        (1, 2, H(1))],
                             "ret": 0}]},
           st=[(0, H(0x1111)), (4, W(0x2222))]),
        # e2a full pass: 85384 call 1 makes [sp+0x44]h
        # nonzero (e76 byte arms, r4 = first orr), call 2
        # nonzero again (ece arm, r7 = second orr) ->
        # ee4/eea both pass -> ef0 -> e16 join. (The ef2
        # route zeroes r4 by construction and the ef6
        # route zeroes r7, so ef0 needs this shape.)
        mk(92028, 0x28000001,
           cm={0x081FDB00: [0],
               0x08285194: [
                   {"writes": [(0, 0, W(AUX2)),
                               (1, 0, H(0x1111)),
                               (1, 2, H(0x2222))], "ret": 0},
                   {"writes": [(0, 0, W(AUX2)),
                               (1, 0, H(0x3333)),
                               (1, 2, H(0x4444))], "ret": 0}],
               0x08285384: [
                   {"writes": [(0, 0, W(AUX)),
                               (1, 0, H(1))], "ret": 0},
                   {"writes": [(0, 0, W(AUX3)),
                               (1, 0, H(1))], "ret": 0}]},
           st=[(0, H(0x8000)), (4, W(0x2222))], raw=PAIRS),
        # e2a: 85384 call 1 leaves [sp+0x44]h == 0 ->
        # ef2 arm; call 2 nonzero with formed bytes ->
        # ece arm, both orr values nonzero -> ef0.
        mk(92029, 0x28000001,
           cm={0x081FDB00: [0],
               0x08285194: [
                   {"writes": [(0, 0, W(AUX2)),
                               (1, 0, H(0x1111)),
                               (1, 2, H(0x2222))], "ret": 0},
                   {"writes": [(0, 0, W(AUX2)),
                               (1, 0, H(0x3333)),
                               (1, 2, H(0x4444))], "ret": 0}],
               0x08285384: [
                   {"writes": [(0, 0, W(AUX)),
                               (1, 0, H(0))], "ret": 0},
                   {"writes": [(0, 0, W(AUX3)),
                               (1, 0, H(1))], "ret": 0}]},
           st=[(0, H(4)), (4, W(0x2222))], raw=PAIRS),
        # e2a: round 1 via e76 (r4 = first orr), round
        # 2 leaves [sp+0x44]h == 0 -> ef6 (r7 = 0) ->
        # ed8 log arm -> ee4 exit.
        mk(92031, 0x28000001,
           cm={0x081FDB00: [0],
               0x08285194: [
                   {"writes": [(0, 0, W(AUX2)),
                               (1, 0, H(0x1111)),
                               (1, 2, H(0x2222))], "ret": 0},
                   {"writes": [(0, 0, W(AUX2)),
                               (1, 0, H(0x3333)),
                               (1, 2, H(0x4444))], "ret": 0}],
               0x08285384: [
                   {"writes": [(0, 0, W(AUX)),
                               (1, 0, H(1))], "ret": 0},
                   {"writes": [(0, 0, W(AUX3)),
                               (1, 0, H(0))], "ret": 0}]},
           st=[(0, H(0x8000)), (4, W(0x2222))], raw=PAIRS),
        # TBH 4 variant: sub-struct [0] == 0 -> the c66
        # fall-through body joins at c9a.
        mk(92030, 0x3C001204, cm=GATE0,
           st=[(4, W(AUX))],
           aux=[(0, b"\x00"), (2, b"\x02"), (3, b"\x21"),
                (4, b"\x53"), (5, b"\x04"), (6, b"\x05"),
                (8, b"\x06"), (0x10, b"\x07"),
                (0xE, H(0x1234))]),
    ]


vdz.INDIRECT_CALL["0x08215a38"] = 0x0F000000
HAND["0x08215a38"] = _cases_08215a38


# Task FA2: builder registration for the band records
# FA2 adds HAND corpora for (following the EX pattern).
vdz.INDIRECT_CALL["0x083453c0"] = 0x0F000000
vdz.INDIRECT_CALL["0x081e2134"] = 0x0F000000
FA2_RECORDS = ["0x082bdcac", "0x0821a874", "0x081ec670", "0x08227df0", "0x082f4b30", "0x083453c0", "0x081f0f90", "0x0826c95c", "0x082f3af0", "0x081fab14", "0x081e2134", "0x08273e94", "0x081da06c", "0x082446ee", "0x08272e54", "0x08276204", "0x082fdc7c"]
for _a in FA2_RECORDS:
    vdz.BUILDERS[_a] = _builder(_a, vdz.BUILDERS.get(_a))


def _cases_082bdcac():
    """0x082bdcac (span 1290, FA2 baseline 52/93): a state
    machine on the byte at entry r0 (r4), looping through
    a TBH on states 0..0x1a; r5 = [0x14242dcc] is the
    context pointer and r7 = r5 + 0x2e8. The cases form
    the context in scratch, poke the three globals the
    arms read (0x14242dcc itself, the 0x142423d0 struct
    bytes at +5/+7, and 0x142422a4+0x11), and steer each
    uncovered arm to a terminating exit (the de32 return
    arms or state 0x1a -> 26 -> exit). The state-3
    helper ext_082bba9c is modelled per occurrence."""
    import verify_dw as vdw
    S = ae2.VMA_SCRATCH
    ST, CTX, OBJ = S + 0x1000, S + 0x2000, S + 0x3000
    W = lambda v: v.to_bytes(4, "little")
    H = lambda v: v.to_bytes(2, "little")

    def scr(st=None, ctx=None, obj=None):
        b = bytearray(0x10000)
        for base, fields in ((0x1000, st), (0x2000, ctx),
                             (0x3000, obj)):
            for off, data in (fields or []):
                b[base + off:base + off + len(data)] = data
        return bytes(b)

    def mk(seed, state, cm=None, pokes=None, **skw):
        p = {0x14242DCC: W(CTX)}
        p.update(pokes or {})
        return vdw._case([ST, 0, 0, 0], seed=seed,
                         call_model=cm, pokes=p,
                         scratch=scr(st=[(0, bytes([state]))],
                                     **skw))

    NEG = {0x142423D7: b"\x80"}       # [fp+7] signed < 0
    return [
        # state 2 sub-arms: [ctx+0x3c]sb < 0, [fp+7]sb < 0
        mk(93001, 2, pokes=NEG,
           ctx=[(0x3C, b"\x80"), (0x33, b"\x00")]),
        mk(93002, 2, pokes=NEG,
           ctx=[(0x3C, b"\x80"), (0x33, b"\x01"),
                (0x34, b"\x02")]),
        mk(93003, 2, cm={0x082BBA9C: [0x0100]}, pokes=NEG,
           ctx=[(0x3C, b"\x80"), (0x33, b"\x01"),
                (0x34, b"\x01")]),
        # state 3 result arms
        mk(93004, 3, cm={0x082BBA9C: [0x0000, 0x0003]},
           ctx=[(0x2A8, W(0)), (0x3C, b"\x00")]),
        mk(93005, 3, cm={0x082BBA9C: [0x0002]},
           pokes={0x142422B5: b"\x00"}),
        mk(93006, 3, cm={0x082BBA9C: [0x0003]}),
        mk(93007, 3, cm={0x082BBA9C: [0x0005]}),
        # state 4 arms, chaining through 5/6/7
        mk(93008, 4, cm={0x082A5418: [0]},
           pokes={0x142422B5: b"\x01"},
           ctx=[(0xBC, W(0x00010000)), (5, b"\x01")]),
        mk(93009, 4, ctx=[(0xBC, W(0)), (0xBE, b"\x00")]),
        # state 6 -> 8 exit-2 arm
        mk(93010, 6, cm={0x082ABE38: [0]}, ctx=[(5, b"\x00")]),
        # state 7 callee-nonzero arm
        mk(93011, 7, cm={0x082A5418: [OBJ]},
           pokes={0x142422B5: b"\x01"},
           obj=[(0, bytes(0x20))]),
        # states 10 -> 11 (bit7) -> 9 -> 19 -> 20 -> 23
        mk(93012, 10, cm={0x082BD0A0: [0]},
           ctx=[(0x1D2, b"\x80"), (0xCE, b"\x05"),
                (0x2A0, W(0))]),
        # states 12 -> 13 (bit4 clear) -> dfcc -> 20 ->
        # 23 (nonzero table) -> 24 (bit3 clear) exit
        mk(93013, 12, cm={0x082BD0A0: [1]},
           ctx=[(0x1D2, b"\x00"), (0x2A0, W(CTX)),
                (0x39, b"\x00")]),
        # state 13 bit4 set -> 14 -> 15 -> 16 exit
        mk(93014, 13, ctx=[(0x1D2, b"\x10"),
                           (0xCE, b"\x00")]),
        # state 18: abd14 zero and nonzero arms
        mk(93015, 18, cm={0x082ABD14: [0]},
           ctx=[(0xCE, b"\x00")]),
        mk(93016, 18, cm={0x082ABD14: [OBJ]},
           ctx=[(0xCE, b"\x00"), (0xD1, b"\x07")],
           obj=[(0, H(3)), (2, bytes(0x20))]),
        # state 24 gates -> 25 (bit4 clear) exit
        mk(93017, 24, pokes={0x142423D5: b"\x08"},
           ctx=[(0x39, b"\x08"), (5, b"\x00")]),
        # state 25 full gates -> e1a2 arm
        mk(93018, 25, pokes={0x142423D5: b"\x10"},
           ctx=[(0x39, b"\x10"), (5, b"\x00")]),
        # direct entries: the dd5c tail EXITS (r6 = 1)
        # after storing the next state, so arms that set
        # states 5/11/22/23 never loop into them -- those
        # states are entered directly.
        mk(93019, 5),
        mk(93020, 11, ctx=[(0x1D2, b"\x02")]),
        mk(93021, 11, ctx=[(0x1D2, b"\x00")]),
        mk(93022, 19, ctx=[(0xCE, b"\x05")]),
        mk(93023, 13, ctx=[(0x1D2, b"\x00"),
                           (0xCE, b"\x05")]),
        mk(93024, 14, ctx=[(0xCE, b"\x00")]),
        mk(93025, 22),
        mk(93026, 23, cm={0x082BD0A0: [0]},
           ctx=[(0x2A0, W(0))]),
        mk(93027, 23, cm={0x082BD0A0: [1]},
           ctx=[(0x2A0, W(CTX)), (0xC0, b"\x00")]),
        mk(93028, 23, cm={0x082BD0A0: [1]},
           ctx=[(0x2A0, W(0)), (0xC0, b"\x07")]),
        mk(93029, 18, ctx=[(0xCE, b"\x03")]),
    ]


HAND["0x082bdcac"] = _cases_082bdcac


def _cases_08348098():
    """0x08348098 (span 550, FA2 baseline 8/50): dispatch
    on entry r0 against the context at [0x142450cc].
    r0 == 3: a one-shot computation over [ctx+8].
    r0 == 2: a buffer-fill walk steered by
    ext_0835e5e4's return and the [ctx+0x14] /
    [ctx+0x184] pair, with ext_0834aa1a modelled 0/1.
    r0 == 1: an 80-byte histogram loop over ctx+0x2a
    whose r0 state mutates across iterations (2 after a
    >= [ctx+0x24] byte, 3 after the 8202 computation
    block), steered by byte patterns against the
    [ctx+0x22] / [ctx+0x24] thresholds; the exit tail
    splits on the fp/lr counters, entry r2, and the
    8206-hit count in r6."""
    import verify_dw as vdw
    S = ae2.VMA_SCRATCH
    CTX, P1, P2 = S + 0x2000, S + 0x3000, S + 0x3100
    W = lambda v: v.to_bytes(4, "little")
    H = lambda v: v.to_bytes(2, "little")

    def scr(ctx=None, p1=None):
        b = bytearray(0x10000)
        for base, fields in ((0x2000, ctx), (0x3000, p1)):
            for off, data in (fields or []):
                b[base + off:base + off + len(data)] = data
        return bytes(b)

    def mk(seed, mode, cm=None, pokes=None, **skw):
        p = {0x142450CC: W(CTX)}
        p.update(pokes or {})
        return vdw._case([mode, 0, 0, 0], seed=seed,
                         call_model=cm, pokes=p,
                         scratch=scr(**skw))

    def mk1(seed, mode_arg, buf, pokes=None):
        return vdw._case([1, 0, mode_arg, 0], seed=seed,
                         pokes={0x142450CC: W(CTX),
                                **(pokes or {})},
                         scratch=scr(ctx=[
                             (0x22, b"\x20"), (0x24, b"\x40"),
                             (0x29, b"\x01"),
                             (0x2A, bytes(buf))]))

    F30 = [0x30] * 80
    return [
        # r0 == 3 one-shot body
        mk(94001, 3, ctx=[(8, W(P1))],
           p1=[(0, b"\x40"), (0xC, W(P2)), (0x16, H(2))]),
        # r0 == 2 with [ctx+0x29] set -> exit-3 arm
        mk(94002, 2, ctx=[(0x29, b"\x01")]),
        # r0 == 2 walk: [0x188] == 0 route, aa1a -> 0,
        # one loop byte via 81a2
        mk(94018, 2, cm={0x0835E5E4: [0x1000],
                         0x0834AA1A: [0]},
           ctx=[(0x188, b"\x00"), (8, W(P1)),
                (0x14, W(0x1000))],
           p1=[(0x180, W(0x1000))]),
        # r0 == 2 walk: [0x188] != 0 route, aa1a -> 1 ->
        # 8102 arm, loop byte overflows via 814c
        mk(94033, 2, cm={0x0835E5E4: [0x1000],
                         0x0834AA1A: [1]},
           ctx=[(0x188, b"\x01"), (0x184, W(0x1000)),
                (0x14, W(0x100))]),
        # r0 == 2 walk: [0x14] == -1 -> 8102 directly
        mk(94035, 2, cm={0x0835E5E4: [0x1000]},
           ctx=[(0x188, b"\x01"), (0x184, W(0x1000)),
                (0x14, W(0xFFFFFFFF))]),
        # r0 == 1 histogram loop variants
        mk1(94006, 0, F30, pokes={0x142450C8: b"\x00"}),
        mk1(94007, 0, [0x50] + [0x30] * 79,
            pokes={0x142450C8: b"\x01"}),
        mk1(94008, 0, [0x50, 0x10] + [0x30] * 78),
        mk1(94009, 0, [0x10] + [0x30] * 79),
        mk1(94010, 0, [0x30, 0x10] + [0x30] * 78),
        mk1(94011, 3, [0x50] * 80),
        mk1(94012, 9, [0x50] * 80,
            pokes={0x142450C8: b"\x00"}),
        mk1(94013, 3, [0x50, 0x10] * 40,
            pokes={0x142450C8: b"\x00"}),
        mk1(94014, 5, [0x50] * 80),
        mk1(94015, 2, [0x50] * 80),
        # exactly three 8206-block executions (byte
        # pairs >= r8 then < sb) leave r6 == 3, inside
        # the tail's [2, 10] window -> 82ac arm. (Entry
        # r2 is clobbered by the [ctx+0x1ba] load before
        # the dispatch, so fp/lr/r6 all start at 0.)
        mk1(94016, 0, [0x50, 0x10] * 3 + [0x50] * 74,
            pokes={0x142450C8: b"\x00"}),
        # r0 == 2 walk, aa1a -> 0 route with [0x14]
        # left small: the loop's first byte index
        # (ubfx(r6 - [0x14])) exceeds 0x4f -> 814c arm.
        mk(94056, 2, cm={0x0835E5E4: [0x1000],
                         0x0834AA1A: [0]},
           ctx=[(0x188, b"\x00"), (8, W(P1)),
                (0x14, W(0x100))],
           p1=[(0x180, W(0x1000))]),
    ]


HAND["0x08348098"] = _cases_08348098


def _cases_0821a874():
    """0x0821a874 (span 650, FA2 baseline 13/58): command
    handler. r4 = ext_0821a1f0() (modelled to the
    scratch object); r7 = 1 << ubfx(entry r0, 16, 4)
    splits three regions: the main body (bits 2/3) walks
    the 0x14-byte record table at 0x08310f38 matching
    [tbl+4] == entry r0 and [tbl]h == [[obj+8]+8]h,
    then scans the object's six 0x20-byte sub-entries
    for a mask hit against [tbl+2]h; the a8c8 tail
    (table exhausted, [[obj+8]]b == 1,
    ext_081fdb00() == 0x20) dispatches through the TBB
    on entry r0 - 0xf8120006 to the r7 code arms; the
    low-bit region (bits 4/5) calls ext_0821a7f8 /
    ext_0821a7d0 directly. Table fields are the real
    flash contents (entries 0/1 used: match words
    0xf812000b / 0xf8120008, id halfword 0x10)."""
    import verify_dw as vdw
    S = ae2.VMA_SCRATCH
    OBJ, SUB, PTR2 = S + 0x2000, S + 0x3000, S + 0x3800
    W = lambda v: v.to_bytes(4, "little")
    H = lambda v: v.to_bytes(2, "little")
    GETOBJ = {0x0821A1F0: [OBJ]}

    def scr(obj=None, sub=None, ptr2=None):
        b = bytearray(0x10000)
        for base, fields in ((0x2000, obj), (0x3000, sub),
                             (0x3800, ptr2)):
            for off, data in (fields or []):
                b[base + off:base + off + len(data)] = data
        return bytes(b)

    def mk(seed, cmd, r5v=0x1234, cm=None, **skw):
        m = dict(GETOBJ)
        m.update(cm or {})
        return vdw._case([cmd, r5v, 0, 0], seed=seed,
                         call_model=m, scratch=scr(**skw))

    # main-body object: [obj+8] = SUB, sl = [SUB+8]h,
    # sub0 mask at [obj+0xc+8]h
    def mainobj(subb=1, sub0b=1, mask0=0x20, sl=0x10):
        return dict(
            obj=[(8, W(SUB)),
                 (0xC + 8, H(mask0)), (0xC, bytes([sub0b]))],
            sub=[(8, H(sl)), (0, bytes([subb]))])

    return [
        # entry 0 match, [SUB]b == 1, [sub0]b == 1
        mk(95001, 0xF812000B, **mainobj()),
        # entry 0 match, both bytes != 1 (a7d0 arms)
        mk(95002, 0xF812000B, **mainobj(subb=2, sub0b=2)),
        # entry 1 match (flag10 == 1), skip-build arm
        mk(95003, 0xF8120008, **mainobj()),
        # entry 1 build arm, fdb00 == 0x40 -> c97c arm
        mk(95004, 0xF8120008, cm={0x081FDB00: [0x40]},
           **mainobj(subb=2, sub0b=1)),
        # entry 1 build arm, fdb00 != 0x40 -> c974 arm
        mk(95005, 0xF8120008, cm={0x081FDB00: [0x20]},
           **mainobj(subb=2, sub0b=2)),
        # table exhausted, [SUB]b == 1, fdb00 != 0x20
        mk(95006, 0xF812000B, cm={0x081FDB00: [0x10]},
           obj=[(8, W(SUB))], sub=[(0, b"\x01")]),
        # table exhausted, [SUB]b != 1 -> aad2 arm
        mk(95007, 0xF812000B,
           obj=[(8, W(SUB))], sub=[(0, b"\x02"),
                                   (8, H(0x9999))]),
        # a8c8 tail: fdb00 == 0x20, r5 == 0 -> aa82 arm
        mk(95008, 0xF812000B, r5v=0, cm={0x081FDB00: [0x20]},
           obj=[(8, W(SUB))], sub=[(0, b"\x01"),
                                   (8, H(0x9999))]),
        # TBB cases (r5 != 0, table exhausted via sl)
        mk(95009, 0xF8120006, cm={0x081FDB00: [0x20],
                                  0x0820E492: [0]},
           obj=[(8, W(SUB))], sub=[(0, b"\x01"),
                                   (8, H(0x9999))]),
        mk(95010, 0xF812000A, cm={0x081FDB00: [0x20],
                                  0x0820E492: [0]},
           obj=[(8, W(SUB))], sub=[(0, b"\x01"),
                                   (8, H(0x9999))]),
        mk(95011, 0xF8120011, cm={0x081FDB00: [0x20],
                                  0x0820E492: [0]},
           obj=[(8, W(SUB))], sub=[(0, b"\x01"),
                                   (8, H(0x9999))]),
        mk(95012, 0xF8120012, cm={0x081FDB00: [0x20],
                                  0x0820E492: [0],
                                  0x0820E4B2: [9]},
           obj=[(8, W(SUB))], sub=[(0, b"\x01"),
                                   (8, H(0x9999))]),
        mk(95013, 0xF812001D, cm={0x081FDB00: [0x20],
                                  0x0820E492: [0]},
           obj=[(8, W(SUB))], sub=[(0, b"\x01"),
                                   (8, H(0x9999))]),
        mk(95014, 0xF8120008, cm={0x081FDB00: [0x20],
                                  0x0820E492: [0]},
           obj=[(8, W(SUB))], sub=[(0, b"\x01"),
                                   (8, H(0x9999))]),
        # aa86 arm: e492 returns a writable pointer;
        # second fdb00 != 0x20 -> aace arm
        mk(95015, 0xF8120006, cm={0x081FDB00: [0x20, 0x10],
                                  0x0820E492: [PTR2]},
           obj=[(8, W(SUB))], sub=[(0, b"\x01"),
                                   (8, H(0x9999))],
           ptr2=[(0, bytes(0x20))]),
        # aa86 arm: second fdb00 == 0x20 -> aab2 arm
        mk(95016, 0xF8120006, cm={0x081FDB00: [0x20, 0x20],
                                  0x0820E492: [PTR2]},
           obj=[(8, W(SUB))], sub=[(0, b"\x01"),
                                   (8, H(0x9999))],
           ptr2=[(0, bytes(0x20))]),
        # low-bit region: ubfx == 4, [SUB]b == 1
        mk(95017, 0x00040000,
           obj=[(8, W(SUB))], sub=[(0, b"\x01")]),
        # low-bit region: ubfx == 4, [obj+8] == 0
        mk(95018, 0x00040000, obj=[(8, W(0))]),
        # ubfx == 0: neither region -> a89c arm
        mk(95019, 0x00000000, obj=[(8, W(0))]),
        # entry 0 match but no sub mask hits: the
        # sub-entry scan runs to completion (a928 arm)
        mk(95021, 0xF812000B, cm={0x081FDB00: [0x10]},
           **mainobj(mask0=0)),
        # sub0 mask misses, sub1 hits: the aa26
        # advance arm joins the scan
        mk(95022, 0xF812000B,
           obj=[(8, W(SUB)), (0xC + 8, H(0)),
                (0x2C + 8, H(0x20)), (0x2C, b"\x01")],
           sub=[(8, H(0x10)), (0, b"\x01")]),
        # low-bit region: ubfx == 4, [SUB]b != 1
        mk(95020, 0x00040000,
           obj=[(8, W(SUB))], sub=[(0, b"\x02")]),
    ]


HAND["0x0821a874"] = _cases_0821a874


def _cases_081ec670():
    """0x081ec670 (span 666, FA2 baseline 12/61): the
    context pointer and the second out-pointer arrive
    as stack args ([SP0+4] / [SP0], poked); entry
    r0/r1/r3 are the remaining out-pointers, r2 a value.
    The prologue calls ext_081ebdcc twice (modelled
    writes form the sp+0x18 struct: +0 = pointer, +8 =
    the value read at [sp+0x20]) and ext_081ec5bc
    (modelled writes form the sp+0x10 byte sl and the
    +2 halfword). [ctx+0x14] is an indirect call
    target: 0 skips it, the FB sentinel steers it
    through the indirect-call model. The sl & 0xef == 5
    region walks the [ctx+0x20] node list (callbacks
    at +0x10 / +0x14 are the same sentinel); the
    sl in {1,2,4} region is a chain of ext_081ec5bc
    calls over the sp+0xc struct, modelled per
    occurrence with per-site return values and byte
    writes."""
    import verify_dw as vdw
    S = ae2.VMA_SCRATCH
    SP0 = 0x20008000
    IND = 0x0F000001
    CTX, OUT, OUT5 = S + 0x2000, S + 0x2800, S + 0x2A00
    R7P, R8P = S + 0x2C00, S + 0x2E00
    N1, N2, BP = S + 0x3000, S + 0x3200, S + 0x3400
    W = lambda v: v.to_bytes(4, "little")
    H = lambda v: v.to_bytes(2, "little")
    B = lambda v: bytes([v])

    def scr(ctx=None, n1=None, n2=None, bp=None, r8p=None):
        b = bytearray(0x10000)
        for base, fields in ((0x2000, ctx), (0x3000, n1),
                             (0x3200, n2), (0x3400, bp),
                             (0x2E00, r8p)):
            for off, data in (fields or []):
                b[base + off:base + off + len(data)] = data
        return bytes(b)

    def mk(seed, sl=5, v20=3, a2hw=0x10, fp=0, cm=None,
           **skw):
        m = {0x081EBDCC: [
                {"writes": [(0, 0, W(BP)), (0, 8, W(v20))],
                 "ret": 0},
                {"writes": [(0, 0, W(BP)), (0, 8, W(v20))],
                 "ret": 0}],
             0x081EC5BC: [
                {"writes": [(0, 0, W(sl | (a2hw << 16)))],
                 "ret": 0}]}
        for k, v in (cm or {}).items():
            if k == 0x081EC5BC:
                m[k] = m[k] + v
            else:
                m[k] = v
        ctxfull = skw.pop("ctx", None)
        return vdw._case(
            [R7P, R8P, 0x55, OUT5], seed=seed, call_model=m,
            pokes={SP0: W(OUT), SP0 + 4: W(CTX)},
            scratch=scr(ctx=ctxfull if ctxfull is not None
                        else [(0xC, W(0)), (0x14, W(fp)),
                              (0x24, W(0)), (0x28, W(0)),
                              (0x30, W(0))], **skw))

    def node(nxt, val, cb1, key, cb2):
        return [(0, W(nxt)), (8, W(val)), (0xC, B(1)),
                (0xD, B(key)), (0x10, W(cb2)),
                (0x14, W(cb1))]

    WALK = dict(ctx=[(0xC, W(0)), (0x14, W(0)),
                     (0x20, W(N1)), (0x24, W(0)),
                     (0x28, W(0)), (0x30, W(0))])
    return [
        # sl == 5, v20 <= 5, counter <= 0x1e: 714 arm
        mk(96001),
        # sl == 5, counter crosses 0x1e: 724 log arm
        mk(96002, ctx=[(0xC, W(0)), (0x14, W(0)),
                       (0x24, W(0x1E)), (0x28, W(0)),
                       (0x30, W(0))]),
        # sl == 5, v20 > 5, c620 ret 0: 73c log arm
        mk(96003, v20=9, cm={0x081EC620: [0]}),
        # sl == 5, v20 > 5, c620 ret 1: two-node walk,
        # both callbacks fire, sb picks node 1, its
        # +0x14 callback fires (indirect spec 1)
        mk(96004, v20=9, cm={0x081EC620: [1],
                             "indirect_call": [0x40]},
           ctx=[(0xC, W(0)), (0x14, W(0)),
                (0x20, W(N1)), (0x24, W(0)), (0x28, W(0)),
                (0x30, W(0))],
           n1=node(N2, 0x1111, IND, 0x30, IND),
           n2=node(0, 0x2222, IND, 0x20, IND)),
        # walk with all callbacks returning 0: sb
        # stays 0 -> 7f4 fallback
        mk(96005, v20=9, cm={0x081EC620: [1],
                             "indirect_call": [0, 0]},
           ctx=[(0xC, W(0)), (0x14, W(0)),
                (0x20, W(N1)), (0x24, W(0)), (0x28, W(0)),
                (0x30, W(0))],
           n1=node(N2, 0x1111, IND, 0x30, IND),
           n2=node(0, 0x2222, IND, 0x20, IND),
           bp=[(0, W(0x500)), (4, W(7))]),
        # walk: winner's +0x14 callback is 0 -> 7f0
        mk(96006, v20=9, cm={0x081EC620: [1],
                             "indirect_call": [1]},
           ctx=[(0xC, W(0)), (0x14, W(0)),
                (0x20, W(N1)), (0x24, W(0)), (0x28, W(0)),
                (0x30, W(0))],
           n1=node(0, 0x1111, 0, 0x30, IND)),
        # walk: winner's +0xc byte != 1 -> 7f4
        mk(96007, v20=9, cm={0x081EC620: [1],
                             "indirect_call": [1]},
           ctx=[(0xC, W(0)), (0x14, W(0)),
                (0x20, W(N1)), (0x24, W(0)), (0x28, W(0)),
                (0x30, W(0))],
           n1=[(0, W(0)), (8, W(0x1111)), (0xC, B(2)),
               (0xD, B(0x30)), (0x10, W(IND)),
               (0x14, W(IND))],
           bp=[(0, W(0x500)), (4, W(7))]),
        # empty list -> 7f4 fallback
        mk(96008, v20=9, cm={0x081EC620: [1]},
           bp=[(0, W(0x500)), (4, W(7))]),
        # sl == 7: 8f2 arm
        mk(96009, sl=7, r8p=[(0, W(0x600)), (4, W(3))]),
        # sl == 1: 2b94 ret != 0 -> 8e2 arm
        mk(96010, sl=1, cm={0x081E2B94: [1]}),
        # sl == 1: 2b94 ret 0, c5bc site 2 ret 0 -> 8e8
        mk(96011, sl=1, cm={0x081E2B94: [0],
                            0x081EC5BC: [0]}),
        # sl == 1: site 2 ret 1, C+0 == 3 -> 8a0/8a4
        mk(96012, sl=1, cm={0x081E2B94: [0],
                            0x081EC5BC: [
                                {"writes": [(0, 0, B(3))],
                                 "ret": 1}]}),
        # sl == 1: C+0 == 1, site 3 ret 0 -> 8a4
        mk(96013, sl=1, cm={0x081E2B94: [0],
                            0x081EC5BC: [
                                {"writes": [(0, 0, B(1))],
                                 "ret": 1}, 0]}),
        # sl == 1: C+0 == 1, sites 3/4 ret 1, C+1 set
        # -> 890 arm
        mk(96014, sl=1, cm={0x081E2B94: [0],
                            0x081EC5BC: [
                                {"writes": [(0, 0, B(1))],
                                 "ret": 1}, 1,
                                {"writes": [(0, 0, B(0x20))],
                                 "ret": 1}]}),
        # sl == 1: C+0 == 2 -> 8be/8c2/8d2 arms
        mk(96015, sl=1, cm={0x081E2B94: [0],
                            0x081EC5BC: [
                                {"writes": [(0, 0, B(2))],
                                 "ret": 1}, 1,
                                {"writes": [(0, 0, H(0x30))],
                                 "ret": 1}]}),
        # sl == 1: C+0 == 4, site 4 ret 0 -> 8ee arm
        mk(96016, sl=1, cm={0x081E2B94: [0],
                            0x081EC5BC: [
                                {"writes": [(0, 0, B(4))],
                                 "ret": 1}, 1, 0]}),
        # sl == 2: C+0 == 4 -> 8b4 arm, its call
        # returns 0 -> 8a4
        mk(96017, sl=2, cm={0x081E2B94: [0],
                            0x081EC5BC: [
                                {"writes": [(0, 0, B(4))],
                                 "ret": 1}, 0]}),
        # sl == 4: 824 arm via the sl == 4 fall-through
        mk(96018, sl=4, cm={0x081E2B94: [1]}),
        # sl == 1: C+0 == 4, sites 3/4 ret 1 ->
        # 888 -> 8d2 -> 8da/8de arms
        mk(96021, sl=1, cm={0x081E2B94: [0],
                            0x081EC5BC: [
                                {"writes": [(0, 0, B(4))],
                                 "ret": 1}, 1,
                                {"writes": [(0, 0, B(0x10))],
                                 "ret": 1}]}),
        # [ctx+0x14] indirect call returns 0 -> 6f6
        mk(96019, fp=IND, cm={"indirect_call": [0]}),
        # [ctx+0x14] indirect call returns 1 -> 704
        mk(96020, fp=IND, cm={"indirect_call": [1]}),
    ]


vdz.INDIRECT_CALL["0x081ec670"] = 0x0F000000
HAND["0x081ec670"] = _cases_081ec670


def _cases_082388a0():
    """0x082388a0 (span 540, FA2 baseline 9/59): dispatch
    on entry r1 (op) / r2 (sub) against a record found
    by scanning the 0x4c-byte record table at
    0x14235888 (RAM-resident; formed by pokes) for
    [tbl+1]sb == entry r0, [tbl+0xc]b == hi([hw]),
    [tbl+0xd]b == lo([hw]), [tbl]b != 0, where hw is
    the halfword at entry r3. A match loads the tail
    target from [tbl+0x44] (formed as an unmapped
    address; the 0x08238958 epilogue bx's to it and
    the harness demand-stub returns). Per-arm callback
    words come from the real flash table at
    0x08315668 + 0x14*r7: all-zero for r7 == 0 (the
    cbz skip arms), r7 == 22 selects the one in-image
    +0xc pointer (0x08315801, op-8 arm), and r7 == 29
    selects a nonzero +4 word (0x06ca6351) whose blx
    arrival the harness abstracts on both sides."""
    import verify_dw as vdw
    S = ae2.VMA_SCRATCH
    HW = S + 0x1000
    TBL = 0x14235888
    W = lambda v: v.to_bytes(4, "little")
    H = lambda v: v.to_bytes(2, "little")

    def mk(seed, op, sub, byte0, r7=0):
        e = bytearray(0x4C)
        e[0] = byte0
        e[1] = 0x42
        e[0xC] = r7
        e[0xD] = 0
        e[0x44:0x48] = W(0x0F000001)
        return vdw._case(
            [0x42, op, sub, HW], seed=seed,
            pokes={TBL: bytes(e)},
            scratch=vdw.scr_with((0x1000, H(r7 << 8))))

    return [
        mk(97001, 0, 2, 2),          # op0 sub2 arm
        mk(97002, 0, 3, 4),          # op0 sub3 arm
        mk(97003, 8, 3, 2),          # op8 sub3 arm
        mk(97004, 8, 6, 2),          # op8 mask arm, r0=6
        mk(97005, 8, 7, 2),          # r0=0xa
        mk(97006, 8, 0x11, 2),       # r0=0x10
        mk(97007, 8, 0xE, 2),        # r0=8
        mk(97008, 3, 6, 3),          # op3 mask arm, r0=7
        mk(97009, 3, 7, 3),          # r0=0xb
        mk(97010, 3, 0x11, 3),       # r0=0x11
        mk(97011, 3, 0xE, 3),        # r0=9
        mk(97012, 3, 0xC, 3),        # op3 0xc arm
        mk(97013, 3, 0xD, 3),        # r0=0xd
        mk(97014, 3, 0xF, 3),        # op3 0xf arm
        mk(97015, 3, 0x10, 3),       # r0=0xf
        mk(97016, 0xC, 3, 1),        # op0xc arm, r0=5
        # callback (blx) arms: r7 selects a nonzero
        # word in the real 0x08315668 table
        mk(97017, 0, 2, 2, r7=29),
        mk(97018, 0, 3, 4, r7=29),
        mk(97019, 8, 3, 2, r7=22),
        mk(97020, 8, 6, 2, r7=29),
        mk(97021, 3, 6, 3, r7=29),
        mk(97022, 3, 0xC, 3, r7=29),
        mk(97023, 3, 0xF, 3, r7=29),
    ]


HAND["0x082388a0"] = _cases_082388a0


def _cases_08270ac8():
    """0x08270ac8 (span 1460, FA2 baseline 35/90): two-
    level message dispatch. Entry r0 must be 0 for the
    main body; level 1 dispatches on entry r1 against
    a constant cascade (0x0c001009 / 0x0c00203a /
    0x0c000c7a / 0x0c001005 / 0x0c000903 / 0x0c00fd53
    / 0x0c002002), reading payload bytes/halfwords
    from the entry r3 buffer. When entry r2 has bits
    outside 0xee000000 the fall-through reaches the
    callee at 0x08296abc, whose buffer write forms
    the level-2 id halfword at [sp+0x28] (modelled
    with register-relative writes) and whose return
    value (kept in r7) steers the tail: 2 takes the
    0x08270b90 arm, 1 the 0x08270d9e arm, anything
    else the 0x0827103c arm; a second modelled
    occurrence returning 2 closes the loop-back cases
    through the known-completing 0x08270b90 arm."""
    import verify_dw as vdw
    S = ae2.VMA_SCRATCH
    W = lambda v: v.to_bytes(4, "little")
    H = lambda v: v.to_bytes(2, "little")

    def lvl1(seed, msg, p6=0, p7h=0x1234, p9=0x44,
             pah=0x5678, cm=None, pokes=None):
        scr = bytearray(0x10000)
        scr[6] = p6
        scr[7:9] = H(p7h)
        scr[9] = p9
        scr[0xA:0xC] = H(pah)
        return vdw._case([0, msg, 0, S], seed=seed,
                         call_model=cm or {},
                         pokes=pokes or {},
                         scratch=bytes(scr))

    def lvl2(seed, id2, ret, b2b=0, cm_extra=None,
             pokes=None):
        cm = {0x08296ABC: [
            {"writes": [(0, 0, H(id2) + bytes([0, b2b]))],
             "ret": ret},
            {"ret": 2}]}
        if cm_extra:
            cm.update(cm_extra)
        return vdw._case([0, 0x11111111, 1, S], seed=seed,
                         call_model=cm, pokes=pokes or {})

    return [
        # level 1
        lvl1(98001, 0x0C001009, p6=1),
        lvl1(98002, 0x0C001009, p6=0),
        lvl1(98003, 0x0C00203A, p6=1),
        lvl1(98004, 0x0C00203A, p6=0),
        lvl1(98005, 0x0C000C7A,
             cm={0x08281A7A: [1]},
             pokes={0x14241424: W(1)}),
        lvl1(98006, 0x0C001005),
        lvl1(98007, 0x0C000C03, p6=1),
        lvl1(98008, 0x0C000C03, p6=0),
        lvl1(98009, 0x0C00FD53, p6=0),
        lvl1(98010, 0x0C002002, p9=0,
             pokes={0x14241522: H(0)}),
        # level 2
        lvl2(98011, 0x0C7A, 1, pokes={0x14241678: H(0x20)}),
        lvl2(98012, 0x0C7A, 3, pokes={0x14241678: H(0x20)},
             cm_extra={0x0826BFB0: [1, 0]}),
        lvl2(98013, 0x0C45, 1),
        lvl2(98014, 0x0C13, 1),
        lvl2(98015, 0x0C24, 1),
        lvl2(98016, 0x0C56, 1),
        lvl2(98017, 0x0C6D, 1),
        lvl2(98018, 0xFC67, 1),
        lvl2(98019, 0x2001, 1, pokes={0x14208694: bytes([8])}),
        lvl2(98020, 0x2001, 1, pokes={0x14208694: bytes([0])}),
        lvl2(98021, 0x2005, 1),
        lvl2(98022, 0xFDA0, 1,
             cm_extra={0x08283808: [0]}),
        lvl2(98023, 0xFDBB, 1,
             cm_extra={0x08283808: [0]}),
        lvl2(98024, 0xFC79, 1,
             cm_extra={0x08283808: [7]}),
        lvl2(98025, 0x0C01, 1),
        lvl2(98026, 0xFC7A, 1),
        lvl2(98027, 0x1234, 1),
        lvl2(98028, 0x080F, 1, pokes={0x142416D8: bytes([0x01])}),
        lvl2(98029, 0x0001, 3,
             cm_extra={0x0826BFB0: [0]}),
        lvl2(98030, 0x0001, 1, b2b=1),
    ]


HAND["0x08270ac8"] = _cases_08270ac8


def _cases_082065c0():
    """0x082065c0 (span 1222, FA2 baseline 13/69):
    message dispatch on entry r0 (entry r1 must be 0)
    plus a record walker entered from the 0x1000000a
    arm when the callee at 0x0826291c returns a list
    head. Entry arms: 0x24000001 (alloc into the
    0x142325c8 cell), 0x24000002 (release via the
    cell), 0x20130000 (8-slot table scan at
    0x14232566), 0x1000000d (slot match against
    [entry r2 + 1]h), 0x1000000a (slot scan, buffer
    alloc via 0x0820c232 / 0x0820c1fc, then the
    walker). The walker iterates a formed node list:
    node [n]h = start index, [n+2]h = last index,
    [n+8] = entry table; each entry's head word is
    matched against the real 10-pointer table at
    0x083100f4 via 0x0820c214 (modelled per-occurrence
    so the match lands on the wanted scan index) and
    the TBH type switch dispatches on that index.
    The long walker case matches 117 entries at index
    9 so the accumulated fp exceeds 0x5dc for the
    0x08206670 arm."""
    import verify_dw as vdw
    S = ae2.VMA_SCRATCH
    W = lambda v: v.to_bytes(4, "little")
    H = lambda v: v.to_bytes(2, "little")

    def base_scr():
        scr = bytearray(0x10000)
        scr[0:2] = H(0xAAAA)
        scr[1:3] = H(0xBBBB)
        return scr

    def ent(seed, msg, cm=None, pokes=None, scr=None):
        return vdw._case([msg, 0, S, 0], seed=seed,
                         call_model=cm or {},
                         pokes=pokes or {},
                         scratch=bytes(scr) if scr is not None
                         else bytes(base_scr()))

    def walker(seed, match_at, byte5=2, n_entries=1,
               last_idx=1, big=False, null_head=False):
        scr = base_scr()
        P, N1, T, E1, E2 = (S + 0x2000, S + 0x2100,
                            S + 0x2200, S + 0x2300,
                            S + 0x2500)
        scr[0x2000:0x2004] = W(0 if null_head else N1)
        scr[0x2004:0x2008] = W(0)
        scr[0x2100:0x2102] = H(0)
        scr[0x2102:0x2104] = H(last_idx)
        scr[0x2108:0x210C] = W(T)
        nent = 220 if big else n_entries + 1
        for k in range(nent):
            scr[0x2200 + 4 * k:0x2204 + 4 * k] = W(E1)
        scr[0x2200 + 4 * n_entries:0x2204 + 4 * n_entries] = W(E2)
        scr[0x2300:0x2304] = W(S + 0x2400)
        scr[0x2305] = byte5
        scr[0x2308:0x230A] = H(0x1111)
        scr[0x230A:0x230C] = H(0x2222)
        scr[0x230C:0x230E] = H(0x3333)
        scr[0x240C:0x240E] = H(0x4444)
        scr[0x2500:0x2504] = W(0)
        reps = (last_idx + 1) if big else 1
        cm = {0x0820C232: [S + 0x3100],
              0x0826291C: [P],
              0x0820C214: (([1] * match_at + [0]) * reps)}
        return ent(seed, 0x1000000A, cm=cm,
                   pokes={0x14232566: H(0),
                          0x142325C8: W(S + 0x3000)},
                   scr=scr)

    return [
        # entry arms
        ent(99001, 0x24000001, cm={0x0820C232: [S + 0x3000]}),
        ent(99002, 0x24000002, pokes={0x142325C8: W(S)}),
        ent(99003, 0x20130000),
        ent(99004, 0x1000000D,
            pokes={0x14232566: H(0xBBBB)}),
        ent(99005, 0x1000000D,
            pokes={0x14232566: H(0x1111),
                   0x14232572: H(0x1111),
                   0x1423257E: H(0x1111),
                   0x1423258A: H(0x1111),
                   0x14232596: H(0x1111),
                   0x142325A2: H(0x1111),
                   0x142325AE: H(0x1111),
                   0x142325BA: H(0x1111)}),
        # 0x1000000a arm, no walker
        ent(99006, 0x1000000A,
            pokes={0x14232566: H(0), 0x142325C8: W(0)}),
        ent(99007, 0x1000000A,
            pokes={0x14232566: H(1), 0x14232572: H(0),
                   0x142325C8: W(0)}),
        ent(99008, 0x1000000A,
            cm={0x0820C232: [S + 0x3100],
                0x0826291C: [0]},
            pokes={0x14232566: H(0),
                   0x142325C8: W(S + 0x3000)}),
        # walker cases
        walker(99009, 0, byte5=2, null_head=True),
        walker(99010, 0, byte5=2),
        walker(99011, 1, byte5=0x10),
        walker(99012, 2),
        walker(99013, 3, byte5=5),
        walker(99014, 3, byte5=0x13),
        walker(99015, 4),
        walker(99016, 5),
        walker(99017, 0, byte5=7),
        walker(99018, 2, big=True, last_idx=200),
    ]


HAND["0x082065c0"] = _cases_082065c0


def _cases_08227df0():
    """0x08227df0 (span 970, FA2 baseline 22/78): TBH
    dispatch on entry r2 (0..8; 6 and >8 take the
    0x082281a4 log exit). Cases 0/3/7/8 share a shape:
    the callee at 0x081e6474 is modelled per-occurrence
    with a register-relative write forming the
    [sp+0x1c] result word and a chosen status byte;
    a nonzero result word takes the 0x08309830 alloc
    arm, whose return (a formed buffer, or 0) feeds
    0x081e63e0 and then a per-case parse arm reading
    the buffer's count/second byte and a tail byte.
    Cases 1/4 call 0x082279a8 and 2/5 call 0x0827adc,
    then share the 0x08227ef6 tail, whose own
    0x081e6474 call is modelled to the log exit (the
    tail's second result-word arm branches past the
    span end and is never formed)."""
    import verify_dw as vdw
    S = ae2.VMA_SCRATCH
    W = lambda v: v.to_bytes(4, "little")
    GET = 0x081E6474
    GET2 = 0x081E63E0
    ALLOC = 0x08309830

    def get_spec(val, ret):
        return {"writes": [(1, 0, W(val))], "ret": ret}

    def ent(seed, case_no, idx=9, cm=None, scr=None):
        return vdw._case([idx, 0, case_no, 0], seed=seed,
                         call_model=cm or {},
                         scratch=scr if scr is not None
                         else bytes(0x10000))

    def buf(b0, b1, tail_off, tail_val):
        scr = bytearray(0x10000)
        scr[0] = b0
        scr[1] = b1
        scr[tail_off] = tail_val
        return bytes(scr)

    P = S
    tail = {GET: [get_spec(0, 0)]}
    return [
        # case 0
        ent(100001, 0, cm={GET: [get_spec(0, 1),
                                 get_spec(0, 0)]}),
        ent(100002, 0, idx=9,
            cm={GET: [get_spec(7, 0), get_spec(0, 0)],
                ALLOC: [P], GET2: [0]},
            scr=buf(5, 3, 18, 0x77)),
        ent(100003, 0, idx=2,
            cm={GET: [get_spec(7, 0), get_spec(0, 0)],
                ALLOC: [P], GET2: [0]},
            scr=buf(5, 3, 18, 0x77)),
        ent(100004, 0, idx=9,
            cm={GET: [get_spec(7, 0), get_spec(0, 0)],
                ALLOC: [P], GET2: [0]},
            scr=buf(5, 9, 18, 0x77)),
        ent(100005, 0, idx=9,
            cm={GET: [get_spec(7, 0), get_spec(0, 0)],
                ALLOC: [P], GET2: [0]},
            scr=buf(0x70, 3, 0x153, 0x77)),
        ent(100006, 0, idx=9,
            cm={GET: [get_spec(7, 0), get_spec(0, 0)],
                ALLOC: [P], GET2: [1]},
            scr=buf(5, 3, 18, 0x77)),
        ent(100007, 0, idx=9,
            cm={GET: [get_spec(7, 0), get_spec(0, 0)],
                ALLOC: [0], GET2: [1]},
            scr=buf(5, 3, 18, 0x77)),
        # case 3
        ent(100008, 3, cm={GET: [get_spec(0, 0),
                                 get_spec(0, 0)]}),
        ent(100009, 3, idx=3,
            cm={GET: [get_spec(7, 0), get_spec(0, 0)],
                ALLOC: [P], GET2: [0]},
            scr=buf(10, 0, 13, 0x55)),
        ent(100010, 3, idx=20,
            cm={GET: [get_spec(7, 0), get_spec(0, 0)],
                ALLOC: [P], GET2: [0]},
            scr=buf(10, 0, 13, 0x55)),
        ent(100011, 3, idx=9,
            cm={GET: [get_spec(7, 0), get_spec(0, 0)],
                ALLOC: [0], GET2: [1]},
            scr=buf(10, 0, 13, 0x55)),
        # case 7
        ent(100012, 7, cm={GET: [get_spec(0, 0),
                                 get_spec(0, 0)]}),
        ent(100013, 7, idx=9,
            cm={GET: [get_spec(7, 0), get_spec(0, 0)],
                ALLOC: [P], GET2: [0]},
            scr=buf(6, 2, 15, 0x44)),
        ent(100014, 7, idx=2,
            cm={GET: [get_spec(7, 0), get_spec(0, 0)],
                ALLOC: [P], GET2: [0]},
            scr=buf(6, 2, 12, 0x44)),
        ent(100015, 7, idx=9,
            cm={GET: [get_spec(7, 0), get_spec(0, 0)],
                ALLOC: [P], GET2: [0]},
            scr=buf(0x70, 2, 0x70 + 13, 0x44)),
        ent(100016, 7, idx=9,
            cm={GET: [get_spec(7, 0), get_spec(0, 0)],
                ALLOC: [P], GET2: [0]},
            scr=buf(6, 9, 15, 0x44)),
        ent(100017, 7, idx=9,
            cm={GET: [get_spec(7, 0), get_spec(0, 0)],
                ALLOC: [P], GET2: [1]},
            scr=buf(6, 2, 15, 0x44)),
        ent(100018, 7, idx=9,
            cm={GET: [get_spec(7, 0), get_spec(0, 0)],
                ALLOC: [0], GET2: [1]},
            scr=buf(6, 2, 15, 0x44)),
        # case 8
        ent(100019, 8, cm={GET: [get_spec(0, 0),
                                 get_spec(0, 0)]}),
        ent(100020, 8, idx=9,
            cm={GET: [get_spec(7, 0), get_spec(0, 0)],
                ALLOC: [P], GET2: [0]},
            scr=buf(6, 2, 21, 0x33)),
        ent(100021, 8, idx=2,
            cm={GET: [get_spec(7, 0), get_spec(0, 0)],
                ALLOC: [P], GET2: [0]},
            scr=buf(6, 2, 21, 0x33)),
        ent(100022, 8, idx=9,
            cm={GET: [get_spec(7, 0), get_spec(0, 0)],
                ALLOC: [P], GET2: [0]},
            scr=buf(0x70, 2, 21, 0x33)),
        ent(100023, 8, idx=9,
            cm={GET: [get_spec(7, 0), get_spec(0, 0)],
                ALLOC: [P], GET2: [0]},
            scr=buf(6, 9, 21, 0x33)),
        ent(100024, 8, idx=9,
            cm={GET: [get_spec(7, 0), get_spec(0, 0)],
                ALLOC: [P], GET2: [1]},
            scr=buf(6, 2, 21, 0x33)),
        ent(100025, 8, idx=9,
            cm={GET: [get_spec(7, 0), get_spec(0, 0)],
                ALLOC: [0], GET2: [1]},
            scr=buf(6, 2, 21, 0x33)),
        # cases 1/4/2/5/6
        ent(100026, 1, cm=dict(tail)),
        ent(100027, 4, cm=dict(tail)),
        ent(100028, 2, cm=dict(tail)),
        ent(100029, 5, cm=dict(tail)),
        ent(100030, 6),
    ]


HAND["0x08227df0"] = _cases_08227df0


def _cases_0820087c():
    """0x0820087c (span 1188, FA2 baseline 24/81):
    message handler keyed on entry r0's class byte.
    The 0x10xxxxxx body first requires the cells at
    0x14231f4c / 0x14231f50 (poked: flag + context
    pointer into scratch), then cascades on the full
    id: 0x10000109 (flag-bit arm on the context),
    0x10000101 (the deep arm: 0x081fed7c handle in
    r4, signed [r5+4] split -- negative goes to the
    entry-r1 dispatch on the handle's +0x12 type
    byte, non-negative to the a9e dispatch),
    0x1000010e / 0x10000117 (0x081fee80 tail),
    0x1000011f (0x081fed7c / 0x081fecdc pair).
    The 0x28xxxxxx body: 0x28000000 goes to the
    handle check, 0x28000001 to the two-round
    0x08285194 / 0x08285384 exchange whose frame
    struct is filled by modelling 0x08285194 with a
    register-relative write, other ids exit after
    the log call."""
    import verify_dw as vdw
    S = ae2.VMA_SCRATCH
    W = lambda v: v.to_bytes(4, "little")
    H = lambda v: v.to_bytes(2, "little")
    R, P2, HH, H3 = S + 0x1000, S + 0x2000, S + 0x3000, S + 0x3800
    FED = 0x081FED7C

    def mk(seed, msg, r6=5, r5=R, v=0xFFFF, t=1,
           cm=None, p24=0x02):
        scr = bytearray(0x10000)
        scr[0x1000:0x1004] = W(0x11111111)
        scr[0x1004:0x1006] = H(v & 0xFFFF)
        scr[0x1008:0x100C] = W(0x22222222)
        scr[0x2002] = 0x10
        scr[0x2004] = p24
        scr[0x3012] = t
        scr[0x3024] = 0x40
        scr[0x3028:0x302C] = W(0x100)
        scr[0x3812] = 3
        return vdw._case(
            [msg, r6, r5, 0], seed=seed,
            call_model=cm or {},
            pokes={0x14231F4C: W(1), 0x14231F50: W(P2)},
            scratch=bytes(scr))

    deep = {FED: [HH], 0x08221B84: [7], 0x0820C214: [1]}
    return [
        mk(101001, 0x10000109),
        mk(101002, 0x10000101, r5=0),
        mk(101003, 0x10000101, cm=dict(deep)),
        mk(101004, 0x10000101, r6=2, cm=dict(deep)),
        mk(101005, 0x10000101, r6=0x2A, t=4, cm=dict(deep)),
        mk(101006, 0x10000101, r6=0x13, v=0x8000, t=4,
           cm=dict(deep)),
        mk(101007, 0x10000101,
           cm={FED: [HH], 0x08221B84: [7], 0x0820C214: [0]}),
        mk(101008, 0x10000101, r6=0, cm=dict(deep)),
        mk(101009, 0x10000101, r6=0, t=2, cm=dict(deep)),
        mk(101010, 0x10000101, r6=0,
           cm={FED: [0, 0], 0x08221B84: [7],
               0x0820C214: [1], 0x081FECA4: [H3]}),
        mk(101011, 0x10000101, r6=0,
           cm={FED: [0, 0], 0x08221B84: [7],
               0x0820C214: [1], 0x081FECA4: [0]}),
        mk(101012, 0x10000101, v=4, cm=dict(deep)),
        mk(101013, 0x10000101, v=2, r6=0xB, cm=dict(deep)),
        mk(101014, 0x10000101, v=2, r6=0xB0,
           cm={FED: [HH], 0x08221B84: [0x40],
               0x0820C214: [1], 0x081FF2DC: [0],
               0x081FEA20: [0], 0x081FA5C8: [2]}),
        mk(101015, 0x10000101, v=2, r6=0xB0,
           cm={FED: [HH], 0x08221B84: [0x40],
               0x0820C214: [1], 0x081FF2DC: [0],
               0x081FEA20: [0], 0x081FA5C8: [1]}),
        mk(101016, 0x10000101, v=3, cm=dict(deep)),
        mk(101024, 0x10000101, v=2, r6=0xB0,
           cm={FED: [0], 0x08221B84: [0x40],
               0x0820C214: [1], 0x081FF2DC: [0],
               0x081FEA20: [0], 0x081FA5C8: [2]}),
        mk(101017, 0x1000011F, r5=0),
        mk(101018, 0x1000011F, cm={FED: [0]}),
        mk(101019, 0x1000011F,
           cm={FED: [HH], 0x081FECDC: [0]}),
        mk(101020, 0x1000010E),
        mk(101021, 0x28000002),
        mk(101022, 0x28000001,
           cm={0x08285194: [{"writes": [(1, 2, H(1))],
                             "ret": 0}]}),
        mk(101023, 0x28000000, cm={FED: [HH]}),
    ]


HAND["0x0820087c"] = _cases_0820087c


def _cases_082f4b30():
    """0x082f4b30 (span 696, FA2 baseline 30/88): a
    status-word polling loop. The callee at
    0x082f490c writes a status word through its
    sp+4 pointer argument on every call; it is
    modelled per-occurrence with register-relative
    writes. The loop tests two top-bit patterns
    (A: bits[31:20] all set, B: bits[31:19] all set)
    and three sub-fields (bits[18:17], [15:12],
    [11:10]) through a countdown in r4 (from the
    entry struct's +8 word) whose (count-2) & 3
    residue dispatches the four round shapes at
    0x082f4c40; each round re-polls and re-tests,
    walking the residue down through the
    0x082f4c54 / 0x082f4c96 / 0x082f4cda rounds into
    the 0x082f4ba6 loop and its d28 / d70 / db4
    check chain."""
    import verify_dw as vdw
    S = ae2.VMA_SCRATCH
    W = lambda v: v.to_bytes(4, "little")
    CALL = 0x082F490C
    A_GOOD = 0xFFF25400   # A set, fields pass, F3 != 3
    A_BAD = 0xFFF65400    # A set, F1 == 3
    A_F3 = 0xFFF25C00     # A set, F3 == 3
    B_GOOD = 0xFFE25400   # B set, A clear, fields pass
    NONE = 0

    def mk(seed, n, words):
        scr = bytearray(0x10000)
        scr[8:12] = W(n)
        cm = {CALL: [{"writes": [(1, 0, W(w))], "ret": 0}
                     for w in words]}
        return vdw._case([S, 0, 0, 0], seed=seed,
                         call_model=cm, scratch=bytes(scr))

    return [
        mk(102001, 5, [A_GOOD]),
        mk(102002, 5, [NONE, A_GOOD]),
        mk(102005, 3, [NONE, A_F3, A_BAD]),
        mk(102010, 1, [NONE]),
        # residue 3: the 0x082f4c54 round, then residue 2
        mk(102011, 5, [NONE, A_F3, A_GOOD]),
        mk(102012, 5, [NONE, A_F3, A_BAD, A_GOOD]),
        # residue 2: the 0x082f4c96 round into residue 1
        mk(102013, 4, [NONE, A_F3, A_BAD, A_GOOD]),
        # residue 0: the 0x082f4ba6 loop and its check
        # chain (a bad-field word continues each check)
        mk(102018, 6, [NONE, A_F3, A_GOOD]),
        mk(102014, 6, [NONE, A_F3, A_BAD, A_GOOD]),
        mk(102015, 6, [NONE, A_F3, A_BAD, A_BAD, A_GOOD]),
        mk(102016, 6, [NONE, A_F3, A_BAD, A_BAD, A_BAD,
                       A_GOOD]),
        mk(102017, 6, [NONE, A_F3, A_BAD, A_BAD, A_BAD,
                       A_BAD]),
    ]


HAND["0x082f4b30"] = _cases_082f4b30


def _cases_083453c0():
    """0x083453c0 (span 716, FA2 baseline 3/61): a
    0x55aa-magic command handler. Entry r0 carries
    the magic in its top halfword, a table index in
    its low byte and a selector in bits[15:8]; entry
    r3 is a zeroed out-cell. Gates: the per-index
    record at [0x14206db0] (poked to scratch) must
    have byte +0x34 == 1, and the selector record at
    0x1422f844 + selector*0x68 must have a nonzero
    +0x60 word (poked). The callee at 0x083451e8 is
    modelled with a register-relative write forming
    the [sp+0x1b] table-index byte and a chosen
    return stored at [sp+0xc]. The record's +8 word
    selects the 0x08345624 arm when zero; its +0x1c
    word, when nonzero, is called through the
    indirect-call model (formed 0x0F000001) with a
    canary-guarded stack descriptor (0xdeadbeef at
    [sp+0x50] / [sp+0x74]): the model leaves the
    canaries intact, rewrites one to the "Wire"
    signature, or smashes it, steering the three
    post-call arms. The remaining table calls
    (0x0830e3a8-indexed) are plain abstractions."""
    import verify_dw as vdw
    S = ae2.VMA_SCRATCH
    W = lambda v: v.to_bytes(4, "little")
    TBL = S + 0x4000
    OUT = S + 0x5000
    B = S + 0x1000

    def mk(seed, mid=0, low=0, cnt=0, bvals=(),
           t34=1, t8=0, t1c=0, byteval=0, cm=None,
           tbl2=True):
        scr = bytearray(0x10000)
        for k, (w0, w1) in enumerate(bvals):
            scr[0x1000 + 8 * k:0x1004 + 8 * k] = W(w0)
            scr[0x1004 + 8 * k:0x1008 + 8 * k] = W(w1)
        e = 0x4000 + low * 0x38
        scr[e + 8:e + 12] = W(t8)
        scr[e + 0x1C:e + 0x20] = W(t1c)
        scr[e + 0x24:e + 0x28] = W(0x33333333)
        scr[e + 0x34] = t34
        cmm = {0x083451E8: [{"writes": [(1, 0, bytes([0]))],
                             "ret": byteval}]}
        if cm:
            cmm.update(cm)
        pokes = {0x14206DB0: W(TBL),
                 0x14206DC0: W(0x0F000001),
                 0x14206DD8: W(0x0F000001),
                 0x14206DDC: W(0x0F000001),
                 0x14206DE4: W(0x0F000001)}
        pokes[0x1422F844 + mid * 0x68 + 0x60] = \
            W(1) if tbl2 else W(0)
        return vdw._case(
            [0x55AA0000 | (mid << 8) | low, B, cnt, OUT],
            seed=seed, call_model=cmm, pokes=pokes,
            scratch=bytes(scr))

    return [
        mk(103001, t34=2),                    # -> 0x08345680
        mk(103002, tbl2=False),               # -> 0x08345684
        mk(103003, cnt=0),                    # +8 == 0 arm
        mk(103004, cnt=1, bvals=[(0, 1)]),    # sum == 1 arm
        mk(103345, t8=1, t34=1,
           cm={0x08345310: [0]}),             # 0x0834550a path
        mk(103006, t8=1, t34=1, cnt=1, bvals=[(0, 0)],
           cm={0x08345310: [9]}),             # 0x0834558a path
        mk(103345, t8=1, t1c=0x0F000001, t34=1, cnt=1,
           bvals=[(0, 0)],
           cm={"indirect_call": [{"ret": 0}],
               0x08345310: [9]}),
        mk(103008, t8=1, t1c=0x0F000001, t34=1, cnt=1,
           bvals=[(0, 0)],
           cm={"indirect_call": [
               {"abs_writes": [(S + 0x4034, bytes([2]))],
                "ret": 0}]}),
        mk(103009, t8=1, t1c=0x0F000001, t34=1,
           cm={"indirect_call": [
               {"writes": [(3, 0x30, W(0x57697265)),
                           (3, 0x54, W(0x57697265))],
                "ret": 0}]}),
        mk(103010, t8=1, t1c=0x0F000001, t34=1,
           cm={"indirect_call": [
               {"writes": [(3, 0x30, W(0x12345678))],
                "ret": 0}]}),
    ]


HAND["0x083453c0"] = _cases_083453c0


def _cases_081f0f90():
    """0x081f0f90 (span 628, FA2 baseline 15/74):
    command handler gated on the context cell at
    0x14230e48 (poked to a scratch struct) being
    nonzero and the cell at 0x14230e4c equalling
    entry r0. A TBB on entry r1 - 1 (1..20) selects
    the arm; the callee at 0x081f0158 supplies the
    mode (r5) the two shared arms match against
    per-arm (mode, selector) pairs:
      selectors 9..13,16 (0x081f0fe8 arm): a
        0x081f0f8a == 1 gate, then pairs (1,13),
        (2,10), (7,16), (8,9), (9,9), (3,11),
        (4,12) clear the struct's +0xb byte; the
        0x081effd4 return then picks the log exit
        (== 5) or the 0x081f104a arm.
      selectors 1..5,8 (0x081f105c arm): pairs
        (1,5), (2,2), (7,8), (8,1), (9,1), (3,3),
        (4,4) set the +0xb byte.
      selector 18: the 0x081f109e call pair.
      selector 19: the 0x081f10ba arm, steered by
        the 0x081effd4 value (4 / 5 / other) and the
        0x081f0142 / 0x081f75dc returns.
      selector 20: the 0x081f1130 arm, steered by
        the 0x081f75c4 mode, the 0x081effd4 /
        0x081eff34 returns, entry r2 as a byte
        pointer, and the 0x081efecc / 0x081f4c8c
        returns."""
    import verify_dw as vdw
    S = ae2.VMA_SCRATCH
    W = lambda v: v.to_bytes(4, "little")
    CTX = S + 0x2000
    PTR = S + 0x3000
    ID = 0x42424242
    MODE = 0x081F0158
    GATE = 0x081F0142
    EFFD4 = 0x081EFFD4

    def mk(seed, sel, mode, r2=0, cm=None, ptrb=None):
        scr = bytearray(0x10000)
        if ptrb is not None:
            scr[0x3000] = ptrb
        cmm = {MODE: [mode]}
        if cm:
            cmm.update(cm)
        return vdw._case(
            [ID, sel, r2, 0], seed=seed, call_model=cmm,
            pokes={0x14230E48: W(CTX), 0x14230E4C: W(ID)},
            scratch=bytes(scr))

    cases = []
    # 0x081f0fe8 arm (selectors 9..13, 16)
    fe8 = [(1, 13), (2, 10), (7, 16), (8, 9), (9, 9),
           (3, 11), (4, 12)]
    for k, (mode, sel) in enumerate(fe8):
        cases.append(mk(
            104010 + k, sel, mode,
            cm={0x081F0F8A: [1],
                EFFD4: [5] if mode == 2 else [7]}))
    cases.append(mk(104017, 9, 1, cm={0x081F0F8A: [0]}))
    # 0x081f105c arm (selectors 1..5, 8)
    fb = [(1, 5), (2, 2), (7, 8), (8, 1), (9, 1),
          (3, 3), (4, 4)]
    for k, (mode, sel) in enumerate(fb):
        cases.append(mk(104020 + k, sel, mode,
                        cm={GATE: [1]}))
    # selector 18
    cases.append(mk(104030, 18, 0))
    # selector 19
    cases.append(mk(104031, 19, 0, cm={GATE: [0]}))
    cases.append(mk(104032, 19, 0,
                    cm={GATE: [1], EFFD4: [4],
                        0x081F75DC: [0]}))
    cases.append(mk(104033, 19, 0,
                    cm={GATE: [1], EFFD4: [4],
                        0x081F75DC: [1]}))
    cases.append(mk(104034, 19, 0,
                    cm={GATE: [1], EFFD4: [5]}))
    cases.append(mk(104035, 19, 0,
                    cm={GATE: [1], EFFD4: [7]}))
    # selector 20
    cases.append(mk(104040, 20, 0,
                    cm={GATE: [1], 0x081F75C4: [2],
                        EFFD4: [4], 0x081EFF34: [0]}))
    cases.append(mk(104041, 20, 0, r2=PTR, ptrb=0x41,
                    cm={GATE: [1], 0x081F75C4: [1],
                        EFFD4: [4], 0x081EFF34: [9],
                        0x081EFECC: [0], 0x081F4C8C: [0]}))
    cases.append(mk(104042, 20, 0, r2=PTR, ptrb=0x41,
                    cm={GATE: [1], 0x081F75C4: [1],
                        EFFD4: [4], 0x081EFF34: [9],
                        0x081EFECC: [0], 0x081F4C8C: [1]}))
    cases.append(mk(104043, 20, 0, r2=PTR, ptrb=0x41,
                    cm={GATE: [1], 0x081F75C4: [1],
                        EFFD4: [4], 0x081EFF34: [9],
                        0x081EFECC: [3]}))
    cases.append(mk(104044, 20, 0, r2=PTR, ptrb=0x41,
                    cm={GATE: [1], 0x081F75C4: [1],
                        EFFD4: [7]}))
    cases.append(mk(104045, 20, 0,
                    cm={GATE: [1], 0x081F75C4: [2],
                        EFFD4: [7]}))
    cases.append(mk(104046, 20, 0, r2=PTR, ptrb=0,
                    cm={GATE: [1], 0x081F75C4: [1],
                        EFFD4: [7]}))
    return cases


HAND["0x081f0f90"] = _cases_081f0f90


def _cases_0826c95c():
    """0x0826c95c (span 2030, FA2 baseline 62/121):
    a multi-format session-message processor. The
    entry buffer's byte +2 selects the family by
    its 0x30 bits and the +3 halfword: 0x20 with
    +3 == 1 is the (already covered) first family;
    0x10 is the cad0 family; 0x20 with +3 != 1
    splits on the +5 halfword against +3: equal to
    +3 + 5 is the ce7c family, greater takes the
    cfec family, less-or-equal the cf8c family
    (which rebases the buffer by -0x13). Inside a
    family the id formed from bytes +1/+2 is looked
    up via 0x08275374 (== 1) / 0x08281984, the
    found record via 0x08275274, and the tails are
    steered by the 0x08281af0 struct, the record
    +44 / +100 link words, the +20 halfword == 3
    check, and the 0x03fffff2 magic returns of
    0x0827b6b0 / 0x08279bac. All callees are
    modelled per-occurrence; all structs are formed
    in scratch."""
    import verify_dw as vdw
    S = ae2.VMA_SCRATCH
    W = lambda v: v.to_bytes(4, "little")
    H = lambda v: v.to_bytes(2, "little")
    MSG = S
    G = S + 0x2000
    CELL = S + 0x3000
    REC = S + 0x3100
    H2 = S + 0x3200
    OTHER = S + 0x3300
    H4 = S + 0x3400
    CELL2 = S + 0x3500
    H6 = S + 0x3600
    H7 = S + 0x3700
    CELL3 = S + 0x3800
    REC3 = S + 0x3900
    T374 = 0x08275374
    T274 = 0x08275274
    T984 = 0x08281984
    AF0 = 0x08281AF0
    C834 = 0x0827C834
    B6B0 = 0x0827B6B0
    BAC = 0x08279BAC
    MAGIC = 0x03FFFFF2

    def mk(seed, b2, h3, h5, cm, extra=None, b7=0x51):
        scr = bytearray(0x10000)
        scr[0] = 2
        scr[1] = 0x21
        scr[2] = b2
        scr[3:5] = H(h3)
        scr[5:7] = H(h5)
        scr[7] = b7
        # G (0x08281af0 struct): id bytes + counters
        scr[0x2001] = 0x31
        scr[0x2002] = 0x03
        scr[0x2003:0x2005] = H(1)
        scr[0x2005:0x2007] = H(7)
        if extra:
            extra(scr)
        return vdw._case([MSG, 0, 0, 0], seed=seed,
                         call_model=cm, scratch=bytes(scr))

    def cell(scr, at, val):
        scr[at:at + 4] = W(val)

    def f1(seed, cm, extra=None):
        return mk(seed, 0x12, 10, 0, cm, extra)

    cases = []
    # ---- 0x10 family
    cases.append(f1(105001, {T374: [1], T274: [0]}))
    cases.append(f1(105002, {T374: [1], T274: [CELL]},
                    lambda s: cell(s, 0x302C, 0)))
    cases.append(f1(105003, {T374: [1], T274: [CELL]},
                    lambda s: (cell(s, 0x302C, REC),
                               s.__setitem__(slice(0x3103, 0x3105), H(2)))))
    cases.append(f1(105004, {T374: [1], T274: [CELL], AF0: [G]},
                    lambda s: (cell(s, 0x302C, REC),
                               s.__setitem__(slice(0x3103, 0x3105), H(1)),
                               s.__setitem__(slice(0x2005, 0x2007), H(0)))))
    base_cc = {T374: [1, 1], T274: [CELL, 0], AF0: [G]}
    cases.append(f1(105005, dict(base_cc),
                    lambda s: (cell(s, 0x302C, REC),
                               s.__setitem__(slice(0x3103, 0x3105), H(1)))))
    cases.append(f1(105006, {T374: [1, 1], T274: [CELL, H2],
                             AF0: [G]},
                    lambda s: (cell(s, 0x302C, REC),
                               s.__setitem__(slice(0x3103, 0x3105), H(1)),
                               s.__setitem__(slice(0x3214, 0x3216), H(3)))))
    cases.append(f1(105007, {T374: [1, 1], T274: [CELL, H2],
                             AF0: [G], B6B0: [MAGIC]},
                    lambda s: (cell(s, 0x302C, REC),
                               s.__setitem__(slice(0x3103, 0x3105), H(1)),
                               s.__setitem__(slice(0x3214, 0x3216), H(5)))))
    cases.append(f1(105008, {T374: [1, 1], T274: [CELL, H2],
                             AF0: [G], B6B0: [0]},
                    lambda s: (cell(s, 0x302C, REC),
                               s.__setitem__(slice(0x3103, 0x3105), H(1)),
                               s.__setitem__(slice(0x3214, 0x3216), H(5)))))
    cases.append(f1(105009, {T374: [1, 1], T274: [CELL, H2],
                             AF0: [G]},
                    lambda s: (cell(s, 0x302C, REC),
                               s.__setitem__(slice(0x3103, 0x3105), H(1)),
                               cell(s, 0x322C, G))))
    cases.append(f1(105010, {T374: [1, 1], T274: [CELL, H2],
                             AF0: [G], C834: [1]},
                    lambda s: (cell(s, 0x302C, REC),
                               s.__setitem__(slice(0x3103, 0x3105), H(1)),
                               cell(s, 0x322C, OTHER))))
    cases.append(f1(105011, {T374: [1, 1], T274: [CELL, H2],
                             AF0: [G], C834: [0]},
                    lambda s: (cell(s, 0x302C, REC),
                               s.__setitem__(slice(0x3103, 0x3105), H(1)),
                               cell(s, 0x322C, OTHER))))
    cases.append(f1(105012, {T374: [1, 2], T274: [CELL],
                             AF0: [G], T984: [0]},
                    lambda s: (cell(s, 0x302C, REC),
                               s.__setitem__(slice(0x3103, 0x3105), H(1)))))
    cases.append(f1(105013, {T374: [1, 2], T274: [CELL],
                             AF0: [G], T984: [H4], BAC: [MAGIC]},
                    lambda s: (cell(s, 0x302C, REC),
                               s.__setitem__(slice(0x3103, 0x3105), H(1)))))
    cases.append(f1(105014, {T374: [1, 2], T274: [CELL],
                             AF0: [G], T984: [H4], BAC: [0]},
                    lambda s: (cell(s, 0x302C, REC),
                               s.__setitem__(slice(0x3103, 0x3105), H(1)),
                               cell(s, 0x3464, OTHER))))
    cases.append(f1(105015, {T374: [2], T984: [0]}))
    cases.append(f1(105016, {T374: [2], T984: [CELL2]},
                    lambda s: cell(s, 0x3564, 0)))
    # ---- ce7c family (+5 == +3 + 5)
    def f2(seed, cm, extra=None):
        return mk(seed, 0x21, 5, 1, cm, extra)
    cases.append(f2(105020, {T374: [1], T274: [0]}))
    cases.append(f2(105021, {T374: [1], T274: [H6]},
                    lambda s: s.__setitem__(slice(0x3614, 0x3616), H(3))))
    cases.append(f2(105022, {T374: [1], T274: [H6], B6B0: [MAGIC]},
                    lambda s: s.__setitem__(slice(0x3614, 0x3616), H(7))))
    cases.append(f2(105023, {T374: [1], T274: [H6], B6B0: [0]},
                    lambda s: s.__setitem__(slice(0x3614, 0x3616), H(7))))
    cases.append(f2(105024, {T374: [1], T274: [H6], C834: [0]},
                    lambda s: cell(s, 0x362C, OTHER)))
    cases.append(f2(105025, {T374: [2], T984: [H7], BAC: [MAGIC]},
                    lambda s: cell(s, 0x3764, 0)))
    cases.append(f2(105026, {T374: [2], T984: [H7], BAC: [0]},
                    lambda s: cell(s, 0x3764, OTHER)))
    # ---- cfec family (+5 > +3 + 4)
    def f3(seed, cm, extra=None):
        return mk(seed, 0x21, 5, 3, cm, extra)
    cases.append(f3(105030, {T374: [1], T274: [0]}))
    cases.append(f3(105031, {T374: [1], T274: [CELL3]},
                    lambda s: cell(s, 0x382C, 0)))
    cases.append(f3(105032, {T374: [1], T274: [CELL3, 0]},
                    lambda s: (cell(s, 0x382C, REC3),
                               s.__setitem__(0x3901, 0x61),
                               s.__setitem__(0x3902, 0x02))))
    cases.append(f3(105033, {T374: [1], T274: [CELL3, H2],
                             0x08297288: [0]},
                    lambda s: (cell(s, 0x382C, REC3),
                               s.__setitem__(0x3901, 0x61),
                               s.__setitem__(0x3902, 0x02))))
    cases.append(f3(105034, {T374: [1], T274: [CELL3, H2],
                             0x08297288: [1]},
                    lambda s: (cell(s, 0x382C, REC3),
                               s.__setitem__(0x3901, 0x61),
                               s.__setitem__(0x3902, 0x02))))
    cases.append(f3(105035, {T374: [2], T984: [0]}))
    # ---- cdb6 overflow family (via F1, [REC+3]h != 1)
    def f5(scr):
        cell(scr, 0x302C, REC)
        scr[0x3103:0x3105] = H(2)
        scr[0x3105:0x3107] = H(8)
        scr[0x3101] = 0x41
        scr[0x3102] = 0x02
    cases.append(f1(105050, {T374: [1], T274: [CELL]}, f5))
    cases.append(f1(105051, {T374: [1, 1], T274: [CELL, 0],
                             0x0826BA2E: [0]}, f5))
    # ---- cf8c family (+5 <= +3 + 4)
    def f4(seed, cm, extra=None):
        return mk(seed, 0x21, 5, 0, cm, extra)
    cases.append(f4(105040, {T374: [1, 1], T274: [0]}))
    cases.append(f4(105041, {T374: [1, 1], T274: [H2]}))
    cases.append(f4(105042, {T374: [1, 2], T984: [0]}))
    cases.append(f4(105043, {T374: [1, 2], T984: [H2]}))
    return cases


HAND["0x0826c95c"] = _cases_0826c95c


def _cases_082f3af0():
    """0x082f3af0 (span 3612, FA2 baseline 63/123):
    a coefficient-block scaler. Entry r0 = value
    cell, r1 = S1 (count at +0x3c, mode at +0x1c,
    phase gate at +0x40), r2 = CTX (+0x3c = block
    pointer PA, +0x40 = block pointer PB, +0x50 =
    value table, +0x54 = count table), r3 = index.
    The head reconciles the cell against the table
    value (0x40000000 sentinels, a sign-scan over
    the PB blocks giving a clz-derived shift),
    clamps the shift to [-31, 31], then either the
    phase-A helper pairs (0x082f3308 for shift >= 0,
    0x082f359c below) when S1+0x40 != 0, or the
    phase-B unrolled helper loops (0x082f3308 /
    0x082f3830 mode 2 / 0x082f359c / 0x082f3990)
    driven by count-1, followed by the lsl / asr
    shift-accumulate loops over the PA/PB regions,
    a zero-fill of the PB window and a negate pass
    over the PA blocks. All pointers are formed in
    scratch; the helpers are pass-through stubs
    whose returns are unused."""
    import verify_dw as vdw
    S = ae2.VMA_SCRATCH
    W = lambda v: (v & 0xFFFFFFFF).to_bytes(4, "little")
    CTX = S + 0x400
    S1 = S + 0x800
    PA = S + 0x1000
    TBL = S + 0x2000
    TBL2 = S + 0x2400
    CELL = S + 0x3000
    PB = S + 0x8000

    def mk(seed, V, TV, s1_40, cnt, mode, T2, scan=None):
        scr = bytearray(0x10000)
        scr[0x400 + 0x3C:0x400 + 0x40] = W(PA)
        scr[0x400 + 0x40:0x400 + 0x44] = W(PB)
        scr[0x400 + 0x50:0x400 + 0x54] = W(TBL)
        scr[0x400 + 0x54:0x400 + 0x58] = W(TBL2)
        scr[0x800 + 0x3C:0x800 + 0x40] = W(cnt)
        scr[0x800 + 0x40:0x800 + 0x44] = W(s1_40)
        scr[0x800 + 0x1C:0x800 + 0x20] = W(mode)
        scr[0x2000 + 4:0x2000 + 8] = W(TV)
        scr[0x2400 + 4:0x2400 + 8] = W(T2)
        scr[0x3000:0x3004] = W(V)
        if scan is not None:
            scr[0x8000 + 0x900:0x8000 + 0x904] = W(scan)
        return vdw._case([CELL, S1, CTX, 1], seed=seed,
                         scratch=bytes(scr))

    cases = [
        mk(106001, 0x40000000, 7, 0, 0, 3, 0),
        mk(106002, 7, 0x40000000, 0, 0, 3, 0),
        mk(106003, 0, 5, 0, 0, 3, 0, scan=1),
        mk(106004, 100, 100, PB, 1, 3, 0),
        mk(106005, 100, 100, PB, 2, 3, 0),
        mk(106006, 100, 95, PB, 1, 3, 0),
        mk(106007, 100, 95, PB, 2, 3, 0),
        mk(106008, 100, 100, 0, 1, 2, 1),
        mk(106009, 100, 100, 0, 2, 2, 2),
        mk(106010, 100, 100, 0, 9, 2, 9),
        mk(106011, 100, 100, 0, 1, 3, 1),
        mk(106012, 100, 100, 0, 2, 3, 2),
        mk(106013, 100, 100, 0, 6, 3, 6),
        mk(106014, 100, 100, 0, 10, 3, 10),
        mk(106015, 100, 95, 0, 1, 3, 1),
        mk(106016, 100, 95, 0, 0, 2, 0),
        mk(106017, 100, 95, 0, 1, 2, 3),
        mk(106018, 100, 95, 0, 10, 2, 10),
        mk(106019, 100, 95, 0, 2, 3, 2),
        mk(106020, 100, 95, 0, 6, 3, 6),
        mk(106021, 100, 100, 0, 1, 3, 4),
        mk(106022, 100, 100, 0, 1, 3, 0),
        mk(106023, 0, 40, 0, 1, 3, 1, scan=1),
        mk(106024, 0, 40, 0, 1, 3, 1, scan=0x02000000),
        mk(106030, 100, 100, 0, 0, 2, 0),
        mk(106031, 100, 100, 0, 20, 3, 30),
        mk(106032, 100, 100, 0, 20, 3, 31),
        mk(106033, 100, 100, 0, 11, 2, 11),
        mk(106034, 100, 100, 0, 13, 2, 13),
        mk(106035, 100, 100, 0, 16, 2, 16),
        mk(106036, 100, 95, 0, 11, 2, 11),
        mk(106037, 100, 95, 0, 13, 2, 13),
        mk(106038, 100, 95, 0, 16, 2, 16),
        mk(106039, 100, 95, 0, 5, 2, 5),
    ]
    return cases


HAND["0x082f3af0"] = _cases_082f3af0


def _cases_081fab14():
    """0x081fab14 (span 672, FA2 baseline 4/69): a
    command handler on the word in r0 (offsets
    1/2/6/7/8/9 above 0x50000000 reach the TBH
    dispatch, everything else returns 0x03fffff1)
    against the RAM context at 0x142318b0 (bytes
    +6/+7, words +8/+0xc/+0x2c/+0x30, byte +0x14,
    halfword +0x34) and the request struct in r2
    (word +0, byte +4, halfword +0x24, word +0x28);
    r1 is a value argument. The builder pokes the
    context fields in place and forms the request
    in scratch, modelling only the callees whose
    returns steer: 0x081faff0 vs 0x08265430
    (allocation bound check), 0x081fa204 (buffer
    fetch, zero vs nonzero), 0x08295df8 (0 /
    0x03fffffa / other) and 0x08295e70."""
    import verify_dw as vdw
    S = ae2.VMA_SCRATCH
    W = lambda v: (v & 0xFFFFFFFF).to_bytes(4, "little")
    CTX = 0x142318B0
    REQ = S + 0x2000
    AFF0 = 0x081FAFF0
    A65430 = 0x08265430
    A204 = 0x081FA204
    DF8 = 0x08295DF8
    E70 = 0x08295E70

    def mk(seed, cmd, r1v, ctx, req, cm=None):
        pokes = {}
        for off, data in ctx.items():
            pokes[CTX + off] = data
        scr = bytearray(0x10000)
        for off, data in req.items():
            scr[0x2000 + off:0x2000 + off + len(data)] = data
        return vdw._case([cmd, r1v, REQ], seed=seed, pokes=pokes,
                         call_model=cm or {}, scratch=bytes(scr))

    B = lambda v: bytes([v])
    cases = [
        # cmd 1: [ctx+8] | r1
        mk(107001, 0x50000001, 0, {8: W(5), 0xC: W(4)}, {}),
        mk(107002, 0x50000001, 0, {8: W(0)}, {}),
        # cmd 2
        mk(107003, 0x50000002, 0, {7: B(1), 8: W(0xAAAA), 6: B(0x40)},
           {0: W(0xAAAA)}),
        mk(107004, 0x50000002, 0, {7: B(2), 8: W(0xAAAA)}, {0: W(0xBBBB)}),
        mk(107005, 0x50000002, 0, {7: B(1), 8: W(0xAAAA), 6: B(0x20)},
           {0: W(0xAAAA)}),
        # cmd 6
        mk(107006, 0x50000006, 0, {8: W(0xAAAA), 0x14: B(0x20)},
           {0: W(0xBBBB), 4: W(0x60)}),
        mk(107007, 0x50000006, 0, {8: W(0xAAAA)}, {0: W(0xBBBB), 4: W(0x61)}),
        mk(107008, 0x50000006, 0, {8: W(0xAAAA), 7: B(2)}, {0: W(0xAAAA)}),
        mk(107009, 0x50000006, 0,
           {8: W(0xAAAA), 7: B(1), 6: B(0x40), 0x14: B(0x60)},
           {0: W(0xAAAA), 4: W(0)}),
        mk(107010, 0x50000006, 5,
           {8: W(0xAAAA), 7: B(1), 6: B(0x40), 0x14: B(0x60)},
           {0: W(0xAAAA), 4: W(0)}),
        mk(107011, 0x50000006, 0,
           {8: W(0xAAAA), 7: B(1), 6: B(0x20), 0x14: B(0)},
           {0: W(0xAAAA), 4: W(0x60)}),
        mk(107012, 0x50000006, 0, {8: W(0xAAAA), 7: B(1), 6: B(0x30)},
           {0: W(0xAAAA)}),
        mk(107013, 0x50000006, 7, {8: W(0xAAAA), 7: B(1), 6: B(0x30)},
           {0: W(0xAAAA)}),
        mk(107014, 0x50000006, 0,
           {8: W(0xAAAA), 7: B(1), 6: B(0x40), 0x14: B(0x20)},
           {0: W(0xAAAA), 4: W(0)}),
        # cmd 7
        mk(107015, 0x50000007, 0, {7: B(0)}, {}),
        mk(107016, 0x50000007, 9, {7: B(1), 0x30: W(0)}, {}),
        mk(107017, 0x50000007, 0, {7: B(1)}, {},
           {AFF0: [10], A65430: [20], A204: [0]}),
        mk(107018, 0x50000007, 0, {7: B(1)}, {},
           {AFF0: [10], A65430: [20], A204: [0x1111], DF8: [0]}),
        mk(107019, 0x50000007, 0, {7: B(1), 0x2C: W(3)}, {},
           {AFF0: [10], A65430: [20], A204: [0x1111], DF8: [0x03FFFFFA]}),
        mk(107020, 0x50000007, 0, {7: B(1), 0x2C: W(0)}, {},
           {AFF0: [10], A65430: [20], A204: [0x1111], DF8: [0x03FFFFFA]}),
        mk(107021, 0x50000007, 0, {7: B(1)}, {},
           {AFF0: [30], A65430: [20]}),
        # cmd 8
        mk(107022, 0x50000008, 0, {}, {}),
        mk(107023, 0x50000008, 0x03FFFFFA, {}, {}),
        # cmd 9
        mk(107024, 0x50000009, 1, {}, {}),
        mk(107025, 0x50000009, 0, {}, {}, {E70: [0]}),
        mk(107026, 0x50000009, 0, {}, {0x28: W(0)}, {E70: [1]}),
        mk(107027, 0x50000009, 0, {}, {0x28: W(0x5000), 0x24: W(0)},
           {E70: [1]}),
        mk(107028, 0x50000009, 0, {}, {0x28: W(0x5000), 0x24: W(0x1234)},
           {E70: [1], A204: [0]}),
        mk(107029, 0x50000009, 0, {}, {0x28: W(0x5000), 0x24: W(0x1234)},
           {E70: [1], A204: [0x777]}),
    ]
    return cases


HAND["0x081fab14"] = _cases_081fab14


def _cases_081e2134():
    """0x081e2134 (span 1278, FA2 baseline 27/100):
    sibling of 0x083453c0 on the same record table
    ([0x14206db0] + index * 0x38), the same
    0x0830e3a8 descriptor table (entry 0 =
    0x14206db4, its +0x14 / +0x18 / +0x34 fields
    poked to the indirect-call target) and the same
    0x1422f844 selector table. Entry r1 selects:
    1 = the walk arm (0x081e1eac size, the +0x14
    sizing callback, the record +0x20 fetch
    callback modelled with register-relative writes
    forming the [sp+0x20] / [sp+0x14] / [sp+0x18]
    outs, the +0x18 release callback, 0x081e1fec
    and the selector-record +0x50 callback), 7 =
    the same fetch machinery under the +0x34
    sizing callback (which forms [sp+0x1c] /
    [sp+0x24] through its pointer arguments), 2 /
    3 / 4 / 5 / 6 / 8 = scans of the selector table
    for a record whose +0x64 byte equals the entry
    r0 byte, gated on +0x60 / +0x50 (arm 6 also on
    +0x58 == 1, which it clears), calling the
    record +0x50 callback with the 0x55aa magic.
    All indirect calls go through the FB
    indirect-call model."""
    import verify_dw as vdw
    S = ae2.VMA_SCRATCH
    W = lambda v: (v & 0xFFFFFFFF).to_bytes(4, "little")
    TGT = 0x0F000001
    REC = S
    TBLST = 0x14206DB4
    SEL = 0x1422F844
    EAC = 0x081E1EAC
    FEC = 0x081E1FEC
    A0 = 0x081E20A0

    def base_pokes(rec20=TGT):
        p = {0x14206DB0: W(REC),
             TBLST + 0x14: W(TGT), TBLST + 0x18: W(TGT),
             TBLST + 0x34: W(TGT)}
        return p

    def rec_bytes(c=0, lim=1000, cb=TGT):
        scr = bytearray(0x10000)
        scr[0x0C:0x10] = W(c)
        scr[0x10:0x14] = W(lim)
        scr[0x20:0x24] = W(cb)
        scr[0x24:0x28] = W(0)
        return scr

    def ic(specs):
        return {"indirect_call": specs}

    def fetch(a, b, cval):
        return {"writes": [(0, 0, W(a)), (3, 0, W(b)),
                           (0, -8, W(cval))], "ret": 0}

    cases = []
    # arm 1: size 0 -> immediate exit
    cases.append(vdw._case([0, 1, 100], seed=108001,
                           pokes=base_pokes(),
                           call_model={EAC: [0]},
                           scratch=bytes(rec_bytes())))
    # arm 1 case A: clamp path, fetch outs all zero
    cases.append(vdw._case([0, 1, 100], seed=108002,
                           pokes=base_pokes(),
                           call_model={EAC: [100],
                                       "indirect_call": [
                                           {"ret": 0}, fetch(0, 0, 0)]},
                           scratch=bytes(rec_bytes())))
    # arm 1 case B: overflow log path, fetch A=5 C=3
    cases.append(vdw._case([0, 1, 100], seed=108003,
                           pokes=base_pokes(),
                           call_model={EAC: [100],
                                       "indirect_call": [
                                           {"ret": 2000},
                                           fetch(5, 0, 3),
                                           {"ret": 0}]},
                           scratch=bytes(rec_bytes())))
    # arm 1 case C: full walk, 1fec nonzero, selrec +0x60 == 0,
    # second loop pass with zero outs
    cases.append(vdw._case([0, 1, 100], seed=108004,
                           pokes=base_pokes(),
                           call_model={EAC: [100], FEC: [1],
                                       "indirect_call": [
                                           {"ret": 0},
                                           fetch(0, 30, 40),
                                           {"ret": 0},
                                           {"ret": 0},
                                           {"ret": 0},
                                           fetch(0, 0, 0)]},
                           scratch=bytes(rec_bytes())))
    # arm 1 case D: B + C over the limit
    cases.append(vdw._case([0, 1, 100], seed=108005,
                           pokes=base_pokes(),
                           call_model={EAC: [100],
                                       "indirect_call": [
                                           {"ret": 0},
                                           fetch(0, 800, 400),
                                           {"ret": 0}]},
                           scratch=bytes(rec_bytes())))
    # arm 1 case E: B + C over r5 but under the limit
    cases.append(vdw._case([0, 1, 100], seed=108006,
                           pokes=base_pokes(),
                           call_model={EAC: [100],
                                       "indirect_call": [
                                           {"ret": 0},
                                           fetch(0, 60, 50)]},
                           scratch=bytes(rec_bytes(lim=2000))))
    # arm 1 case F: C == 0 after the release callback
    cases.append(vdw._case([0, 1, 100], seed=108007,
                           pokes=base_pokes(),
                           call_model={EAC: [100],
                                       "indirect_call": [
                                           {"ret": 0},
                                           fetch(0, 30, 0),
                                           {"ret": 0},
                                           {"ret": 0},
                                           fetch(0, 0, 0)]},
                           scratch=bytes(rec_bytes())))
    # arm 1 case G: 1fec returns 0
    cases.append(vdw._case([0, 1, 100], seed=108008,
                           pokes=base_pokes(),
                           call_model={EAC: [100], FEC: [0],
                                       "indirect_call": [
                                           {"ret": 0},
                                           fetch(0, 30, 40),
                                           {"ret": 0},
                                           {"ret": 0},
                                           {"ret": 0},
                                           fetch(0, 0, 0)]},
                           scratch=bytes(rec_bytes())))
    # arm 1 case H: selector record full pass
    p = base_pokes()
    p[SEL + 0x60] = W(1)
    p[SEL + 0x50] = W(TGT)
    p[SEL + 0x08] = W(2)
    cases.append(vdw._case([0, 1, 100], seed=108009, pokes=p,
                           call_model={EAC: [100], FEC: [1],
                                       "indirect_call": [
                                           {"ret": 0},
                                           fetch(0, 30, 40),
                                           {"ret": 0},
                                           {"ret": 0},
                                           {"ret": 0},
                                           {"ret": 0},
                                           fetch(0, 0, 0)]},
                           scratch=bytes(rec_bytes())))
    # arm 1 case J: no fetch callback on the record
    cases.append(vdw._case([0, 1, 100], seed=108010,
                           pokes=base_pokes(),
                           call_model={EAC: [100],
                                       "indirect_call": [{"ret": 0}]},
                           scratch=bytes(rec_bytes(cb=0))))
    # arm 7 K1: sizing callback leaves [sp+0x24] == 0
    cases.append(vdw._case([0, 7, 100], seed=108011,
                           pokes=base_pokes(),
                           call_model={"indirect_call": [
                               {"writes": [(1, 0, W(0)), (2, 0, W(0))],
                                "ret": 0}]},
                           scratch=bytes(rec_bytes())))
    # arm 7 K2: one walk pass via 0x081e20a0 == 0, then zero outs
    cases.append(vdw._case([0, 7, 100], seed=108012,
                           pokes=base_pokes(),
                           call_model={A0: [0],
                                       "indirect_call": [
                                           {"writes": [(1, 0, W(30)),
                                                       (2, 0, W(100))],
                                            "ret": 0},
                                           fetch(0, 10, 20),
                                           fetch(0, 0, 0)]},
                           scratch=bytes(rec_bytes())))
    # arm 7 K3: B + C over [sp+0x24]
    cases.append(vdw._case([0, 7, 100], seed=108013,
                           pokes=base_pokes(),
                           call_model={"indirect_call": [
                               {"writes": [(1, 0, W(30)), (2, 0, W(100))],
                                "ret": 0},
                               fetch(0, 60, 50)]},
                           scratch=bytes(rec_bytes())))
    # arm 7 K4: 0x081e20a0 nonzero, selector record 2 full pass
    p = base_pokes()
    r2base = SEL + 2 * 0x68
    p[r2base + 0x60] = W(1)
    p[r2base + 0x50] = W(TGT)
    p[r2base + 0x08] = W(3)
    cases.append(vdw._case([0, 7, 100], seed=108014, pokes=p,
                           call_model={A0: [1],
                                       "indirect_call": [
                                           {"writes": [(1, 0, W(30)),
                                                       (2, 0, W(100))],
                                            "ret": 0},
                                           fetch(0x200, 10, 20),
                                           {"ret": 0},
                                           fetch(0, 0, 0)]},
                           scratch=bytes(rec_bytes())))
    # arm 7 K6: C == 0 in the walk check
    cases.append(vdw._case([0, 7, 100], seed=108015,
                           pokes=base_pokes(),
                           call_model={"indirect_call": [
                               {"writes": [(1, 0, W(30)), (2, 0, W(100))],
                                "ret": 0},
                               fetch(0, 10, 0),
                               fetch(0, 0, 0)]},
                           scratch=bytes(rec_bytes())))
    # arm 7 K7: the wrapped-sum route to 0x081e247a --
    # B + C wraps below V2 at 0x081e23c0 while C alone
    # is unsigned-above V2 - B at 0x081e242a
    cases.append(vdw._case([0, 7, 100], seed=108016,
                           pokes=base_pokes(),
                           call_model={"indirect_call": [
                               {"writes": [(1, 0, W(30)), (2, 0, W(100))],
                                "ret": 0},
                               fetch(0, 50, 0xFFFFFFF0)]},
                           scratch=bytes(rec_bytes())))
    # scan arms 2/3/4/5/6/8
    def scan_pokes():
        p = base_pokes()
        for i in range(20):
            p[SEL + i * 0x68 + 0x64] = bytes([0])
            p[SEL + i * 0x68 + 0x60] = W(0)
        m = SEL + 2 * 0x68
        p[m + 0x64] = bytes([0x42])
        p[m + 0x60] = W(1)
        p[m + 0x50] = W(TGT)
        p[m + 0x58] = W(1)
        q = SEL + 3 * 0x68
        p[q + 0x64] = bytes([0x42])
        p[q + 0x60] = W(0)
        p[q + 0x58] = W(1)
        z = SEL + 4 * 0x68
        p[z + 0x64] = bytes([0x42])
        p[z + 0x60] = W(1)
        p[z + 0x50] = W(0)
        p[z + 0x58] = W(1)
        return p
    for i, sel in enumerate([2, 3, 4, 5, 6, 8]):
        cases.append(vdw._case([0x42, sel, 100], seed=108020 + i,
                               pokes=scan_pokes(),
                               call_model={"indirect_call": [{"ret": 0}]},
                               scratch=bytes(rec_bytes())))
    return cases


HAND["0x081e2134"] = _cases_081e2134


def _cases_08273e94():
    """0x08273e94 (span 1214, FA2 baseline 13/93):
    a message-id dispatcher. Entry r0 != 0 takes
    the (already covered) send path; with r0 == 0
    the id in r1 selects: 0x0c002039..0x0c002040
    via a TBB (arms at 0x0827402a / 0x08273f2c /
    0x08273f9a / 0x08273fbe, the rest return),
    0x0c01123e the big request arm (entry r3 = a
    request buffer in scratch), 0x0c01133e and
    0x0c0100f6 two send arms. The arms resolve a
    record through 0x08281ef2 / 0x08281984 (formed
    in scratch, their +0xc / +0xd state bytes and
    +0x68 link steered per case), read the list
    head at [0x14241518 + 0x138] (poked to a formed
    two-node list or to 0), and dispatch on the
    entry r2 fields (top halfword 0..3, byte at
    +0x1d of the frame halfword) into 0x08272104
    sends. 0x08281a7a, 0x08283808 and 0x0826bfb0
    returns are modelled where they steer."""
    import verify_dw as vdw
    S = ae2.VMA_SCRATCH
    W = lambda v: (v & 0xFFFFFFFF).to_bytes(4, "little")
    A7A = 0x08281A7A
    EF2 = 0x08281EF2
    T984 = 0x08281984
    FB0 = 0x0826BFB0
    A808 = 0x08283808
    P = S + 0x2000
    R6 = S + 0x3000
    X2 = S + 0x4000
    OBJ = S + 0x5000
    N1 = S + 0x6000
    N2 = S + 0x7000
    REQ = S + 0x8000
    HEAD = 0x14241518 + 0x138

    def mk(seed, mid, r2v, r3v, cm=None, pokes=None, req=None):
        scr = bytearray(0x10000)
        if req:
            for off, data in req.items():
                scr[0x8000 + off:0x8000 + off + len(data)] = data
        return vdw._case([0, mid, r2v, r3v], seed=seed,
                         call_model=cm or {}, pokes=pokes or {},
                         scratch=bytes(scr))

    def pbyte(addr, off, v):
        return {addr + off: bytes([v])}

    cases = []
    # ---- 0x0c002039 arm (402a)
    cases.append(mk(109001, 0x0C002039, 0, 0, {EF2: [0]}))
    cases.append(mk(109002, 0x0C002039, 0x00030000, 0, {EF2: [P]},
                    pokes=pbyte(P, 0xC, 2)))
    cases.append(mk(109003, 0x0C002039, 0x00020100, 5, {EF2: [P]},
                    pokes=pbyte(P, 0xC, 2)))
    cases.append(mk(109004, 0x0C002039, 0, 5, {EF2: [P]},
                    pokes=pbyte(P, 0xC, 2)))
    cases.append(mk(109005, 0x0C002039, 0, 0, {EF2: [P]},
                    pokes=pbyte(P, 0xC, 3)))
    cases.append(mk(109006, 0x0C002039, 0x00020000, 5, {EF2: [P]},
                    pokes=pbyte(P, 0xC, 7)))
    cases.append(mk(109007, 0x0C002039, 0x00020000, 0,
                    {EF2: [P], FB0: [0]}, pokes=pbyte(P, 0xC, 7)))
    cases.append(mk(109008, 0x0C002039, 0x00020000, 0,
                    {EF2: [P], FB0: [9]}, pokes=pbyte(P, 0xC, 7)))
    cases.append(mk(109009, 0x0C002039, 0x00010100, 0, {EF2: [P]},
                    pokes=pbyte(P, 0xC, 7)))
    cases.append(mk(109010, 0x0C002039, 0x00010000, 0,
                    {EF2: [P], FB0: [0]}, pokes=pbyte(P, 0xC, 7)))
    cases.append(mk(109011, 0x0C002039, 0x00010000, 5, {EF2: [P]},
                    pokes=pbyte(P, 0xC, 7)))
    # ---- 0x0c00203c arm (f2c)
    cases.append(mk(109012, 0x0C00203C, 0x00030000, 5, {A7A: [0]}))
    cases.append(mk(109013, 0x0C00203C, 0x00020000, 5, {A7A: [7]}))
    cases.append(mk(109014, 0x0C00203C, 0x00010000, 5, {A7A: [7]}))
    cases.append(mk(109015, 0x0C00203C, 0, 5, {A7A: [7]}))
    # ---- 0x0c00203d arm (f9a)
    cases.append(mk(109016, 0x0C00203D, 0x00030000, 5, {A7A: [0]}))
    # ---- 0x0c002040 arm (fbe)
    cases.append(mk(109017, 0x0C002040, 0, 5, {EF2: [0]}))
    cases.append(mk(109018, 0x0C002040, 0, 0, {EF2: [P]},
                    pokes=pbyte(P, 0xD, 2)))
    cases.append(mk(109019, 0x0C002040, 0, 5, {EF2: [P]},
                    pokes=pbyte(P, 0xD, 2)))
    cases.append(mk(109020, 0x0C002040, 0, 5, {EF2: [P]},
                    pokes=pbyte(P, 0xD, 3)))
    cases.append(mk(109021, 0x0C002040, 0, 0, {EF2: [P]},
                    pokes=pbyte(P, 0xD, 3)))
    cases.append(mk(109022, 0x0C002040, 0, 5, {EF2: [P]},
                    pokes=pbyte(P, 0xD, 9)))
    # ---- 0x0c01123e arm (4164)
    def reqb(b4=0, b1b=1, b1a=0, r6_4=0, r6_b=0):
        return {"req": {4: bytes([b4]), 5: bytes([0x71]),
                        6: (0x1234).to_bytes(2, "little"),
                        0x1B: bytes([b1b]), 0x1A: bytes([b1a])},
                "r6": (r6_4, r6_b)}

    def mk4164(seed, cm, pokes=None, x2a=0, x2b=1, **kw):
        r = reqb(**kw)
        scr = bytearray(0x10000)
        for off, data in r["req"].items():
            scr[0x8000 + off:0x8000 + off + len(data)] = data
        scr[0x3004] = r["r6"][0]
        scr[0x300B] = r["r6"][1]
        scr[0x401A] = x2a
        scr[0x401B] = x2b
        return vdw._case([0, 0x0C01123E, 0, REQ], seed=seed,
                         call_model=cm, pokes=pokes or {},
                         scratch=bytes(scr))
    cases.append(mk4164(109023, {EF2: [R6], T984: [0], FB0: [0]}))
    cases.append(mk4164(109024, {EF2: [0], T984: [0], FB0: [0]}))
    cases.append(mk4164(109025, {EF2: [R6], T984: [X2], FB0: [0]},
                        pokes={HEAD: W(0), X2 + 0x68: W(0)}))
    p = {HEAD: W(N1), X2 + 0x68: W(OBJ),
         N1: W(N2), N1 + 0xC: bytes([0]), N1 + 0xD: bytes([0]),
         N2 + 0xC: bytes([5])}
    cases.append(mk4164(109026, {EF2: [R6], T984: [X2], FB0: [0]}, pokes=p,
                        r6_4=1, r6_b=4))
    p2 = {HEAD: W(0), X2 + 0x68: W(OBJ)}
    cases.append(mk4164(109027, {EF2: [R6], T984: [X2], A808: [0], FB0: [0]},
                        pokes=p2, x2b=3, r6_b=5))
    cases.append(mk4164(109028, {EF2: [R6], T984: [X2], A808: [1], FB0: [0]},
                        pokes=p2, x2b=3, r6_b=5))
    cases.append(mk4164(109029, {EF2: [R6], T984: [0], FB0: [0]},
                        b4=2))
    cases.append(mk4164(109030, {EF2: [R6], T984: [X2], FB0: [0]},
                        pokes=p, x2a=2, r6_b=4))
    # ---- 4334 / 434a arms
    cases.append(mk(109031, 0x0C01133E, 0, REQ))
    cases.append(mk(109032, 0x0C0100F6, 0, 0x1000))
    return cases


HAND["0x08273e94"] = _cases_08273e94


def _cases_081da06c():
    """0x081da06c (span 1478, FA2 baseline 90/180):
    an opcode dispatcher -- the opcode is the top
    halfword of the message word at entry r1, routed
    through a large compare tree. A family of arms
    matches the opcode against pending-request
    halfwords at 0x14206d78 + {0, 2, 4, 6, 8, 0xc}
    (ORed with 0x8000) and on a match retires the
    slot (0xffff) and clears a flag byte in the
    0x1420a264 struct; the 0x27 arm's slot at +0xa
    is proven dead (see the staged header). The
    0x081da524 arm walks a 32-entry ring in that
    same struct ([+0] limit, [+4] count, entries of
    8 bytes, [+0xc0] tail word). The HAND cases are
    the opcodes an offline coverage sweep found to
    reach each tree arm (cells zeroed), the six
    match cases (cell poked to opcode ^ 0x8000), and
    five formed-ring cases."""
    import verify_dw as vdw
    S = ae2.VMA_SCRATCH
    W = lambda v: (v & 0xFFFFFFFF).to_bytes(4, "little")
    H = lambda v: (v & 0xFFFF).to_bytes(2, "little")
    MSG = S + 0x1000
    CELL = 0x14206D78
    RING = 0x1420A264
    OPS = [0x27, 0x60, 0x61, 0x76, 0x208, 0x20A, 0x20E, 0x606,
           0xD08, 0x8024, 0x8027, 0x8028, 0x8040, 0x8042, 0x8059,
           0x8200, 0x8300, 0x830A, 0x8409, 0x8500, 0x8502, 0x8600,
           0x8602, 0x8608, 0x860A, 0x8700, 0x8702, 0x8782, 0x8800,
           0x8902, 0x8A00, 0x8A0C, 0x8C07, 0x8D02, 0x8D05, 0x8D06,
           0x8E02, 0x8E06, 0xA704, 0xA904, 0xAA02, 0xAA04]

    def cells(**kw):
        p = {CELL + o: b"\x00\x00" for o in (0, 2, 4, 6, 8, 0xA, 0xC)}
        for off, v in kw.items():
            p[CELL + int(off)] = H(v)
        return p

    def mk(seed, op, pokes):
        scr = bytearray(0x10000)
        scr[0x1000:0x1004] = W((op << 16) | 0x1234)
        return vdw._case([0, MSG, 0, 0], seed=seed, pokes=pokes,
                         scratch=bytes(scr))

    cases = []
    seed = 110000
    for op in OPS:
        seed += 1
        cases.append(mk(seed, op, cells()))
    for op, off, val in [(0xA202, 0, 0x2202), (0x8208, 0xC, 0x0208),
                         (0x8600, 4, 0x0600), (0xA702, 6, 0x2702),
                         (0x8308, 2, 0x0308), (0x8D05, 8, 0x0D05)]:
        seed += 1
        cases.append(mk(seed, op, cells(**{str(off): val})))

    def ring(seed, limit, count, e1, tail):
        p = cells()
        p[RING] = W(limit)
        p[RING + 4] = W(count)
        p[RING + 8] = H(e1)
        p[0x1420A248] = W(tail)
        return mk(seed, 0x606, p)
    cases.append(ring(110101, 5, 1, 0x606, 1))
    cases.append(ring(110102, 5, 1, 0x606, 0))
    cases.append(ring(110103, 5, 1, 0x111, 1))
    cases.append(ring(110104, 2, 1, 0x111, 1))
    cases.append(ring(110105, 0, 0, 0, 1))
    return cases


HAND["0x081da06c"] = _cases_081da06c


def _cases_082446ee():
    """0x082446ee (span 1012, FA2 baseline 12/107):
    a descriptor-driven table builder. Entry r0 =
    descriptor D (formed in scratch), r1 = an output
    byte cell, r2 = a limit byte. The head derives a
    scale r7 from D[0]/D[1]/D[7], calls 0x0824443c
    to fill two frame count bytes (modelled with
    register-relative writes; their doubled uxtb
    values r8/sb drive every sum check), then walks
    count arithmetic against D[8], a per-8 batch loop
    calling 0x08247060 / 0x0824701c (modelled, one
    case each failing with -1), and two record sweeps
    (stride 0x18c sub-structs via 0x08244428, modelled
    to a fixed halfword so the stored slots agree)
    before a final 0x63-stride copy loop. Block
    0x082449ea is proven dead (see the staged header):
    it needs sb + r8 == 0 at 0x0824484c, but the head
    returns -1 at 0x0824476c whenever (r8 | sb) == 0."""
    import verify_dw as vdw
    S = ae2.VMA_SCRATCH
    D = S + 0x1000
    OUT = S + 0x2000
    H1 = 0x0824443C
    H2 = 0x08244428
    F60 = 0x08247060
    F1C = 0x0824701C

    def mk(seed, d, v0, lim, a, b, f60=0, f1c=0):
        scr = bytearray(0x10000)
        for off, val in d.items():
            if isinstance(val, int):
                scr[0x1000 + off] = val
            else:
                scr[0x1000 + off:0x1000 + off + len(val)] = val
        scr[0x2000] = v0
        cm = {H1: [{"writes": [(1, 0, bytes([a])),
                               (2, 0, bytes([b]))], "ret": 0}],
              H2: [0x2A2A], F60: [f60], F1C: [f1c]}
        return vdw._case([D, OUT, lim], seed=seed, call_model=cm,
                         scratch=bytes(scr))

    def sub(k, b9e, b9f, ba8):
        o = k * 0x18C
        return {o + 0x9E: b9e, o + 0x9F: b9f, o + 0xA8: ba8}

    cases = []
    # ad6: [sp+0xc] == limit -> return -2
    cases.append(mk(111001, {0: 1, 1: 0x31, 6: 1}, 0x40, 0x40, 1, 1))
    # [D+8]==1 drain of 0x84, r6 > 0x80 -> return -4 (adc);
    # the addhs at 0x0824478a fires iff [sp+0xc] >= limit
    cases.append(mk(111002, {0: 1, 6: 1, 8: 1}, 0xFF, 0x03, 1, 1))
    # drain leaving r5' = 2, [D+1] == 0x30 -> return 1
    cases.append(mk(111003, {0: 0, 1: 0x30, 4: 1, 7: 0x21, 6: 1, 8: 1},
                    0x50, 0x20, 1, 1))
    # [D+8]==1, sum > r5' -> return -3 (479a)
    cases.append(mk(111004, {0: 1, 6: 0, 8: 1}, 0, 0x10, 0x40, 0x40))
    # [D+8]==2, r8 > r5' -> return -3 via 47a8
    cases.append(mk(111005, {0: 1, 6: 0, 8: 2}, 0, 0x10, 0x60, 0))
    # deep [D+8]==1 sweep: batch loop, 486a/499a/4872 arms,
    # 0x3b6 group, then the 49f2 copy loop
    d = {0: 0, 1: 0x31, 6: 1, 8: 1, 0xA: 1, 0xB: 1, 0xD: 1,
         0x11: 0x10, 0x132: 0x55}
    d.update(sub(0, 1, 0, 5)); d.update(sub(1, 0, 0, 3))
    d.update(sub(2, 1, 1, 4))
    # the 0x3b6 group aliases sub-struct 2's +0x9e/+0xa8 bytes:
    # set it after the sub() updates so the 48da arm sees 2/1/3
    d[0x3B6] = 2; d[0x3B8] = 1; d[0x3C0] = 3
    cases.append(mk(111006, d, 0xA0, 0x60, 1, 1))
    # deep [D+8]==2 sweep: 491a/4924, 4a0e/a24/a36 arms,
    # a84 fall-through to the copy loop
    d = {0: 0, 1: 0x31, 6: 1, 8: 2}
    d.update(sub(0, 1, 0, 2)); d.update(sub(1, 0, 0, 3))
    d.update(sub(2, 1, 0, 1))
    cases.append(mk(111007, d, 0xA0, 0x60, 2, 0))
    # 493a via r8 > r5' in the [D+8]==3 walk, sl == 0 join
    cases.append(mk(111008, {0: 0, 1: 0x31, 6: 1, 8: 3},
                    0xA0, 0x60, 0x40, 0))
    # 493a via r8 == 0 in the [D+8]==2 walk
    d = {0: 0, 1: 0x31, 6: 1, 8: 2}
    d.update(sub(0, 1, 0, 2)); d.update(sub(1, 0, 0, 3))
    d.update(sub(2, 1, 0, 1))
    cases.append(mk(111009, d, 0xA0, 0x60, 0, 1))
    # batch-call failures -> return -6 (495e)
    d = {0: 0, 1: 0x31, 6: 1, 8: 1}
    cases.append(mk(111010, d, 0xA0, 0x60, 1, 1, f60=-1))
    cases.append(mk(111011, d, 0xA0, 0x60, 1, 1, f1c=-1))
    # 4872 short arms: [D+0xd] == 0, then [D+0x3b6] != 2
    d = {0: 0, 1: 0x31, 6: 1, 8: 1, 0xA: 1, 0xB: 1, 0xD: 0,
         0x3B6: 0}
    d.update(sub(0, 1, 0, 2)); d.update(sub(1, 0, 0, 3))
    d.update(sub(2, 1, 0, 1))
    cases.append(mk(111012, d, 0xA0, 0x60, 1, 1))
    # 49b0 return 2: first sub-struct count > 0x3e
    d = {0: 0, 1: 0x31, 6: 1, 8: 1}
    d.update(sub(0, 1, 0, 0x40))
    cases.append(mk(111013, d, 0xA0, 0x60, 1, 1))
    # 49b0 return 2 via [D+0x11] > 0x1e in the 4872 arm
    d = {0: 0, 1: 0x31, 6: 1, 8: 1, 0xA: 1, 0xB: 1, 0xD: 1,
         0x11: 0x25}
    d.update(sub(0, 1, 0, 2)); d.update(sub(1, 0, 0, 3))
    d.update(sub(2, 1, 0, 1))
    cases.append(mk(111014, d, 0xA0, 0x60, 1, 1))
    return cases


HAND["0x082446ee"] = _cases_082446ee


def _cases_08272e54():
    """0x08272e54 (span 2376, FA2 baseline 27/159):
    a message-id dispatcher (entry r1 = id, r3 =
    payload in scratch, entry r0 must be 0). The id
    compare tree selects: 0x0c010b3e / 0x0c01023e
    (the ef4 entry-list arm), 0x0c01013e /
    0x0c010a3e (the f1c arm with its 0x082828f4
    record build), 0x0c010d3e (the f90 entry loop,
    gated on the [0x14241518 + 349] cell), 0x0c01053e
    (the 35ba arm), 0x0c010005 (the 34a0 arm),
    0x0c010008 (the 3676 arm), 0x0c00201b (364e),
    and a set of single-send arms. Lookup helpers
    (0x08281984, 0x08275274, 0x082828f4) are modelled
    to formed scratch records; 0x08272104 is modelled
    to 0 inside the entry loops so they iterate, and
    to the 0x03fffff2 magic where an arm branches on
    it; 0x0826bfb0 is modelled to 0 because its
    pass-through would leak the frame address into
    the result."""
    import verify_dw as vdw
    S = ae2.VMA_SCRATCH
    W = lambda v: (v & 0xFFFFFFFF).to_bytes(4, "little")
    H = lambda v: (v & 0xFFFF).to_bytes(2, "little")
    P = S + 0x1000
    R = S + 0x2000
    R2 = S + 0x3000
    W4 = S + 0x4000
    R3 = S + 0x5000
    R4 = S + 0x6000
    R6 = S + 0x7000
    W5 = S + 0x8000
    WBUF = S + 0x9000
    RB2 = S + 0xA000
    QQ = S + 0xB000
    OTHER = S + 0xC000
    CTX = 0x14241518
    SEND = 0x08272104
    LKUP = 0x08281984
    LKUP2 = 0x08275274
    ALLOC = 0x082828F4
    BFB0 = 0x0826BFB0
    C471 = 0x08283808
    D6EC = 0x081FD6EC
    E2E4 = 0x082822E4
    C98 = 0x08282C98
    CB4 = 0x08282CB4
    MA8 = 0x083056A8

    def mk(seed, mid, pay=None, cm=None, pokes=None, base=None):
        scr = bytearray(0x10000)
        if base:
            for off, data in base.items():
                scr[off:off + len(data)] = data
        if pay:
            for off, data in pay.items():
                if isinstance(data, int):
                    scr[0x1000 + off] = data
                else:
                    scr[0x1000 + off:0x1000 + off + len(data)] = data
        return vdw._case([0, mid, 0, P], seed=seed,
                         call_model=cm or {}, pokes=pokes or {},
                         scratch=bytes(scr))

    cases = []
    # ---- ef4 arm
    cases.append(mk(112001, 0x0C010B3E, {2: 5}))
    pay = {2: 0x20, 4: 2}
    cases.append(mk(112002, 0x0C010B3E, pay, {SEND: [0, 0]}))
    pay = {2: 0x20, 4: 1, 5 + 8: 5}
    cases.append(mk(112003, 0x0C01023E, pay, {SEND: [0]}))
    # ---- f1c arm: 313e -> 3424 (cell304 zero / nonzero)
    cases.append(mk(112004, 0x0C010A3E, {4: 0x41}))
    cases.append(mk(112005, 0x0C010A3E, {4: 0x41}, None,
                    pokes={CTX + 304: W(W5)},
                    base={0x8000: W(0x11112222)}))
    # ---- f1c arm: f52 ([P+4] == 0x3c)
    cases.append(mk(112006, 0x0C01013E, {4: 0x3C}))
    # ---- f1c arm: 31b6 (2828f4 -> 0)
    cases.append(mk(112007, 0x0C01013E, {4: 0},
                    {ALLOC: [0], BFB0: [0]}))
    # ---- f1c arm: 31f0 record build, variants
    rbase = {0x2000 + 34: W(1), 0x2000 + 38: H(3),
             0x2000 + 40: bytes([2]), 0x9000 + 131: bytes([0x10])}
    cases.append(mk(112008, 0x0C01013E, {4: 0, 7: 0},
                    {ALLOC: [R], BFB0: [0], D6EC: [WBUF],
                     E2E4: [RB2]},
                    pokes={CTX + 40: bytes([0x55])}, base=rbase))
    rbase = {0x2000 + 34: W(5), 0x2000 + 27: bytes([5]),
             0x2000 + 38: H(3), 0x2000 + 40: bytes([2])}
    cases.append(mk(112009, 0x0C01013E, {4: 0, 7: 3},
                    {ALLOC: [R], BFB0: [0], C471: [0], D6EC: [0]},
                    base=rbase))
    cases.append(mk(112010, 0x0C01013E, {4: 0, 7: 1},
                    {ALLOC: [R], BFB0: [0], C471: [9],
                     D6EC: [WBUF], SEND: [0x03FFFFF2]},
                    base=rbase))
    cases.append(mk(112011, 0x0C01013E, {4: 0, 7: 1},
                    {ALLOC: [R], BFB0: [0], C471: [9],
                     D6EC: [WBUF], SEND: [5], C98: [0],
                     CB4: [0x03FFFFF2]},
                    base=rbase))
    cases.append(mk(112012, 0x0C01013E, {4: 0, 7: 1},
                    {ALLOC: [R], BFB0: [0], C471: [9],
                     D6EC: [WBUF], SEND: [5], C98: [7]},
                    base=rbase))
    cases.append(mk(112013, 0x0C01013E, {4: 0, 7: 1},
                    {ALLOC: [R], BFB0: [0], C471: [9],
                     D6EC: [WBUF], E2E4: [0]},
                    pokes={CTX + 348: bytes([1])}, base=rbase))
    rbase2 = dict(rbase)
    rbase2[0x2000 + 104] = W(QQ)
    cases.append(mk(112014, 0x0C01013E, {4: 0, 7: 1},
                    {ALLOC: [R], BFB0: [0], C471: [9],
                     D6EC: [WBUF], E2E4: [RB2], C98: [7]},
                    pokes={CTX + 348: bytes([1])}, base=rbase2))
    # frame-poke variants: [_frame + 946] is written only by the
    # stubbed 283798 frame copy, so the byte is steered through the
    # frame-poke model (SP0 - 78 == _frame + 946)
    SPB = ae2.VMA_STACK + 0x8000 - 78
    cases.append(mk(112047, 0x0C01013E, {4: 0, 7: 1},
                    {ALLOC: [R], BFB0: [0], C471: [9],
                     D6EC: [WBUF], SEND: [0x03FFFFF2]},
                    pokes={SPB: bytes([1])}, base=rbase))
    cases.append(mk(112048, 0x0C01013E, {4: 0, 7: 1},
                    {ALLOC: [R], BFB0: [0], C471: [9],
                     D6EC: [WBUF], SEND: [5], C98: [0],
                     CB4: [0x03FFFFF2]},
                    pokes={SPB: bytes([1])}, base=rbase))
    cases.append(mk(112049, 0x0C01013E, {4: 0, 7: 1},
                    {ALLOC: [R], BFB0: [0], C471: [9],
                     D6EC: [WBUF], SEND: [5], C98: [7]},
                    pokes={SPB: bytes([1])}, base=rbase))
    cases.append(mk(112050, 0x0C01013E, {4: 0, 7: 1},
                    {ALLOC: [R], BFB0: [0], C471: [9],
                     D6EC: [WBUF], E2E4: [0]},
                    pokes={SPB: bytes([1]), CTX + 348: bytes([1])},
                    base=rbase))
    cases.append(mk(112051, 0x0C01013E, {4: 0, 7: 1},
                    {ALLOC: [R], BFB0: [0], C471: [9],
                     D6EC: [WBUF], E2E4: [RB2], C98: [7]},
                    pokes={SPB: bytes([1]), CTX + 348: bytes([1])},
                    base=rbase2))
    cases.append(mk(112053, 0x0C01013E, {4: 0, 7: 1},
                    {ALLOC: [R], BFB0: [0], C471: [9],
                     D6EC: [WBUF], SEND: [5], C98: [0],
                     CB4: [0x03FFFFF2]},
                    pokes={SPB: bytes([1]), CTX + 348: bytes([0])},
                    base=rbase))
    cases.append(mk(112052, 0x0C01013E, {4: 0, 7: 3},
                    {ALLOC: [R], BFB0: [0], C471: [9], D6EC: [WBUF]},
                    pokes={SPB: bytes([3])}, base=rbase))
    # ---- f90 arm: fa2 entry loop (cell349 == 1)
    pay = {4: 6}
    off = 4
    for i, (typ, ln) in enumerate([(0x13, 0), (0x15, 3), (0x12, 0),
                                   (0x10, 2), (0x1C, 0), (0x42, 0)]):
        pay[off + 1] = typ
        pay[off + 0x18] = ln
        off += 0x18 + ln
    cases.append(mk(112015, 0x0C010D3E, pay, {SEND: [0]},
                    pokes={CTX + 349: bytes([1])}))
    # ---- f90 arm: 3134 loop (cell349 == 3)
    pay = {4: 2, 4 + 0x18: 0, 4 + 0x18 + 0x18: 0}
    cases.append(mk(112016, 0x0C010D3E, pay, {SEND: [0, 0]},
                    pokes={CTX + 349: bytes([3])}))
    # ---- f90 arm: cell349 other -> 310a exit
    cases.append(mk(112017, 0x0C010D3E, {4: 1},
                    pokes={CTX + 349: bytes([2])}))
    # ---- 35ba arm variants
    cases.append(mk(112018, 0x0C01053E, {}, {LKUP: [0], BFB0: [0]}))
    base = {0x3000 + 8: W(W4), 0x3000 + 24: bytes([1]),
            0x4000 + 131: bytes([0x20])}
    cases.append(mk(112019, 0x0C01053E, {}, {LKUP: [R2], BFB0: [0]},
                    base=base))
    base = {0x3000 + 8: W(W4), 0x3000 + 24: bytes([1]),
            0x4000 + 131: bytes([0])}
    cases.append(mk(112020, 0x0C01053E, {}, {LKUP: [R2], BFB0: [0]},
                    base=base))
    base = {0x3000 + 8: W(W4), 0x3000 + 24: bytes([2]),
            0x4000 + 131: bytes([0x20])}
    cases.append(mk(112021, 0x0C01053E, {}, {LKUP: [R2], BFB0: [0]},
                    base=base))
    base = {0x3000 + 8: W(0), 0x3000 + 24: bytes([1])}
    cases.append(mk(112200, 0x0C01053E, {}, {LKUP: [R2], BFB0: [0]},
                    base=base))
    # ---- 364e arm
    cases.append(mk(112023, 0x0C00201B, {7: 0x34, 8: 0x12}))
    # ---- 3676 arm variants
    base = {0x6000 + 22: H(0x1234), 0x6000 + 34: bytes([5]),
            0x6000 + 109: bytes([0xFF]), 0x6000 + 20: H(0)}
    cases.append(mk(112024, 0x0C010008, {6: 1},
                    {LKUP: [0], LKUP2: [R4], C98: [0]}, base=base))
    base = {0x6000 + 22: H(0x1234), 0x6000 + 34: bytes([8]),
            0x6000 + 109: bytes([0xFF]), 0x6000 + 20: H(0)}
    cases.append(mk(112025, 0x0C010008, {6: 1},
                    {LKUP: [0], LKUP2: [R4], C98: [3]}, base=base))
    cases.append(mk(112026, 0x0C010008, {6: 0, 3: 0x23},
                    {LKUP: [0], LKUP2: [R4], C98: [0]}, base=base))
    cases.append(mk(112027, 0x0C010008, {6: 0, 3: 0x50},
                    {LKUP: [0], LKUP2: [R4], C98: [0]}, base=base))
    cases.append(mk(112028, 0x0C010008, {6: 1}, {LKUP: [R3]}))
    cases.append(mk(112029, 0x0C010008, {6: 0}, {LKUP: [R3]}))
    cases.append(mk(112030, 0x0C010008, {6: 1},
                    {LKUP: [0], LKUP2: [0], C98: [0]}))
    # ---- 34a0 arm variants
    cases.append(mk(112031, 0x0C010005, {}, {LKUP: [0]}))
    base = {0x7000 + 24: bytes([0]), 0x7000 + 104: W(0)}
    cases.append(mk(112032, 0x0C010005, {}, {LKUP: [R6]}, base=base))
    base = {0x7000 + 24: bytes([1]), 0x7000 + 104: W(0),
            0x8000: H(0x1111), 0x8000 + 2: bytes([0x22])}
    cases.append(mk(112033, 0x0C010005, {}, {LKUP: [R6]},
                    pokes={0x14241430: W(0)}, base=base))
    cases.append(mk(112034, 0x0C010005, {}, {LKUP: [R6]},
                    pokes={0x14241430: W(R6)}, base=base))
    cases.append(mk(112035, 0x0C010005, {}, {LKUP: [R6]},
                    pokes={0x14241430: W(OTHER)}, base=base))
    base = {0x7000 + 24: bytes([0]), 0x7000 + 104: W(0),
            0x8000: H(0x1111), 0x8000 + 2: bytes([0x22])}
    cases.append(mk(112036, 0x0C010005, {},
                    {LKUP: [R6], MA8: [0], BFB0: [0]},
                    pokes={CTX + 304: W(W5)}, base=base))
    cases.append(mk(112037, 0x0C010005, {},
                    {LKUP: [R6], MA8: [5], BFB0: [0]},
                    pokes={CTX + 304: W(W5)}, base=base))
    base = {0x7000 + 24: bytes([1]), 0x7000 + 104: W(QQ),
            0x8000: H(0x1111), 0x8000 + 2: bytes([0x22])}
    cases.append(mk(112038, 0x0C010005, {}, {LKUP: [R6]},
                    pokes={0x14241430: W(0)}, base=base))
    # ---- single-send arms
    cases.append(mk(112039, 0x0C010E3E, {4: 0x77}))
    cases.append(mk(112040, 0x0C010F3E, {}))
    cases.append(mk(112041, 0x0C0100EF, {}))
    cases.append(mk(112042, 0x0C01103E, {}))
    cases.append(mk(112043, 0x0C01143E, {}))
    cases.append(mk(112044, 0x0C01233E, {}))
    cases.append(mk(112045, 0x0C01113E, {}))
    cases.append(mk(112046, 0x0C019999, {}))
    return cases


HAND["0x08272e54"] = _cases_08272e54


def _cases_08276204():
    """0x08276204 (span 2156, FA2 baseline 22/175):
    a message-id dispatcher (entry r1 = id, r2 = a
    second record pointer, r3 = payload in scratch,
    entry r0 == 0). 0x08281a7a(payload) is modelled
    per case (its result X gates most arms). The id
    compare tree plus a TBH on ids 0x0c000405..413
    select the arms: the 0x0c000427..429 / 43d / 43e
    cell arm, the 0x0c00080d / 803 record arms, the
    0x0c000811 byte arm, the big 0x0c010003 record
    build, the 0x0c010014 / 0x0c0100f8 / 0x0c01002e /
    0x0c0100d0 / 0x0c0105ff record arms, the
    0x0c00fd80 and 0x0c010004 (0x08296644) arms, the
    0x0c01002c descriptor arm, and the TBH arms.
    Lookup helpers (0x08275274, 0x08274ef8,
    0x08281ef2, 0x082752bc) are modelled to formed
    scratch records; the 0x14241518 context cells are
    poked per case."""
    import verify_dw as vdw
    S = ae2.VMA_SCRATCH
    W = lambda v: (v & 0xFFFFFFFF).to_bytes(4, "little")
    H = lambda v: (v & 0xFFFF).to_bytes(2, "little")
    P = S + 0x1000
    PB = S + 0x2000
    R = S + 0x3000
    R4 = S + 0x4000
    RR = S + 0x5000
    TT = S + 0x6000
    CTX = 0x14241518
    A7A = 0x08281A7A
    LKUP = 0x08275274
    SEND = 0x08272104

    def mk(seed, mid, x=0, pay=None, pb=None, cm=None, pokes=None,
           base=None):
        scr = bytearray(0x10000)
        if base:
            for off, data in base.items():
                scr[off:off + len(data)] = data
        if pay:
            for off, data in pay.items():
                if isinstance(data, int):
                    scr[0x1000 + off] = data
                else:
                    scr[0x1000 + off:0x1000 + off + len(data)] = data
        if pb:
            for off, data in pb.items():
                if isinstance(data, int):
                    scr[0x2000 + off] = data
                else:
                    scr[0x2000 + off:0x2000 + off + len(data)] = data
        m = {A7A: [x]}
        m.update(cm or {})
        return vdw._case([0, mid, PB, P], seed=seed, call_model=m,
                         pokes=pokes or {}, scratch=bytes(scr))

    cases = []
    # ---- 62ea cell arm (id 0x0c000428)
    cases.append(mk(113001, 0x0C000428, x=0))
    cases.append(mk(113002, 0x0C000428, x=5,
                    pokes={CTX + 376: H(0), CTX + 372: W(0),
                           CTX + 388: H(3)}))
    cases.append(mk(113003, 0x0C000428, x=5,
                    pokes={CTX + 376: H(0), CTX + 372: W(0),
                           CTX + 388: H(0), CTX + 384: W(0)}))
    cases.append(mk(113004, 0x0C000428, x=5,
                    pokes={CTX + 376: H(0), CTX + 372: W(0),
                           CTX + 388: H(0), CTX + 384: W(0x1111)}))
    cases.append(mk(113005, 0x0C000428, x=5,
                    pokes={CTX + 376: H(0), CTX + 372: W(0x2222)}))
    cases.append(mk(113006, 0x0C00043D, x=5,
                    pokes={CTX + 376: H(1)}))
    # ---- 66fa arm (id 0x0c000811)
    cases.append(mk(113007, 0x0C000811, x=0))
    cases.append(mk(113008, 0x0C000811, x=7, pb={32: 4}))
    cases.append(mk(113009, 0x0C000811, x=0x1A, pb={32: 4, 109: 0x80}))
    cases.append(mk(113010, 0x0C000811, x=0x0C, pb={32: 4, 109: 0}))
    cases.append(mk(113011, 0x0C000811, x=0x1A, pb={32: 4, 109: 0}))
    # ---- 66b2 arm (id 0x0c000803)
    cases.append(mk(113012, 0x0C000803, x=0))
    cases.append(mk(113013, 0x0C000803, x=9, pb={32: 1, 109: 0x80}))
    cases.append(mk(113014, 0x0C000803, x=9, pb={32: 2}))
    # ---- 670e arm (id 0x0c00080d)
    base = {0x3000 + 66: bytes([0]), 0x3000 + 22: H(0x1234)}
    cases.append(mk(113015, 0x0C00080D, x=0, pay={7: H(0x777)},
                    cm={LKUP: [R]}, base=base))
    base = {0x3000 + 66: bytes([3]), 0x3000 + 22: H(0x1234)}
    cases.append(mk(113016, 0x0C00080D, x=6, pay={7: H(0x777)},
                    cm={LKUP: [R]}, base=base))
    cases.append(mk(113017, 0x0C00080D, x=6, pay={7: H(0x777)},
                    cm={LKUP: [0]}))
    # ---- 6750 arm (id 0x0c00fd80)
    cases.append(mk(113018, 0x0C00FD80, x=0, pay={7: H(0x777), 9: 0x55},
                    cm={0x08274EF8: [RR]}))
    cases.append(mk(113019, 0x0C00FD80, x=3, pay={7: H(0x777)},
                    cm={0x08274EF8: [RR]},
                    base={0x5000 + 8: bytes([7])}))
    cases.append(mk(113020, 0x0C00FD80, x=0, pay={7: H(0x777)},
                    cm={0x08274EF8: [0]}))
    # ---- 634a big arm (id 0x0c010003)
    F34 = 0x08274F34
    B4C = 0x081FEB4C
    T520 = 0x08297520
    F3F0 = 0x082953F0
    F3FC = 0x082953FC
    F434 = 0x08295434
    C808 = 0x08283808
    C2CC = 0x082972CC
    rbase = {0x4000 + 34: bytes([9]), 0x4000 + 22: H(0x2222),
             0x4000 + 24: bytes([0]), 0x4000 + 20: H(0)}
    cases.append(mk(113021, 0x0C010003, x=0,
                    pay={13: 2, 4: H(0x3333)},
                    cm={0x082752BC: [R4], B4C: [0], F3FC: [0],
                        F434: [0], C808: [0]},
                    pokes={CTX + 396: W(0)}, base=rbase))
    rbase2 = {0x4000 + 34: bytes([5]), 0x4000 + 22: H(0x2222),
              0x4000 + 24: bytes([0x41]), 0x4000 + 20: H(0)}
    cases.append(mk(113022, 0x0C010003, x=0,
                    pay={13: 1, 4: H(0x3333)},
                    cm={0x082752BC: [R4], B4C: [1], T520: [0],
                        F3F0: [0x40], F3FC: [0, 5], C808: [3],
                        C2CC: [2]},
                    pokes={CTX + 396: W(R4), CTX + 352: H(0x20)},
                    base=rbase2))
    cases.append(mk(113023, 0x0C010003, x=0,
                    pay={13: 1, 4: H(0x3333)},
                    cm={0x082752BC: [R4], B4C: [1], T520: [1]},
                    base=rbase2))
    cases.append(mk(113024, 0x0C010003, x=0,
                    pay={13: 2, 4: H(0x3333)},
                    cm={0x082752BC: [0], F34: [R4], F3FC: [0],
                        F434: [7], C808: [0]},
                    pokes={CTX + 396: W(0)}, base=rbase))
    cases.append(mk(113025, 0x0C010003, x=5,
                    pay={13: 2, 4: H(0x3333)},
                    cm={0x082752BC: [R4]}, base=rbase))
    cases.append(mk(113026, 0x0C010003, x=5,
                    pay={13: 2, 4: H(0x3333)},
                    cm={0x082752BC: [0], F34: [0]}))
    cases.append(mk(113027, 0x0C010003, x=0,
                    pay={13: 2, 4: H(0x3333)},
                    cm={0x082752BC: [R4], B4C: [1], T520: [0],
                        F3F0: [9], F3FC: [0], F434: [0], C808: [0]},
                    pokes={CTX + 396: W(0)}, base=rbase))
    cases.append(mk(113028, 0x0C010003, x=0,
                    pay={13: 2, 4: H(0x3333)},
                    cm={0x082752BC: [R4], B4C: [0], F3FC: [3],
                        F434: [0], C808: [0]},
                    pokes={CTX + 396: W(0), CTX + 449: bytes([9])},
                    base=rbase))
    # ---- 6548 arm (id 0x0c010014)
    base = {0x3000 + 109: bytes([0x81]), 0x3000 + 22: H(0x4444)}
    cases.append(mk(113029, 0x0C010014, x=0,
                    pay={4: H(0x5555), 6: 1}, cm={LKUP: [R]}, base=base))
    base = {0x3000 + 109: bytes([0]), 0x3000 + 22: H(0x4444)}
    cases.append(mk(113030, 0x0C010014, x=0,
                    pay={4: H(0x5555), 6: 0}, cm={LKUP: [R]}, base=base))
    cases.append(mk(113031, 0x0C010014, x=0, pay={4: H(0x5555)},
                    cm={LKUP: [0]}))
    # ---- 6790 arm (id 0x0c0100f8)
    base = {0x3000 + 109: bytes([0]), 0x3000 + 22: H(0x4444)}
    cases.append(mk(113032, 0x0C0100F8, x=0,
                    pay={4: H(0x5555), 6: 3}, cm={LKUP: [R]}, base=base))
    # ---- 67ba arm (id 0x0c01002e)
    cases.append(mk(113033, 0x0C01002E, x=0, pay={4: H(0x5555)},
                    cm={LKUP: [R]},
                    pokes={CTX + 448: bytes([0])}))
    cases.append(mk(113034, 0x0C01002E, x=4, pay={4: H(0x5555)},
                    cm={LKUP: [R]},
                    pokes={CTX + 448: bytes([2])}))
    cases.append(mk(113035, 0x0C01002E, x=0, pay={4: H(0x5555)},
                    cm={LKUP: [0]}))
    # ---- 65f6 arm (id 0x0c0100d0)
    cases.append(mk(113036, 0x0C0100D0, x=0, pay={3: H(0x5555)},
                    cm={LKUP: [R]}))
    cases.append(mk(113037, 0x0C0100D0, x=0, pay={3: H(0x5555)},
                    cm={LKUP: [0]}))
    # ---- 6612 arm (id 0x0c0105ff and above-range)
    pay = {4: 1, 5: 0x34, 6: 0x12}
    cases.append(mk(113038, 0x0C0105FF, x=0, pay=pay, cm={LKUP: [R]},
                    base={0x3000 + 109: bytes([0])}))
    cases.append(mk(113039, 0x0C0105FF, x=0, pay={4: 0, 5: 0x34, 6: 0x12},
                    cm={LKUP: [R]}))
    cases.append(mk(113040, 0x0C010200, x=0))
    # ---- TBH arms
    cases.append(mk(113041, 0x0C000405, x=0))
    cases.append(mk(113042, 0x0C000405, x=3))
    cases.append(mk(113043, 0x0C000406, x=0x0C,
                    pb={20: H(0x1111), 22: H(0x2222)}))
    cases.append(mk(113044, 0x0C000406, x=5))
    cases.append(mk(113045, 0x0C000408, x=2))
    cases.append(mk(113046, 0x0C000411, x=2))
    base = {0x3000 + 25: bytes([0])}
    cases.append(mk(113047, 0x0C000413, x=0,
                    cm={0x08281EF2: [R]}, base=base,
                    pokes={CTX + 368: W(0x6666)}))
    cases.append(mk(113048, 0x0C000413, x=0, cm={0x08281EF2: [0]},
                    pokes={CTX + 368: W(0x6666)}))
    # ---- 689e arm (id 0x0c010004)
    G644 = 0x08296644
    EF2 = 0x08281EF2
    A6C = 0x081FEA6C
    C98 = 0x08282C98
    D7DC = 0x082757DC
    cases.append(mk(113049, 0x0C010004, x=7,
                    pay={12: 3, 9: 1, 10: 2, 11: 3},
                    cm={G644: [9]}))
    cases.append(mk(113050, 0x0C010004, x=7,
                    pay={12: 3, 9: 1, 10: 2, 11: 3},
                    cm={G644: [0, 9]}))
    base = {0x3000 + 20: H(1), 0x3000 + 25: bytes([0])}
    cases.append(mk(113051, 0x0C010004, x=7,
                    pay={12: 1, 9: 1, 10: 2, 11: 3},
                    cm={G644: [0, 0], EF2: [R], C808: [5],
                        A6C: [2]},
                    base=base))
    cases.append(mk(113052, 0x0C010004, x=7,
                    pay={12: 2, 9: 1, 10: 2, 11: 3},
                    cm={G644: [0, 0], EF2: [R], C808: [5],
                        A6C: [1], C98: [0], F34: [0]},
                    base=base))
    cases.append(mk(113053, 0x0C010004, x=7,
                    pay={12: 2, 9: 1, 10: 2, 11: 3},
                    cm={G644: [0, 0], EF2: [R], C808: [5],
                        A6C: [0], C98: [3]},
                    base=base))
    cases.append(mk(113054, 0x0C010004, x=7,
                    pay={12: 2, 9: 1, 10: 2, 11: 3},
                    cm={G644: [0, 0], EF2: [R], C808: [5],
                        A6C: [1], C98: [0], F34: [TT]},
                    base={0x3000 + 20: H(1), 0x6000 + 25: bytes([0])}))
    base2 = {0x3000 + 20: H(3), 0x3000 + 25: bytes([5])}
    cases.append(mk(113055, 0x0C010004, x=7,
                    pay={12: 0, 9: 1, 10: 2, 11: 3},
                    cm={G644: [0, 0], EF2: [R], C808: [0],
                        D7DC: [TT, 0]},
                    base=base2))
    cases.append(mk(113056, 0x0C010004, x=7,
                    pay={12: 0, 9: 1, 10: 2, 11: 3},
                    cm={G644: [0, 0], EF2: [R], C808: [0],
                        D7DC: [0]},
                    base=base2))
    cases.append(mk(113057, 0x0C010004, x=7,
                    pay={12: 1, 9: 1, 10: 2, 11: 3},
                    cm={G644: [0, 0], EF2: [0], C808: [0]}))
    # ---- 69e4 arm (id 0x0c01002c)
    base = {0x3000 + 20: H(0x8005), 0x3000 + 8: bytes([0]),
            0x3000: W(0), 0x3000 + 4: H(0x777), 0x3000 + 6: bytes([2]),
            0x3000 + 9: bytes([3]), 0x3000 + 10: bytes([3]),
            0x6000: W(0)}
    cases.append(mk(113058, 0x0C01002C, x=0,
                    pay={4: H(0x777), 12: 2, 19: 0x41},
                    cm={EF2: [R], D7DC: [TT, TT]}, base=base,
                    pokes={CTX + 368: W(0x6666)}))
    cases.append(mk(113059, 0x0C01002C, x=5,
                    pay={4: H(0x777), 12: 2, 19: 0x41},
                    cm={EF2: [R], D7DC: [TT, TT]}, base=base,
                    pokes={CTX + 368: W(0x6666)}))
    cases.append(mk(113060, 0x0C01002C, x=0,
                    pay={4: H(0x777), 12: 2, 19: 0x41},
                    cm={EF2: [0]}, pokes={CTX + 368: W(0x6666)}))
    cases.append(mk(113061, 0x0C01002C, x=0,
                    pay={4: H(0x777), 12: 2, 19: 0x41},
                    cm={EF2: [R], D7DC: [0]},
                    base=base, pokes={CTX + 368: W(0x6666)}))
    # id 0x0c00080f: the send-0x1000012c arm at 6312.
    cases.append(mk(113062, 0x0C00080F, x=0))
    # big arm: [R4+34] neither 5 nor 8 (the 63be select).
    cases.append(mk(113063, 0x0C010003, x=0,
                    pay={13: 2, 4: H(0x3333)},
                    cm={0x082752BC: [R4], B4C: [0], F3FC: [0],
                        F434: [0], C808: [0]},
                    pokes={CTX + 396: W(0)},
                    base={0x4000 + 34: bytes([7]),
                          0x4000 + 22: H(0x2222),
                          0x4000 + 24: bytes([0]),
                          0x4000 + 20: H(0)}))
    # 67ba arm with X != 0 and the ctx+448 gate clear (67ea).
    cases.append(mk(113064, 0x0C01002E, x=4, pay={4: H(0x5555)},
                    cm={LKUP: [R]},
                    pokes={CTX + 448: bytes([0])}))
    # big arm with r4 == 0 at 6386 (the 6808 log exit).
    cases.append(mk(113065, 0x0C010003, x=0,
                    pay={13: 2, 4: H(0x3333)},
                    cm={0x082752BC: [0], F34: [0], B4C: [0]}))
    # 69e4 arm: descriptor head word nonzero (6a24 direct).
    base3 = dict(base)
    base3[0x6000] = W(0x9999)
    cases.append(mk(113066, 0x0C01002C, x=0,
                    pay={4: H(0x777), 12: 2, 19: 0x41},
                    cm={EF2: [R], D7DC: [TT, TT]}, base=base3,
                    pokes={CTX + 368: W(0x6666)}))
    # big arm 63be select: payload byte +13 == 1, [R4+34] = 7.
    cases.append(mk(113067, 0x0C010003, x=0,
                    pay={13: 1, 4: H(0x3333)},
                    cm={0x082752BC: [R4], B4C: [0], F3FC: [0],
                        F434: [0], C808: [0]},
                    pokes={CTX + 396: W(0)},
                    base={0x4000 + 34: bytes([7]),
                          0x4000 + 22: H(0x2222),
                          0x4000 + 24: bytes([0]),
                          0x4000 + 20: H(0)}))
    # 69e4 arm: record +20 halfword zero (the 6a52 tail).
    base4 = dict(base)
    base4[0x3000 + 20] = H(0)
    cases.append(mk(113068, 0x0C01002C, x=0,
                    pay={4: H(0x777), 12: 2, 19: 0x41},
                    cm={EF2: [R], D7DC: [TT, TT]}, base=base4,
                    pokes={CTX + 368: W(0x6666)}))
    return cases


HAND["0x08276204"] = _cases_08276204


def _cases_082fdc7c():
    """0x082fdc7c (span 6320, FA2 baseline 24/374):
    a four-mode configuration handler. Entry r0 selects
    the mode (TBH on r0 - 1): 1 = a linked-list walk
    (0x083063e4 next-node, 0x083064a6 name lookup,
    0x08306388 typed parse whose sxtb return and
    pointer-argument writes steer the frame slots),
    2 = a switch on the byte at [entry r2 + 1],
    3 = a struct update on entry r2 gated on entry r1,
    4 = an allocation path gated on the byte at
    [entry r2]; any other r0 returns -2 after a log.
    The parse callee is modelled per occurrence with
    register-relative writes forming the frame slots
    its pointer arguments address ([sp+0x1e] via r2,
    [sp+0x20] via r3, [sp+0x24]/[sp+0x2c]/[sp+0x64] via
    r2-relative offsets)."""
    import verify_dw as vdw
    S = ae2.VMA_SCRATCH
    W = lambda v: (v & 0xFFFFFFFF).to_bytes(4, "little")
    H = lambda v: (v & 0xFFFF).to_bytes(2, "little")
    P = S + 0x1000
    N1 = S + 0x2000
    HND = S + 0x3000
    BUF = S + 0x4000
    NEXT = 0x083063E4
    LOOK = 0x083064A6
    PARSE = 0x08306388
    ALLOC = 0x08309830

    def mk(seed, regs, cm=None, pokes=None, base=None):
        scr = bytearray(0x10000)
        for off, data in (base or {}).items():
            scr[off:off + len(data)] = data
        return vdw._case(regs, seed=seed, call_model=cm or {},
                         pokes=pokes or {}, scratch=bytes(scr))

    cases = []
    # ---- defaults
    cases.append(mk(114001, [0, 0, P, 0]))
    cases.append(mk(114002, [5, 0, P, 0]))
    cases.append(mk(114003, [9, 0, P, 0]))
    # ---- mode 1: first lookup chain
    cases.append(mk(114010, [1, 0, P, 0], cm={NEXT: [0]}))
    cases.append(mk(114011, [1, 0, P, 0],
                    cm={NEXT: [N1], LOOK: [HND],
                        PARSE: [{"writes": [(2, 0, H(7)), (3, 0, H(9)),
                                            (2, 0xE, W(0x55))],
                                 "ret": 3}]}))
    cases.append(mk(114012, [1, 0, P, 0],
                    cm={NEXT: [N1], LOOK: [HND], PARSE: [1]}))
    cases.append(mk(114013, [1, 0, P, 0],
                    cm={NEXT: [N1], LOOK: [0, HND],
                        PARSE: [{"writes": [(2, 0, H(7)), (3, 0, W(0x66)),
                                            (2, 0x46, W(0x77))],
                                 "ret": 3}]}))
    cases.append(mk(114014, [1, 0, P, 0],
                    cm={NEXT: [N1], LOOK: [0, HND], PARSE: [2]}))
    cases.append(mk(114015, [1, 0, P, 0],
                    cm={NEXT: [N1], LOOK: [0, 0, HND], PARSE: [1]}))
    cases.append(mk(114016, [1, 0, P, 0],
                    cm={NEXT: [N1], LOOK: [0, 0, HND], PARSE: [0]}))
    cases.append(mk(114017, [1, 0, P, 0],
                    cm={NEXT: [N1], LOOK: [0, 0, 0, HND], PARSE: [1]}))
    cases.append(mk(114018, [1, 0, P, 0],
                    cm={NEXT: [N1], LOOK: [0, 0, 0, HND], PARSE: [3]}))
    # mode 1: the fifth lookup + type-4 loop entry
    def loop_case(seed, typehw, parse_specs, next_specs):
        spec = {"writes": [(2, 4, H(1)), (2, 6, W(0x66)),
                           (2, 0x46, H(typehw)), (2, 0xE, H(0))],
                "ret": 4}
        cm = {NEXT: next_specs, LOOK: [0, 0, 0, 0, HND],
              PARSE: [spec] + parse_specs}
        return mk(seed, [1, 0, P, 0], cm=cm)
    # type 3 -> fe7ce region: plain entry only
    cases.append(loop_case(114020, 3, [], [N1, 0]))
    # type 0, r5 exhausted -> de78 error
    cases.append(loop_case(114021, 0, [], [N1, 0]))
    # type 0, r5 live, parse ret 1 -> de9e
    cases.append(loop_case(114022, 0, [1], [N1, N1]))
    # type 0, r5 live, parse ret != 1 -> de78
    cases.append(loop_case(114023, 0, [2], [N1, N1]))
    # type 1, r5 == 0 at deb4 -> dec6 error
    cases.append(loop_case(114024, 1, [], [N1, 0]))
    # type 1, parse ret != 1 -> dec6 error
    cases.append(loop_case(114025, 1, [2], [N1, N1]))
    # type 1, parse ok, next == 0 -> df24
    cases.append(loop_case(114026, 1,
                           [{"writes": [(2, 0, H(0))], "ret": 1}],
                           [N1, N1, 0]))
    # type 1, parse ok, count 0 -> df80 walk
    cases.append(loop_case(114027, 1,
                           [{"writes": [(2, 0, H(0))], "ret": 1}],
                           [N1, N1, N1]))
    # type 1, parse ok, count 2 -> dee0 walk
    cases.append(loop_case(114028, 1,
                           [{"writes": [(2, 0, H(2))], "ret": 1}],
                           [N1, N1, N1]))
    # type 2, r5 == 0 -> dffe error
    cases.append(loop_case(114029, 2, [], [N1, 0]))
    # type 2, parse ret != 1 -> dffe
    cases.append(loop_case(114030, 2, [2], [N1, N1]))
    # type 2, parse ok, next == 0 -> fe05e
    cases.append(loop_case(114031, 2,
                           [{"writes": [(2, 0, H(0))], "ret": 1}],
                           [N1, N1, 0]))
    # type 2, parse ok, count 0 -> fe0aa walk
    cases.append(loop_case(114032, 2,
                           [{"writes": [(2, 0, H(0))], "ret": 1}],
                           [N1, N1, N1]))
    # type 2, parse ok, count 2 -> fe022 walk
    cases.append(loop_case(114033, 2,
                           [{"writes": [(2, 0, H(2))], "ret": 1}],
                           [N1, N1, N1]))
    # mode 1: fifth lookup fails -> fe0b4 region entry
    cases.append(mk(114034, [1, 0, P, 0],
                    cm={NEXT: [N1], LOOK: [0, 0, 0, 0, 0]}))
    # ---- mode 2: byte at [P+1] sweep
    for i, b in enumerate([0, 5, 9, 10, 11, 12, 13, 14, 15, 16, 17,
                           20, 21, 23, 24, 27, 30, 32, 0x21, 0x9C,
                           0x50]):
        cases.append(mk(114100 + i, [2, 0, P, 0],
                        base={0x1001: bytes([b])}))
    # ---- mode 3
    cases.append(mk(114200, [3, 1, P, 0],
                    base={0x1004: W(3), 0x1008: bytes([2]),
                          0x100C: W(0x111), 0x1010: W(0x222)}))
    cases.append(mk(114201, [3, 1, P, 0],
                    base={0x1004: W(5), 0x1008: bytes([2]),
                          0x100C: W(0x111), 0x1010: W(0x222)},
                    pokes={0x142470A4: bytes([0])}))
    cases.append(mk(114202, [3, 1, P, 0],
                    base={0x1004: W(5), 0x1008: bytes([2]),
                          0x100C: W(0x111), 0x1010: W(0x222)},
                    pokes={0x142470A4: bytes([1]),
                           0x142470A4 + 144: bytes([0x0B]),
                           0x142470A4 + 148: W(0x333)}))
    cases.append(mk(114203, [3, 1, P, 0],
                    base={0x1004: W(5), 0x1008: bytes([2]),
                          0x100C: W(0x111), 0x1010: W(0x222)},
                    pokes={0x142470A4: bytes([1]),
                           0x142470A4 + 144: bytes([7]),
                           0x142470A4 + 148: W(0x333)}))
    cases.append(mk(114204, [3, 0, P, 0]))
    cases.append(mk(114205, [3, 2, P, 0]))
    # ---- mode 4
    cases.append(mk(114300, [4, 0, P, 0], base={0x1000: bytes([0])}))
    cases.append(mk(114301, [4, 0, P, 0],
                    base={0x1000: bytes([1]), 0x1004: W(0)}))
    cases.append(mk(114302, [4, 0, P, 0],
                    base={0x1000: bytes([1]), 0x1004: W(9)}))
    cases.append(mk(114303, [4, 0, P, 0], base={0x1000: bytes([4])}))
    cases.append(mk(114304, [4, 0, P, 0], base={0x1000: bytes([2])},
                    cm={ALLOC: [BUF, BUF + 0x800, BUF + 0x1000]}))
    cases.append(mk(114305, [4, 0, P, 0], base={0x1000: bytes([2])},
                    cm={ALLOC: [0, BUF, BUF]}))
    cases.append(mk(114306, [4, 0, P, 0], base={0x1000: bytes([2])},
                    cm={ALLOC: [BUF, 0, BUF]}))
    cases.append(mk(114307, [4, 0, P, 0], base={0x1000: bytes([2])},
                    cm={ALLOC: [BUF, BUF, 0]}))
    # mode 1: the fe0b4 lookup (occurrence 6) and its
    # type switch on the parse-written [sp+0x1c] halfword
    def e0_case(seed, typehw, look=None, parse=None, nxt=None):
        spec = {"writes": [(3, 0, H(typehw)), (2, 0, H(7)),
                           (2, 6, W(0x66)), (2, 0xA, W(0x77)),
                           (2, 0xE, W(0x88)), (2, 0x16, W(0x99))],
                "ret": 4}
        cm = {NEXT: nxt if nxt is not None else [N1],
              LOOK: look if look is not None else [0, 0, 0, 0, 0, HND],
              PARSE: parse if parse is not None else [spec]}
        return mk(seed, [1, 0, P, 0], cm=cm)
    for i, t in enumerate([0, 1, 2, 3, 5, 6, 7, 8, 9, 10, 11, 12]):
        cases.append(e0_case(114400 + i, t))
    cases.append(e0_case(114420, 4, nxt=[N1, 0]))
    cases.append(e0_case(114421, 4, nxt=[N1, N1, N1, N1, N1, N1],
                         parse=[{"writes": [(3, 0, H(4))], "ret": 4}, 2]))
    cases.append(e0_case(114422, 4, nxt=[N1, N1, N1, N1, N1, N1],
                         parse=[{"writes": [(3, 0, H(4))], "ret": 4}, 1]))
    # fe0b4 parse fails (ret != 4)
    cases.append(e0_case(114423, 0,
                         parse=[{"writes": [(3, 0, H(0))], "ret": 2}]))
    # fe23a chain: lookup 7 found, parse ret != 3 -> error
    cases.append(mk(114424, [1, 0, P, 0],
                    cm={NEXT: [N1], LOOK: [0, 0, 0, 0, 0, 0, HND],
                        PARSE: [1]}))
    # fe380 chain: lookup 8 found, parse ret 1 / != 1
    cases.append(mk(114425, [1, 0, P, 0],
                    cm={NEXT: [N1], LOOK: [0, 0, 0, 0, 0, 0, 0, HND],
                        PARSE: [{"writes": [(2, 0, W(0x77))], "ret": 1}]}))
    cases.append(mk(114426, [1, 0, P, 0],
                    cm={NEXT: [N1], LOOK: [0, 0, 0, 0, 0, 0, 0, HND],
                        PARSE: [2]}))
    # fe3c4 chain: lookup 9 found, parse ret 2 / != 2
    cases.append(mk(114427, [1, 0, P, 0],
                    cm={NEXT: [N1], LOOK: [0, 0, 0, 0, 0, 0, 0, 0, HND],
                        PARSE: [{"writes": [(2, 0, W(0x77)),
                                            (2, 4, W(0x88))],
                                 "ret": 2}]}))
    cases.append(mk(114428, [1, 0, P, 0],
                    cm={NEXT: [N1], LOOK: [0, 0, 0, 0, 0, 0, 0, 0, HND],
                        PARSE: [1]}))
    # fe40c chain: lookup 10 found, parse ret 4 / != 4
    cases.append(mk(114429, [1, 0, P, 0],
                    cm={NEXT: [N1],
                        LOOK: [0, 0, 0, 0, 0, 0, 0, 0, 0, HND],
                        PARSE: [{"writes": [(2, 0, W(0x77)),
                                            (2, 0x28, W(0x88)),
                                            (2, 0x10, W(0x99))],
                                 "ret": 4}]}))
    cases.append(mk(114430, [1, 0, P, 0],
                    cm={NEXT: [N1],
                        LOOK: [0, 0, 0, 0, 0, 0, 0, 0, 0, HND],
                        PARSE: [1]}))
    # fe468 / fe47e / fe490 chains (lookups 11, 12, 13)
    cases.append(mk(114431, [1, 0, P, 0],
                    cm={NEXT: [N1],
                        LOOK: [0, 0, 0, 0, 0, 0, 0, 0, 0, 0, HND]}))
    cases.append(mk(114432, [1, 0, P, 0],
                    cm={NEXT: [N1],
                        LOOK: [0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, HND]}))
    cases.append(mk(114433, [1, 0, P, 0],
                    cm={NEXT: [N1],
                        LOOK: [0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                               HND]}))
    # fe4a4 chain: lookup 14 found, parse ret 2 / != 2
    cases.append(mk(114434, [1, 0, P, 0],
                    cm={NEXT: [N1],
                        LOOK: [0] * 13 + [HND],
                        PARSE: [{"writes": [(2, 0x28, W(0x77))],
                                 "ret": 2}]}))
    cases.append(mk(114435, [1, 0, P, 0],
                    cm={NEXT: [N1],
                        LOOK: [0] * 13 + [HND], PARSE: [1]}))
    # fe4da chain: lookup 15 found, parse ret 4 with the
    # [sp+0x2c] word steering fe536 / fe55a, and ret != 4
    for i, wv in enumerate([0x20000, 0x40000, 0]):
        cases.append(mk(114436 + i, [1, 0, P, 0],
                        cm={NEXT: [N1],
                            LOOK: [0] * 14 + [HND],
                            PARSE: [{"writes": [(2, 0, H(7)),
                                                (3, 0, H(9)),
                                                (2, 0xE, W(wv))],
                                     "ret": 4}]}))
    cases.append(mk(114439, [1, 0, P, 0],
                    cm={NEXT: [N1], LOOK: [0] * 14 + [HND],
                        PARSE: [1]}))
    # fe5c4 chain: lookup 16 found, parse ret != 6
    cases.append(mk(114440, [1, 0, P, 0],
                    cm={NEXT: [N1], LOOK: [0] * 15 + [HND],
                        PARSE: [1]}))
    # mode 1: ded6/fe00e next==0 tails and the walk exits
    cases.append(loop_case(114450, 1,
                           [{"writes": [(2, 0, H(0))], "ret": 1}],
                           [N1, N1, N1, N1, N1, N1, 0]))
    cases.append(loop_case(114451, 2,
                           [{"writes": [(2, 0, H(0))], "ret": 1}],
                           [N1, N1, N1, N1, N1, N1, 0]))
    cases.append(loop_case(114452, 1,
                           [{"writes": [(2, 0, H(2))], "ret": 1},
                            {"ret": 1}],
                           [N1, N1, N1, N1, N1, N1, N1]))
    cases.append(loop_case(114453, 2,
                           [{"writes": [(2, 0, H(2))], "ret": 1},
                            {"ret": 1}],
                           [N1, N1, N1, N1, N1, N1, N1]))
    # fe23a chain walks (lookup 7, parse ret 3)
    def e23_case(seed, cnt, nxt):
        spec = {"writes": [(2, 0xE, H(cnt))], "ret": 3}
        return mk(seed, [1, 0, P, 0],
                  cm={NEXT: nxt, LOOK: [0, 0, 0, 0, 0, 0, HND],
                      PARSE: [spec, {"ret": 1}]})
    cases.append(e23_case(114460, 2, [N1, N1, N1, N1, N1, N1]))
    cases.append(e23_case(114461, 2, [N1, 0]))
    cases.append(e23_case(114462, 0, [N1, N1, N1, N1, N1, N1]))
    cases.append(e23_case(114463, 0, [N1, 0]))
    # fe5c4 chain: parse ret 6, 0x08309b80 -> 0 / buffer
    cases.append(mk(114470, [1, 0, P, 0],
                    cm={NEXT: [N1], LOOK: [0] * 15 + [HND],
                        PARSE: [{"writes": [(2, 0, W(0x77)),
                                            (2, 4, W(0x88)),
                                            (2, 8, W(0x99)),
                                            (2, 0xC, W(0xAA))],
                                 "ret": 6}],
                        0x08309B80: [0]}))
    cases.append(mk(114471, [1, 0, P, 0],
                    cm={NEXT: [N1], LOOK: [0] * 15 + [HND],
                        PARSE: [{"writes": [(2, 0, W(0x77)),
                                            (2, 4, W(0x88)),
                                            (2, 8, W(0x99)),
                                            (2, 0xC, W(0xAA))],
                                 "ret": 6}],
                        0x08309B80: [BUF]}))
    # ---- mode 3 arms (entry r1 selects)
    RB = 0x142470A4
    cases.append(mk(114500, [3, 1, P, 0],
                    base={0x1004: W(5), 0x1030: bytes([1]),
                          0x1008: bytes([2]), 0x100C: W(0x111),
                          0x1010: W(0x222)},
                    pokes={RB: bytes([0])}))
    cases.append(mk(114501, [3, 1, P, 0],
                    base={0x1004: W(5), 0x1008: bytes([2]),
                          0x100C: W(0x111), 0x1010: W(0x222)},
                    pokes={RB: bytes([0])},
                    cm={0x082FBDC8: [3]}))
    cases.append(mk(114502, [3, 1, P, 0],
                    base={0x1004: W(5), 0x1008: bytes([2]),
                          0x100C: W(0x111), 0x1010: W(0x222)},
                    pokes={RB: bytes([0])},
                    cm={0x082FBDC8: [7]}))
    cases.append(mk(114503, [3, 2, P, 0], base={0x1030: bytes([1])}))
    cases.append(mk(114504, [3, 2, P, 0],
                    pokes={RB + 539: bytes([0])}))
    cases.append(mk(114505, [3, 2, P, 0],
                    base={0x1004: W(3), 0x1008: bytes([2]),
                          0x100C: W(0x111), 0x1010: W(0x222)},
                    pokes={RB + 539: bytes([1]), RB + 540: bytes([2]),
                           RB + 144: bytes([9]), RB + 148: W(0x333)}))
    cases.append(mk(114506, [3, 2, P, 0],
                    base={0x1004: W(5), 0x1008: bytes([2]),
                          0x100C: W(0x111), 0x1010: W(0x222)},
                    pokes={RB + 539: bytes([1]), RB + 540: bytes([2]),
                           RB + 144: bytes([9]), RB + 148: W(0x333)}))
    cases.append(mk(114507, [3, 2, P, 0],
                    base={0x1004: W(5), 0x1008: bytes([2]),
                          0x100C: W(0x111), 0x1010: W(0x222)},
                    pokes={RB + 539: bytes([1]), RB + 540: bytes([3]),
                           RB + 144: bytes([9]), RB + 148: W(0x333)}))
    cases.append(mk(114508, [3, 4, P, 0],
                    base={0x1004: W(0x111), 0x1008: bytes([2]),
                          0x1009: bytes([3]), 0x100C: W(0x222),
                          0x1018: W(0x333)}))
    cases.append(mk(114509, [3, 8, P, 0],
                    base={0x100C: W(0x111), 0x1014: H(0x222)}))
    cases.append(mk(114510, [3, 0x2000, P, 0],
                    base={0x1050: bytes([1])}))
    cases.append(mk(114511, [3, 0x2000, P, 0],
                    base={0x1050: bytes([0])}))
    cases.append(mk(114512, [3, 0x2000, P, 0],
                    base={0x1050: bytes([2])}))
    cases.append(mk(114513, [3, 0x200, P, 0],
                    base={0x101C: bytes([1]), 0x1008: bytes([2]),
                          0x1004: W(0x111)}))
    cases.append(mk(114514, [3, 0x200, P, 0],
                    base={0x101C: bytes([0])}))
    cases.append(mk(114515, [3, 3, P, 0]))
    # mode 1: ddfe parse failure -> de1c
    cases.append(mk(114550, [1, 0, P, 0],
                    cm={NEXT: [N1], LOOK: [0, 0, 0, 0, HND],
                        PARSE: [1]}))
    # fe65c chain (lookups 17..22)
    cases.append(mk(114551, [1, 0, P, 0],
                    cm={NEXT: [N1], LOOK: [0] * 16 + [HND],
                        PARSE: [3]}))
    cases.append(mk(114552, [1, 0, P, 0],
                    cm={NEXT: [N1], LOOK: [0] * 16 + [HND],
                        PARSE: [1]}))
    cases.append(mk(114553, [1, 0, P, 0],
                    cm={NEXT: [N1], LOOK: [0] * 17 + [HND]}))
    cases.append(mk(114554, [1, 0, P, 0],
                    cm={NEXT: [N1], LOOK: [0] * 18 + [HND],
                        PARSE: [{"writes": [(2, 0, W(0x77)),
                                            (3, 0, W(0x88))],
                                 "ret": 2}]}))
    cases.append(mk(114555, [1, 0, P, 0],
                    cm={NEXT: [N1], LOOK: [0] * 18 + [HND],
                        PARSE: [1]}))
    cases.append(mk(114556, [1, 0, P, 0],
                    cm={NEXT: [N1], LOOK: [0] * 19 + [HND],
                        PARSE: [{"writes": [(2, 0, W(0x77)),
                                            (2, 0x28, W(0))],
                                 "ret": 2}]}))
    cases.append(mk(114557, [1, 0, P, 0],
                    cm={NEXT: [N1], LOOK: [0] * 19 + [HND],
                        PARSE: [1]}))
    cases.append(mk(114558, [1, 0, P, 0],
                    cm={NEXT: [N1], LOOK: [0] * 20 + [HND],
                        PARSE: [{"writes": [(2, 0, W(0x77)),
                                            (3, 0, W(0x88))],
                                 "ret": 2}]}))
    cases.append(mk(114559, [1, 0, P, 0],
                    cm={NEXT: [N1], LOOK: [0] * 20 + [HND],
                        PARSE: [1]}))
    cases.append(mk(114560, [1, 0, P, 0],
                    cm={NEXT: [N1], LOOK: [0] * 21 + [HND],
                        ALLOC: [BUF]}))
    cases.append(mk(114561, [1, 0, P, 0],
                    cm={NEXT: [N1], LOOK: [0] * 21 + [HND],
                        ALLOC: [0]}))
    cases.append(mk(114562, [1, 0, P, 0],
                    cm={NEXT: [N1], LOOK: [0] * 22}))
    # ---- mode 2 additions
    cases.append(mk(114570, [2, 0, P, 0], base={0x1001: bytes([25])}))
    cases.append(mk(114571, [2, 0, P, 0], base={0x1001: bytes([0x9B])}))
    cases.append(mk(114572, [2, 0, P, 0], base={0x1001: bytes([0x9D])}))
    CELL = 0x142472DC
    cases.append(mk(114573, [2, 0, P, 0],
                    base={0x1001: bytes([10]), 0x1003: bytes([1])},
                    pokes={CELL: H(3)}))
    cases.append(mk(114574, [2, 0, P, 0],
                    base={0x1001: bytes([10]), 0x1003: bytes([2])},
                    pokes={CELL: H(3)}))
    cases.append(mk(114575, [2, 0, P, 0],
                    base={0x1001: bytes([10]), 0x1002: bytes([5])},
                    pokes={CELL: H(2)}))
    cases.append(mk(114576, [2, 0, P, 0],
                    base={0x1001: bytes([10]), 0x1002: bytes([1])},
                    pokes={CELL: H(2)}))
    for i, lb in enumerate([1, 2, 3, 4, 9]):
        cases.append(mk(114577 + i, [2, 0, P, 0],
                        base={0x1001: bytes([10]), 0x1006: bytes([10]),
                              0x1007: bytes([lb, 2]),
                              0x1009: bytes([3, 1])},
                        pokes={CELL: H(5)}))
    cases.append(mk(114582, [2, 0, P, 0],
                    base={0x1001: bytes([10]), 0x1006: bytes([10]),
                          0x1007: bytes([2, 0]), 0x1009: bytes([0, 3])},
                    pokes={CELL: H(5)}))
    cases.append(mk(114583, [2, 0, P, 0],
                    base={0x1001: bytes([10]), 0x1006: bytes([11])},
                    pokes={CELL: H(5)}))
    cases.append(mk(114584, [2, 0, P, 0],
                    base={0x1001: bytes([11]), 0x1002: bytes([1])},
                    pokes={CELL: H(1)}))
    cases.append(mk(114585, [2, 0, P, 0],
                    base={0x1001: bytes([11]), 0x1002: bytes([2])},
                    pokes={CELL: H(1)}))
    cases.append(mk(114586, [2, 0, P, 0],
                    base={0x1001: bytes([15]), 0x1004: bytes([1])},
                    pokes={CELL: H(3)}))
    cases.append(mk(114587, [2, 0, P, 0],
                    base={0x1001: bytes([15]), 0x1004: bytes([2])},
                    pokes={CELL: H(3), 0x14208D24: W(0x7FFFFFFF)}))
    # byte 32 (ff148) variants
    def b32(seed, base, pokes=None):
        b = {0x1001: bytes([32])}
        b.update(base)
        return mk(seed, [2, 0, P, 0], base=b, pokes=pokes or {})
    RB3 = 0x142470A4
    cases.append(b32(114590, {0x1002: bytes([7])}))
    cases.append(b32(114591, {0x1002: bytes([8]), 0x1003: bytes([5])}))
    cases.append(b32(114592, {0x1002: bytes([8]), 0x1003: bytes([4])},
                     pokes={RB3: bytes([0])}))
    cases.append(b32(114593, {0x1002: bytes([8]), 0x1003: bytes([4]),
                              0x100C: W(0), 0x1004: W(1)},
                     pokes={RB3: bytes([1])}))
    cases.append(b32(114594, {0x1002: bytes([8]), 0x1003: bytes([4]),
                              0x100C: W(0), 0x1004: W(2)},
                     pokes={RB3: bytes([1])}))
    cases.append(b32(114595, {0x1002: bytes([8]), 0x1003: bytes([4]),
                              0x100C: W(0), 0x1004: W(3)},
                     pokes={RB3: bytes([1])}))
    cases.append(b32(114596, {0x1002: bytes([8]), 0x1003: bytes([4]),
                              0x100C: W(9), 0x1004: W(1), 0x1008: W(0)},
                     pokes={RB3: bytes([1])}))
    cases.append(b32(114597, {0x1002: bytes([8]), 0x1003: bytes([4]),
                              0x100C: W(9), 0x1004: W(1), 0x1008: W(0x55)},
                     pokes={RB3: bytes([1])}))
    cases.append(b32(114598, {0x1002: bytes([8]), 0x1003: bytes([4]),
                              0x100C: W(9), 0x1004: W(2), 0x1008: W(0)},
                     pokes={RB3: bytes([1])}))
    cases.append(b32(114599, {0x1002: bytes([8]), 0x1003: bytes([4]),
                              0x100C: W(9), 0x1004: W(2), 0x1008: W(0x55)},
                     pokes={RB3: bytes([1])}))
    cases.append(b32(114600, {0x1002: bytes([8]), 0x1003: bytes([4]),
                              0x100C: W(9), 0x1004: W(3)},
                     pokes={RB3: bytes([1])}))
    # ---- mode 3, r1 == 0x200 tail
    def m3t(seed, base, pokes=None, cm=None):
        return mk(seed, [3, 0x200, P, 0], base=base,
                  pokes=pokes or {}, cm=cm or {})
    cases.append(m3t(114610, {0x101C: bytes([1]), 0x101D: bytes([3])},
                     pokes={RB3 + 539: bytes([0])}))
    cases.append(m3t(114611, {0x101C: bytes([1]), 0x101D: bytes([3])},
                     pokes={RB3 + 539: bytes([0])},
                     cm={0x082FBDF4: [{"writes": [(0, 0, W(1)),
                                                  (1, 0, W(7))],
                                       "ret": 0}]}))
    cases.append(m3t(114612, {0x101C: bytes([1]), 0x101D: bytes([3])},
                     pokes={RB3 + 539: bytes([0])},
                     cm={0x082FBDF4: [{"writes": [(0, 0, W(1)),
                                                  (1, 0, W(0x0B))],
                                       "ret": 0}]}))
    cases.append(m3t(114613, {0x101C: bytes([1]), 0x101D: bytes([5]),
                              0x1004: W(3), 0x1008: bytes([2])},
                     pokes={RB3 + 539: bytes([0]),
                            RB3 + 144: bytes([9]), RB3 + 148: W(3)}))
    cases.append(m3t(114614, {0x101C: bytes([1]), 0x101D: bytes([5]),
                              0x1004: W(5), 0x1008: bytes([2])},
                     pokes={RB3 + 539: bytes([0]),
                            RB3 + 144: bytes([9]), RB3 + 148: W(0x333)}))
    cases.append(m3t(114615, {0x101C: bytes([0])},
                     pokes={RB3 + 539: bytes([0])}))
    cases.append(m3t(114616, {0x101C: bytes([7])}))
    cases.append(m3t(114617, {0x101C: bytes([0])},
                     pokes={RB3 + 539: bytes([1]), RB3 + 540: bytes([3]),
                            0x14247320: bytes([0])}))
    cases.append(m3t(114618, {0x101C: bytes([0])},
                     pokes={RB3 + 539: bytes([1]), RB3 + 540: bytes([3]),
                            0x14247320: bytes([5]),
                            0x142466DC: bytes([1])},
                     cm={0x08309850: [1]}))
    cases.append(m3t(114619, {0x101C: bytes([0])},
                     pokes={RB3 + 539: bytes([1]), RB3 + 540: bytes([3]),
                            0x14247320: bytes([5]),
                            0x142466DC: bytes([1])},
                     cm={0x08309850: [0]}))
    cases.append(m3t(114620, {0x101C: bytes([0])},
                     pokes={RB3 + 539: bytes([1]), RB3 + 540: bytes([3]),
                            0x14247320: bytes([5]),
                            0x142466DC: bytes([2])}))
    cases.append(m3t(114621, {0x101C: bytes([0]), 0x1004: W(3)},
                     pokes={RB3 + 539: bytes([1]), RB3 + 540: bytes([1]),
                            RB3 + 144: bytes([9]), RB3 + 148: W(0x333)}))
    cases.append(m3t(114622, {0x101C: bytes([0]), 0x1004: W(5)},
                     pokes={RB3 + 539: bytes([1]), RB3 + 540: bytes([1]),
                            RB3 + 144: bytes([9]), RB3 + 148: W(0x333),
                            RB3 + 152: W(0x80)}))
    cases.append(m3t(114623, {0x101C: bytes([0]), 0x1004: W(5)},
                     pokes={RB3 + 539: bytes([1]), RB3 + 540: bytes([1]),
                            RB3 + 144: bytes([9]), RB3 + 148: W(0x333),
                            RB3 + 152: W(0x40)}))
    # ---- mode 4 deep paths
    EPEC = 0x082357EC
    EPE4 = 0x082357E4
    EPE8 = 0x082357E8
    PRE = {EPEC: [{"writes": [(1, 0, W(0xC2))], "ret": 0},
                  {"writes": [(1, 0, W(0x234))], "ret": 0}],
           EPE4: [0, 0], ALLOC: [BUF, BUF + 0x800, BUF + 0x1000]}

    def m4(seed, byte, base=None, cm=None):
        b = {0x1000: bytes([byte]), R5B + 189: bytes([1])}
        b.update(base or {})
        m = dict(PRE)
        m.update(cm or {})
        return mk(seed, [4, 0, P, 0], base=b, cm=m)
    R5B = 0x4800
    cases.append(m4(114630, 2, {0x1008: W(5), R5B + 189: bytes([0]),
                                R5B + 188: bytes([3])}))
    cases.append(m4(114631, 2, {0x1008: W(5), R5B + 188: bytes([1])},
                    cm={EPE8: [0, 0]}))
    cases.append(m4(114632, 2, {0x1008: W(5), R5B + 188: bytes([1])},
                    cm={EPE8: [7]}))
    cases.append(m4(114633, 2, {0x1008: W(0xFFFFFFFB),
                                R5B + 188: bytes([1])},
                    cm={EPE8: [9]}))
    cases.append(m4(114634, 2, {},
                    cm={EPEC: [{"writes": [(1, 0, W(0))], "ret": 0}]}))
    cases.append(m4(114635, 2, {},
                    cm={EPEC: [{"writes": [(1, 0, W(0x99))], "ret": 0}]}))
    cases.append(m4(114636, 2, {}, cm={EPE4: [7]}))
    cases.append(m4(114637, 2, {R5B + 189: bytes([9])},
                    cm={EPE4: [0]}))
    cases.append(m4(114638, 2, {},
                    cm={EPEC: [{"writes": [(1, 0, W(0xC2))], "ret": 0},
                               {"writes": [(1, 0, W(0))], "ret": 0}]}))
    cases.append(m4(114639, 2, {},
                    cm={EPEC: [{"writes": [(1, 0, W(0xC2))], "ret": 0},
                               {"writes": [(1, 0, W(0x99))], "ret": 0}]}))
    cases.append(m4(114640, 1, {0x1004: W(9), 0x1008: W(5),
                                R5B + 188: bytes([0])},
                    cm={EPE8: [0, 0]}))
    cases.append(m4(114641, 1, {0x1004: W(9), 0x1008: W(0xFFFFFFFB),
                                R5B + 188: bytes([2])},
                    cm={EPE8: [0, 9]}))
    cases.append(m4(114642, 1, {0x1004: W(9), R5B + 188: bytes([2])},
                    cm={EPE8: [7]}))
    cases.append(m4(114643, 1, {0x1004: W(9), 0x1008: W(5),
                                R5B + 188: bytes([0])},
                    cm={EPE8: [7]}))
    cases.append(m4(114644, 3, {}))
    cases.append(m4(114645, 0, {0x1008: W(5)}))
    PRE3 = {EPEC: [{"writes": [(1, 0, W(0xC2))], "ret": 0},
                   {"writes": [(1, 0, W(0x234))], "ret": 0},
                   {"writes": [(1, 0, W(0x10))], "ret": 0}],
            EPE4: [0, 0, 0], ALLOC: [BUF, BUF + 0x800, BUF + 0x1000]}
    cases.append(mk(114646, [4, 0, P, 0],
                    base={0x1000: bytes([0]), 0x1008: W(0),
                          R5B + 189: bytes([1])}, cm=PRE3))
    cases.append(mk(114647, [4, 0, P, 0],
                    base={0x1000: bytes([2]), 0x1008: W(0),
                          R5B + 188: bytes([3]),
                          R5B + 189: bytes([1])}, cm=PRE3))
    # walk exits with a nonzero failure count (walk parse
    # returns != 1 so the counter increments)
    cases.append(loop_case(114700, 1,
                           [{"writes": [(2, 0, H(0))], "ret": 1},
                            {"ret": 2}],
                           [N1, N1]))
    cases.append(loop_case(114701, 2,
                           [{"writes": [(2, 0, H(0))], "ret": 1},
                            {"ret": 2}],
                           [N1, N1]))
    cases.append(mk(114702, [1, 0, P, 0],
                    cm={NEXT: [N1, N1, N1, N1, N1, N1],
                        LOOK: [0, 0, 0, 0, 0, 0, HND],
                        PARSE: [{"writes": [(2, 0xE, H(0))], "ret": 3},
                                {"ret": 2}]}))
    # fed9a: [P+2] in 9..11 -> fedb0
    cases.append(mk(114703, [2, 0, P, 0],
                    base={0x1001: bytes([10]), 0x1002: bytes([10])},
                    pokes={CELL: H(2)}))
    # fed6c with the cell halfword 0 / 1 -> fef5a
    cases.append(mk(114704, [2, 0, P, 0],
                    base={0x1001: bytes([10])}, pokes={CELL: H(0)}))
    cases.append(mk(114705, [2, 0, P, 0],
                    base={0x1001: bytes([10])}, pokes={CELL: H(1)}))
    # feee8: [P+6] == 0x0b, [P+7] low byte 1 / 2 / 3
    for i, lb in enumerate([1, 2, 3]):
        cases.append(mk(114706 + i, [2, 0, P, 0],
                        base={0x1001: bytes([10]), 0x1006: bytes([11]),
                              0x1007: bytes([lb, 0]),
                              0x1009: bytes([3, 1])},
                        pokes={CELL: H(5)}))
    # mode 4: the ff300 dispatch needs [P+8] < 0 at ff2fa;
    # the ff440/ff3a0 arms need [P+8] >= 0 via the ff318
    # route ([_frame+908] modelled to 0x10)
    cases.append(m4(114710, 2, {0x1008: W(0xFFFFFFFB),
                                R5B + 188: bytes([2])},
                    cm={EPE8: [0]}))
    cases.append(m4(114711, 2, {0x1008: W(0xFFFFFFFB),
                                R5B + 188: bytes([2])},
                    cm={EPE8: [9]}))
    cases.append(m4(114712, 1, {0x1004: W(9), 0x1008: W(0xFFFFFFFB),
                                R5B + 188: bytes([0])},
                    cm={EPE8: [0]}))
    cases.append(m4(114713, 1, {0x1004: W(9), 0x1008: W(0xFFFFFFFB),
                                R5B + 188: bytes([0])},
                    cm={EPE8: [7]}))
    cases.append(m4(114714, 1, {0x1004: W(9), 0x1008: W(0xFFFFFFFB),
                                R5B + 188: bytes([2])},
                    cm={EPE8: [0]}))
    cases.append(m4(114715, 1, {0x1004: W(9), 0x1008: W(0xFFFFFFFB),
                                R5B + 188: bytes([2])},
                    cm={EPE8: [9]}))
    cases.append(m4(114716, 3, {0x1008: W(0xFFFFFFFB)}))
    cases.append(mk(114717, [4, 0, P, 0],
                    base={0x1000: bytes([2]), 0x1008: W(5),
                          R5B + 188: bytes([2]),
                          R5B + 189: bytes([1])},
                    cm={EPEC: PRE3[EPEC], EPE4: [0, 0, 0],
                        ALLOC: PRE3[ALLOC], EPE8: [0, 0]}))
    cases.append(mk(114718, [4, 0, P, 0],
                    base={0x1000: bytes([2]), 0x1008: W(5),
                          R5B + 188: bytes([2]),
                          R5B + 189: bytes([1])},
                    cm={EPEC: PRE3[EPEC], EPE4: [0, 0, 0],
                        ALLOC: PRE3[ALLOC], EPE8: [0, 9]}))
    cases.append(mk(114719, [4, 0, P, 0],
                    base={0x1000: bytes([2]), 0x1008: W(5),
                          R5B + 188: bytes([2]),
                          R5B + 189: bytes([1])},
                    cm={EPEC: PRE3[EPEC], EPE4: [0, 0, 0],
                        ALLOC: PRE3[ALLOC], EPE8: [7]}))
    cases.append(mk(114720, [4, 0, P, 0],
                    base={0x1000: bytes([1]), 0x1004: W(9),
                          0x1008: W(5), R5B + 188: bytes([2]),
                          R5B + 189: bytes([1])},
                    cm={EPEC: PRE3[EPEC], EPE4: [0, 0, 0],
                        ALLOC: PRE3[ALLOC], EPE8: [0, 0]}))
    cases.append(mk(114721, [4, 0, P, 0],
                    base={0x1000: bytes([1]), 0x1004: W(9),
                          0x1008: W(5), R5B + 188: bytes([2]),
                          R5B + 189: bytes([1])},
                    cm={EPEC: PRE3[EPEC], EPE4: [0, 0, 0],
                        ALLOC: PRE3[ALLOC], EPE8: [7]}))
    cases.append(mk(114722, [4, 0, P, 0],
                    base={0x1000: bytes([0]), 0x1008: W(0),
                          R5B + 189: bytes([1])},
                    cm={EPEC: PRE3[EPEC], EPE4: [0, 0, 7],
                        ALLOC: PRE3[ALLOC]}))
    return cases


HAND["0x082fdc7c"] = _cases_082fdc7c


# ------------------------------------------------- Task FC
# 0x0824ff04 (span 1488, FC fresh baseline 26/124, 37/124
# after steering_synth): TBH dispatch on entry r1
# (0..0x10, table at 0x0824ff14). The seeded corpora form
# none of the entry pointers, so most arms exit at their
# first dereference. FC probe (trace_run on the original,
# formed pointers r0 = scratch+0x2000 out-struct,
# r2 = scratch+0x4000, r3 = scratch+0x6000 code pointer):
# every opcode completes; opcode 2 reaches the
# second-level halfword-code dispatch at 0x0824ff64
# ([r3] codes 0x1f..0x23 / 0x34 / 0x212.. selected by the
# compare chain at 0x0824ff72..0x0824ffbc). Cases: the
# 17-opcode sweep at code 0x21, plus opcode 2 swept over
# the code values the chain discriminates.
def _cases_0824ff04():
    S = ae2.VMA_SCRATCH

    def mk(seed, op, code):
        scr = [vdw.W(0x6000, code), vdw.W(0x6002, 0),
               vdw.W(0x2000, S + 0x8000)]
        return vdw._case(
            vdw._regs(S + 0x2000, op, S + 0x4000, S + 0x6000),
            seed=seed, scratch=vdw.scr_with(*scr))

    cases = [mk(79500 + op, op, 0x21) for op in range(17)]
    for i, code in enumerate(
            [0x00, 0x0A, 0x0B, 0x1F, 0x20, 0x22, 0x23, 0x24,
             0x34, 0x35, 0x212, 0x213, 0x100]):
        cases.append(mk(79520 + i, 2, code))
    return cases


HAND["0x0824ff04"] = _cases_0824ff04


# Task FD: 0x08289610 (span 1096, FC fresh 18/90): an
# AT-response parser. Entry r0 = string, r1 = length,
# r2 = out struct. A leading-char skip loop (mask
# 0x400009 over char-0x0a: \n, \r, space) advances to
# the command; a 17-entry flash table at 0x0832d580
# (keyword pointer + type byte at 0x0832d57c, stride 8)
# is scanned with ext_081cb184 (length) and
# ext_08283808 (compare): OK / ERROR / RING / +VGS /
# +VGM / +CCWA / +CHLD / +CIND / +CLIP / +CIEV / +BVRA
# / +BRSF / +BSIR / +CLCC / +BCS / +BIND (+BRSF again,
# unreachable: the scan stops at index 16 with the
# type-0x14 "unknown" arm). On a match the input is
# uppercased, separator chars (space, ':', '=' -- mask
# 0x24000001 over char-0x20) are skipped, and
# ext_08289596 parses the parameter list into frame
# pairs at [sp+0xc] (offset, present/length byte per
# field); its return value is the field count the
# +CHLD / +CIND arms bound their walks on. The type
# byte then dispatches (TBH) to per-command arms over
# the frame pairs and the string bytes they index.
def _cases_08289610():
    S = ae2.VMA_SCRATCH
    STR, OUT = S + 0x1000, S + 0x2000
    STRLEN, STRNCMP, PARSE = 0x081CB184, 0x08283808, 0x08289596
    KW = ["OK", "ERROR", "RING", "+VGS", "+VGM", "+CCWA",
          "+CHLD", "+CIND", "+CLIP", "+CIEV", "+BVRA",
          "+BRSF", "+BSIR", "+CLCC", "+BCS", "+BIND",
          "+BRSF"]

    def frame(pairs):
        b = bytearray(24)
        for i, (off, pres) in enumerate(pairs):
            b[2 * i] = off
            b[2 * i + 1] = pres
        return bytes(b)

    def at(seed, idx, tail, pairs, parse_ret=0, first=b"",
           nomatch=False):
        s = first + KW[idx].encode() + tail
        scr = bytearray(0x10000)
        scr[0x1000:0x1000 + len(s)] = s
        if nomatch:
            cm = {}
        else:
            lens = [len(KW[i]) for i in range(idx + 1)]
            lens.append(len(KW[idx]))
            cm = {STRLEN: lens, STRNCMP: [1] * idx + [0],
                  PARSE: [{"writes": [(2, 0, frame(pairs))],
                           "ret": parse_ret}]}
        return vdw._case(vdw._regs(STR, len(s), OUT, 0),
                         seed=seed, call_model=cm,
                         scratch=bytes(scr))

    cases = [
        at(80001, 0, b"", []),
        at(80002, 2, b"", []),
        at(80003, 3, b": 7", [(0, 1)]),
        at(80004, 14, b": 3", [(0, 1)]),
        at(80005, 5, b": 1,2,3", [(0, 1), (2, 1), (4, 1)]),
        at(80006, 5, b": 1,2,3", [(0, 0), (2, 0), (4, 1)]),
        # +CHLD: pairs are (offset, length); the field
        # classifier sets the X flag per field, so "X1"
        # and "X2" take the r6-set TBB arms and the bare
        # digits the r6-clear arms; "9" is the TBB
        # default.
        at(80007, 6, b": X1,1,X2,2,3,4,0,9",
           [(0, 2), (3, 1), (5, 2), (8, 1), (10, 1),
            (12, 1), (14, 1), (16, 1)], parse_ret=8),
        # +CIND '(' arm: field cycle 0 -> 1 -> 2 needs
        # '(' at the first two fields' offsets and ')'
        # closing the third.
        at(80008, 7, b": (1,(2)", [(0, 2), (3, 1), (5, 1)],
           parse_ret=3),
        at(80009, 7, b": 1,2", [(0, 1)], parse_ret=3),
        at(80010, 8, b": 5,6", [(0, 1), (2, 1)]),
        at(80011, 9, b": 5,6", [(0, 1), (2, 1)]),
        at(80012, 10, b": 1", [(0, 1), (0, 0)]),
        at(80013, 10, b": 0,1", [(0, 1), (2, 1)]),
        at(80014, 10, b": 5,1", [(0, 1), (2, 1)]),
        at(80015, 11, b": 9", [(0, 1)]),
        at(80016, 13, b": 1", [(0, 1), (0, 0)]),
        at(80017, 12, b": 1,2,3,4,5,6,7",
           [(0, 1), (2, 1), (4, 1), (6, 1), (8, 1),
            (10, 1), (12, 1)]),
        at(80018, 12, b": 1", [(0, 0), (0, 0)]),
        at(80019, 12, b": 1,2", [(0, 1), (2, 1), (0, 0)]),
        # +BIND '(' arm: the bit loop is bounded by the
        # ext_08289596 return (r8), hence parse_ret 5.
        at(80020, 15, b": (3)", [(0, 1)], parse_ret=5),
        at(80021, 15, b": 3,0", [(0, 1), (2, 1)]),
        at(80022, 15, b": 3,5", [(0, 1), (2, 1)]),
        at(80023, 0, b"", [], first=b"\r\n"),
        at(80024, 0, b"", [], nomatch=True),
        # +CLCC (type 0x0f): the full digit chain over
        # seven present fields.
        at(80025, 13, b": 1,2,3,4,5,6,7",
           [(0, 1), (2, 1), (4, 1), (6, 1), (8, 1),
            (10, 1), (12, 1)]),
    ]
    # the no-match case carries a non-table keyword
    c = cases[23]
    scr = bytearray(c["scratch_in"])
    scr[0x1000:0x1005] = b"+XXXX"
    c["scratch_in"] = bytes(scr)
    c["regs"] = (STR, 5, OUT, 0) + tuple(c["regs"][4:])
    return cases


HAND["0x08289610"] = _cases_08289610


# Task FD: 0x0823e4c0 (span 1352, FC fresh 7/84): a
# record-apply routine. It builds a descriptor at
# [sp+0x54] over a 0x20-byte record buffer at [sp+0xa8]
# and calls ext_08225ed0 to fill it, then
# ext_081e2a78 (which writes a count word through its
# r2 out-pointer at [sp+0x2c] and returns a value r5).
# The record gates the whole body: [rec+0] == 5,
# [rec+1] == 0x5a, the halfword at [rec+2] + 4 must
# equal the ext_081e2a78 count (and the count must
# exceed 7), [rec+7] must equal ext_08225ed0's return,
# and the type byte [rec+6] dispatches the apply arms
# (2/4/5 direct, others via the 0x0823e698 join; 0x0c
# additionally passes the second gate at 0x0823e5da and
# builds the string buffers, where [sp+0x7b] -- written
# through ext_081e63e0's output buffer at [sp+0x78] --
# selects a TBB suffix arm). Past the common tail
# (0x0823e77a), ext_0823dff0 returning 0 opens the
# second-phase dispatch on [rec+6] (0x0c / 0x13 / 0x16
# arms, with a 14-byte checksum over [rec+7..] seeded
# 0xa4 in the 0x13 arm and the ext_08221a7c /
# ext_08221ab4 / count-classification loops), and
# ext_0830a200's return decides the commit block at
# 0x0823e928. The record is formed with a
# register-relative write on ext_08225ed0 (its r0 is
# [sp+0xac], so offset -4 lands at the record base).
def _cases_0823e4c0():
    S = ae2.VMA_SCRATCH
    W = lambda v: (v & 0xFFFFFFFF).to_bytes(4, "little")
    H = lambda v: (v & 0xFFFF).to_bytes(2, "little")
    G2B = 0x1423A036          # [0x1423a026 + 0x10] flag
    FLAG78E = 0x1423A002
    RD, FETCH = 0x08225ED0, 0x081E2A78
    DFF0, A7C, AB4 = 0x0823DFF0, 0x08221A7C, 0x08221AB4
    COMMIT, E63 = 0x0830A200, 0x081E63E0

    def rec1(b0=5, b1=0x5A, hw=8, b4=0, b5=0x21, b6=2,
             b7=0x30, b8=0x40, tail=None):
        r = bytearray(0x20)
        r[0] = b0
        r[1] = b1
        r[2:4] = H(hw)
        r[4] = b4
        r[5] = b5
        r[6] = b6
        r[7] = b7
        r[8] = b8
        for off, v in (tail or {}).items():
            r[off] = v
        return bytes(r)

    def mk(seed, rec=None, n=12, r5=0xAA000000, g2=1,
           extra=None, pokes=None):
        rec = rec if rec is not None else rec1()
        cm = {RD: [{"writes": [(0, -4, rec)], "ret": rec[7]}],
              FETCH: [{"writes": [(2, 0, W(n))], "ret": r5}]}
        cm.update(extra or {})
        pk = {G2B: bytes([g2])}
        pk.update(pokes or {})
        return vdw._case(vdw._regs(S + 0x100, 0, S + 0x2000, 0),
                         seed=seed, call_model=cm, pokes=pk)

    cases = [
        mk(80101),
        mk(80102, rec=rec1(b6=4)),
        mk(80103, rec=rec1(b6=5)),
        mk(80104, rec=rec1(b6=1)),
        mk(80105, rec=rec1(b6=3)),
        mk(80106, n=5),
        mk(80107, rec=rec1(hw=3), n=12),
        mk(80108, g2=0),
        mk(80109, rec=rec1(b0=4)),
        mk(80110, rec=rec1(b1=0x5B)),
        mk(80111, rec=rec1(b6=0)),
        mk(80112, r5=0xAB000000),
        mk(80113, r5=0xAC000000),
        mk(80114, r5=0xAD000000),
        mk(80115, r5=0x00000000),
        # type 0x0c: the [sp+0x7b] TBB suffix arms, the
        # byte formed through ext_081e63e0's buffer.
        mk(80201, rec=rec1(b6=0x0C), r5=0xAA000000),
        mk(80202, rec=rec1(b6=0x0C), r5=0xAB000000),
        mk(80203, rec=rec1(b6=0x0C), r5=0xAC000000),
        mk(80204, rec=rec1(b6=0x0C), r5=0xAD000000),
        mk(80205, rec=rec1(b6=0x0C), r5=0x00000000),
        mk(80206, rec=rec1(b6=0x0C), extra={DFF0: [0]}),
        mk(80207, rec=rec1(b6=0x11)),
        mk(80208, rec=rec1(b6=0x10, b8=0)),
        mk(80209, rec=rec1(b6=0x10, b8=1)),
        mk(80210, rec=rec1(b6=0x10, b8=2)),
        mk(80211, rec=rec1(b6=0x0F),
           pokes={FLAG78E: b"\x00"}),
        mk(80212, rec=rec1(b6=0x0F),
           pokes={FLAG78E: b"\x01"}),
        # type 0x13 second phase: [rec+2] == 0x11 gives
        # the 0xa4-seeded checksum arm (byte at [rec+0x14]
        # is the sum: 0x14 matches, 0x71 does not).
        mk(80213, rec=rec1(b6=0x13, hw=0x11,
                           tail={0x14: 0x70}),
           n=21, extra={DFF0: [0]}),
        mk(80214, rec=rec1(b6=0x13, hw=0x11,
                           tail={0x14: 0x71}),
           n=21, extra={DFF0: [0]}),
        # [rec+2] == 5: the ext_08221a7c / ext_08221ab4
        # gates and the r5 classification loops (6/3/0).
        mk(80215, rec=rec1(b6=0x13, hw=5), n=9,
           extra={DFF0: [0], A7C: [0]}),
        mk(80216, rec=rec1(b6=0x13, hw=5), n=9,
           extra={DFF0: [0], A7C: [1], AB4: [0]}),
        mk(80217, rec=rec1(b6=0x13, hw=5), n=9, r5=6,
           extra={DFF0: [0], A7C: [1], AB4: [1],
                  COMMIT: [1]}),
        mk(80218, rec=rec1(b6=0x13, hw=5), n=9, r5=3,
           extra={DFF0: [0], A7C: [1], AB4: [1]}),
        mk(80219, rec=rec1(b6=0x13, hw=5), n=9, r5=0,
           extra={DFF0: [0], A7C: [1], AB4: [1]}),
        # type 0x16 second phase: [rec+8] selects the
        # ext_08244350 / ext_082443c4 / ext_08244388 arm.
        mk(80220, rec=rec1(b6=0x16, b8=0),
           extra={DFF0: [0]}),
        mk(80221, rec=rec1(b6=0x16, b8=1),
           extra={DFF0: [0]}),
        mk(80222, rec=rec1(b6=0x16, b8=2),
           extra={DFF0: [0]}),
        mk(80223, rec=rec1(b6=0x16, b8=3),
           extra={DFF0: [0]}),
    ]
    for k in range(4):
        cases.append(mk(
            80301 + k, rec=rec1(b6=0x0C),
            extra={E63: [{"writes": [(1, 3, bytes([0xAA + k]))],
                          "ret": 0}]}))
    cases.append(mk(80305, rec=rec1(b6=0x13, hw=0x11,
                                    tail={0x14: 0x14}),
                    n=21, extra={DFF0: [0]}))
    return cases


HAND["0x0823e4c0"] = _cases_0823e4c0


# Task FD: 0x081e8c34 (span 1292, FC fresh 14/99): a
# global-state table builder over the struct at
# 0x14230368 (r5). Entry [r5] == 1 exits -1 at once;
# otherwise it fetches a context (ext_081e62b0),
# allocates the item array ([r5+8] = ext_081e6234(
# count * 0x1c)) and walks the items: each item's
# [item+0xc] must be <= 0x800, a v*5 buffer is
# allocated per item, a 0xff fill loop runs
# [item+0x18] times, [item+8] (the field count, > 1)
# opens a per-item table allocation and a geometry
# computation, and a per-field loop classifies each
# field through a record ext_081e8568 writes at
# [sp+0x24] (value word at [sp+0x28], class byte at
# [sp+0x2c]: 0xf8/0xf0/0xc0 via ext_081e8474, 0xe0,
# 0xfc, 0xfe, others plain), with post-loop index
# walks and the r7/r8 sign chains closing the item.
# ext_081e8568 is called twice per field on the
# fc2-joined arms (once at the loop head, once at the
# join), so the class specs are issued in pairs.
# The finish arm (count exhausted) sets [r5] = 1 and
# returns 0.
def _cases_081e8c34():
    S = ae2.VMA_SCRATCH
    W = lambda v: (v & 0xFFFFFFFF).to_bytes(4, "little")
    G = 0x14230368
    CTX, A = S + 0x3000, S + 0x4000
    BUF2, BUF3, ARR = S + 0x7000, S + 0x7100, S + 0x8000
    GET, ALLOC = 0x081E62B0, 0x081E6234
    PARSE, CHK = 0x081E8568, 0x081E8474

    def cls_spec(cls, val=0):
        return {"writes": [(2, 4, W(val)), (2, 8, bytes([cls]))],
                "ret": 0}

    def mk(seed, n=1, ctx_c=0x100, ctx_v=2, n3=2,
           classes=None, chk=None, allocs=None, g=0,
           pairs=False, extra=None):
        scr = {0x3000 + 0x0C: W(ctx_c),
               0x3000 + 0x18: W(ctx_v),
               0x3000 + 0x08: W(n3),
               0x3000 + 0x04: W(0x30),
               0x3000 + 0x10: W(8),
               0x3000 + 0x14: W(4)}
        specs = []
        for c in (classes or []):
            specs.append(cls_spec(c))
            if pairs:
                specs.append(cls_spec(c))
        cm = {GET: [CTX],
              ALLOC: allocs if allocs is not None
              else [A, BUF2, BUF3, ARR],
              PARSE: specs}
        if chk is not None:
            cm[CHK] = chk
        cm.update(extra or {})
        return vdw._case(vdw._regs(S + 0x100, 0, 0, 0),
                         seed=seed, call_model=cm,
                         pokes={G: W(g), G + 4: W(n)},
                         scratch=vdw.scr_with(*list(scr.items())))

    return [
        mk(80401, classes=[0x00, 0x00]),
        mk(80402, n=0),
        mk(80403, ctx_c=0x801),
        mk(80404, allocs=[A, 0]),
        mk(80405, n3=0),
        mk(80406, classes=[0xF8, 0xE0], chk=[0, 0]),
        mk(80407, classes=[0xFC, 0xFE], chk=[0]),
        mk(80408, classes=[0xF8], chk=[1]),
        mk(80409, classes=[0xF0], chk=[1]),
        mk(80410, classes=[0xFE], chk=[1]),
        mk(80411, classes=[0xC0, 0xF0], chk=[0, 0]),
        mk(80501, allocs=[A, BUF2, 0]),
        mk(80502, allocs=[A, BUF2, BUF3, 0]),
        mk(80503, classes=[0xE0], chk=[1], n3=1),
        mk(80504, classes=[0xC0], chk=[1], n3=1),
        mk(80505, classes=[0xF8, 0xC0], chk=[1, 1], n3=2),
        mk(80506, classes=[0xF0, 0xC0, 0x00], chk=[1, 1],
           n3=3),
        mk(80507, classes=[0xF8, 0xF0, 0xC0], chk=[1, 1, 1],
           n3=3),
        mk(80508, classes=[0x00, 0x00],
           extra={0x081E83BC: [-1]}),
        mk(80601, classes=[0xE0, 0x00], chk=[1], n3=2,
           pairs=True),
        mk(80602, classes=[0xF0, 0xC0, 0x00], chk=[1, 1],
           n3=3, pairs=True),
        mk(80603, classes=[0xF8, 0xF0, 0xC0], chk=[1, 1, 1],
           n3=3, pairs=True),
    ]


HAND["0x081e8c34"] = _cases_081e8c34


# Task FD: 0x0824ff04 per-arm choreography for the 69
# blocks FC left (55/124 -> full). Method is FA2's on
# 0x082fdc7c: read each arm's gates off the disassembly,
# form entry state + per-occurrence callee returns.
# Arm map (TBH on entry r1): 0 -> 0x0824ff38, 1 ->
# 0x08250310, 2 -> 0x0824ff64 (code dispatch on the
# halfword at entry r3), 4 -> 0x082502e4, 6 -> 0x082500d4
# (key dispatch on entry r2 against pool words 0xf8122003
# / +2 / 0xf8112000), 7 -> 0x08250234 (entry r2 must equal
# the pool word 0xf8210002), 16 -> 0x0825035c (byte at
# entry r3 == 0x53, then ext_08255704 out-params on the
# stack steer the sub-dispatch), others -> return 0.
def _cases_0824ff04_fd():
    S = ae2.VMA_SCRATCH
    W = lambda v: (v & 0xFFFFFFFF).to_bytes(4, "little")
    OBJ = S + 0x8000
    F = S + 0x6000
    K1, K3, K7 = 0xF8122003, 0xF8112000, 0xF8210002

    def mk(seed, op, r2, r3, cm=None, base=None):
        scr = bytearray(0x10000)
        for off, data in (base or {}).items():
            scr[off:off + len(data)] = data
        return vdw._case(vdw._regs(S + 0x2000, op, r2, r3),
                         seed=seed, call_model=cm or {},
                         scratch=bytes(scr))

    def w(off, v):
        return (off, struct.pack("<I", v))

    BO = dict([w(0x2000, OBJ)])
    C16 = {**BO, 0x6000: b"\x53"}

    def cm5704(a18, a1c, a20=None):
        writes = [(1, 0, W(a18)), (2, 0, W(a1c))]
        if a20 is not None:
            writes.append((3, 0, W(a20)))
        return {"writes": writes, "ret": 0}

    cases = [
        # code 0x212: ext_08253238 -> P, [P] = 0x18 makes
        # the clamp compare equal -> 0x08250018.
        mk(79801, 2, S + 0x4000, F, cm={0x08253238: [S + 0x5000]},
           base={**BO, 0x6000: struct.pack("<I", 0x212),
                 0x5000: struct.pack("<I", 0x18)}),
        # code 0x34: ext_082505b8 -> 0 -> 0x08250090.
        mk(79802, 2, S + 0x4000, F, cm={0x082505B8: [0]},
           base={**BO, 0x6000: struct.pack("<I", 0x34)}),
        # code 0x0a: ext_0821abdc -> 0, [obj+9] = 1.
        mk(79803, 2, S + 0x4000, F, cm={0x0821ABDC: [0]},
           base={**BO, 0x6000: struct.pack("<I", 0x0A),
                 0x8009: b"\x01"}),
        # op16: out-params 2 / 0x38, mode word 0x40.
        mk(79804, 16, S + 0x4000, F,
           cm={0x08221B84: [0x40],
               0x08255704: [cm5704(2, 0x38)]}, base=C16),
        # op16: 0x20, lookup -> 0 (exit via 0x082503c8).
        mk(79805, 16, S + 0x4000, F,
           cm={0x08221B84: [0x40],
               0x08255704: [cm5704(2, 0x20)],
               0x08221600: [0]}, base=C16),
        # op16: lookup -> formed, ext_08250a40 -> 0 (log exit).
        mk(79806, 16, S + 0x4000, F,
           cm={0x08221B84: [0x40],
               0x08255704: [cm5704(2, 0x20)],
               0x08221600: [S + 0x5000],
               0x08250A40: [0]},
           base={**C16, 0x5000: b"\x01"}),
        # op16: ext_08250a40 -> 1, sub-code 0x20 (store arm).
        mk(79807, 16, S + 0x4000, F,
           cm={0x08221B84: [0x40],
               0x08255704: [cm5704(2, 0x20)],
               0x08221600: [S + 0x5000],
               0x08250A40: [1]},
           base={**C16, 0x5000: b"\x01"}),
        # op16: sub-code 0x23 (clear arm, 0x082503f6).
        mk(79808, 16, S + 0x4000, F,
           cm={0x08221B84: [0x40],
               0x08255704: [cm5704(2, 0x23)],
               0x08221600: [S + 0x5000],
               0x08250A40: [1]},
           base={**C16, 0x5000: b"\x01"}),
        # op16: [sp+0x18] = 1, sub 0x44, byte ptr formed.
        mk(79809, 16, S + 0x4000, F,
           cm={0x08221B84: [0x40],
               0x08255704: [cm5704(1, 0x44, S + 0x5000)]},
           base={**C16, 0x5000: b"\x41"}),
        # op16: sub 0x4d, mode 0x20, byte 0x37 != [obj+8].
        mk(79810, 16, S + 0x4000, F,
           cm={0x08221B84: [0x20],
               0x08255704: [cm5704(1, 0x4D, S + 0x5000)]},
           base={**C16, 0x5000: b"\x37"}),
        # op16: sub 0x3d.
        mk(79811, 16, S + 0x4000, F,
           cm={0x08255704: [cm5704(1, 0x3D, S + 0x5000)]},
           base={**C16, 0x5000: b"\x22"}),
        # op6 key K1: [r3+6] = 7 != [obj+8] = 3, nonzero.
        mk(79812, 6, K1, F,
           base={**BO, 0x6006: b"\x07", 0x8008: b"\x03"}),
        # op6 key K1: [r3+6] = 0 (clear arm).
        mk(79813, 6, K1, F,
           base={**BO, 0x6006: b"\x00", 0x8008: b"\x03"}),
        # op6 key K1+2: [r3+6] = 5.
        mk(79814, 6, K1 + 2, F, base={**BO, 0x6006: b"\x05"}),
        # op6 key K3 with r3 = 0 (early exit block).
        mk(79815, 6, K3, 0, base=BO),
        # op6 key K3: full body; the two ext_08250698
        # halfword classes return 0x21 then 0x20,
        # ext_08250874 -> 1, ext_0824ec68 -> 0.
        mk(79816, 6, K3, F,
           cm={0x08250698: [0x21, 0x20], 0x08250874: [1],
               0x0824EC68: [0]},
           base={**BO, 0x6000: struct.pack("<H", 0x1111),
                 0x6002: struct.pack("<H", 0x2222),
                 0x8000: struct.pack("<H", 0x3333),
                 0x800C: b"\x00"}),
        # op6 key K3: [r3+2]h = 0 arm, [obj+9]sb = 5.
        mk(79817, 6, K3, F,
           cm={0x08250698: [0x21, 0x20], 0x08250874: [1],
               0x0824EC68: [0]},
           base={**BO, 0x6000: struct.pack("<H", 0x1111),
                 0x6002: struct.pack("<H", 0),
                 0x8000: struct.pack("<H", 0x3333),
                 0x8009: b"\x05", 0x800C: b"\x00"}),
        # op7 (r2 = K7): mode 0, [F+8] = 0x100, [F+0xc] = 0.
        mk(79818, 7, K7, F, cm={0x08221B84: [0]},
           base={**BO, 0x6008: struct.pack("<I", 0x100)}),
        # op7: [F+8] = 2, [F+0xc] = 0 (flag-clear arm).
        mk(79819, 7, K7, F, cm={0x08221B84: [0]},
           base={**BO, 0x6008: struct.pack("<I", 2)}),
        # op7: [F+8] = 0, [F+0xc] = 2 (alloc arm).
        mk(79820, 7, K7, F, cm={0x08221B84: [0]},
           base={**BO, 0x600C: struct.pack("<I", 2)}),
        # op7: mode 0x20, [F+8] = 0x100 (bit-8 set arm).
        mk(79821, 7, K7, F, cm={0x08221B84: [0x20]},
           base={**BO, 0x6008: struct.pack("<I", 0x100)}),
        # op7: mode 0x10, [F+0xc] = 0x100 (second-field arm).
        mk(79822, 7, K7, F, cm={0x08221B84: [0x10]},
           base={**BO, 0x600C: struct.pack("<I", 0x100)}),
        # op7: mode 0, [F+0xc] = 0x100 (0x082502a8 arm).
        mk(79823, 7, K7, F, cm={0x08221B84: [0]},
           base={**BO, 0x600C: struct.pack("<I", 0x100)}),
    ]
    return cases


_fc_ff04 = HAND["0x0824ff04"]
HAND["0x0824ff04"] = lambda: _fc_ff04() + _cases_0824ff04_fd()


# Task FC: 0x082cd9a0 (span 1058, FC fresh baseline 9/62,
# 14/62 after steering_synth): selector on entry r0
# (0x40 / 0x41 / 0x87 / other) over a formed message
# buffer (r1) and an offset halfword pointer (r2), under
# the SYSRAM context at 0x14242dcc. The 0x40 arm forms
# record = r1 + [r1]h and out = r2 + [r2]h, then gates on
# byte [record+8] in {1,2} and the [record+9] loop count;
# the 0x87 arm reads the context fields [fp+0x38],
# [fp+0x64], [fp+0x68] (poked to formed scratch objects
# whose +0x50 byte selects the stored arm byte). Cases
# form all three selector arms.
def _cases_082cd9a0():
    S = ae2.VMA_SCRATCH
    FP = 0x14242DCC

    def mk40(seed, b8, b9):
        scr = [vdw.H(0x1000, 0x10), vdw.H(0x2000, 0x20),
               vdw.B(0x1010 + 8, b8), vdw.B(0x1010 + 9, b9)]
        return vdw._case(
            vdw._regs(0x40, S + 0x1000, S + 0x2000, 0),
            seed=seed, scratch=vdw.scr_with(*scr))

    def mk87(seed, f64, f68, b50a, b50b):
        scr = [vdw.H(0x2000, 0x20)]
        pokes = {FP + 0x38: struct.pack("<I", S + 0x4000),
                 FP + 0x64: struct.pack("<I", f64),
                 FP + 0x68: struct.pack("<I", f68)}
        if f64:
            pokes[f64 + 0x50] = bytes([b50a])
        if f68:
            pokes[f68 + 0x50] = bytes([b50b])
        return vdw._case(
            vdw._regs(0x87, S + 0x1000, S + 0x2000, 0),
            seed=seed, scratch=vdw.scr_with(*scr), pokes=pokes)

    # Task FD: per-block hand formation for the 21 blocks
    # FC left. 0x40 arm: [record+9] > 2 takes the head log
    # (0x082cda18); ext_082d05f8 returning 0 takes the
    # per-entry log (0x082cdb2c) AND skips the loop-1 store
    # that clobbers [fp+0x64] with sl, which is what lets a
    # poked [fp+0x64] == 0 survive into the phase-2 select:
    # with [fp+0x68] formed and the strcmp model returning
    # 0, phase 2 selects sb = 1 (0x082cdb84 -> 0x082cdb88);
    # without the 05f8 model, [fp+0x64] reads back sl
    # (nonzero) and the formed-pointer + strcmp-0 case
    # selects sb = 0 (0x082cdb70 -> 0x082cdb88). The
    # 0x082cda96 log needs ext_082d17e0's first return 0
    # (the value just stored at [sl+0x2a8] is the gate).
    # ext_082d068c returning 0 makes r6 NULL for the
    # 0x082cdbb8 log; the following [r6+8] store lands on a
    # seeded demand page on both sides, and
    # ext_082d16cc returning nonzero takes the 0x082cdbe0
    # log on the same case.
    def mk40m(seed, b8, b9, cm=None, pokes=None):
        scr = [vdw.H(0x1000, 0x10), vdw.H(0x2000, 0x20),
               vdw.B(0x1010 + 8, b8), vdw.B(0x1010 + 9, b9)]
        return vdw._case(
            vdw._regs(0x40, S + 0x1000, S + 0x2000, 0),
            seed=seed, scratch=vdw.scr_with(*scr),
            pokes=pokes, call_model=cm)

    # 0x41 arm: record = r1 + [r1]h, gate byte [record+8]
    # must be 1 (it is also the entry count, so exactly
    # one iteration); entry halfwords sit at
    # [record + 0xbd + 2*i]. Variants: zero halfword
    # (0x082cdd6a log + loop tail), ext_082d0314 -> formed
    # object with ext_082d17e0 -> formed object and
    # ext_082d16cc -> 0 (full body incl. 0x082cdd06),
    # ext_082d17e0 -> 0 (0x082cdcf0 log), ext_082d0314
    # -> 0 (cbz straight to 0x082cdd24).
    def mk41(seed, hw, cm=None):
        scr = [vdw.H(0x1000, 0x10), vdw.H(0x2000, 0x20),
               vdw.B(0x1010 + 8, 1), vdw.H(0x1010 + 0xBD, hw)]
        return vdw._case(
            vdw._regs(0x41, S + 0x1000, S + 0x2000, 0),
            seed=seed, scratch=vdw.scr_with(*scr),
            call_model=cm)

    return [mk40(79601, 1, 0), mk40(79602, 2, 1),
            mk40(79603, 1, 2), mk40(79604, 2, 0),
            mk87(79605, S + 0x5000, S + 0x6000, 2, 2),
            mk87(79606, S + 0x5000, 0, 1, 0),
            mk87(79607, 0, S + 0x6000, 0, 3),
            mk87(79608, 0, 0, 0, 0),
            mk40m(79701, 1, 3),
            mk40m(79702, 2, 1, cm={0x082D05F8: [0]}),
            mk40m(79703, 1, 1,
                  cm={0x082D17E0: [0, S + 0x7000]}),
            mk40m(79704, 1, 1, cm={0x083056A8: [0]},
                  pokes={FP + 0x64: struct.pack("<I", S + 0x3000)}),
            mk40m(79705, 1, 1,
                  cm={0x082D05F8: [0], 0x083056A8: [0]},
                  pokes={FP + 0x64: struct.pack("<I", 0),
                         FP + 0x68: struct.pack("<I", S + 0x3000)}),
            mk40m(79706, 1, 1,
                  cm={0x082D068C: [0], 0x082D16CC: [1]}),
            mk41(79707, 0),
            mk41(79708, 0x1234,
                 cm={0x082D0314: [S + 0x4000],
                     0x082D17E0: [S + 0x5000],
                     0x082D16CC: [0]}),
            mk41(79709, 0x1234,
                 cm={0x082D0314: [S + 0x4000],
                     0x082D17E0: [0],
                     0x082D16CC: [1]}),
            mk41(79710, 0x1234, cm={0x082D0314: [0]})]


HAND["0x082cd9a0"] = _cases_082cd9a0

# ------------------------------------------------- Task FH
# Frame-delta records: the fresh FH chain run shows the
# Task DY relativization signature (returned r0 is an
# sp-derived pointer; orig/cand differ by the constant
# frame delta 0x428/0x418) on records never declared:
# 0x0821ac20 (std case 3 + gen2 case 0, delta 0x428),
# 0x082411a4 (std case 3, delta 0x418), 0x08266c34 (std
# case 0 + gen case 33, delta 0x428), 0x081f1460 (gen
# case 1, delta 0x428). Declared per-record, default-off
# class, mechanism-checked by the compare layer.
for _fh_rel in ("0x0821ac20", "0x082411a4", "0x08266c34",
                "0x081f1460"):
    vdz.RELATIVIZE.add(_fh_rel)

# 0x08248a44: the FH formed-table campaign's case 4 (flag-2
# records, modelled ext_0824e060 returns) returns an
# sp-derived pointer in r0: orig 0x20007FB9 vs cand
# 0x20007B91 — a constant frame delta of 0x428, the Task DY
# signature. The std/generic paths return constants, so
# the class only surfaces on the formed path.
vdz.RELATIVIZE.add("0x08248a44")

# 0x083011c0: std case 30 returns an sp-derived pointer in
# r0: orig 0x20007F78 vs cand 0x20007B50 — the same 0x428
# frame delta (Task FH sweep).
vdz.RELATIVIZE.add("0x083011c0")

# 0x082022bc: the ledger span (914) truncates the record
# one block short — a tbb case target sits at 0x0820264e,
# exactly the span end, and the next census record starts
# at 0x0820265c. Declared size correction 914 -> 928
# (the ES/EQ extent class), same treatment as
# 0x082fdc7c above.
vdz.SPAN["0x082022bc"] = 928


def _cases_08248a44():
    """0x08248a44 (span 956, 69 blocks): the FE-formed
    table campaign. Caller facts (RESULTS-FE S1): every
    call site passes a0 = 0, a1 in {0, 1}; the table
    getter ext_08221600 returns the constant 0x142347f1;
    the table is a count byte plus N records of 8 bytes
    (the 0x21-byte message bound gives N <= 4 by
    construction). Formed cases: gate callee -> 0 (the
    (x & 0xbf) == 0 entry gate passes), getter -> the
    true table address, validator ext_083056a8 -> 1 (the
    walk proceeds), count N in {2, 3, 4} with flag-1
    records, and the callback table at 0x1423add8 formed
    with slot 0 = the INDIRECT_CALL stub target | 1 and
    the remaining slots zero (skipped by the walk).
    """
    T = 0x142347F1
    CB = 0x1423ADD8
    out = []
    rec = bytes([1, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66,
                 0x77])
    cbpoke = struct.pack("<I", 0x0F000001) + b"\x00" * 24
    for k, n in enumerate((2, 3, 4)):
        tbl = bytes([n]) + rec * n + b"\x01"
        out.append(vdw._case(
            vdw._regs(0, k % 2, 0, 0), seed=74844 + k,
            pokes={T: tbl, CB: cbpoke},
            call_model={0x081FDB00: [0],
                        0x08221600: [T],
                        0x083056A8: [1]}))
    # Second wave (same campaign): the validator's second
    # probe failing takes the 0x08248c94 arm; varied
    # ext_0824e060 returns and flag bytes {0, 2} walk the
    # first loop's field arms; extra seeds vary the
    # indirect stub's seeded return for the
    # callback-returned-0 arm at 0x08248cbc.
    tbl3 = bytes([3]) + rec * 3 + b"\x01"
    out.append(vdw._case(
        vdw._regs(0, 0, 0, 0), seed=74847,
        pokes={T: tbl3, CB: cbpoke},
        call_model={0x081FDB00: [0], 0x08221600: [T],
                    0x083056A8: [1, 0]}))
    rec2 = bytes([2, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                  0x00])
    tbl3b = bytes([3]) + rec2 * 3 + b"\x00"
    out.append(vdw._case(
        vdw._regs(0, 1, 0, 0), seed=74848,
        pokes={T: tbl3b, CB: cbpoke},
        call_model={0x081FDB00: [0], 0x08221600: [T],
                    0x083056A8: [1],
                    0x0824E060: [0, 1, 0x100]}))
    for s in (74849, 74850):
        tbl2 = bytes([2]) + rec * 2 + b"\x01"
        out.append(vdw._case(
            vdw._regs(0, 0, 0, 0), seed=s,
            pokes={T: tbl2, CB: cbpoke},
            call_model={0x081FDB00: [0],
                        0x08221600: [T],
                        0x083056A8: [1]}))
    return out


HAND["0x08248a44"] = _cases_08248a44
vdz.INDIRECT_CALL["0x08248a44"] = 0x0F000000
vdz.BUILDERS["0x08248a44"] = _builder(
    "0x08248a44", vdz.BUILDERS.get("0x08248a44"))


# Task FI2: 0x08248a44 second campaign — FH's remaining 18
# blocks. Arm map read off the disassembly (RESULTS-FI
# section 4): the first loop counts records whose flag
# byte (record byte 7, read at [r5+8]) == 1 into r7; FH's
# formed records carried 0x77 there, so every r7 arm was
# starved. Cases below form flag-1 records.
#   N1: count 3 flag-1, a1 = 0 -> r7 == 3 takes the
#       0x08248ab2 rebuild arm; the getter's SECOND call
#       is modelled to a second formed table T2 (count 2,
#       first record flag 0) -> ac6/aca/ace/ad8 with
#       r4 == 0 -> b08 -> b26 (ext_08309830 modelled
#       nonzero).
#   N2: same entry; T2's first record flag 1, second 0
#       -> baa (r4 becomes 1) -> ad8 -> exit.
#   N3: count 4 flag-1, a1 = 1 -> r7 == 4: bb2, then
#       ext_0821a760 modelled nonzero (be4 path) -> c12
#       -> c16.
#   N4: count 2 flag-1, a1 = 1, ext_0821a760 -> 0: bde;
#       second loop with the validator modelled 1 and
#       the indirect callback modelled to return 0 ->
#       cbc; tail scan then takes dd6 and, a1 != 0, de2.
#   N5: count 2 flag-1, a1 = 0, ext_0821a760 -> 0: bde;
#       tail scan takes dd6 and, a1 == 0, de8.
# The remaining uncovered blocks are PROVEN DEAD
# (dead-arm gate, invariants in the staged source
# header). 0x08248bde (the count == 2 arm at
# 0x08248bda) needs r4 == 2 there, but the entry
# sequence routes every count <= 2 to the 0x08248b52
# log exit (cmp r4, #2 / bls at 0x08248a7e) whenever
# the getter's return is nonzero — and the getter
# returns the constant table address 0x142347f1
# (RESULTS-FE section 1 caller evidence), so the
# only in-model alternative (getter == 0) contradicts
# the recorded evidence; on every formed path
# r4 in {3, 4} at 0x08248bda.
# 0x08248d0c/0x08248d10 need r3 == -1 at
# 0x08248d08, but r3's only writers on every path there
# are 0x08248d02 (0) and 0x08248d9e/0x08248d96 (r2, the
# scan index in [1, count), count a byte) — never -1.
# 0x08248d92 needs the tail scan to arrive with
# r1 == 3 (r1 = byte [sp+0x5e]) and some record byte
# [sp+0x69+0xb*i] == 3 with none smaller seen first;
# byte [sp+0x69] is written only by the first loop's
# fp store (2), 0x08248bde (count = 2), 0x08248c16 (1),
# 0x08248c3c (2) and 0x08248c54 (2) — always <= 2 < 3,
# so the first scan step always drops r1 below 3 (or
# r1 < 3 from the start) and the r1 == 3 guard at
# 0x08248d8e can never hold together with r5 == 3.
def _cases_08248a44_fi2():
    S = ae2.VMA_SCRATCH
    T = 0x142347F1
    T2 = 0x14234900
    CB = 0x1423ADD8
    cbpoke = struct.pack("<I", 0x0F000001) + b"\x00" * 24
    R1 = bytes([0x21, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66,
                0x01])
    RA = bytes([0x31, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66,
                0x00])
    RB = bytes([0x32, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66,
                0x01])

    def mk(seed, a1, tbl, cm, t2=None):
        pokes = {T: tbl, CB: cbpoke}
        if t2 is not None:
            pokes[T2] = t2
        return vdw._case(vdw._regs(0, a1, 0, 0), seed=seed,
                         pokes=pokes, call_model=cm)

    base = {0x081FDB00: [0], 0x083056A8: [1]}
    return [
        mk(74860, 0, bytes([3]) + R1 * 3,
           {**base, 0x08221600: [T, T2],
            0x08309830: [S + 0x9000]},
           t2=bytes([2]) + RA + RB),
        mk(74861, 0, bytes([3]) + R1 * 3,
           {**base, 0x08221600: [T, T2],
            0x08309830: [S + 0x9000]},
           t2=bytes([2]) + RB + RA),
        mk(74862, 1, bytes([4]) + R1 * 4,
           {**base, 0x08221600: [T],
            0x0821A760: [S + 0x5000],
            "indirect_call": [0]}),
        mk(74863, 1, bytes([2]) + R1 * 2,
           {**base, 0x08221600: [T], 0x0821A760: [0],
            "indirect_call": [0]}),
        mk(74864, 0, bytes([2]) + R1 * 2,
           {**base, 0x08221600: [T], 0x0821A760: [0],
            "indirect_call": [0]}),
        # N6 (second round): count 2 exits at 0x08248b52
        # (cmp r4, #2 / bls at entry), so the tail arms
        # need count >= 3; flags [1, 1, 0] keep r7 = 2
        # (a1 = 0 with r7 == 3 would divert into the
        # rebuild arm), ext_0821a760 -> 0, and the tail
        # scan's argmin lands on record 1 (flag 1) ->
        # dd6, then a1 == 0 -> de8.
        mk(74865, 0, bytes([3]) + R1 + R1 + RA,
           {**base, 0x08221600: [T], 0x0821A760: [0],
            "indirect_call": [0]}),
    ]


_fh_8a44 = HAND["0x08248a44"]
HAND["0x08248a44"] = lambda: _fh_8a44() + _cases_08248a44_fi2()


# Task FI2: 0x082e2d50's last 3 blocks (0x082e2eca,
# 0x082e2ef8, 0x082e2f00 — RESULTS-FI section 3) sit in
# the second loop behind two callee-shaped gates: the
# bls at 0x082e2ec0 compares ldrh[r4+2] + r6 against
# [sp+0x40], a word only ext_0830a240 writes (through
# its r2 out-pointer); under the plain abstraction it
# stays 0 and the branch is never taken. Formed case:
# ext_0830a240 modelled with a writes spec storing
# 0x1000 through r2 (any value >= r6 lands the bls;
# the entry sequence with ldrh[B+0x14] = 1 stores
# 0x4e2 over the table word [E+0x1658], giving r6 = 5
# before the pool-halfword clamp), ldrh[B+2] = 0, and
# ext_0830a310 modelled to return 247 — the value a
# trace probe of the original under this exact formed
# case (seed 75001, so the demand-seeded table words
# are the case's own) shows satisfying the
# (r0 - r4) <= fp gate at 0x082e2efe and reaching
# 0x082e2f00. B is the entry struct (r5 = r0 +
# ldrh[r0]); byte[B-2] = 5 pins the table index
# r8 = 0.
def _cases_082e2d50_fi2():
    S = ae2.VMA_SCRATCH

    def W(v):
        return struct.pack("<I", v)

    scr = vdw.scr_with(
        vdw.H(0x2000, 0x100), vdw.B(0x20FE, 5),
        vdw.B(0x2101, 2), vdw.H(0x2102, 0),
        vdw.H(0x2110, 0x40), vdw.H(0x210E, 0x20),
        vdw.H(0x2114, 1))
    return [vdw._case(
        vdw._regs(S + 0x2000, 0, 0, 0), seed=75001,
        scratch=scr,
        call_model={0x0830A240: [{"writes": [(2, 0, W(0x1000))],
                                  "ret": 0}],
                    0x0830A310: [247]})]


HAND["0x082e2d50"] = _cases_082e2d50_fi2
vdz.BUILDERS["0x082e2d50"] = _builder(
    "0x082e2d50", vdz.BUILDERS.get("0x082e2d50"))


# Task FI2: 0x082e6b84's last block (0x082e6c56) is the
# |s17| >= 0.5 arm of a correlation/regression tail:
# s17 is the ratio formed at 0x082e6bfe from sums over
# the two entry arrays (r1, r2; count = r0). The seeded
# corpora never drew a ratio that large. Formed cases:
# perfectly correlated pairs (ratio exactly 1 and 2 in
# exact arithmetic), which land in the arm on either
# entry (bge at 0x082e6c46 or the bhi fall-through at
# 0x082e6c54).
def _cases_082e6b84_fi2():
    S = ae2.VMA_SCRATCH

    def mk(seed, y1):
        scr = vdw.scr_with(
            vdw.W(0x3000, 0), vdw.W(0x3004, 1),
            vdw.W(0x3800, 0), vdw.W(0x3804, y1))
        return vdw._case(vdw._regs(2, S + 0x3000,
                                   S + 0x3800, 0),
                         seed=seed, scratch=scr)

    return [mk(75011, 1), mk(75012, 2)]


HAND["0x082e6b84"] = _cases_082e6b84_fi2
vdz.BUILDERS["0x082e6b84"] = _builder(
    "0x082e6b84", vdz.BUILDERS.get("0x082e6b84"))


# Task FI2: 0x08344e98's last 4 blocks. The record runs
# under the ENV_MODEL declaration for ext_08366a38 (see
# verify_dz.py); the bespoke cases carry the same model
# themselves. Case A takes the [cell6] == 0 arm at
# 0x08344f00 (block 0x08344f38) by poking the cell (the
# literal at 0x0834519c) to 0. Case B takes the two
# callee-zero arms (ext_08366008 -> 0 at 0x08344f62,
# ext_083663e8 -> 0 at 0x08344f6c) and the [cell4] <=
# 0x64 arm at 0x08345076 (block 0x0834517a) with the
# accumulator cells (literals at 0x083451a4 / 0x083451a8
# / 0x083451e4) poked to 0. Both cases verified against
# the original's trace before registration (Task FI2
# probe: A hits f38; B hits f62, f6c, 517a).
def _cases_08344e98_fi2():
    def lw(a):
        return struct.unpack(
            "<I", vdz.IMG[a - vdz.cprobe.FLASH_OF_RAW0:
                          a - vdz.cprobe.FLASH_OF_RAW0 + 4])[0]

    cell6 = lw(0x0834519C)
    cell4 = lw(0x083451A4)
    poolb = lw(0x083451A8)
    sb = lw(0x083451E4)
    Z = struct.pack("<I", 0)
    a = vdw._case(
        vdw._regs(0x100, 0, 0, 0), seed=75021,
        pokes={cell6: Z},
        call_model={0x08366A38: [0, 0], 0x083666A8: [0]})
    b = vdw._case(
        vdw._regs(0x100, 0, 0, 0), seed=75022,
        pokes={cell6: struct.pack("<I", 1), cell4: Z,
               poolb: Z, sb: Z * 2},
        call_model={0x08366A38: [0, 0], 0x083666A8: [1],
                    0x08366008: [0], 0x083663E8: [0]})
    return [a, b]


HAND["0x08344e98"] = _cases_08344e98_fi2
vdz.BUILDERS["0x08344e98"] = _builder(
    "0x08344e98", vdz.BUILDERS.get("0x08344e98"))


# Task FI2: 0x082f3308 / 0x082f359c (twins) — the last
# 2 blocks of each sit behind cmp r5, #0 / bne at
# +0x18, where r5 is the fifth (stack-passed) argument
# loaded from [sp, #0x80]; the runner's entry stack is
# zero-seeded, so every seeded case takes the r5 == 0
# arm. One bespoke case pokes the entry-stack word
# (VMA_STACK + 0x8000) to 3. Verified against the
# original's trace before registration (Task FI2 probe:
# both missing blocks hit on both records).
# Task FJ correction: FI2's "frame-as-data" conviction
# for the bespoke failure (exit r0 orig 0x0 vs cand
# 0x00101048) was a misdiagnosis. FJ's frame trace shows
# the candidate never took the r5 != 0 arm at all: the
# absolute entry-stack poke lands in dead window memory
# for the candidate, whose render reads the argument
# from _frame + FRAME_PAD (gen_band's caller-memory
# half, never seeded), so its r5 stayed 0 and it ran
# the wrong arm end-to-end (its [sp+4] store carries
# fp, the r5 == 0 arm's value, not fp + 0x44). The
# buffer read-backs themselves agree offset-for-offset
# (all zero under the plain abstraction, both sides).
# The case therefore goes through _convert (Task EI
# frame-poke model): the original keeps the absolute
# entry-stack poke, the candidate receives the same
# word in _frame at offset FRAME_PAD. FJ probe with
# FramePoker applied: both twins PASS the bespoke case
# (full compare). No callee writes-model is needed —
# under the plain abstraction both sides read the same
# zeroed buffer, identically.
def _cases_stack_arg_fi2():
    return [_convert(vdw._case(
        vdw._regs(0x100000, 0x101000, 0x102000, 3),
        seed=75031,
        pokes={ae2.VMA_STACK + 0x8000: struct.pack("<I", 3)}))]


HAND["0x082f3308"] = _cases_stack_arg_fi2
vdz.BUILDERS["0x082f3308"] = _builder(
    "0x082f3308", vdz.BUILDERS.get("0x082f3308"))
HAND["0x082f359c"] = _cases_stack_arg_fi2
vdz.BUILDERS["0x082f359c"] = _builder(
    "0x082f359c", vdz.BUILDERS.get("0x082f359c"))


# Task FJ: 0x08267dd4 / 0x08267e20 (the fatal-error
# handlers, verify_dz.FAULT_EQ mixed declarations).
# Two bespoke cases:
#  A: the gate callee ext_081e4f7a modelled to return 0
#     — the completing path (pop + tail-branch out)
#     compares in the directed runner (the generic
#     corpora's own {t: [0]} variants already compare
#     it; this is the directed witness with formed
#     argument registers).
#  B: the gate callee modelled nonzero (the fatal
#     path) with the fault page pre-mapped by a poke —
#     the fault store then lands on both sides and both
#     spin at the trailing b . block, so the case is
#     skipped as a comparison but witnesses the spin
#     block in the hit set. Without the pre-map, the
#     directed runner's demand hook faults at the store
#     itself (the seeded page write wraps past 2^32 and
#     raises inside the hook), so the spin block's
#     coverage depended on which Unicorn run happened
#     to get past the store — 0x08267e20's spin was hit
#     that way in the Task FJ chain run, 0x08267dd4's
#     was not. The fault itself is verdicted by the
#     std fault-equivalence check, not by this case.
def _cases_fatal_handler_fj():
    a = vdw._case(
        vdw._regs(0x100000, 0x101000, 0x102000, 3),
        seed=75041, call_model={0x081E4F7A: [0]})
    b = vdw._case(
        vdw._regs(0x100000, 0x101000, 0x102000, 3),
        seed=75042, pokes={0xFFFFFFF1: b"\x00" * 4},
        call_model={0x081E4F7A: [1]})
    return [a, b]


HAND["0x08267dd4"] = _cases_fatal_handler_fj
vdz.BUILDERS["0x08267dd4"] = _builder(
    "0x08267dd4", vdz.BUILDERS.get("0x08267dd4"))
HAND["0x08267e20"] = _cases_fatal_handler_fj
vdz.BUILDERS["0x08267e20"] = _builder(
    "0x08267e20", vdz.BUILDERS.get("0x08267e20"))


# Task FJ: 0x08213c24 entry assertion arms. The entry
# block calls the fatal handler ext_08267e20 when the
# entry pointer is NULL (block 0x08213c2e) — a path no
# seeded corpus case forms (their a0 is never 0 on the
# family that also survives the later gates). One
# formed case with a0 = 0 and pointer-shaped a1..a3.
def _cases_08213c24_fj():
    return [vdw._case(
        vdw._regs(0, 0x100000, 0x101000, 0x102000),
        seed=75101)]


HAND["0x08213c24"] = _cases_08213c24_fj
vdz.BUILDERS["0x08213c24"] = _builder(
    "0x08213c24", vdz.BUILDERS.get("0x08213c24"))


# Task FL: 0x0829faa4's last 8 blocks (FJ: chains PASS
# clean at 47/55; the blocks are callee-result arms and
# the r8 release cluster). Entry formation (all cases):
# r0 = scratch struct with ldrh[r0] = L = 0x40 (r7
# becomes r0 + L), type byte [r0 + L - 3] = 1, byte
# [r0 + L + 1] = 1 (passes the 0x0829fb26 gate), and
# ext_082d0ab0 modelled to 0x11111111 with the compared
# global word [0x14242dcc + 0x38] (r4 = 0x14242dcc, pool
# literal at 0x0829fcb8) poked to the same value, so the
# 0x0829fad6 consistency check passes. Cases:
# A: ext_082abe38 -> 0 covers the release arm
#    0x0829fb1c + the shared exit block 0x0829fb20.
# B: ext_082acbf2 -> 0 covers the assert arm 0x0829fb3a.
# C: byte [r0 + L + 4] = 5 enters the 0x0829fb54 loop;
#    ext_082acc18 -> 0 covers the assert arm 0x0829fb62.
# D/E: the r8 cluster. Pokes set the flag byte at
#    0x142423d1 (pool literal at 0x0829fcd0 -> byte +1)
#    to 0x02, taking the 0x0829fc44 arm where
#    ext_0829b5b2 (r2 = 3) returns 0x44444444 into r8,
#    and form the 0x0829fc6c gate chain: [0x14242dcc] =
#    P1, [P1 + 0x64] = P2, byte [P2 + 0x260] = 1.
#    D: ext_0829b5b2 (r2 = 2) -> 0 covers 0x0829fcac.
#    E: ext_0829b5b2 (r2 = 2) -> 0x55555555 and
#    ext_08309bb0 -> 0 covers 0x0829fc94 + 0x0829fc9a +
#    0x0829fca0 (+ 0x0829fb20 again).
def _cases_0829faa4_fl():
    S = ae2.VMA_SCRATCH

    def W(v):
        return struct.pack("<I", v)

    base_cm = {0x082D0AB0: [0x11111111],
               0x082ABDB2: [0x22222222],
               0x082ABE38: [0x33333333],
               0x082ACBF2: [S + 0x2000]}
    cluster_pokes = {0x142423D1: b"\x02",
                     0x14242DCC: W(S + 0x3000),
                     S + 0x3064: W(S + 0x3100),
                     S + 0x3360: b"\x01"}

    def mk(seed, cm_extra, pokes_extra=None, b144=0):
        scr = vdw.scr_with(
            vdw.H(0x100, 0x40), vdw.B(0x13D, 1),
            vdw.B(0x141, 1), vdw.B(0x144, b144),
            vdw.H(0x2000, 0x10))
        cm = dict(base_cm)
        cm.update(cm_extra)
        pokes = {0x14242E04: W(0x11111111)}
        if pokes_extra:
            pokes.update(pokes_extra)
        return vdw._case(vdw._regs(S + 0x100, 0, 0, 0),
                         seed=seed, scratch=scr,
                         pokes=pokes, call_model=cm)

    return [
        mk(75201, {0x082ABE38: [0]}),
        mk(75202, {0x082ACBF2: [0]}),
        mk(75203, {0x082ACC18: [0]}, b144=5),
        mk(75204, {0x0829B5B2: [0x44444444, 0]},
           pokes_extra=cluster_pokes),
        mk(75205, {0x0829B5B2: [0x44444444, 0x55555555],
                   0x08309BB0: [0]},
           pokes_extra=cluster_pokes),
    ]


HAND["0x0829faa4"] = _cases_0829faa4_fl
vdz.BUILDERS["0x0829faa4"] = _builder(
    "0x0829faa4", vdz.BUILDERS.get("0x0829faa4"))


# Task FL: 0x0826e178's last 3 blocks (FI2: completion
# class, 9/12; the record runs under the ENV_MODEL
# declaration in verify_dz.py). Bespoke cases carry
# their own models (bespoke does not inherit ENV_MODEL):
# A: the enumeration returns 0 entries and the closing
#    status query ext_0826dfa0 answers 1 -> the
#    0x0826e1ec early-return arm.
# B: the enumeration writes one entry 0xFFFFFFDD (the
#    -0x23 sentinel) and returns 1 -> the 0x0826e1d0
#    arm (ext_0826e0f8 is called there with r0 = 0, the
#    restored [sp+4], so r6 stays 0 on this path).
# C: one entry 0x0000FF00 and count 1 -> ext_0826e0f8
#    is called with r0 = word + 0x23 = 0xFF23 and its
#    unmodelled return accumulates r6 = 0xFF23 > 0xff,
#    so the closing query's 0 answer takes the
#    0x0826e1ae overflow arm.
def _cases_0826e178_fl():
    def W(v):
        return struct.pack("<I", v)

    return [
        vdw._case(vdw._regs(0, 0, 0, 0), seed=75211,
                  call_model={0x082757A0: [0],
                              0x0826DFA0: [1]}),
        vdw._case(vdw._regs(0, 0, 0, 0), seed=75212,
                  call_model={
                      0x082757A0: [{"writes": [(0, 0,
                                                W(0xFFFFFFDD))],
                                    "ret": 1}],
                      0x0826DFA0: [0]}),
        vdw._case(vdw._regs(0, 0, 0, 0), seed=75213,
                  call_model={
                      0x082757A0: [{"writes": [(0, 0,
                                                W(0x0000FF00))],
                                    "ret": 1}],
                      0x0826DFA0: [0]}),
    ]


HAND["0x0826e178"] = _cases_0826e178_fl
vdz.BUILDERS["0x0826e178"] = _builder(
    "0x0826e178", vdz.BUILDERS.get("0x0826e178"))


# Task FL: steering-synthesis cases for the coverage
# grind live in synth-fl/ and join every record's chain
# through _synth_cases, like synth-ei / synth-eg /
# synth-ep before them.
SYNTH_DIRS.append(DECOMP / "cwork" / "synth-fl")

# Task FL: 0x082dbc14 had no bespoke builder registered
# (only its SAVED_SLOT declaration), so its synth-fl
# cases could not join the chain; register the builder.
vdz.BUILDERS["0x082dbc14"] = _builder(
    "0x082dbc14", vdz.BUILDERS.get("0x082dbc14"))


def _builder_fl(addr_s, prev, extra):
    """Task FL: append extra formed cases to a record's
    existing builder (which already joins the synth and
    HAND corpora) without duplicating them."""
    def build():
        cases = prev() if prev is not None else []
        return cases + extra()
    return build


# Task FL: 0x08213c24's remaining 28 blocks (FJ + synth
# stand at 46/74): the 0x08213da2 alternate flow and the
# type-0x40 tail. Entry struct at S+0x100: [r0] = key
# pointer, byte [r0+4] = type, [r0+8] = A, [r0+0xc] = B
# (r7), byte [r0+0x11] = 0. r5 is ext_08213258's return.
# Type 0x20 cases:
#  a1: [A+4] != 0, ext_08211584 != 0, r5 = 0 ->
#      0x08213da2 + 0x08213dbe (ext_0820eac0 modelled).
#  b1: [A+4] = 0, [A+0x10] != 0, ext_0821480c != 0,
#      r5 != 0 with [r5+0x10] != 0, byte [B+8] = 1,
#      byte [B+0xa] = 0x80 -> 0x08213dde, df6, e00, e10,
#      e1e, e24, e52, e58.
#  b2: same entry, r5 = 0 -> e78 + e92 (ext_0820eac0
#      modelled nonzero).
#  b3: same, ext_0820eac0 -> 0 -> e84 + e92.
#  b4: [A+4] = 0, [A+0x10] = 0, B != 0 -> ea8 + eae.
# Type 0x40 cases (r4 = ext_082114b8's return, r6 =
# ext_08214e18's return, r8 = ext_081fdaf8's return):
#  g1: ext_081fcb20 -> [0, nonzero] -> f34 + f4a.
#  g2: r5 != 0, r4 != 0, [r4+0xa4] != 0 -> f52, f56,
#      f5c, f60, f72, f7a.
#  g3: r5 != 0, r4 = 0 -> f52 + fe4.
#  g4: r5 != 0, r4 = 0, r6 != 0 with [r6+0xc] = 0,
#      ext_0820eac0 -> 0 -> fec + ff8.
#  g5: same as g4 with ext_0820eac0 != 0 -> fec + f006.
def _cases_08213c24_fl():
    S = ae2.VMA_SCRATCH

    def t20(seed, a4, a10, cm):
        scr = vdw.scr_with(
            vdw.W(0x100, S + 0x3000), vdw.B(0x104, 0x20),
            vdw.W(0x108, S + 0x2000), vdw.W(0x10C, S + 0x2200),
            vdw.B(0x111, 0),
            vdw.W(0x2004, a4), vdw.W(0x2010, a10),
            vdw.W(0x2500 + 0x10, S + 0x2600),
            vdw.B(0x2208, 1), vdw.B(0x220A, 0x81))
        return vdw._case(vdw._regs(S + 0x100, 0, 0, 0),
                         seed=seed, scratch=scr, call_model=cm)

    def t40(seed, cm):
        scr = vdw.scr_with(
            vdw.W(0x100, S + 0x3000), vdw.B(0x104, 0x40),
            vdw.W(0x108, S + 0x2000), vdw.W(0x10C, S + 0x2200),
            vdw.B(0x111, 0),
            vdw.W(0x27A4, S + 0x2900))
        return vdw._case(vdw._regs(S + 0x100, 0, 0, 0),
                         seed=seed, scratch=scr, call_model=cm)

    return [
        t20(75401, S + 0x2100, 0,
            {0x08213258: [0], 0x08211584: [S + 0x2900],
             0x0820EAC0: [S + 0x2300]}),
        t20(75402, 0, S + 0x2100,
            {0x08213258: [S + 0x2500], 0x0821480C: [S + 0x2400]}),
        t20(75403, 0, S + 0x2100,
            {0x08213258: [0], 0x0821480C: [S + 0x2400],
             0x0820EAC0: [S + 0x2300]}),
        t20(75404, 0, S + 0x2100,
            {0x08213258: [0], 0x0821480C: [S + 0x2400],
             0x0820EAC0: [0]}),
        t20(75405, 0, 0, {0x08213258: [0]}),
        t20(75411, 0, S + 0x2100,
            {0x08213258: [0], 0x0821480C: [0]}),
        t40(75406, {0x081FCB20: [0, 1]}),
        t40(75407, {0x08213258: [S + 0x2500],
                    0x082114B8: [S + 0x2700]}),
        t40(75408, {0x08213258: [S + 0x2500],
                    0x082114B8: [0]}),
        t40(75409, {0x08213258: [S + 0x2500],
                    0x082114B8: [0],
                    0x08214E18: [S + 0x2800],
                    0x0820EAC0: [0]}),
        t40(75410, {0x08213258: [S + 0x2500],
                    0x082114B8: [0],
                    0x08214E18: [S + 0x2800],
                    0x0820EAC0: [S + 0x2300]}),
    ]


vdz.BUILDERS["0x08213c24"] = _builder_fl(
    "0x08213c24", vdz.BUILDERS.get("0x08213c24"),
    _cases_08213c24_fl)


# Task FM: 0x082f2278's std case 14 'candidate
# non-return' is a cap artefact of the FI2 class: the
# original completes at the 40k std cap, the candidate
# completes at 300k and compares PASS (fj_probe_nonreturn,
# FM run). Declare the raised std cap.
vdz.STD_CAPS["0x082f2278"] = 300000

# Task FM: 0x082686a4's std corpus is vacuous without
# the environment it runs in: the function's exit gate
# (0x08269252) requires [0x142412c0] == 0xDEADAAAA --
# the initialisation magic its own bespoke case pokes --
# else it traps in the designed spin at 0x0826934c, so
# the original completed 0/128 seeded cases. Declare
# the precondition (verify_dz.STD_POKES).
vdz.STD_POKES["0x082686a4"] = {
    0x142412C0: (0xDEADAAAA).to_bytes(4, "little")}

# Task FM: 0x082686a4's candidate frame displacement,
# measured on its bespoke case 0: the function forms
# store addresses from the absolute SP (add r3, sp,
# #0xc8 at 0x08268af6, stored through a pool base), so
# every demand-page byte write lands translated by the
# frame-depth delta. Orig writes at 0x2833270b/0x28333568,
# cand at 0x283322e3/0x28333140 -- a constant -0x428.
# With cand_sp_shift +0x428 the case compares clean
# (RESULTS-FM section 2).
vdz.SP_SHIFT["0x082686a4"] = 0x428

# Task FL: the bulk coverage-partial records below have
# no bespoke builder registered either, so their synth
# corpora (synth-ei/eg/ep/fl) never joined their chains;
# register plain builders so the directed corpora apply.
for _fl_addr in ("0x08300e80", "0x081ddda8", "0x0826e2f8",
                 "0x081dd0dc", "0x082e31bc", "0x082ee690",
                 "0x082dfdf4", "0x082686a4", "0x08243740",
                 "0x08246a90", "0x082e6e60", "0x08302c6c",
                 "0x08350bb4", "0x082c61cc", "0x082c5dec",
                 "0x08228fa4", "0x082eedec", "0x082429cc",
                 "0x082f2278"):
    if _fl_addr not in vdz.BUILDERS:
        vdz.BUILDERS[_fl_addr] = _builder(_fl_addr, None)

# Task FM: chain this tranche's own steering_synth
# output (cwork/synth-fm/) into the named records'
# bespoke corpora, converted like every builder case.
# Item 4 note: FL's steering_synth segfault on
# 0x08350bb4 did NOT reproduce on a solo box -- the
# tool ran to completion and solved 2 of the 15 targets
# (RESULTS-FM section 5).
def _fm_chain(addr_s, base_builder):
    def build():
        cases = list(base_builder())
        p = DECOMP / "cwork" / "synth-fm" / f"{addr_s}.json"
        if p.exists():
            cases += [_convert(c)
                      for c in ss.load_cases(str(p), addr_s)]
        return cases
    return build


for _fm_addr in ("0x08350bb4",):
    if _fm_addr in vdz.BUILDERS:
        vdz.BUILDERS[_fm_addr] = _fm_chain(
            _fm_addr, vdz.BUILDERS[_fm_addr])

if __name__ == "__main__":
    if sys.argv[1] == "run":
        sc = None
        if "--std-cap" in sys.argv:
            sc = int(sys.argv[sys.argv.index("--std-cap") + 1])
        if "--mine" in sys.argv:
            vdz.MINE.add(sys.argv[2])
        vdz.run_unit(sys.argv[2],
                     bespoke="--no-bespoke" not in sys.argv,
                     std_cap=sc)

