#!/usr/bin/env python3
"""verify_dw — Task DW bespoke corpora + cap-raised standard runs.

Item 1: cap-raised standard-corpus verdicts (ae2.semantic_check_vma
grew a cap parameter, default unchanged at 40000; records whose
originals complete but whose candidates need more than 40k insns
on long-walk cases are re-verdicted at STD_CAPS with the identical
case set and comparison). Items 2/4: coverage-partial steering
remainder — per-record bespoke corpora at DQ/DR depth, every
promotion individually verified by a run of this tool.

Modes: run <addr> [--no-bespoke] [--std-cap N]
Output: adjudication-dw.json (incremental, one entry per run).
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
LED = json.loads((DECOMP / "ledger.json").read_text())
OUT = DECOMP / "cwork/adjudication-dw.json"


def pool(addr):
    return struct.unpack("<I", IMG[addr - cprobe.FLASH_OF_RAW0:
                                   addr - cprobe.FLASH_OF_RAW0 + 4])[0]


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


def cases_081ce0e0():
    """0x081ce0e0 (span 574): DR reached 25/27. The last two
    blocks fall to deterministic pokes:
    - 0x081ce140: at 12e, ubfx(word[0xa2040200],24,6) is compared
      with byte[pool_r5] and ubfx(...,16,5) with byte[pool_r4].
      The A204 word is a demand-page seeded value (computable
      per case seed); the two state bytes sit in the seeded RAM
      window and are poked to the ubfx values.
    - 0x081ce282: at 224/264 the ext_0830a320 return must equal
      word[sb] on both compares (poke word[sb] = K, model the
      callee to K), the loop counter r4 is 0 on the first
      iteration, and the counter byte at pool_264+0 must be
      0x13 so +1 hits the 0x14 compare at 27e. The A204 word's
      bit 0 must be 1 (seed chosen accordingly) for the 19e
      path."""
    import struct as _st
    flag1 = pool(0x081CE320)      # byte: entry gate (!= 0)
    st5 = pool(0x081CE324)        # byte compared vs ubfx24
    st4 = pool(0x081CE328)        # byte compared vs ubfx16
    flag2 = pool(0x081CE32C)      # byte: init-block gate
    sb1 = pool(0x081CE33C)        # word compared vs callee ret
    sb2 = pool(0x081CE330)        # same word, second read
    cnt = pool(0x081CE36C)        # counter byte ptr
    assert pool(0x081CE34C) == 0xA2040000, hex(pool(0x081CE34C))
    out = []
    # case A -> 0x081ce140 (both ubfx compares equal)
    seed = 31001
    page = ae2._seeded_page(0xA2040000, seed)
    w = _st.unpack("<I", page[0x200:0x204])[0]
    pokes = {flag1: b"\x01", flag2: b"\x01",
             st5: bytes([(w >> 24) & 0x3F]),
             st4: bytes([(w >> 16) & 0x1F])}
    out.append(_case(_regs(S + 0x2000, S + 0x2800, 0, 0),
                     seed=seed, pokes=pokes))
    # case B -> 0x081ce282 (callee ret == word[sb]; counter 0x13)
    seed = 31002
    while True:
        page = ae2._seeded_page(0xA2040000, seed)
        w = _st.unpack("<I", page[0x200:0x204])[0]
        if w & 1:
            break
        seed += 1
    K = 0x1000
    pokes = {flag1: b"\x01", flag2: b"\x01",
             st5: bytes([((w >> 24) & 0x3F) ^ 0xFF]),
             sb1: _st.pack("<I", K), sb2: _st.pack("<I", K),
             cnt: b"\x13"}
    out.append(_case(_regs(S + 0x2000, S + 0x2800, 0, 0),
                     seed=seed, pokes=pokes,
                     call_model={0x0830A320: [K]}))
    return out


def cases_08263328():
    """0x08263328 (span 582): the two uncovered blocks sit on
    the a2 == 0 / a3 == 0 path: ext_08205bac -> 0 makes the
    count byte 0 (the 33d4/337a route, sb == 0), the range
    checks pass with a0 == a1 == 0x20, cbz r6 (a2) -> 342a,
    a3 == 0 falls into 42e; ext_082630ac -> 0 falls into 43c."""
    return [_case(_regs(0x20, 0x20, 0, 0), seed=32001,
                  call_model={0x08205BAC: [0], 0x08309830: [0],
                              0x082630AC: [0]})]


def cases_082914c8():
    """0x082914c8 (span 268): CP's 'provenance unk' edge at
    0x08291508 is a constructed object: a1 -> {byte0 = 4,
    word+4, word+8 = BUF}; BUF carries hw+6 = K (offset),
    hw+4 = L (limit) and the tag byte at BUF+K (bits 2..3
    clear). The case matrix walks every downstream block:
    L == K (1526/1528), L-K == 2 (1538), L-K > 2 with the
    hw[BUF+K+1] != 0xe11 arm (1540 -> 1550 -> 1564), == 0xe11
    with L-K == 3 (154c fall-through) and L-K == 4 (154c ->
    1596), tag bit 1 clear (-> 15c6 -> 15a8) and set
    (-> 159e, callee 0 and nonzero -> 15a8 / 15bc)."""
    HDR = S + 0x2000
    BUF = S + 0x2800
    BUF2 = S + 0x3000
    BUF3 = S + 0x3400
    OBJ = S + 0x3800
    out = []
    seed = 33001

    def mk(K, L, tag, hw11=0, cm=None):
        scr = [W(HDR - S + 8, BUF), B(HDR - S, 4),
               H(BUF - S + 4, L), H(BUF - S + 6, K),
               B(BUF - S + K, tag),
               H(BUF - S + K + 1, hw11)]
        return _case(_regs(OBJ, HDR, 0, 0), seed=seed,
                     call_model=cm, scratch=scr_with(*scr))

    # K must be >= 8: the hw[BUF+K+1] halfword spans
    # BUF+K+1..BUF+K+2 and would clobber the K field at BUF+6
    # for small K (found by DW tracing: K=4 corrupted itself).
    out.append(mk(8, 8, 0)); seed += 1                    # 151e 1526 1528
    out.append(mk(16, 22, 0, cm={0x0827BCEC: [BUF2]})); seed += 1
    # 1530 153c 1540 1550 1564
    out.append(mk(16, 18, 0)); seed += 1                  # 1538 1528
    out.append(mk(16, 20, 0, hw11=0xE11)); seed += 1     # 154c 1596 15c6 15a8
    out.append(mk(16, 20, 2, hw11=0xE11,
                  cm={0x08291A60: [BUF3]})); seed += 1   # 159e 15a8
    out.append(mk(16, 20, 2, hw11=0xE11,
                  cm={0x08291A60: [0]})); seed += 1      # 159e 15bc
    out.append(mk(16, 19, 0, hw11=0xE11,
                  cm={0x0827BCEC: [BUF2]})); seed += 1   # 154c fall -> 1550 1564
    return out


def cases_08296038():
    """0x08296038 (span 294): global state struct at
    0x1424193c (r6). byte[r6+8] is the entry gate; a0's hw at
    +0x14 selects the 0x8000/0xc000 arm vs the 6150 arm; the
    lookup (ext_08281ef2) / create (ext_082953b0) results and
    byte[r6+8]'s 0x10/0x40 bits steer the rest."""
    G = 0x1424193C
    OBJ = S + 0x2000          # a0
    FND = S + 0x2800          # lookup/create result
    OUT = S + 0x3000
    out = []
    seed = 34001

    def mk(hw14, a1, cm, g8=1, g4=0, g10=0, fnd_d=0):
        base = {0x08281EF2: [FND], 0x082953B0: [FND],
                0x082953FC: [0]}
        base.update(cm or {})
        return _case(_regs(OBJ, a1, 0, 0), seed=seed,
                     call_model=base,
                     pokes={G + 8: bytes([g8]),
                            G + 4: struct.pack("<I", g4),
                            G + 0x10: bytes([g10])},
                     scratch=scr_with(H(OBJ - S + 0x14, hw14),
                                      W(FND - S + 4, OUT),
                                      B(FND - S + 0xD, fnd_d)))

    # 6150 arm: hw14 other; lookup found; r8 = 1 loop; the
    # 60aa cleanup with word[r6+4] != 0 and byte[r6+0x10] == 1
    out.append(mk(0x4000, 0, {}, g4=OUT, g10=1)); seed += 1
    # 6150 arm with word[r6+4] == 0, byte[r6+0x10] != 1
    out.append(mk(0x4000, 0, {})); seed += 1
    # 6086 arm, a1 == 0, lookup miss -> create -> 6108 zero ->
    # 6110: byte[r6+8] = 1 (no 0x10, != 0x40) -> 612a -> 608a
    out.append(mk(0x8000, 0, {0x08281EF2: [0]})); seed += 1
    # byte[r6+8] = 0x10 (bit 0x10 set) -> 6118 directly,
    # byte[FND+0xd] == 0 -> 611e (DW fix: the 612a compare is
    # against exactly 0x40, so 0x41 never reached 612e)
    out.append(mk(0x8000, 0, {0x08281EF2: [0]}, g8=0x10)); seed += 1
    # byte[r6+8] == 0x40 exactly -> 612e; hw14 == 0xa000 ->
    # 6136 -> 613c, byte d == 1 -> 6142
    out.append(mk(0xA000, 0, {0x08281EF2: [0]}, g8=0x40,
                  fnd_d=1)); seed += 1
    # create returns 0 -> 60dc error-log arm
    out.append(mk(0x8000, 0, {0x08281EF2: [0],
                              0x082953B0: [0]})); seed += 1
    # 6086 arm, a1 != 0 -> 6088 (r4 = 0) -> loop exit
    out.append(mk(0xC000, S + 0x3800, {})); seed += 1
    # 6108 with ext_082953fc != 0 -> 6118, byte d != 0 -> 608a
    out.append(mk(0x8000, 0, {0x08281EF2: [0], 0x082953FC: [7]},
                  fnd_d=3)); seed += 1
    return out


def cases_0827e8c8():
    """0x0827e8c8 (span 330): global struct at 0x14241518
    (r8); word[r8+0x34] is the object (poked to scratch),
    word[r8+0x2c] an alternate pointer; a0 is a message type
    compared against 0x18000006..0x1800000a; a1 the output
    buffer. ext_081fd750/730 model the object lookup."""
    G = 0x14241518
    OBJ = S + 0x2000
    BUF = S + 0x2800
    SRC = S + 0x3000
    out = []
    seed = 35001

    def mk(t, cm=None, g2c=0, g20=0, o74=0, hw4=0, b1=None):
        base = {0x081FD750: [0], 0x081FD730: [0]}
        base.update(cm or {})
        scr = [H(OBJ - S + 4, hw4), W(OBJ - S + 8, SRC),
               B(OBJ - S + 0x74, o74)]
        if b1 is not None:
            scr.append(B(BUF - S + 1, b1))
        return _case(_regs(t, BUF, 0, 0), seed=seed,
                     call_model=base,
                     pokes={G + 0x34: struct.pack("<I", OBJ),
                            G + 0x2C: struct.pack("<I", g2c),
                            G + 0x20: bytes([g20])},
                     scratch=scr_with(*scr))

    for t in (0x18000006, 0x18000007, 0x18000008, 0x1800000A,
              0x18000055):
        out.append(mk(t)); seed += 1
    # type 9, byte[obj+0x74] == 0 -> 9cc; byte[a1+1] > 1 -> 9e0
    # (the seeded byte happened to be <= 1, exiting at 9c2)
    out.append(mk(0x18000009, b1=5)); seed += 1
    # type 9, byte[obj+0x74] != 0, byte[r8+0x20] == 4,
    # ext_081fd9f8 != 0 -> 9b4/9b8/9c0
    out.append(mk(0x18000009, cm={0x081FD9F8: [1]}, g20=4,
                  o74=1)); seed += 1
    # type 9, byte[obj+0x74] != 0, byte[r8+0x20] != 4 -> 9c6
    out.append(mk(0x18000009, g20=2, o74=1)); seed += 1
    # word[r8+0x2c] != 0 path (906/90c) with type 6
    out.append(mk(0x18000006, g2c=SRC)); seed += 1
    # ext_081fd750 nonzero -> straight to 91a, type 7
    out.append(mk(0x18000007, cm={0x081FD750: [SRC]})); seed += 1
    return out


vdr = _load("verify_dr", "verify_dr.py")


def cases_081ce0e0_full():
    # DR's seed-mined corpus (25/27) + DW's two poke cases.
    return vdr.BUILDERS["0x081ce0e0"]() + cases_081ce0e0()


def cases_0822b20c():
    """AT-command parser (DR: 47/59). Steering from the listing:
    the head checks read the string at a0 (strlen via ext_081cb184
    modelled per case); '#' at [2] routes to the ext_0822afba call
    (modelled index 3), whose result indexes the byte examined at
    0x0822b300: '?' -> 310/31a value class, '=' -> 358 sub-checks.
    The command-table loop (342+) reads its count from
    word[0x142353B0] (pool sl) and its 8-byte slots from
    0x14235310 (pool sb): slot = {entry_ptr, fp}; the entry's
    +4 word doubles as the 3e8 callback pointer, so it is an
    in-image stub address (the inner scan matches at index 0,
    so the 'count' never iterates past the first sub-entry)."""
    import ae2_probe
    cases = []
    seed = 36001

    def base(s, extra_cm=None, pokes=None):
        cm = {0x081CB184: [len(s)], 0x0822AFBA: [3],
              0x0822AE5C: [0]}
        if extra_cm:
            cm.update(extra_cm)
        return _case(_regs(S, 0, 0, 0), seed=seed,
                     call_model=cm, pokes=pokes,
                     scratch=scr_with(*[B(i, b) for i, b
                                        in enumerate(s)]))

    cases.append(base(b"AT\r")); seed += 1          # 258 head check
    # Every successful '#' parse reaches the command-table loop
    # (r4 == 0 at 33e), so all '#' cases carry the table pokes:
    # count word[0x142353B0] = 1; slot at 0x14235310 =
    # {entry_ptr, fp = 1}; the afba out-params at [sp+0x20] /
    # [sp+0x24] are unwritten by the stub model, hence 0, so the
    # entry's +8/+0xc match fields are 0; entry+4 doubles as the
    # 3e8 callback (an in-image stub address).
    entry = S + 0x2000
    pokes = {0x142353B0: (1).to_bytes(4, "little"),
             0x14235310: entry.to_bytes(4, "little"),
             0x14235314: (1).to_bytes(4, "little"),
             entry + 4: (0x08309261).to_bytes(4, "little"),
             entry + 8: (0).to_bytes(4, "little"),
             entry + 12: (0).to_bytes(4, "little")}
    cases.append(base(b"AT#?\x09", {0x08306434: [0]}, pokes))
    seed += 1                                       # 310, 31a + 440 + 3e8
    cases.append(base(b"AT#?\x09", {0x08306434: [5]}, pokes))
    seed += 1                                       # 310, 31a + 3e6
    cases.append(base(b"AT#=X", None, pokes)); seed += 1   # 358, 392
    cases.append(base(b"AT#=?\x20", None, pokes)); seed += 1  # 362, 398
    cases.append(base(b"AT#=?\x09", None, pokes)); seed += 1  # 362, 36c
    return cases


BUILDERS = {"0x081ce0e0": cases_081ce0e0_full,
            "0x08263328": cases_08263328,
            "0x082914c8": cases_082914c8,
            "0x08296038": cases_08296038,
            "0x0827e8c8": cases_0827e8c8,
            "0x0822b20c": cases_0822b20c,
            "0x0829598c": lambda: vdr.BUILDERS["0x0829598c"]()}

# Directed-run insn caps (default 300k, DP standing rule).
CAPS = {"0x0829598c": 3000000}

# Standard-corpus caps for the cap-raised re-verdicts (item 1).
STD_CAPS = {"0x0829598c": 3000000, "0x0822b20c": 3000000}

# Adjudication spans where the ledger extent is not the true
# extent (programme extent rule; filled per record as proven).
SPAN = {}

# Multi-entry candidates (item 3): descent floor below the entry
# for tail-branch wrapper clusters; the span reaches the end of
# the cluster's reachable region.
LO = {}
# Divider cluster (soft-float double core): the shared body at
# 0x081ca2e4 is a mid-body label of the main entry 0x081ca1ac;
# the wrappers preset r4/r5 (and r0/r1) and tail-branch back
# into it. Cluster range [0x081ca1ac, 0x081ca4aa).
for _a in ("0x081ca424", "0x081ca42e", "0x081ca444", "0x081ca44e",
           "0x081ca468"):
    LO[_a] = 0x081CA1AC
SPAN.update({"0x081ca424": 0x286, "0x081ca42e": 0x27C,
             "0x081ca444": 0x266, "0x081ca44e": 0x25C,
             "0x081ca468": 0x242})


def span_of(addr_s):
    if addr_s in SPAN:
        return SPAN[addr_s]
    return LED[addr_s]["size"]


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
    out = {"address": addr_s, "span": span}
    hit = set()
    scap = std_cap if std_cap is not None else STD_CAPS.get(addr_s, 40000)
    verdict, detail = ae2.semantic_check_vma(
        orig, cand, addr, cases=128, returns_value=True, cap=scap,
        lo=lo)
    out["std"] = verdict
    out["std_detail"] = detail
    out["std_cap"] = scap
    shit, comp = vdn.std_coverage_hit(fn, orig)
    hit |= shit
    out["std_completed"] = comp
    cap = CAPS.get(addr_s, 300000)
    for name, cases in (("gen", vdo.generic_cases(addr, span)),
                        ("gen2", vdo.generic_cases2(addr, span))):
        comp, fail, h = vdp.directed_run_cap(orig, cand, addr, cases,
                                             cap=cap, lo=lo)
        out[name] = {"compared": comp, "fail": fail}
        hit |= h
        if fail:
            break
    if bespoke and addr_s in BUILDERS and \
            out.get("gen", {}).get("fail") is None and \
            out.get("gen2", {}).get("fail") is None:
        comp, fail, h = vdp.directed_run_cap(
            orig, cand, addr, BUILDERS[addr_s](), cap=cap, lo=lo)
        out["bespoke"] = {"compared": comp, "fail": fail}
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


if __name__ == "__main__":
    if sys.argv[1] == "run":
        sc = None
        if "--std-cap" in sys.argv:
            sc = int(sys.argv[sys.argv.index("--std-cap") + 1])
        run_unit(sys.argv[2], bespoke="--no-bespoke" not in sys.argv,
                 std_cap=sc)
