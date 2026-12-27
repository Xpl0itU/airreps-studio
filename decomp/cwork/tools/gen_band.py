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

# All IT forms: it + up to three t/e arms. (Task CO: tranche 2's
# list omitted itete/iteet/itee/... which the 128-511 B band uses;
# an unlisted IT mnemonic fell through to the ALU renderer.)
IT_MNS = ("it", "itt", "ite", "ittt", "itte", "itet", "itee",
          "itttt", "ittte", "ittet", "ittee", "itett", "itete",
          "iteet", "iteee")


def is_branch(i):
    """Conditional/unconditional branch, wide encoding included.
    (Task CO: `beq.w` etc. are not in BRANCHES as spelled, so the
    wide branches were neither followed by the CFG decoder nor
    rendered as branches.)"""
    return i.mnemonic.replace(".w", "") in BRANCHES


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
    def __init__(self, addr, size, md, lo=None, fold=frozenset()):
        self.addr = addr
        self.size = size
        self.end = addr + size
        # Task DW: descent floor. Default = the entry itself
        # (historical behaviour). A lower floor lets a wrapper
        # entry's descent follow a backward tail-branch into a
        # shared body below the entry (multi-entry candidates);
        # the entry stays `addr`, only the reachable-range floor
        # moves.
        self.lo = addr if lo is None else lo
        # Task HT: fold set — bl/blx-imm targets whose bodies
        # are folded into this Func as internal blocks (the
        # FP-cluster internal-helper contract: the callee
        # returns results in callee-saved registers and may
        # exit through the caller's frame, so the harness's
        # AAPCS callee abstraction cannot model it; folding
        # renders the helper's real blocks instead). Empty
        # (the default) changes nothing anywhere.
        self.fold = frozenset(t & ~1 for t in fold)
        self.fold_insns = set()  # insns first decoded by a fold descent
        self.fold_falls = set()  # fall-through addrs of fold call sites
        self.fold_blocks = set()  # block starts inside the fold region
        self.insns = {}          # addr -> insn
        self.tbb_targets = {}    # tbb/tbh addr -> [case targets]
        self.tbb_index = {}      # tbb/tbh addr -> index register
        self.wtab_targets = {}   # ldr pc,[rb,ri,lsl#2] addr -> targets
        self.wtab_index = {}     # ldr pc word-table addr -> index reg
        self.eff_cc = {}         # addr -> effective condition (IT arms)
        self.blocks = {}         # start addr -> [insn]
        self._decode(md)
        if self.fold:
            self._decode(md, seeds=sorted(self.fold),
                         mark=self.fold_insns)
            for a, i in self.insns.items():
                if self._is_fold_bl(i):
                    self.fold_falls.add(a + i.size)
        self._apply_it_conditions()
        self._split_blocks()
        if self.fold:
            self.fold_blocks = {
                st for st, blk in self.blocks.items()
                if blk and blk[0].address in self.fold_insns}
        self.ext_calls = set()   # addresses called via bl/blx-imm
        for i in self.insns.values():
            if i.mnemonic in ("bl", "blx") and i.operands and \
                    i.operands[-1].type == 2:  # IMM
                t = i.operands[-1].imm & ~1
                if t not in self.fold:
                    self.ext_calls.add(t)

    def _is_fold_bl(self, i):
        return bool(self.fold) and \
            i.mnemonic in ("bl", "blx") and i.operands and \
            i.operands[-1].type == 2 and \
            (i.operands[-1].imm & ~1) in self.fold

    def _decode(self, md, seeds=None, mark=None):
        """Recursive-descent disassembly: follow control flow only,
        so literal pools inside the span are never decoded as code.
        seeds/mark (Task HT): a second descent from the fold
        targets; addresses the main descent already decoded
        count as seen (never re-decoded, never marked), and
        every newly decoded address is added to `mark`."""
        work = [self.addr] if seeds is None else list(seeds)
        seen = set(self.insns) if mark is not None else set()
        while work:
            a = work.pop()
            prev = []            # linear-run predecessors (tbb guard)
            it_arms = 0          # IT arms remaining in this run
            while self.lo <= a < self.end and a not in seen:
                got = list(md.disasm(img_bytes(a, min(4, self.end - a))
                                     if False else
                                     img_bytes(a, self.end - a), a, count=1))
                if not got:
                    raise Unsupported(f"undecodable at 0x{a:08x}")
                i = got[0]
                seen.add(a)
                self.insns[a] = i
                if mark is not None:
                    mark.add(a)
                nxt = a + i.size
                m = base_mnemonic(i)
                # IT arms arrive with cc=AL (see _apply_it_conditions);
                # track the state machine inside the linear run so a
                # predicated return-form insn is not mistaken for an
                # unconditional exit.
                predicated = it_arms > 0
                if predicated:
                    it_arms -= 1
                if i.mnemonic.replace(".w", "") in IT_MNS:
                    it_arms = len(i.mnemonic.replace(".w", "")) - 1
                if m in ("tbb", "tbh"):
                    # Jump table: the bytes after the instruction
                    # are the table, never code. Case targets are
                    # the successors; there is no fall-through.
                    for tgt in self._tbb_table(i, prev):
                        if self.lo <= tgt < self.end:
                            work.append(tgt)
                    break
                prev.append(i)
                if is_branch(i):
                    t = i.operands[-1].imm
                    if self.lo <= t < self.end:
                        work.append(t)
                    if i.cc == 15 or m == "b" and i.cc == 15:
                        break  # unconditional: no fall-through
                    a = nxt
                    continue
                if i.mnemonic in ("cbz", "cbnz"):
                    t = i.operands[-1].imm
                    if self.lo <= t < self.end:
                        work.append(t)
                    a = nxt
                    continue
                if i.mnemonic == "bx":
                    if not predicated:
                        break
                    a = nxt
                    continue
                if base_mnemonic(i) == "pop" and has_pc(i):
                    if not predicated:
                        break
                    a = nxt
                    continue
                if is_load_pc(i):
                    # A word-table computed jump (ldr pc,
                    # [rb, ri, lsl #2] over an absolute-address
                    # table) has in-span case bodies as its
                    # successors; any other load into pc keeps
                    # the return treatment.
                    try:
                        tgts = self._wtab_table(i, prev)
                    except Unsupported:
                        tgts = None
                    if tgts:
                        for tgt in tgts:
                            if self.lo <= tgt < self.end:
                                work.append(tgt)
                    break
                a = nxt

    def _tbb_table(self, i, prev):
        """Case targets of a pc-relative tbb/tbh. Table length from
        the guarding cmp/bhi pair (cmp rX, #N; bhi default bounds
        the index to N, so N+1 entries); without a guard, scan
        entries while they land in-span and stop only where the
        table ends exactly at a case target, else Unsupported —
        a guessed length would silently invent/drop cases."""
        mo = i.operands[0]
        if i.reg_name(mo.mem.base) != "pc" or not mo.mem.index:
            raise Unsupported("tbb/tbh with non-pc base")
        idx = reg_name_idx(i.reg_name(mo.mem.index))
        half = base_mnemonic(i) == "tbh"
        base = i.address + 4     # Thumb PC value at the tbb
        count = None
        if len(prev) >= 2:
            b, c = prev[-1], prev[-2]
            if b.mnemonic.replace(".w", "") in ("bhi", "bhs") and \
                    base_mnemonic(c) == "cmp" and \
                    len(c.operands) == 2 and \
                    reg_idx(c, c.operands[0]) == idx and \
                    c.operands[1].type == 2:   # IMM
                n = c.operands[1].imm
                count = n + 1 if b.mnemonic.startswith("bhi") else n
        def entry(k):
            if half:
                return struct.unpack(
                    "<H", img_bytes(base + 2 * k, 2))[0]
            return img_bytes(base + k, 1)[0]
        if count is None:
            targets = []
            for k in range(256):
                tgt = base + 2 * entry(k)
                if not (self.lo <= tgt < self.end) or \
                        base <= tgt < base + (2 if half else 1) * (k + 1):
                    break
                targets.append(tgt)
            tab_end = base + (2 if half else 1) * len(targets)
            if len(targets) < 2 or tab_end not in targets:
                raise Unsupported("tbb/tbh without cmp/bhi guard")
            count = len(targets)
        targets = [base + 2 * entry(k) for k in range(count)]
        tab_end = base + (2 if half else 1) * count
        for tgt in targets:
            if not (self.lo <= tgt < self.end) or \
                    base <= tgt < tab_end:
                raise Unsupported(
                    f"tbb/tbh case target 0x{tgt:08x} out of span")
        self.tbb_targets[i.address] = targets
        self.tbb_index[i.address] = idx
        return targets

    def _wtab_table(self, i, prev):
        """Case targets of a word-table computed jump:
        ldr.w pc, [rb, ri, lsl #2] over a table of absolute
        (thumb-bit) addresses — the compiler's position-dependent
        switch idiom. Table length from the guarding cmp/bhi pair
        on the index register (same convention as _tbb_table);
        the table base is the value the base register is
        materialised with inside this linear run (adr / add-pc /
        ldr-literal / movw[+movt] / mov from a materialised reg).
        Anything less determined raises Unsupported — a guessed
        base or length would silently invent/drop cases."""
        from capstone.arm import (ARM_OP_REG, ARM_OP_IMM, ARM_OP_MEM,
                                  ARM_SFT_LSL)
        if base_mnemonic(i) != "ldr":
            raise Unsupported("word-table jump is not a word load")
        mo = next((o for o in i.operands if o.type == ARM_OP_MEM),
                  None)
        if mo is None or not mo.mem.index or mo.mem.disp:
            raise Unsupported("word-table jump without index/disp")
        if mo.shift.type != ARM_SFT_LSL or mo.shift.value != 2:
            raise Unsupported("word-table index not lsl #2")
        if i.reg_name(mo.mem.base) == "pc":
            raise Unsupported("word-table jump with pc base")
        idx = reg_name_idx(i.reg_name(mo.mem.index))
        rb = reg_name_idx(i.reg_name(mo.mem.base))

        def const_of(reg, upto, seen=()):
            """Value reg is materialised with in prev[:upto], from
            its last write in that window; None when not a
            compile-time constant there."""
            if reg in seen:
                return None
            for j in range(upto - 1, -1, -1):
                p = prev[j]
                if not p.operands or p.operands[0].type != ARM_OP_REG \
                        or reg_idx(p, p.operands[0]) != reg:
                    continue
                pm = base_mnemonic(p)
                if pm == "adr" and len(p.operands) == 2 and \
                        p.operands[1].type == ARM_OP_IMM:
                    return ((p.address + 4) & ~3) + p.operands[1].imm
                if pm == "add" and len(p.operands) == 3 and \
                        reg_idx(p, p.operands[1]) == 15 and \
                        p.operands[2].type == ARM_OP_IMM:
                    return ((p.address + 4) & ~3) + p.operands[2].imm
                if pm == "ldr":
                    pmo = next((o for o in p.operands
                                if o.type == ARM_OP_MEM), None)
                    if pmo is not None and \
                            p.reg_name(pmo.mem.base) == "pc":
                        return pool_word(((p.address + 4) & ~3)
                                         + pmo.mem.disp)
                    return None
                if pm == "movw" and len(p.operands) == 2 and \
                        p.operands[1].type == ARM_OP_IMM:
                    v = p.operands[1].imm & 0xFFFF
                    for q in prev[j + 1:upto]:
                        if q.operands and \
                                q.operands[0].type == ARM_OP_REG and \
                                reg_idx(q, q.operands[0]) == reg:
                            if base_mnemonic(q) == "movt" and \
                                    len(q.operands) == 2 and \
                                    q.operands[1].type == ARM_OP_IMM:
                                v |= (q.operands[1].imm & 0xFFFF) << 16
                            break
                    return v
                if pm == "mov" and len(p.operands) == 2:
                    if p.operands[1].type == ARM_OP_IMM:
                        return p.operands[1].imm
                    if p.operands[1].type == ARM_OP_REG:
                        return const_of(reg_idx(p, p.operands[1]),
                                        j, seen + (reg,))
                    return None
                if pm in ("cmp", "cmn", "tst", "teq", "str", "strb",
                          "strh", "push"):
                    continue    # reads reg, does not write it
                return None     # any other write: not a constant
            return None

        table = const_of(rb, len(prev))
        if table is None:
            raise Unsupported("word-table base not constant in run")
        count = None
        for j in range(len(prev) - 1, 0, -1):
            b = prev[j]
            if b.mnemonic.replace(".w", "") not in ("bhi", "bhs"):
                continue
            c = prev[j - 1]
            if base_mnemonic(c) == "cmp" and len(c.operands) == 2 \
                    and reg_idx(c, c.operands[0]) == idx and \
                    c.operands[1].type == ARM_OP_IMM:
                n = c.operands[1].imm
                count = n + 1 if b.mnemonic.startswith("bhi") else n
                break
        if count is None:
            raise Unsupported("word-table jump without cmp/bhi guard")
        targets = []
        for k in range(count):
            entry = struct.unpack(
                "<I", img_bytes(table + 4 * k, 4))[0]
            tgt = entry & ~1
            if not (self.lo <= tgt < self.end) or \
                    table <= tgt < table + 4 * count:
                raise Unsupported(
                    f"word-table case target 0x{tgt:08x} out of span")
            targets.append(tgt)
        self.wtab_targets[i.address] = targets
        self.wtab_index[i.address] = idx
        return targets

    # capstone only propagates IT conditions when disassembling a
    # stream; this decoder works one instruction at a time, so the
    # arm instructions arrive with cc=AL and the bare mnemonic.
    # Reconstruct the IT state machine over the decoded map and
    # write each arm's effective condition back into its .cc —
    # every consumer (wrap, branch, delta tracking) keys off .cc.
    _IT_MNS = IT_MNS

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
            if m in ("tbb", "tbh"):
                for t in self.tbb_targets.get(a, []):
                    if t in self.insns:
                        leaders.add(t)
            elif is_branch(i) or i.mnemonic in ("cbz", "cbnz"):
                t = i.operands[-1].imm
                if t in self.insns:
                    leaders.add(t)
                if a + i.size in self.insns:
                    leaders.add(a + i.size)
            if a in self.wtab_targets:
                for t in self.wtab_targets[a]:
                    if t in self.insns:
                        leaders.add(t)
            if i.mnemonic == "bx" or (base_mnemonic(i) == "pop"
                                      and has_pc(i)) or is_load_pc(i):
                if a + i.size in self.insns:
                    leaders.add(a + i.size)
            if self._is_fold_bl(i):
                # Task HT: the fold target needs a label to
                # jump to, and the call's fall-through needs
                # one for the folded region's bx lr to return
                # to.
                t = i.operands[-1].imm & ~1
                if t in self.insns:
                    leaders.add(t)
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
        if self._is_fold_bl(last):
            # Task HT: a folded call edges to the folded
            # body (with the call-site sp delta — the helper
            # shares the caller's frame) and, when predicated,
            # to its fall-through.
            t = last.operands[-1].imm & ~1
            if t in self.blocks:
                out.append(t)
            if self.cc_of(last) != 15 and fall in self.blocks:
                out.append(fall)
            return out
        if blk[0].address in self.fold_blocks and \
                last.mnemonic == "bx" and last.operands and \
                last.operands[-1].type == 1 and \
                reg_name_idx(last.reg_name(
                    last.operands[-1].reg)) == 14:
            # Task HT: a folded region's bx lr returns to
            # the fold call sites' fall-throughs (sp delta
            # unchanged), plus its own fall-through when
            # predicated.
            out.extend(f for f in sorted(self.fold_falls)
                       if f in self.blocks)
            if self.cc_of(last) not in (0, 15) and \
                    fall in self.blocks:
                out.append(fall)
            return out
        if m in ("tbb", "tbh"):
            out.extend(t for t in self.tbb_targets.get(last.address, [])
                       if t in self.blocks)
        elif is_branch(last):
            t = last.operands[-1].imm
            if t in self.blocks:
                out.append(t)
            if self.cc_of(last) != 15 and fall in self.blocks:
                out.append(fall)
        elif last.mnemonic in ("cbz", "cbnz"):
            t = last.operands[-1].imm
            if t in self.blocks:
                out.append(t)
            if fall in self.blocks:
                out.append(fall)
        elif last.address in self.wtab_targets:
            out.extend(t for t in self.wtab_targets[last.address]
                       if t in self.blocks)
        elif last.mnemonic == "bx" or (base_mnemonic(last) == "pop"
                                       and has_pc(last)) or \
                is_load_pc(last):
            # a predicated return-form insn also falls through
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
              "orn", "udiv", "sdiv", "rrx")


def base_mnemonic(i):
    m = i.mnemonic.replace(".w", "")
    for cc in ("eq", "ne", "cs", "hs", "cc", "lo", "mi", "pl", "vs",
               "vc", "hi", "ls", "ge", "lt", "gt", "le"):
        if m.endswith(cc) and len(m) > len(cc):
            stem = m[:-len(cc)]
            if stem in _ALU_STEMS:
                return stem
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


_FLAGS_MN = ("adds", "subs", "movs", "ands", "orrs", "eors",
             "orns", "bics", "lsls", "lsrs", "asrs", "rors",
             "muls", "adcs", "sbcs", "rsbs", "mvns", "rrxs",
             "cmp", "cmn", "tst", "teq")


def sets_flags(i):
    m = i.mnemonic.replace(".w", "")
    if m in _FLAGS_MN:
        return True
    if getattr(i, "update_flags", False):
        # Task HM: capstone reports update_flags for the
        # whole 32-bit (T3) data-processing group whether
        # or not the encoding's S bit is set — convicted
        # on 0x081ca7ca (adc at 0x081ca7ca: S bit 0,
        # mnemonic without 's', update_flags True; the
        # Task HL trace shows APSR unchanged across it,
        # and the render's flag write clobbered the C a
        # later bhs consumes). For a 32-bit ALU encoding
        # the mnemonic is the authority (every S form is
        # in _FLAGS_MN above); update_flags is trusted
        # only for 16-bit encodings, which carry no S bit
        # to misreport.
        if i.size == 4 and base_mnemonic(i) in _ALU_STEMS:
            return False
        return True
    return False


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
# Task DZ: the helpers MUST inline at every call site. At -Os
# GCC otherwise emits out-of-line clones (sh_lsl.constprop.0) as
# separate .text.* sections; the candidate extraction returns
# only the function's own section, so a call to a clone lands
# past the candidate blob and the harness's callee abstraction
# silently no-ops it (the func_082b506c case-104 FAIL, see
# RESULTS-DZ §1). cprobe's extraction tripwires now also raise
# if any candidate still branches into an orphan section.
# Task FI: the FP-arithmetic tier. Records declared in
# FP_HARD (int addresses; membership is explicit and
# per-record, declared in verify_ej.py's Task FI section)
# render their FP arithmetic instructions as C float
# arithmetic (Sim.render_fp_arith) and build hard-float
# (verify_dn.build_cand), so each rendered op lowers to
# the single VFP instruction it renders. Every other
# record is untouched: the render branch below raises
# Unsupported at the FP insn exactly as before, and the
# build keeps the soft-float flags.
FP_HARD = set()

FP_ARITH_MNS = ("vadd.f32", "vsub.f32", "vmul.f32",
                "vdiv.f32", "vfma.f32", "vnmul.f32",
                "vcvt.f32.s32", "vcvt.f32.u32",
                "vcvt.s32.f32", "vcvt.u32.f32")

# Task FI: the entry-register model. A function that
# reads its own pushed callee-saved save area back as
# data consumes the INCOMING r4-r12 values; the plain
# render zero-initialises those locals, so the readback
# diverges from the original, whose save area holds the
# runner-seeded register values (convicted on
# 0x0829aa14, RESULTS-FI §2: the entry push stores
# regs_in[6]=0x300003f4, a later ldrh reads its high
# half back as table data). For records declared here,
# the r4-r12 locals initialise from a runner-seeded
# page (ENTRY_REGS_ADDR, written from regs_in[4:13]
# plus the entry LR as a tenth word by
# ae2_probe._run_vma and verify_dn.dn_run on every run
# of a declared record, both sides alike: the page is
# an environment input like the seeded RAM windows,
# outside every compared window, so even a wild-pointer
# read of it returns identical bytes to both sides).
# Inert for every
# other record: locals keep `= 0` and the page is never
# mapped.
ENTRY_REGS = set()
ENTRY_REGS_ADDR = 0x50000000

FP_HELPERS = """
static inline __attribute__((always_inline)) float _f32(uint32_t b)
{   float f; __builtin_memcpy(&f, &b, 4); return f; }
static inline __attribute__((always_inline)) uint32_t _u32f(float f)
{   uint32_t b; __builtin_memcpy(&b, &f, 4); return b; }
"""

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
static inline __attribute__((always_inline)) uint32_t sh_rrx(uint32_t v, uint32_t c)
{   _shc = (int)(v & 1u); return (c << 31) | (v >> 1); }
static inline __attribute__((always_inline)) uint32_t sh_ror(uint32_t v, uint32_t n)
{   uint32_t m;
    n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    m = n & 31u;
    if (m == 0) { _shc = (int)((v >> 31) & 1u); return v; }
    v = (v >> m) | (v << (32 - m)); _shc = (int)((v >> 31) & 1u); return v; }
"""


class Sim:
    def __init__(self, fn):
        self.fn = fn
        self.lines = []
        self._need_fp = False
        self.delta_in = {}
        self.prov_in = {}
        self._prov = {}
        self._compute_deltas()

    # -- register naming
    @staticmethod
    def rv(r):
        return "lr_" if r == 14 else f"r{r}"

    def _sp_effect(self, i, delta):
        m = base_mnemonic(i)
        from capstone.arm import ARM_OP_REG, ARM_OP_IMM
        # Task FH: sp-provenance tracking for the mov-sp
        # frame-restore forms. prov[r] = k means r is known
        # to hold (entry sp) + k. Only the enumerated forms
        # set or adjust it; every other register write
        # clears it. `mov sp, rX` with prov[X] known
        # resolves the delta statically; with prov unknown
        # it raises exactly as before this tracking existed,
        # so no previously-generating record changes.
        prov = self._prov
        ops = i.operands

        def _ri(o):
            return reg_idx(i, o) if o.type == ARM_OP_REG \
                else None

        if m == "mov" and len(ops) == 2:
            rd, rs = _ri(ops[0]), _ri(ops[1])
            if rd == 13:
                if rs is not None and rs in prov:
                    return prov[rs]
                raise Unsupported("mov into sp")
            if rd is not None:
                if rs == 13:
                    prov[rd] = delta
                elif rs is not None and rs in prov:
                    prov[rd] = prov[rs]
                else:
                    prov.pop(rd, None)
            return delta
        if m in ("add", "sub") and len(ops) == 3 and \
                ops[2].type == ARM_OP_IMM:
            rd, rs = _ri(ops[0]), _ri(ops[1])
            if rd is not None and rd != 13:
                base = delta if rs == 13 else prov.get(rs)
                if base is not None:
                    prov[rd] = base + ops[2].imm \
                        if m == "add" else base - ops[2].imm
                else:
                    prov.pop(rd, None)
        elif m in ("bl", "blx"):
            for r in (0, 1, 2, 3, 12, 14):
                prov.pop(r, None)
        elif m == "pop":
            for o in ops:
                r = _ri(o)
                if r is not None:
                    prov.pop(r, None)
        elif m in ("ldm", "ldmdb"):
            for o in ops[1:]:
                r = _ri(o)
                if r is not None:
                    prov.pop(r, None)
            rb = _ri(ops[0])
            if i.writeback and rb is not None and rb in prov:
                prov[rb] += (4 * (len(ops) - 1) if m == "ldm"
                             else -4 * (len(ops) - 1))
        elif ops and ops[0].type == ARM_OP_REG and \
                m not in ("cmp", "cmn", "tst", "teq", "str",
                          "strb", "strh", "stm", "stmdb",
                          "push", "vpush", "vstr", "vstmia") \
                and not is_branch(i):
            r = _ri(ops[0])
            if r is not None and r != 13:
                prov.pop(r, None)
        if m == "push":
            return delta - 4 * len(i.operands)
        if m == "pop":
            return delta + 4 * len(i.operands)
        if m == "vpush":
            return delta - 8 * len(i.operands)
        if m == "vpop":
            return delta + 8 * len(i.operands)
        if m in ("add", "sub") and len(i.operands) >= 2 and \
                reg_idx(i, i.operands[0]) == 13:
            if len(i.operands) == 2 and \
                    i.operands[1].type == ARM_OP_IMM:
                d = i.operands[1].imm
                return delta + d if m == "add" else delta - d
            if len(i.operands) == 3 and \
                    reg_idx(i, i.operands[1]) == 13 and \
                    i.operands[2].type == ARM_OP_IMM:
                d = i.operands[2].imm
                return delta + d if m == "add" else delta - d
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
        if m in ("ldm", "stm", "ldmdb", "stmdb") and \
                i.writeback and \
                reg_idx(i, i.operands[0]) == 13:
            n = 4 * (len(i.operands) - 1)
            return delta + n if m == "ldm" else delta - n
        return delta

    def _compute_deltas(self):
        fn = self.fn
        self.delta_in = {fn.addr: 0}
        self.prov_in = {fn.addr: {}}
        work = [fn.addr]
        delta_out = {}
        while work:
            b = work.pop()
            d = self.delta_in[b]
            self._prov = dict(self.prov_in[b])
            for i in fn.blocks[b]:
                if self.fn.cc_of(i) not in (0, 15):
                    # predicated sp effect would be data-dependent
                    before = d
                    snap = dict(self._prov)
                    d2 = self._sp_effect(i, d)
                    # Task FH: a predicated register write is
                    # conditional — restore the provenance
                    # snapshot and clear the written register.
                    self._prov = snap
                    if i.operands:
                        from capstone.arm import ARM_OP_REG
                        if i.operands[0].type == ARM_OP_REG:
                            r = reg_idx(i, i.operands[0])
                            if r is not None and r != 13:
                                self._prov.pop(r, None)
                    if d2 != before:
                        # Exception: a predicated pop {..., pc} is
                        # a conditional return — the taken arm
                        # leaves the function, so the sp change
                        # never propagates and the fall-through
                        # path keeps the incoming delta.
                        if base_mnemonic(i) == "pop" and has_pc(i):
                            continue
                        raise Unsupported("predicated sp-changing insn")
                    continue
                d = self._sp_effect(i, d)
            delta_out[b] = d
            out_prov = dict(self._prov)
            for s in fn.successors(fn.blocks[b]):
                if s in self.delta_in:
                    if self.delta_in[s] != d:
                        raise Unsupported(
                            f"sp delta mismatch at 0x{s:08x}")
                    merged = {r: v for r, v in out_prov.items()
                              if self.prov_in[s].get(r) == v}
                    if merged != self.prov_in[s]:
                        self.prov_in[s] = merged
                        work.append(s)
                else:
                    self.delta_in[s] = d
                    self.prov_in[s] = out_prov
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
                # Task FH: [sp, rm, lsl #n] — the frame base
                # is static, only the index is dynamic.
                ir = reg_name_idx(i.reg_name(mem.index))
                iexpr = scaled_index(self.rv(ir), o)
                idx = (f"(_frame + {FRAME_PAD + delta + mem.disp}"
                       f" + {iexpr})")
                return ("ea", (idx, 13, None))
            # writeback on sp is owned by the delta tracker; the
            # access itself uses the pre- or post-adjust offset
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

    def emit_addsub_noflags(self, a, b, is_sub, carry_in):
        # Task HM (RESULTS-HL exp 1): a non-S adc/sbc must
        # compute its result WITH the carry-in but leave
        # the modelled flags untouched — the encoding does
        # not update APSR. The pre-HM render routed every
        # adc/sbc through emit_addsub_flags, clobbering a
        # flag a later branch consumes (convicted on
        # 0x081ca76c's non-S adc at 0x081ca7ca).
        L = self.lines
        if not is_sub:
            cin = f" + {carry_in}" if carry_in else ""
            L.append(f"{{ uint64_t _s = (uint64_t)({a}) + "
                     f"({b}){cin};")
            L.append("  _res = (uint32_t)_s; }")
        else:
            bin_ = f" - {carry_in}" if carry_in else ""
            L.append(f"{{ int64_t _d = (int64_t)({a}) - "
                     f"({b}){bin_};")
            L.append("  _res = (uint32_t)_d; }")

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
        if sf and i.address in self.fn.eff_cc and i.size == 2 and \
                m not in ("cmp", "cmn", "tst", "teq"):
            # Inside an IT block, a 16-bit data-processing
            # instruction does not update the flags (only the
            # compare/test class does); a 32-bit encoding carries
            # an explicit S bit and updates normally. The
            # one-insn-at-a-time decode reports the standalone
            # update_flags, which is wrong in IT context for the
            # 16-bit forms — capstone's stream decode and the
            # hardware both suppress it (Task DR, func_081ca1ac:
            # 16-bit rsb at 0x081ca1e0 vs 32-bit lsrs.w at
            # 0x081ca2be).
            sf = False

        def val(o):
            return self.op_val(i, o)

        def wrap(stmts):
            cc = self.fn.cc_of(i)
            if cc not in (0, 15):
                # IT arms: the condition is evaluated against
                # the LIVE flags as they stand when the arm
                # executes — a flag-setting arm (compare/test
                # class, or a 32-bit S form, per the suppression
                # rule in render_insn) updates the flags and
                # later arms see the new values. Proven by Task
                # DW's Unicorn PC trace on func_081ca468: the
                # andsne arm at 0x081ca478 sets Z=1 and the
                # teqne/eorne/bxne arms are then skipped in
                # the original. This supersedes the Task AR
                # latch reading (a snapshot taken at the IT
                # instruction, via func_0821ff1c); that record
                # was re-verified under live semantics in the
                # Task DY sweep with no verdict change.
                return [f"if ({cond_expr(cc, 'f')}) {{"] + \
                    [f"    {s}" for s in stmts] + ["}"]
            return stmts

        # frame ops
        if m == "push":
            regs = [reg_idx(i, o) for o in ops]
            n = len(regs)
            for k, r in enumerate(sorted(regs)):
                idx = FRAME_PAD + delta - 4 * n + 4 * k
                if r == 14:
                    L.append(f"*(uint32_t *)(_frame + {idx}) = lr_;")
                elif r == 15:
                    L.append(f"*(uint32_t *)(_frame + {idx}) = 0;")
                else:
                    L.append(f"*(uint32_t *)(_frame + {idx}) = {self.rv(r)};")
            return wrap(L)
        if m == "pop":
            regs = [reg_idx(i, o) for o in ops]
            n = len(regs)
            ret = False
            for k, r in enumerate(sorted(regs)):
                idx = FRAME_PAD + delta + 4 * k
                if r == 15:
                    ret = True
                elif r == 14:
                    L.append(f"lr_ = *(uint32_t *)(_frame + {idx});")
                else:
                    L.append(f"{self.rv(r)} = *(uint32_t *)(_frame + {idx});")
            if ret:
                L.append("return r0;")
            return wrap(L)
        if m in ("add", "sub") and len(ops) >= 2 and \
                reg_idx(i, ops[0]) == 13 and \
                (reg_idx(i, ops[1]) == 13 or
                 (len(ops) == 2 and ops[1].type == ARM_OP_IMM)):
            return []  # pure sp adjustment: tracked, no code
        if m == "mov" and len(ops) == 2 and \
                reg_idx(i, ops[0]) == 13:
            # Task FH: mov sp, rX with statically known
            # provenance (checked in _sp_effect): tracked,
            # no code — the delta already carries it.
            return []
        if i.address in self.fn.wtab_targets:
            idx = self.fn.wtab_index[i.address]
            L.append(f"switch ({self.rv(idx)}) {{")
            for k, tgt in enumerate(self.fn.wtab_targets[i.address]):
                L.append(f"case {k}: goto L{tgt:08x};")
            # Out-of-table index: unreachable under the cmp/bhi
            # guard that sized the table (same treatment as
            # tbb/tbh above).
            L.append("default: return r0; }")
            return wrap(L)
        if m in LOADS or m in STORES or m in ("ldrd", "strd"):
            return wrap(self.render_mem(i, delta))
        if m in ("ldm", "stm", "ldmdb", "stmdb"):
            return wrap(self.render_ldm_stm(i, delta))
        if m in ("vldr", "vstr", "vldmia", "vstmia"):
            return wrap(self.render_vmem(i, delta))
        if m in ("bl", "blx") and ops and \
                ops[-1].type == ARM_OP_IMM and \
                (ops[-1].imm & ~1) in self.fn.fold:
            # Task HT: a folded call — jump into the folded
            # body with the return fall-through recorded;
            # the folded region's bx lr dispatches back on
            # _fold_ret. The helper shares this function's
            # register file and frame by construction (it is
            # rendered as blocks of this same function), which
            # is exactly its hardware contract.
            t = ops[-1].imm & ~1
            fall = i.address + i.size
            L.append(f"_fold_ret = 0x{fall:08x};")
            L.append(f"goto L{t:08x};")
            return wrap(L)
        if m == "bl":
            t = ops[-1].imm & ~1
            # Task FJ: a call to the function's OWN entry is
            # recursion, not an external call — rendering it
            # ext_ handed it to the harness's callee
            # abstraction, which returns without executing
            # it, so the candidate never performed the
            # recursion's side effects and looped forever
            # re-taking the recursive branch (0x082eddb8:
            # four self-calls; candidate non-return at every
            # cap while the original completes). Render a
            # real recursive call to the candidate itself;
            # the harness executes it in-span exactly like
            # the original's.
            if t == self.fn.addr:
                L.append(f"r0 = func_{t:08x}(r0, r1, r2, r3);")
            else:
                L.append(f"r0 = ext_{t:08x}(r0, r1, r2, r3);")
            return wrap(L)
        if m == "blx":
            if ops[-1].type == ARM_OP_IMM:
                t = ops[-1].imm & ~1
                if t == self.fn.addr:
                    L.append(f"r0 = func_{t:08x}(r0, r1, r2, r3);")
                else:
                    L.append(f"r0 = ext_{t:08x}(r0, r1, r2, r3);")
            else:
                r = reg_idx(i, ops[-1])
                L.append("r0 = ((uint32_t (*)(uint32_t, uint32_t, "
                         f"uint32_t, uint32_t))(uintptr_t){self.rv(r)})"
                         "(r0, r1, r2, r3);")
            return wrap(L)
        if m == "bx":
            # Task DW: a predicated bx (IT arm) is a conditional
            # return — wrap() applies the latched condition, as
            # every other render path does. Unconditional bx
            # renders exactly as before.
            if i.address in self.fn.fold_insns and ops and \
                    ops[-1].type == ARM_OP_REG and \
                    reg_idx(i, ops[-1]) == 14:
                # Task HT: inside the folded region, bx lr
                # returns to the fold call site whose
                # fall-through _fold_ret records — dispatch
                # on it. (Any other bx in the region keeps
                # the plain return render below.)
                sw = ["switch (_fold_ret) {"]
                for f in sorted(self.fn.fold_falls):
                    sw.append(f"case 0x{f:08x}: goto L{f:08x};")
                sw.append("default: return r0; }")
                return wrap(sw)
            return wrap(["return r0;"])
        if is_branch(i):
            return self.render_branch(i)
        if m in ("tbb", "tbh"):
            idx = self.fn.tbb_index[i.address]
            L.append(f"switch ({self.rv(idx)}) {{")
            for k, tgt in enumerate(self.fn.tbb_targets[i.address]):
                L.append(f"case {k}: goto L{tgt:08x};")
            # Out-of-table index: unreachable under the cmp/bhi
            # guard that sized the table; the original would jump
            # through table-adjacent bytes, which no proof case
            # may rely on.
            L.append("default: return r0; }")
            return wrap(L)
        if m in ("vpush", "vpop"):
            # d-reg save/restore modelled on the frame + s-reg
            # locals (the band's only VFP use is d8 as a save slot
            # for a core register across calls).
            n = len(ops)
            for k, o in enumerate(ops):
                dn = int(i.reg_name(o.reg)[1:])
                idx = FRAME_PAD + delta - 8 * n + 8 * k \
                    if m == "vpush" else FRAME_PAD + delta + 8 * k
                if m == "vpush":
                    L.append(f"*(uint32_t *)(_frame + {idx}) = "
                             f"s{2 * dn};")
                    L.append(f"*(uint32_t *)(_frame + {idx + 4}) = "
                             f"s{2 * dn + 1};")
                else:
                    L.append(f"s{2 * dn} = "
                             f"*(uint32_t *)(_frame + {idx});")
                    L.append(f"s{2 * dn + 1} = "
                             f"*(uint32_t *)(_frame + {idx + 4});")
            return wrap(L)
        if m in ("vmov", "vmov.f32"):
            # Task FH: extended forms on the bit-pattern
            # s-reg model — d-reg <-> core-reg pair moves
            # and the f32 immediate form (IEEE bits emitted
            # as a constant).
            from capstone.arm import ARM_OP_FP as _FP
            if len(ops) == 2 and ops[1].type == _FP:
                import struct as _st
                bits = _st.unpack("<I", _st.pack(
                    "<f", ops[1].fp))[0]
                L.append(f"s{int(i.reg_name(ops[0].reg)[1:])}"
                         f" = 0x{bits:08X}u;")
                return wrap(L)
            names = [i.reg_name(o.reg) for o in ops]
            if any(nm.startswith("d") for nm in names):
                if names[0].startswith("d"):
                    dn = int(names[0][1:])
                    L.append(f"s{2 * dn} = "
                             f"{self.rv(reg_name_idx(names[1]))};")
                    L.append(f"s{2 * dn + 1} = "
                             f"{self.rv(reg_name_idx(names[2]))};")
                else:
                    dn = int(names[2][1:])
                    L.append(f"{self.rv(reg_name_idx(names[0]))}"
                             f" = s{2 * dn};")
                    L.append(f"{self.rv(reg_name_idx(names[1]))}"
                             f" = s{2 * dn + 1};")
                return wrap(L)
            a, b = names[0], names[1]
            def vr(nm):
                if nm.startswith("s") and nm[1:].isdigit():
                    return nm
                r = reg_name_idx(nm)
                if r is None or r >= 13:
                    raise Unsupported(f"vmov operand {nm}")
                return self.rv(r)
            L.append(f"{vr(a)} = {vr(b)};")
            return wrap(L)
        if i.mnemonic in ("cbz", "cbnz"):
            r = reg_idx(i, ops[0])
            cond = f"{self.rv(r)} == 0" if i.mnemonic == "cbz" \
                else f"{self.rv(r)} != 0"
            t = ops[-1].imm
            if self.fn.lo <= t < self.fn.end:
                return [f"if ({cond}) goto L{t:08x};"]
            return [f"if ({cond}) {self.tail_exit(t)}"]
        if m in IT_MNS:
            return [f"/* {i.mnemonic}: IT block — the arm "
                    "conditions below evaluate against the live "
                    "flags (Task DY) */"]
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
        # ALU family
        return wrap(self.render_alu(i, m, sf, delta))

    def tail_exit(self, t):
        # Task CO: a branch out of span to a target this function
        # also calls via bl is a tail CALL, not a shared
        # continuation: the callee's return value is this
        # function's return value. Rendering it as plain
        # `return r0` passed identity-stub differentials (stub
        # leaves r0 unchanged) but steered differentials exposed
        # it (0x0827caa4 / 0x0827e8c8: original returns the
        # steered log-call value, candidate returned 0).
        # Branches to non-callee targets keep the shared-
        # continuation abstraction.
        if (t & ~1) == self.fn.addr:
            # Task FJ: a tail branch to the function's own
            # entry is tail recursion (see the bl rendering).
            return f"return func_{t & ~1:08x}(r0, r1, r2, r3);"
        if (t & ~1) in self.fn.ext_calls:
            return f"return ext_{t & ~1:08x}(r0, r1, r2, r3);"
        return "return r0;"

    def render_branch(self, i):
        t = i.operands[-1].imm
        inside = self.fn.lo <= t < self.fn.end
        if self.fn.cc_of(i) in (0, 15):
            return [f"goto L{t:08x};"] if inside else \
                [self.tail_exit(t)]
        c = cond_expr(self.fn.cc_of(i))
        if inside:
            return [f"if ({c}) goto L{t:08x};"]
        return [f"if ({c}) {self.tail_exit(t)}"]

    def render_mem(self, i, delta):
        # Accesses are volatile (Task CO): the original's
        # different-sized accesses through runtime pointers may
        # alias (0x0827a5f0: a uint32_t store overwrites a
        # uint16_t later re-read), and strict-aliasing lets the
        # compiler reorder/elide non-volatile accesses across
        # each other. Volatile keeps instruction order, which is
        # the faithful translation; it also models MMIO access
        # correctly. Frame-slot accesses stay non-volatile.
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
                L.append(f"{self.rv(rd)} = *(volatile uint32_t *)({aexpr});")
                L.append(f"{self.rv(r2)} = *(volatile uint32_t *)((uint8_t *)({aexpr}) + 4);")
            else:
                L.append(f"*(volatile uint32_t *)({aexpr}) = {self.rv(rd)};")
                L.append(f"*(volatile uint32_t *)((uint8_t *)({aexpr}) + 4) = {self.rv(r2)};")
        elif m in LOADS:
            ctype, _, sign = LOADS[m]
            if sign:
                L.append(f"{self.rv(rd)} = (uint32_t)(int32_t)"
                         f"(*(volatile {ctype} *)({aexpr}));")
            else:
                L.append(f"{self.rv(rd)} = *(volatile {ctype} *)({aexpr});")
        else:
            ctype = STORES[m]
            L.append(f"*(volatile {ctype} *)({aexpr}) = ({ctype}){self.rv(rd)};")
        if wb is not None:
            if wb[0] == "pre":
                if rb != 13:
                    L.append(f"{self.rv(rb)} = (uint32_t)_ea;")
            else:
                if rb != 13:
                    L.append(f"{self.rv(rb)} += {wb[1]};")
        return L

    def render_vmem(self, i, delta):
        # Task FH: VFP load/store on the bit-pattern s-reg
        # model (s-regs are uint32_t locals; vldr/vstr move
        # raw patterns, exactly like ldr/str on a core reg;
        # d-reg operands expand to their two s halves).
        from capstone.arm import ARM_OP_MEM
        m = base_mnemonic(i)
        ops = i.operands
        L = []

        def sidx(o):
            nm = i.reg_name(o.reg)
            if nm.startswith("d"):
                return [2 * int(nm[1:]), 2 * int(nm[1:]) + 1]
            return [int(nm[1:])]

        if m in ("vldmia", "vstmia"):
            rb = reg_idx(i, ops[0])
            sns = [s for o in ops[1:] for s in sidx(o)]
            for k, sn in enumerate(sns):
                ptr = (f"((uint8_t *)(uintptr_t){self.rv(rb)}"
                       f" + {4 * k})")
                if m == "vldmia":
                    L.append(f"s{sn} = *(volatile uint32_t *)"
                             f"({ptr});")
                else:
                    L.append(f"*(volatile uint32_t *)({ptr})"
                             f" = s{sn};")
            if i.writeback:
                L.append(f"{self.rv(rb)} += {4 * len(sns)};")
            return L
        sns = sidx(ops[0])
        mo = next(o for o in ops if o.type == ARM_OP_MEM)
        kind, payload = self.mem_addr(i, mo, delta)
        if kind == "literal":
            if m != "vldr":
                raise Unsupported("vstr to pc-relative")
            v = pool_word(payload)
            for k, sn in enumerate(sns):
                vv = v if k == 0 else pool_word(payload + 4)
                L.append(f"s{sn} = 0x{vv:08X}u;")
            return L
        aexpr, rb, wb = payload
        if wb is not None and wb[0] == "pre":
            L.append(f"_ea = (uintptr_t)({aexpr});")
            aexpr = "((uint8_t *)_ea)"
        for k, sn in enumerate(sns):
            ptr = aexpr if k == 0 else \
                f"((uint8_t *)({aexpr}) + 4)"
            if m == "vldr":
                L.append(f"s{sn} = *(volatile uint32_t *)"
                         f"({ptr});")
            else:
                L.append(f"*(volatile uint32_t *)({ptr})"
                         f" = s{sn};")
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
        if m in ("ldmdb", "stmdb"):
            # Task FH: decrement-before forms — the lowest
            # register sits at base - 4*n.
            n = len(regs)
            ret = False
            # Task FI: an ldmdb whose base register is in
            # the load list must address every element from
            # the ORIGINAL base — snapshot it before the
            # first load overwrites the local (RESULTS-FI
            # §2, the 0x0823be6c SHA-256 ldm).
            base = f"(uintptr_t){self.rv(rb)}"
            if m == "ldmdb" and rb in regs:
                L.append(f"_ea = (uintptr_t){self.rv(rb)};")
                base = "_ea"
            for k, r in enumerate(regs):
                ptr = (f"((uint8_t *){base}"
                       f" - {4 * (n - k)})")
                if m == "stmdb":
                    L.append(f"*(volatile uint32_t *)({ptr})"
                             f" = {self.rv(r)};")
                elif r == 15:
                    ret = True
                else:
                    L.append(f"{self.rv(r)} = "
                             f"*(volatile uint32_t *)({ptr});")
            if i.writeback:
                L.append(f"{self.rv(rb)} -= {4 * n};")
            if ret:
                L.append("return r0;")
            return L
        if m == "stm":
            for k, r in enumerate(regs):
                L.append(f"*(volatile uint32_t *)((uint8_t *)(uintptr_t){self.rv(rb)}"
                         f" + {4 * k}) = {self.rv(r)};")
            if i.writeback:
                L.append(f"{self.rv(rb)} += {4 * len(regs)};")
        else:
            ret = False
            # Task FI: base-in-list snapshot, as in the
            # ldmdb branch above.
            base = f"(uintptr_t){self.rv(rb)}"
            if rb in regs:
                L.append(f"_ea = (uintptr_t){self.rv(rb)};")
                base = "_ea"
            for k, r in enumerate(regs):
                if r == 15:
                    ret = True
                else:
                    L.append(f"{self.rv(r)} = *(volatile uint32_t *)"
                             f"((uint8_t *){base}"
                             f" + {4 * k});")
            if i.writeback:
                L.append(f"{self.rv(rb)} += {4 * len(regs)};")
            if ret:
                L.append("return r0;")
        return L

    def render_alu(self, i, m, sf, delta=0):
        from capstone.arm import ARM_OP_REG, ARM_OP_IMM
        ops = i.operands
        L = []

        def val(o):
            return self.op_val(i, o, delta)

        if m == "udf":
            # Task FH: permanently-undefined encoding —
            # execution faults on hardware and the run never
            # completes; a non-returning loop is the faithful
            # candidate behaviour (the case is uncomparable
            # on both sides, never a false pass).
            return ["for (;;) { } /* udf: faults, never "
                    "returns */"]
        if m in ("vcmp.f32", "vcmpe.f32"):
            # Task FH: FPSCR NZCV from an f32 compare,
            # computed exactly on the bit-pattern s-locals
            # (sign-magnitude ordering, explicit NaN case;
            # vcmpe differs only in the signalling-NaN trap,
            # unobservable in this model).
            # Task FI correction: the compare writes the
            # FPSCR image (fpN/fpZ/fpC/fpV), NOT the APSR
            # image — the paired vmrs performs the copy at
            # its own position. FH's single-flag model (vmrs
            # a no-op) is wrong wherever a second vcmp lands
            # between a vcmp and its vmrs: func_08260fd8's
            # abs-normalisation loop reads every compare's
            # flags one compare late through exactly that
            # delayed vmrs, and the single-flag candidate
            # negated on the wrong operand's sign (traced in
            # RESULTS-FI §1).
            def _sn(o):
                if o.type == ARM_OP_REG:
                    nm = i.reg_name(o.reg)
                    if nm.startswith("s"):
                        return f"s{int(nm[1:])}"
                return "0u"  # the #0.0 immediate form
            L.append(
                "{ uint32_t _a = " + _sn(ops[0]) + ", _b = "
                + _sn(ops[1]) + "; "
                "int _nan = ((_a & 0x7F800000u) == 0x7F800000u"
                " && (_a & 0x7FFFFFu)) || ((_b & 0x7F800000u)"
                " == 0x7F800000u && (_b & 0x7FFFFFu)); "
                "uint32_t _ka = (_a & 0x80000000u) ? ~_a : "
                "(_a | 0x80000000u); "
                "uint32_t _kb = (_b & 0x80000000u) ? ~_b : "
                "(_b | 0x80000000u); "
                "int _eq = (_a == _b) || ((_a & 0x7FFFFFFFu)"
                " == 0 && (_b & 0x7FFFFFFFu) == 0); "
                "fpN = _nan ? 0 : (_ka < _kb); "
                "fpZ = _nan ? 0 : _eq; "
                "fpC = _nan ? 1 : (_ka >= _kb); fpV = _nan; }")
            return L
        if m == "vmrs":
            if "apsr" in i.op_str:
                # Task FI: the copy is real — APSR takes the
                # FPSCR image as it stands HERE (see the
                # vcmp note above).
                return ["fN = fpN; fZ = fpZ; fC = fpC; "
                        "fV = fpV; /* vmrs apsr_nzcv, fpscr "
                        "(Task FI) */"]
            raise Unsupported("vmrs form")
        if m == "vneg.f32":
            sn = int(i.reg_name(ops[0].reg)[1:])
            sm = int(i.reg_name(ops[1].reg)[1:])
            L.append(f"s{sn} = s{sm} ^ 0x80000000u;")
            return L
        if m in FP_ARITH_MNS:
            # Task FI: FP arithmetic renders only for
            # FP_HARD-declared records; everywhere else it
            # stops generation exactly as before.
            if self.fn.addr not in FP_HARD:
                raise Unsupported(
                    f"FP arithmetic {m} (record not declared "
                    f"in gen_band.FP_HARD)")
            return self.render_fp_arith(i, m)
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
        if m == "mls":
            rd = reg_idx(i, ops[0])
            a, b, c = val(ops[1]), val(ops[2]), val(ops[3])
            L.append(f"{self.rv(rd)} = {c} - {a} * {b};")
            return L
        if m == "mla":
            rd = reg_idx(i, ops[0])
            a, b, c = val(ops[1]), val(ops[2]), val(ops[3])
            L.append(f"{self.rv(rd)} = {a} * {b} + {c};")
            return L
        if m in ("addw", "subw"):
            # Wide-immediate forms (Task CQ): same rendering as
            # add/sub — the 12-bit immediate arrives as a plain
            # imm operand; ADDW/SUBW never set flags.
            m = m[:3]
        if m in ("smulbb", "smulbt", "smultb", "smultt",
                 "smlabb", "smlabt", "smlatb", "smlatt"):
            # Halfword multiplies (Task CQ): the mnemonic's last
            # two letters select the bottom/top signed half of
            # each source operand.
            def half(v, top):
                if top:
                    return f"(int32_t)(int16_t)({v} >> 16)"
                return f"(int32_t)(int16_t)({v} & 0xFFFFu)"
            rd = reg_idx(i, ops[0])
            a = half(val(ops[1]), m[-2] == "t")
            b = half(val(ops[2]), m[-1] == "t")
            if m.startswith("smla"):
                acc = val(ops[3])
                L.append(f"{self.rv(rd)} = (uint32_t)"
                         f"({a} * {b} + (int32_t){acc});")
            else:
                L.append(f"{self.rv(rd)} = (uint32_t)({a} * {b});")
            return L
        if m in ("qadd", "qsub", "qdadd", "qdsub"):
            # Task FH: saturating add/sub (clamp to int32).
            # Task FM correction: the qd forms double the
            # SECOND source operand (Rn) with saturation --
            # Rd = sat(Rm +/- sat(2*Rn)) -- proven against
            # Unicorn on distinguishing inputs (qdadd with
            # Rm=0x8000, Rn=0x10000 yields 0x28000, not the
            # 0x20000 the doubled-Rm render gave; qdsub is
            # Rm - sat(2*Rn)). FH's render doubled Rm.
            rd = reg_idx(i, ops[0])
            a, b = val(ops[1]), val(ops[2])
            op = "+" if m in ("qadd", "qdadd") else "-"
            dbl = ""
            if m in ("qdadd", "qdsub"):
                dbl = ("int64_t _d = 2 * (int64_t)(int32_t)"
                       f"{b}; b = _d > 2147483647 ? "
                       "0x7FFFFFFFu : _d < -2147483647 - 1 ? "
                       "0x80000000u : (uint32_t)_d; ")
            L.append(f"{{ int32_t a = (int32_t){a}; "
                     f"int32_t b = (int32_t){b}; {dbl}"
                     f"int64_t _q = (int64_t)a {op} "
                     f"(int64_t)b; "
                     f"{self.rv(rd)} = _q > 2147483647 ? "
                     f"0x7FFFFFFFu : _q < -2147483647 - 1 ? "
                     f"0x80000000u : (uint32_t)_q; }}")
            return L
        if m in ("smlawb", "smlawt"):
            # Task FH: 32x16 -> high word, accumulated
            # (the smulwb form plus the addend operand).
            rd = reg_idx(i, ops[0])
            a = val(ops[1])
            bv = val(ops[2])
            acc = val(ops[3])
            b = (f"(int32_t)(int16_t)({bv} >> 16)"
                 if m == "smlawt" else
                 f"(int32_t)(int16_t)({bv} & 0xFFFFu)")
            L.append(f"{self.rv(rd)} = (uint32_t)((int32_t)"
                     f"{acc} + (int32_t)(((int64_t)(int32_t)"
                     f"{a} * {b}) >> 16));")
            return L
        if m == "uxtab":
            # Task FH: rd = rn + zero-extended byte of rm
            # after its encoded rotation (capstone carries
            # the rotation in the operand shift; take the
            # raw register and rotate here).
            rd = reg_idx(i, ops[0])
            a = val(ops[1])
            b = self.rv(reg_idx(i, ops[2]))
            rot = ops[2].shift.value if ops[2].shift.type \
                else 0
            byte = f"(({b} >> {rot}) & 0xFFu)" if rot \
                else f"({b} & 0xFFu)"
            L.append(f"{self.rv(rd)} = {a} + {byte};")
            return L
        if m in ("smulwb", "smulwt"):
            # 32x16 -> high word (Task CQ).
            rd = reg_idx(i, ops[0])
            a = val(ops[1])
            bv = val(ops[2])
            b = (f"(int32_t)(int16_t)({bv} >> 16)"
                 if m == "smulwt" else
                 f"(int32_t)(int16_t)({bv} & 0xFFFFu)")
            L.append(f"{self.rv(rd)} = (uint32_t)(((int64_t)"
                     f"(int32_t){a} * {b}) >> 16);")
            return L
        if m in ("umull", "smull"):
            # Long multiplies (Task CQ): two destination regs.
            rlo, rhi = reg_idx(i, ops[0]), reg_idx(i, ops[1])
            a, b = val(ops[2]), val(ops[3])
            if m == "umull":
                L.append(f"{{ uint64_t _p = (uint64_t){a} * "
                         f"(uint64_t){b}; {self.rv(rlo)} = "
                         f"(uint32_t)_p; {self.rv(rhi)} = "
                         f"(uint32_t)(_p >> 32); }}")
            else:
                L.append(f"{{ int64_t _p = (int64_t)(int32_t){a} * "
                         f"(int64_t)(int32_t){b}; {self.rv(rlo)} = "
                         f"(uint32_t)_p; {self.rv(rhi)} = "
                         f"(uint32_t)((uint64_t)_p >> 32); }}")
            return L
        if m in ("umlal", "smlal", "umaal"):
            # Long multiply-accumulate (Task HO): the destination
            # pair accumulates the 64-bit product.
            rlo, rhi = reg_idx(i, ops[0]), reg_idx(i, ops[1])
            a, b = val(ops[2]), val(ops[3])
            acc = (f"(((uint64_t){self.rv(rhi)} << 32) | "
                   f"(uint64_t){self.rv(rlo)})")
            if m == "smlal":
                prod = (f"(uint64_t)((int64_t)(int32_t){a} * "
                        f"(int64_t)(int32_t){b})")
            else:
                prod = f"(uint64_t){a} * (uint64_t){b}"
            L.append(f"{{ uint64_t _p = {acc} + {prod}; "
                     f"{self.rv(rlo)} = (uint32_t)_p; {self.rv(rhi)} = "
                     f"(uint32_t)(_p >> 32); }}")
            return L
        if m in ("uxtah", "sxtah"):
            # Extend-halfword-and-add (Task CQ); any rotation on
            # the source operand is applied by op_val.
            rd = reg_idx(i, ops[0])
            a, b = val(ops[1]), val(ops[2])
            if m == "uxtah":
                L.append(f"{self.rv(rd)} = {a} + ({b} & 0xFFFFu);")
            else:
                L.append(f"{self.rv(rd)} = {a} + (uint32_t)"
                         f"(int32_t)(int16_t)({b} & 0xFFFFu);")
            return L
        if m == "ror":
            rd = reg_idx(i, ops[0])
            if len(ops) == 3:
                # Task FI: the amount form (ror.w rd, rm,
                # #n) decodes as three operands with NO
                # shift folded into ops[1] — the folded
                # path below silently dropped the rotate
                # (RESULTS-FI §2, the 0x0823be6c SHA-256
                # rounds: ror #11 rendered as a plain mov).
                self._need_helpers = True
                L.append(f"{self.rv(rd)} = sh_ror("
                         f"{val(ops[1])}, {val(ops[2])});")
                if sf:
                    self.lines = L
                    self.emit_logical_flags(self.rv(rd),
                                            "helper")
                return L
            # Folded form (Task CQ): capstone folds the
            # rotate into the source operand's shift, which
            # op_val applies.
            L.append(f"{self.rv(rd)} = {val(ops[1])};")
            return L
        if m == "rrx":
            # Rotate right through carry by one (Task DR):
            # rd = (C << 31) | (rm >> 1); the S form's carry-out
            # is rm bit 0, delivered via the shifter helper.
            rd = reg_idx(i, ops[0])
            self._need_helpers = True
            L.append(f"{self.rv(rd)} = sh_rrx({val(ops[1])}, fC);")
            if sf:
                self.lines = L
                self.emit_logical_flags(self.rv(rd), "helper")
            return L
        if m == "adr":
            # PC-relative address materialisation (Task DQ):
            # rd = Align(PC, 4) + imm, a compile-time constant in
            # the sim since the image address is fixed. Capstone
            # reports the offset as the imm operand.
            rd = reg_idx(i, ops[0])
            base = (i.address + 4) & ~3
            val32 = (base + ops[1].imm) & 0xFFFFFFFF
            L.append(f"{self.rv(rd)} = 0x{val32:08x}u;")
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
        if m in ("add", "adc"):
            if sf:
                self.lines = L
                self.emit_addsub_flags(a, b, False,
                                       "fC" if m == "adc" else None)
                L.append(f"{dst} = _res;")
            elif m == "adc":
                self.lines = L
                self.emit_addsub_noflags(a, b, False, "fC")
                L.append(f"{dst} = _res;")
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
                self.lines = L
                self.emit_addsub_noflags(a, b, True,
                                          "(1 - fC)")
                L.append(f"{dst} = _res;")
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
        if m == "orn":
            L.append(f"{dst} = ({a} | ~{b});")
            if sf:
                carry = "helper" if ops[-1].shift.type else None
                self.lines = L
                self.emit_logical_flags(dst, carry)
            return L
        if m in ("udiv", "sdiv"):
            # Divide-by-zero yields 0 on this core (no trap);
            # INT_MIN / -1 wraps to INT_MIN.
            if m == "udiv":
                L.append(f"{dst} = {b} ? ({a} / {b}) : 0;")
            else:
                L.append(f"{dst} = (uint32_t)({b} == 0 ? 0 : "
                         f"((int32_t){a} == (-2147483647 - 1) && "
                         f"(int32_t){b} == -1) ? (-2147483647 - 1) : "
                         f"(int32_t){a} / (int32_t){b});")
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
        if m in ("lsl", "lsr", "asr"):
            fn = {"lsl": "sh_lsl", "lsr": "sh_lsr", "asr": "sh_asr"}[m]
            self._need_helpers = True
            if sf:
                L.append(f"{dst} = {fn}({a}, {b});")
                self.lines = L
                self.emit_logical_flags(dst, "helper")
            else:
                if m == "lsl":
                    L.append(f"{dst} = {a} << ({b} & 0xFFu);")
                elif m == "lsr":
                    L.append(f"{dst} = {a} >> ({b} & 0xFFu);")
                else:
                    L.append(f"{dst} = (uint32_t)((int32_t){a} >> "
                             f"({b} & 0xFFu));")
            return L
        raise Unsupported(f"alu {m}")

    def render_fp_arith(self, i, m):
        # Task FI: FP arithmetic on the bit-pattern s-reg
        # model, rendered as C float arithmetic through
        # the _f32/_u32f bit views. The record is declared
        # in FP_HARD, so its candidate builds hard-float
        # and each op lowers to the VFP instruction it
        # renders (mechanism-checked in
        # verify_dn.build_cand: no __aeabi FP libcall, at
        # least one VFP arithmetic insn present). The
        # fused forms use __builtin_fmaf so the single
        # rounding of vfma is preserved; plain ops are
        # separate statements through a bit-pattern store,
        # so no unintended contraction can occur.
        self._need_fp = True
        ops = i.operands

        def sn(o):
            return int(i.reg_name(o.reg)[1:])

        d = sn(ops[0])
        if m.startswith("vcvt"):
            s = sn(ops[1])
            if m == "vcvt.f32.s32":
                return [f"s{d} = _u32f((float)(int32_t)s{s});"]
            if m == "vcvt.f32.u32":
                return [f"s{d} = _u32f((float)s{s});"]
            if m == "vcvt.s32.f32":
                return [f"s{d} = (uint32_t)(int32_t)"
                        f"_f32(s{s});"]
            return [f"s{d} = (uint32_t)_f32(s{s});"]
        n, mm = sn(ops[1]), sn(ops[2])
        if m == "vnmul.f32":
            return [f"s{d} = _u32f(-(_f32(s{n}) * "
                    f"_f32(s{mm})));"]
        if m == "vfma.f32":
            return [f"s{d} = _u32f(__builtin_fmaf("
                    f"_f32(s{n}), _f32(s{mm}), _f32(s{d})));"]
        op = {"vadd.f32": "+", "vsub.f32": "-",
              "vmul.f32": "*", "vdiv.f32": "/"}[m]
        return [f"s{d} = _u32f(_f32(s{n}) {op} _f32(s{mm}));"]

    _need_helpers = False

    def render(self, name):
        from capstone.arm import ARM_OP_REG
        fn = self.fn
        body = []
        used_helpers = False
        blocks_out = []
        for baddr in sorted(fn.blocks):
            blk = fn.blocks[baddr]
            delta = self.delta_in[baddr]
            self._prov = dict(self.prov_in.get(baddr, {}))
            lines = [f"L{baddr:08x}:"]
            for i in blk:
                lines.extend("    " + s
                             for s in self.render_insn(i, delta))
                delta = self._sp_effect(i, delta) if self.fn.cc_of(i) in (0, 15) \
                    else delta
            blocks_out.append(lines)
        if self._need_helpers:
            used_helpers = True
        if fn.addr in ENTRY_REGS:
            # Task FI: incoming callee-saved values from
            # the runner-seeded entry-register page.
            decls = [f"uint32_t {self.rv(r)} = "
                     f"*(volatile uint32_t *)(uintptr_t)"
                     f"0x{ENTRY_REGS_ADDR + 4 * (r - 4):08x}u;"
                     for r in range(4, 13)]
        else:
            decls = [f"uint32_t {self.rv(r)} = 0;" for r in
                     list(range(4, 13))]
        sregs = sorted({int(i.reg_name(o.reg)[1:]) * 2 + h
                        for blk in fn.blocks.values() for i in blk
                        if base_mnemonic(i) in ("vpush", "vpop")
                        for o in i.operands for h in (0, 1)} |
                       {int(i.reg_name(o.reg)[1:])
                        for blk in fn.blocks.values() for i in blk
                        if base_mnemonic(i) == "vmov"
                        for o in i.operands
                        if i.reg_name(o.reg).startswith("s")
                        and i.reg_name(o.reg)[1:].isdigit()} |
                       # Task FH: every s/d operand of any VFP
                       # insn gets a declared local.
                       {h for blk in fn.blocks.values()
                        for i in blk for o in i.operands
                        if o.type == ARM_OP_REG
                        for nm in [i.reg_name(o.reg)]
                        if nm and nm[0] in "sd" and nm[1:].isdigit()
                        for h in ((2 * int(nm[1:]),
                                   2 * int(nm[1:]) + 1)
                                  if nm[0] == "d"
                                  else (int(nm[1:]),))})
        decls += [f"uint32_t s{r} = 0;" for r in sregs]
        src = []
        src.append("uint32_t %s(uint32_t a0, uint32_t a1, uint32_t a2, "
                   "uint32_t a3)" % name)
        src.append("{")
        src.append("    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;")
        for d in decls:
            src.append(f"    {d}")
        if fn.addr in ENTRY_REGS:
            # Task FI: the entry LR (the runners always
            # enter with LR = VMA_SENTINEL|1, seeded as
            # the entry page's tenth word).
            src.append("    uint32_t lr_ = *(volatile uint32_t *)"
                       f"(uintptr_t)0x{ENTRY_REGS_ADDR + 36:08x}u,"
                       " _res = 0;")
        else:
            src.append("    uint32_t lr_ = 0, _res = 0;")
        src.append("    uintptr_t _ea = 0; (void)_ea;")
        if fn.fold:
            # Task HT: return token for folded calls.
            src.append("    uint32_t _fold_ret = 0; (void)_fold_ret;")
        src.append("    int fN = 0, fZ = 0, fC = 0, fV = 0;")
        src.append("    int fpN = 0, fpZ = 0, fpC = 0, fpV = 0;")
        # Zero-initialised (Task CO): the harness stack window is
        # zero, and functions that read back callee-filled stack
        # buffers (abstracted callee fills nothing) otherwise read
        # uninitialised candidate frame bytes and diverge on
        # garbage pointers — a model artifact, not a translation
        # error. In real execution the callee overwrites the
        # buffer, so zero-init is behaviour-preserving there too.
        src.append(f"    uint8_t _frame[{FRAME_PAD * 2}];")
        # volatile loop: a {0} initialiser synthesises a memset
        # call, which the VMA link cannot bind.
        # Task EG: only the function's own frame extent
        # (_frame[0, FRAME_PAD)) is zeroed. The region at and
        # above FRAME_PAD models caller memory (the incoming
        # stack arguments): the original never zeroes it --
        # the harness window supplies zeros there, or the
        # caller's poked values under frame-base alignment
        # (RESULTS-EG, the 0x082eca14 audit: the candidate
        # read its argH slot as 0 on every steering case
        # because the old full-array zeroing clobbered the
        # modelled argument area).
        src.append("    for (volatile uint8_t *_p = _frame; "
                   f"_p < _frame + {FRAME_PAD}; _p++) *_p = 0;")
        src.append("    (void)_frame; (void)lr_;")
        src.append(f"    goto L{fn.addr:08x};")
        for lines in blocks_out:
            src.extend(lines)
        src.append("    return r0;")
        src.append("}")
        out = "\n".join(src) + "\n"
        if self._need_fp:
            out = FP_HELPERS + out
        return out, used_helpers


# ---------------------------------------------------------------- NAT backend
# Forward-only schemas over the block graph, gen_bulk-style register
# expression tracking. Supported: linear sequences with calls and
# stores; conditional branches to return blocks (guard pattern,
# return block inlined at each site with that site's expressions);
# one if/else diamond with join materialisation. No back-edges, no
# stack-slot access, no register-amount operand shifts.

class Nat:
    def __init__(self, fn):
        if fn.fold:
            # Task HT: folded calls are a sim-backend render;
            # nat's schemas have no goto-into-body form.
            raise Unsupported("folded call in nat")
        if fn.eff_cc:
            raise Unsupported("IT block in nat (IT semantics are "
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
        if m in IT_MNS + ("nop", "yield", "dmb", "dsb", "isb", "cpsid",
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
            if t == self.fn.addr:
                # Task FJ: self-call = recursion (see the
                # sim backend's bl rendering).
                call = f"func_{t:08x}({args})"
            else:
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
                # Task FQ conviction (0x081ccc78): the
                # register-specified shift amount is the
                # register's low BYTE in ARM semantics; the
                # result is 0 (lsl/lsr) or the sign fill
                # (asr) for amounts >= 32. The old render
                # masked to 31 bits, which is only correct
                # for amounts < 32 and silently wrong for
                # 32..255 — the nat candidate for 0x081ccc78
                # stored a nonzero word where the original
                # stored 0 (shift byte 0xC6 in the seeded
                # case). Guarded forms, as in Sim's helpers.
                if m == "lsl":
                    e = (f"((({bv} & 0xFFu) >= 32u) ? 0u : "
                         f"({a} << ({bv} & 0xFFu)))")
                elif m == "lsr":
                    e = (f"((({bv} & 0xFFu) >= 32u) ? 0u : "
                         f"({a} >> ({bv} & 0xFFu)))")
                else:
                    e = (f"((uint32_t)((({bv} & 0xFFu) >= 32u) "
                         f"? ((int32_t){a} >> 31) "
                         f": ((int32_t){a} >> ({bv} & 0xFFu))))")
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

    def render(self, name):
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
            if last.mnemonic in ("cbz", "cbnz"):
                t = last.operands[-1].imm
                r = reg_idx(last, last.operands[0])
                c = f"{self.expr(r)} == 0" if last.mnemonic == "cbz" \
                    else f"{self.expr(r)} != 0"
                out.extend(self._branch_to(t, c, blk))
                idx += 1
                continue
            if lm == "bx" or (lm == "pop" and has_pc(last)):
                out.append(f"return {self.expr(0)};")
                walk_live = False
                idx += 1
                continue
            if lm == "b" or last.mnemonic in BRANCHES:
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
        return is_branch(i) or \
            i.mnemonic in ("cbz", "cbnz") or base_mnemonic(i) == "bx" or \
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
                    is_branch(i) or i.mnemonic in ("cbz",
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
        size = row["size"]
        # Cold-block extent extension (Task CO): some ledger
        # extents end at the main body's pop-pc while switch-case
        # / conditional cold blocks live past it, reachable only
        # via tbb/tbh cases or near branches. Converting the
        # truncated span would abstract those paths away on BOTH
        # sides of the differential (the runner treats leaving
        # the span as a callee exit), masking real behaviour.
        # Extend to the CFG closure bounded by the next ledger
        # function, trimmed to the reachable maximum; the
        # manifest records both sizes.
        nxt = min((r["address"] for r in led.values()
                   if r["address"] > addr), default=addr + size)
        def near_out(fn):
            return any(
                (is_branch(i) or i.mnemonic in ("cbz", "cbnz"))
                and addr + size <= i.operands[-1].imm < nxt
                for i in fn.insns.values())
        try:
            try:
                fn = Func(addr, size, md)
                if near_out(fn):
                    raise Unsupported("cold blocks past ledger extent")
            except Unsupported:
                if nxt - addr <= size:
                    raise
                fn = Func(addr, nxt - addr, md)
                size = max(a + i.size
                           for a, i in fn.insns.items()) - addr
                fn = Func(addr, size, md)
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
            (is_branch(i) and
             not (addr <= i.operands[-1].imm < addr + size))
            for blk in fn.blocks.values() for i in blk)
        rv = not r0_dead_at_exits(fn)
        common = {"address": f"0x{addr:08x}", "symbol": name,
                  "size": size, "leaf": leaf,
                  "returns_value": rv}
        if size != row["size"]:
            common["ledger_size"] = row["size"]
            common["extent_extended"] = True
        # SIM (always attempted)
        try:
            sim = Sim(fn)
            body, helpers = sim.render(name)
            extdecls = "".join(
                f"uint32_t ext_{t:08x}(uint32_t, uint32_t, uint32_t, "
                f"uint32_t);\n" for t in sorted(fn.ext_calls))
            src = f"""/*
 * {name} — S865 CM4 image, flash 0x{addr:08X}, {size} bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) from the original:
{dis}
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

{extdecls}{HELPERS if helpers else ''}{body}"""
            fname = f"{name}__{addr:08x}.c"
            (sim_dir / fname).write_text(src)
            sim_entries.append({**common,
                                "source": f"{args.out_root}/band-sim/{fname}",
                                "group": "band-sim"})
        except Unsupported as e:
            skipped.append({"address": f"0x{addr:08x}",
                            "reason": f"sim: {e}"})
        # NAT (simple schemas only)
        try:
            nat = Nat(fn)
            body = nat.render(name)
            src = f"""/*
 * {name} — S865 CM4 image, flash 0x{addr:08X}, {size} bytes.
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
                                "source": f"{args.out_root}/band-nat/{fname}",
                                "group": "band-nat"})
        except Unsupported:
            pass
    for entries, mname in ((nat_entries, "band-nat-manifest.json"),
                           (sim_entries, "band-sim-manifest.json")):
        doc = {"purpose": f"generated candidates "
                          f"({args.min_size}-{args.max_size} B band); "
                          "proof via ae2_probe ladder",
               "functions": entries}
        (root / mname).write_text(json.dumps(doc, indent=1))
    (root / "band-skipped.json").write_text(json.dumps(
        {"skipped": skipped}, indent=1))
    print(f"nat candidates: {len(nat_entries)}, "
          f"sim candidates: {len(sim_entries)}, skipped: {len(skipped)}")


if __name__ == "__main__":
    main()
