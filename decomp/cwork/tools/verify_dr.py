#!/usr/bin/env python3
"""verify_dr — Task DR bespoke corpora.

Item 1: the two word-table-jump units (0x0828a3dc, 0x08252600)
now renderable after gen_band grew ldr.w pc,[rb,ri,lsl#2]
support. Item 2: the named fragment remainders. Item 3:
coverage-partial band records. All runs at the raised 300k
instruction cap. Modes: run <addr> — std + generic + bespoke
corpora with coverage; gen <addr> — regenerate the dp candidate.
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
gdp = _load("gen_dp", "gen_dp.py")
ae2 = vdp.ae2

S = ae2.VMA_SCRATCH
IMG = cprobe.IMAGE.read_bytes()


def pool(addr):
    return struct.unpack("<I", IMG[addr - cprobe.FLASH_OF_RAW0:
                                   addr - cprobe.FLASH_OF_RAW0 + 4])[0]


def lit(insn_addr):
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    i = list(md.disasm(IMG[insn_addr - cprobe.FLASH_OF_RAW0:
                           insn_addr - cprobe.FLASH_OF_RAW0 + 4],
                       insn_addr, count=1))[0]
    disp = i.operands[1].mem.disp
    return pool(((insn_addr + 4) & ~3) + disp)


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


# ------------------------------------------------------------ 0828a3dc
def cases_0828a3dc():
    """Two-level dispatcher. Head: a1-1 in 0..11 (TBH); case 2
    (a1 == 3) falls into the second-level dispatch on
    byte[a2+4] (word-table jump, 34 entries) after
    ext_0828ca00 returns 1 and word[a2] == 0. a0 is the object
    the case bodies act on (r5), a2 the message object (r7)."""
    OBJ = S + 0x2000               # a2 (message)
    ARG = S + 0x2800               # a0
    out = []
    seed = 10000

    def mk(a1, cm=None, objw=(), a0=ARG, a2=OBJ):
        return _case(_regs(a0, a1, a2, 0), seed=seed, call_model=cm,
                     scratch=scr_with(*objw))

    # head default (a1 == 0 and a1 == 13) and TBH cases 0, 1
    out.append(mk(0)); seed += 1
    out.append(mk(13)); seed += 1
    out.append(mk(1)); seed += 1
    out.append(mk(2)); seed += 1
    # head cases 3..11 (deep sub-dispatchers)
    for a1 in range(4, 13):
        out.append(mk(a1)); seed += 1
    # second level: word[a2] != 0 -> early exit block
    out.append(mk(3, {0x0828CA00: [1]}, [W(OBJ - S, 7)])); seed += 1
    # ext_0828ca00 != 1 -> the 0x0828a7b8 region
    out.append(mk(3, {0x0828CA00: [0]}, [W(OBJ - S, 0)])); seed += 1
    out.append(mk(3, {0x0828CA00: [2]}, [W(OBJ - S, 0)])); seed += 1
    # index out of range -> default exit
    out.append(mk(3, {0x0828CA00: [1]},
                  [W(OBJ - S, 0), B(OBJ - S + 4, 0x22)])); seed += 1
    # the 34-entry sweep: byte[a2+4] = k, byte[a2+8] and the
    # fields at +8/+0xc given distinct nonzero values
    for k in range(34):
        out.append(mk(3, {0x0828CA00: [1]},
                      [W(OBJ - S, 0), B(OBJ - S + 4, k),
                       W(OBJ - S + 8, 0x11223344),
                       H(OBJ - S + 0xC, 0x5566)]))
        seed += 1

    def mk2(a1, cm=None, writes=()):
        return _case(_regs(ARG, a1, OBJ, 0), seed=seed, call_model=cm,
                     scratch=scr_with(*writes))

    # wtab case 2 body (0x0828a670): ext_0828ca04 == 0xe -> 696
    out.append(mk2(3, {0x0828CA00: [1], 0x0828CA04: [0xE]},
                   [W(OBJ - S, 0), B(OBJ - S + 4, 2)])); seed += 1
    # ---- the 7b8 region: ca00 != 1, [a2] == 0, TBB on byte[a2+4]
    def tbb7(k, cm=None, extra=()):
        base = {0x0828CA00: [0]}
        if cm:
            base.update(cm)
        return mk2(3, base, [W(OBJ - S, 0), B(OBJ - S + 4, k),
                             W(OBJ - S + 8, 0x11223344),
                             H(OBJ - S + 0xC, 0x5566)] + list(extra))

    out.append(tbb7(1, {0x0828C988: [0, 0]})); seed += 1     # 7d8->84c
    out.append(tbb7(1, {0x0828C988: [5, 0]})); seed += 1     # 83c
    out.append(tbb7(2)); seed += 1                           # 846
    out.append(tbb7(3, {0x0828C988: [0]})); seed += 1        # 84c exit
    out.append(tbb7(3, {0x0828C988: [7]})); seed += 1        # 862/868
    # k=4: the 86c pointer loop. 85ecc -> V; 81cb184 first steers
    # bhi into 8ae (c988 -> 0 exits via 8c0), then V-4 falls to
    # 894; c988 zeros at 89c and 84c end the run.
    V = 0x1000
    out.append(tbb7(4, {0x08285ECC: [V],
                        0x081CB184: [V + 100, V - 4, 0],
                        0x0828C988: [0, 0, 0]})); seed += 1
    out.append(tbb7(5, {0x0828C988: [0, 0]})); seed += 1     # 8c8->81c
    out.append(tbb7(6, {0x0828C988: [0]})); seed += 1        # 910
    out.append(tbb7(8, {0x0828C988: [0, 0]})); seed += 1     # 92e
    out.append(tbb7(9, {0x0828C988: [0]})); seed += 1        # >8: 84c
    # ---- the 96a TBB: head case a1 == 4, ca04 - 4 = index;
    # bodies test hw[a0+0x38] bits and the bf78-filled hw at
    # [sp+0x44] (steered via the callee write model).
    def bf78w(x):
        return [{"writes": [(0, 0, struct.pack("<H", x))], "ret": 0}]

    def tbb9(k, hw38=0, x=None):
        cm = {0x0828CA04: [4 + k]}
        if x is not None:
            cm[0x0828BF78] = bf78w(x)
        return mk2(4, cm, [H(ARG - S + 0x38, hw38)])

    out.append(tbb9(0, 0)); seed += 1
    out.append(tbb9(0, 0x80, 0)); seed += 1
    out.append(tbb9(0, 0x80, 0x200)); seed += 1              # 984
    out.append(tbb9(1)); seed += 1
    out.append(tbb9(2)); seed += 1
    out.append(tbb9(3)); seed += 1
    # TBB index 4 (ret 8) is the bit-test body at 0x0828a996
    out.append(tbb9(4, 0)); seed += 1
    out.append(tbb9(4, 0x100, 0)); seed += 1
    out.append(tbb9(4, 0x100, 0x400)); seed += 1             # 9b6
    out.append(tbb9(4, 0x2, 1)); seed += 1                   # 99c -> 9a4
    out.append(tbb9(4, 0x2, 0)); seed += 1                   # 99c -> 9aa
    out.append(tbb9(5)); seed += 1
    out.append(tbb9(6)); seed += 1
    out.append(tbb9(7)); seed += 1                           # 9be
    # ---- head case a1 == 7 (0x0828a9ec): byte[a0+0x3b] gates
    # aa1a (ext_08288a2c on hw[a0+0x24]); hw[a0+0x38] bit 7 and
    # the bf78-filled hw at [sp+0x44] bit 9 steer aa50/aa58.
    def c7(b3b, hw38=0, x=None, cm=None):
        m = dict(cm or {})
        if x is not None:
            m[0x0828BF78] = bf78w(x)
        return mk2(7, m, [B(ARG - S + 0x3B, b3b),
                          H(ARG - S + 0x38, hw38)])

    out.append(c7(1, cm={0x08288A2C: [0]})); seed += 1       # aa24
    out.append(c7(1, cm={0x08288A2C: [3]})); seed += 1       # aa02
    out.append(c7(0, 0x80, 0)); seed += 1                    # aa50
    out.append(c7(0, 0x80, 0x200,
                  cm={0x0828C988: [0]})); seed += 1          # aa58 exit
    out.append(c7(0, 0x80, 0x200,
                  cm={0x0828C988: [5]})); seed += 1          # aa8e
    # ---- head case a1 == 12 (0x0828aaea): hw[a0+0x34] bit 2
    # gates the aaf8 sub-dispatch (TBB on ca04 - 4, 11 cases).
    def c12(hw34, cm=None, a0=ARG):
        return mk2(12, cm, [H(a0 - S + 0x34, hw34)])

    out.append(c12(0)); seed += 1                  # ac88 -> ab22 -> ac8c
    out.append(c12(2, {0x0828C988: [0]})); seed += 1   # ac90 -> aca4
    out.append(c12(2, {0x0828C988: [9]})); seed += 1   # ac90 -> abda
    out.append(c12(4, {0x0828CA04: [0xF]})); seed += 1  # bhi -> ab18
    out.append(c12(5, {0x0828CA04: [0xF],
                       0x0828C988: [0]})); seed += 1   # ab2a -> ab3e
    out.append(c12(5, {0x0828CA04: [0xF],
                       0x0828C988: [6]})); seed += 1   # ab2a -> abda
    out.append(c12(4, {0x0828CA04: [4],
                       0x0828C988: [0]})); seed += 1   # ab8c -> ab1a
    out.append(c12(4, {0x0828CA04: [4],
                       0x0828C988: [3]})); seed += 1   # ab8c -> abda
    out.append(c12(4, {0x0828CA04: [6],
                       0x08285ECC: [V],
                       0x081CB184: [V + 100, V - 4, 0],
                       0x0828C988: [0, 0]})); seed += 1  # abe4 loop
    out.append(c12(4, {0x0828CA04: [7],
                       0x0828C988: [0]})); seed += 1   # ac32 -> abc6
    out.append(c12(4, {0x0828CA04: [9],
                       0x0828C988: [0]})); seed += 1   # ac7e -> ab80
    out.append(c12(4, {0x0828CA04: [14],
                       0x0828C988: [0]})); seed += 1   # ab48 -> ab1a
    out.append(c12(4, {0x0828CA04: [14],
                       0x0828C988: [3]})); seed += 1   # ab48 -> abda
    return out


# ------------------------------------------------------------ 08252600
def cases_08252600():
    """Message handler. a0 = message (r5): byte[a0+1] must be
    0x5a/0x5c; the halfword at [a0+4] then dispatches by range:
    >0x2c85 exit, 0x2c80..0x2c85 word-table 1 (6 entries),
    0x2c15 and 0x2c16 singletons, (0x2c16,0x2c80) the 26cc
    region. a1 (r8) and a2 (r6) are auxiliary objects."""
    OBJ = S + 0x2000               # a0
    AUX1 = S + 0x2800              # a1
    AUX2 = S + 0x3000              # a2
    out = []
    seed = 11000

    def mk(b1, hw, cm=None, extra=(), a1=AUX1):
        return _case(_regs(OBJ, a1, AUX2, 0), seed=seed,
                     call_model=cm,
                     scratch=scr_with(B(OBJ - S + 1, b1),
                                      H(OBJ - S + 4, hw), *extra))

    # byte gate: neither 0x5a nor 0x5c -> immediate exit
    out.append(mk(0x00, 0x2c80)); seed += 1
    # halfword above the top gate
    out.append(mk(0x5A, 0x2C86)); seed += 1
    out.append(mk(0x5C, 0xFFFF)); seed += 1
    # below/at the low singleton gate
    for hw in (0x0000, 0x2C14, 0x2C15, 0x2C16):
        out.append(mk(0x5A, hw)); seed += 1
    # the (0x2c16, 0x2c80) region, both bytes
    for hw in (0x2C17, 0x2C40, 0x2C7F):
        out.append(mk(0x5A, hw)); seed += 1
        out.append(mk(0x5C, hw)); seed += 1
    # word-table 1 sweep (index = hw - 0x2c80)
    for k in range(6):
        out.append(mk(0x5A, 0x2C80 + k)); seed += 1
    # Round 2: most case bodies call ext_081f424a (an object
    # lookup) and branch on its result: 0 -> the error block,
    # nonzero -> the body works on the returned object. Model
    # both, with the found object a seeded scratch buffer.
    FND = S + 0x3800
    fnd_seed = [W(FND - S + 0x00, 0x11223344), W(FND - S + 0x04, 7),
                W(FND - S + 0x08, 0), W(FND - S + 0x20, 0x500),
                H(FND - S + 0x06, 3), B(FND - S + 0x0C, 0x5A)]
    for hw in (0x2C15, 0x2C16, 0x2C17, 0x2C18,
               0x2C80, 0x2C81, 0x2C82, 0x2C83, 0x2C84, 0x2C85):
        for ret in (0, FND):
            out.append(mk(0x5A, hw, cm={0x081F424A: [ret]},
                          extra=fnd_seed + [B(OBJ - S + 0, 0x50)]))
            seed += 1
    # the second word table (25 entries, index = halfword at
    # [found+6]) is reached inside the 0x2c83 body: sweep it
    for k in range(25):
        out.append(mk(0x5A, 0x2C83, cm={0x081F424A: [FND]},
                      extra=[W(FND - S + 0x00, 0x11223344),
                             H(FND - S + 0x06, k),
                             B(OBJ - S + 0, 0x50)]))
        seed += 1
    return out


# ------------------------------------------------------------ 082d447c
def cases_082d447c():
    """Self-relative message object: r3 = a0 + hw[a0]; the byte
    at r3+4 dispatches: <=7 exit, 8..21 TBH (index byte-8),
    0x16..0x3f exit, 0x40/0x41/0x87 the deep path at 44da,
    other values exit. ext_082d0ab0's return (r6) carries the
    byte at +0x251 that gates 44da -> 44e4 vs 4870."""
    OBJ = S + 0x2000
    RET = S + 0x2800
    OFF = 0x100
    out = []
    seed = 12000

    def mk(dbyte, r6b=0, cm_extra=None, sd=None, extra=()):
        cm = {0x082D0AB0: [RET]}
        if cm_extra:
            cm.update(cm_extra)
        return _case(_regs(OBJ, 0, 0, 0),
                     seed=seed if sd is None else sd, call_model=cm,
                     scratch=scr_with(
                         H(OBJ - S, OFF),
                         B(OBJ - S + OFF + 4, dbyte),
                         B(RET - S + 0x251, r6b), *extra))

    for d in (0, 3, 7):                       # <= 7: exit
        out.append(mk(d)); seed += 1
    for d in range(8, 22):                    # TBH cases
        out.append(mk(d)); seed += 1
    for d in (0x16, 0x30, 0x3F):              # mid range: exit
        out.append(mk(d)); seed += 1
    for d in (0x42, 0x60, 0x86, 0x88, 0xFF):  # high non-special
        out.append(mk(d)); seed += 1
    for d in (0x40, 0x41, 0x87):              # deep path entries
        out.append(mk(d, 0)); seed += 1       # -> 44e4
        out.append(mk(d, 1)); seed += 1       # -> 4870
    # 44fe with ext_082d2fdc == 0 -> 4514
    out.append(mk(0x40, 0, {0x082D2FDC: [0]})); seed += 1
    # byte 16 (TBH idx 8 -> 4528, [RET+0x2ac] == 0 -> 453a):
    # ext_082d068c == 0 at 4564 -> 456c
    out.append(mk(16, 0, {0x082D068C: [0]})); seed += 1
    # byte 16: ext_082d17e0 == 0 at 45aa -> [r7+8] == 0 -> 45ba
    out.append(mk(16, 0, {0x082D17E0: [0]})); seed += 1
    # byte 17 (TBH idx 9 -> 475c) with [RET+0x2ac] != 0 -> 4762
    out.append(mk(17, 0, None, extra=[W(RET - S + 0x2AC, 1)])); seed += 1
    # byte 20 (TBH idx 12 -> 4678 -> 4684 -> 4690):
    # ext_082d17e0 == 0 at 46be -> 46c6
    out.append(mk(20, 0, {0x082D17E0: [0]})); seed += 1
    # 453a's gate byte at [0x14242DCC+0x81] is a seeded-window
    # byte; seeds 12949/16820 present it as 1 (and keep the
    # [sl+0x38] deref inside the image window) -> 4546, then
    # ext_0829b564 steers 455a.
    out.append(mk(16, 0, {0x0829B564: [0]}, sd=12949)); seed += 1
    out.append(mk(16, 0, {0x0829B564: [5]}, sd=16820)); seed += 1
    return out


# ------------------------------------------------------------ 081ca1ac
def cases_081ca1ac():
    """Soft-float double core: (r0,r1) and (r2,r3) are the two
    doubles (lo,hi). Structured bit patterns steer the sign,
    exponent-difference, special-value and normalisation
    regions."""
    out = []
    seed = 13000

    def dbl(hi, lo=0):
        return (lo, hi)

    def mk(a, b):
        return _case(_regs(a[0], a[1], b[0], b[1]), seed=seed,
                     scratch=scr_with())

    H = lambda e, m=0, s=0: (s << 31) | (e << 20) | m     # hi word
    pairs = [
        (dbl(H(0x3FF)), dbl(H(0x3FF, 0, 1))),            # A + (-A) = 0
        (dbl(H(0x3FF)), dbl(H(0x3FF))),                  # A == B
        (dbl(0), dbl(0)),                                # +0, +0 -> 3d0
        (dbl(H(0x7FE)), dbl(H(0x7FE))),                  # A == B huge
        (dbl(H(0x7FF)), dbl(H(0x7FF))),                  # Inf, Inf
        (dbl(H(0x3FF)), dbl(H(0x7FF))),                  # B = Inf
        (dbl(H(0x7FF)), dbl(H(0x3FF))),                  # A = Inf
        (dbl(0x80000000), dbl(H(0x7FF))),                # 3b2 zero-A
        (dbl(H(0x3FF)), dbl(H(0x3FF, 0x80000, 1))),      # B negative
        (dbl(H(0x3FF)), dbl(H(0x3D7))),                  # exp diff 40
        (dbl(H(0x3FF)), dbl(H(0x3E7))),                  # exp diff 24
        (dbl(H(0x3FF)), dbl(H(0x3C9))),                  # exp diff 54
        (dbl(H(0x3FF)), dbl(H(0x3C8))),                  # exp diff 55
        (dbl(H(0x3FF), 1), dbl(H(0x3FF, 0xFFFFF, 1), 0xFFFFFFFF)),
        (dbl(H(0x3FF)), dbl(H(0x3FF, 0xFFFFF, 1), 0xFFFFFFFE)),
        (dbl(H(0x010), 1), dbl(H(0x010, 0, 1), 0xFFFFFFFF)),
        (dbl(H(0x001)), dbl(H(0x001, 0, 1), 1)),         # denormal zone
        (dbl(H(0x7FE, 0xFFFFF), 0xFFFFFFFF),
         dbl(H(0x7FE, 0xFFFFF), 0xFFFFFFFF)),            # overflow pack
        (dbl(H(0x7FE)), dbl(H(0x7FE, 0, 1))),            # huge cancel
        (dbl(H(0x3FF, 0x80000)), dbl(H(0x3FF, 0x80000, 1))),
        (dbl(1), dbl(H(0x3FF))),                         # A denormal
        (dbl(H(0x3FF)), dbl(1)),                         # B denormal
        # tiny-result cancellations: the 2d0 normalisation loop
        # exits with the result hi word zero / small; the clz
        # sub-ranges at 2e4-302 steer 304/316/31a and the
        # denormal pack at 33c-348 steers 366/37e.
        (dbl(H(0x001), 0x80200000), dbl(H(0x001, 0, 1), 0x80000000)),
        (dbl(H(0x001), 0xFFE00000), dbl(H(0x001, 0, 1), 0x80000000)),
        (dbl(H(0x001), 0x00200000), dbl(H(0x001, 0, 1), 0x00000001)),
        (dbl(H(0x002), 0x80000000), dbl(H(0x002, 0, 1), 0x80000001)),
        (dbl(H(0x005), 0x00000001), dbl(H(0x004, 0, 1), 0x80000000)),
        (dbl(H(0x003), 0x12345678), dbl(H(0x003, 0, 1), 0x12345677)),
        (dbl(H(0x001), 0x00000000), dbl(H(0x001, 0, 1), 0x80000000)),
        (dbl(H(0x008), 0x40000000), dbl(H(0x008, 0, 1), 0x00000001)),
    ]
    for a, b in pairs:
        out.append(mk(a, b)); seed += 1
    return out


# ------------------------------------------------------------ 08275c98
def cases_08275c98():
    """Get-or-create: lookup ext_08281ef2 == 0, create via
    ext_08274f34 != 0, then two registration calls must return
    0; the created object's halfword at +0x14 is set to 5 by a
    callee write so the final check block (cee) runs."""
    KEY = S + 0x2000
    OBJ = S + 0x2800
    out = []
    seed = 14000

    def mk(cm):
        return _case(_regs(KEY, 0, 0, 0), seed=seed, call_model=cm,
                     scratch=scr_with())

    out.append(mk({0x08281EF2: [OBJ]})); seed += 1          # found
    out.append(mk({0x08281EF2: [0], 0x08274F34: [0]})); seed += 1
    out.append(mk({0x08281EF2: [0], 0x08274F34: [OBJ],
                   0x082953FC: [1]})); seed += 1             # -> ce4 != 5
    out.append(mk({0x08281EF2: [0], 0x08274F34: [OBJ],
                   0x082953FC: [{"writes": [(0, 0x14,
                                             struct.pack("<H", 5))],
                                 "ret": 0}],
                   0x08295434: [0]})); seed += 1             # cd4 cdc cee
    out.append(mk({0x08281EF2: [0], 0x08274F34: [OBJ],
                   0x082953FC: [0], 0x08295434: [7]})); seed += 1
    return out


# ------------------------------------------------------------ 0829598c
def cases_0829598c():
    """Packet check/update. a1 = packet: byte0 bit 7 enters the
    checksum loop over the (byte2 | byte3<<8) payload bytes;
    byte1 bits 4..6 and the checksum are compared against the
    a0 state bytes at +0xf/+0x10/+0x11."""
    ST = S + 0x2000
    PK = S + 0x2800
    out = []
    seed = 14100

    def mk(pk, st):
        return _case(_regs(ST, PK, 0, 0), seed=seed,
                     scratch=scr_with(
                         *[B(PK - S + k, v) for k, v in pk.items()],
                         *[B(ST - S + k, v) for k, v in st.items()]))

    # the length field (byte2 | byte3<<8) is the TOTAL packet
    # length: the checksum loop walks [a1+4, a1+len), so len < 4
    # with byte0 bit 7 set walks off the packet — len 4 is the
    # empty-payload case (checksum 0).
    # checksum path, empty payload, all state matching, +0x11 = 0
    out.append(mk({0: 0x80, 1: 0x00, 2: 0x04, 3: 0x00},
                  {0xF: 0x00, 0x10: 0x00, 0x11: 0x00})); seed += 1
    # same but +0x11 = 1 -> return 1 at 59fe
    out.append(mk({0: 0x80, 1: 0x00, 2: 0x04, 3: 0x00},
                  {0xF: 0x00, 0x10: 0x00, 0x11: 0x01})); seed += 1
    # checksum mismatch at +0x10 -> update path 59e2
    out.append(mk({0: 0x80, 1: 0x00, 2: 0x04, 3: 0x00},
                  {0xF: 0x00, 0x10: 0x05, 0x11: 0x00})); seed += 1
    # ubfx mismatch (byte1 bits 4..6 = 1 vs state 0) -> 59e2
    out.append(mk({0: 0x80, 1: 0x10, 2: 0x04, 3: 0x00},
                  {0xF: 0x00, 0x10: 0x00, 0x11: 0x00})); seed += 1
    # 4 payload bytes 1,2,3,4 -> checksum 4, matching state
    out.append(mk({0: 0x80, 1: 0x00, 2: 0x08, 3: 0x00,
                   4: 1, 5: 2, 6: 3, 7: 4},
                  {0xF: 0x00, 0x10: 0x04, 0x11: 0x00})); seed += 1
    # byte2 bit 1 set -> the 59ac buffer path (byte0 clear so
    # the run returns right after)
    out.append(mk({0: 0x00, 1: 0x00, 2: 0x02, 3: 0x00, 4: 9, 5: 9},
                  {0xF: 0x00, 0x10: 0x00, 0x11: 0x00})); seed += 1
    # length >= 0x400 -> 59ac as well
    out.append(mk({0: 0x00, 1: 0x00, 2: 0x00, 3: 0x04},
                  {0xF: 0x00, 0x10: 0x00, 0x11: 0x00})); seed += 1
    # byte0 bit 7 clear -> immediate return 1
    out.append(mk({0: 0x00, 1: 0x00, 2: 0x01, 3: 0x00},
                  {0xF: 0x00, 0x10: 0x00, 0x11: 0x00})); seed += 1
    return out


def cases_08205ce8():
    """0x08205ce8: two blocks miss. 0x08205d30 needs the head
    memcmp (ext_0820c214 over a1+0x54 vs a zero buffer) to
    return 0 and ext_081d7148 nonzero. 0x08205ec4 needs the
    two table scans to run out (all compares nonzero) and the
    second scan's compare at 0x08205eae to return 0: the c214
    call sequence is head(1) + 8 x (scan1 pair) = 17 nonzero,
    then 0."""
    OBJ = S + 0x2000
    OBJ2 = S + 0x2800
    out = []
    seed = 15000
    # 5d30: a1 zeroed, head compare modelled 0
    out.append(_case(_regs(OBJ, OBJ2, 0, 0), seed=seed,
                     call_model={0x0820C214: [0]},
                     scratch=scr_with()))
    seed += 1
    # 5ec4: key bytes at a0+1.., a1 byte+0x54 nonzero (head
    # compare nonzero), byte+0x83 bit 5 set; c214 sequence
    key = [B(OBJ - S + 1 + i, 0xA1 + i) for i in range(6)]
    base = [B(OBJ2 - S + 0x54, 0x77), B(OBJ2 - S + 0x83, 0x20)]
    for n in (17, 15, 19, 13):
        out.append(_case(_regs(OBJ, OBJ2, 0, 0), seed=seed,
                         call_model={0x0820C214: [1] * n + [0]},
                         scratch=scr_with(*(key + base))))
        seed += 1
    return out


def cases_081ce0e0():
    """0x081ce0e0: three seed-mined blocks. 0x081ce0fc needs
    the flag byte at 0x1420947d == 0 (seed 2245); 0x081ce140
    needs byte[0xa2040000] == ubfx(word[0xa2040200],24,6)
    (seed 2388); 0x081ce282 needs the counter byte at
    0x14209490 == 0x13 (seed 2071). Generic case shapes are
    re-seeded (the RAM windows are seeded per case index)."""
    gen = vdo.generic_cases(0x081CE0E0, 574)
    out = []
    for seed in (2388, 2071, 2245):
        for gi in range(12):
            g = gen[gi]
            out.append(_case(list(g["regs"]), seed=seed,
                             call_model=g["call_model"],
                             scratch=g["scratch_in"]))
    return out


def cases_082c68cc():
    """0x082c68cc: TBH on byte[a0] (0..5). Head gate: byte at
    [0x14242dcc+4] must be nonzero (poked). Case 3 needs
    ext_082d2ac4 -> 0 then -> record / -> 0; case 4 needs
    ext_082d261e nonzero; case 5 is unconditional."""
    OBJ = S + 0x2000
    REC = S + 0x3000
    out = []
    seed = 16000

    def mk(idx, cm):
        return _case(_regs(OBJ, 0, 0, 0), seed=seed, call_model=cm,
                     pokes={0x14242DCC + 4: b"\x01"},
                     scratch=scr_with(B(0x2000, idx),
                                      B(0x2001, 0x11),
                                      W(0x200C, REC),
                                      H(0x3000, 4)))

    out.append(mk(3, {0x082D2AC4: [0, REC]})); seed += 1
    out.append(mk(3, {0x082D2AC4: [0, 0]})); seed += 1
    out.append(mk(3, {0x082D2AC4: [REC]})); seed += 1
    out.append(mk(4, {0x082D261E: [REC]})); seed += 1
    out.append(mk(4, {0x082D261E: [0], 0x082D26D0: [0]})); seed += 1
    out.append(mk(4, {0x082D261E: [0]})); seed += 1
    out.append(mk(5, {})); seed += 1
    out.append(mk(0, {0x082D261E: [REC]})); seed += 1
    return out


def cases_08305498():
    """0x08305498: calendar decomposition. All object reads
    hit the head's a0 object (both callees at the head of the
    real function return their argument under the stub).
    0x08305530 needs [a0]==0, [a0+4]==year+0x76c (year=100),
    [a0+0x20] large. The month-rollover cluster behind
    0x08305634 is probed with small day counts and month
    indices at the boundary, plus negative time inputs."""
    OBJ = S + 0x2000
    ST = S + 0x2800
    out = []
    seed = 17000

    def mk(fields, r1val, cm=None):
        scr = [W(0x2000 + off, val) for off, val in fields.items()]
        scr.append(W(0x2800 + 0x3C, r1val))
        return _case(_regs(OBJ, 0, 0, 0), seed=seed,
                     pokes={0x14208D8C: struct.pack("<I", ST)},
                     call_model=cm or {}, scratch=scr_with(*scr))

    # Round 3 (from traced paths): the 64-bit compare at
    # 0x08305528 is (hi=[a0+4], lo=[a0]) vs (hi=[a0+0x24],
    # lo=[a0+0x20]); entry to 551a is forced via the
    # ext_0830679c != 0 arm at 554e. 5530: hi 0 < bound hi 1.
    out.append(mk({0x00: 0, 0x04: 0, 0x14: 100,
                   0x20: 0, 0x24: 1}, 0, {0x0830679C: [1]}))
    seed += 1
    # Rollover cluster: r1 = 3600 with [a0+8] = 0 drives the
    # hour field to -1 at 55c2 -> 5630 -> 5634; [a0+0xc] = 1
    # makes the day counter hit 0 -> 5652. Month index 0 ->
    # bmi -> 5664 (year 101: (100+0x76b)&3 != 0 -> 5682 ->
    # 5694); month index 3 -> 5658/565a; year 106 ->
    # (105+0x76b)&3 == 0, %100 != 0 -> 5676 -> 569c.
    for y, mi in ((101, 0), (101, 3), (106, 0), (102, 0),
                  (103, 0), (104, 0), (105, 0), (107, 0),
                  (108, 0)):
        out.append(mk({0x00: 0, 0x04: 0, 0x08: 0, 0x0C: 1,
                       0x10: mi, 0x14: y, 0x18: 5, 0x1C: 5,
                       0x20: 0, 0x24: 1, 0x28: 3600}, 3600,
                      {0x0830679C: [1]}))
        seed += 1
    return out


def cases_0827a380():
    """0x0827a380: linear search. ext_081fd9d0 takes an
    out-pointer (sp+4): it writes the table base there and
    returns the entry count. Model the write + count; table
    entries point at records whose halfword at +2 is compared
    against a0. Cases: empty table, miss, hit at index 1."""
    TAB = S + 0x2000
    R0 = S + 0x2800
    R1 = S + 0x2C00
    out = []
    seed = 18000

    def mk(n, hit_idx):
        scr = [W(0x2000, R0), W(0x2004, R1),
               H(0x2802, 0x1111), H(0x2C02, 0x2222)]
        if hit_idx is not None:
            scr.append(H((0x2802 if hit_idx == 0 else 0x2C02),
                         0x4242))
        return _case(_regs(0x4242, 0, 0, 0), seed=seed,
                     call_model={0x081FD9D0: [
                         {"writes": [(0, 0, struct.pack("<I", TAB))],
                          "ret": n}]},
                     scratch=scr_with(*scr))

    out.append(mk(0, None)); seed += 1
    out.append(mk(2, None)); seed += 1
    out.append(mk(2, 0)); seed += 1
    out.append(mk(2, 1)); seed += 1
    out.append(mk(1, None)); seed += 1
    return out


def cases_0828cd14():
    """0x0828cd14 (span 676): TBH on a0-1, 7 cases; a1 points
    at an object pointer (+0) and a record pointer (+8).
    Modelled from the block conditions: case 1 flag/epilogue
    paths via ext_08285efc / ext_0828cc18 (its compare
    constant is 0x03fffff2), case 3 via the ext_083064a6
    call sequence, case 4 via ext_0828cc18 == 0x03fffff2."""
    PTR = S + 0x2000
    OBJ = S + 0x2800
    REC = S + 0x3000
    out = []
    seed = 19000

    def mk(a0, flags, cm):
        return _case(_regs(a0, PTR, 0, 0), seed=seed, call_model=cm,
                     scratch=scr_with(W(0x2000, OBJ), W(0x2008, REC),
                                      W(0x2830, flags), H(0x3006, 2)))

    out.append(mk(2, 0x10, {0x08285EFC: [1], 0x0828CC18: [0]}))
    seed += 1
    out.append(mk(2, 0x10, {0x08285EFC: [1],
                            0x0828CC18: [0x03FFFFF2]}))
    seed += 1
    out.append(mk(4, 0, {0x083064A6: [0, 0, 1]})); seed += 1
    out.append(mk(4, 0, {0x083064A6: [0, 0, 0, 1]})); seed += 1
    out.append(mk(4, 0, {0x083064A6: [0, 0, 0, 0, 1]})); seed += 1
    out.append(mk(5, 0, {0x0828CC18: [0x03FFFFF2]})); seed += 1
    out.append(mk(6, 0, {0x08285900: [0]})); seed += 1
    out.append(mk(6, 0, {0x08285900: [OBJ]})); seed += 1
    out.append(mk(7, 0, {})); seed += 1
    out.append(mk(1, 0, {})); seed += 1
    out.append(mk(3, 0, {})); seed += 1
    return out


BUILDERS = {"0x0828a3dc": cases_0828a3dc,
            "0x08252600": cases_08252600,
            "0x082d447c": cases_082d447c,
            "0x081ca1ac": cases_081ca1ac,
            "0x08275c98": cases_08275c98,
            "0x0829598c": cases_0829598c,
            "0x08205ce8": cases_08205ce8,
            "0x081ce0e0": cases_081ce0e0,
            "0x082c68cc": cases_082c68cc,
            "0x08305498": cases_08305498,
            "0x0827a380": cases_0827a380,
            "0x0828cd14": cases_0828cd14}

# Records whose generic corpora legitimately walk long inputs
# (here: a checksum loop over a seeded packet of up to 64 KB)
# need a higher insn cap; the 300k failures were cap artefacts,
# re-proven at the cap below (DP's standing note).
CAPS = {"0x0829598c": 3000000}

SPAN = {"0x0828a3dc": 2256, "0x08252600": 2668, "0x082d447c": 1018,
        "0x081ca1ac": 632, "0x08282898": 20, "0x08282c98": 28,
        "0x0828331c": 4, "0x08275c98": 106, "0x0829598c": 118,
        "0x0828cd14": 676, "0x08205ce8": 558, "0x081ce0e0": 574,
        "0x082c68cc": 562, "0x08305498": 520, "0x0827a380": 44}


def run_unit(addr_s, bespoke=True, std=True):
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
    addr = int(addr_s, 16)
    span = SPAN[addr_s]
    orig = IMG[addr - cprobe.FLASH_OF_RAW0:
               addr - cprobe.FLASH_OF_RAW0 + span]
    gdp.gen(addr, span)
    cand = vdn.build_cand(
        f"func_{addr:08x}", f"cwork/dp/func_{addr:08x}__{addr:08x}.c",
        addr, span, False)
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    fn = gen_band.Func(addr, span, md)
    out = {"address": addr_s, "span": span}
    hit = set()
    if std:
        verdict, detail = ae2.semantic_check_vma(
            orig, cand, addr, cases=128, returns_value=True)
        out["std"] = verdict
        shit, comp = vdn.std_coverage_hit(fn, orig)
        hit |= shit
        out["std_completed"] = comp
    cap = CAPS.get(addr_s, 300000)
    for name, cases in (("gen", vdo.generic_cases(addr, span)),
                        ("gen2", vdo.generic_cases2(addr, span))):
        comp, fail, h = vdp.directed_run_cap(orig, cand, addr, cases,
                                             cap=cap)
        out[name] = {"compared": comp, "fail": fail}
        hit |= h
        if fail:
            break
    if bespoke and addr_s in BUILDERS and \
            out.get("gen", {}).get("fail") is None and \
            out.get("gen2", {}).get("fail") is None:
        comp, fail, h = vdp.directed_run_cap(
            orig, cand, addr, BUILDERS[addr_s](), cap=cap)
        out["bespoke"] = {"compared": comp, "fail": fail}
        hit |= h
    covered, uncovered = vdn.blocks_of(fn, hit)
    out["blocks"] = f"{len(covered)}/{len(fn.blocks)}"
    out["uncovered"] = [f"0x{b:08x}" for b in uncovered]
    print(json.dumps(out))
    return out


if __name__ == "__main__":
    if sys.argv[1] == "run":
        run_unit(sys.argv[2],
                 bespoke="--no-bespoke" not in sys.argv)
