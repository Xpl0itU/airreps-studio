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
FP_RECORDS = {"0x082934ac", "0x08274a30"}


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
        if addr_s in FP_RECORDS:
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
    ]


HAND["0x0826d180"] = _cases_0826d180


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
