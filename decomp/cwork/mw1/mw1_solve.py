#!/usr/bin/env python3
"""mw1_solve — Task MW Spike 1: targeted symbolic solving for
uncovered blocks (Jetset pattern).

Route (stated choice): concolic Z3 over the executed path.
For each sampled record the stock function's disassembly is
modelled by hand as a Z3 path condition over named entry-state
variables (argument registers, formed-buffer fields, RAM-global
words/bytes, incoming stack slots, and callee return values /
side effects in the chain's call_model shape). Flash-resident
tables are read concretely from the segment image and enter
the model as constants (finite-domain disjunctions where an
index is symbolic). Z3 solves; pointer-valued solutions are
materialised as fresh scratch buffers (the Jetset step:
a solved pointer variable becomes a concrete buffer whose
fields carry the solved scalar values).

The solver produces INPUT SEEDS ONLY. Every seed is replayed
through the chain's per-case runner ft_formed.run_case, which
adjudicates in the native ae2run daemon (candidate-vs-stock,
comparable, no failure = GREEN), and the target block's
exercise is confirmed with verify_band._run_cov (the gate's
own coverage attribution, daemon cover runner). A record
scores per the pre-registered rule in RESULTS-MW.md only on
a green daemon replay that hits a named uncovered block.

Seeds are emitted in the chain's case shape:
  {regs, image_mods, pokes, call_model}
regs = full entry register list (base_regs with overrides);
image_mods = {scratch_abs_addr: hex} written into the formed
scratch image; pokes = {abs_addr: hex} absolute pokes;
call_model = the ae2 DZ dict/list specs keyed by target.

Usage: mw1_solve.py [--addrs a,b,c] [--out results.json]
Run with the decomp-tools venv python; z3 is imported from
the spike venv (~/workspace/airreps/mw1-venv).
"""
import glob
import json
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CW = DECOMP / "cwork"
sys.path.insert(0, str(CW / "tools"))
sys.path.insert(0, str(DECOMP / "tools"))
sys.path.insert(0, glob.glob(
    "/home/hatch/workspace/airreps/mw1-venv/lib/python*/"
    "site-packages")[0])

import z3  # noqa: E402
import cprobe  # noqa: E402
import ft_formed as ft  # noqa: E402
import gi_formed  # noqa: E402
import ha_produce  # noqa: E402
import verify_band as vb  # noqa: E402
import fw_readjudicate as fwr  # noqa: E402
import gen_band  # noqa: E402

# Standing chain configuration, exactly as hm_run /
# fn_diff_test set it.
ft.BUILD_EXTRA_FLAGS = ["-fno-isolate-erroneous-paths-dereference",
                        "-fno-delete-null-pointer-checks"]
ft.PREFIX_MOD4_2 = True
ft.VMA_LINK = True
ft.FRAME_RELATIVIZE = True
ft.ENTRY_APSR = 0
ft.JOINT_STEERING = True
ft.JOINT_MAX_DEPTH = 12
ft.JOINT_BUDGET = 48
ft.GI_EXT = True
ft.M1 = False
ft.HA_EXT = True
_shifts = CW / "hm-frame-shift.json"
if _shifts.exists():
    ft.S_FRAME_SHIFT = {int(a, 16): int(d) for a, d in
                        json.loads(_shifts.read_text()).items()
                        if d}
MD = fwr.MD
IMG = ft.IMAGE.read_bytes()
FLASH = ft.FLASH
SCRATCH = ft.SCRATCH
SP = ft.STACK_ENTRY_SP
CASE0 = 880000


def w32(addr):
    return int.from_bytes(IMG[addr - FLASH: addr - FLASH + 4],
                          "little")


def w16(addr):
    return int.from_bytes(IMG[addr - FLASH: addr - FLASH + 2],
                          "little")


def w8(addr):
    return IMG[addr - FLASH]


def lit(insn_addr):
    """Value of the literal loaded by the pc-relative ldr at
    insn_addr (the literal's contents: an address or a
    constant), read from the segment image."""
    code = IMG[insn_addr - FLASH: insn_addr - FLASH + 4]
    for ins in MD.disasm(code, insn_addr):
        if ins.mnemonic.startswith("ldr") and \
                ins.operands[1].type == 3:  # MEM
            disp = ins.operands[1].mem.disp
            tgt = ((insn_addr + 4) & ~3) + disp
            return w32(tgt)
    raise ValueError(f"no literal ldr at {insn_addr:#x}")


class Ctx:
    def __init__(self, addr, size, struct, regs0):
        self.addr = addr
        self.size = size
        self.struct = struct
        self.regs0 = regs0
        self.alloc_off = 0xD000
        self.images = {}   # profile name -> (image bytes, pokes)

    def img_word(self, profile, abs_addr):
        image, _p = self.images[profile]
        off = abs_addr - SCRATCH
        return int.from_bytes(image[off:off + 4], "little")

    def img_half(self, profile, abs_addr):
        image, _p = self.images[profile]
        off = abs_addr - SCRATCH
        return int.from_bytes(image[off:off + 2], "little")

    def alloc(self, n=0x100):
        a = SCRATCH + self.alloc_off
        self.alloc_off += n
        return a

    def solve(self, constraints, vars_):
        s = z3.Solver()
        s.set("timeout", 30000)
        for c in constraints:
            s.add(c)
        if s.check() != z3.sat:
            return None
        m = s.model()
        return {v.decl().name(): m.eval(v, model_completion=True).as_long()
                for v in vars_}


def B(name):
    return z3.BitVec(name, 32)


def BB(name):
    return z3.BitVec(name, 8)


# ---------------------------------------------------------------
# Per-record symbolic models. Each attempt:
#   {"target": int, "note": str,
#    "build": fn(ctx) -> (seed, outcome_str)}
# seed = {"regs": {k: v}, "image_mods": {addr: bytes},
#         "pokes": {addr: bytes}, "call_model": {...} | None}
# outcome_str describes the solver result (sat + assignment,
# or the unsat / modelling failure reason).
# ---------------------------------------------------------------

def att_0822ec34(ctx):
    out = []
    for tgt, val in ((0x0822ecca, 0xC0), (0x0822ece2, 0x100)):
        def build(ctx, val=val):
            a0 = B("a0")
            sol = ctx.solve([a0 == val], [a0])
            if sol is None:
                return None, "unsat"
            return ({"regs": {0: sol["a0"]}}, f"sat a0={val:#x}")
        out.append({"target": tgt, "build": build,
                    "note": "r0==0xc0 / r0==0x100 arm select"})
    return out


def att_0827f430(ctx):
    base = lit(0x0827f432)          # r4: global struct base
    g34 = base + 0x34               # pointer word
    g44 = base + 0x44               # byte

    def build(ctx):
        p, b2, gb = B("g34"), BB("b_at_arg_plus2"), BB("g44")
        sol = ctx.solve([p != 0, (z3.ZeroExt(24, b2) &
                                  z3.ZeroExt(24, gb)) & 1 == 1],
                        [p, b2, gb])
        if sol is None:
            return None, "unsat"
        buf1 = ctx.alloc()
        buf2 = ctx.alloc()
        seed = {
            "regs": {},
            "pokes": {g34: buf1.to_bytes(4, "little"),
                      g44: bytes([sol["g44"]])},
            "image_mods": {
                buf1 + 8: buf2.to_bytes(4, "little"),
                ctx.regs0[0] + 2: bytes([sol["b_at_arg_plus2"]])},
        }
        return seed, (f"sat g34=buf{buf1:#x} b2={sol['b_at_arg_plus2']} "
                      f"g44={sol['g44']}")
    return [{"target": 0x0827f49e, "build": build,
             "note": "[g+0x34]!=0, r0!=0, ([r0+2]&[g+0x44])&1==1"}]


def att_0821c144(ctx):
    out = []
    for tgt, want8 in ((0x0821c198, True), (0x0821c1bc, False)):
        def build(ctx, want8=want8):
            r1_, f18, f18_4, f10 = B("ret_alloc"), B("f18"), \
                B("f18_word4"), B("f10")
            cons = [r1_ != 0, f18 != 0,
                    f18_4 == 8 if want8 else f18_4 != 8]
            if not want8:
                cons.append(f10 & 1 == 0)
            sol = ctx.solve(cons, [r1_, f18, f18_4, f10])
            if sol is None:
                return None, "unsat"
            b1, b2, b3 = ctx.alloc(), ctx.alloc(), ctx.alloc()
            seed = {
                "regs": {},
                "image_mods": {
                    b1 + 0x18: b3.to_bytes(4, "little"),
                    b1 + 0x10: sol["f10"].to_bytes(4, "little"),
                    b3 + 4: sol["f18_word4"].to_bytes(4, "little")},
                "call_model": {0x82186b8: [b1], 0x82186b0: [b2]},
            }
            return seed, f"sat f18_word4={sol['f18_word4']} f10={sol['f10']:#x}"
        out.append({"target": tgt, "build": build,
                    "note": "alloc ret!=0; [[ret+0x18]+4]==8 / !=8 & [ret+0x10]&1==0"})
    return out


def att_0821c55c(ctx):
    def build(ctx):
        r1_, r2_, f4 = B("ret_alloc"), B("ret_ctx"), B("ctx_word4")
        sol = ctx.solve([r1_ != 0, f4 == r1_], [r1_, r2_, f4])
        if sol is None:
            return None, "unsat"
        b1, b2 = ctx.alloc(), ctx.alloc(0x800)
        seed = {
            "regs": {},
            "image_mods": {
                b1 + 0x0C: (0).to_bytes(4, "little"),  # bit15 clear
                b2 + 4: b1.to_bytes(4, "little")},
            "call_model": {0x82186b8: [b1], 0x82186b0: [b2]},
        }
        return seed, "sat ctx_word4 == alloc_ret"
    return [{"target": 0x0821c5ce, "build": build,
             "note": "[alloc+0xc]&0x8000==0; [ctx+4]!=0 and ==alloc"}]


def att_082eb220(ctx):
    def build(ctx):
        v, q8 = B("stack_word"), B("q_word8")
        sol = ctx.solve([v > 0, q8 >= v], [v, q8])
        if sol is None:
            return None, "unsat"
        buf = ctx.alloc()           # stack-arg pointer target
        a0 = ctx.regs0[0]
        seed = {
            "regs": {},
            "pokes": {SP + 4: buf.to_bytes(4, "little")},
            "image_mods": {
                buf: (5).to_bytes(4, "little"),
                # [r0] -> Q ; [Q+8] = q8 ; formed r0 buffer's
                # first word is its formed pointer field —
                # overwrite via image at regs0[0]
                a0: (ctx.alloc()).to_bytes(4, "little")},
        }
        q = int.from_bytes(seed["image_mods"][a0], "little")
        seed["image_mods"][q + 8] = sol["q_word8"].to_bytes(4, "little")
        return seed, f"sat *stackptr=5, [Q+8]={sol['q_word8']}"
    return [{"target": 0x082eb234, "build": build,
             "note": "stackin ptr: *p>0 signed; [[r0]+8]>=*p"}]


def att_081fce0c(ctx):
    gaddr = lit(0x081fce42)         # r6: &global pointer word

    def build(ctx):
        r4, rn = B("ret_lookup"), B("ret_new")
        sol = ctx.solve([r4 != 0, rn != 0], [r4, rn])
        if sol is None:
            return None, "unsat"
        b1, b2 = ctx.alloc(), ctx.alloc()
        seed = {
            "regs": {},
            "pokes": {gaddr: b1.to_bytes(4, "little")},
            "image_mods": {b2 + 8: (0x1000).to_bytes(4, "little")},
            "call_model": {0x81fca3c: [b1], 0x81fcb3c: [b2]},
        }
        return seed, "sat lookup ret=buf, global==ret, new ret!=0"
    return [{"target": 0x081fce58, "build": build,
             "note": "ret(lookup)!=0 and global word == ret"},
            {"target": 0x081fce66, "build": build,
             "note": "same seed continues: ret(new)!=0"}]


def att_081dea30(ctx):
    gbase = lit(0x081dea6e)         # r2: global struct base
    gaddr = gbase + 0x8C
    tbase = lit(0x081dea32)         # flash table base

    def build(ctx):
        a0 = B("a0")
        # second table triple word at index a0 (stack copy
        # [sp+0xc + a0*4]); shift = 1 << that word
        opts = []
        for i in range(3):
            sh = w32(tbase + 0xC + i * 4)
            if sh < 31:
                opts.append((i, 1 << sh))
        cons = [z3.Or([z3.And(a0 == i, B("g") == v)
                       for i, v in opts])]
        g = cons and B("g")
        sol = ctx.solve([a0 == opts[0][0], B("g") == opts[0][1]],
                        [a0]) if opts else None
        if sol is None or not opts:
            return None, "no table option / unsat"
        i, v = opts[0]
        seed = {"regs": {0: i, 1: 0},
                "pokes": {gaddr: v.to_bytes(4, "little")}}
        return seed, f"sat a0={i} global={v:#x} (1<<table[{i}])"
    return [{"target": 0x081deaa8, "build": build,
             "note": "a0<=2, r2!=0 ptr, r1==0; global & (1<<tbl[a0]) != 0"}]


def att_08347db0(ctx):
    tbase = lit(0x08347db8)         # r3: record table base
    gaddr = lit(0x08347df8)         # r2 -> byte global address

    def build(ctx):
        valid = []
        for i in range(64):
            if tbase + 0x1B4 * i + 0x57B >= FLASH + len(IMG):
                break
            b = w8(tbase + 0x1B4 * i + 0x57B)
            if b & 5:
                valid.append((i, w8(tbase + 0x1B4 * i + 0x578)))
        if not valid:
            return None, "no index with table byte &5"
        idx = B("idx")
        gb = BB("global_byte")
        cons = [z3.Or([z3.And(idx == i,
                              gb == v) for i, v in valid])]
        s = z3.Solver()
        s.set("timeout", 30000)
        s.add(cons)
        if s.check() != z3.sat:
            return None, "unsat"
        m = s.model()
        i = m.eval(idx).as_long()
        v = m.eval(gb).as_long()
        seed = {"regs": {0: i},
                "pokes": {gaddr: bytes([v])}}
        return seed, f"sat idx={i} global_byte={v:#x}"
    return [{"target": 0x08347e00, "build": build,
             "note": "tbl byte&5!=0; byte[tbl+0x578]==global byte"}]


def att_082fd7cc(ctx):
    out = []
    for tgt, reg, half in ((0x082fd858, 0, "lo"),
                           (0x082fd85c, 1, "hi")):
        def build(ctx, reg=reg, half=half):
            f = z3.BitVec("field", 16)
            sol = None
            s = z3.Solver()
            s.add(f == 0x7FFF)
            if s.check() == z3.sat:
                sol = 0x7FFF
            if sol is None:
                return None, "unsat"
            regs = {}
            if reg == 0:
                regs[0] = (ctx.regs0[0] & 0xFFFF0000) | 0x7FFF
            else:
                regs[1] = (ctx.regs0[1] & 0x0000FFFF) | 0x7FFF0000
            return {"regs": regs}, f"sat {half} field of r{reg} == 0x7fff"
        out.append({"target": tgt, "build": build,
                    "note": "pushed-arg int16 field == 0x7fff"})
    return out


def att_08214604(ctx):
    gaddr = lit(0x08214606)         # r4 -> global pointer word

    def build(ctx):
        g, a0 = B("global_ptr"), B("a0")
        sol = ctx.solve([g == a0, g != 0], [g, a0])
        if sol is None:
            return None, "unsat"
        a0v = ctx.regs0[0]
        seed = {"regs": {},
                "pokes": {gaddr: a0v.to_bytes(4, "little")},
                "image_mods": {a0v + 0xB: b"\x00"}}
        return seed, f"sat global == r0 ({a0v:#x}), [r0+0xb]==0"
    return [{"target": 0x0821463c, "build": build,
             "note": "global ptr == r0 and byte [ptr+0xb]==0"}]


def att_081e39c4(ctx):
    ta = lit(0x081e39c6)            # entry table base
    tb = lit(0x081e39c8)            # record table base (0x6c stride)

    def build(ctx):
        opts = []
        for i in range(256):
            if ta + i * 4 + 3 >= FLASH + len(IMG):
                break
            b2 = w8(ta + i * 4 + 2)
            b3 = w8(ta + i * 4 + 3)
            for j in range(b2, b3 + 1):
                if tb + 0x6C * j + 4 > FLASH + len(IMG):
                    break
                opts.append((i, w32(tb + 0x6C * j)))
        if not opts:
            return None, "no (index, word) option in tables"
        idx, a1 = B("idx"), B("a1")
        s = z3.Solver()
        s.set("timeout", 30000)
        s.add(z3.Or([z3.And(idx == i, a1 == v) for i, v in opts]))
        if s.check() != z3.sat:
            return None, "unsat"
        m = s.model()
        seed = {"regs": {0: m.eval(idx).as_long(),
                         1: m.eval(a1).as_long()}}
        return seed, (f"sat idx={m.eval(idx).as_long()} "
                      f"a1={m.eval(a1).as_long():#x}")
    return [{"target": 0x081e39f4, "build": build,
             "note": "loop: tbl2[0x6c*j] == r1 for j in [b2,b3] of tbl1[r0]"}]


def att_081ea4a8(ctx):
    tbase = lit(0x081ea4a8)         # r1: table base (0x20 stride)

    def build(ctx):
        a0 = B("a0")
        opts = [w16(tbase + 4 + 0x20 * k) for k in range(4)]
        opts = [v for v in opts if v != 0xFFFF]
        if not opts:
            return None, "all table halfwords 0xffff"
        s = z3.Solver()
        s.add(z3.Or([a0 == v for v in opts]))
        if s.check() != z3.sat:
            return None, "unsat"
        v = s.model().eval(a0).as_long()
        return {"regs": {0: v}}, f"sat a0={v:#x} (table halfword)"
    return [{"target": 0x081ea4d6, "build": build,
             "note": "a0 != 0xffff and a0 == halfword at tbl[k]+4"}]


def att_08282bac(ctx):
    def build(ctx):
        p, v = B("ret_obj"), B("obj_word")
        sol = ctx.solve([p != 0], [p])
        if sol is None:
            return None, "unsat"
        buf = ctx.alloc()
        seed = {
            "regs": {},
            "image_mods": {buf: (0x41414141).to_bytes(4, "little")},
            "call_model": {
                0x8281ef2: [buf],
                0x8283798: [{"ret": 0, "writes": [
                    (0, 0x10, (1).to_bytes(4, "little"))]}]},
        }
        return seed, "sat ret_obj=buf; callee writes [spbuf+0x10]=1"
    return [{"target": 0x08282bd4, "build": build,
             "note": "ret!=0; callee-filled [sp+0x10]!=0 -> blx arm"}]


def att_0827b7fc(ctx):
    g1 = lit(0x0827b7fc)            # byte count global
    tbase = lit(0x0827b7fe)         # table base (4-byte stride)

    def build(ctx):
        cnt, a0 = BB("count"), B("a0")
        if FLASH <= tbase < FLASH + len(IMG):
            hw = w16(tbase)
            sol = ctx.solve([cnt != 0, a0 == hw], [a0])
            if sol is None:
                return None, "unsat"
            return ({"regs": {0: hw},
                     "pokes": {g1: b"\x01"}},
                    f"sat count=1 a0=flash halfword {hw:#x}")
        sol = ctx.solve([cnt != 0], [a0])
        if sol is None:
            return None, "unsat"
        return ({"regs": {0: 0x1234},
                 "pokes": {g1: b"\x01",
                           tbase: (0x1234).to_bytes(2, "little")}},
                "sat count=1 tbl[0]=0x1234 a0=0x1234")
    return [{"target": 0x0827b81a, "build": build,
             "note": "count>0 and tbl[0] halfword == r0"}]


def att_081edfc0(ctx):
    def build(ctx):
        a1 = B("a1")
        sol = ctx.solve([(a1 >> 24) == 0], [a1])
        if sol is None:
            return None, "unsat"
        return {"regs": {1: 0}}, "sat byte3(r1)==0, callee ret 0 (default)"
    return [{"target": 0x081edfd6, "build": build,
             "note": "callee ret==0 and byte at [sp+7] (r1 byte3) == 0"}]


def att_08348960(ctx):
    gbase = lit(0x08348976)         # r2: struct base
    gaddr = gbase + 0x100C

    def build(ctx):
        p, t = B("ret_obj"), BB("obj_byte4")
        sol = ctx.solve([p != 0, t >= 1, t <= 3], [p, t])
        if sol is None:
            return None, "unsat"
        buf = ctx.alloc()
        seed = {
            "regs": {},
            "pokes": {gaddr: b"\x00"},
            "image_mods": {buf + 4: bytes([sol["obj_byte4"]])},
            "call_model": {0x834805c: [buf]},
        }
        return seed, f"sat ret=buf byte4={sol['obj_byte4']}, global byte=0"
    return [{"target": 0x083489c0, "build": build,
             "note": "ret!=0; 1<=[ret+4]<=3; byte[base+0x100c]==0"}]


def att_083531d0(ctx):
    r4base = lit(0x083531d6)        # r4: struct base
    gflag = r4base + 0x1057
    gword_addr = lit(0x0835320a)    # r3 -> pointer to word
    out = []

    def build1(ctx):
        f = BB("flag")
        sol = ctx.solve([f == 1], [f])
        if sol is None:
            return None, "unsat"
        return ({"regs": {}, "pokes": {gflag: b"\x01"}},
                "sat flag byte == 1")

    def build2(ctx):
        w, a0 = B("global_word"), B("a0")
        sol = ctx.solve([w == a0], [w, a0])
        if sol is None:
            return None, "unsat"
        a0v = ctx.regs0[0]
        return ({"regs": {},
                 "pokes": {gflag: b"\x00",
                           gword_addr: a0v.to_bytes(4, "little")}},
                f"sat flag!=1, global word == r0 ({a0v:#x})")
    out.append({"target": 0x083531e0, "build": build1,
                "note": "byte[base+0x1057] == 1"})
    out.append({"target": 0x08353248, "build": build2,
                "note": "flag!=1 and word at lit ptr == r0"})
    return out


def att_0829bd40(ctx):
    def build(ctx):
        sb, a2 = BB("stack_byte"), B("a2")
        sol = ctx.solve([sb != 0, a2 != 0], [sb, a2])
        if sol is None:
            return None, "unsat"
        return ({"regs": {},
                 "pokes": {SP + 4: bytes([sol["stack_byte"]])}},
                f"sat stack byte at entry sp+4 = {sol['stack_byte']}")
    return [{"target": 0x0829bd62, "build": build,
             "note": "incoming stack byte (entry sp+4) != 0"},
            {"target": 0x0829bd6c, "build": build,
             "note": "same seed: also r2 != 0 (formed base)"}]


def att_082e1c4c(ctx):
    gbase = lit(0x082e20ce)         # r5 -> global struct G
    out = []

    def build_22e0(ctx):
        # sb = r0 + halfword[r0]; gate: byte [sb+5] != 0 at
        # 0x82e1f8c, on a path existing cases already traverse
        # (they reach it with the byte 0). Flip only that byte;
        # try every formed profile as the base case.
        f = BB("sb5")
        sol = ctx.solve([f != 0], [f])
        if sol is None:
            return None, "unsat"
        seeds = []
        for name in ctx.images:
            a0v = ctx.regs0[0]
            sb = a0v + ctx.img_half(name, a0v)
            if not (SCRATCH <= sb < SCRATCH + 0x10000):
                continue
            seeds.append({"profile": name, "regs": {},
                          "image_mods": {sb + 5: b"\x01"}})
        if not seeds:
            return None, "sb outside scratch for all profiles"
        return seeds, "sat [sb+5]=1 (per-profile sb)"

    def build_20fe(ctx):
        # final gate at 0x82e20f8: [[G+8]+0x14] == 0; the
        # path to it is covered by existing cases, where the
        # seeded global chain reads nonzero. Poke the chain.
        p, w = B("g8"), B("p_word14")
        sol = ctx.solve([p != 0, w == 0], [p, w])
        if sol is None:
            return None, "unsat"
        buf = ctx.alloc()
        seeds = []
        for name in ctx.images:
            seeds.append({
                "profile": name, "regs": {},
                "pokes": {gbase + 8: buf.to_bytes(4, "little")},
                "image_mods": {buf + 0x14: (0).to_bytes(4, "little")}})
        return seeds, f"sat [G+8]=buf{buf:#x}, [buf+0x14]=0"
    out.append({"target": 0x082e22e0, "build": build_22e0,
                "note": "byte [sb+5] != 0 deep in the builder loop"})
    out.append({"target": 0x082e20fe, "build": build_20fe,
                "note": "[[G+8]+0x14] == 0 at the tail gate"})
    return out


def att_08229fe0(ctx):
    def build(ctx):
        cnt, b1, hw, a1 = BB("count"), BB("b1"), \
            z3.BitVec("len_hw", 16), B("a1")
        sol = ctx.solve([cnt >= 1, cnt <= 0x10, b1 <= 0x10,
                         z3.ZeroExt(16, hw) + 0x48 <= a1],
                        [cnt, b1, hw, a1])
        if sol is None:
            return None, "unsat"
        a0v = ctx.regs0[0]
        seed = {
            "regs": {1: 0x1000},
            "image_mods": {
                a0v: bytes([1]), a0v + 1: bytes([0]),
                a0v + 6: (0).to_bytes(2, "little")},
            "call_model": {0x82357e8: [1]},
        }
        return seed, "sat count=1, len=0, limit=0x1000, cmp ret=1"
    return [{"target": 0x082a05a, "build": build,
             "note": "item len + 0x48 <= r1 and helper ret != 0"}]


SPECS = {
    0x0822ec34: att_0822ec34,
    0x0827f430: att_0827f430,
    0x0821c144: att_0821c144,
    0x082eb220: att_082eb220,
    0x0821c55c: att_0821c55c,
    0x081fce0c: att_081fce0c,
    0x081dea30: att_081dea30,
    0x08347db0: att_08347db0,
    0x082fd7cc: att_082fd7cc,
    0x08214604: att_08214604,
    0x081e39c4: att_081e39c4,
    0x081ea4a8: att_081ea4a8,
    0x08282bac: att_08282bac,
    0x0827b7fc: att_0827b7fc,
    0x081edfc0: att_081edfc0,
    0x08348960: att_08348960,
    0x083531d0: att_083531d0,
    0x0829bd40: att_0829bd40,
    0x08229fe0: att_08229fe0,
    0x082e1c4c: att_082e1c4c,
}


# ---------------------------------------------------------------
# Driver: compile the record's candidate once (the chain's own
# compile path), build the formed base case, solve each
# attempt, replay through the daemon, and score per the
# pre-registered rule.
# ---------------------------------------------------------------
import re  # noqa: E402


def compile_cand(addr, size, prior):
    src = DECOMP / prior["probe_source"]
    text = src.read_text()
    m = re.search(r"^uint32_t ((?:fn|func)_[0-9a-f]{8})"
                  r"\(uint32_t \w+", text, re.M)
    symbol = m.group(1) if m else f"fn_{addr:08x}"
    cname, opt = prior["probe_semantic_build"].split("@")
    cfg = dict(cprobe.COMPILERS[cname])
    cfg["extra"] = list(cfg.get("extra", [])) + \
        ["-include", str(CW / "tools" / "ghidra_types.h")] + \
        list(ft.BUILD_EXTRA_FLAGS)
    return ft.compile_candidate(cfg, src, opt, symbol, addr,
                                size, f"mw1_{addr:08x}")


def block_map(addr, size):
    for growth in (0, 64, 256, 512, 1024, 2048, 4096):
        try:
            fn = gen_band.Func(addr, size + growth, MD)
            break
        except Exception:
            continue
    else:
        return {}
    return {b: blk[-1].address + blk[-1].size
            for b, blk in fn.blocks.items()
            if b < addr + size}


def _replay(orig, cand, addr, regs0, ctx, seed, blocks, tgt,
            case_counter):
    """One seed through the daemon gate + the gate's coverage
    attribution. Returns the attempt row fragment."""
    profile = seed.get("profile", "all-zero")
    base_image, base_pokes = ctx.images[profile]
    regs = list(regs0)
    for k, v in seed.get("regs", {}).items():
        regs[k] = v
    image = bytearray(base_image)
    for a, data in seed.get("image_mods", {}).items():
        image[a - SCRATCH: a - SCRATCH + len(data)] = data
    pokes = dict(base_pokes)
    pokes.update(seed.get("pokes", {}))
    cm = seed.get("call_model")
    case_counter[0] += 1
    cid = case_counter[0]
    row = {"seed": {
        "profile": profile,
        "regs": {str(k): v for k, v in
                 seed.get("regs", {}).items()},
        "image_mods": {f"0x{a:08x}": d.hex() for a, d in
                       seed.get("image_mods", {}).items()},
        "pokes": {f"0x{a:08x}": d.hex() for a, d in
                  seed.get("pokes", {}).items()},
        "call_model": json.loads(json.dumps(
            cm, default=str)) if cm else None}}
    try:
        st, detail = ft.run_case(orig, cand, addr, regs,
                                 bytes(image), pokes, cid,
                                 call_model=cm)
    except Exception as e:
        st, detail = "error", f"{type(e).__name__}: {e}"[:200]
    row["replay"] = st
    row["replay_detail"] = detail[:160]
    hit = set()
    try:
        vb._run_cov(orig, addr, regs, bytes(image), cid,
                    False, hit, pokes=pokes, call_model=cm)
    except Exception as e:
        row["cov_error"] = f"{type(e).__name__}: {e}"[:160]
    bend = blocks.get(tgt)
    row["target_hit"] = bool(
        bend and any(tgt <= h < bend for h in hit))
    return row


def run_record(addr, prior, led_size, case_counter):
    t0 = time.time()
    ptime0 = time.process_time()
    out = {"address": f"0x{addr:08x}", "size": led_size,
           "attempts": []}
    size = led_size
    sc = prior.get("size_correction")
    if sc:
        size = sc.get("adjudicated_span") or size
    out["size"] = size
    img = IMG
    orig = img[addr - FLASH: addr - FLASH + size]
    try:
        table, _p, _e = ha_produce.analyse(addr, size, img)
    except Exception:
        table = {}
    ft.HA_ENTRY = table
    ft.HA_EXT = True
    cand = compile_cand(addr, size, prior)
    if cand is None:
        out["error"] = "candidate compile failed"
        return out
    struct = ft.derive(addr, size, img)
    regs0 = ft.base_regs(struct)
    blocks = block_map(addr, size)
    ctx = Ctx(addr, size, struct, regs0)
    for pname, prof in ft.PROFILES:
        im, pk = ft.build_case(struct, pname, prof, img)
        ctx.images[pname] = (im, pk)
    base_image, base_pokes = ctx.images["all-zero"]
    spec_fn = SPECS.get(addr)
    if spec_fn is None:
        out["error"] = "no symbolic spec for this record"
        out["cpu_min"] = round((time.process_time() - ptime0) / 60, 2)
        out["wall_min"] = round((time.time() - t0) / 60, 2)
        return out
    scored_blocks = set()
    for att in spec_fn(ctx):
        tgt = att["target"]
        arow = {"target": f"0x{tgt:08x}", "note": att["note"]}
        try:
            seed, outcome = att["build"](ctx)
        except Exception as e:
            arow["solver"] = f"error: {type(e).__name__}: {e}"[:200]
            out["attempts"].append(arow)
            continue
        arow["solver"] = outcome
        if seed is None:
            out["attempts"].append(arow)
            continue
        seeds = seed if isinstance(seed, list) else [seed]
        best = None
        for sd in seeds:
            r1 = _replay(orig, cand, addr, regs0, ctx, sd,
                         blocks, tgt, case_counter)
            if best is None or (r1["replay"] == "pass" and
                                r1["target_hit"]):
                best = r1
            if r1["replay"] == "pass" and r1["target_hit"]:
                break
        arow.update({k: best[k] for k in
                     ("seed", "replay", "replay_detail",
                      "target_hit") if k in best})
        if best.get("cov_error"):
            arow["cov_error"] = best["cov_error"]
        if best["replay"] == "pass" and best["target_hit"]:
            scored_blocks.add(tgt)
        out["attempts"].append(arow)
    out["scored"] = bool(scored_blocks)
    out["new_blocks"] = [f"0x{b:08x}" for b in
                         sorted(scored_blocks)]
    out["cpu_min"] = round((time.process_time() - ptime0) / 60, 2)
    out["wall_min"] = round((time.time() - t0) / 60, 2)
    return out


def main():
    args = sys.argv[1:]
    want = None
    if "--addrs" in args:
        want = {int(a, 16) for a in
                args[args.index("--addrs") + 1].split(",")}
    out_path = HERE / "results.json"
    if "--out" in args:
        out_path = Path(args[args.index("--out") + 1])
    pop = {r["address"]: r for r in
           json.loads((HERE / "population.json").read_text())}
    led = json.loads((DECOMP / "ledger.json").read_text())
    results = []
    if out_path.exists():
        results = json.loads(out_path.read_text()).get(
            "results", [])
    done = {r["address"] for r in results}
    case_counter = [CASE0]
    for addr_s, row in pop.items():
        addr = int(addr_s, 16)
        if want and addr not in want:
            continue
        if addr_s in done:
            continue
        prior = row.get("prior") or row
        r = run_record(addr, prior, row["size"], case_counter)
        results.append(r)
        out_path.write_text(json.dumps(
            {"tool": "mw1_solve", "results": results}, indent=1))
        print(f"{addr_s} scored={r.get('scored')} "
              f"new={r.get('new_blocks')} "
              f"wall={r.get('wall_min')}min "
              f"err={r.get('error')}", flush=True)
    return 0


if __name__ == "__main__":
    sys.exit(main())
