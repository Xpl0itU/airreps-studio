#!/usr/bin/env python3
"""verify_ee — Task EE: parallel C-conversion tranche on a
disjoint slice of the coverage-partial remainder (the
records NOT in adjudication-ea.json's 33 entries and NOT
Task EC's named items). Base ladder + seed mining + hand
steering at the established depth; harness models from
DZ/EB (ITSTATE guard, window_callees, relativization,
completion models) ride along via verify_dz's runners.

Modes: run <addr> [--no-bespoke] [--std-cap N] [--mine]
Output: adjudication-ee.json (incremental, one entry
per run). The ledger is NOT touched by this task; the
parent merges verdicts mechanically.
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


vdz = _load("verify_dz", "verify_dz.py")
vdn = vdz.vdn
vdp = vdz.vdp
vdw = vdz.vdw
ae2 = vdz.ae2

OUT = Path(os.environ["EE_OUT"]) if "EE_OUT" in os.environ \
    else DECOMP / "cwork/adjudication-ee.json"
vdz.OUT = OUT

# Task EE slice (smallest-first; see RESULTS-EE for the
# slice definition). Mining is NOT blanket-enabled: a
# mined run under parallel-tranche CPU contention costs
# several minutes per record (first EE run: 0x082eca14
# killed at 9 min, still in the mining phase). It is
# enabled per record via --mine where the base ladder
# leaves a plausible mining gap.
SLICE = [
    "0x082d9840", "0x082b3600", "0x081e87d8", "0x08246728",
    "0x081d8aa8", "0x081f0f90", "0x0821a874", "0x082e87dc",
    "0x0829c930", "0x082a386c", "0x08210bcc", "0x0826bfb0",
    "0x082df6c8", "0x081ec670", "0x08202988", "0x082c1650",
    "0x083540dc", "0x082eca14", "0x081fab14", "0x0823e0a8",
    "0x082aa388", "0x081e80fc", "0x082c61cc", "0x0824e3c8",
    "0x082b7028", "0x0835c668", "0x082824b0", "0x08290670",
    "0x082f4b30", "0x082ca640",
]

def _lit_word(insn_addr):
    """The word a pc-relative ldr at insn_addr loads, read
    from the image (EA's helper, same pattern)."""
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, \
        CS_MODE_MCLASS
    import struct as _st
    img = vdz.IMG
    off = insn_addr - vdz.cprobe.FLASH_OF_RAW0
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    insn = next(md.disasm(img[off:off + 4], insn_addr))
    imm = insn.operands[1].mem.disp
    lit = ((insn_addr + 4) & ~3) + imm
    loff = lit - vdz.cprobe.FLASH_OF_RAW0
    return _st.unpack("<I", img[loff:loff + 4])[0]


def cases_082eca14():
    """0x082eca14 (span 670): DY base ladder 16/23.
    Uncovered: cb1a, cbe2, cbe8, cc08, cc2e, cc56, cc58.
    The function takes most inputs as incoming stack
    args at entry sp0 = 0x20008000 (frame sp = sp0 -
    0x328): argA [sp0+0], argB [+4], argC [+8], argD
    [+0xC], r4 [+0x10] (struct ptr), r7 [+0x14], argE
    [+0x18], argF [+0x1C], argG [+0x20] (word ptr),
    argH [+0x24] (mode word). Gates:
    - cc2e: argH != 0 at entry (sb := 0, main body).
    - cb1a: at cb10, (argH slot | sb) != 0 on the
      fallthrough path; sb is set at ca56: sb = 1 iff
      (r2-r1)*r7 < argF while *argG > 2*(r2-r1)*r7.
      The caaa itt-hi zeroing of sb is avoided with a
      huge argC.
    - cc08: cb4c with sb != 0 after the cb1a block, or
      fallthrough from the cbe8 block.
    - cbe2: at cbdc, argH slot != 0 (argH entry path,
      itt-hi avoided); then cmp r0 (0x82ec7f4 return)
      vs [sp+0x3c]: > -> cbe8; <= and != -> cc56;
      <= and == -> cc58. On the cb52 path [sp+0x3c] =
      argH|sb; the 0x82ec7f4 returns are modelled per
      call (cb46 call first, cbd8 call second)."""
    import struct as _st
    S = ae2.VMA_SCRATCH
    SP0 = 0x20008000
    OBJ, OBJ2, PG = S + 0x2000, S + 0x2800, S + 0x3000

    def W(val):
        return _st.pack("<I", val)

    def mk(seed, r1, r2, argH, r7v, argF, gword, cm7f4,
           argC=0xFFFFFFFF):
        pokes = {
            SP0 + 0x00: W(OBJ),          # argA (sl base)
            SP0 + 0x04: W(OBJ2),         # argB (lr base)
            SP0 + 0x08: W(argC),         # argC (bound)
            SP0 + 0x0C: W(OBJ),          # argD
            SP0 + 0x10: W(OBJ),          # r4 struct
            SP0 + 0x14: W(r7v),          # r7 count
            SP0 + 0x18: W(3),            # argE
            SP0 + 0x1C: W(argF),         # argF
            SP0 + 0x20: W(PG),           # argG ptr
            SP0 + 0x24: W(argH),         # argH mode
        }
        cm = {0x82EC7F4: cm7f4} if cm7f4 is not None else None
        scr = vdw.scr_with(
            vdw.W(OBJ - S + 0x14, 100), vdw.W(OBJ - S + 0x18, 50),
            vdw.W(OBJ - S + 0x1C, 30), vdw.W(OBJ - S + 8, 2),
            vdw.W(PG - S, gword))
        return vdw._case(vdw._regs(OBJ, r1, r2, 0), seed=seed,
                         call_model=cm, pokes=pokes, scratch=scr)

    out = []
    # A: argH = 1 -> cc2e; cb1a via argH|sb; cbe2 via
    # argH slot; 7f4 returns [0, 7]: [sp+0x3c] on the
    # cb1a path is the cb46 return (0) -> second return
    # 7 > 0 -> cbe8 (+ cc08 fallthrough).
    out.append(mk(51001, 0, 1, 1, 5, 100, 1000, [0, 7]))
    # B: argH = 0, sb = 1 (prod 5 < argF 100, *argG
    # 1000 > 10) -> cb1a, then sb != 0 -> cc08.
    out.append(mk(51002, 0, 1, 0, 5, 100, 1000, None))
    # C: argH = 7 -> cc2e/cb1a/cbe2; [sp+0x3c] = 0
    # (cb46 return); cbd8 return 7 > 0 -> cbe8.
    out.append(mk(51003, 0, 1, 7, 5, 100, 1000, [0, 7]))
    # D: argH = 7, cbd8 return == [sp+0x3c] path: on
    # the cb1a path [sp+0x3c] = cb46 return; model
    # [7, 7] -> r0 == [sp+0x3c] -> ble + not bne ->
    # cc58.
    out.append(mk(51004, 0, 1, 7, 5, 100, 1000, [7, 7]))
    # E: model [7, 3]: 3 < 7, != -> cc56.
    out.append(mk(51005, 0, 1, 7, 5, 100, 1000, [7, 3]))
    return out


def cases_082824b0():
    """0x082824b0 (span 696): DZ base ladder 34/41, its
    gate analysis: six uncovered blocks need the level
    byte at [r7] == 4 plus a coherent fake heap; the
    seventh (0x08282624) is proven unreachable below.
    r5 = a0 = 0 (bin), r8 = a1 = P (chunk). Literals:
    V6 (ldr at 24d0) holds the heap-control pointer B;
    T (ldr at 24d2) is the bin table, T[0] = 0 makes
    r4 = P. For a0 = 0 the ne arms read fp = word[B+4],
    LIM = word[B+0xC]; E = fp + LIM ([sp+0x20]).
    H = word[P-4] = 0x40000040 (flags 01, size 0x40):
    H>>0x1E == 1 (2568 inner), sb = P + 0x3C.
    - 2568: halfword[sb+2] == halfword[A2] (A2 from
      the ldr at 2510), both poked 0x1234; halfword
      [sb] = 0x0040 == low half of H (25cc beq).
    - 2634 path: E huge (fp = 0x30010000) -> r4 + S
      < E; H2 = word[P+0x40] = 0x40 (flags 0); merged
      0x84 >= LIM 0x10 -> 265a.
    - 2690: r8 - fp wraps huge > 8; halfword[P-8] =
      0x80 -> sb2 = -0x84, sl = P - 0x88 < fp ->
      26b8; word[P-0x88] = 0x40 (flags 0) -> 26d0;
      merged2 0x84 >= LIM -> 26f4 -> 2702.
    - 2624 PROVEN UNREACHABLE: cmp r3, r2 at 261a;
      bhs 2690 iff r3 >= r2 (unsigned), blo 2634 iff
      r3 < r2 (unsigned); the two conditions partition
      every value, so the fallthrough block at 2624
      can never execute. Compiler-dead assert remnant
      (the 0x81fc7fc log call), same class as
      0x08273894 / 0x081ca3b2."""
    import struct as _st
    S = ae2.VMA_SCRATCH
    P, B = S + 0x2000, S + 0x4000
    V6 = _lit_word(0x082824D0)
    T = _lit_word(0x082824D2)
    LV = _lit_word(0x082824DA)
    A2 = _lit_word(0x08282510)
    assert LV == 0x142416F8, hex(LV)

    def W(val):
        return _st.pack("<I", val & 0xFFFFFFFF)

    def H(val):
        return _st.pack("<H", val & 0xFFFF)

    pokes = {
        V6: W(B),                    # heap control ptr
        T: W(0),                     # T[0] = 0 -> r4 = P
        LV: bytes([4]),              # level byte == 4
        A2: H(0x1234),               # G2 halfword
        P - 4: W(0x40000040),        # H: flags 01, size 0x40
        P + 0x40: W(0x40),           # H2: next chunk
        P - 8: W(0x80),              # size-class hw source
        P - 0x88: W(0x40),           # far chunk header
        P + 0x3C: H(0x0040),         # halfword[sb]
        P + 0x3E: H(0x1234),         # halfword[sb+2]
        B + 4: W(0x30010000),        # fp
        B + 0xC: W(0x10),            # LIM
        B + 0x34: W(0),              # accounting word
    }
    return [vdw._case(vdw._regs(0, P, 0, 0), seed=52001,
                      pokes=pokes)]


def cases_082df6c8():
    """0x082df6c8 (span 664): DZ base ladder 35/44.
    Uncovered: f7a2, f7b6, f7de, f7e4, f7f6 (the
    double-mismatch cleanup chain), f870, f882 (the
    zero-count lookup chain), f8d4, f900 (the f8b0
    release chain). Two tables: table1 at SB1 - 0x450
    (3 entries, stride 0x170; byte[+9] in {1,8} and
    byte[+8] missing all of byte[r5+0xE..0x10] counts
    a mismatch; the second mismatch enters f7a2) and
    table2 at SB2 (5 entries, stride 0x1B4; per-entry
    fields at +0x578/+0x57B/+0x674). R6 is the state
    base: word[R6+0x22C] = OBJ4 (the release struct),
    byte[R6+0x297] gates f8b0.
    Case 1 (cleanup chain, [OBJ4+0x11C] != 0,
    [OBJ4+0x138] == 0): f7a2, f7b6, f7de, f7f6.
    Case 2 (same, fields swapped): f7de, f7e4, f7f6.
    Case 3 (clean tables): table2 entry 0 has
    byte[+0x57B] & 5 != 0 and word[+0x674] == 0 ->
    f870; 0x8309530 modelled [0, 0] -> f882 -> next;
    entries 1-4 gated off; loop exit -> f708 ->
    byte[R6+0x297] == 0 -> f8b0 with the f8b2 flag
    byte 0 -> f8ca; both release fields set ->
    f8d4, f900."""
    import struct as _st
    S = ae2.VMA_SCRATCH
    OBJ, OBJ4 = S + 0x2000, S + 0x4000
    R6 = _lit_word(0x082DF6CC)
    SB1 = _lit_word(0x082DF6D2)
    SB2 = _lit_word(0x082DF6F4)
    FLAG = _lit_word(0x082DF8B0)

    def W(val):
        return _st.pack("<I", val & 0xFFFFFFFF)

    def base_pokes():
        return {R6 + 0x22C: W(OBJ4), R6 + 0x297: bytes([0]),
                FLAG: bytes([0])}

    def scr(r5bytes=(0xEE, 0xEE, 0xEE), f11c=0, f138=0):
        return vdw.scr_with(
            vdw.H(OBJ - S, 0x20),
            vdw.B(OBJ - S + 0x2E, r5bytes[0]),
            vdw.B(OBJ - S + 0x2F, r5bytes[1]),
            vdw.B(OBJ - S + 0x30, r5bytes[2]),
            vdw.W(OBJ4 - S + 0x11C, f11c),
            vdw.W(OBJ4 - S + 0x138, f138))

    out = []
    for seed, f11c, f138 in ((53001, 0x500, 0),
                             (53002, 0, 0x600)):
        pokes = base_pokes()
        for k in (0, 1):
            e = SB1 - 0x450 + k * 0x170
            pokes[e + 9] = bytes([1])
            pokes[e + 8] = bytes([0x11])
        out.append(vdw._case(vdw._regs(OBJ, 0, 0, 0),
                             seed=seed, pokes=pokes,
                             scratch=scr(f11c=f11c,
                                         f138=f138)))
    pokes = base_pokes()
    for k in range(3):
        e = SB1 - 0x450 + k * 0x170
        pokes[e + 9] = bytes([0])
    pokes[SB2 + 0x57B] = bytes([1])
    pokes[SB2 + 0x674] = W(0)
    pokes[SB2 + 0x578] = bytes([0])
    for k in range(1, 5):
        pokes[SB2 + k * 0x1B4 + 0x57B] = bytes([0])
    out.append(vdw._case(
        vdw._regs(OBJ, 0, 0, 0), seed=53003, pokes=pokes,
        call_model={0x8309530: [0, 0]},
        scratch=scr(f11c=0x500, f138=0x600)))
    return out


def cases_08202988():
    """0x08202988 (span 666): DZ base ladder 31/44.
    Uncovered: 29dc, 2a10, 2a28, 2a3c, 2a42, 2a48,
    2a60, 2aaa, 2ab2, 2ad8, 2ae2, 2b80, 2b94. All
    gates are callee returns (modelled per call, in
    order) plus the flag byte at R4 (literal at
    29ca) and the pointer variable at 29e4:
    - 29dc: a2 == 1, 0x81fed7c -> OBJ with
      byte[OBJ+0x14] != 0, 0x82753e4 -> 0.
    - 2a10: 0x82754a0 -> 0.
    - 2a28/2a3c/2a60: second 0x81ff2dc -> 3,
      0x8248e14 -> 0, 0x81feca4 -> OBJ3 with
      word[OBJ3+0x20] bit 8 clear (bpl -> 2a60);
      bit 8 set -> 2a48 (+2a42 on both).
    - 2ad8/2ae2: 0x8248e14 -> 1, then the 2ad8
      0x81fed7c call -> 0 (beq -> 2ae2).
    - 2aaa/2ab2: second 0x81ff2dc != 3 -> 2ae4
      path, 0x81ff740 -> 0 -> 2aa6 with the flag
      byte still 0 (no orr block taken: byte
      [OBJ+0x14] == 0 skips 29dc, var == 0 skips
      the orr-1 block, 2754a0 != 0 skips 2a10),
      0x81fa5c8 -> 1.
    - 2b80/2b94: a2 == 2, a3 == 0, fed7c -> OBJ,
      0x8221b84 -> 0x40."""
    import struct as _st
    S = ae2.VMA_SCRATCH
    OBJ, OBJ2, OBJ3 = S + 0x2000, S + 0x2800, S + 0x3000
    FLAG = _lit_word(0x082029CA)
    VAR = _lit_word(0x082029E4)

    def W(val):
        return _st.pack("<I", val & 0xFFFFFFFF)

    def mk(seed, a2, a3, cm, b14=0, var=0, w20=0):
        pokes = {FLAG: bytes([0]), VAR: W(var)}
        scr = vdw.scr_with(
            vdw.B(OBJ - S + 0x14, b14), vdw.W(OBJ - S + 8, OBJ2),
            vdw.W(OBJ3 - S + 0x20, w20),
            vdw.W(OBJ3 - S + 0x18, 0), vdw.W(OBJ3 - S + 0x2C, 0))
        return vdw._case(vdw._regs(OBJ, OBJ2, a2, a3),
                         seed=seed, call_model=cm, pokes=pokes,
                         scratch=scr)

    out = []
    out.append(mk(54001, 1, 0,
                  {0x81FF2DC: [1, 2], 0x81FED7C: [OBJ],
                   0x82753E4: [0], 0x82754A0: [0],
                   0x81FF740: [1]}, b14=1))
    out.append(mk(54002, 1, 0,
                  {0x81FF2DC: [1, 3], 0x81FED7C: [OBJ],
                   0x82754A0: [1], 0x8248E14: [0],
                   0x81FECA4: [OBJ3]}, b14=0, w20=0))
    out.append(mk(54003, 1, 0,
                  {0x81FF2DC: [1, 3], 0x81FED7C: [OBJ, OBJ],
                   0x82754A0: [1], 0x8248E14: [0],
                   0x81FECA4: [OBJ3]}, b14=0, w20=0x100))
    out.append(mk(54004, 1, 0,
                  {0x81FF2DC: [1, 3], 0x81FED7C: [OBJ, 0],
                   0x82754A0: [1], 0x8248E14: [1]}, b14=0))
    out.append(mk(54005, 1, 0,
                  {0x81FF2DC: [1, 2], 0x81FED7C: [OBJ],
                   0x82754A0: [1], 0x81FF740: [0],
                   0x81FA5C8: [1]}, b14=0))
    out.append(mk(54006, 2, 0,
                  {0x81FF2DC: [1], 0x81FED7C: [OBJ],
                   0x8221B9C: [0], 0x81FF084: [0],
                   0x8221B84: [0x40]}, b14=0))
    return out


def cases_082b7028():
    """0x082b7028 (span 692): DZ base ladder 40/54.
    TBH state machine (state = byte[a0]) in the
    0x082b506c family: G = word[GVAR], entry gate
    0x82d2d38(byte[G+4], obj) != 0 (modelled [1, 0]
    so the loop-back exits). Uncovered arms:
    - case 0 (70be, 70c6, 715c): 82d287c -> R1,
      82b5ae0 -> 0xFF, 82afe48 -> 1, 82b5b2c ->
      OBJX, 82d04f0 -> 1, 82d03cc -> OBJY (byte
      [OBJY+5] = 0x10 <= 0x63), 82d0364 -> 1.
    - case 0 variant (716e): 82b5ae0 -> 2 (bhi at
      7116 -> 70f8), 82aeae2 -> 0.
    - case 1 (7186, 719a, 71a6): byte[L1+4] bit 0
      set, byte[L2+0x96] bit 1 set, 82b5e48 -> 1.
    - case 2 (71ea, 71fa): 82d2ac4 -> [0, R2S].
    - case 4 (7252, 726c): 82d287c -> 0,
      82d2cc6 -> 1. Variant (725c, 726a):
      82d2cc6 -> 0, 82d2b0a -> R4S.
    - case 6 (72ae): word[G+0x1B0] = OBJG,
      word[OBJG+0x58] = OBJH, byte[OBJH+4] = 0."""
    import struct as _st
    S = ae2.VMA_SCRATCH
    G, ST, R1, OBJX, OBJY, WP = (S + 0x2000, S + 0x2800,
                                 S + 0x3000, S + 0x3400,
                                 S + 0x3800, S + 0x3C00)
    OBJG, OBJH, R2S, R4S = (S + 0x4000, S + 0x4400,
                            S + 0x4800, S + 0x4C00)
    GVAR = _lit_word(0x082B7030)
    L1 = _lit_word(0x082B717E)
    L2 = _lit_word(0x082B7186)

    def W(val):
        return _st.pack("<I", val & 0xFFFFFFFF)

    def mk(seed, state, cm):
        pokes = {GVAR: W(G), L1 + 4: bytes([1]),
                 L2 + 0x96: bytes([2])}
        scr = vdw.scr_with(
            vdw.B(G - S + 4, 0x42),
            vdw.W(G - S + 0x1B0, OBJG),
            vdw.W(G - S + 0x1A8, WP),
            vdw.H(WP - S, 0x55),
            vdw.B(G - S + 0x10A, 3),
            vdw.B(ST - S, state),
            vdw.H(R1 - S, 0x10),
            vdw.B(OBJY - S + 5, 0x10),
            vdw.W(OBJG - S + 0x58, OBJH),
            vdw.B(OBJH - S + 4, 0),
            vdw.H(R2S - S, 4), vdw.B(R2S - S + 9, 0x77),
            vdw.H(R4S - S, 4))
        return vdw._case(vdw._regs(ST, 0, 0, 0), seed=seed,
                         call_model=cm, pokes=pokes,
                         scratch=scr)

    out = []
    out.append(mk(55001, 0,
                  {0x82D2D38: [1, 0], 0x82D287C: [R1],
                   0x82B5AE0: [0xFF], 0x82AFE48: [1],
                   0x82B5B2C: [OBJX], 0x82D04F0: [1],
                   0x82D03CC: [OBJY], 0x82D0364: [1]}))
    out.append(mk(55002, 0,
                  {0x82D2D38: [1], 0x82D287C: [R1],
                   0x82B5AE0: [2], 0x82AEAE2: [0]}))
    out.append(mk(55003, 1,
                  {0x82D2D38: [1], 0x82B5E48: [1]}))
    out.append(mk(55004, 2,
                  {0x82D2D38: [1, 0], 0x82D2AC4: [0, R2S]}))
    out.append(mk(55005, 4,
                  {0x82D2D38: [1], 0x82D287C: [0],
                   0x82D2CC6: [1]}))
    out.append(mk(55006, 4,
                  {0x82D2D38: [1], 0x82D287C: [0],
                   0x82D2CC6: [0], 0x82D2B0A: [R4S]}))
    out.append(mk(55007, 6, {0x82D2D38: [1]}))
    return out


def cases_081e80fc():
    """0x081e80fc (span 686): DZ base ladder 9/24.
    A per-entry processing loop: entry tables via
    GB (literal at 8102): word[GB+8] = TB; len =
    word[word[TB]+4] - 0xC - halfword[word[TB+0x14]]
    (poked: 0x100 - 0xC - 4 = 0xF0 > 0). Each
    iteration the callee 0x81e85e0 fills a descriptor
    at sp+0x40 (modelled as a writes spec on r3):
    tag [+0], b41 [+1], hw42 [+2], hw44 [+4],
    b46 [+6], b47 [+7], hw48 [+8], b4A [+0xA];
    fp = b46 + b47 + 0x16 + hw48. fp > len -> 816a;
    fp <= len and r7 + fp <= len -> 8190 dispatch:
    - tag 0xFC, hw42 == 0xFF, byte[Q+1] == b41 and
      hw[Q+2] == hw44 (Q = word[TB+0x10]) -> 81ee,
      822e; sl == 1 -> 8246, 824e; phase-2 sum =
      b46+b47+hw48: 0 -> 82c6, 8312; 0x80 -> 8372
      (sum>>7 > 0); 0x40 -> 82d6 (sum & 0x7F != 0).
    - tag 0xFC with byte[Q+1] != b41 -> 81f6,
      822a (loop-back), second descriptor fp-big
      -> 816a exit.
    - tag 0xF8 -> 822a; second descriptor -> 816a.
    - tag 0xFD -> 81ac, 81b4, 819e (exit)."""
    import struct as _st
    S = ae2.VMA_SCRATCH
    TB, P1, P2, Q = S + 0x2000, S + 0x3000, S + 0x3800, \
        S + 0x5000
    GB = _lit_word(0x081E8102)

    def W(val):
        return _st.pack("<I", val & 0xFFFFFFFF)

    def desc(tag, b41=0x55, hw42=0xFF, hw44=0x66, b46=0,
             b47=0, hw48=0, b4a=0):
        d = bytearray(0x10)
        d[0] = tag
        d[1] = b41
        d[2:4] = hw42.to_bytes(2, "little")
        d[4:6] = hw44.to_bytes(2, "little")
        d[6] = b46
        d[7] = b47
        d[8:10] = hw48.to_bytes(2, "little")
        d[0xA] = b4a
        return bytes(d)

    BIG = desc(0, hw48=0x200)

    def mk(seed, descs):
        # Only the first 0x81e85e0 call (the main-loop
        # descriptor fill, r3 = stack buffer) gets the
        # descriptor write. Later calls in the run
        # (the phase-2 chunk fetch passes a global
        # buffer in r3) get a plain spec: a write
        # there lands asymmetrically in the
        # candidate's frame geometry and wedges it,
        # while the stack buffer simply retains the
        # first descriptor for later iterations --
        # both sides read the same stale bytes and
        # the loop still terminates as r7 advances.
        specs = [{"ret": 0, "writes": [(3, 0, descs[0])]},
                 {"ret": 0}]
        cm = {0x81E85E0: specs}
        scr = vdw.scr_with(
            vdw.W(TB - S, P1), vdw.W(TB - S + 0x10, Q),
            vdw.W(TB - S + 0x14, P2), vdw.W(P1 - S + 4, 0x100),
            vdw.H(P2 - S, 4),
            vdw.B(Q - S + 1, 0x55), vdw.H(Q - S + 2, 0x66))
        return vdw._case(vdw._regs(0, 0, 0, 0), seed=seed,
                         call_model=cm, pokes={GB + 8: W(TB)},
                         scratch=scr)

    out = []
    out.append(mk(56001, [desc(0xFC)]))
    # byte[Q+1] (0x55) != b41 (0x99) -> 81f6 path
    out.append(mk(56002, [desc(0xFC, b41=0x99)]))
    out.append(mk(56003, [desc(0xF8)]))
    out.append(mk(56004, [desc(0xFD)]))
    out.append(mk(56005, [desc(0xFC, hw48=0x80)]))
    out.append(mk(56006, [desc(0xFC, hw48=0x40)]))
    # fp > len on the first descriptor -> 816a exit
    out.append(mk(56007, [BIG]))
    return out


BUILDERS_EE = {"0x082eca14": cases_082eca14,
               "0x082824b0": cases_082824b0,
               "0x082df6c8": cases_082df6c8,
               "0x08202988": cases_08202988,
               "0x082b7028": cases_082b7028,
               "0x081e80fc": cases_081e80fc}
vdz.BUILDERS.update(BUILDERS_EE)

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
