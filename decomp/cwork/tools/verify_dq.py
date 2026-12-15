#!/usr/bin/env python3
"""verify_dq — Task DQ bespoke corpora.

Item 1: callee-shaped / predecessor-iteration states for the five
DP coverage stays. Item 2: per-case TBH corpora for the dispatch
stays. All runs at the raised 300k instruction cap (DP carry-over).
Modes: run <addr> — bespoke + generic corpora, coverage report.
"""
import importlib.util
import json
import struct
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
ae2 = vdp.ae2

S = ae2.VMA_SCRATCH
IMG = cprobe.IMAGE.read_bytes()


def pool(addr):
    return struct.unpack("<I", IMG[addr - cprobe.FLASH_OF_RAW0:
                                   addr - cprobe.FLASH_OF_RAW0 + 4])[0]


def lit(insn_addr):
    """Literal-pool value loaded by the ldr at insn_addr."""
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    i = list(md.disasm(IMG[insn_addr - cprobe.FLASH_OF_RAW0:
                           insn_addr - cprobe.FLASH_OF_RAW0 + 4],
                       insn_addr, count=1))[0]
    disp = i.operands[1].mem.disp
    tgt = ((insn_addr + 4) & ~3) + disp
    return pool(tgt)


def _regs(a0=0, a1=0, a2=0, a3=0):
    r = [S + 0x100 + 4 * k for k in range(13)]
    r[0], r[1], r[2], r[3] = a0, a1, a2, a3
    return r


def _case(regs, seed=8000, zero_ram=False, pokes=None, call_model=None,
          scratch=None):
    return {"regs": regs,
            "scratch_in": scratch if scratch is not None
            else b"\x00" * 0x10000,
            "case": seed, "zero_ram": zero_ram, "pokes": pokes,
            "call_model": call_model}


def scr_with(*writes):
    """writes: (scratch_offset, bytes)."""
    scr = bytearray(0x10000)
    for off, data in writes:
        scr[off:off + len(data)] = data
    return bytes(scr)


def W(off, val):
    return (off, struct.pack("<I", val))


def H(off, val):
    return (off, struct.pack("<H", val))


def B(off, val):
    return (off, bytes([val]))


# ------------------------------------------------------------ 08272764
def cases_08272764():
    """Uncovered 2862/286e/2876: the a0==0 entry path where the
    a2 object's halfword+4 equals the a3 object's halfword+5, and
    both global flag words (pool at 2862/286e) are nonzero."""
    G1 = lit(0x08272862)          # sb: halfword flag
    G2 = lit(0x0827286e)          # word flag
    OBJ = S + 0x2000              # a2
    ARG = S + 0x2200              # a3
    scr = scr_with(H(OBJ - S + 4, 0x55AA), H(ARG - S + 5, 0x55AA))
    pokes = {G1: struct.pack("<H", 7), G2: struct.pack("<I", 9)}
    return [_case(_regs(0, S + 0x300, OBJ, ARG), seed=8100,
                  pokes=pokes, scratch=scr)]


# ------------------------------------------------------------ 08295c10
def cases_08295c10():
    """State struct via pool at entry (r5). byte+8 = mode (0x40
    reaches the uncovered tail), byte+9 = sub-state sl, word+4 =
    node pointer. r4 = ext_08281ef2's return (modelled object)."""
    G = lit(0x08295c14)           # state struct address
    ST = S + 0x2000               # state (poked over the RAM global)
    NODE = S + 0x2400
    OBJ = S + 0x2800              # a0
    RET = S + 0x2C00              # 281ef2 return object
    out = []
    seed = 8200

    def mk(a1, sl, seed):
        scr = scr_with(B(OBJ - S + 0x18, 0x41), H(OBJ - S + 0x14, 3))
        pokes = {G + 0: struct.pack("<I", S + 0x300),
                 G + 4: struct.pack("<I", NODE),
                 G + 8: bytes([0x40, sl])}
        cm = {0x08281EF2: [RET]}
        return _case(_regs(OBJ, a1, 0, 0), seed=seed, pokes=pokes,
                     call_model=cm, scratch=scr)

    out.append(mk(0, 2, seed)); seed += 1   # ccc, cd2, cde, cee
    out.append(mk(0, 1, seed)); seed += 1   # ccc, cde (sl != 2)
    out.append(mk(1, 2, seed)); seed += 1   # d24, d28, d30
    return out


# ------------------------------------------------------------ 08272a9c
def cases_08272a9c():
    """a0==0 tail with r4==0 (a3==0): the a1==const gate (b1e/b24/
    b84), the [r8+0x128] list-pop path (b42/b48/b5e), and the
    a2-low-byte dispatch at b70 (b7c for 1, b96 for 3). Plus the
    a3!=0 + a1==0x10FFFFFF sentinel block b12."""
    G8 = lit(0x08272aba)          # r8 global base
    CONST = pool(0x08272bc0)      # b18 comparison constant
    NODE = S + 0x2000
    out = []
    seed = 8300

    def base(a0, a1, a2, a3, pokes=None, cm=None, scr=None):
        return _case(_regs(a0, a1, a2, a3), seed=seed, pokes=pokes,
                     call_model=cm, scratch=scr)

    # A: sentinel -> b12 (then the covered a0!=0 main path)
    out.append(base(1, 0x10FFFFFF, 0, S + 0x300)); seed += 1
    # B: a1==CONST, (a2>>8)==1 -> b1e, b24; list empty -> b70, low 0
    out.append(base(0, CONST, 0x100, 0,
                    pokes={G8 + 0x128: struct.pack("<I", 0)})); seed += 1
    # C: a1==CONST, (a2>>8)==2 -> b84; then b70, low 0
    out.append(base(0, CONST, 0x200, 0,
                    pokes={G8 + 0x128: struct.pack("<I", 0)})); seed += 1
    # D: list pop with hw+0x14 == 0x2042, (a2>>8)==1, 26c668 != 0,
    #    a2 low == 1 -> b42, b48, b5e, b7c
    scr = scr_with(W(NODE - S, 0), H(NODE - S + 0x14, 0x2042))
    out.append(base(0, 0x1111, 0x101, 0,
                    pokes={G8 + 0x128: struct.pack("<I", NODE)},
                    cm={0x0826C668: [1]}, scr=scr)); seed += 1
    # E: empty list, a2 low == 3 -> b96
    out.append(base(0, 0x1111, 3, 0,
                    pokes={G8 + 0x128: struct.pack("<I", 0)})); seed += 1
    return out


# ------------------------------------------------------------ 081fe89c
def cases_081fe89c():
    """fp = ext_08221b84's return. fp==0x40 + a1==0 reaches e93c;
    the two ext_081fdff0 calls inside steer e958/e960/e96e.
    fp with 0x30 bits and ext_0820c214 returning 0 loops to e9fe."""
    OBJ = S + 0x2000
    OBJ2 = S + 0x2400
    out = []
    cm1 = {0x08221B84: [0x40], 0x082219FC: [OBJ], 0x08221A30: [OBJ],
           0x081FDFF0: [0, 0, 1, OBJ2], 0x08296754: [OBJ]}
    out.append(_case(_regs(OBJ, 0, 0, 0), seed=8400, call_model=cm1))
    cm2 = {0x08221B84: [0x10], 0x082219FC: [0], 0x08221A30: [OBJ],
           0x081FDFF0: [OBJ, OBJ2], 0x0820C214: [0]}
    out.append(_case(_regs(OBJ, 0, 0, 0), seed=8401, call_model=cm2))
    return out


# ------------------------------------------------------------ 081ff8f0
def cases_081ff8f0():
    """a0 object with word+8 nonzero. A: ext_0822002c <= 1 -> f930.
    B/C/D reach f990 via ext_08221b84 returning a value with no
    0x30 bits; the two ext_081fed7c calls steer f99e/f9b2/f9c4,
    and the returned object's zero fields steer fa1a."""
    OBJ = S + 0x2000              # a0
    RET = S + 0x2400              # fed7c return object
    scr = scr_with(W(OBJ - S + 8, 0x77), B(RET - S + 0x24, 0),
                       W(RET - S + 0x18, 0xFFFFFFFF),
                       W(RET - S + 0x20, 0xFFFFFFFF))
    out = []
    cmA = {0x0820C214: [1], 0x0822002C: [1]}
    out.append(_case(_regs(OBJ, 0, 0, 0), seed=8500, call_model=cmA,
                     scratch=scr))
    cmB = {0x0820C214: [1], 0x0822002C: [2], 0x08221B84: [0],
           0x081FED7C: [0, 0]}
    out.append(_case(_regs(OBJ, 0, 0, 0), seed=8501, call_model=cmB,
                     scratch=scr))
    cmC = {0x0820C214: [1], 0x0822002C: [2], 0x08221B84: [0],
           0x081FED7C: [0, RET]}
    out.append(_case(_regs(OBJ, 0, 0, 0), seed=8502, call_model=cmC,
                     scratch=scr))
    return out


# ------------------------------------------------------------ 082822e4
def cases_082822e4():
    """Allocator. Table base T poked into the pool pointer; the
    per-class entry at T+a0*4 supplies r2/r8, the free-list array
    (pool) supplies the head block, [fp] is the split-size byte."""
    GT = lit(0x082822e8)          # address holding T
    GF = lit(0x08282334)          # free-list array base (r4)
    FP = lit(0x08282330)          # byte global fp
    GB = lit(0x0828237a)          # byte global for 238c
    T = S + 0x2000
    BLK = S + 0x3000
    out = []
    seed = 8600

    def mk(a0, extra_pokes, cm, scr_writes, fpb=0):
        pokes = {GT: struct.pack("<I", T), FP: bytes([fpb]),
                 GB: b"\x00"}
        pokes.update(extra_pokes)
        scr = scr_with(*scr_writes)
        return _case(_regs(a0, 0, 0, 0), seed=seed, pokes=pokes,
                     call_model=cm, scratch=scr)

    # C1: a0==0, fd9-like success (28221ec -> 1) -> 2366
    out.append(mk(0, {}, {0x082821EC: [1]}, [])); seed += 1
    # C2: a0==1, success, GB byte 0 -> 2378, 238c
    out.append(mk(1, {}, {0x082821EC: [1]}, [])); seed += 1
    # C3: a0==0, 28221ec -> 0, block ptr at [T+0x14] = BLK with
    #     size word 0x1000, entry fields [T+4]/[T+0xc] = 0,
    #     [fp] = 4 -> 23a4, 23e6, 2414, 2432, 2452
    out.append(mk(0, {}, {0x082821EC: [0]},
                  [W(0x2014, BLK), W(BLK - S, 0x1000)], fpb=4))
    seed += 1
    # C4: blo case -> 246e: size word = BLK + 0x100 makes
    #     size - cursor small against the free-list base
    out.append(mk(0, {}, {0x082821EC: [0]},
                  [W(0x2014, BLK), W(BLK - S, BLK + 0x100)], fpb=0))
    seed += 1
    # C5: not-blo with [fp]==4 -> 23d0 fallthrough -> 23e6
    out.append(mk(0, {}, {0x082821EC: [0]},
                  [W(0x2014, BLK), W(BLK - S, 0x7F000000)], fpb=4))
    seed += 1
    return out


# ------------------------------------------------------------ 082743c4
def cases_082743c4():
    """Sibling of 272a9c. Tail (a0==0) gates on a1 vs two pool
    constants C1/C2 and on r4 (ext_08281a7a's return or 0)."""
    SL = lit(0x082743e4)          # global base
    C1 = lit(0x08274452)
    C2 = lit(0x082744f8)
    OBJ = S + 0x2000              # a2
    NODE = S + 0x2400
    AUX = S + 0x2800              # a3 / 281ef2 return
    out = []
    seed = 8700

    def mk(a0, a1, a2b, a3, cm, pokes=None, scr_extra=()):
        scr = scr_with(B(OBJ - S + 6, a2b[0]), B(OBJ - S + 7, 0x71),
                       B(OBJ - S + 8, a2b[1]), B(OBJ - S + 9, 0x72),
                       B(OBJ - S + 0xA, 0x73), *scr_extra)
        return _case(_regs(a0, a1, OBJ, a3), seed=seed, pokes=pokes,
                     call_model=cm, scratch=scr)

    SENT = 0x10FFFFFF
    # C1: a1==C1, r4!=0, byte[a2+6] bit0 clear, byte[a2+8]==3
    out.append(mk(0, C1, (0, 3), AUX, {0x08281A7A: [0x1000],
                  0x08281EF2: [OBJ]})); seed += 1
    # C1b: same but byte[a2+6] bit0 set -> 44ca
    out.append(mk(0, C1, (1, 3), AUX, {0x08281A7A: [0x1000],
                  0x08281EF2: [OBJ]})); seed += 1
    # C2: a1==C1, r4==0 (a3==0), a3==0 -> 445c -> 44c4
    out.append(mk(0, C1, (0, 3), 0, {0x08281EF2: [OBJ]})); seed += 1
    # C3: a1==C1, r4==0 via model, a3!=0, byte[ret+0xb] != 4,
    #     list empty -> 4462, 4468, 4478, 4498, 44d4...
    out.append(mk(0, C1, (0, 3), AUX,
                  {0x08281A7A: [0], 0x08281EF2: [OBJ]},
                  pokes={SL + 0x124: struct.pack("<I", 0)},
                  scr_extra=[B(OBJ - S + 0xB, 9)])); seed += 1
    # C3b: byte[ret+0xb] == 4 -> 4478 directly
    out.append(mk(0, C1, (0, 3), AUX,
                  {0x08281A7A: [0], 0x08281EF2: [OBJ]},
                  pokes={SL + 0x124: struct.pack("<I", 0)},
                  scr_extra=[B(OBJ - S + 0xB, 4)])); seed += 1
    # C4: list pop, 26c668 -> 0 -> 449e; variant -> !=0 -> 44b8
    scr_node = [W(NODE - S, 0), H(NODE - S + 0x14, 0x33)]
    out.append(mk(0, C1, (0, 3), 0,
                  {0x08281EF2: [OBJ], 0x0826C668: [0]},
                  pokes={SL + 0x124: struct.pack("<I", NODE)},
                  scr_extra=scr_node)); seed += 1
    out.append(mk(0, C1, (0, 3), 0,
                  {0x08281EF2: [OBJ], 0x0826C668: [5]},
                  pokes={SL + 0x124: struct.pack("<I", NODE)},
                  scr_extra=scr_node)); seed += 1
    # C5: a1==C2, r4==0, byte[ret+0xb] != 4 -> 44fe, 4502, 4508
    out.append(mk(0, C2, (0, 3), 0, {0x08281EF2: [OBJ]},
                  pokes={SL + 0x124: struct.pack("<I", 0)},
                  scr_extra=[B(OBJ - S + 0xB, 9)])); seed += 1
    # C6: byte[a2+8]==2, r4==0, byte[a2+6] bit4 set -> 4522, 4560
    out.append(mk(0, C1, (0x10, 2), 0, {0x08281EF2: [OBJ]},
                  pokes={SL + 0x124: struct.pack("<I", 0)})); seed += 1
    # C6b: byte[a2+6] bit4 clear -> 4528
    out.append(mk(0, C1, (0, 2), 0, {0x08281EF2: [OBJ]},
                  pokes={SL + 0x124: struct.pack("<I", 0)})); seed += 1
    # C7: byte[a2+8]==2, r4!=0 -> 4550, 4554
    out.append(mk(0, C1, (0, 2), AUX, {0x08281A7A: [0x1000],
                  0x08281EF2: [OBJ]},
                  pokes={SL + 0x124: struct.pack("<I", 0)})); seed += 1
    # C7b: byte[a2+8]==1, r4!=0 -> 455c, 4560
    out.append(mk(0, C1, (0, 1), AUX, {0x08281A7A: [0x1000],
                  0x08281EF2: [OBJ]},
                  pokes={SL + 0x124: struct.pack("<I", 0)})); seed += 1
    # C8: a1==SENTINEL, r4==0 -> 453a (via 44d0, 4498, 44d4, 44ec)
    out.append(mk(0, SENT, (0, 3), AUX, {0x08281EF2: [OBJ]},
                  pokes={SL + 0x124: struct.pack("<I", 0)})); seed += 1
    return out


# ------------------------------------------------------------ 08213910
def cases_08213910():
    """Gates: ext_081fdb00 -> 0x20; a0 in the pool page; TBB index
    = pool + a0 (<= 0x17). sb entry table (pool) poked per case."""
    C = lit(0x0821391e)           # gate-1 constant (a0 == C block)
    PAGE = lit(0x08213938)        # gate-2 page constant
    BASE = lit(0x0821394a)        # TBB index base (pool + a0)
    SB = lit(0x08213988)          # entry table base
    OBJ = S + 0x2000
    out = []
    seed = 8800

    def tbl(entries):
        pokes = {}
        for i in range(7):
            pokes[SB + i * 0x18 + 8] = struct.pack(
                "<I", entries.get(i, 0))
        return pokes

    def mk(a0, a1, cm, entries):
        return _case(_regs(a0, a1, 0, 0), seed=seed, pokes=tbl(entries),
                     call_model=cm)

    CM = {0x081FDB00: [0x20], 0x0820E492: [OBJ]}

    def A0(k):
        return (k - BASE) & 0xFFFFFFFF

    # sweep of TBB indices, empty table -> falls out via 3a16/39ea
    for k in range(24):
        out.append(mk(A0(k), OBJ, dict(CM), {})); seed += 1
    # gate-1 equality block
    out.append(mk(C, OBJ, dict(CM), {})); seed += 1
    # index out of range -> 3a0e
    out.append(mk(A0(100), OBJ, dict(CM), {})); seed += 1
    # a1 == 0 -> 3a12
    out.append(mk(A0(4), 0, dict(CM), {})); seed += 1
    # body: entry 0 live, 295e70 -> OBJ, 20e4ae -> 1, r5 != 0
    cm = dict(CM); cm.update({0x08295E70: [OBJ], 0x0820E4AE: [1],
                              0x081FDAF8: [OBJ]})
    out.append(mk(A0(4), OBJ, cm, {0: OBJ})); seed += 1
    # body: entry 0 empty, entry 1 live -> 3a16, 3a20, 3a24, 3a38, 3a44
    out.append(mk(A0(0), OBJ, cm, {1: OBJ})); seed += 1
    # body: 295e70 -> 0 -> 39ae (fatal stub call, stubbed both sides)
    cm2 = dict(CM); cm2.update({0x08295E70: [0], 0x081FDAF8: [OBJ],
                                0x0820E4AE: [1]})
    out.append(mk(A0(4), OBJ, cm2, {0: OBJ})); seed += 1
    return out


# ------------------------------------------------------------ 08273894
def cases_08273894():
    """TBB index = pool + a1 (event id). a0==0, a3==0 entry."""
    BASE = lit(0x082738fc)        # index base: r3 = pool + a1
    GB = lit(0x08273950)          # global base for +0x15e stores
    OBJ = S + 0x2000
    out = []
    seed = 8900

    def mk(a1, a2, cm=None, a3=0):
        return _case(_regs(0, a1, a2, a3), seed=seed, call_model=cm)

    # idx0: a2 = 0x21 (bit5 set, low 1), 26bfb0 != 0, a1 != 0x200a
    # -> 3914, 3942, 395c, 396a, 396c (394a/3950 sit behind the
    # a1 == 0x200a gate at 3946, which the TBB range gate
    # (idx = 0xF3FFDFFA + a1 <= 4) makes unreachable)
    out.append(mk((-BASE) & 0xFFFFFFFF, 0x21, {0x0826BFB0: [OBJ]}))
    seed += 1
    # idx0: a2 = 0x01 (bit5 clear) -> 399a
    out.append(mk((-BASE) & 0xFFFFFFFF, 0x01, {0x0826BFB0: [OBJ]}))
    seed += 1
    # idx1 -> 39f2; a3 == 0 -> 3a10
    out.append(mk((-BASE + 1) & 0xFFFFFFFF, 0, None)); seed += 1
    # idx2: a2 bit6 set -> 39a2, 392e, 3932
    out.append(mk((-BASE + 2) & 0xFFFFFFFF, 0x40, {0x0826BFB0: [0]}))
    seed += 1
    # idx2: a2 bit6 clear -> 39c0, 39c2 -> 395c
    out.append(mk((-BASE + 2) & 0xFFFFFFFF, 0, None)); seed += 1
    # idx3: a2 = 0x81 -> 39c8, 39e6, 3932
    out.append(mk((-BASE + 3) & 0xFFFFFFFF, 0x81, {0x0826BFB0: [0]}))
    seed += 1
    # idx3: a2 = 0x80 -> 39c8, 3932 (no 39e6)
    out.append(mk((-BASE + 3) & 0xFFFFFFFF, 0x80, {0x0826BFB0: [0]}))
    seed += 1
    return out


# ------------------------------------------------------------ 082ca248
def cases_082ca248():
    """TBB on byte[a0]; global state object poked via its pool
    pointer. Callee returns steer the per-case bodies."""
    GP = lit(0x082ca24a)          # address holding state ptr
    ST = S + 0x2000               # state object
    OBJ = S + 0x2800              # a0
    PTR = S + 0x3000              # generic callee-return object
    out = []
    seed = 9000

    def mk(idx, cm, st_writes=(), ptr_writes=()):
        scr = scr_with(B(OBJ - S, idx), B(OBJ - S + 1, 0x42),
                       W(OBJ - S + 0xC, PTR), *st_writes,
                       *ptr_writes)
        pokes = {GP: struct.pack("<I", ST)}
        return _case(_regs(OBJ, 0, 0, 0), seed=seed, pokes=pokes,
                     call_model=cm, scratch=scr)

    base_cm = {0x082D2D38: [1]}
    # idx0, [ST+5] == 1 -> 227e body; == 2 -> 22ae body
    out.append(mk(0, dict(base_cm), [B(ST - S + 5, 1)])); seed += 1
    out.append(mk(0, dict(base_cm), [B(ST - S + 5, 2)])); seed += 1
    # idx2: cmp path — 29b5d8 > 2abd62 -> 22fc; equal -> 230a; both -> 2300
    cm = dict(base_cm); cm.update({0x0829B5D8: [100], 0x082ABD62: [8]})
    out.append(mk(2, cm)); seed += 1
    cm = dict(base_cm); cm.update({0x0829B5D8: [8], 0x082ABD62: [8]})
    out.append(mk(2, cm)); seed += 1
    # idx3: 2d2854 -> 0; 2d2868 -> 0 (234a) / -> PTR (235e)
    cm = dict(base_cm); cm.update({0x082D2854: [0], 0x082D2868: [0]})
    out.append(mk(3, cm)); seed += 1
    cm = dict(base_cm)
    cm.update({0x082D2854: [0], 0x082D2868: [PTR]})
    out.append(mk(3, cm, (), [H(PTR - S, 0x10), B(PTR - S + 0x12, 0x99)]))
    seed += 1
    # idx4: 2d287c -> PTR; byte[PTR + hw + 1] in {0,4,5,6,7}
    # (hw = 0x10, so the value byte lives at PTR+0x11)
    for v in (0, 4, 5, 6, 7):
        cm = dict(base_cm); cm.update({0x082D287C: [PTR]})
        out.append(mk(4, cm, (), [H(PTR - S, 0x10),
                                  B(PTR - S + 0x11, v)]))
        seed += 1
    return out


# ------------------------------------------------------------ 082ca914
def cases_082ca914():
    """TBB on byte[a0]; state object poked via pool pointer."""
    GP = lit(0x082ca91a)          # address holding state ptr
    G2 = lit(0x082caa50)          # second global struct (byte+5)
    ST = S + 0x2000
    OBJ = S + 0x2800
    out = []
    seed = 9100

    def mk(idx, st_writes=(), pokes_extra=None, cm=None):
        scr = scr_with(B(OBJ - S, idx), *st_writes)
        pokes = {GP: struct.pack("<I", ST)}
        if pokes_extra:
            pokes.update(pokes_extra)
        return _case(_regs(OBJ, 0, 0, 0), seed=seed, pokes=pokes,
                     call_model=cm, scratch=scr)

    # idx1: [ST+5]==1 -> 295a; [ST+5]!=1, [ST+0x74]==1 -> 2984
    out.append(mk(1, [B(ST - S + 5, 1)])); seed += 1
    out.append(mk(1, [B(ST - S + 5, 2), B(ST - S + 0x74, 1)])); seed += 1
    out.append(mk(1, [B(ST - S + 5, 2), B(ST - S + 0x74, 0)])); seed += 1
    # idx2: [ST+0x24f]==0 -> 299c
    out.append(mk(2, [B(ST - S + 0x24F, 0)])); seed += 1
    # idx2: deep path -> 29d6, 29de, 29e6
    out.append(mk(2, [B(ST - S + 0x24F, 1), B(ST - S + 0x39, 0x08),
                      B(ST - S + 5, 0), H(ST - S + 0x250, 2),
                      B(ST - S + 0x74, 0)],
                  pokes_extra={G2 + 5: b"\x08"})); seed += 1
    # idx5: -> 2a48, 2a50, 2a58, 2a5e
    out.append(mk(5, [B(ST - S + 0x39, 0x10), B(ST - S + 5, 0)],
                  pokes_extra={G2 + 5: b"\x10"})); seed += 1
    return out


# ------------------------------------------------------------ 082db0b4
def cases_082db0b4():
    """State machine on byte [G5+0x20]. All struct fields poked:
    G4/G5 are pool-loaded base addresses (RAM globals); their
    fields and the [G4+0x22c] sub-object live in scratch."""
    G4 = lit(0x082db0b8)
    G5 = lit(0x082db0ba)
    G6 = lit(0x082db294)
    SUB = S + 0x2000              # [G4+0x22c]
    SUB2 = S + 0x2400             # [SUB+0xc]
    OBJ = S + 0x2800
    OBJ3 = S + 0x2C00
    out = []
    seed = 9200

    def mk(state, g4w=(), g5w=(), subw=(), sub2w=(), cm=None,
           g6w=()):
        pokes = {G4 + 0x22C: struct.pack("<I", SUB),
                 G5 + 0x20: bytes([state])}
        for off, data in g4w:
            pokes[G4 + off] = data
        for off, data in g5w:
            pokes[G5 + off] = data
        for off, data in g6w:
            pokes[G6 + off] = data
        subw = [(SUB - S + o, d) for o, d in subw]
        sub2w = [(SUB2 - S + o, d) for o, d in sub2w]
        scr = scr_with(W(SUB - S + 0xC, SUB2), *subw, *sub2w)
        return _case(_regs(0, 0, 0, 0), seed=seed, pokes=pokes,
                     call_model=cm, scratch=scr)

    def WI(off, v):
        return (off, struct.pack("<I", v))

    def BI(off, v):
        return (off, bytes([v]))

    # state 0: [SUB+0x19c] != 0 -> b114
    out.append(mk(0, subw=[BI(0x19C, 1)])); seed += 1
    # state 0: [G4+0x2ac]==0, [G4+0x2fc]=OBJ, byte[OBJ+4]==0x40,
    # [SUB+0x19c]==0, 2d5294 -> bit2 -> b14a, b182, b188
    out.append(mk(0, g4w=[WI(0x2AC, 0), WI(0x2FC, OBJ)],
                  subw=[BI(0x19C, 0)],
                  cm={0x082D5294: [4]},
                  scr_extra=None) if False else
               mk(0, g4w=[WI(0x2AC, 0), WI(0x2FC, OBJ)],
                  subw=[BI(0x19C, 0)], cm={0x082D5294: [4]}))
    seed += 1
    # fix OBJ fields for the previous case via scratch writes:
    out[-1]["scratch_in"] = scr_with(
        W(SUB - S + 0xC, SUB2), B(OBJ - S + 4, 0x40), H(OBJ - S, 0))
    # state 0: [G4+0x2ac]=OBJ, [G4+0x30f]=1 -> b19c, b1a2, b1ac
    out.append(mk(0, g4w=[WI(0x2AC, OBJ), BI(0x30F, 1)])); seed += 1
    # state 0: [G4+0x2ac]=OBJ, [0x30f]=0, [SUB+0x19c]=1 -> b1f4, b1fa
    out.append(mk(0, g4w=[WI(0x2AC, OBJ), BI(0x30F, 0)],
                  subw=[BI(0x19C, 1)])); seed += 1
    # state 0: same but [SUB+0x19c]=0 -> b1f4, b202, b1fa
    out.append(mk(0, g4w=[WI(0x2AC, OBJ), BI(0x30F, 0)],
                  subw=[BI(0x19C, 0)])); seed += 1
    # state 1: hw[G6+0x600] bit0, [G4+0x30d]=0, [G4+0x2ac]=OBJ,
    # [G4+0x300]=OBJ -> b2b0, b2c6, b2ce, b2d4, b2de
    out.append(mk(1, g4w=[BI(0x30D, 0), WI(0x2AC, OBJ), WI(0x300, OBJ)],
                  g6w=[(0x600, struct.pack("<H", 1))])); seed += 1
    # state 2: byte[G4]==0xff -> b26c
    out.append(mk(2, g4w=[BI(0, 0xFF)])); seed += 1
    # state 3: -> b33e
    out.append(mk(3)); seed += 1
    # state 4: deep equal-hw path, byte at +4 == 0xd -> b41e
    scr4 = [W(SUB - S + 0xC, SUB2),
            H(OBJ3 - S, 0x20), B(OBJ3 - S + 0xC, 2),
            H(OBJ3 - S + 0xE, 1), H(OBJ3 - S + 0x20, 0x55),
            H(OBJ3 - S + 0x26, 0x55), B(OBJ3 - S + 0x24, 0x0D)]
    c = mk(4, g4w=[WI(0x2AC, OBJ)], cm={0x08309670: [OBJ3]},
           g6w=[(0x600, struct.pack("<H", 0x1831)),
                (0x608, struct.pack("<H", 0x4004))])
    c["scratch_in"] = scr_with(*scr4)
    out.append(c); seed += 1
    # state 4: hw mismatch -> b486; then b426 with [G6+0x610]&0x100
    # and [G4+0x2ac] byte+0xc==2 -> b436, b446; hw+0x10 <= hw+0xe
    # -> b4ac; pool7 byte 0x87 -> b4b4
    # The byte compared at b4ac is the one the b436 block stored
    # from [OBJ + hw[OBJ] + 4] into the pool global at 0x082db520
    # earlier in the same run — steer it at its source.
    def scr5(val):
        return [W(SUB - S + 0xC, SUB2),
                H(OBJ3 - S, 0x20), B(OBJ3 - S + 0xC, 2),
                H(OBJ3 - S + 0xE, 1), H(OBJ3 - S + 0x20, 0x55),
                H(OBJ3 - S + 0x26, 0x66),
                B(OBJ - S + 0xC, 2), H(OBJ - S, 0x10),
                B(OBJ - S + 0x14, val), H(OBJ - S + 0x10, 0),
                H(OBJ - S + 0xE, 5)]

    c = mk(4, g4w=[WI(0x2AC, OBJ)], cm={0x08309670: [OBJ3]},
           g6w=[(0x600, struct.pack("<H", 0x1831)),
                (0x608, struct.pack("<H", 0x4004)),
                (0x610, struct.pack("<H", 0x100))])
    c["scratch_in"] = scr_with(*scr5(0x87))
    out.append(c); seed += 1
    # state 4: same entry, steered byte 0x41 -> b4de, b4f0, b4fc
    c = mk(4, g4w=[WI(0x2AC, OBJ)], cm={0x08309670: [OBJ3],
                                        0x08309D30: [0]},
           g6w=[(0x600, struct.pack("<H", 0x1831)),
                (0x608, struct.pack("<H", 0x4004)),
                (0x610, struct.pack("<H", 0x100))])
    c["scratch_in"] = scr_with(*scr5(0x41))
    out.append(c); seed += 1
    return out


BUILDERS = {"0x08272764": cases_08272764,
            "0x08295c10": cases_08295c10,
            "0x08272a9c": cases_08272a9c,
            "0x081fe89c": cases_081fe89c,
            "0x081ff8f0": cases_081ff8f0,
            "0x082822e4": cases_082822e4,
            "0x082743c4": cases_082743c4,
            "0x08213910": cases_08213910,
            "0x08273894": cases_08273894,
            "0x082ca248": cases_082ca248,
            "0x082ca914": cases_082ca914,
            "0x082db0b4": cases_082db0b4}

SPANS = dict(json.loads((DECOMP / "cwork/spans-do.json").read_text()))
SPAN = {a: SPANS[a]["span"] for a in SPANS}
SPAN["0x082db0b4"] = 1106


def cmd_run(addr_s):
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
    addr = int(addr_s, 16)
    span = SPAN[addr_s]
    img = cprobe.IMAGE.read_bytes()
    orig = img[addr - cprobe.FLASH_OF_RAW0:
               addr - cprobe.FLASH_OF_RAW0 + span]
    cand = vdn.build_cand(
        f"func_{addr:08x}",
        f"cwork/band3/band-sim/func_{addr:08x}__{addr:08x}.c",
        addr, span, False)
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    fn = gen_band.Func(addr, span, md)
    shit, _ = vdn.std_coverage_hit(fn, orig)
    hit = set(shit)
    out = {"address": addr_s, "span": span}
    for name, cases in (("gen", vdo.generic_cases(addr, span)),
                        ("gen2", vdo.generic_cases2(addr, span)),
                        ("bespoke", BUILDERS[addr_s]())):
        if name == "bespoke" and addr_s == "0x082db0b4":
            # G6 = 0xB0010000 is an MMIO block the harness only
            # demand-maps at run time; pokes land before the hook
            # exists, so pre-map it as a window for these runs.
            ae2.RAM_WINDOWS = ae2.RAM_WINDOWS + [(0xB0010000, 0x1000)]
        comp, fail, h = vdp.directed_run_cap(orig, cand, addr, cases,
                                             cap=300000)
        out[name] = {"compared": comp, "fail": fail}
        hit |= h
        if fail:
            break
    covered, uncovered = vdn.blocks_of(fn, hit)
    out["blocks"] = f"{len(covered)}/{len(fn.blocks)}"
    out["uncovered"] = [f"0x{b:08x}" for b in uncovered]
    print(json.dumps(out))


if __name__ == "__main__":
    if sys.argv[1] == "run":
        cmd_run(sys.argv[2])
