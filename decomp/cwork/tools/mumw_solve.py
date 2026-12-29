#!/usr/bin/env python3
"""mumw_solve — Task MU-MW: generic form of the mw1_solve pattern.

For each population record, the guard condition over the modelled
path condition is built AUTOMATICALLY: capstone disassembly of the
stock span, CFG paths from entry to each uncovered target block
(gen_band.Func), and a Thumb-subset symbolic execution along the
path with Z3 BitVecs for every value the formed corpus leaves
free (loads from RAM/scratch/stack addresses, callee returns,
and — in the second mode — the argument registers themselves).
Flash-resident bytes enter as constants from the segment image.
Z3 solves the accumulated branch conditions; the solution is
materialised as an ordinary ft_formed seed (regs / image_mods /
pokes / call_model), exactly the mw1 seed shape.

The solver emits INPUT SEEDS ONLY. Every seed is replayed through
mw1_solve._replay (ft_formed.run_case on the admitted ae2run
daemon + verify_band._run_cov coverage attribution); the daemon
adjudicates, never this module. Outcomes are appended per record
to decomp/cwork/mu/mu-mw-raw.json.

Modes per record: B (entry regs = formed base_regs, loads
symbolic) then A (entry regs symbolic too, pointer-valued
solutions materialised to the formed pointer for that register).
Unsupported instruction / symbolic pointer / path blow-up =
recorded non-score class "generic-model-incomplete".

Usage: mumw_solve.py --stage 1 [--limit N] [--addrs a,b]
Run with the decomp-tools venv python (z3 via mw1-venv, as
mw1_solve does).
"""
import json
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CW = DECOMP / "cwork"
sys.path.insert(0, str(CW / "tools"))
sys.path.insert(0, str(DECOMP / "tools"))
sys.path.insert(0, str(CW / "mw1"))

import mw1_solve as mw  # noqa: E402  (sets up z3 path first)
import z3  # noqa: E402
import ft_formed as ft  # noqa: E402
import gen_band  # noqa: E402

MD = mw.MD
IMG = mw.IMG
FLASH = mw.FLASH
SCRATCH = mw.SCRATCH
SP = mw.SP
RAW = CW / "mu" / "mu-mw-raw.json"
POP = CW / "mu" / "mu-mw-population.json"
SOLVE_TIMEOUT_MS = 30000
WALL_CAP_S = 120.0

REGN = {f"r{i}": i for i in range(13)}
REGN.update({"sp": 13, "lr": 14, "pc": 15, "sb": 9, "sl": 10,
             "fp": 11, "ip": 12})


class ModelFail(Exception):
    pass


def cond_holds(cc, flags):
    """z3 bool for condition code cc given flags dict N,Z,C,V
    (exprs). AL returns True."""
    if cc in ("al", ""):
        return True
    N, Z, C, V = flags["N"], flags["Z"], flags["C"], flags["V"]
    t = {"eq": Z, "ne": z3.Not(Z), "cs": C, "cc": z3.Not(C),
         "mi": N, "pl": z3.Not(N), "vs": V, "vc": z3.Not(V),
         "hi": z3.And(C, z3.Not(Z)), "ls": z3.Or(z3.Not(C), Z),
         "ge": N == V, "lt": N != V,
         "gt": z3.And(z3.Not(Z), N == V),
         "le": z3.Or(Z, N != V)}
    if cc in t:
        h = t[cc]
        return h if isinstance(h, bool) else bool(h) if \
            isinstance(h, bool) else h
    raise ModelFail(f"cond {cc}")


def flags_sub(a, b, width=32):
    """Flags for a - b (BitVec exprs, width bits)."""
    r = (a - b) if width == 32 else \
        (z3.Extract(width - 1, 0, a) - z3.Extract(width - 1, 0, b))
    N = z3.Extract(width - 1, width - 1, r) == 1
    Z = r == 0
    C = z3.UGE(a if width == 32 else z3.Extract(width - 1, 0, a),
               b if width == 32 else z3.Extract(width - 1, 0, b))
    sa = z3.Extract(width - 1, width - 1,
                    a if width == 32 else z3.Extract(width - 1, 0, a))
    sb = z3.Extract(width - 1, width - 1,
                    b if width == 32 else z3.Extract(width - 1, 0, b))
    V = z3.And(sa != sb, z3.Extract(width - 1, width - 1, r) != sa)
    return {"N": N, "Z": Z, "C": C, "V": V}, r


def flags_logic(r):
    if isinstance(r, int):
        r = z3.BitVecVal(r, 32)
    return {"N": z3.Extract(31, 31, r) == 1, "Z": r == 0,
            "C": z3.BoolVal(False), "V": z3.BoolVal(False)}


class Exec:
    def __init__(self, ctx, mode):
        self.ctx = ctx
        self.mode = mode
        self.regs = {}
        self.mem = {}          # concrete addr -> (expr, width)
        self.vars = {}         # name -> BitVec var
        self.cons = []
        self.flags = None
        self.call_rets = {}    # target -> list of ret values
        self.call_order = []
        self.sp_off = 0
        for i in range(13):
            if mode == "A" and i < 4:
                self.regs[i] = self.var(f"a{i}")
            else:
                self.regs[i] = ctx.regs0[i]
        self.regs[13] = SP
        self.regs[14] = ctx.regs0[14] if len(ctx.regs0) > 14 else 0
        self.regs[15] = 0

    def var(self, name, width=32):
        if name not in self.vars:
            self.vars[name] = z3.BitVec(name, width)
        return self.vars[name]

    def rv(self, name):
        if name not in REGN:
            raise ModelFail(f"reg {name}")
        return self.regs[REGN[name]]

    def set_reg(self, name, val):
        self.regs[REGN[name]] = val

    def mem_read(self, addr, width, signed=False):
        """addr: int or z3 expr. Returns BitVec32 expr."""
        if isinstance(addr, z3.BitVecRef) or \
                isinstance(addr, z3.ArithRef):
            raise ModelFail("symbolic pointer")
        addr = int(addr) & 0xFFFFFFFF
        if addr in self.mem:
            e, w = self.mem[addr]
            if w == width:
                return self.extend(e, width, signed)
        if SCRATCH <= addr < SCRATCH + 0x40000 and \
                self.mode == "B":
            img, _pk = self.ctx.images.get("all-zero", (None, None))
            if img is not None:
                off = addr - SCRATCH
                fv = int.from_bytes(img[off:off + width // 8],
                                    "little")
                if fv != 0:
                    return fv
        if FLASH <= addr < FLASH + len(IMG):
            v = int.from_bytes(
                IMG[addr - FLASH: addr - FLASH + width // 8],
                "little")
            return v
        name = f"m{addr:08x}_{width}"
        v = self.var(name, width)
        return self.extend(v, width, signed)

    def extend(self, e, width, signed):
        if width == 32:
            return e
        if isinstance(e, int):
            if signed and e >= (1 << (width - 1)):
                e -= (1 << width)
            return e & 0xFFFFFFFF
        if signed:
            return z3.SignExt(32 - width, e)
        return z3.ZeroExt(32 - width, e)

    def mem_write(self, addr, val, width):
        if isinstance(addr, (z3.BitVecRef, z3.ArithRef)):
            raise ModelFail("symbolic pointer store")
        self.mem[int(addr) & 0xFFFFFFFF] = (val, width)

    def opnd(self, ins, idx):
        o = ins.operands[idx]
        if o.type == 1:  # REG
            return self.regs.get(o.reg, None) if False else \
                self.rv(ins.reg_name(o.reg))
        if o.type == 2:  # IMM
            return o.imm & 0xFFFFFFFF
        raise ModelFail(f"operand type {o.type}")

    def shift(self, val, typ, amt):
        if typ == 0 or amt == 0:
            return val
        if isinstance(val, int) and isinstance(amt, int):
            if typ == 1:
                return (val << amt) & 0xFFFFFFFF
            if typ == 2:
                return val >> amt
            if typ == 3:
                s = val - (1 << 32) if val >= (1 << 31) else val
                return (s >> amt) & 0xFFFFFFFF
            if typ == 4:
                return ((val >> amt) | (val << (32 - amt))) & 0xFFFFFFFF
        if isinstance(val, int):
            val = z3.BitVecVal(val, 32)
        if isinstance(amt, int):
            amt = z3.BitVecVal(amt, 32)
        if typ == 1:
            return val << amt
        if typ == 2:
            return z3.LShR(val, amt)
        if typ == 3:
            return val >> amt
        if typ == 4:
            return z3.RotateRight(val, amt)
        return val

    def mem_addr(self, ins, o):
        base = self.rv(ins.reg_name(o.mem.base)) if o.mem.base else 0
        idx = 0
        if o.mem.index:
            iv = self.rv(ins.reg_name(o.mem.index))
            iv = self.shift(iv, o.shift.type, o.shift.value)
            idx = iv
        a = base + o.mem.disp if isinstance(base, int) and \
            isinstance(idx, int) else None
        if a is None:
            if isinstance(base, int) and isinstance(idx, int):
                a = base + idx + o.mem.disp
            else:
                # reg + const only if base is a var-free expr we
                # cannot concretise -> fail
                try:
                    a = z3.simplify(base + idx + o.mem.disp)
                    if isinstance(a, z3.BitVecNumRef):
                        a = a.as_long()
                    else:
                        raise ModelFail("symbolic pointer")
                except z3.Z3Exception:
                    raise ModelFail("symbolic pointer")
        return a & 0xFFFFFFFF if isinstance(a, int) else a


def cc_of(ins):
    if ins.cc in (0, 15):
        return "al"
    names = {1: "eq", 2: "ne", 3: "cs", 4: "cc", 5: "mi",
             6: "pl", 7: "vs", 8: "vc", 9: "hi", 10: "ls",
             11: "ge", 12: "lt", 13: "gt", 14: "le"}
    return names.get(ins.cc, "al")


def run_path(blocks, path, ctx, target, mode):
    """Symbolically execute the block path; return seed or
    (None, reason)."""
    ex = Exec(ctx, mode)
    insns = {}
    for b in path:
        for ins in blocks[b]:
            insns[ins.address] = ins
    seq = []
    for bi, b in enumerate(path):
        for ins in blocks[b]:
            seq.append((bi, ins))
    i = 0
    it_cond = None
    while i < len(seq):
        bi, ins = seq[i]
        i += 1
        nxt_block = path[bi + 1] if bi + 1 < len(path) else None
        m = ins.mnemonic.lower()
        if m.endswith(".w") or m.endswith(".n"):
            m = m[:-2]
        cc = cc_of(ins)
        if m.startswith("it"):
            it_cond = cc_of(ins)
            continue
        eff_cc = cc
        if it_cond and cc == "al" and m not in ("b",):
            # instruction inside an IT block: its execution is
            # conditional; require the IT condition (the path
            # was chosen through it) — approximation: apply the
            # instruction unconditionally but add no constraint;
            # replay decides.
            pass
        if m in ("b", "b.w") or (m.startswith("b") and
                                 len(m) <= 4 and m != "bic" and
                                 m != "bkpt"):
            if ins.operands and ins.operands[0].type == 2:
                nxt = ins.operands[0].imm
                if cc != "al":
                    if ex.flags is None:
                        raise ModelFail("branch without flags")
                    h = cond_holds(cc, ex.flags)
                    # taken iff the path continues at the target
                    ex.cons.append(h if nxt_block == nxt else
                                   z3.Not(h))
                continue
            raise ModelFail(f"branch {m} {ins.op_str}")
        if m in ("cbz", "cbnz"):
            v = ex.rv(ins.reg_name(ins.operands[0].reg))
            tgt = ins.operands[1].imm
            zero = v == 0
            iszero = zero if m == "cbz" else z3.Not(zero)
            ex.cons.append(iszero if nxt_block == tgt else
                           z3.Not(iszero))
            continue
        if m in ("bl", "blx"):
            tgt = None
            if ins.operands[0].type == 2:
                tgt = ins.operands[0].imm
            elif ins.operands[0].type == 1:
                raise ModelFail("blx register")
            ret = ex.var(f"ret{tgt:x}_{len(ex.call_order)}")
            ex.call_order.append((tgt, ret))
            ex.regs[0] = ret
            # caller-saved r1-r3, r12 become unknown
            for r in (1, 2, 3, 12):
                ex.regs[r] = ex.var(f"clb{ins.address:x}_{r}")
            continue
        if m in ("bx",):
            break  # return: path ends (target already entered)
        if m in ("ldm", "ldmia", "stm", "stmia", "stmdb"):
            o0 = ins.operands[0]
            base_name = ins.reg_name(o0.reg)
            base = ex.rv(base_name)
            if isinstance(base, (z3.BitVecRef, z3.ArithRef)):
                raise ModelFail("ldm/stm symbolic base")
            addr = int(base)
            regs_l = [ins.reg_name(o.reg) for o in ins.operands[1:]]
            if m.startswith("stm"):
                addr = addr - 4 * len(regs_l) if m == "stmdb" else addr
                for k, rn_ in enumerate(regs_l):
                    ex.mem_write(addr + 4 * k, ex.rv(rn_), 32)
            else:
                for k, rn_ in enumerate(regs_l):
                    ex.set_reg(rn_, ex.mem_read(addr + 4 * k, 32))
            if "!" in ins.op_str:
                ex.set_reg(base_name, addr + (0 if m == "stmdb"
                           else 4 * len(regs_l)) if not
                           m.startswith("stm") else
                           (addr if m == "stmdb" else
                            int(base) + 4 * len(regs_l)))
            continue
        if m in ("pop",):
            sp = ex.regs[13]
            if isinstance(sp, (z3.BitVecRef, z3.ArithRef)):
                raise ModelFail("pop symbolic sp")
            for o in ins.operands:
                rn = ins.reg_name(o.reg)
                if rn == "pc":
                    ex.mem_read(sp & 0xFFFFFFFF, 32)
                else:
                    ex.set_reg(rn, ex.mem_read(sp & 0xFFFFFFFF, 32))
                sp += 4
            ex.regs[13] = sp
            continue
        if m in ("push",):
            n = len(ins.operands)
            sp = ex.regs[13]
            if isinstance(sp, (z3.BitVecRef, z3.ArithRef)):
                raise ModelFail("push symbolic sp")
            sp -= 4 * n
            for k, o in enumerate(ins.operands):
                rn = ins.reg_name(o.reg)
                ex.mem_write((sp + 4 * k) & 0xFFFFFFFF,
                             ex.rv(rn), 32)
            ex.regs[13] = sp
            continue
        # conditional non-branch: add holding constraint
        if cc != "al":
            if ex.flags is None:
                raise ModelFail("cond instr without flags")
            ex.cons.append(cond_holds(cc, ex.flags))
        try:
            exec_insn(ex, ins, m)
        except ModelFail:
            raise
        except Exception as e:
            raise ModelFail(f"{m} {ins.op_str}: {e}")
    sol = solve_cons(ex)
    if sol is None:
        return None, "unsat"
    return materialise(ex, sol), "sat"


def exec_insn(ex, ins, m):
    ops = ins.operands
    def rn(i):
        return ins.reg_name(ops[i].reg)
    if m in ("mov", "movs", "movw"):
        v = ex.opnd(ins, 1)
        if ops[1].shift.type:
            v = ex.shift(v, ops[1].shift.type, ops[1].shift.value)
        ex.set_reg(rn(0), v)
        if m == "movs":
            ex.flags = flags_logic(v if not isinstance(v, int)
                                   else v)
        return
    if m == "movt":
        cur = ex.rv(rn(0))
        imm = ops[1].imm & 0xFFFF
        if isinstance(cur, int):
            ex.set_reg(rn(0), (cur & 0xFFFF) | (imm << 16))
        else:
            ex.set_reg(rn(0), z3.Concat(z3.BitVecVal(imm, 16),
                                        z3.Extract(15, 0, cur)))
        return
    if m in ("add", "adds", "addw", "sub", "subs", "subw",
             "and", "ands", "orr", "orrs", "eor", "eors",
             "bic", "bics", "rsb", "rsbs", "adc", "sbc"):
        base = m.rstrip("s")
        a = ex.rv(rn(1)) if len(ops) > 2 else ex.rv(rn(0))
        b = ex.opnd(ins, 2) if len(ops) > 2 else ex.opnd(ins, 1)
        if len(ops) > 2 and ops[2].shift.type:
            b = ex.shift(b, ops[2].shift.type, ops[2].shift.value)
        ai = a if isinstance(a, int) else None
        if base == "add":
            r = (a + b) if not (isinstance(a, int) and
                                isinstance(b, int)) else \
                (a + b) & 0xFFFFFFFF
            if isinstance(a, int) and isinstance(b, int):
                r = (a + b) & 0xFFFFFFFF
        elif base == "sub":
            r = (a - b) & 0xFFFFFFFF if isinstance(a, int) and \
                isinstance(b, int) else a - b
        elif base == "rsb":
            r = (b - a) & 0xFFFFFFFF if isinstance(a, int) and \
                isinstance(b, int) else b - a
        elif base == "and":
            r = (a & b) if isinstance(a, int) and \
                isinstance(b, int) else a & b
        elif base == "orr":
            r = (a | b) if isinstance(a, int) and \
                isinstance(b, int) else a | b
        elif base == "eor":
            r = (a ^ b) if isinstance(a, int) and \
                isinstance(b, int) else a ^ b
        elif base == "bic":
            r = (a & ~b) & 0xFFFFFFFF if isinstance(a, int) and \
                isinstance(b, int) else a & ~b
        else:
            raise ModelFail(m)
        ex.set_reg(rn(0), r)
        if m.endswith("s") and base in ("add", "sub", "rsb"):
            aa = a if not isinstance(a, int) else \
                z3.BitVecVal(a, 32)
            bb = b if not isinstance(b, int) else \
                z3.BitVecVal(b, 32)
            if base == "add":
                fl, _ = flags_sub(aa, -bb if False else
                                  z3.BitVecVal(0, 32) - bb)
                # addition flags: C = carry out, use z3 on
                # zero-extended sum
                ssum = z3.ZeroExt(1, aa) + z3.ZeroExt(1, bb)
                fl = {"N": z3.Extract(31, 31, r if not
                        isinstance(r, int) else
                        z3.BitVecVal(r, 32)) == 1,
                      "Z": (r == 0) if not isinstance(r, int)
                      else r == 0,
                      "C": z3.Extract(32, 32, ssum) == 1,
                      "V": z3.BoolVal(False)}
                ex.flags = fl
            else:
                fl, _ = flags_sub(aa, bb)
                ex.flags = fl
        elif m.endswith("s"):
            ex.flags = flags_logic(r if not isinstance(r, int)
                                   else z3.BitVecVal(r, 32))
        return
    if m in ("cmp", "cmn", "tst", "teq"):
        a = ex.rv(rn(0))
        b = ex.opnd(ins, 1)
        if ops[1].shift.type:
            b = ex.shift(b, ops[1].shift.type, ops[1].shift.value)
        aa = a if not isinstance(a, int) else z3.BitVecVal(a, 32)
        bb = b if not isinstance(b, int) else z3.BitVecVal(b, 32)
        if m == "cmp":
            ex.flags, _ = flags_sub(aa, bb)
        elif m == "cmn":
            ssum = z3.ZeroExt(1, aa) + z3.ZeroExt(1, bb)
            r = aa + bb
            ex.flags = {"N": z3.Extract(31, 31, r) == 1,
                        "Z": r == 0,
                        "C": z3.Extract(32, 32, ssum) == 1,
                        "V": z3.BoolVal(False)}
        elif m == "tst":
            ex.flags = flags_logic(aa & bb)
        else:
            ex.flags = flags_logic(aa ^ bb)
        return
    if m in ("lsl", "lsls", "lsr", "lsrs", "asr", "asrs",
             "ror", "rors"):
        typ = {"lsl": 1, "lsr": 2, "asr": 3, "ror": 4}[m.rstrip("s")]
        a = ex.rv(rn(1)) if len(ops) > 2 else ex.rv(rn(0))
        b = ex.opnd(ins, 2) if len(ops) > 2 else ex.opnd(ins, 1)
        r = ex.shift(a, typ, b)
        ex.set_reg(rn(0), r)
        if m.endswith("s"):
            ex.flags = flags_logic(r if not isinstance(r, int)
                                   else z3.BitVecVal(r, 32))
        return
    if m in ("mul", "muls"):
        a = ex.rv(rn(1)) if len(ops) > 2 else ex.rv(rn(0))
        b = ex.opnd(ins, 2) if len(ops) > 2 else ex.opnd(ins, 1)
        r = (a * b) & 0xFFFFFFFF if isinstance(a, int) and \
            isinstance(b, int) else a * b
        ex.set_reg(rn(0), r)
        return
    if m in ("ldr", "ldrb", "ldrh", "ldrsh", "ldrsb",
             "ldrd"):
        width = {"ldr": 32, "ldrb": 8, "ldrh": 16,
                 "ldrsh": 16, "ldrsb": 8, "ldrd": 32}[m]
        signed = m in ("ldrsh", "ldrsb")
        o = ops[1]
        if o.type == 3:  # MEM
            if o.mem.base == 15 or (o.mem.base and
                                   ins.reg_name(o.mem.base) == "pc"):
                tgt = ((ins.address + 4) & ~3) + o.mem.disp
                v = int.from_bytes(IMG[tgt - FLASH: tgt - FLASH + 4],
                                   "little")
                ex.set_reg(rn(0), v)
                return
            addr = ex.mem_addr(ins, o)
            v = ex.mem_read(addr, width, signed)
            ex.set_reg(rn(0), v)
            if m == "ldrd":
                v2 = ex.mem_read(addr + 4, 32)
                ex.set_reg(ins.reg_name(ops[2].reg) if len(ops) > 2
                           else rn(0), v2)
            return
        raise ModelFail(f"{m} operand")
    if m in ("str", "strb", "strh", "strd"):
        width = {"str": 32, "strb": 8, "strh": 16, "strd": 32}[m]
        o = ops[1]
        addr = ex.mem_addr(ins, o)
        v = ex.rv(rn(0))
        if not isinstance(v, int) and width < 32:
            v = z3.Extract(width - 1, 0, v)
        ex.mem_write(addr, v, width)
        return
    if m in ("nop", "dmb", "dsb", "isb"):
        return
    if m in ("clz",):
        raise ModelFail("clz unmodelled")
    if m in ("sxtb", "sxth", "uxtb", "uxth"):
        a = ex.rv(rn(1)) if len(ops) > 1 else ex.rv(rn(0))
        w = 8 if "b" in m else 16
        if isinstance(a, int):
            v = a & ((1 << w) - 1)
            if m.startswith("s") and v >= (1 << (w - 1)):
                v -= (1 << w)
            ex.set_reg(rn(0), v & 0xFFFFFFFF)
        else:
            ex.set_reg(rn(0), z3.SignExt(32 - w,
                                         z3.Extract(w - 1, 0, a))
                       if m.startswith("s") else
                       z3.ZeroExt(32 - w, z3.Extract(w - 1, 0, a)))
        return
    if m in ("mla", "mls"):
        a = ex.rv(rn(1)); b = ex.opnd(ins, 2); c = ex.rv(rn(3))
        if isinstance(a, int) and isinstance(b, int) and \
                isinstance(c, int):
            r = (a * b + c) & 0xFFFFFFFF if m == "mla" else \
                (a * b - c) & 0xFFFFFFFF
        else:
            aa = a if not isinstance(a, int) else z3.BitVecVal(a, 32)
            bb = b if not isinstance(b, int) else z3.BitVecVal(b, 32)
            cc2 = c if not isinstance(c, int) else z3.BitVecVal(c, 32)
            r = aa * bb + cc2 if m == "mla" else aa * bb - cc2
        ex.set_reg(rn(0), r)
        return
    if m in ("mvn", "mvns"):
        v = ex.opnd(ins, 1)
        r = (~v) & 0xFFFFFFFF if isinstance(v, int) else ~v
        ex.set_reg(rn(0), r)
        if m == "mvns":
            ex.flags = flags_logic(r if not isinstance(r, int)
                                   else z3.BitVecVal(r, 32))
        return
    if m in ("sdiv", "udiv"):
        a = ex.rv(rn(1)) if len(ops) > 2 else ex.rv(rn(0))
        b = ex.opnd(ins, 2) if len(ops) > 2 else ex.opnd(ins, 1)
        aa = a if not isinstance(a, int) else z3.BitVecVal(a, 32)
        bb = b if not isinstance(b, int) else z3.BitVecVal(b, 32)
        ex.set_reg(rn(0), aa / bb if m == "sdiv" else z3.UDiv(aa, bb))
        return
    if m in ("ubfx", "sbfx"):
        a = ex.rv(rn(1))
        lsb = ops[2].imm
        wdt = ops[3].imm
        if isinstance(a, int):
            v = (a >> lsb) & ((1 << wdt) - 1)
            if m == "sbfx" and v >= (1 << (wdt - 1)):
                v -= (1 << wdt)
            ex.set_reg(rn(0), v & 0xFFFFFFFF)
        else:
            e = z3.Extract(lsb + wdt - 1, lsb, a)
            ex.set_reg(rn(0), z3.SignExt(32 - wdt, e) if
                       m == "sbfx" else z3.ZeroExt(32 - wdt, e))
        return
    raise ModelFail(f"unmodelled {m}")


def solve_cons(ex):
    s = z3.Solver()
    s.set("timeout", SOLVE_TIMEOUT_MS)
    for c in ex.cons:
        if isinstance(c, bool):
            if not c:
                return None
            continue
        s.add(c)
    if s.check() != z3.sat:
        return None
    mdl = s.model()
    out = {}
    for name, v in ex.vars.items():
        try:
            out[name] = mdl.eval(v, model_completion=True).as_long()
        except Exception:
            out[name] = 0
    return out


def materialise(ex, sol):
    seed = {"regs": {}, "image_mods": {}, "pokes": {},
            "call_model": None}
    # memory variables -> seed bytes at their addresses
    widths = {}
    for name in ex.vars:
        if name.startswith("m") and "_" in name:
            try:
                addr = int(name[1:9], 16)
                width = int(name[10:])
            except Exception:
                continue
            widths[addr] = width
    for addr, width in widths.items():
        val = 0
        # value may be spread over the var of this width
        val = sol.get(f"m{addr:08x}_{width}", 0)
        data = (val & ((1 << width) - 1)).to_bytes(width // 8,
                                                  "little")
        if SCRATCH <= addr < SCRATCH + 0x40000:
            seed["image_mods"][addr] = data
        else:
            seed["pokes"][addr] = data
    if ex.mode == "A":
        for i in range(4):
            nm = f"a{i}"
            if nm in sol:
                seed["regs"][i] = sol[nm]
    if ex.call_order:
        cm = {}
        for tgt, retvar in ex.call_order:
            nm = retvar.decl().name()
            cm.setdefault(tgt, []).append(sol.get(nm, 0))
        seed["call_model"] = cm
    return seed


def find_paths(blocks, entry, target, max_blocks=48, max_paths=6):
    succ = {}
    for b, insns in blocks.items():
        outs = []
        for ins in insns:
            m = ins.mnemonic.lower()
        if m.endswith(".w") or m.endswith(".n"):
            m = m[:-2]
            if ins.operands and ins.operands[0].type == 2 and \
                    (m.startswith("b") or m in ("cbz", "cbnz")):
                outs.append(ins.operands[0].imm)
            if m in ("bl", "blx") and ins.operands and \
                    ins.operands[0].type == 2:
                t = ins.operands[0].imm
                if entry <= t < entry + 0x100000:
                    outs.append(t)
        # fallthrough
        if insns:
            last = insns[-1]
            nxt = last.address + last.size
            if nxt not in outs:
                outs.append(nxt)
        succ[b] = [o for o in outs if o in blocks]
    paths = []
    def dfs(cur, seen, acc):
        if len(paths) >= max_paths or len(acc) > max_blocks:
            return
        if cur == target:
            paths.append(list(acc))
            return
        for o in succ.get(cur, []):
            if o in seen:
                continue
            seen.add(o)
            acc.append(o)
            dfs(o, seen, acc)
            acc.pop()
            seen.discard(o)
    dfs(entry, {entry}, [entry])
    return paths


def gen_attempts(addr, size, targets, ctx):
    """Yield attempt dicts in mw1 SPECS shape."""
    try:
        fn = gen_band.Func(addr, size, MD)
    except Exception:
        try:
            fn = gen_band.Func(addr, size + 256, MD)
        except Exception as e:
            raise ModelFail(f"CFG: {e}")
    blocks = {b: list(blk) for b, blk in fn.blocks.items()
              if b < addr + size}
    attempts = []
    for tgt in targets:
        def build(ctx, tgt=tgt, blocks=blocks, addr=addr):
            paths = find_paths(blocks, addr, tgt)
            if not paths:
                return None, "no CFG path entry->target"
            last_err = None
            for mode in ("B", "A"):
                for p in paths[:3]:
                    try:
                        seed, outcome = run_path(blocks, p, ctx,
                                                 tgt, mode)
                    except ModelFail as e:
                        last_err = str(e)
                        continue
                    if seed is not None:
                        return seed, f"sat mode={mode} pathlen={len(p)}"
                    last_err = outcome
            return None, f"no seed ({last_err})"
        attempts.append({"target": tgt, "build": build,
                         "note": "generic path-condition Z3 (mumw)"})
    return attempts


def main():
    args = sys.argv[1:]
    stage = int(args[args.index("--stage") + 1]) if "--stage" in \
        args else 1
    limit = int(args[args.index("--limit") + 1]) if "--limit" in \
        args else None
    want = None
    if "--addrs" in args:
        want = {f"0x{int(a, 16):08x}" for a in
                args[args.index("--addrs") + 1].split(",")}
    pop = json.loads(POP.read_text())["functions"]
    raw = json.loads(RAW.read_text()) if RAW.exists() else {}
    todo = []
    for f in pop:
        if len(f["uncovered"]) != stage and not (
                stage == 2 and len(f["uncovered"]) == 2):
            continue
        if want and f["address"] not in want:
            continue
        if f["address"] in raw:
            continue
        todo.append(f)
    if limit:
        todo = todo[:limit]
    print(f"stage {stage}: {len(todo)} records", flush=True)
    case_counter = [990000]
    for n, f in enumerate(todo, 1):
        addr = int(f["address"], 16)
        t0 = time.time()
        entry = {"stage": stage, "attempts": []}
        try:
            prior = f["prior"]
            led_size = f["size"]
            size = led_size
            sc = prior.get("size_correction")
            if sc:
                size = sc.get("adjudicated_span") or size
            img = IMG
            orig = img[addr - FLASH: addr - FLASH + size]
            import ha_produce
            try:
                table, _p, _e = ha_produce.analyse(addr, size, img)
            except Exception:
                table = {}
            ft.HA_ENTRY = table
            ft.HA_EXT = True
            cand = mw.compile_cand(addr, size, prior)
            if cand is None:
                entry["error"] = "candidate compile failed"
                raise SystemExit
            struct = ft.derive(addr, size, img)
            regs0 = ft.base_regs(struct)
            blocks = mw.block_map(addr, size)
            ctx = mw.Ctx(addr, size, struct, regs0)
            for pname, prof in ft.PROFILES:
                im, pk = ft.build_case(struct, pname, prof, img)
                ctx.images[pname] = (im, pk)
            targets = [int(t, 16) for t in f["uncovered"]]
            try:
                attempts = gen_attempts(addr, size, targets, ctx)
            except ModelFail as e:
                entry["error"] = f"generic-model-incomplete: {e}"
                attempts = []
            scored = set()
            for att in attempts:
                arow = {"target": f"0x{att['target']:08x}",
                        "note": att["note"]}
                try:
                    seed, outcome = att["build"](ctx)
                except Exception as e:
                    arow["solver"] = \
                        f"error: {type(e).__name__}: {e}"[:200]
                    entry["attempts"].append(arow)
                    continue
                arow["solver"] = outcome
                if seed is None:
                    entry["attempts"].append(arow)
                    continue
                r1 = mw._replay(orig, cand, addr, regs0, ctx, seed,
                                blocks, att["target"], case_counter)
                arow.update({k: r1[k] for k in
                             ("seed", "replay", "replay_detail",
                              "target_hit") if k in r1})
                if r1.get("cov_error"):
                    arow["cov_error"] = r1["cov_error"]
                if r1["replay"] == "pass" and r1["target_hit"]:
                    scored.add(att["target"])
                entry["attempts"].append(arow)
                if time.time() - t0 > WALL_CAP_S:
                    arow["cap_hit"] = True
                    break
            entry["scored"] = bool(scored)
            entry["new_blocks"] = [f"0x{b:08x}" for b in
                                   sorted(scored)]
            entry["seed_found"] = any(
                a.get("seed") for a in entry["attempts"])
        except SystemExit:
            pass
        except Exception as e:
            entry["error"] = f"{type(e).__name__}: {e}"[:200]
        entry["wall_min"] = round((time.time() - t0) / 60, 2)
        if entry["wall_min"] * 60 > WALL_CAP_S:
            entry["cap_hit"] = True
        raw[f["address"]] = entry
        RAW.write_text(json.dumps(raw, indent=1))
        print(f"[{n}/{len(todo)}] {f['address']} "
              f"scored={entry.get('scored')} "
              f"new={entry.get('new_blocks')} "
              f"wall={entry['wall_min']} err={entry.get('error')}",
              flush=True)
    return 0


if __name__ == "__main__":
    sys.exit(main())
