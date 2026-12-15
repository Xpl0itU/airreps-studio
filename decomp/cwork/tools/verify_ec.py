#!/usr/bin/env python3
"""verify_ec — Task EC: the genuine-divergence class first,
then named near-closures, then coverage-partial steering.

Items:
  1. Genuine-divergence class (0x08289b0c generic case 107;
     0x082204f0 std case 6; 0x0830603e std case 30) —
     first-divergence traces in trace_ec.py. Findings:
     0x082204f0 / 0x0830603e are Task DP cap artefacts with
     a named overhead source (see RESULTS-EC): their
     candidates complete at 40,521 / 42,961 insns against
     the 40,000 std cap and compare identical; the std cap
     for both is raised via STD_CAPS_EC below (the DP/DW
     remedy: case set and comparison unchanged, cap
     declared in the ledger text).
  2. Near-closures: 0x082f50a0 (bespoke ring-memcpy corpus
     forming the r8 == 0 / r6 == -1 remainder states),
     0x08297810 (EA builder's aliased-poke defect fixed —
     the callback variable and the ==3 gate variable are
     the SAME RAM word 0x14241A28, and EA's pokes dict let
     the gate value overwrite the callback pointer; plus
     the phase-2 length-overflow case), 0x0824c12c (TBH
     dispatch corpus, if capacity allows).
  3. Coverage-partial remainder, smallest first.

Modes: run <addr> [--no-bespoke] [--std-cap N] [--mine]
Output: adjudication-ec.json (incremental, one entry per run).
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


vea = _load("verify_ea", "verify_ea.py")
vdz = vea.vdz
vdn = vdz.vdn
vdp = vdz.vdp
vdw = vdz.vdw
ae2 = vdz.ae2

OUT = Path(os.environ["EC_OUT"]) if "EC_OUT" in os.environ \
    else DECOMP / "cwork/adjudication-ec.json"
vdz.OUT = OUT

# ------------------------------------------------------------ item 1
# Std-cap raises (Task DP class): the gen_dp candidate's
# fixed frame-zero prologue (~0x801 byte stores) plus sim
# overhead puts these candidates just over the 40,000 std
# cap on cases whose originals complete late in the cap.
# Evidence: trace_ec.py std traces + raised-cap compares
# (RESULTS-EC section 1).
STD_CAPS_EC = {"0x082204f0": 3000000, "0x0830603e": 3000000}
vdz.STD_CAPS.update(STD_CAPS_EC)

# Directed-cap raise (same class): 0x08289b0c generic case
# 107's original completes just under the 300,000 directed
# cap (its hot loop at 0x08289D30 iterates r5 up to the
# seeded halfword [obj+2] = 0x3000); the candidate's fixed
# overhead pushes it over. Value set from the measured
# completion counts (RESULTS-EC section 1).
CAPS_EC = {"0x08289b0c": 600000}
vdz.CAPS.update(CAPS_EC)


# ------------------------------------------------------------ item 2a
def cases_082f50a0():
    """0x082f50a0 (span 762): a two-segment ring-buffer
    memcpy (no callees). r0 = dst, r1 -> src cursor word,
    r2 = total bytes, r3 -> ring struct {[r3] = segment-2
    src, [r3+4] = segment-1 end}. Segment 1 length
    L = [r3+4] - [r1]; when L < r2 the first segment's
    Duff device runs: pairs ip = L>>1 after the odd byte,
    r8 = ip - 1. Block 0x082F50F0 is the r8 == 0 exit
    (L in {2, 3}); block 0x082F5398 is the remainder-
    switch exit with r6 == -1 exactly (ip in 2..8, i.e.
    L in 4..17). The std/generic corpora never form a
    small positive L (the two pointers are independent
    seeded values), so the corpus builds the ring in
    scratch with controlled L and a 2-byte second
    segment."""
    import struct as _st
    S = ae2.VMA_SCRATCH
    DST, P1, RING = S + 0x2000, S + 0x3000, S + 0x3800
    SRC1, SRC2 = S + 0x4000, S + 0x5000

    def W(off, val):
        return (off, _st.pack("<I", val))

    def mk(seed, seg1, total):
        scr = [W(P1 - S, SRC1),
               W(RING - S, SRC2),
               W(RING - S + 4, SRC1 + seg1)]
        for j in range(64):
            scr.append((SRC1 - S + j, bytes([(0x40 + j) & 0xFF])))
            scr.append((SRC2 - S + j, bytes([(0x80 + j) & 0xFF])))
        return vdw._case(vdw._regs(DST, P1, total, RING),
                         seed=seed, scratch=vdw.scr_with(*scr))

    out = []
    out.append(mk(43001, 2, 4))     # ip=1, r8=0 -> 0x082F50F0
    out.append(mk(43002, 3, 5))     # odd + ip=1 -> 0x082F50F0
    out.append(mk(43003, 4, 6))     # ip=2 -> switch -> 0x082F5398
    out.append(mk(43004, 5, 7))     # odd + ip=2 -> 0x082F5398
    out.append(mk(43005, 16, 18))   # ip=8 -> switch r7=7 -> 5398
    out.append(mk(43006, 17, 19))   # odd + ip=8 -> 0x082F5398
    out.append(mk(43007, 18, 20))   # ip=9: loop-body exit path
    out.append(mk(43008, 1, 3))     # L=1: bmi exit (ip=0)
    out.append(mk(43009, 0, 2))     # L=0: no segment-1 pairs
    out.append(mk(43010, 40, 10))   # L >= r2: segment 1 skipped
    return out


# ------------------------------------------------------------ item 2b
def cases_08297810_v2():
    """0x08297810 bespoke corpus v2: EA's nine cases with
    the aliased-poke defect repaired, plus the phase-2
    length-overflow case for block 0x082979A4.

    The defect: EA's _lit_word gives A_CB (the callback
    variable, literal at 0x082978F0) and A_G3 (the ==3
    gate variable, literal at 0x0829796A) as the SAME RAM
    word 0x14241A28 — the literal pool shares the entry.
    EA's mk() built one pokes dict with both keys, so the
    gate value (0 or 1) silently overwrote the callback
    pointer (STUB|1); the callback block 0x082978F6 was
    never armed. On the ctr==2 route the word is read
    only as the callback pointer; on the ctr==3 route it
    is read first as the gate (nonzero test) and then as
    the callback pointer, so STUB|1 serves both. The
    repair sets the aliased word to STUB|1 in the two
    cb=1 cases (41003, 41005).

    The overflow case (41010): ctr = 6 + 2 = 8 (neither
    the ==2 nor the ==3 phase-1 route), phase 2 starts
    at index 0 with buf[0] == 1 and remaining r8 = 8 > 3,
    and the length byte buf[3] = 10 gives r5 = 14 >
    ctr = 8: the r7 + r5 > ctr fall-through at
    0x082979A4."""
    import struct as _st
    cases = vea.cases_08297810()
    ALIASED = 0x14241A28
    STUB = 0x08300000
    for cs in cases:
        if cs["case"] in (41003, 41005):
            cs["pokes"][ALIASED] = _st.pack("<I", STUB | 1)
    FF = [0xFF] * 8
    # Rebuild the overflow case through EA's mk machinery
    # by hand (mk is a closure inside cases_08297810, so
    # construct the case dict directly on its layout).
    S = ae2.VMA_SCRATCH
    OBJ = S + 0x2000
    A_CTR = vea._lit_word(0x08297818)
    A_BUF = vea._lit_word(0x0829781A)
    A_FN = vea._lit_word(0x08297824)
    A_CB = vea._lit_word(0x082978F0)
    A_G3 = vea._lit_word(0x0829796A)
    assert A_CB == A_G3 == ALIASED
    DIRECT = {a: [0] for a in vea.DIRECT_08297810}
    cm = dict(DIRECT)
    cm["indirect"] = [2]
    buf = [0x01, 0x10, 0xFF, 0x0A, 0xFF, 0xFF, 0xFF, 0xFF]
    pokes = {A_CTR: _st.pack("<I", 6),
             A_BUF: _st.pack("<I", OBJ),
             A_FN: _st.pack("<I", STUB | 1),
             A_CB: _st.pack("<I", 0),
             A_G3: _st.pack("<I", 0)}
    cases.append(vdw._case(vdw._regs(0, 0, 0, 0), seed=41010,
                           call_model=cm, pokes=pokes,
                           scratch=vdw.scr_with(
                               (OBJ - S, bytes(buf)))))
    return cases


def cases_0824c12c():
    """0x0824c12c (span 1928, extent corrected in EA/EB):
    TBH dispatch on a1 (0..0x10, 17 cases; a1 > 0x10 is
    the default at 0x0824C382). The case bodies work on
    the a0/a2/a3 objects and call the record's 51 external
    callees. Corpus: the index sweep x three callee
    treatments (pure abstraction, all-zero returns,
    object returns), over patterned pointer-rich objects
    in the generic corpus's style, plus the two
    out-of-range indices. The 5th (stack) argument is the
    harness stack's zero fill on both sides, as in the
    std corpus."""
    import struct as _st
    S = ae2.VMA_SCRATCH
    O1, O2, O3 = S + 0x2000, S + 0x2800, S + 0x3000

    def objs(seed):
        scr = bytearray(0x10000)
        for oi, o in enumerate((O1, O2, O3)):
            off = o - S
            for j in range(0, 0x100, 4):
                _st.pack_into("<I", scr, off + j,
                              (O1, O2, O3)[(oi + j // 4) % 3])
            for j in range(0, 0x80, 2):
                _st.pack_into("<H", scr, off + j,
                              (seed + j // 2) & 0xFFFF)
            for j in range(0x80, 0x100):
                scr[off + j] = (seed * 3 + j) & 0xFF
        return bytes(scr)

    import gen_band as _gb
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, \
        CS_MODE_MCLASS
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    fn = _gb.Func(0x0824C12C, 1928, md)
    exts = sorted(fn.ext_calls)
    out = []
    seed = 44000
    for cm in (None, {t: [0] for t in exts},
               {t: [O2] for t in exts}):
        for idx in list(range(0x11)) + [0x11, 0xFF]:
            out.append(vdw._case(
                vdw._regs(O1, idx, O2, O3), seed=seed,
                call_model=cm, scratch=objs(seed)))
            seed += 1
    return out


BUILDERS_EC = {"0x082f50a0": cases_082f50a0,
               "0x08297810": cases_08297810_v2,
               "0x0824c12c": cases_0824c12c}
vdz.BUILDERS.update(BUILDERS_EC)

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
