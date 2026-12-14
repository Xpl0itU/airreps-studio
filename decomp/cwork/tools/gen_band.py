#!/usr/bin/env python3
"""gen_band — C candidate generator for the 32-127 B band (Task AR).

Extends the AE2 bulk generator to the shapes this band actually
contains (the ledger's 170 byte-identical functions of 32-127 B are
NOT leaves in the main: 152 carry calls, most have frames, loops
and IT blocks — see RESULTS-TRANCHE2.md). Two rendering backends
over one recursive-descent CFG translation:

  nat — natural-expression C for simple schemas (linear block
        sequences with calls/stores, guard branches to the exit,
        one if/else diamond). This is the byte-tier candidate.
  sim — register-file simulation C: r0-r12/lr as locals, CPSR
        flags as locals, basic blocks as goto labels, frame slots
        in a local array. Faithful by construction; this is the
        semantic-tier candidate for everything else.

The generator only AUTHORS candidates; conversion happens solely
through the ae2_probe proof ladder. Functions whose shapes fall
outside both backends are reported as skipped with a reason.

Usage: gen_band.py [--out-dir cwork/band] [--manifest-prefix band]
Run with the decomp-tools venv python (capstone lives there).
"""
import argparse
import json
import struct
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
IMAGE = Path.home() / "workspace/airreps/firmware/unpacked_V310.1.865.10_fota.bin.raw"
FLASH_OF_RAW0 = 0x08122000

CC = {1: "eq", 2: "ne", 3: "cs", 4: "cc", 5: "mi", 6: "pl", 7: "vs",
      8: "vc", 9: "hi", 10: "ls", 11: "ge", 12: "lt", 13: "gt",
      14: "le", 15: "al"}
LOADS = {"ldr": ("uint32_t", 4, None), "ldrb": ("uint8_t", 1, None),
         "ldrh": ("uint16_t", 2, None), "ldrsb": ("int8_t", 1, "s"),
         "ldrsh": ("int16_t", 2, "s")}
STORES = {"str": "uint32_t", "strb": "uint8_t", "strh": "uint16_t"}
BRANCHES = {"b", "beq", "bne", "bcs", "bhs", "bcc", "blo", "bmi",
            "bpl", "bvs", "bvc", "bhi", "bls", "bge", "blt", "bgt",
            "ble"}


def mnorm(i):
    """Mnemonic without the wide-encoding suffix. Capstone renders
    wide conditional branches as e.g. 'bne.w', which is not in
    BRANCHES — before Task CN that silently truncated the CFG at
    every wide branch (fall-through only) and made the SIM backend
    refuse the function as an unknown ALU op."""
    return i.mnemonic.replace(".w", "")


def parse_tbb_table(read_at, addr, mnemonic, lo, hi):
    """Targets of a TBB/TBH jump table at addr (table base is the
    PC value addr+4; target = base + 2*entry). read_at(a, n)
    returns image bytes. Entries are read while the table position
    is below every target seen so far (case bodies follow the
    table) and each target lies inside [lo, hi); a zero entry or an
    out-of-extent target ends the table. Returns [targets]."""
    base = addr + 4
    step = 1 if mnemonic == "tbb" else 2
    targets = []
    pos = base
    while pos < hi and (not targets or pos < min(targets)):
        raw = read_at(pos, step)
        if len(raw) < step:
            break
        entry = raw[0] if step == 1 else raw[0] | (raw[1] << 8)
        if entry == 0:
            break
        t = base + 2 * entry
        if not (lo <= t < hi):
            break
        targets.append(t)
        pos += step
    return targets


class Unsupported(Exception):
    pass


def img_bytes(addr, n):
    img = IMAGE.read_bytes()
    off = addr - FLASH_OF_RAW0
    return img[off:off + n]


def pool_word(addr):
    return struct.unpack("<I", img_bytes(addr, 4))[0]


# ---------------------------------------------------------------- CFG build

class Func:
    def __init__(self, addr, size, md):
        self.addr = addr
        self.size = size
        self.end = addr + size
        self.insns = {}          # addr -> insn
        self.eff_cc = {}         # addr -> effective condition (IT arms)
        self.it_last = set()     # addrs of last arm of an IT block
        self.blocks = {}         # start addr -> [insn]
        self.tbb_tables = {}     # tbb/tbh addr -> [case targets]
        self._decode(md)
        self._apply_it_conditions()
        self._split_blocks()
        self.ext_calls = set()   # addresses called via bl/blx-imm
        for i in self.insns.values():
            if i.mnemonic in ("bl", "blx") and i.operands and \
                    i.operands[-1].type == 2:  # IMM
                self.ext_calls.add(i.operands[-1].imm & ~1)

    def _decode(self, md):
        """Recursive-descent disassembly: follow control flow only,
        so literal pools inside the span are never decoded as code."""
        work = [self.addr]
        seen = set()
        while work:
            a = work.pop()
            it_arms = 0  # predicated arms remaining (Task CN)
            while self.addr <= a < self.end and a not in seen:
                got = list(md.disasm(img_bytes(a, min(4, self.end - a))
                                     if False else
                                     img_bytes(a, self.end - a), a, count=1))
                if not got:
                    raise Unsupported(f"undecodable at 0x{a:08x}")
                i = got[0]
                seen.add(a)
                self.insns[a] = i
                nxt = a + i.size
                m = base_mnemonic(i)
                # Task CN: a predicated return (pop {pc} / bx / ldr
                # pc inside an IT block) falls through when its
                # condition is false; truncating the descent there
                # silently dropped the rest of the function from
                # the CFG (soft-float unit, 0x08006ba8).
                predicated = it_arms > 0
                if mnorm(i) in self._IT_MNS:
                    it_arms = len(mnorm(i)) - 1
                elif it_arms:
                    it_arms -= 1
                if mnorm(i) in ("tbb", "tbh"):
                    targets = parse_tbb_table(
                        img_bytes, a, mnorm(i), self.addr, self.end)
                    if not targets:
                        raise Unsupported(
                            f"tbb/tbh table unparseable at 0x{a:08x}")
                    self.tbb_tables[a] = targets
                    work.extend(targets)
                    break  # table bytes follow; no fall-through
                if m == "b" or mnorm(i) in BRANCHES:
                    t = i.operands[-1].imm
                    if self.addr <= t < self.end:
                        work.append(t)
                    if i.cc == 15 or m == "b" and i.cc == 15:
                        break  # unconditional: no fall-through
                    a = nxt
                    continue
                if mnorm(i) in ("cbz", "cbnz"):
                    t = i.operands[-1].imm
                    if self.addr <= t < self.end:
                        work.append(t)
                    a = nxt
                    continue
                if mnorm(i) == "bx" or \
                        (base_mnemonic(i) == "pop" and has_pc(i)) or \
                        is_load_pc(i):
                    if predicated:
                        a = nxt
                        continue
                    break
                a = nxt

    # capstone only propagates IT conditions when disassembling a
    # stream; this decoder works one instruction at a time, so the
    # arm instructions arrive with cc=AL and the bare mnemonic.
    # Reconstruct the IT state machine over the decoded map and
    # write each arm's effective condition back into its .cc —
    # every consumer (wrap, branch, delta tracking) keys off .cc.
    _IT_MNS = ("it", "itt", "ite", "ittt", "itte", "itet", "itttt",
               "ittte", "itete", "ittee", "ittet", "ittee")

    def _apply_it_conditions(self):
        # NOTE: capstone Insn.cc assignments do not stick (the
        # property re-reads the detail struct), so effective
        # conditions live in this side table; every consumer must
        # use cc_of() rather than insn.cc.
        pending = []
        expect = None
        for a in sorted(self.insns):
            i = self.insns[a]
            if pending and a == expect:
                self.eff_cc[a] = pending.pop(0)
                if not pending:
                    self.it_last.add(a)
            else:
                pending = []
            m = i.mnemonic.replace(".w", "")
            if m in self._IT_MNS:
                cond = i.cc
                if 1 <= cond <= 14:
                    inv = cond + 1 if cond % 2 == 1 else cond - 1
                else:
                    inv = cond
                pending = [cond] + [cond if ch == "t" else inv
                                    for ch in m[2:]]
            expect = a + i.size

    def cc_of(self, i):
        return self.eff_cc.get(i.address, i.cc)

    def _split_blocks(self):
        leaders = {self.addr}
        for a, i in self.insns.items():
            m = base_mnemonic(i)
            if mnorm(i) in ("tbb", "tbh"):
                for t in self.tbb_tables.get(a, []):
                    if t in self.insns:
                        leaders.add(t)
                continue
            if m == "b" or mnorm(i) in BRANCHES or \
                    mnorm(i) in ("cbz", "cbnz"):
                t = i.operands[-1].imm
                if t in self.insns:
                    leaders.add(t)
                if a + i.size in self.insns:
                    leaders.add(a + i.size)
            if mnorm(i) == "bx" or (base_mnemonic(i) == "pop"
                                      and has_pc(i)) or is_load_pc(i):
                if a + i.size in self.insns:
                    leaders.add(a + i.size)
        for start in sorted(leaders):
            blk = []
            a = start
            while a in self.insns:
                blk.append(self.insns[a])
                a += self.insns[a].size
                if a in leaders:
                    break
            self.blocks[start] = blk

    def successors(self, blk):
        last = blk[-1]
        m = base_mnemonic(last)
        out = []
        fall = last.address + last.size
        if mnorm(last) in ("tbb", "tbh"):
            out.extend(t for t in self.tbb_tables.get(last.address, [])
                       if t in self.blocks)
        elif m == "b" or mnorm(last) in BRANCHES:
            t = last.operands[-1].imm
            if t in self.blocks:
                out.append(t)
            if self.cc_of(last) != 15 and fall in self.blocks:
                out.append(fall)
        elif mnorm(last) in ("cbz", "cbnz"):
            t = last.operands[-1].imm
            if t in self.blocks:
                out.append(t)
            if fall in self.blocks:
                out.append(fall)
        elif mnorm(last) == "bx" or (base_mnemonic(last) == "pop"
                                       and has_pc(last)) or \
                is_load_pc(last):
            if self.cc_of(last) not in (0, 15) and fall in self.blocks:
                out.append(fall)
        else:
            if fall in self.blocks:
                out.append(fall)
        return out


_ALU_STEMS = ("mov", "add", "sub", "ldr", "str", "ldrb", "strb",
              "ldrh", "strh", "mul", "and", "orr", "eor", "bic",
              "lsl", "lsr", "asr", "cmp", "ldrsb", "ldrsh", "uxtb",
              "uxth", "sxtb", "sxth", "mvn", "adc", "sbc", "rsb",
              # Task CN: stems that carry condition / flag suffixes
              # in the soft-float and wide-branch populations
              "cmn", "tst", "teq", "push", "pop", "mla", "mls",
              "sdiv", "udiv", "clz", "rev", "rev16", "bfi", "bfc",
              "ubfx", "sbfx", "movw", "movt", "adr", "rrx", "ldrd",
              "strd", "ldm", "stm", "ror", "uxtab", "uxtah",
              "sxtab", "sxtah")


def base_mnemonic(i):
    m = i.mnemonic.replace(".w", "")
    if m in ("addw", "subw"):
        return m
    for cc in ("eq", "ne", "cs", "hs", "cc", "lo", "mi", "pl", "vs",
               "vc", "hi", "ls", "ge", "lt", "gt", "le"):
        if m.endswith(cc) and len(m) > len(cc):
            stem = m[:-len(cc)]
            if stem in _ALU_STEMS:
                return stem
            # flag-setting 's' before the condition (mvnsne,
            # orrsne, lsrseq, ... — Task CN)
            if stem.endswith("s") and stem[:-1] in _ALU_STEMS:
                return stem[:-1]
    # flag-setting 's' suffix on ALU stems (movs, adds, ands, ...)
    if m.endswith("s") and m[:-1] in _ALU_STEMS:
        return m[:-1]
    return m


def is_load_pc(i):
    if base_mnemonic(i) not in LOADS and base_mnemonic(i) != "ldrd":
        return False
    return i.operands and reg_idx(i, i.operands[0]) == 15


def has_pc(i):
    from capstone.arm import ARM_OP_REG
    return any(o.type == ARM_OP_REG and i.reg_name(o.reg) == "pc"
               for o in i.operands)


_REG_ALIASES = {"sb": 9, "sl": 10, "fp": 11, "ip": 12, "sp": 13,
                "lr": 14, "pc": 15}


def reg_name_idx(name):
    if name in _REG_ALIASES:
        return _REG_ALIASES[name]
    if name and name.startswith("r") and name[1:].isdigit():
        return int(name[1:])
    return None


def reg_idx(i, o):
    return reg_name_idx(i.reg_name(o.reg))


def sets_flags(i):
    m = i.mnemonic.replace(".w", "")
    # Task CN: capstone reports update_flags=True for adc/sbc
    # even with the encoding S bit clear (verified against the
    # soft-float tie idiom cmp/adc.w/it-eq/biceq, where APSR
    # survives the adc). Trust the mnemonic, not capstone, here.
    if m in ("adc", "sbc"):
        return False
    if getattr(i, "update_flags", False):
        return True
    if m in ("adds", "subs", "movs", "ands", "orrs", "eors",
             "lsls", "lsrs", "asrs", "muls", "adcs", "sbcs",
             "rsbs", "cmp", "cmn", "tst", "teq", "mvns", "rrxs"):
        return True
    # stem + 's' + condition (mvnsne, orrsne, ...) and the
    # always-flag-setting compares with a condition (teqeq, cmphs)
    import re
    return bool(re.fullmatch(
        r"(add|sub|mov|and|orr|eor|lsl|lsr|asr|mul|adc|sbc|rsb|mvn"
        r"|rrx)s(eq|ne|cs|hs|cc|lo|mi|pl|vs|vc|hi|ls|ge|lt|gt|le)"
        r"|(cmp|cmn|tst|teq)(eq|ne|cs|hs|cc|lo|mi|pl|vs|vc|hi|ls"
        r"|ge|lt|gt|le)", m))


# ------------------------------------------------------- shared expr pieces

def shift_expr(val, shift):
    """Apply a capstone operand shift to a C value expression."""
    if shift.type == 0:
        return val
    from capstone.arm import (ARM_SFT_LSL, ARM_SFT_LSR, ARM_SFT_ASR,
                              ARM_SFT_ROR)
    s = shift.value
    if shift.type == ARM_SFT_LSL:
        return f"({val} << {s})" if s else val
    if shift.type == ARM_SFT_LSR:
        return f"({val} >> {s})" if s else val
    if shift.type == ARM_SFT_ASR:
        return f"((uint32_t)((int32_t){val} >> {s}))" if s else val
    if shift.type == ARM_SFT_ROR:
        return f"(({val} >> {s}) | ({val} << {32 - s}))" if s else val
    raise Unsupported(f"shift type {shift.type}")



def scaled_index(iexpr, o):
    """Index-register scale for a MEM operand. Narrow encodings
    carry it in mem.lshift; wide (.w) encodings carry it in the
    operand's shift field instead — reading only lshift silently
    drops the scale on wide loads/stores (found by Task AR via
    func_0827a380, whose [r1, r3, lsl #2] rendered as [r1 + r3])."""
    mem = o.mem
    if getattr(mem, "lshift", 0):
        return f"({iexpr} << {mem.lshift})"
    sh = getattr(o, "shift", None)
    if sh is not None and sh.value:
        if sh.type == 2:    # LSL
            return f"({iexpr} << {sh.value})"
        if sh.type == 3:    # LSR
            return f"({iexpr} >> {sh.value})"
        if sh.type == 1:    # ASR
            return f"((uint32_t)((int32_t)({iexpr}) >> {sh.value}))"
        if sh.type == 4:    # ROR
            return (f"(({iexpr} >> {sh.value}) | "
                    f"({iexpr} << (32 - {sh.value})))")
        raise Unsupported(f"mem index shift type {sh.type}")
    return iexpr


class _ShiftView:
    """Adapt a capstone mem-operand shift to the operand-shift shape
    _apply_shift expects (it reads .type/.value/.reg)."""
    def __init__(self, sh):
        self.type = sh.type
        self.value = sh.value
        self.reg = getattr(sh, "reg", 0)


def cond_expr(cc, p="f"):
    return {1: f"{p}Z", 2: f"!{p}Z", 3: f"{p}C", 4: f"!{p}C",
            5: f"{p}N", 6: f"!{p}N",
            7: f"{p}V", 8: f"!{p}V", 9: f"({p}C && !{p}Z)",
            10: f"(!{p}C || {p}Z)",
            11: f"({p}N == {p}V)", 12: f"({p}N != {p}V)",
            13: f"(!{p}Z && ({p}N == {p}V))",
            14: f"({p}Z || ({p}N != {p}V))",
            15: "1"}[cc]


# ---------------------------------------------------------------- SIM backend

FRAME_PAD = 1024
HELPERS = """
static int _shc;
static inline __attribute__((always_inline)) uint32_t sh_lsl(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    if (n < 32) { _shc = (int)((v >> (32 - n)) & 1u); return v << n; }
    if (n == 32) { _shc = (int)(v & 1u); return 0; }
    _shc = 0; return 0; }
static inline __attribute__((always_inline)) uint32_t sh_lsr(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    if (n < 32) { _shc = (int)((v >> (n - 1)) & 1u); return v >> n; }
    if (n == 32) { _shc = (int)((v >> 31) & 1u); return 0; }
    _shc = 0; return 0; }
static inline __attribute__((always_inline)) uint32_t sh_asr(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return (uint32_t)(int32_t)v; }
    if (n < 32) { _shc = (int)(((int32_t)v >> (n - 1)) & 1); return (uint32_t)((int32_t)v >> n); }
    _shc = (int)((v >> 31) & 1u); return (uint32_t)((int32_t)v >> 31); }
static inline __attribute__((always_inline)) uint32_t sh_ror(uint32_t v, uint32_t n)
{   uint32_t m;
    n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    m = n & 31u;
    if (m == 0) { _shc = (int)((v >> 31) & 1u); return v; }
    v = (v >> m) | (v << (32 - m)); _shc = (int)((v >> 31) & 1u); return v; }
"""

F32_HELPERS = r"""
/* Task CN: IEEE-754 binary32 helpers in integer arithmetic.
   The candidate compiles under the fixed soft-float-ABI flags, so
   C float arithmetic would emit __aeabi_* libcalls the VMA link
   cannot bind; the VFP register file is modelled as bit patterns
   and these helpers implement the operations (round-to-nearest
   even, gradual underflow, ARM NaN/overflow conversion rules). */
static inline __attribute__((always_inline)) uint32_t _f32_pack(int sign, int exp, uint64_t sig, int sticky)
{   /* sig: significand with the hidden bit at position 63 when
       normalised; exp is the unbiased exponent of that bit.
       Rounds to 24 bits and packs, handling denormals/overflow. */
    if (sig == 0) return ((uint32_t)sign << 31);
    while (!(sig >> 63)) { sig <<= 1; exp--; }
    if (exp > 127) return ((uint32_t)sign << 31) | 0x7F800000u;
    if (exp < -126) {
        int sh = -126 - exp;
        if (sh > 24) return ((uint32_t)sign << 31);
        sticky |= (sig & ((1ull << (39 + sh)) - 1)) != 0;
        sig >>= (39 + sh);
        if ((sig & 1u) && (sticky || (sig & 2u))) sig += 2;
        sig >>= 1;
        return ((uint32_t)sign << 31) | (uint32_t)sig;
    }
    sticky |= (sig & ((1ull << 39) - 1)) != 0;
    sig >>= 39;
    if ((sig & 1u) && (sticky || (sig & 2u))) {
        sig += 2;
        if (sig >> 25) { sig >>= 1; exp++; }
    }
    sig >>= 1;
    if (exp > 127) return ((uint32_t)sign << 31) | 0x7F800000u;
    return ((uint32_t)sign << 31) | ((uint32_t)(exp + 127) << 23)
        | (uint32_t)(sig & 0x7FFFFFu);
}
static inline __attribute__((always_inline)) void _f32_unpack(uint32_t a, int *sign, int *exp, uint64_t *sig)
{   *sign = (int)(a >> 31);
    *exp = (int)((a >> 23) & 0xFFu);
    *sig = a & 0x7FFFFFu;
    if (*exp == 0) { *exp = -126; *sig <<= 40; }
    else { *exp -= 127; *sig = (*sig | 0x800000u); *sig <<= 40; }
    while (*sig && !(*sig >> 63)) { *sig <<= 1; (*exp)--; }
}
static inline __attribute__((always_inline)) int _f32_isnan(uint32_t a)
{ return ((a >> 23) & 0xFFu) == 0xFFu && (a & 0x7FFFFFu); }
static inline __attribute__((always_inline)) int _f32_isinf(uint32_t a)
{ return (a & 0x7FFFFFFFu) == 0x7F800000u; }
static inline __attribute__((always_inline)) uint32_t f32_addsub(uint32_t a, uint32_t b, int sub)
{   int sa, sb, ea, eb; uint64_t ma, mb;
    if (sub) b ^= 0x80000000u;
    if (_f32_isnan(a) || _f32_isnan(b)) return 0x7FC00000u;
    if (_f32_isinf(a) || _f32_isinf(b)) {
        if (_f32_isinf(a) && _f32_isinf(b) && (a ^ b) >> 31)
            return 0x7FC00000u;
        return _f32_isinf(a) ? a : b;
    }
    _f32_unpack(a, &sa, &ea, &ma);
    _f32_unpack(b, &sb, &eb, &mb);
    if (ma == 0 && mb == 0)
        return (sa && sb) ? 0x80000000u : 0u;
    if (ma == 0) return b;
    if (mb == 0) return a;
    /* align to the larger exponent, keeping a sticky bit */
    int sticky = 0;
    if (ea > eb) {
        int sh = ea - eb;
        if (sh >= 64) { sticky = mb != 0; mb = 0; }
        else { sticky = (mb & ((1ull << sh) - 1)) != 0; mb >>= sh; }
        eb = ea;
    } else if (eb > ea) {
        int sh = eb - ea;
        if (sh >= 64) { sticky = ma != 0; ma = 0; }
        else { sticky = (ma & ((1ull << sh) - 1)) != 0; ma >>= sh; }
        ea = eb;
    }
    uint64_t m; int sign;
    if (sa == sb) {
        m = ma + mb; sign = sa;
        if (m < ma) { m = (m >> 1) | (1ull << 63); ea++; }
    } else if (ma >= mb) {
        m = ma - mb; sign = sa;
        if (sticky && m) m -= 1;
    } else {
        m = mb - ma; sign = sb;
        if (sticky && m) m -= 1;
    }
    if (m == 0) return 0u;
    return _f32_pack(sign, ea, m, sticky);
}
static inline __attribute__((always_inline)) uint32_t f32_mul(uint32_t a, uint32_t b)
{   int sa, sb, ea, eb; uint64_t ma, mb;
    int sign = (int)((a ^ b) >> 31);
    if (_f32_isnan(a) || _f32_isnan(b)) return 0x7FC00000u;
    if (_f32_isinf(a) || _f32_isinf(b)) {
        if ((a & 0x7FFFFFFFu) == 0 || (b & 0x7FFFFFFFu) == 0)
            return 0x7FC00000u;
        return ((uint32_t)sign << 31) | 0x7F800000u;
    }
    if ((a & 0x7FFFFFFFu) == 0 || (b & 0x7FFFFFFFu) == 0)
        return (uint32_t)sign << 31;
    _f32_unpack(a, &sa, &ea, &ma);
    _f32_unpack(b, &sb, &eb, &mb);
    /* 24-bit significands at bit 63: product of the top 24 bits */
    uint64_t x = ma >> 40, y = mb >> 40;
    uint64_t p = x * y;               /* up to 48 bits, hidden at 47 */
    return _f32_pack(sign, ea + eb + 1, p << 16, 0);
}
static inline __attribute__((always_inline)) uint32_t f32_div(uint32_t a, uint32_t b)
{   int sa, sb, ea, eb; uint64_t ma, mb;
    int sign = (int)((a ^ b) >> 31);
    if (_f32_isnan(a) || _f32_isnan(b)) return 0x7FC00000u;
    if (_f32_isinf(a) && _f32_isinf(b)) return 0x7FC00000u;
    if (_f32_isinf(a)) return ((uint32_t)sign << 31) | 0x7F800000u;
    if (_f32_isinf(b)) return (uint32_t)sign << 31;
    if ((b & 0x7FFFFFFFu) == 0) {
        if ((a & 0x7FFFFFFFu) == 0) return 0x7FC00000u;
        return ((uint32_t)sign << 31) | 0x7F800000u;
    }
    if ((a & 0x7FFFFFFFu) == 0) return (uint32_t)sign << 31;
    _f32_unpack(a, &sa, &ea, &ma);
    _f32_unpack(b, &sb, &eb, &mb);
    uint64_t x = ma >> 40, y = mb >> 40;   /* 24-bit significands */
    /* quotient with 40 fraction bits, by restoring long division
       in 32-bit steps (a 64-bit '/' would emit __aeabi_uldivmod
       under the soft-float-ABI flags) */
    uint64_t q = 0, r = x;
    int bit;
    for (bit = 40; bit >= 0; bit--) {
        if (r >= y) { q |= (1ull << bit); r -= y; }
        r <<= 1;
    }
    r >>= 1;
    int exp = ea - eb + 23;
    /* q represents (x/y) * 2^40 with x/y in [0.5, 2); normalise
       so the hidden bit sits at position 63 */
    while (!(q >> 63)) { q <<= 1; exp--; }
    return _f32_pack(sign, exp, q, r != 0);
}
static inline __attribute__((always_inline)) uint32_t f32_cmp_flags(uint32_t a, uint32_t b)
{   /* returns NZCV in bits 31..28 as vmrs apsr_nzcv would */
    if (_f32_isnan(a) || _f32_isnan(b)) return 0x30000000u;
    uint32_t x = a & 0x7FFFFFFFu, y = b & 0x7FFFFFFFu;
    int cmp;
    if (x == 0 && y == 0) cmp = 0;
    else if ((a >> 31) != (b >> 31)) cmp = (a >> 31) ? -1 : 1;
    else if (x == y) cmp = 0;
    else cmp = (x > y) ? 1 : -1, cmp = (a >> 31) ? -cmp : cmp;
    if (cmp == 0) return 0x60000000u;       /* Z=1 C=1 */
    if (cmp < 0) return 0x80000000u;        /* N=1 */
    return 0x20000000u;                     /* C=1 */
}
static inline __attribute__((always_inline)) uint32_t f32_to_u32(uint32_t a)
{   int s, e; uint64_t m;
    if (_f32_isnan(a)) return 0;
    if (a >> 31) return 0;
    if (_f32_isinf(a)) return 0xFFFFFFFFu;
    _f32_unpack(a, &s, &e, &m);
    if (e < 0) return 0;
    if (e >= 32) return 0xFFFFFFFFu;
    return (uint32_t)(m >> (63 - e));
}
static inline __attribute__((always_inline)) uint32_t f32_to_s32(uint32_t a)
{   int s, e; uint64_t m;
    if (_f32_isnan(a)) return 0;
    if (_f32_isinf(a)) return (a >> 31) ? 0x80000000u : 0x7FFFFFFFu;
    _f32_unpack(a, &s, &e, &m);
    if (e < 0) return 0;
    if (e >= 31) return s ? 0x80000000u : 0x7FFFFFFFu;
    uint32_t v = (uint32_t)(m >> (63 - e));
    return s ? (0u - v) : v;
}
static uint32_t u32_to_f32(uint32_t v)
{   if (!v) return 0;
    int e = 31;
    while (!(v >> e)) e--;
    uint64_t sig = (uint64_t)v << (63 - e);
    return _f32_pack(0, e, sig, 0);
}
static uint32_t s32_to_f32(uint32_t v)
{   if (!v) return 0;
    int s = (int)(v >> 31);
    uint32_t mag = s ? (0u - v) : v;
    int e = 31;
    while (!(mag >> e)) e--;
    uint64_t sig = (uint64_t)mag << (63 - e);
    return _f32_pack(s, e, sig, 0);
}
"""


class Sim:
    def __init__(self, fn):
        self.fn = fn
        self.lines = []
        self.delta_in = {}
        self.dynamic_sp = False
        self._need_f32 = False
        self._need_vfp = False
        try:
            self._compute_deltas()
        except Unsupported as e:
            # Task CN: a predicated sp-changing instruction (or a
            # join where the sp delta is path-dependent) makes the
            # frame offset data-dependent. Rather than refuse, the
            # candidate tracks the delta in a runtime variable
            # (_spd) and every frame access is computed from it.
            # The static path is unchanged for all other functions,
            # so previously generated candidates are byte-identical.
            if "predicated sp" in str(e) or "sp delta mismatch" in str(e) \
                    or "sp arithmetic with non-imm" in str(e):
                self.dynamic_sp = True
                self.delta_in = {b: 0 for b in fn.blocks}
                self.delta_out = dict(self.delta_in)
            else:
                raise

    # -- register naming
    @staticmethod
    def rv(r):
        return "lr_" if r == 14 else f"r{r}"

    def _sp_effect(self, i, delta):
        m = base_mnemonic(i)
        from capstone.arm import ARM_OP_REG, ARM_OP_IMM
        if m == "push":
            return delta - 4 * len(i.operands)
        if m == "pop":
            return delta + 4 * len(i.operands)
        if m in ("vpush", "vpop"):
            n = sum(8 if i.reg_name(o.reg).startswith("d") else 4
                    for o in i.operands)
            return delta - n if m == "vpush" else delta + n
        if m in ("add", "sub", "addw", "subw") and len(i.operands) >= 2 and \
                reg_idx(i, i.operands[0]) == 13:
            if len(i.operands) == 2 and \
                    i.operands[1].type == ARM_OP_IMM:
                d = i.operands[1].imm
                return delta + d if m in ("add", "addw") else delta - d
            if len(i.operands) == 3 and \
                    reg_idx(i, i.operands[1]) == 13 and \
                    i.operands[2].type == ARM_OP_IMM:
                d = i.operands[2].imm
                return delta + d if m in ("add", "addw") else delta - d
            raise Unsupported("sp arithmetic with non-imm operand")
        if m == "mov" and reg_idx(i, i.operands[0]) == 13:
            raise Unsupported("mov into sp")
        if (m in LOADS or m in STORES or m in ("ldrd", "strd")) \
                and i.writeback:
            from capstone.arm import ARM_OP_MEM as _MEM, ARM_OP_IMM as _IMM
            mo = next((o for o in i.operands if o.type == _MEM), None)
            if mo is not None and i.reg_name(mo.mem.base) == "sp":
                if getattr(i, "post_index", False):
                    off = i.operands[-1].imm \
                        if i.operands[-1].type == _IMM else mo.mem.disp
                    return delta + off
                return delta + mo.mem.disp
        if m in ("ldm", "stm") and i.writeback and \
                reg_idx(i, i.operands[0]) == 13:
            n = 4 * (len(i.operands) - 1)
            return delta - n if m == "stm" else delta + n
        return delta

    def _compute_deltas(self):
        fn = self.fn
        self.delta_in = {fn.addr: 0}
        work = [fn.addr]
        delta_out = {}
        while work:
            b = work.pop()
            d = self.delta_in[b]
            for i in fn.blocks[b]:
                if self.fn.cc_of(i) not in (0, 15):
                    # predicated sp effect would be data-dependent
                    before = d
                    d2 = self._sp_effect(i, d)
                    if d2 != before:
                        raise Unsupported("predicated sp-changing insn")
                    continue
                d = self._sp_effect(i, d)
            delta_out[b] = d
            for s in fn.successors(fn.blocks[b]):
                if s in self.delta_in:
                    if self.delta_in[s] != d:
                        raise Unsupported(
                            f"sp delta mismatch at 0x{s:08x}")
                else:
                    self.delta_in[s] = d
                    work.append(s)
        self.delta_out = delta_out

    # -- operand rendering
    def op_val(self, i, o, delta=0):
        from capstone.arm import ARM_OP_REG, ARM_OP_IMM
        if o.type == ARM_OP_IMM:
            return f"0x{o.imm & 0xFFFFFFFF:08X}u"
        if o.type == ARM_OP_REG:
            r = reg_idx(i, o)
            if r == 13:
                if self.dynamic_sp:
                    return ("(uint32_t)(uintptr_t)(_frame + "
                            f"{FRAME_PAD} + _spd)")
                return ("(uint32_t)(uintptr_t)(_frame + "
                        f"{FRAME_PAD + delta})")
            if r == 15:
                return f"0x{(i.address + 4) & ~3:08X}u"
            v = self.rv(r)
            return self._apply_shift(v, o)
        raise Unsupported("operand kind")

    def _apply_shift(self, v, o):
        from capstone.arm import (ARM_SFT_LSL, ARM_SFT_LSR, ARM_SFT_ASR,
                                  ARM_SFT_ROR)
        sh = o.shift
        if sh.type == 0:
            return v
        names = {ARM_SFT_LSL: "lsl", ARM_SFT_LSR: "lsr",
                 ARM_SFT_ASR: "asr", ARM_SFT_ROR: "ror"}
        # register-amount shifts encode as distinct type codes in
        # capstone (>= ARM_SFT_LSL_REG); detect via the module attrs
        import capstone.arm as carm
        regmap = {}
        for nm in ("LSL", "LSR", "ASR", "ROR"):
            plain = getattr(carm, f"ARM_SFT_{nm}")
            regv = getattr(carm, f"ARM_SFT_{nm}_REG", None)
            if regv is not None:
                regmap[regv] = plain
        if sh.type in regmap:
            base = names[regmap[sh.type]]
            amt = self.rv(sh.reg) if hasattr(sh, "reg") else None
            if amt is None:
                raise Unsupported("register shift without reg field")
            self._need_helpers = True
            return f"sh_{base}({v}, {amt})"
        if sh.type in names:
            self._need_helpers = True
            return f"sh_{names[sh.type]}({v}, {sh.value}u)"
        raise Unsupported(f"shift type {sh.type}")

    def mem_addr(self, i, o, delta):
        """Return (kind, payload) for a MEM operand.
        kind 'literal': payload = pool address.
        kind 'ea': payload = (ea_expr, base_reg, wb) where wb is
        None, ('pre', disp) or ('post', disp); the caller emits the
        writeback around the access. ea_expr is a uint8_t* expr."""
        mem = o.mem
        base_name = i.reg_name(mem.base)
        if base_name == "pc":
            pool = ((i.address + 4) & ~3) + mem.disp
            return ("literal", pool)
        if base_name == "sp":
            if mem.index:
                raise Unsupported("sp-relative with register index")
            # writeback on sp is owned by the delta tracker; the
            # access itself uses the pre- or post-adjust offset
            if self.dynamic_sp:
                idx = f"(_frame + {FRAME_PAD} + _spd + {mem.disp})"
            else:
                idx = f"(_frame + {FRAME_PAD + delta + mem.disp})"
            return ("ea", (idx, 13, None))
        rb = reg_name_idx(base_name)
        if rb is None:
            raise Unsupported(f"mem base {base_name}")
        base = f"((uint8_t *)(uintptr_t){self.rv(rb)}"
        index = ""
        if mem.index:
            ir = reg_name_idx(i.reg_name(mem.index))
            iexpr = scaled_index(self.rv(ir), o)
            index = f" + {iexpr}"
        post = getattr(i, "post_index", False)
        if i.writeback and post:
            from capstone.arm import ARM_OP_IMM as _IMM
            off = i.operands[-1].imm \
                if i.operands[-1].type == _IMM else mem.disp
            ea = base + index + ")"
            return ("ea", (ea, rb, ("post", off)))
        ea = base + (f" + {mem.disp}" if mem.disp else "") + index + ")"
        if i.writeback:
            return ("ea", (ea, rb, ("pre", None)))
        return ("ea", (ea, rb, None))

    # -- flag emission
    def emit_addsub_flags(self, a, b, is_sub, carry_in):
        L = self.lines
        if not is_sub:
            cin = f" + {carry_in}" if carry_in else ""
            L.append(f"{{ uint64_t _s = (uint64_t)({a}) + ({b}){cin};")
            L.append("  _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);")
            L.append(f"  fV = (int)(((({a}) ^ _res) & (({b}) ^ _res)) >> 31) & 1; }}")
        else:
            bin_ = f" - {carry_in}" if carry_in else ""
            L.append(f"{{ int64_t _d = (int64_t)({a}) - ({b}){bin_};")
            L.append("  _res = (uint32_t)_d; fC = (_d >= 0);")
            L.append(f"  fV = (int)(((({a}) ^ ({b})) & (({a}) ^ _res)) >> 31) & 1; }}")
        L.append("fN = (int)(_res >> 31); fZ = (_res == 0);")

    def emit_logical_flags(self, res_expr, carry_known=None):
        L = self.lines
        L.append(f"_res = {res_expr};")
        L.append("fN = (int)(_res >> 31); fZ = (_res == 0);")
        if carry_known == "helper":
            L.append("if (_shc >= 0) fC = _shc;")

    # -- main per-insn rendering; returns list of C statements
    def render_insn(self, i, delta):
        from capstone.arm import ARM_OP_REG, ARM_OP_IMM, ARM_OP_MEM
        m = base_mnemonic(i)
        ops = i.operands
        L = []
        sf = sets_flags(i)
        if i.address in self.fn.eff_cc and m not in ("cmp", "cmn",
                                                     "tst", "teq") and \
                not (i.size == 4 and i.address in self.fn.it_last):
            # Task CN: inside an IT block, APSR is updated by the
            # compare/test family and by a wide flag-setting last
            # arm; a narrow arm's inherent S bit (e.g. rsbs) and a
            # non-last arm do not update it. Both directions are
            # pinned by the soft-float unit: ble after it-lt rsbs
            # uses the pre-block flags, while adcs after it-eq
            # lsrs.w consumes the arm's carry-out.
            sf = False

        def val(o):
            return self.op_val(i, o)

        def wrap(stmts):
            cc = self.fn.cc_of(i)
            if cc not in (0, 15):
                # IT arms evaluate against current flags: only
                # compare/test arms update APSR inside the block
                # (other arms' S bits are suppressed above), and
                # a compare/test arm's update DOES govern later
                # arms (Task CN: __adddf3 itte-eq orrs/teq/orr-ne
                # quiet-bit sequence). The earlier latch model
                # (Task AR) is subsumed: with no compare/test arm,
                # flags cannot change inside the block.
                p = "f"
                return [f"if ({cond_expr(cc, p)}) {{"] + \
                    [f"    {s}" for s in stmts] + ["}"]
            return stmts

        # frame ops
        if m == "push":
            regs = [reg_idx(i, o) for o in ops]
            n = len(regs)
            for k, r in enumerate(sorted(regs)):
                idx = self._fidx(delta, -4 * n + 4 * k)
                if r == 14:
                    L.append(f"*(uint32_t *)(_frame + {idx}) = lr_;")
                elif r == 13:
                    # push {sp}: stored value is the pre-push sp
                    spv = (f"(uint32_t)(uintptr_t)(_frame + {FRAME_PAD}"
                           f" + _spd)") if self.dynamic_sp else \
                        f"(uint32_t)(uintptr_t)(_frame + {FRAME_PAD + delta})"
                    L.append(f"*(uint32_t *)(_frame + {idx}) = {spv};")
                elif r == 15:
                    L.append(f"*(uint32_t *)(_frame + {idx}) = 0;")
                else:
                    L.append(f"*(uint32_t *)(_frame + {idx}) = {self.rv(r)};")
            if self.dynamic_sp:
                L.append(f"_spd -= {4 * n};")
            return wrap(L)
        if m == "pop":
            regs = [reg_idx(i, o) for o in ops]
            n = len(regs)
            ret = False
            for k, r in enumerate(sorted(regs)):
                idx = self._fidx(delta, 4 * k)
                if r == 13:
                    raise Unsupported("pop into sp")
                if r == 15:
                    ret = True
                elif r == 14:
                    L.append(f"lr_ = *(uint32_t *)(_frame + {idx});")
                else:
                    L.append(f"{self.rv(r)} = *(uint32_t *)(_frame + {idx});")
            if self.dynamic_sp:
                L.append(f"_spd += {4 * n};")
            if ret:
                L.append("return r0;")
            return wrap(L)
        if m in ("vpush", "vpop"):
            return wrap(self.render_vpush_pop(i, delta))
        if mnorm(i) in ("tbb", "tbh"):
            mo = next(o for o in ops if o.type == ARM_OP_MEM)
            ir = reg_name_idx(i.reg_name(mo.mem.index))
            targets = self.fn.tbb_tables.get(i.address, [])
            L.append(f"switch ({self.rv(ir)}) {{")
            for k, t in enumerate(targets):
                L.append(f"case {k}: goto L{t:08x};")
            L.append("default: return r0; }")
            return L
        if m in ("add", "sub", "addw", "subw") and len(ops) >= 2 and \
                reg_idx(i, ops[0]) == 13 and \
                (reg_idx(i, ops[1]) == 13 or
                 (len(ops) == 2 and ops[1].type == ARM_OP_IMM)):
            if not self.dynamic_sp:
                return []  # pure sp adjustment: tracked, no code
            if len(ops) == 2:
                d = f"{ops[1].imm}"
            elif ops[2].type == ARM_OP_IMM:
                d = f"{ops[2].imm}"
            else:
                d = val(ops[2])
            sign = "+=" if m in ("add", "addw") else "-="
            return wrap([f"_spd {sign} (int)({d});"])
        if m in LOADS or m in STORES or m in ("ldrd", "strd"):
            return wrap(self.render_mem(i, delta))
        if m in ("ldm", "stm"):
            return wrap(self.render_ldm_stm(i, delta))
        if m == "bl":
            t = ops[-1].imm & ~1
            L.append(f"r0 = ext_{t:08x}(r0, r1, r2, r3);")
            return wrap(L)
        if m == "blx":
            if ops[-1].type == ARM_OP_IMM:
                t = ops[-1].imm & ~1
                L.append(f"r0 = ext_{t:08x}(r0, r1, r2, r3);")
            else:
                r = reg_idx(i, ops[-1])
                L.append("r0 = ((uint32_t (*)(uint32_t, uint32_t, "
                         f"uint32_t, uint32_t))(uintptr_t){self.rv(r)})"
                         "(r0, r1, r2, r3);")
            return wrap(L)
        if m == "bx":
            return wrap(["return r0;"])
        if m == "b" or mnorm(i) in BRANCHES:
            return self.render_branch(i)
        if mnorm(i) in ("cbz", "cbnz"):
            r = reg_idx(i, ops[0])
            cond = f"{self.rv(r)} == 0" if mnorm(i) == "cbz" \
                else f"{self.rv(r)} != 0"
            t = ops[-1].imm
            if self.fn.addr <= t < self.fn.end:
                return [f"if ({cond}) goto L{t:08x};"]
            return [f"if ({cond}) return r0;"]
        if m in ("it", "itt", "ite", "ittt", "itte", "itet", "itttt",
                 "ittte", "itete", "ittee", "ittet"):
            return ["_itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;"]
        if m in ("nop", "yield", "dmb", "dsb", "isb", "cpsid", "cpsie",
                 "sev", "wfe", "wfi"):
            return [f"/* {i.mnemonic} (no observable effect in model) */"]
        if m == "mrs":
            rd = reg_idx(i, ops[0])
            src = i.op_str.split(",")[-1].strip()
            if "apsr" in src:
                L.append(f"{self.rv(rd)} = ((uint32_t)fN << 31) | "
                         "((uint32_t)fZ << 30) | ((uint32_t)fC << 29) | "
                         "((uint32_t)fV << 28);")
            else:
                L.append(f"{self.rv(rd)} = 0; /* mrs {src}: modelled 0 */")
            return wrap(L)
        if m == "msr":
            return wrap([f"/* msr {i.op_str} (modelled no-op) */"])
        if mnorm(i).startswith("v"):
            return wrap(self.render_vfp(i, delta))
        # ALU family
        return wrap(self.render_alu(i, m, sf, delta))

    def _fidx(self, delta, off):
        if self.dynamic_sp:
            return f"{FRAME_PAD} + _spd + {off}"
        return f"{FRAME_PAD + delta + off}"

    def _vreg_slots(self, i):
        """[(s_index, byte_offset)] for a vpush/vpop register list."""
        slots = []
        off = 0
        for o in i.operands:
            name = i.reg_name(o.reg)
            if name.startswith("d"):
                base = 2 * int(name[1:])
                slots.append((base, off))
                slots.append((base + 1, off + 4))
                off += 8
            elif name.startswith("s"):
                slots.append((int(name[1:]), off))
                off += 4
            else:
                raise Unsupported(f"vpush/vpop reg {name}")
        return slots, off

    def render_vpush_pop(self, i, delta):
        self._need_vfp = True
        m = base_mnemonic(i)
        slots, total = self._vreg_slots(i)
        L = []
        if m == "vpush":
            for sidx, off in slots:
                idx = self._fidx(delta, -total + off)
                L.append(f"*(uint32_t *)(_frame + {idx}) = _s[{sidx}];")
            if self.dynamic_sp:
                L.append(f"_spd -= {total};")
        else:
            for sidx, off in slots:
                idx = self._fidx(delta, off)
                L.append(f"_s[{sidx}] = *(uint32_t *)(_frame + {idx});")
            if self.dynamic_sp:
                L.append(f"_spd += {total};")
        return L

    def render_vfp(self, i, delta):
        """VFP single-precision subset (Task CN): the register file
        is modelled as bit patterns in _s[32]; arithmetic goes
        through the integer f32 helpers (soft-float-ABI flags make
        C float arithmetic emit unbindable libcalls)."""
        from capstone.arm import ARM_OP_REG, ARM_OP_IMM, ARM_OP_MEM
        self._need_vfp = True
        m = mnorm(i)
        ops = i.operands
        L = []

        def sidx(o):
            name = i.reg_name(o.reg)
            if name.startswith("s"):
                return int(name[1:])
            raise Unsupported(f"vfp reg {name}")

        if m in ("vmov.f32", "vmov") and len(ops) == 2:
            dname = i.reg_name(ops[0].reg)
            if ops[1].type == 4:  # ARM_OP_FP immediate
                import struct as _st
                bits = _st.unpack("<I", _st.pack("<f", ops[1].fp))[0]
                L.append(f"_s[{sidx(ops[0])}] = 0x{bits:08X}u;")
                return L
            sname = i.reg_name(ops[1].reg)
            if dname.startswith("s") and sname.startswith("s"):
                L.append(f"_s[{sidx(ops[0])}] = _s[{sidx(ops[1])}];")
            elif dname.startswith("s"):
                L.append(f"_s[{sidx(ops[0])}] = {self.rv(reg_idx(i, ops[1]))};")
            elif sname.startswith("s"):
                L.append(f"{self.rv(reg_idx(i, ops[0]))} = _s[{sidx(ops[1])}];")
            else:
                raise Unsupported(f"vmov {i.op_str}")
            return L
        if m in ("vldr", "vstr"):
            mo = next(o for o in ops if o.type == ARM_OP_MEM)
            kind, payload = self.mem_addr(i, mo, delta)
            if kind == "literal":
                if m == "vstr":
                    raise Unsupported("vstr pc-relative")
                L.append(f"_s[{sidx(ops[0])}] = 0x{pool_word(payload):08X}u;")
                return L
            aexpr, rb, wb = payload
            if m == "vldr":
                L.append(f"_s[{sidx(ops[0])}] = *(uint32_t *)({aexpr});")
            else:
                L.append(f"*(uint32_t *)({aexpr}) = _s[{sidx(ops[0])}];")
            return L
        if m.startswith("vcvt."):
            self._need_f32 = True
            conv = {  # (dst, src) kinds from the mnemonic suffix
                "vcvt.u32.f32": "f32_to_u32", "vcvt.s32.f32": "f32_to_s32",
                "vcvt.f32.u32": "u32_to_f32", "vcvt.f32.s32": "s32_to_f32",
            }.get(m)
            if conv is None:
                raise Unsupported(f"vcvt {m}")
            L.append(f"_s[{sidx(ops[0])}] = {conv}(_s[{sidx(ops[1])}]);")
            return L
        if m in ("vadd.f32", "vsub.f32", "vmul.f32", "vdiv.f32"):
            self._need_f32 = True
            a, b = sidx(ops[1]), sidx(ops[2])
            if m == "vadd.f32":
                expr = f"f32_addsub(_s[{a}], _s[{b}], 0)"
            elif m == "vsub.f32":
                expr = f"f32_addsub(_s[{a}], _s[{b}], 1)"
            elif m == "vmul.f32":
                expr = f"f32_mul(_s[{a}], _s[{b}])"
            else:
                expr = f"f32_div(_s[{a}], _s[{b}])"
            L.append(f"_s[{sidx(ops[0])}] = {expr};")
            return L
        if m in ("vcmp.f32", "vcmpe.f32"):
            self._need_f32 = True
            a = sidx(ops[0])
            if len(ops) > 1 and ops[1].type == ARM_OP_REG:
                b = f"_s[{sidx(ops[1])}]"
            else:
                b = "0u"
            L.append(f"_vflags = f32_cmp_flags(_s[{a}], {b});")
            return L
        if m == "vmrs":
            if "apsr" in i.op_str:
                L.append("fN = (int)(_vflags >> 31); "
                         "fZ = (int)((_vflags >> 30) & 1u); "
                         "fC = (int)((_vflags >> 29) & 1u); "
                         "fV = (int)((_vflags >> 28) & 1u);")
                return L
            raise Unsupported(f"vmrs {i.op_str}")
        if m == "vneg.f32":
            L.append(f"_s[{sidx(ops[0])}] = _s[{sidx(ops[1])}] ^ 0x80000000u;")
            return L
        if m == "vabs.f32":
            L.append(f"_s[{sidx(ops[0])}] = _s[{sidx(ops[1])}] & 0x7FFFFFFFu;")
            return L
        raise Unsupported(f"vfp {m}")

    def render_branch(self, i):
        t = i.operands[-1].imm
        inside = self.fn.addr <= t < self.fn.end
        if self.fn.cc_of(i) in (0, 15):
            return [f"goto L{t:08x};"] if inside else ["return r0;"]
        c = cond_expr(self.fn.cc_of(i))
        if inside:
            return [f"if ({c}) goto L{t:08x};"]
        return [f"if ({c}) return r0;"]

    def render_mem(self, i, delta):
        from capstone.arm import ARM_OP_MEM
        m = base_mnemonic(i)
        L = []
        mo = next(o for o in i.operands if o.type == ARM_OP_MEM)
        kind, payload = self.mem_addr(i, mo, delta)
        rd = reg_idx(i, i.operands[0])
        if m in LOADS and rd == 15 and \
                i.reg_name(mo.mem.base) == "sp":
            return ["return r0; /* ldr pc, [sp..] */"]
        if m in LOADS and rd in (13, 15):
            raise Unsupported(f"load into r{rd}")
        if kind == "literal":
            if m not in LOADS:
                raise Unsupported("store to pc-relative")
            v = pool_word(payload)
            L.append(f"{self.rv(rd)} = 0x{v:08X}u;")
            return L
        aexpr, rb, wb = payload
        if wb is not None and wb[0] == "pre":
            L.append(f"_ea = (uintptr_t)({aexpr});")
            aexpr = "((uint8_t *)_ea)"
        if m in ("ldrd", "strd"):
            r2 = reg_idx(i, i.operands[1])
            if m == "ldrd":
                L.append(f"{self.rv(rd)} = *(uint32_t *)({aexpr});")
                L.append(f"{self.rv(r2)} = *(uint32_t *)((uint8_t *)({aexpr}) + 4);")
            else:
                L.append(f"*(uint32_t *)({aexpr}) = {self.rv(rd)};")
                L.append(f"*(uint32_t *)((uint8_t *)({aexpr}) + 4) = {self.rv(r2)};")
        elif m in LOADS:
            ctype, _, sign = LOADS[m]
            if sign:
                L.append(f"{self.rv(rd)} = (uint32_t)(int32_t)"
                         f"(*({ctype} *)({aexpr}));")
            else:
                L.append(f"{self.rv(rd)} = *({ctype} *)({aexpr});")
        else:
            ctype = STORES[m]
            if rd == 13:
                src = (f"(uint32_t)(uintptr_t)(_frame + {FRAME_PAD}"
                       f" + _spd)") if self.dynamic_sp else \
                    f"(uint32_t)(uintptr_t)(_frame + {FRAME_PAD + delta})"
            elif rd == 14:
                src = "lr_"
            else:
                src = self.rv(rd)
            L.append(f"*({ctype} *)({aexpr}) = ({ctype}){src};")
        if wb is not None:
            if wb[0] == "pre":
                if rb != 13:
                    L.append(f"{self.rv(rb)} = (uint32_t)_ea;")
            else:
                if rb != 13:
                    L.append(f"{self.rv(rb)} += {wb[1]};")
        return L

    def render_ldm_stm(self, i, delta):
        m = base_mnemonic(i)
        ops = i.operands
        rb = reg_idx(i, ops[0])
        regs = sorted(reg_idx(i, o) for o in ops[1:])
        L = []
        # Task CN: ldm/stm on sp goes through the frame model
        # (rv(13) would name a nonexistent local); the delta
        # tracker / _spd owns the writeback.
        def slot(k):
            if rb == 13:
                return f"*(uint32_t *)(_frame + {self._fidx(delta, 4 * k)})"
            return (f"*(uint32_t *)((uint8_t *)(uintptr_t){self.rv(rb)}"
                    f" + {4 * k})")
        if m == "stm":
            for k, r in enumerate(regs):
                if r == 14:
                    src = "lr_"
                elif r == 13:
                    src = (f"(uint32_t)(uintptr_t)(_frame + {FRAME_PAD}"
                           f" + _spd)") if self.dynamic_sp else \
                        f"(uint32_t)(uintptr_t)(_frame + {FRAME_PAD + delta})"
                else:
                    src = self.rv(r)
                L.append(f"{slot(k)} = {src};")
        else:
            ret = False
            for k, r in enumerate(regs):
                if r == 15:
                    ret = True
                elif r == 14:
                    L.append(f"lr_ = {slot(k)};")
                else:
                    L.append(f"{self.rv(r)} = {slot(k)};")
            if ret:
                L.append("return r0;")
        if i.writeback and rb != 13:
            L.append(f"{self.rv(rb)} += {4 * len(regs)};")
        elif i.writeback and rb == 13 and self.dynamic_sp:
            sign = "-=" if m == "stm" else "+="
            # stmdb/ldmia forms only in this population; the delta
            # tracker's sign convention matches _sp_effect
            L.append(f"_spd {sign} {4 * len(regs)};")
        return L

    def render_alu(self, i, m, sf, delta=0):
        from capstone.arm import ARM_OP_REG, ARM_OP_IMM
        ops = i.operands
        L = []

        def val(o):
            return self.op_val(i, o, delta)

        if m in ("cmp", "cmn"):
            a, b = val(ops[0]), val(ops[1])
            self.lines = L
            self.emit_addsub_flags(a, b, m == "cmp", None)
            return L
        if m in ("tst", "teq"):
            a, b = val(ops[0]), val(ops[1])
            op = "&" if m == "tst" else "^"
            carry = "helper" if ops[1].shift.type else None
            self.lines = L
            self.emit_logical_flags(f"({a} {op} {b})", carry)
            return L
        if m == "movw":
            rd = reg_idx(i, ops[0])
            L.append(f"{self.rv(rd)} = 0x{ops[1].imm & 0xFFFF:04X}u;")
            return L
        if m == "movt":
            rd = reg_idx(i, ops[0])
            L.append(f"{self.rv(rd)} = ({self.rv(rd)} & 0xFFFFu) | "
                     f"0x{(ops[1].imm & 0xFFFF) << 16:08X}u;")
            return L
        if m in ("bfi", "bfc"):
            rd = reg_idx(i, ops[0])
            lsb, width = ops[-2].imm, ops[-1].imm
            mask = f"0x{((1 << width) - 1) << lsb:08X}u"
            if m == "bfc":
                L.append(f"{self.rv(rd)} &= ~{mask};")
            else:
                rs = val(ops[1])
                L.append(f"{self.rv(rd)} = ({self.rv(rd)} & ~{mask}) | "
                         f"(({rs} << {lsb}) & {mask});")
            return L
        if m in ("ubfx", "sbfx"):
            rd = reg_idx(i, ops[0])
            rs = val(ops[1])
            lsb, width = ops[2].imm, ops[3].imm
            if m == "ubfx":
                L.append(f"{self.rv(rd)} = ({rs} >> {lsb}) & "
                         f"0x{(1 << width) - 1:08X}u;")
            else:
                L.append(f"{self.rv(rd)} = (uint32_t)((int32_t)"
                         f"({rs} << {32 - lsb - width}) >> "
                         f"{32 - width});")
            return L
        if m == "clz":
            rd = reg_idx(i, ops[0])
            v = val(ops[1])
            L.append(f"{self.rv(rd)} = {v} ? (uint32_t)__builtin_clz({v})"
                     " : 32u;")
            return L
        if m == "rev":
            rd = reg_idx(i, ops[0])
            L.append(f"{self.rv(rd)} = __builtin_bswap32({val(ops[1])});")
            return L
        if m == "rev16":
            rd = reg_idx(i, ops[0])
            v = val(ops[1])
            L.append(f"{self.rv(rd)} = (({v} >> 8) & 0x00FF00FFu) | "
                     f"(({v} << 8) & 0xFF00FF00u);")
            return L
        if m in ("uxtab", "uxtah", "sxtab", "sxtah"):
            # rd = rn + extend(rotate(rm)) (Task CN)
            rd = reg_idx(i, ops[0])
            a, b = val(ops[1]), val(ops[2])
            bits = 8 if m.endswith("tab") else 16
            if m.startswith("ux"):
                ext = f"({b} & 0x{(1 << bits) - 1:X}u)"
            else:
                ext = (f"(uint32_t)((int32_t)({b} << {32 - bits}) "
                       f">> {32 - bits})")
            L.append(f"{self.rv(rd)} = {a} + {ext};")
            return L
        if m in ("uxtb", "uxth", "sxtb", "sxth"):
            rd = reg_idx(i, ops[0])
            v = val(ops[1])
            bits = 8 if m.endswith("tb") else 16
            if m.startswith("ux"):
                L.append(f"{self.rv(rd)} = {v} & 0x{(1 << bits) - 1:X}u;")
            else:
                L.append(f"{self.rv(rd)} = (uint32_t)((int32_t)"
                         f"({v} << {32 - bits}) >> {32 - bits});")
            if sf:
                self.lines = L
                self.emit_logical_flags(self.rv(rd), None)
            return L
        if m in ("mov",):
            rd = reg_idx(i, ops[0])
            if rd == 15:
                raise Unsupported("mov into pc")
            if rd == 13:
                raise Unsupported("mov into sp")
            v = val(ops[1])
            L.append(f"{self.rv(rd)} = {v};")
            if sf:
                carry = "helper" if ops[1].shift.type else None
                self.lines = L
                self.emit_logical_flags(self.rv(rd), carry)
            return L
        if m == "mvn":
            rd = reg_idx(i, ops[0])
            v = val(ops[1])
            L.append(f"{self.rv(rd)} = ~{v};")
            if sf:
                carry = "helper" if ops[1].shift.type else None
                self.lines = L
                self.emit_logical_flags(self.rv(rd), carry)
            return L
        if m == "mla":
            rd = reg_idx(i, ops[0])
            a, b, c = val(ops[1]), val(ops[2]), val(ops[3])
            L.append(f"{self.rv(rd)} = {a} * {b} + {c};")
            return L
        if m == "mls":
            rd = reg_idx(i, ops[0])
            a, b, c = val(ops[1]), val(ops[2]), val(ops[3])
            L.append(f"{self.rv(rd)} = {c} - {a} * {b};")
            return L
        if m == "adr":
            rd = reg_idx(i, ops[0])
            target = ((i.address + 4) & ~3) + ops[1].imm
            L.append(f"{self.rv(rd)} = 0x{target & 0xFFFFFFFF:08X}u;")
            return L
        if m in ("sdiv", "udiv"):
            rd = reg_idx(i, ops[0])
            a, b = val(ops[1]), val(ops[2])
            if m == "udiv":
                L.append(f"{self.rv(rd)} = {b} ? {a} / {b} : 0u;")
            else:
                L.append(f"{self.rv(rd)} = {b} ? (uint32_t)((int32_t){a} / "
                         f"(int32_t){b}) : 0u;")
            return L
        if m == "rrx":
            rd = reg_idx(i, ops[0])
            a = val(ops[1])
            if sf:
                L.append(f"_res = ((uint32_t)fC << 31) | ({a} >> 1);")
                L.append(f"fC = (int)({a} & 1u);")
                L.append("fN = (int)(_res >> 31); fZ = (_res == 0);")
                L.append(f"{self.rv(rd)} = _res;")
            else:
                L.append(f"{self.rv(rd)} = ((uint32_t)fC << 31) | ({a} >> 1);")
            return L
        # three/two-operand arithmetic
        if len(ops) == 3:
            rd, a, b = reg_idx(i, ops[0]), val(ops[1]), val(ops[2])
        elif len(ops) == 2:
            rd = reg_idx(i, ops[0])
            a, b = self.rv(rd), val(ops[1])
        else:
            raise Unsupported(f"alu arity {m}")
        if rd == 15 or rd == 13:
            raise Unsupported(f"alu into r{rd}")
        dst = self.rv(rd)
        if m in ("addw", "subw"):
            # wide add/sub: no flag update (Task CN)
            L.append(f"{dst} = {a} {'+' if m == 'addw' else '-'} {b};")
            return L
        if m in ("add", "adc"):
            if sf:
                self.lines = L
                self.emit_addsub_flags(a, b, False,
                                       "fC" if m == "adc" else None)
                L.append(f"{dst} = _res;")
            elif m == "adc":
                # Task CN: non-flag-setting adc consumes carry-in
                # but writes no flags (the soft-float tie-to-even
                # idiom cmp/adc.w/biceq depends on fZ surviving).
                L.append(f"{dst} = {a} + {b} + (uint32_t)fC;")
            else:
                L.append(f"{dst} = {a} + {b};")
            return L
        if m in ("sub", "sbc"):
            if sf:
                self.lines = L
                self.emit_addsub_flags(a, b, True,
                                       "(1 - fC)" if m == "sbc" else None)
                L.append(f"{dst} = _res;")
            elif m == "sbc":
                L.append(f"{dst} = {a} - {b} - (uint32_t)(1 - fC);")
            else:
                L.append(f"{dst} = {a} - {b};")
            return L
        if m == "rsb":
            if sf:
                self.lines = L
                self.emit_addsub_flags(b, a, True, None)
                L.append(f"{dst} = _res;")
            else:
                L.append(f"{dst} = {b} - {a};")
            return L
        if m in ("and", "orr", "eor", "bic"):
            op = {"and": "&", "orr": "|", "eor": "^"}[m] if m != "bic" \
                else None
            expr = f"({a} & ~{b})" if m == "bic" else f"({a} {op} {b})"
            L.append(f"{dst} = {expr};")
            if sf:
                carry = "helper" if ops[-1].shift.type else None
                self.lines = L
                self.emit_logical_flags(dst, carry)
            return L
        if m == "mul":
            L.append(f"{dst} = {a} * {b};")
            if sf:
                self.lines = L
                self.emit_logical_flags(dst, None)
            return L
        if m in ("lsl", "lsr", "asr", "ror"):
            fn = {"lsl": "sh_lsl", "lsr": "sh_lsr", "asr": "sh_asr",
                  "ror": "sh_ror"}[m]
            self._need_helpers = True
            if sf:
                L.append(f"{dst} = {fn}({a}, {b});")
                self.lines = L
                self.emit_logical_flags(dst, "helper")
            else:
                # Task CN: always the helper — a register shift
                # amount >= 32 is defined in ARM (result 0 / sign
                # fill) but UB as a raw C shift.
                L.append(f"{dst} = {fn}({a}, {b});")
            return L
        raise Unsupported(f"alu {m}")

    _need_helpers = False

    def render(self, name, return_pair=False):
        # Task CN: a 64-bit-returning function (double soft-float)
        # must prove r1 as well as r0; the candidate then returns
        # uint64_t (r1:r0) so the runner can gate both words.
        fn = self.fn
        body = []
        blocks_out = []
        for baddr in sorted(fn.blocks):
            blk = fn.blocks[baddr]
            delta = self.delta_in[baddr]
            lines = [f"L{baddr:08x}:"]
            for i in blk:
                lines.extend("    " + s
                             for s in self.render_insn(i, delta))
                delta = self._sp_effect(i, delta) if self.fn.cc_of(i) in (0, 15) \
                    else delta
            blocks_out.append(lines)
        helpers = ""
        if self._need_helpers:
            helpers += HELPERS
        if getattr(self, "_need_f32", False):
            helpers += F32_HELPERS
        decls = [f"uint32_t {self.rv(r)} = 0;" for r in
                 list(range(4, 13))]
        src = []
        src.append("%s %s(uint32_t a0, uint32_t a1, uint32_t a2, "
                   "uint32_t a3)" % ("uint64_t" if return_pair
                                     else "uint32_t", name))
        src.append("{")
        src.append("    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;")
        for d in decls:
            src.append(f"    {d}")
        src.append("    uint32_t lr_ = 0, _res = 0;")
        src.append("    uintptr_t _ea = 0; (void)_ea;")
        src.append("    int fN = 0, fZ = 0, fC = 0, fV = 0;")
        if fn.eff_cc:
            src.append("    int _itfN = 0, _itfZ = 0, _itfC = 0, "
                       "_itfV = 0;")
        src.append(f"    uint8_t _frame[{FRAME_PAD * 2}];")
        src.append("    (void)_frame; (void)lr_;")
        # Task CN: defined initial frame contents, matching the
        # runner's stack-pattern seeding byte for byte at the
        # corresponding sp-relative offset. A callee-filled stack
        # buffer is abstracted as untouched by the stub; both
        # sides must then read the same defined bytes, not seeded
        # stack on one side and uninitialised locals on the other.
        src.append(f"    for (int _k = 0; _k < {FRAME_PAD * 2}; _k++) "
                   f"_frame[_k] = (uint8_t)((_k - {FRAME_PAD}) & 0xFF);")
        if self.dynamic_sp:
            src.append("    int _spd = 0; (void)_spd;")
        if getattr(self, "_need_vfp", False):
            src.append("    uint32_t _s[32] = {0}; "
                       "uint32_t _vflags = 0; (void)_vflags;")
        src.append(f"    goto L{fn.addr:08x};")
        for lines in blocks_out:
            if return_pair:
                lines = [ln.replace(
                    "return r0;",
                    "return ((uint64_t)r1 << 32) | r0;")
                    for ln in lines]
            src.extend(lines)
        src.append("    return ((uint64_t)r1 << 32) | r0;"
                   if return_pair else "    return r0;")
        src.append("}")
        return "\n".join(src) + "\n", helpers


# ---------------------------------------------------------------- NAT backend
# Forward-only schemas over the block graph, gen_bulk-style register
# expression tracking. Supported: linear sequences with calls and
# stores; conditional branches to return blocks (guard pattern,
# return block inlined at each site with that site's expressions);
# one if/else diamond with join materialisation. No back-edges, no
# stack-slot access, no register-amount operand shifts.

class Nat:
    def __init__(self, fn):
        if fn.eff_cc:
            raise Unsupported("IT block in nat (flag latching is "
                              "only modelled by the sim backend)")
        self.fn = fn
        self.exprs = {}       # reg -> C expr string
        self.locals = []      # declaration lines
        self.counter = 0
        self.flag = None      # flag-state tuple
        self.exts = set()

    def fresh(self, prefix="t"):
        self.counter += 1
        return f"{prefix}{self.counter}"

    def expr(self, r):
        if r in self.exprs:
            return self.exprs[r]
        if r <= 3:
            return f"a{r}"
        if r == 14:
            return "0"
        name = f"v{r}"
        self.locals.append(f"uint32_t {name} = 0;")
        self.exprs[r] = name
        return name

    def set_expr(self, r, e):
        self.exprs[r] = e

    def op_val(self, i, o):
        from capstone.arm import ARM_OP_REG, ARM_OP_IMM
        if o.type == ARM_OP_IMM:
            return f"0x{o.imm & 0xFFFFFFFF:08X}u"
        if o.type == ARM_OP_REG:
            r = reg_idx(i, o)
            if r == 13:
                if not getattr(self, "_frame_declared", False):
                    self._frame_declared = True
                    self.locals.append(
                        "uint8_t _frame_nat[512]; (void)_frame_nat;")
                return "(uint32_t)(uintptr_t)_frame_nat"
            if r == 15:
                return f"0x{(i.address + 4) & ~3:08X}u"
            v = self.expr(r)
            sh = o.shift
            if sh.type:
                from capstone.arm import (ARM_SFT_LSL, ARM_SFT_LSR,
                                          ARM_SFT_ASR, ARM_SFT_ROR)
                if sh.type == ARM_SFT_LSL:
                    return f"({v} << {sh.value})" if sh.value else v
                if sh.type == ARM_SFT_LSR:
                    return f"({v} >> {sh.value})" if sh.value else v
                if sh.type == ARM_SFT_ASR:
                    return f"((uint32_t)((int32_t){v} >> {sh.value}))" \
                        if sh.value else v
                if sh.type == ARM_SFT_ROR:
                    return f"(({v} >> {sh.value}) | ({v} << {32 - sh.value}))" \
                        if sh.value else v
                raise Unsupported("register-amount operand shift in nat")
            return v
        raise Unsupported("operand kind in nat")

    # -- flag conditions from tracked state
    def cond(self, cc):
        if self.flag is None:
            raise Unsupported("branch with unknown flag state")
        kind = self.flag[0]
        if kind == "cmp":
            _, a, b = self.flag
            d = f"((int32_t)({a}) - (int32_t)({b}))"
            ovf = f"((({a} ^ {b}) & ({a} ^ {d})) >> 31 & 1u)"
            return {1: f"{a} == {b}", 2: f"{a} != {b}",
                    3: f"{a} >= {b}", 4: f"{a} < {b}",
                    5: f"(int32_t){d} < 0", 6: f"(int32_t){d} >= 0",
                    7: f"{ovf} != 0", 8: f"{ovf} == 0",
                    9: f"{a} > {b}", 10: f"{a} <= {b}",
                    11: f"(int32_t){a} >= (int32_t){b}",
                    12: f"(int32_t){a} < (int32_t){b}",
                    13: f"(int32_t){a} > (int32_t){b}",
                    14: f"(int32_t){a} <= (int32_t){b}", 15: "1"}[cc]
        if kind == "adds":
            _, a, b, e = self.flag
            s = f"((uint64_t){a} + {b})"
            ovf = (f"((({a} ^ {e}) & ({b} ^ {e})) >> 31 & 1u)")
            table = {1: f"{e} == 0", 2: f"{e} != 0",
                     3: f"({s} >> 32) != 0", 4: f"({s} >> 32) == 0",
                     5: f"(int32_t){e} < 0", 6: f"(int32_t){e} >= 0",
                     7: f"{ovf} != 0", 8: f"{ovf} == 0", 15: "1"}
            if cc not in table:
                raise Unsupported("adds condition")
            return table[cc]
        if kind == "cmn":
            _, s, a, b = self.flag
            r = f"((uint32_t){s})"
            table = {1: f"{r} == 0", 2: f"{r} != 0",
                     3: f"({s} >> 32) != 0", 4: f"({s} >> 32) == 0",
                     5: f"(int32_t){r} < 0", 6: f"(int32_t){r} >= 0",
                     15: "1"}
            if cc not in table:
                raise Unsupported("cmn condition")
            return table[cc]
        if kind == "tst":
            _, a, b = self.flag
            v = f"({a} & {b})"
            return {1: f"{v} == 0", 2: f"{v} != 0",
                    5: f"(int32_t){v} < 0", 6: f"(int32_t){v} >= 0",
                    15: "1"}.get(cc) or (_ for _ in ()).throw(
                        Unsupported("tst condition"))
        if kind == "alu0":
            _, v = self.flag
            return {1: f"{v} == 0", 2: f"{v} != 0",
                    5: f"(int32_t){v} < 0", 6: f"(int32_t){v} >= 0",
                    15: "1"}.get(cc) or (_ for _ in ()).throw(
                        Unsupported("alu0 condition"))
        raise Unsupported(f"flag kind {kind}")

    # -- per-insn translation; appends statements to out
    def insn(self, i, out):
        from capstone.arm import ARM_OP_REG, ARM_OP_IMM, ARM_OP_MEM
        m = base_mnemonic(i)
        ops = i.operands
        sf = sets_flags(i)

        def wrap(stmts):
            cc = self.fn.cc_of(i)
            if cc not in (0, 15):
                c = self.cond(cc)
                return [f"if ({c}) {{"] + [f"    {s}" for s in stmts] + ["}"]
            return stmts

        if m in ("push", "pop"):
            return
        if m in ("add", "sub") and len(ops) >= 2 and \
                reg_idx(i, ops[0]) == 13 and \
                (reg_idx(i, ops[1]) == 13 or
                 (len(ops) == 2 and ops[1].type == ARM_OP_IMM)):
            return
        if m in LOADS or m in STORES or m in ("ldrd", "strd"):
            out.extend(wrap(self.mem(i)))
            return
        if m in ("ldm", "stm"):
            raise Unsupported("ldm/stm in nat")
        if m in ("bl", "blx"):
            out.extend(wrap(self.call(i)))
            return
        if m in ("it", "itt", "ite", "ittt", "itte", "itet", "itttt",
                 "ittte", "itete", "ittee", "ittet", "nop", "yield",
                 "dmb", "dsb", "isb", "cpsid",
                 "cpsie", "sev", "wfe", "wfi"):
            return
        if m == "mrs":
            rd = reg_idx(i, ops[0])
            self.set_expr(rd, "0")
            return
        if m == "msr":
            return
        out.extend(wrap(self.alu(i, m, sf)))

    def call(self, i):
        from capstone.arm import ARM_OP_IMM
        # materialise live caller-saved exprs before the call
        out = []
        live = self.live_after(i)
        for r in (0, 1, 2, 3, 12):
            if r in live and r in self.exprs and \
                    self.exprs[r] not in (f"a{r}",) and \
                    not self.exprs[r].startswith("m"):
                name = self.fresh("m")
                self.locals.append(f"uint32_t {name};")
                out.append(f"{name} = {self.exprs[r]};")
                self.exprs[r] = name
        args = ", ".join(self.expr(r) for r in range(4))
        if i.operands[-1].type == ARM_OP_IMM:
            t = i.operands[-1].imm & ~1
            self.exts.add(t)
            call = f"ext_{t:08x}({args})"
        else:
            r = reg_idx(i, i.operands[-1])
            call = ("((uint32_t (*)(uint32_t, uint32_t, uint32_t, "
                    f"uint32_t))(uintptr_t){self.expr(r)})({args})")
        res = self.fresh("c")
        self.locals.append(f"uint32_t {res};")
        out.append(f"{res} = {call};")
        self.exprs[0] = res
        for r in (1, 2, 3, 12):
            if r not in live:
                self.exprs.pop(r, None)
        self.flag = None
        return out

    def live_after(self, insn):
        """Registers read later (any block, address order) before a
        write — a safe over-approximation for linear walks."""
        live = set()
        started = False
        for baddr in sorted(self.fn.blocks):
            for j in self.fn.blocks[baddr]:
                if j is insn:
                    started = True
                    continue
                if not started:
                    continue
                reads, writes = insn_rw(j)
                live |= (reads - writes)
                live -= writes
        return live

    def mem(self, i):
        from capstone.arm import ARM_OP_MEM
        m = base_mnemonic(i)
        mo = next(o for o in i.operands if o.type == ARM_OP_MEM)
        mem = mo.mem
        rd = reg_idx(i, i.operands[0])
        base_name = i.reg_name(mem.base)
        if base_name == "pc":
            if m not in LOADS:
                raise Unsupported("store pc-relative in nat")
            v = pool_word(((i.address + 4) & ~3) + mem.disp)
            self.set_expr(rd, f"0x{v:08X}u")
            return []
        if base_name == "sp":
            raise Unsupported("stack-slot access in nat")
        rb = reg_name_idx(base_name)
        if rb is None:
            raise Unsupported(f"mem base {base_name} in nat")
        bexpr = self.expr(rb)
        addr = f"((uint8_t *)(uintptr_t){bexpr}"
        if mem.disp:
            addr += f" + {mem.disp}"
        if mem.index:
            ir = reg_name_idx(i.reg_name(mem.index))
            iexpr = scaled_index(self.expr(ir), mo)
            addr += f" + {iexpr}"
        addr += ")"
        if i.writeback:
            raise Unsupported("writeback addressing in nat")
        if m in ("ldrd", "strd"):
            r2 = reg_idx(i, i.operands[1])
            if m == "ldrd":
                t1, t2 = self.fresh(), self.fresh()
                self.locals.append(f"uint32_t {t1}, {t2};")
                self.set_expr(rd, t1)
                self.set_expr(r2, t2)
                return [f"{t1} = *(uint32_t *)({addr});",
                        f"{t2} = *(uint32_t *)((uint8_t *)({addr}) + 4);"]
            return [f"*(uint32_t *)({addr}) = {self.expr(rd)};",
                    f"*(uint32_t *)((uint8_t *)({addr}) + 4) = "
                    f"{self.expr(r2)};"]
        if m in LOADS:
            ctype, _, sign = LOADS[m]
            t = self.fresh()
            self.locals.append(f"uint32_t {t};")
            if sign:
                self.set_expr(rd, f"(uint32_t)(int32_t)(*{ctype} *)0")  # placeholder
                self.exprs[rd] = t
                return [f"{t} = (uint32_t)(int32_t)(*({ctype} *)({addr}));"]
            self.exprs[rd] = t
            return [f"{t} = *({ctype} *)({addr});"]
        ctype = STORES[m]
        return [f"*({ctype} *)({addr}) = ({ctype}){self.expr(rd)};"]

    def _mem_shift(self, v, shift):
        from capstone.arm import ARM_SFT_LSL, ARM_SFT_LSR, ARM_SFT_ASR
        if shift.type == ARM_SFT_LSL:
            return f"({v} << {shift.value})"
        if shift.type == ARM_SFT_LSR:
            return f"({v} >> {shift.value})"
        if shift.type == ARM_SFT_ASR:
            return f"((uint32_t)((int32_t){v} >> {shift.value}))"
        raise Unsupported("mem shift in nat")

    def alu(self, i, m, sf):
        from capstone.arm import ARM_OP_REG, ARM_OP_IMM
        ops = i.operands
        out = []

        def val(o):
            return self.op_val(i, o)

        if m in ("cmp", "cmn"):
            a, b = val(ops[0]), val(ops[1])
            self.flag = ("cmp", a, b) if m == "cmp" else ("cmn", a, b)
            if m == "cmn":
                s = f"((uint64_t){a} + {b})"
                self.flag = ("cmn", s, a, b)
            return out
        if m in ("tst", "teq"):
            a, b = val(ops[0]), val(ops[1])
            self.flag = ("tst", a, b)
            return out
        if m == "movw":
            rd = reg_idx(i, ops[0])
            self.set_expr(rd, f"0x{ops[1].imm & 0xFFFF:04X}u")
            return out
        if m == "movt":
            rd = reg_idx(i, ops[0])
            cur = self.expr(rd)
            self.set_expr(rd, f"(({cur} & 0xFFFFu) | "
                              f"0x{(ops[1].imm & 0xFFFF) << 16:08X}u)")
            return out
        if m in ("bfi", "bfc"):
            rd = reg_idx(i, ops[0])
            lsb, width = ops[-2].imm, ops[-1].imm
            mask = f"0x{((1 << width) - 1) << lsb:08X}u"
            cur = self.expr(rd)
            if m == "bfc":
                self.set_expr(rd, f"({cur} & ~{mask})")
            else:
                rs = val(ops[1])
                self.set_expr(rd, f"(({cur} & ~{mask}) | "
                                  f"(({rs} << {lsb}) & {mask}))")
            return out
        if m in ("ubfx", "sbfx"):
            rd = reg_idx(i, ops[0])
            rs = val(ops[1])
            lsb, width = ops[2].imm, ops[3].imm
            if m == "ubfx":
                self.set_expr(rd, f"(({rs} >> {lsb}) & "
                                  f"0x{(1 << width) - 1:08X}u)")
            else:
                self.set_expr(rd, f"(uint32_t)((int32_t)({rs} << "
                                  f"{32 - lsb - width}) >> {32 - width})")
            return out
        if m == "clz":
            rd = reg_idx(i, ops[0])
            v = val(ops[1])
            self.set_expr(rd, f"({v} ? (uint32_t)__builtin_clz({v}) : 32u)")
            return out
        if m == "rev":
            rd = reg_idx(i, ops[0])
            self.set_expr(rd, f"__builtin_bswap32({val(ops[1])})")
            return out
        if m in ("uxtab", "uxtah", "sxtab", "sxtah"):
            # rd = rn + extend(rotate(rm)) (Task CN)
            rd = reg_idx(i, ops[0])
            a, b = val(ops[1]), val(ops[2])
            bits = 8 if m.endswith("tab") else 16
            if m.startswith("ux"):
                ext = f"({b} & 0x{(1 << bits) - 1:X}u)"
            else:
                ext = (f"(uint32_t)((int32_t)({b} << {32 - bits}) "
                       f">> {32 - bits})")
            L.append(f"{self.rv(rd)} = {a} + {ext};")
            return L
        if m in ("uxtb", "uxth", "sxtb", "sxth"):
            rd = reg_idx(i, ops[0])
            v = val(ops[1])
            bits = 8 if m.endswith("tb") else 16
            if m.startswith("ux"):
                self.set_expr(rd, f"({v} & 0x{(1 << bits) - 1:X}u)")
            else:
                self.set_expr(rd, f"(uint32_t)((int32_t)({v} << "
                                  f"{32 - bits}) >> {32 - bits})")
            if sf:
                self.flag = ("alu0", self.exprs[rd])
            return out
        if m == "mov":
            rd = reg_idx(i, ops[0])
            if rd in (13, 15):
                raise Unsupported("mov to sp/pc in nat")
            self.set_expr(rd, val(ops[1]))
            if sf:
                self.flag = ("alu0", self.exprs[rd])
            return out
        if m == "mvn":
            rd = reg_idx(i, ops[0])
            self.set_expr(rd, f"~{val(ops[1])}")
            if sf:
                self.flag = ("alu0", self.exprs[rd])
            return out
        if len(ops) == 3:
            rd, a, b = reg_idx(i, ops[0]), val(ops[1]), val(ops[2])
        elif len(ops) == 2:
            rd = reg_idx(i, ops[0])
            a, b = self.expr(rd), val(ops[1])
        else:
            raise Unsupported(f"alu arity {m} in nat")
        if rd in (13, 15):
            raise Unsupported("alu to sp/pc in nat")
        if m in ("add", "sub"):
            e = f"({a} + {b})" if m == "add" else f"({a} - {b})"
            self.set_expr(rd, e)
            if sf:
                self.flag = ("cmp", a, b) if m == "sub" else \
                    ("addf", a, b, e)
                if m == "add":
                    # conditions after adds: reuse cmp-style via sum
                    self.flag = ("adds", a, b, e)
            return out
        if m in ("adc", "sbc"):
            raise Unsupported("adc/sbc in nat")
        if m == "rsb":
            self.set_expr(rd, f"({b} - {a})")
            if sf:
                self.flag = ("adds", b, a, self.exprs[rd])
            return out
        if m in ("and", "orr", "eor", "bic"):
            op = {"and": "&", "orr": "|", "eor": "^"}.get(m)
            e = f"({a} & ~{b})" if m == "bic" else f"({a} {op} {b})"
            self.set_expr(rd, e)
            if sf:
                if ops[-1].shift.type:
                    raise Unsupported("shifted logical flags in nat")
                self.flag = ("alu0", e)
            return out
        if m == "mul":
            self.set_expr(rd, f"({a} * {b})")
            if sf:
                self.flag = ("alu0", self.exprs[rd])
            return out
        if m == "mla":
            c = val(i.operands[3])
            self.set_expr(rd, f"({a} * {b} + {c})")
            return out
        if m in ("lsl", "lsr", "asr"):
            amt = ops[2] if len(ops) == 3 else ops[1]
            if amt.type == ARM_OP_IMM:
                k = amt.imm & 0xFF
                if m == "lsl":
                    e = f"({a} << {k})" if k < 32 else "0"
                elif m == "lsr":
                    e = f"({a} >> {k})" if k < 32 else "0"
                else:
                    e = f"((uint32_t)((int32_t){a} >> {min(k, 31)}))"
                self.set_expr(rd, e)
            else:
                bv = val(amt)
                if m == "lsl":
                    e = f"({a} << ({bv} & 31u))"
                elif m == "lsr":
                    e = f"({a} >> ({bv} & 31u))"
                else:
                    e = f"((uint32_t)((int32_t){a} >> ({bv} & 31u)))"
                self.set_expr(rd, e)
            if sf:
                self.flag = ("alu0", self.exprs[rd])
            return out
        raise Unsupported(f"alu {m} in nat")

    # -- schema walk
    def is_return_block(self, baddr):
        blk = self.fn.blocks[baddr]
        if self.fn.successors(blk):
            return False
        return any(base_mnemonic(i) == "bx" or
                   (base_mnemonic(i) == "pop" and has_pc(i)) or
                   (base_mnemonic(i) == "b" and
                    not (self.fn.addr <= i.operands[-1].imm < self.fn.end))
                   for i in blk)

    def render(self, name, return_pair=False):
        # Task CN: a 64-bit-returning function (double soft-float)
        # must prove r1 as well as r0; the candidate then returns
        # uint64_t (r1:r0) so the runner can gate both words.
        fn = self.fn
        # reject back-edges
        for baddr, blk in fn.blocks.items():
            for s in fn.successors(blk):
                if s <= baddr:
                    raise Unsupported("back-edge in nat")
        order = sorted(fn.blocks)
        out = []
        idx = 0
        diamonds = 0
        walk_live = True
        while idx < len(order):
            baddr = order[idx]
            if not walk_live:
                # unreachable via the sequential walk: return
                # blocks were inlined at their branch sites and
                # diamond blocks were consumed by the diamond path
                idx += 1
                continue
            blk = fn.blocks[baddr]
            last = blk[-1]
            lm = base_mnemonic(last)
            body = blk[:-1] if self._is_branch(last) else blk
            for i in body:
                self.insn(i, out)
            if not self._is_branch(last):
                idx += 1
                continue
            # branch handling
            if mnorm(last) in ("cbz", "cbnz"):
                t = last.operands[-1].imm
                r = reg_idx(last, last.operands[0])
                c = f"{self.expr(r)} == 0" if mnorm(last) == "cbz" \
                    else f"{self.expr(r)} != 0"
                out.extend(self._branch_to(t, c, blk))
                idx += 1
                continue
            if lm == "bx" or (lm == "pop" and has_pc(last)):
                out.append(f"return {self.expr(0)};")
                walk_live = False
                idx += 1
                continue
            if lm == "b" or mnorm(last) in BRANCHES:
                t = last.operands[-1].imm
                inside = fn.addr <= t < fn.end
                if fn.cc_of(last) in (0, 15):
                    if not inside:
                        out.append(f"return {self.expr(0)};")
                        walk_live = False
                        idx += 1
                        continue
                    # unconditional forward jump: only to a return
                    # block (inline it) or the diamond join handled
                    # by the diamond path; else bail
                    raise Unsupported("unconditional forward branch "
                                      "in nat")
                c = self.cond(fn.cc_of(last))
                # diamond? fall-through block ends with b to the
                # block after the target block
                nxt = order[idx + 1] if idx + 1 < len(order) else None
                tgt_idx = order.index(t) if t in fn.blocks else None
                if nxt is not None and tgt_idx == idx + 2 and \
                        idx + 3 < len(order) and diamonds == 0:
                    join = order[idx + 3]
                    then_blk = fn.blocks[nxt]
                    else_blk = fn.blocks[t]
                    if self._diamond_ok(then_blk, else_blk, join):
                        out.extend(self._diamond(last, then_blk,
                                                 else_blk, join, c))
                        diamonds += 1
                        idx += 3
                        continue
                out.extend(self._branch_to(t, c, blk))
                idx += 1
                continue
            idx += 1
        if not out or not out[-1].startswith("return"):
            out.append(f"return {self.expr(0)};")
        decls = "".join(f"    {d}\n" for d in self.locals)
        extdecls = "".join(
            f"uint32_t ext_{t:08x}(uint32_t, uint32_t, uint32_t, "
            f"uint32_t);\n" for t in sorted(self.exts))
        src = (f"{extdecls}uint32_t {name}(uint32_t a0, uint32_t a1, "
               f"uint32_t a2, uint32_t a3)\n{{\n{decls}")
        src += "".join(f"    {s}\n" for s in out)
        src += "}\n"
        return src

    def _is_branch(self, i):
        return base_mnemonic(i) == "b" or mnorm(i) in BRANCHES or \
            mnorm(i) in ("cbz", "cbnz") or base_mnemonic(i) == "bx" or \
            (base_mnemonic(i) == "pop" and has_pc(i))

    def _branch_to(self, t, cond, from_blk):
        fn = self.fn
        if not (fn.addr <= t < fn.end):
            return [f"if ({cond}) return {self.expr(0)};"]
        if t not in fn.blocks or not self.is_return_block(t):
            raise Unsupported("conditional branch to non-return "
                              "block in nat")
        # inline the return block with a snapshot of the expr state
        saved = dict(self.exprs)
        saved_flag = self.flag
        out = [f"if ({cond}) {{"]
        blk = fn.blocks[t]
        for i in blk:
            if self._is_branch(i):
                if base_mnemonic(i) == "bx" or \
                        (base_mnemonic(i) == "pop" and has_pc(i)):
                    out.append(f"    return {self.expr(0)};")
                elif base_mnemonic(i) == "b" and \
                        not (fn.addr <= i.operands[-1].imm < fn.end):
                    out.append(f"    return {self.expr(0)};")
                continue
            tmp = []
            self.insn(i, tmp)
            out.extend(f"    {s}" for s in tmp)
        out.append("}")
        self.exprs = saved
        self.flag = saved_flag
        return out

    def _diamond_ok(self, then_blk, else_blk, join):
        # then block must end with unconditional b to join; else
        # block must fall through (or also branch) to join
        t_last = then_blk[-1]
        if not (base_mnemonic(t_last) == "b" and self.fn.cc_of(t_last) in (0, 15)
                and t_last.operands[-1].imm == join):
            return False
        e_last = else_blk[-1]
        if self._is_branch(e_last):
            return base_mnemonic(e_last) == "b" and \
                self.fn.cc_of(e_last) in (0, 15) and e_last.operands[-1].imm == join
        return True

    def _diamond(self, branch_insn, then_blk, else_blk, join, cond):
        saved = dict(self.exprs)
        saved_flag = self.flag
        # translate the branch-target (else) body on a snapshot
        else_stmts = []
        for i in else_blk:
            if self._is_branch(i):
                continue
            self.insn(i, else_stmts)
        else_exprs = dict(self.exprs)
        else_flag = self.flag
        self.exprs = dict(saved)
        self.flag = saved_flag
        # translate the fall-through (then) body on a snapshot
        then_stmts = []
        for i in then_blk:
            if self._is_branch(i):
                continue
            self.insn(i, then_stmts)
        then_exprs = dict(self.exprs)
        then_flag = self.flag
        # join materialisation for divergent registers
        joins = []
        self.exprs = dict(saved)
        for r in sorted(set(else_exprs) | set(then_exprs)):
            e_e = else_exprs.get(r)
            e_t = then_exprs.get(r)
            if e_e == e_t:
                if e_e is not None:
                    self.exprs[r] = e_e
                continue
            if e_e is None or e_t is None:
                raise Unsupported("diamond join: reg defined on "
                                  "one side only")
            name = self.fresh("j")
            self.locals.append(f"uint32_t {name};")
            joins.append((name, e_e, e_t))
            self.exprs[r] = name
        self.flag = else_flag if else_flag == then_flag else None
        out = [f"if ({cond}) {{"]
        out.extend(f"    {s}" for s in else_stmts)
        out.extend(f"    {n} = {e};" for n, e, _ in joins)
        out.append("} else {")
        out.extend(f"    {s}" for s in then_stmts)
        out.extend(f"    {n} = {e};" for n, _, e in joins)
        out.append("}")
        return out


def insn_rw(i):
    """(reads, writes) register sets for liveness (approx)."""
    from capstone.arm import ARM_OP_REG, ARM_OP_MEM
    m = base_mnemonic(i)
    reads, writes = set(), set()
    ops = i.operands
    if m in LOADS:
        if ops[-1].type == ARM_OP_MEM:
            b = reg_name_idx(i.reg_name(ops[-1].mem.base))
            if b is not None:
                reads.add(b)
            if ops[-1].mem.index:
                ix = reg_name_idx(i.reg_name(ops[-1].mem.index))
                if ix is not None:
                    reads.add(ix)
        r = reg_idx(i, ops[0])
        if r is not None:
            writes.add(r)
    elif m in STORES:
        r = reg_idx(i, ops[0])
        if r is not None:
            reads.add(r)
        if ops[-1].type == ARM_OP_MEM:
            b = reg_name_idx(i.reg_name(ops[-1].mem.base))
            if b is not None:
                reads.add(b)
            if ops[-1].mem.index:
                ix = reg_name_idx(i.reg_name(ops[-1].mem.index))
                if ix is not None:
                    reads.add(ix)
    elif m in ("bl", "blx"):
        reads |= {0, 1, 2, 3}
        writes.add(0)
    else:
        for k, o in enumerate(ops):
            if o.type == ARM_OP_REG:
                r = reg_idx(i, o)
                if r is None:
                    continue
                if k == 0 and m not in ("cmp", "cmn", "tst", "teq",
                                        "push"):
                    writes.add(r)
                else:
                    reads.add(r)
    return reads, writes


# ---------------------------------------------------------------- driver

def r0_dead_at_exits(fn):
    """Heuristic for the semantic runner's returns_value flag: True
    when no instruction other than a call writes r0 (so the value
    in r0 at exit is never a computed result)."""
    for blk in fn.blocks.values():
        for i in blk:
            m = base_mnemonic(i)
            if m in ("bl", "blx", "push", "pop", "cmp", "cmn", "tst",
                     "teq") or m in STORES or m == "b" or \
                    mnorm(i) in BRANCHES or mnorm(i) in ("cbz",
                                                             "cbnz"):
                continue
            if i.operands and i.operands[0].type == 1:  # REG
                if reg_idx(i, i.operands[0]) == 0:
                    return False
    return True


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--out-root", default="cwork")
    ap.add_argument("--min-size", type=int, default=32)
    ap.add_argument("--max-size", type=int, default=127)
    args = ap.parse_args()
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
    led = json.loads((DECOMP / "ledger.json").read_text())["functions"]
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    root = DECOMP / args.out_root
    nat_dir = root / "band-nat"
    sim_dir = root / "band-sim"
    nat_dir.mkdir(parents=True, exist_ok=True)
    sim_dir.mkdir(parents=True, exist_ok=True)
    nat_entries, sim_entries, skipped = [], [], []
    used_names = set()
    for key, row in sorted(led.items()):
        if row.get("tier") != "byte-identical-recompiled":
            continue
        if not (args.min_size <= row["size"] <= args.max_size):
            continue
        if row.get("c_conversion"):
            continue
        addr = row["address"]
        try:
            fn = Func(addr, row["size"], md)
        except Unsupported as e:
            skipped.append({"address": f"0x{addr:08x}",
                            "reason": f"cfg: {e}"})
            continue
        name = row.get("name") or f"func_{addr:08x}"
        if not name.isidentifier() or name in used_names:
            name = f"func_{addr:08x}"
        used_names.add(name)
        dis = "\n".join(f" *   0x{i.address:08x}  {i.mnemonic} {i.op_str}"
                        for _, i in sorted(fn.insns.items()))
        leaf = not fn.ext_calls and not any(
            (base_mnemonic(i) == "bx" and
             reg_idx(i, i.operands[0]) not in (14,)) or
            ((base_mnemonic(i) == "b" or mnorm(i) in BRANCHES) and
             not (addr <= i.operands[-1].imm < addr + row["size"]))
            for blk in fn.blocks.values() for i in blk)
        rv = not r0_dead_at_exits(fn)
        common = {"address": f"0x{addr:08x}", "symbol": name,
                  "size": row["size"], "leaf": leaf,
                  "returns_value": rv}
        # SIM (always attempted)
        try:
            sim = Sim(fn)
            body, helpers = sim.render(name)
            extdecls = "".join(
                f"uint32_t ext_{t:08x}(uint32_t, uint32_t, uint32_t, "
                f"uint32_t);\n" for t in sorted(fn.ext_calls))
            src = f"""/*
 * {name} — S865 CM4 image, flash 0x{addr:08X}, {row['size']} bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) from the original:
{dis}
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

{extdecls}{helpers}{body}"""
            fname = f"{name}__{addr:08x}.c"
            (sim_dir / fname).write_text(src)
            sim_entries.append({**common,
                                "source": f"cwork/band-sim/{fname}",
                                "group": "band-sim"})
        except Unsupported as e:
            skipped.append({"address": f"0x{addr:08x}",
                            "reason": f"sim: {e}"})
        # NAT (simple schemas only)
        try:
            nat = Nat(fn)
            body = nat.render(name)
            src = f"""/*
 * {name} — S865 CM4 image, flash 0x{addr:08X}, {row['size']} bytes.
 * GENERATED candidate (tools/gen_band.py, nat backend:
 * natural-expression translation) from the original:
{dis}
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

{body}"""
            fname = f"{name}__{addr:08x}.c"
            (nat_dir / fname).write_text(src)
            nat_entries.append({**common,
                                "source": f"cwork/band-nat/{fname}",
                                "group": "band-nat"})
        except Unsupported:
            pass
    for entries, mname in ((nat_entries, "band-nat-manifest.json"),
                           (sim_entries, "band-sim-manifest.json")):
        doc = {"purpose": "Task AR tranche-2 (32-127 B band): "
                          "generated candidates; proof via ae2_probe "
                          "ladder", "functions": entries}
        (root / mname).write_text(json.dumps(doc, indent=1))
    (root / "band-skipped.json").write_text(json.dumps(
        {"skipped": skipped}, indent=1))
    print(f"nat candidates: {len(nat_entries)}, "
          f"sim candidates: {len(sim_entries)}, skipped: {len(skipped)}")


if __name__ == "__main__":
    main()
