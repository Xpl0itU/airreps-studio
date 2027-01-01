#!/usr/bin/env python3
"""ft_formed — Task FT: formed-input adjudication for the
no-comparable-cases population (bands 1-3 stays whose
originals never return on the seeded flat-fill corpora).

Mechanism (per RESULTS-FS §5): derive each function's
input structure from its OWN instruction stream —
  * loads/stores through its pointer arguments (r0-r3)
    define buffer layouts (offsets, widths, nested
    dereferences); a loaded field used as a base is a
    pointer field, a loaded field used in a compare is
    a scalar (count/length) field;
  * loads through literal-pool constants define GLOBAL
    input fields (the firmware's state structs): scalar
    globals are seeded by absolute pokes, pointer
    globals are poked at formed scratch buffers;
  * scalar arguments that are only compared get swept
    over small values and the words of the function's
    own flash tables (pool targets).
Buffers are seeded self-consistently: pointer fields
point at formed sub-buffers (depth-2 closure), scalar
fields take small profile values. Provenance (the
derived structure) is recorded per record in the raw
output and in every promoted source's proof header.

Gate discipline (unchanged): a seeded case where the
ORIGINAL faults or never returns is malformed and is
discarded, never counted. A candidate that does not
return where the original completed is retried at a
raised cap (the standing chain's INCONCLUSIVE shape);
only a candidate that still does not return, or
returns with differing state, fails. A promotion needs
formed cases that complete on the original, compare
identical on the candidate (r0, r4-r11, SP, non-stack
memory — the ae2_probe semantic_check compare set),
and full basic-block coverage of the original over the
formed case set (plus steering).

Steering: scalar-field value sweeps, pointer-field
NULL toggles, global-scalar pokes sweeps, scalar-arg
sweeps — one change at a time; every added case must
also compare identical.

Usage: ft_formed.py [--addrs a,b,c] [--out adjudication-ft-raw.json]
Run with the decomp-tools venv python. TMPDIR must be
the workspace (FS /tmp incident).
"""
import argparse
import importlib.util
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))

import cprobe  # noqa: E402
import gen_band  # noqa: E402


def _load(name, fn):
    spec = importlib.util.spec_from_file_location(name, HERE / fn)
    m = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(m)
    return m


ae2 = _load("ae2_probe", "ae2_probe.py")
vb = _load("verify_band", "verify_band.py")

from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS  # noqa: E402
from capstone.arm import ARM_OP_REG, ARM_OP_IMM, ARM_OP_MEM  # noqa: E402
from capstone.arm import ARM_INS_B, ARM_INS_BL, ARM_INS_BLX  # noqa: E402

MD = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
MD.detail = True

IMAGE = cprobe.IMAGE
FLASH = cprobe.FLASH_OF_RAW0
SCRATCH = ae2.VMA_SCRATCH
ARG_BASE = [SCRATCH + 0x100 + k * 0x1000 for k in range(4)]
SUB_BASE = SCRATCH + 0x8000
SUB_SIZE = 0x400
GLOB_BUF = SCRATCH + 0x5000   # formed buffers for global pointers
SPARE = [SCRATCH + 0x3800 + k * 0x400 for k in range(4)]

LOAD_W = {"ldrb": 1, "ldrsb": 1, "ldrh": 2, "ldrsh": 2, "ldr": 4,
          "ldrd": 8}
STORE_W = {"strb": 1, "strh": 2, "str": 4, "strd": 8}
SIGNED_W = {"ldrsb": 1, "ldrsh": 2}

# ------------------------------------------------------------ Task GI
# Steering-vocabulary tranche 2 extensions, all gated on
# this master flag (default off: every FT/FW/FX/FY/FZ/GC/GE
# behaviour is unchanged unless a caller opts in):
#   * derive (sites mode only): stack-slot provenance,
#     loads through callee-return pointers ('rld'), array
#     forms for const-base + arg-index addressing ('arr'
#     resolving to 'garr' RAM / 'ftab' flash field forms),
#     shift provenance ('shl'/'shr'/'sar');
#   * _derive_site: immediate-shift S sites recorded as
#     invertible 'lsl'/'lsr'/'asr' kinds;
#   * _operand_form / _solve_site / _solve_reqs_gi:
#     pointer-value locations ('pv'), callret-object
#     fields ('R'), array fields ('A' / 'T'), shifted
#     operands ('X'), representability filtering;
#   * _joint_case(gi=True): materialisation for the new
#     assignment keys (pointer overrides, callret buffers,
#     absolute pokes).
GI_EXT = False
# Task GW (M1): per-callsite call_model. When on (a driver
# opts in; default off — every earlier tranche's behaviour
# is unchanged), callee-return locations carry their call
# site: ('r', target, callsite) scalar returns steer
# through a "site:0x…" call_model entry instead of the
# per-target entry, and ('R', …) callret-object fields get
# a return buffer PER (target, callsite) instead of one
# shared buffer per target, so two callsites of one callee
# may hold different return values / object fields in one
# joint case. The runner contract for "site:" keys lives
# in ae2_probe._run_vma, verify_band._run_cov and the
# ae2run daemon (site entry wins over target, which wins
# over "indirect"; models without site entries resolve
# exactly as before). A draw that would put two different
# specs on one site key is unsolvable, like the shared-
# buffer seed conflict it replaces.
M1 = False
# Task HA: multi-function formed model (RESULTS-HA). When
# on (a driver opts in; default off — every earlier
# tranche's behaviour is unchanged), the sites sweep
# tracks three caller-produced provenance families the
# single-function model cannot derive, plus two transport
# forms:
#   * ('entry', reg): r4-r12 live-in at entry, and
#     registers restored by pop/ldm (the restored value is
#     the entry value); loads through an entry pointer
#     give ('eld', reg, off, w, sgn);
#   * ('stackin', eoff, w, sgn): a load from an sp slot
#     the sweep never saw stored — an incoming stack
#     argument at entry-sp + eoff (sp tracked linearly);
#   * ('cretd', tgt, site, delta): a callee-returned
#     pointer transported by add/sub #imm — loads through
#     it become ordinary 'rld' at delta + disp;
#   * ('derived', sites-form, +-imm): add/sub #imm on any
#     raw sites scalar form, mapped by _operand_form to
#     the existing ('X', inner, 'add', delta) transform.
# Locations: ('E', reg) entry register, ('EP', reg, off,
# w, sgn) entry-pointer field, ('S', eoff, w, sgn) stack
# argument. The sweep PROPOSES these locations; the
# per-record production table HA_ENTRY (set by the HA
# driver from ha_produce.analyse: verified callers, their
# call-site register/stack production) DISPOSES —
# _operand_form reports a location only when a producing
# path exists, and _joint_case refuses draws the table
# does not cover. HA_ENTRY empty (the default) makes the
# whole mechanism inert even with HA_EXT on.
HA_EXT = False
HA_ENTRY = {}
STACK_ENTRY_SP = 0x20008000  # ae2run VMA_STACK + 0x8000
RAM_RANGES = [(lo, lo + sz) for lo, sz in ae2.RAM_WINDOWS]


# ------------------------------------------------------------ Task HM
# Item 2: ('S',…) draw delivery. A joint case's stack-
# argument pokes are addressed from the runner's entry
# SP (STACK_ENTRY_SP + eoff), but the compiled
# candidate's render reads its incoming stack slots
# from its local _frame array, whose FRAME_PAD point
# sits D bytes below the entry SP (D = the compiled
# prologue's frame depth, a per-candidate constant).
# Unshifted, the pokes land D bytes above the slots
# the candidate reads, so every S draw reads as the
# window's zero fill (convicted by Task HL exp 2d/2e
# on 0x0824f230 / 0x08223954). S_FRAME_SHIFT is the
# declared-per-record registry of D (measured by
# tools/hm_calibrate.py; the verify_dz SP_SHIFT
# pattern): run_case runs the CANDIDATE of an
# S-carrying case with its entry SP raised by D (the
# pair job's cand_sp_shift; the Python reference's
# sp_shift), aligning _frame + FRAME_PAD with the
# entry SP the pokes are addressed from; the exit SP
# is normalised back before comparing. A case counts
# as S-carrying when any poke lands within ±2048 of
# STACK_ENTRY_SP (that range is harness-stack-only —
# firmware globals live in the RAM windows, never
# there). Records with no registered D and cases
# without stack-window pokes run unshifted: behaviour
# unchanged.
S_FRAME_SHIFT = {}

# Task HM item 3: the (addr, size) of the record
# currently being adjudicated, declared by both
# adjudicate entry points (ft_formed.adjudicate and
# gi_formed.adjudicate_sized); _joint_case reads it
# to find the span's callees for the undrawn-getter
# completion. None outside an adjudication.
CURRENT_FN = None

# ------------------------------------------------------------ Task HT
# DIRECTED_REGS: per-record directed entry-register
# cases for adjudication — full (r0, r1, r2, r3) tuples
# appended to the ladder for the named record only
# (default: absent — no cases added anywhere). For
# records whose remaining blocks the ladder, the arg
# sweeps and the joint solver cannot drive: the
# FP-cluster routines' special-operand arms sit behind
# gates on compound operand structure (an operand
# exactly a power of two; a product exponent in a
# narrow underflow window) that the solver does not
# invert and the sweeps do not form. The cases run
# through the same run_case path and count like any
# other comparable case. Values are raw operand bit
# patterns (the routines are soft-float: (r1:r0) and
# (r3:r2) are the two doubles).
DIRECTED_REGS = {
    0x081CA518: [
        # an operand exactly a power of two (mantissa
        # zero after the implicit-bit strip) -> the
        # 0x081ca5cc degenerate-product block and its
        # not-gt continuation at 0x081ca5ec
        ("ht-pow2-b", (0x00000000, 0x3FF80000,
                       0x00000000, 0x40000000)),   # 1.5 x 2.0
        ("ht-pow2-a", (0x00000000, 0x40000000,
                       0x00000000, 0x3FF80000)),   # 2.0 x 1.5
        ("ht-pow2-neg", (0x00000000, 0xC0000000,
                         0x00000000, 0x3FF80000)),  # -2.0 x 1.5
        # gradual-underflow shift arms: product
        # exponent fields -17 / -27 / -37 land in the
        # three shift windows (<=20 / 21..31 / >=32)
        ("ht-uf-17", (0x00000001, 0x1F700000,
                      0x00000001, 0x1F700000)),    # 2^-520(1+e) ^2
        ("ht-uf-27", (0x00000001, 0x1F200000,
                      0x00000001, 0x1F200000)),    # 2^-525(1+e) ^2
        ("ht-uf-37", (0x00000001, 0x1ED00000,
                      0x00000001, 0x1ED00000)),    # 2^-530(1+e) ^2
        ("ht-uf-deep", (0x00000001, 0x01700000,
                        0x00000000, 0x3FF80000)),  # 2^-1000 x 1.5
        ("ht-uf-flush", (0x00000001, 0x1CF00000,
                         0x00000001, 0x1CF00000)),  # 2^-560 ^2 -> 0
        # overflow -> the Inf exit at 0x081ca750
        ("ht-ovf", (0xFFFFFFFF, 0x7FEFFFFF,
                    0xFFFFFFFF, 0x7FEFFFFF)),      # DBL_MAX ^2
        ("ht-ovf2", (0xFFFFFFFF, 0x7FEFFFFF,
                     0x00000000, 0x40000000)),     # DBL_MAX x 2.0
        # both operands denormal: the helper normalises
        # both, the product flushes to zero
        ("ht-denorm-pair", (0x00000001, 0x00000000,
                            0x00000001, 0x00000000)),
    ],
    # Task HX: 0x081ca76c (soft-float double divide;
    # helper 0x081ca8da folded per Task HT, extent span
    # per Task HW). The three arms HW left uncovered,
    # derived from the code (see RESULTS-HX):
    #  * 0x081ca8b0: gate at 0x081ca79c is
    #    r2 | (r3 << 12) == 0 -- the divisor's 52-bit
    #    mantissa is zero, i.e. the divisor is +/-0 or
    #    an exact power of two. The joint solver does
    #    not invert that logic/shift result.
    #  * 0x081ca8c8: fall-through of the 0x081ca8b0
    #    block when its predicated GT arm fails:
    #    exp_a - exp_b + 0x3FF <= 0 (signed) with a
    #    nonzero power-of-two divisor (a zero divisor
    #    makes the sum >= 0x400, GT always taken).
    #  * 0x081ca880: gate at 0x081ca84c is the loop
    #    remainder (r5:r6) == 0 after a quotient group;
    #    identical operands leave remainder 0 after
    #    the initial aligned subtraction and every
    #    trial subtraction then borrows.
    0x081CA76C: [
        # 0x081ca8b0: zero-mantissa divisor (the GT arm
        # returns inside the block)
        ("hx-pow2-b", (0x00000000, 0x3FF80000,
                       0x00000000, 0x40000000)),   # 1.5 / 2.0
        ("hx-div0", (0x00000000, 0x3FF80000,
                     0x00000000, 0x00000000)),     # 1.5 / +0.0
        ("hx-pow2-neg", (0x00000000, 0x3FF80000,
                         0x00000000, 0xBFE00000)),  # 1.5 / -0.5
        ("hx-pow2-a", (0x00000000, 0xC0080000,
                       0x00000000, 0x40100000)),   # -3.0 / 4.0
        # 0x081ca8c8: zero-mantissa divisor, exponent
        # gap >= 0x3FF so the GT arm falls through
        ("hx-uf-min", (0x00000000, 0x00100000,
                       0x00000000, 0x7FE00000)),   # 2^-1022 / 2^1023
        ("hx-uf-edge", (0x00000000, 0x3FF00000,
                        0x00000000, 0x7FE00000)),  # 1.0 / 2^1023 (sum == 0)
        ("hx-uf-deep", (0x00000000, 0x01700000,
                        0x00000000, 0x7E700000)),  # 2^-1000 / 2^1000
        # 0x081ca880: identical operands -> remainder
        # exactly zero at the first group check
        ("hx-exact-1", (0x00000000, 0x3FF80000,
                        0x00000000, 0x3FF80000)),  # 1.5 / 1.5
        ("hx-exact-2", (0x00000000, 0x400C0000,
                        0x00000000, 0x400C0000)),  # 3.5 / 3.5
        ("hx-exact-3", (0x9999999A, 0x3FF19999,
                        0x9999999A, 0x3FF19999)),  # 1.1 bits / same
        ("hx-exact-neg", (0x00000000, 0xBFF80000,
                          0x00000000, 0xBFF80000)),  # -1.5 / -1.5
    ],
}


def _cand_sp_shift(addr, pokes):
    d = S_FRAME_SHIFT.get(addr)
    if not d or not pokes:
        return 0
    lo = STACK_ENTRY_SP - 2048
    hi = STACK_ENTRY_SP + 2048
    if any(lo <= a < hi for a in pokes):
        return d
    return 0


def _in_ram(v):
    return any(lo <= v < hi for lo, hi in RAM_RANGES)


# ------------------------------------------------------------ Task FZ
# Compare-site recording for derive(sites=...): one record
# per flag-setting instruction, holding the provenance of
# the compared operands. Kinds: "cmp" (flags from lhs-rhs),
# "cmn" (lhs+rhs), "tst" (lhs&rhs), "mov"/"movn" (flags
# from the value / its inversion), "cbz"/"cbnz" (value vs
# 0), "tbb" (the dispatch index register's provenance).
# S-suffixed ALU ops map onto the same kinds by their flag
# semantics; logic/shift result ops whose flags cannot be
# inverted from one operand are recorded as "alu2" and the
# joint solver refuses them by name.
_SUB_S = {"subs", "sbcs"}
_ADD_S = {"adds", "adcs"}
_TST_S = {"ands", "bics"}


def _derive_site(ins, mn, base_mn, ops, pv, pv_reg, sites):
    def alu_operands():
        # (lhs, rhs) for an S-suffixed ALU op: 3-operand form
        # (rd, rn, op2) reads rn/op2; 2-operand form reads
        # rd/op2 (rd is also the source).
        if len(ops) >= 3:
            return pv(ops[1]), pv(ops[2])
        if len(ops) == 2:
            return pv(ops[0]), pv(ops[1])
        return None, None

    if base_mn in ("cmp", "cmn", "tst") and len(ops) >= 2:
        sites.append({"at": ins.address, "kind": base_mn,
                      "lhs": pv(ops[0]), "rhs": pv(ops[1])})
    elif mn in ("cbz", "cbnz") and ops:
        sites.append({"at": ins.address, "kind": mn,
                      "lhs": pv(ops[0]), "rhs": ("imm", 0)})
    elif mn in ("tbb", "tbh") and ops and \
            ops[0].type == ARM_OP_MEM and ops[0].mem.index:
        sites.append({"at": ins.address, "kind": "tbb",
                      "lhs": pv_reg(ins.reg_name(ops[0].mem.index)),
                      "rhs": None})
    elif base_mn in _SUB_S:
        lhs, rhs = alu_operands()
        sites.append({"at": ins.address, "kind": "cmp",
                      "lhs": lhs, "rhs": rhs})
    elif base_mn in _ADD_S:
        lhs, rhs = alu_operands()
        sites.append({"at": ins.address, "kind": "cmn",
                      "lhs": lhs, "rhs": rhs})
    elif base_mn == "rsbs":
        lhs, rhs = alu_operands()
        sites.append({"at": ins.address, "kind": "cmp",
                      "lhs": rhs, "rhs": lhs})
    elif base_mn in _TST_S:
        lhs, rhs = alu_operands()
        sites.append({"at": ins.address, "kind": "tst",
                      "lhs": lhs, "rhs": rhs})
    elif base_mn == "negs" and len(ops) >= 2:
        sites.append({"at": ins.address, "kind": "cmp",
                      "lhs": ("imm", 0), "rhs": pv(ops[1])})
    elif base_mn == "movs" and len(ops) >= 2:
        sites.append({"at": ins.address, "kind": "mov",
                      "lhs": pv(ops[1]), "rhs": None})
    elif base_mn == "mvns" and len(ops) >= 2:
        sites.append({"at": ins.address, "kind": "movn",
                      "lhs": pv(ops[1]), "rhs": None})
    elif base_mn in ("lsls", "lsrs", "asrs") and GI_EXT and \
            len(ops) >= 3 and ops[2].type == ARM_OP_IMM:
        # Task GI: an immediate-shift S op's flags are the
        # flags of the shifted value — invertible exactly
        # (see _cond_true's shift kinds). Register-shift
        # forms stay "alu2" (refused by name).
        sites.append({"at": ins.address,
                      "kind": base_mn[:3],
                      "lhs": pv(ops[1]),
                      "rhs": ("imm", ops[2].imm & 0xFFFFFFFF)})
    elif base_mn in ("orrs", "eors", "lsls", "lsrs", "asrs",
                     "rors", "muls"):
        sites.append({"at": ins.address, "kind": "alu2",
                      "lhs": None, "rhs": None})


def _gi_mem_hook(ins, base_mn, ops, mem_op, bname, is_load,
                 width, disp, prov, slots, sp_delta=0,
                 escaped=frozenset()):
    """Task GI (sites mode, GI_EXT): provenance forms the
    base sweep does not model — stack slots, loads through
    callee-return pointers, const-base arrays indexed by a
    scalar argument. Returns True when the access was
    fully handled here (the caller skips the generic mem
    branch). Every form produced is invisible to
    resolve(), so the base sweep's structure is unchanged."""
    sgn = base_mn in SIGNED_W
    dst = ins.reg_name(ops[0].reg) if ops and \
        ops[0].type == ARM_OP_REG else None
    if bname == "sp" and mem_op.mem.index == 0 and \
            base_mn not in ("ldrd", "strd"):
        if is_load and dst:
            v = slots.get(disp)
            if v is None and disp not in slots and HA_EXT:
                # Task HA: a slot the sweep never saw
                # stored holds state produced outside the
                # function when it is an incoming stack
                # argument (at/above the entry sp: the
                # caller stored it) or a callee-written
                # buffer slot (its entry-relative offset
                # escaped to a call as a pointer argument
                # before this load: the callee stored
                # through it). Anything else is frame
                # residue and stays unmodelled.
                eoff = disp + sp_delta
                if eoff >= 0 or any(
                        0 <= eoff - b < 0x100
                        for b in escaped):
                    v = ("stackin", eoff, width, sgn)
            prov[dst] = v
        elif not is_load and dst:
            slots[disp] = prov.get(dst)
        return True
    rawp = prov.get(bname)
    if rawp is None:
        return False
    if HA_EXT and rawp[0] == "entry":
        if is_load and dst:
            prov[dst] = ("eld", rawp[1], disp, width,
                         sgn) if \
                mem_op.mem.index == 0 else None
        return True
    if HA_EXT and rawp[0] == "cretd":
        if is_load and dst:
            prov[dst] = ("rld", rawp[1], rawp[2],
                         rawp[3] + disp, width, sgn) if \
                mem_op.mem.index == 0 else None
        return True
    if HA_EXT and rawp[0] in ("eld", "stackin"):
        # second-level loads through an entry pointer or
        # a stack-argument pointer: deferred (RESULTS-HA
        # census classes ENTRY-NEST / stack-arg pointer)
        if is_load and dst:
            prov[dst] = None
        return True
    if rawp[0] == "callret":
        if is_load and dst:
            prov[dst] = ("rld", rawp[1], rawp[2], disp,
                         width, sgn) if \
                mem_op.mem.index == 0 else None
        return True
    if rawp[0] == "rld":
        if is_load and dst:
            prov[dst] = ("rld+", rawp[1], rawp[2], rawp[3],
                         disp)
        return True
    if rawp[0] == "arr":
        if is_load and dst:
            form = "garr" if _in_ram(rawp[1]) else "ftab"
            prov[dst] = (form, rawp[1], rawp[2], rawp[3],
                         disp, width, sgn)
        return True
    if rawp[0] in ("garr", "ftab", "rld+"):
        if is_load and dst:
            prov[dst] = None
        return True
    if rawp[0] == "const" and mem_op.mem.index != 0:
        idxp = prov.get(ins.reg_name(mem_op.mem.index))
        mscale = None
        if mem_op.shift.type == 2:      # LSL
            mscale = 1 << mem_op.shift.value
        elif mem_op.shift.type == 0:
            mscale = 1
        form = None
        if mscale and idxp and idxp[0] == "arg" and \
                idxp[2] == 0:
            form = ("arr", rawp[1], idxp[1], mscale)
        elif mscale and idxp and idxp[0] == "shl" and \
                idxp[1] and idxp[1][0] == "arg" and \
                idxp[1][2] == 0:
            form = ("arr", rawp[1], idxp[1][1],
                    mscale << idxp[2])
        if form:
            if is_load and dst:
                f2 = "garr" if _in_ram(form[1]) else "ftab"
                prov[dst] = (f2, form[1], form[2], form[3],
                             disp, width, sgn)
        elif is_load and dst:
            prov[dst] = None
        return True
    return False


def _gi_add_hook(ins, base_mn, ops, prov):
    """Task GI (sites mode): array-form formation for
    const-base + arg-index address arithmetic. Returns
    True when prov[dst] was set here."""
    if not base_mn.startswith("add") or len(ops) < 2 or \
            ops[0].type != ARM_OP_REG:
        return False
    dst = ins.reg_name(ops[0].reg)
    if len(ops) >= 3:
        srcp = prov.get(ins.reg_name(ops[1].reg))
        other = prov.get(ins.reg_name(ops[2].reg)) \
            if ops[2].type == ARM_OP_REG else None
        shift = ops[2].shift.value if \
            ops[2].type == ARM_OP_REG and \
            ops[2].shift.type == 2 else None
        if ops[2].type == ARM_OP_IMM and srcp and \
                srcp[0] == "arr":
            prov[dst] = ("arr", srcp[1] + ops[2].imm,
                         srcp[2], srcp[3])
            return True
    elif ops[1].type == ARM_OP_REG:
        srcp = prov.get(dst)
        other = prov.get(ins.reg_name(ops[1].reg))
        shift = ops[1].shift.value if \
            ops[1].shift.type == 2 else None
    else:
        return False
    scale = (1 << shift) if shift else 1
    for base_p, idx_p in ((srcp, other), (other, srcp)):
        if base_p and base_p[0] == "const" and idx_p and \
                idx_p[0] == "arg" and idx_p[2] == 0:
            prov[dst] = ("arr", base_p[1], idx_p[1], scale)
            return True
        if base_p and base_p[0] == "const" and idx_p and \
                idx_p[0] == "shl" and idx_p[1] and \
                idx_p[1][0] == "arg" and idx_p[1][2] == 0:
            prov[dst] = ("arr", base_p[1], idx_p[1][1],
                         scale << idx_p[2])
            return True
    return False


def _kz_can_fall_through(ins):
    """Task KZ: conservative fall-through test used only
    by derive's branch-join reconciliation. Returns False
    only for instructions that unconditionally transfer
    control away (unconditional b, bx, pop/ldm restoring
    pc, mov to pc); everything else — calls, conditional
    branches, ordinary instructions — may fall through.
    A False answer licenses the branch-only reconcile in
    derive; a wrong True only degrades that reconcile to
    the merge rule, never to a wrong restore."""
    mn = ins.mnemonic
    stem = mn[:-2] if mn.endswith((".w", ".n")) else mn
    if stem in ("b", "bx"):
        return False
    ops = ins.operands
    if stem.startswith(("pop", "ldm")):
        return not any(o.type == ARM_OP_REG and
                       ins.reg_name(o.reg) == "pc"
                       for o in ops)
    if stem in ("mov", "movs") and ops and \
            ops[0].type == ARM_OP_REG and \
            ins.reg_name(ops[0].reg) == "pc":
        return False
    return True


def derive(addr, size, img, sites=None):
    """Static provenance sweep. Provenance forms:
    ('arg', k, off) ('fld', argk, foff) ('gld', gaddr)
    ('const', v) ('derived', base, delta).
    Task FZ: when `sites` is a list, the sweep additionally
    appends one record per flag-setting instruction (cmp /
    cmn / tst / cbz / cbnz / S-suffixed ALU op / tbb / tbh)
    holding the provenance of its operands AT that point,
    and tracks two extra provenance forms used only by
    those records: ('callret', target|None, call site) for
    r0 after a call, and ('nld', argk, foff, noff) for a
    value loaded through a pointer field (nested load).
    The returned structure is identical either way; the
    extra forms resolve to None everywhere the base sweep
    consults provenance, so case formation is unchanged."""
    code = img[addr - FLASH: addr - FLASH + size]
    prov = {f"r{i}": ("arg", i, 0) for i in range(4)}
    prov.update({f"r{i}": None for i in range(4, 13)})
    prov["lr"] = None
    if sites is not None and HA_EXT:
        # Task HA: callee-saved registers are live-in
        # caller-produced state until written.
        for i in range(4, 13):
            prov[f"r{i}"] = ("entry", f"r{i}")
    sp_delta = 0  # Task HA: linear sp offset from entry
    stack_escaped = set()  # Task HA: entry-relative
    # offsets of stack buffers whose address escaped to a
    # call as an argument (callee-written state)
    accesses = []      # arg accesses {arg,off,width,kind,dyn}
    fields = {}        # (arg,off) -> {width,pointer,scalar}
    nested = {}        # (arg,off) -> [{off,width,kind,dyn}]
    globals_ = {}      # gaddr -> {width,pointer,scalar,kind}
    gnested = {}       # gaddr -> [{off,width,kind,dyn}]
    pool_consts = []
    flags = {"fnptr": False, "depth3": False, "calls": False}
    slots = {}         # Task GI (sites mode): sp slot -> prov

    def field(arg, off, width):
        return fields.setdefault((arg, off),
                                 {"width": width, "pointer": False,
                                  "scalar": False})

    def gfield(gaddr, width):
        return globals_.setdefault(gaddr,
                                   {"width": width, "pointer": False,
                                    "scalar": False})

    def resolve(p):
        if p is None:
            return None
        if p[0] in ("arg", "fld", "gld"):
            return p
        if p[0] == "derived":
            base = resolve(p[1])
            if base is None:
                return None
            if base[0] == "arg":
                return ("arg", base[1], base[2] + p[2])
            if base[0] == "fld":
                return ("fld+", base[1], base[2], p[2])
            if base[0] == "gld":
                return ("gld+", base[1], p[2])
        return None

    def mark_scalar(p):
        p = resolve(p)
        if p and p[0] == "fld":
            field(p[1], p[2], 4)["scalar"] = True
        elif p and p[0] == "gld":
            gfield(p[1], 4)["scalar"] = True

    def _pv(op):
        """Sites-mode operand snapshot: ('imm', v) for an
        immediate; the raw ('const', v) / ('callret', ...)
        / ('nld', ...) tuple or the resolved provenance
        tuple for a register; else None. (resolve() drops
        the sites-only forms by design — the base sweep
        must not see them — so the snapshot returns them
        raw.)"""
        if op.type == ARM_OP_IMM:
            return ("imm", op.imm & 0xFFFFFFFF)
        if op.type == ARM_OP_REG:
            raw = prov.get(ins.reg_name(op.reg))
            if raw and raw[0] in ("const", "callret", "nld"):
                return raw
            if GI_EXT and raw and raw[0] in (
                    "rld", "garr", "ftab", "shl", "shr", "sar",
                    "arr", "pand", "pbic", "porr", "peor"):
                return raw
            if HA_EXT and raw and raw[0] in (
                    "entry", "eld", "stackin", "cretd"):
                return raw
            if HA_EXT and raw and raw[0] == "derived" and \
                    resolve(raw) is None:
                # derived over an unresolvable sites form:
                # resolve() would drop it; HA keeps it raw
                # for the ('X', ..., 'add', ...) mapping.
                # Derived over a resolvable base keeps the
                # established fld+/gld+ conversion below.
                return raw
            return resolve(raw)
        return None

    def _pv_reg(name):
        raw = prov.get(name)
        if raw and raw[0] in ("const", "callret", "nld"):
            return raw
        if GI_EXT and raw and raw[0] in (
                "rld", "garr", "ftab", "shl", "shr", "sar",
                "arr", "pand", "pbic", "porr", "peor"):
            return raw
        if HA_EXT and raw and raw[0] in (
                "entry", "eld", "stackin", "cretd"):
            return raw
        if HA_EXT and raw and raw[0] == "derived" and \
                resolve(raw) is None:
            return raw
        return resolve(raw)

    # Task KZ: branch-join provenance reconciliation. The
    # sweep below is linear (address order), so a register
    # redefined on a sibling arm between a literal load
    # and its use poisons the use's keying (proven
    # instance, RESULTS-KS phase 3: record 0x08346a0c —
    # `movs r3, #1` at 0x08346a28 on the fall-through arm
    # overwrote r3's pool-loaded pointer provenance, so
    # the load at 0x08346a46, reachable only via the beq
    # at 0x08346a20, keyed ('gld', 1) and the joint
    # solver poked phantom address 0x1 instead of the
    # real gate byte 0x0402445c). Fix shape per KS:
    # snapshot prov at every direct branch; when the
    # sweep reaches a branch target, reconcile BEFORE
    # the instruction is processed:
    #   * target not reachable by fall-through (previous
    #     instruction cannot fall through): its prov IS
    #     the merge of the branch snapshots — a register
    #     whose snapshots disagree is unknown (None),
    #     never one sibling path's value;
    #   * target also reachable by fall-through: prov is
    #     the merge of the linear state and the branch
    #     snapshots, same disagreement rule.
    # Only forward targets reconcile (a snapshot is
    # recorded when its branch is swept); back-edge
    # targets keep the linear state, a documented limit.
    # No gate moves: this changes WHERE the solver
    # pokes, never what counts as a pass.
    _CONTESTED = object()
    _join_snap = {}     # target -> {reg: prov | _CONTESTED}
    _insns = list(MD.disasm(code, addr))
    _falls_into = {}
    _prev = None
    for _i2 in _insns:
        _falls_into[_i2.address] = _prev is not None and \
            _kz_can_fall_through(_prev)
        _prev = _i2

    def _kz_snapshot(tgt):
        cur = _join_snap.get(tgt)
        if cur is None:
            _join_snap[tgt] = dict(prov)
            return
        for r in set(cur) | set(prov):
            if r not in cur:
                cur[r] = prov[r]
            elif r not in prov:
                cur[r] = _CONTESTED
            elif cur[r] is not _CONTESTED and \
                    cur[r] != prov[r]:
                cur[r] = _CONTESTED

    def _kz_reconcile(at):
        snap = _join_snap.get(at)
        if snap is None:
            return
        branch_only = not _falls_into.get(at, True)
        for r in set(prov) | set(snap):
            sv = snap.get(r, _CONTESTED)
            if branch_only:
                prov[r] = None if sv is _CONTESTED else sv
            elif sv is _CONTESTED or prov.get(r) != sv:
                prov[r] = None
            # else: linear state and branch states agree

    for ins in _insns:
        mn = ins.mnemonic
        ops = ins.operands
        base_mn = mn.split(".")[0]
        if ins.address != addr:
            _kz_reconcile(ins.address)
        _stem = mn[:-2] if mn.endswith((".w", ".n")) else mn
        if (_stem.startswith("b") and not _stem.startswith(
                ("bl", "bx", "bic"))) or \
                mn in ("cbz", "cbnz"):
            # direct branch (bl/blx are calls, bx is
            # indirect, bic/bfc/bfi are data ops): record
            # the taken-edge provenance for its target
            _tgt = None
            if ops and ops[-1].type == ARM_OP_IMM:
                _tgt = ops[-1].imm & ~1
            if _tgt is not None and \
                    addr < _tgt < addr + size:
                _kz_snapshot(_tgt)
        if sites is not None:
            _derive_site(ins, mn, base_mn, ops, _pv, _pv_reg,
                         sites)
        if sites is not None and HA_EXT:
            # Task HA: linear sp tracking for the stackin
            # entry-offset computation. push/pop register
            # counts and sp-relative add/sub immediates
            # only; the HA driver's frame guard refuses
            # records whose sp writes leave the prologue,
            # so the linear delta is path-true wherever a
            # stackin location is produced.
            if mn == "push":
                sp_delta -= 4 * len([o for o in ops
                                     if o.type == ARM_OP_REG])
            elif mn == "pop":
                sp_delta += 4 * len([o for o in ops
                                     if o.type == ARM_OP_REG])
            elif base_mn in ("add", "adds", "addw", "sub",
                             "subs", "subw") and len(ops) >= 2 \
                    and ops[0].type == ARM_OP_REG and \
                    ins.reg_name(ops[0].reg) == "sp":
                imm = None
                if len(ops) >= 3 and \
                        ops[1].type == ARM_OP_REG and \
                        ins.reg_name(ops[1].reg) == "sp" and \
                        ops[2].type == ARM_OP_IMM:
                    imm = ops[2].imm
                elif ops[1].type == ARM_OP_IMM:
                    imm = ops[1].imm
                if imm is not None:
                    sp_delta += imm if base_mn.startswith(
                        "add") else -imm
        if mn in ("bl", "blx", "bx"):
            if mn in ("bl", "blx"):
                flags["calls"] = True
            if ops and ops[0].type == ARM_OP_REG:
                p = resolve(prov.get(ins.reg_name(ops[0].reg)))
                if p and p[0] == "fld":
                    flags["fnptr"] = True
                    field(p[1], p[2], 4)["pointer"] = True
            if sites is not None and mn in ("bl", "blx"):
                tgt = None
                if ops and ops[0].type == ARM_OP_IMM:
                    tgt = ops[0].imm & ~1
                prov["r0"] = ("callret", tgt, ins.address)
            if sites is not None and HA_EXT and \
                    mn in ("bl", "blx"):
                # Task HA: a stack-buffer pointer passed
                # to a callee marks the buffer's
                # entry-relative offset as escaped (the
                # callee may write through it).
                for r in ("r0", "r1", "r2", "r3"):
                    p = prov.get(r)
                    if p and p[0] == "spaddr":
                        stack_escaped.add(p[1])
            if mn == "bl" and sites is None:
                prov["r0"] = None
            continue
        if mn.startswith(("b", "cb")) and mn != "bic":
            if mn in ("cbz", "cbnz") and ops and \
                    ops[0].type == ARM_OP_REG:
                mark_scalar(prov.get(ins.reg_name(ops[0].reg)))
            continue
        if mn in ("cmp", "cmn", "tst"):
            for op in ops:
                if op.type == ARM_OP_REG:
                    mark_scalar(prov.get(ins.reg_name(op.reg)))
            continue
        mem_op = None
        for op in ops:
            if op.type == ARM_OP_MEM:
                mem_op = op
                break
        if mem_op is not None and mem_op.mem.base != 0:
            bname = ins.reg_name(mem_op.mem.base)
            is_load = base_mn in LOAD_W or mn.startswith(
                ("ldm", "vldr"))
            width = LOAD_W.get(base_mn, STORE_W.get(base_mn, 4))
            kind = "load" if is_load else "store"
            disp = mem_op.mem.disp
            dyn = mem_op.mem.index != 0
            if bname == "pc" and is_load and ops and \
                    ops[0].type == ARM_OP_REG:
                pool = ((ins.address + 4) & ~3) + disp
                val = int.from_bytes(
                    img[pool - FLASH: pool - FLASH + 4], "little")
                prov[ins.reg_name(ops[0].reg)] = ("const", val)
                if FLASH <= val < FLASH + len(img):
                    pool_consts.append(val)
                continue
            if sites is not None and GI_EXT:
                # Task GI sites-mode provenance forms. None
                # of these resolve() in the base sweep, so
                # case formation is unchanged.
                handled = _gi_mem_hook(ins, base_mn, ops,
                                       mem_op, bname, is_load,
                                       width, disp, prov, slots,
                                       sp_delta=sp_delta,
                                       escaped=stack_escaped)
                if handled:
                    continue
            if bname != "sp":
                rawp = prov.get(bname)
                if rawp and rawp[0] in ("fld2", "nld"):
                    flags["depth3"] = True
                bp = resolve(rawp)
                if bp and bp[0] == "arg":
                    off = bp[2] + disp
                    accesses.append({"arg": bp[1], "off": off,
                                     "width": width, "kind": kind,
                                     "dyn": bool(dyn)})
                    if kind == "load":
                        field(bp[1], off, width)
                    if is_load and ops and ops[0].type == ARM_OP_REG:
                        prov[ins.reg_name(ops[0].reg)] = \
                            ("fld", bp[1], off)
                    continue
                if bp and bp[0] in ("fld", "fld+"):
                    parent = (bp[1], bp[2])
                    extra = bp[3] if bp[0] == "fld+" else 0
                    field(parent[0], parent[1], 4)["pointer"] = True
                    nested.setdefault(parent, []).append(
                        {"off": extra + disp, "width": width,
                         "kind": kind, "dyn": bool(dyn)})
                    if is_load and ops and ops[0].type == ARM_OP_REG:
                        prov[ins.reg_name(ops[0].reg)] = \
                            ("nld", bp[1], bp[2], extra + disp) \
                            if sites is not None else \
                            ("fld2", bp[1], bp[2])
                    continue
                if bp and bp[0] in ("gld", "gld+"):
                    extra = bp[2] if bp[0] == "gld+" else 0
                    gaddr = bp[1] + extra + disp
                    # the value loaded from bp[1] is used as a
                    # base: the global field at bp[1] is a pointer
                    gfield(bp[1], 4)["pointer"] = True
                    gfield(gaddr, width)
                    if kind == "load":
                        pass
                    if is_load and ops and ops[0].type == ARM_OP_REG:
                        prov[ins.reg_name(ops[0].reg)] = ("gld", gaddr)
                    continue
                if rawp and rawp[0] == "const" and \
                        FLASH <= rawp[1] < FLASH + len(img):
                    # dereference of a flash table: the image
                    # itself is the formed input; nothing to seed
                    if is_load and ops and ops[0].type == ARM_OP_REG:
                        prov[ins.reg_name(ops[0].reg)] = None
                    continue
                if rawp and rawp[0] == "const" and _in_ram(rawp[1]):
                    gaddr = rawp[1] + disp
                    gfield(gaddr, width)
                    if is_load and ops and ops[0].type == ARM_OP_REG:
                        prov[ins.reg_name(ops[0].reg)] = ("gld", gaddr)
                    continue
                if is_load and ops and ops[0].type == ARM_OP_REG:
                    prov[ins.reg_name(ops[0].reg)] = None
                continue
        if sites is not None and GI_EXT and (
                mn == "pop" or
                (mn.startswith("ldm") and ops and
                 ops[0].type == ARM_OP_REG and
                 ins.reg_name(ops[0].reg) == "sp")):
            # Task GI: registers restored from the stack
            # carry stack provenance the sweep does not
            # track — clear, never stale. Task HA: the
            # restored value is the register's ENTRY value
            # (the production analysis in ha_produce
            # verifies the push/pop pairing per record;
            # unproduced registers are refused at
            # _operand_form / _joint_case).
            reg_ops = ops[1:] if mn.startswith("ldm") else ops
            for op in reg_ops:
                if op.type == ARM_OP_REG:
                    nm = ins.reg_name(op.reg)
                    prov[nm] = ("entry", nm) if HA_EXT \
                        else None
            continue
        if mn.startswith(("ldm", "stm")):
            for op in ops:
                if op.type == ARM_OP_REG:
                    p = resolve(prov.get(ins.reg_name(op.reg)))
                    if p and p[0] == "arg":
                        accesses.append(
                            {"arg": p[1], "off": p[2], "width": 16,
                             "kind": "load" if mn.startswith("ldm")
                             else "store", "dyn": False})
                    break
            continue
        if sites is not None and GI_EXT and base_mn in (
                "and", "bic", "orr", "eor"):
            # Task GI: immediate logic forms carry a
            # transform provenance; register forms clear
            # honestly (the base sweep leaves the
            # destination's provenance stale here).
            if ops and ops[0].type == ARM_OP_REG:
                dst = ins.reg_name(ops[0].reg)
                form = {"and": "pand", "bic": "pbic",
                        "orr": "porr", "eor": "peor"}[base_mn]
                if len(ops) >= 3 and \
                        ops[2].type == ARM_OP_IMM:
                    prov[dst] = (form,
                                 prov.get(ins.reg_name(
                                     ops[1].reg)),
                                 ops[2].imm & 0xFFFFFFFF)
                elif len(ops) == 2 and \
                        ops[1].type == ARM_OP_IMM:
                    prov[dst] = (form, prov.get(dst),
                                 ops[1].imm & 0xFFFFFFFF)
                else:
                    prov[dst] = None
            continue
        if sites is not None and GI_EXT and base_mn in (
                "lsl", "lsls", "lsr", "lsrs", "asr", "asrs",
                "ror", "rors"):
            # Task GI: shift provenance (immediate shifts
            # only; register shifts clear honestly).
            form = {"lsl": "shl", "lsls": "shl", "lsr": "shr",
                    "lsrs": "shr", "asr": "sar",
                    "asrs": "sar"}.get(base_mn)
            if ops and ops[0].type == ARM_OP_REG:
                dst = ins.reg_name(ops[0].reg)
                if form and len(ops) >= 3 and \
                        ops[2].type == ARM_OP_IMM:
                    prov[dst] = (form,
                                 prov.get(ins.reg_name(
                                     ops[1].reg)),
                                 ops[2].imm & 0xFFFFFFFF)
                elif form and len(ops) == 2 and \
                        ops[1].type == ARM_OP_IMM:
                    prov[dst] = (form, prov.get(dst),
                                 ops[1].imm & 0xFFFFFFFF)
                else:
                    prov[dst] = None
            continue
        if base_mn in ("mov", "movs", "movw", "mvn", "mvns",
                       "uxtb", "uxth", "sxtb", "sxth", "uxtah",
                       "rev", "rev16", "revsh"):
            if len(ops) >= 2 and ops[0].type == ARM_OP_REG:
                dst = ins.reg_name(ops[0].reg)
                if ops[1].type == ARM_OP_REG and \
                        ins.reg_name(ops[1].reg) == "sp" and \
                        sites is not None and HA_EXT:
                    prov[dst] = ("spaddr", sp_delta)
                elif ops[1].type == ARM_OP_REG:
                    prov[dst] = prov.get(ins.reg_name(ops[1].reg))
                elif ops[1].type == ARM_OP_IMM:
                    prov[dst] = ("const", ops[1].imm & 0xFFFFFFFF)
                else:
                    prov[dst] = None
            continue
        if base_mn == "movt":
            if ops and ops[0].type == ARM_OP_REG:
                dst = ins.reg_name(ops[0].reg)
                cur = prov.get(dst)
                if cur and cur[0] == "const" and \
                        len(ops) >= 2 and ops[1].type == ARM_OP_IMM:
                    prov[dst] = ("const",
                                 (cur[1] & 0xFFFF) |
                                 ((ops[1].imm & 0xFFFF) << 16))
            continue
        if base_mn in ("add", "adds", "sub", "subs", "addw", "subw"):
            if sites is not None and GI_EXT and \
                    _gi_add_hook(ins, base_mn, ops, prov):
                continue
            regs = [op for op in ops if op.type == ARM_OP_REG]
            imms = [op for op in ops if op.type == ARM_OP_IMM]
            if regs and ops[0].type == ARM_OP_REG:
                dst = ins.reg_name(ops[0].reg)
                srcp = None
                if len(regs) >= 2:
                    srcp = prov.get(ins.reg_name(regs[1].reg))
                elif len(regs) == 1:
                    srcp = prov.get(dst)
                other = None
                if len(regs) >= 3:
                    other = prov.get(ins.reg_name(regs[2].reg))
                sign = -1 if base_mn.startswith("sub") else 1
                if sites is not None and HA_EXT and imms:
                    # Task HA: stack-address formation. A
                    # register holding sp + imm carries the
                    # buffer's entry-relative offset.
                    srcname = None
                    if len(regs) >= 2:
                        srcname = ins.reg_name(regs[1].reg)
                    if srcname == "sp":
                        prov[dst] = ("spaddr", sp_delta +
                                     sign * imms[0].imm)
                        continue
                    if srcp is not None and \
                            srcp[0] == "spaddr":
                        prov[dst] = ("spaddr", srcp[1] +
                                     sign * imms[0].imm)
                        continue
                if srcp is not None and imms and \
                        not (len(regs) >= 2 and
                             ops[1].type == ARM_OP_REG and
                             len(ops) > 2 and ops[2].type == ARM_OP_IMM
                             and mn.endswith(("lsl", "lsr", "asr"))):
                    rp = resolve(srcp)
                    if rp and rp[0] == "arg":
                        prov[dst] = ("arg", rp[1],
                                     rp[2] + sign * imms[0].imm)
                    elif rp is not None:
                        prov[dst] = ("derived", srcp,
                                     sign * imms[0].imm)
                    elif srcp[0] == "const":
                        prov[dst] = ("const",
                                     (srcp[1] + sign * imms[0].imm)
                                     & 0xFFFFFFFF)
                    elif sites is not None and HA_EXT and \
                            srcp[0] in ("rld", "rld+", "nld",
                                        "callret", "cretd",
                                        "entry", "eld",
                                        "stackin", "derived",
                                        "shl", "shr", "sar",
                                        "pand", "pbic", "porr",
                                        "peor", "garr", "ftab"):
                        # Task HA transport: affine add/sub
                        # on a raw sites scalar form. A
                        # callee-returned POINTER keeps its
                        # object identity as cretd (loads
                        # through it become rld); everything
                        # else becomes a derived scalar.
                        if srcp[0] == "callret":
                            prov[dst] = ("cretd", srcp[1],
                                         srcp[2],
                                         sign * imms[0].imm)
                        elif srcp[0] == "cretd":
                            prov[dst] = ("cretd", srcp[1],
                                         srcp[2], srcp[3] +
                                         sign * imms[0].imm)
                        else:
                            prov[dst] = ("derived", srcp,
                                         sign * imms[0].imm)
                    else:
                        prov[dst] = None
                elif srcp is not None and other is not None:
                    a, b = resolve(srcp), resolve(other)
                    if a and a[0] == "const" and b and b[0] == "arg":
                        prov[dst] = ("arg", b[1],
                                     b[2] + sign * a[1])
                    elif b and b[0] == "const" and a and \
                            a[0] == "arg":
                        prov[dst] = ("arg", a[1],
                                     a[2] + sign * b[1])
                    elif a and a[0] == "arg":
                        prov[dst] = ("derived", srcp, 0)
                    elif a is not None:
                        prov[dst] = a
                    else:
                        prov[dst] = None
                elif srcp is not None:
                    prov[dst] = srcp if resolve(srcp) else None
                else:
                    prov[dst] = None
            continue
    args = {}
    for acc in accesses:
        a = args.setdefault(acc["arg"], {"extent": 0, "dyn": False})
        a["extent"] = max(a["extent"], acc["off"] + acc["width"])
        a["dyn"] = a["dyn"] or acc["dyn"]
    # nested accesses through a global pointer field
    for (a, off), fv in list(fields.items()):
        pass
    return {"args": args,
            "fields": {f"{k[0]}:{k[1]}": v
                       for k, v in fields.items()},
            "nested": {f"{k[0]}:{k[1]}": v
                       for k, v in nested.items()},
            # Task GU: a gld+/const base the sweep could not
            # model can leave gaddr negative (base 0 + negative
            # disp); the key must stay a well-formed 32-bit
            # address or int(gkey, 16) raises downstream (the
            # GJ/GT '0x-000000N' tooling class). The wrapped
            # address is neither RAM nor flash, so case
            # formation skips it like any unseedable global.
            "globals": {f"0x{k & 0xFFFFFFFF:08x}": v
                        for k, v in globals_.items()},
            "pool_consts": sorted(set(pool_consts)),
            "flags": flags,
            "n_accesses": len(accesses)}


def _fields(struct):
    out = {}
    for key, v in struct["fields"].items():
        a, o = key.split(":")
        out[(int(a), int(o))] = v
    return out


def _nested(struct):
    out = {}
    for key, v in struct["nested"].items():
        a, o = key.split(":")
        out[(int(a), int(o))] = v
    return out


PROFILES = [
    ("all-zero", lambda d: 0),
    ("all-one", lambda d: 1 if d else 0),
    ("count2", lambda d: 2 if d else 0),
    ("count4", lambda d: 4 if d else 0),
    ("count8", lambda d: 8 if d else 0),
    ("field-index", None),   # per-field: offset//4+1 when scalar
]


def build_case(struct, profile_name, prof, img_bytes,
               null_fields=frozenset(), scalar_overrides=None,
               str_variant=False, nested_overrides=None,
               pointer_overrides=None):
    """Returns (scratch_image, pokes). prof: fn(is_scalar)->value
    or None for field-index. nested_overrides (Task FZ,
    default None): {(arg, parent_off, nested_off): value}
    seeded into pointer fields' sub-buffers at their nested
    load offsets instead of zero. pointer_overrides (Task
    GI, default None): {(arg, off): raw value} / {('g',
    gaddr): raw value} stored at a pointer's home INSTEAD
    of the formed sub-buffer address — the sub-buffer is
    still allocated and formed identically, so the layout
    (and every other field's address) is unchanged."""
    image = bytearray(0x10000)
    pokes = {}
    fields = _fields(struct)
    nested = _nested(struct)

    def val(a, off, fv):
        if scalar_overrides and (a, off) in scalar_overrides:
            return scalar_overrides[(a, off)]
        if prof is None:
            return (off // 4 + 1) if fv["scalar"] else 0
        return prof(1 if fv["scalar"] else 0)

    def put_img(base, off, width, value):
        value &= (1 << (8 * width)) - 1
        image[base - SCRATCH + off: base - SCRATCH + off + width] = \
            value.to_bytes(width, "little")

    sub_idx = [0]

    def form_arg_buffer(base, arg):
        for (a, off), fv in sorted(fields.items()):
            if a != arg or fv["pointer"]:
                continue
            put_img(base, off, fv["width"], val(a, off, fv))
        for (a, off), fv in sorted(fields.items()):
            if a != arg or not fv["pointer"]:
                continue
            if (arg, off) in null_fields:
                put_img(base, off, 4, 0)
                continue
            sub = SUB_BASE + sub_idx[0] * SUB_SIZE
            sub_idx[0] += 1
            put_img(base, off, 4, sub)
            if pointer_overrides and \
                    (arg, off) in pointer_overrides:
                put_img(base, off, 4,
                        pointer_overrides[(arg, off)])
            for nacc in nested.get((arg, off), []):
                if nacc["kind"] == "load":
                    nv = 0
                    if nested_overrides:
                        nv = nested_overrides.get(
                            (arg, off, nacc["off"]), 0)
                    put_img(sub, nacc["off"], nacc["width"], nv)
        if str_variant:
            bo = base - SCRATCH
            for i in range(32):
                image[bo + 0x40 + i] = 0x41 + (i % 26)
            image[bo + 0x40 + 32] = 0

    for k in range(4):
        if str(k) in struct["args"] or \
                any(a == k for (a, _) in fields):
            form_arg_buffer(ARG_BASE[k], k)
    # globals: scalar globals poked at profile values; pointer
    # globals poked at formed spare buffers
    gbuf_idx = [0]
    for gkey, gv in sorted(struct["globals"].items()):
        gaddr = int(gkey, 16)
        if not _in_ram(gaddr):
            continue
        if gv["pointer"]:
            buf = GLOB_BUF + gbuf_idx[0] * 0x400
            gbuf_idx[0] += 1
            if pointer_overrides and \
                    ("g", gaddr) in pointer_overrides:
                buf = pointer_overrides[("g", gaddr)]
            pokes[gaddr] = buf.to_bytes(4, "little")
        else:
            v = prof(1 if gv["scalar"] else 0) if prof is not None \
                else (1 if gv["scalar"] else 0)
            if scalar_overrides and ("g", gaddr) in scalar_overrides:
                v = scalar_overrides[("g", gaddr)]
            w = gv["width"]
            pokes[gaddr] = (v & ((1 << (8 * w)) - 1)).to_bytes(
                w, "little")
    return bytes(image), pokes


def base_regs(struct):
    regs = [0] * 13
    fields = _fields(struct)
    for k in range(4):
        if str(k) in struct["args"] or any(a == k for (a, _) in fields):
            regs[k] = ARG_BASE[k]
        else:
            regs[k] = SPARE[k]
    return regs


def scalar_arg_values(struct, img):
    """Candidate values for scalar-only arguments: small ints
    plus words read from the function's own flash tables."""
    vals = {0, 1, 2, 3, 5, 8, 16}
    for pc in struct["pool_consts"]:
        for off in range(0, 128, 4):
            a = pc + off
            if FLASH <= a and a + 4 <= FLASH + len(img):
                vals.add(int.from_bytes(img[a - FLASH: a - FLASH + 4],
                                        "little"))
        for off in range(1, 64):
            a = pc + off
            if FLASH <= a and a + 4 <= FLASH + len(img):
                vals.add(int.from_bytes(img[a - FLASH: a - FLASH + 4],
                                        "little"))
    return sorted(vals)[:96]


CMP_REGS = [0] + list(range(4, 12))


# ------------------------------------------------------------ Task FY
# Conviction fixes for the FX r0-divergence class (RESULTS-FY),
# default-off so this module's FT/FW/FX behaviour is unchanged
# unless a caller opts in:
#   FRAME_RELATIVIZE — apply the std chain's Task DY compare
#     rule (ae2_probe.frame_delta_explains) to a case whose
#     strict compare fails: the case passes iff SP matches
#     exactly and EVERY differing compared register and
#     differing non-stack memory word is a pointer into the
#     VMA stack window on both sides, translated by one
#     constant delta (the compiled candidate's frame sits
#     deeper than the original's by that delta, so a returned
#     or stored frame pointer is the same pointer at a
#     different depth). Any other difference keeps the fail.
#     The formed chain never applied the DY rule; 71 of the
#     84 FX divergence records are this shape.
#   ENTRY_APSR — declared entry-flag environment, passed to
#     ae2._run_vma as entry_apsr for BOTH sides. Unicorn's
#     reset APSR is 0x40000000 (Z=1): an original that
#     consumes flags before setting them (an IT block after
#     an abstracted call) reads that reset artefact, while
#     the candidate render's simulated flags initialise to
#     zero and compiled candidate behaviour is entry-APSR-
#     invariant. Declaring the entry APSR (0) runs the
#     original in the environment the render models.
FRAME_RELATIVIZE = False
ENTRY_APSR = None


# ------------------------------------------------------------ Task HE
# Two convicted compare-environment shapes (RESULTS-HE):
#   CALLEES — run_case declares the original's out-of-span
#     direct call targets to BOTH runners on every case
#     (the std chain's Task EB model; ae2._run_vma's
#     `callees` and the daemon pair job's "callees" field,
#     the latter hardcoded empty before HE). Undeclared, an
#     out-of-span target falling inside a longer candidate
#     blob is abstracted for the original but EXECUTED (as
#     the candidate's own bytes) for the candidate —
#     convicted on 0x081ca76c (2,574 candidate steps inside
#     the beyond-span region) and on the GX non-completion
#     records 0x08301ef8 / 0x0834a300, whose "candidate
#     non-completion" was this shape.
#   ENTRY_LR_RECORDS — records declared for the Task FI
#     entry-register model because the function consumes
#     its entry LR (mov rX, lr at entry; the saved value is
#     stored or returned later). FY declared the first 7
#     for its own runner; the formed chain never carried
#     the declaration, so no runner seeded the entry page
#     and the render's lr_ read an unmapped page / 0 —
#     0x0833f2ac, an FY record, failed in GX for exactly
#     this. HE adds 10 trace-convicted records (original
#     stores the sentinel entry LR; the candidate stored
#     0). This set is the declaration's single home:
#     run_case seeds gen_band.ENTRY_REGS for the Python
#     reference and forwards entry_regs_addr to the pair
#     job.
ENTRY_LR_RECORDS = {
    0x0824274C, 0x0833EF0C, 0x0833F2AC, 0x08346F84,
    0x08347138, 0x083472A4, 0x08362428,
    0x08298B3C, 0x0833EFE4, 0x08342DD8, 0x08342EA8,
    0x083466C8, 0x08346810, 0x0834714C, 0x08362458,
    0x0836248C, 0x083624BC}


# ------------------------------------------------------------ Task HW
# UNIT_LO_RECORDS — entry-offset (extent-anchored) original
# spans: records whose unit extent starts BELOW the entry
# (addr -> unit base). Declared per record; absent = the
# entry-anchored span, exactly as before. The runner's
# original-side span becomes [lo, addr + len(orig)): bytes
# in [lo, addr) are the resident image's own bytes (the
# blob overlay is unchanged, entry-anchored), so widening
# the floor can only let the original execute MORE of its
# own image code instead of being abstraction-completed
# at the span edge — it cannot invent bytes, and the
# compare is untouched. Guard: a branch/call from the
# widened region into a neighbouring function's entry is
# execution of real image code on the original side,
# which is precisely the semantics being restored; the
# candidate side is NOT widened (its blob is one compiled
# function placed at the entry and already executes its
# true extent — Task HT's folded candidates render the
# unit's tails as internal blocks). Modelled on the std
# chain's Task DW `lo` (ae2._run_vma), which the pair
# runner never forwarded before HW.
#   0x081ca76c: unit [0x081ca6b4, 0x081ca93c) — the
#     FP-cluster unit whose shared tails (0x081ca6b4…)
#     lie below the entry; Task HT's fold of helper
#     0x081ca8da was refused at the chain level because
#     the original's helper execution truncated at the
#     first below-entry branch (RESULTS-HT §4).
#     Task HY: the floor drops further, to 0x081ca5f6 —
#     the head of the shared pack tail inside the
#     sibling row 0x081ca518's span. Two of the unit's
#     own branches land there (0x081ca894 bhi, the
#     loop's pack arm; 0x081ca8d2 b, the underflow
#     block 0x081ca8c8's only exit); Task HX
#     trace-proved the original enters 0x081ca8c8 and
#     faults only in the out-of-span completion
#     (PC := LR with LR clobbered). The tail is
#     compiler-shared code (both entries push
#     {r4,r5,r6,lr}; its pop exits return through the
#     live entry's stacked LR) and contains no call,
#     so executing it in place is the hardware
#     semantics; the Task HY candidate renders the
#     same blocks internally (hy_gen.py). The sibling
#     row's standing is untouched (Task GY rule).
UNIT_LO_RECORDS = {
    0x081CA76C: 0x081CA5F6}

_callees_cache = {}


def _callees_blockmap(orig, addr):
    """Out-of-span direct transfer targets derived from
    gen_band's block map (Task HM item 4): the union of
    BL/BLX immediate targets over the instructions of
    every block gen_band's CFG construction reaches —
    plus, since Task PU Phase 2 item 3, B immediate
    targets (exit tail branches; see _callees_for).
    Returns (targets, in_block_addrs) or None when the
    Func construction fails at every span growth the
    adjudicate ladder uses. in_block_addrs is the set of
    instruction addresses inside some block — the guard
    for the resync scan below."""
    for growth in (0, 64, 256, 512, 1024, 2048, 4096):
        try:
            fn = gen_band.Func(addr, len(orig) + growth, MD)
            break
        except Exception:
            fn = None
    if fn is None:
        return None
    lo, hi = addr, addr + len(orig)
    out = set()
    in_block = set()
    for blk in fn.blocks.values():
        for ins in blk:
            in_block.add(ins.address)
            if ins.id in (ARM_INS_BL, ARM_INS_BLX,
                         ARM_INS_B) and \
                    ins.operands and \
                    ins.operands[0].type == ARM_OP_IMM:
                t = ins.operands[0].imm
                if not (lo <= t < hi):
                    out.add(t)
    return out, in_block


def _span_tail_callsites(code, addr):
    """{target: [site addresses ascending]} for B
    immediate branches in the span whose target lies
    outside the span — the tail-exit twin of
    _span_callsites (Task PU Phase 2 item 3), with the
    same resync sweep. Kept separate from
    _span_callsites: that dict also feeds
    _translate_model's per-callsite call-model keys,
    which name call instructions only."""
    out = {}
    lo, hi = addr, addr + len(code)
    off = 0
    n = len(code)
    while off < n - 1:
        progressed = False
        for ins in MD.disasm(code[off:], addr + off):
            progressed = True
            if ins.id == ARM_INS_B and \
                    ins.operands and \
                    ins.operands[0].type == ARM_OP_IMM:
                tgt = ins.operands[0].imm
                if not (lo <= tgt < hi):
                    out.setdefault(tgt, []).append(ins.address)
            off = ins.address - addr + ins.size
        if not progressed:
            off += 2
    return out


def _callees_for(orig, addr):
    """The original's out-of-span direct transfer
    targets (sorted list), cached per (addr, span,
    bytes): BL/BLX call targets plus, since Task PU
    Phase 2 item 3, B immediate tail-exit targets.

    Task HM item 4 (RESULTS-HL follow-up 4): the
    declaration is derived from gen_band's block map
    instead of the raw resync scan alone. The scan (HL's
    resync fix) decodes linearly through data regions
    and can invent targets there; a scan target is now
    kept only when at least one of its callsites lies
    inside a gen_band block. Block-map targets are kept
    unconditionally (their callsites are block
    instructions by construction). When the Func
    construction fails, the declaration falls back to
    the unguarded scan (the pre-HM behaviour).

    PU P2 item 3 (the 0x081cc2ac class, RESULTS-PH
    Item 3): a record whose exits are B/B.W tail
    branches had those targets undeclared, so the
    declaration named only its BL/BLX callees while
    both runners treated the tail targets as
    undeclared addresses. The extension is guarded
    exactly as the call side is: a branch target is
    declared only when it lies OUTSIDE the record's
    span ([addr, addr+len(orig)) — the same lo/hi test
    as BL/BLX), so internal branches (loop back-edges,
    TBB dispatch arms, shared in-span tails) are never
    declared, and a scan tail target is kept only
    under the same in-block guard as a scan call
    target. BX register-indirect exits carry no
    immediate target and stay undeclared (the
    register-indirect UNKNOWN class), as do
    fallthrough exits. The declaration is derived
    from the original's bytes only and is per-record:
    declaring a target that is another record's entry
    changes nothing for that record's own declaration
    or standing."""
    key = (addr, len(orig), hash(bytes(orig)))
    got = _callees_cache.get(key)
    if got is None:
        scan = _span_callsites(orig, addr)
        tail = _span_tail_callsites(orig, addr)
        bm = _callees_blockmap(orig, addr)
        if bm is None:
            got = sorted(set(scan) | set(tail))
        else:
            out, in_block = bm
            for tgt, sites in scan.items():
                if any(s in in_block for s in sites):
                    out.add(tgt)
            for tgt, sites in tail.items():
                if any(s in in_block for s in sites):
                    out.add(tgt)
            got = sorted(out)
        _callees_cache[key] = got
    return got


# ------------------------------------------------------------ Task GW fix
# M1_TRANSLATE (default True; the A/B control in
# gw_m1_check turns it off): per-callsite ("site:") model
# keys name call instructions in the ORIGINAL's layout.
# The candidate is recompiled code whose callsites sit at
# different addresses, so an untranslated site model
# silently misses on the candidate side and the pair runs
# under MISMATCHED environments — GW's first pool run
# convicted this shape (100+ manufactured FAILs on
# records that were zero-failure stays; RESULTS-GW).
# _translate_model rebuilds the model for the candidate:
# for each target, the original's callsites (ascending)
# pair ordinally with the candidate's callsites to the
# same target (ascending), and the spec list moves to the
# candidate's callsite key. Per-target and "indirect"
# keys are layout-invariant and copy verbatim. Unpaired
# callsites on either side fall back to the per-target /
# default model, exactly as an unmodelled site does on
# the original side. The correspondence is declared in
# every M1 promotion's proof header; a FAIL whose failing
# case carries a site draw is inspected individually
# before it is believed (the programme's
# compare-environment discipline).
M1_TRANSLATE = True

_translate_cache = {}


def _coupled_value(gate, regs):
    """The value a coupled HA gate forces (Task HM
    item 3): gate[1] = (regname, op, k, width) — the
    producing register's value at the store's width,
    with the shift applied. Mirrors
    ha_produce._shift_apply."""
    regname, op, k, width = gate[1]
    v = regs[int(regname[1:])] & _M32
    if op == "lsr":
        v = (v >> k) & _M32
    elif op == "lsl":
        v = (v << k) & _M32
    elif op == "asr":
        sv = v - (1 << 32) if v & 0x80000000 else v
        v = (sv >> k) & _M32
    elif op == "ror":
        k %= 32
        v = ((v >> k) | (v << ((32 - k) % 32))) & _M32
    return v & ((1 << (8 * width)) - 1)


def _getter_model(tgt, img):
    """Task HM item 3: recognise a global-getter body
    behind at most one veneer hop:
        ldr rX, [pc, #k] ; ldr{b,h} r0, [rX, #off]
        ; bx lr
    (the convicted specimen is the veneer 0x081fdb00
    -> 0x08221b84: the drawn ('r', tgt) value 0x20 was
    unrealisable — the getter returns the byte at
    0x1423485e, which the case environment reads as 0;
    RESULTS-HL exp 2d). Returns ("const", value) when
    the pooled address is flash (the return is
    image-fixed), ("global", gaddr, width) when it is
    a RAM window (the return is whatever the case's
    memory holds there, so the draw stands if it is
    materialised as a poke at the global — both sides
    then read the same bytes), or None."""
    addr = tgt
    for _hop in range(2):
        if not (FLASH <= addr < FLASH + len(img)):
            return None
        insns = list(MD.disasm(
            img[addr - FLASH: addr - FLASH + 16], addr,
            count=6))
        if not insns:
            return None
        i0 = insns[0]
        if gen_band.base_mnemonic(i0) == "b" and \
                i0.operands and \
                i0.operands[0].type == ARM_OP_IMM:
            addr = i0.operands[0].imm
            continue
        pool = None
        base_reg = None
        for ins in insns:
            mn = gen_band.base_mnemonic(ins)
            ops = ins.operands
            if mn == "ldr" and len(ops) >= 2 and \
                    ops[0].type == ARM_OP_REG and \
                    ops[1].type == ARM_OP_MEM and \
                    ins.reg_name(ops[1].mem.base) == "pc":
                base_reg = ins.reg_name(ops[0].reg)
                pool = ((ins.address + 4) & ~3) + \
                    ops[1].mem.disp
                continue
            if pool is not None and mn in \
                    ("ldr", "ldrb", "ldrh") and \
                    len(ops) >= 2 and \
                    ops[0].type == ARM_OP_REG and \
                    ins.reg_name(ops[0].reg) == "r0" and \
                    ops[1].type == ARM_OP_MEM and \
                    ins.reg_name(ops[1].mem.base) == \
                    base_reg:
                width = {"ldr": 4, "ldrb": 1,
                         "ldrh": 2}[mn]
                off = ops[1].mem.disp
                if not (FLASH <= pool < FLASH + len(img)):
                    return None
                gaddr = int.from_bytes(
                    img[pool - FLASH: pool - FLASH + 4],
                    "little") + off
                if FLASH <= gaddr < FLASH + len(img):
                    return ("const", int.from_bytes(
                        img[gaddr - FLASH:
                            gaddr - FLASH + width],
                        "little"))
                if any(lo <= gaddr < hi
                       for lo, hi in RAM_RANGES):
                    return ("global", gaddr, width)
                return None
            if mn in ("str", "strb", "strh", "bl", "blx"):
                return None
        return None
    return None


def _span_callsites(code, addr):
    """{target: [site addresses ascending]} for BL/BLX
    immediate calls in the span whose target lies outside
    the span (only those are abstracted by the runner).

    Task HL: the sweep RESYNCS on a disassembly stall
    (skip 2 bytes and resume). A plain linear sweep stops
    at the first literal-pool / data word and silently
    misses every call after it — convicted on 0x08301ef8,
    whose sweep stalled at 0x083021a4 and missed the
    0x8302810 / 0x8302834 / 0x8302880 declarations; the
    undeclared targets fall inside the longer candidate
    blob, the candidate executes its own bytes there,
    and the record reads as candidate non-completion."""
    out = {}
    lo, hi = addr, addr + len(code)
    off = 0
    n = len(code)
    while off < n - 1:
        progressed = False
        for ins in MD.disasm(code[off:], addr + off):
            progressed = True
            if ins.id in (ARM_INS_BL, ARM_INS_BLX) and \
                    ins.operands and \
                    ins.operands[0].type == ARM_OP_IMM:
                tgt = ins.operands[0].imm
                if not (lo <= tgt < hi):
                    out.setdefault(tgt, []).append(ins.address)
            off = ins.address - addr + ins.size
        if not progressed:
            off += 2
    return out


def _translate_model(model, orig, cand, addr):
    """The candidate-side twin of an M1 call_model (see
    above). Returns None when the model carries no site
    keys (nothing to translate)."""
    site_keys = [k for k in model
                 if isinstance(k, str) and
                 k.startswith("site:")]
    if not site_keys:
        return None
    # Only the callsite LISTS are cached (they depend on
    # the byte images alone). The mapping itself depends
    # on the model — GW's second pool run convicted a
    # cache keyed without it: the first case's translated
    # model was replayed for every later case of the
    # record (RESULTS-GW).
    cache_key = (hash(orig), hash(cand), addr)
    if cache_key in _translate_cache:
        o_sites, c_sites = _translate_cache[cache_key]
    else:
        o_sites = _span_callsites(orig, addr)
        c_sites = _span_callsites(cand, addr)
        _translate_cache[cache_key] = (o_sites, c_sites)
    site_target = {}
    for tgt, sites in o_sites.items():
        for s in sites:
            site_target[s] = tgt
    out = {k: v for k, v in model.items()
           if not (isinstance(k, str) and
                   k.startswith("site:"))}
    used = {}
    for k in site_keys:
        s = int(k[5:], 16)
        tgt = site_target.get(s)
        if tgt is None:
            out[k] = model[k]
            continue
        idx = o_sites[tgt].index(s)
        cs = c_sites.get(tgt, [])
        if idx < len(cs):
            out[f"site:0x{cs[idx]:08x}"] = model[k]
            used.setdefault(tgt, set()).add(idx)
    return out


def run_case(orig, cand, addr, regs, image, pokes, case, cap=40000,
             call_model=None):
    """-> (status, detail): pass / fail / skip (original
    malformed) / nonreturn (candidate did not return).
    call_model (Task FZ, default None = the pure callee
    abstraction): ae2's Task DZ environment model, applied
    identically to both sides — a modelled callee may be
    given a return value (and side effects) so arms gated
    on a callee's return can be drawn."""
    # Task GS wiring: the formed chain runs on the ae2run
    # daemon by default (parity-proven: RESULTS-GS phases
    # 2 and 4). gi_formed imports run_case from this module,
    # so this one delegation wires both.
    # Task GV: the Python runs below are the ground-truth
    # reference for the verification harnesses ONLY;
    # adjudication on them is banned (maintainer directive
    # 2026-12-25). AE2RUN_CHAIN=0 refuses unless the caller
    # declares ground-truth mode (AE2RUN_GROUND_TRUTH=1).
    import os as _os
    if _os.environ.get("AE2RUN_CHAIN", "1") == "0" and \
            _os.environ.get("AE2RUN_GROUND_TRUTH") != "1":
        raise RuntimeError(
            "ft_formed: AE2RUN_CHAIN=0 refused -- Python "
            "adjudication is banned (maintainer directive "
            "2026-12-25, Task GV). The ae2run daemon "
            "self-heals on host changes; if it cannot, the "
            "daemon layer raises naming the problem. "
            "Ground-truth harnesses set "
            "AE2RUN_GROUND_TRUTH=1.")
    model_cand = None
    if call_model and M1_TRANSLATE:
        model_cand = _translate_model(call_model, orig, cand,
                                      addr)
    # Task HE: the callee declaration + entry-LR seeding
    # (see the Task HE block above).
    callees = _callees_for(orig, addr)
    er_addr = None
    if addr in ENTRY_LR_RECORDS:
        gen_band.ENTRY_REGS.add(addr)
        er_addr = gen_band.ENTRY_REGS_ADDR
    # Task HM item 2: candidate frame-base alignment for
    # S-carrying cases (see the S_FRAME_SHIFT block).
    shift = _cand_sp_shift(addr, pokes)
    # Task HW: the original's extent floor for declared
    # records (see UNIT_LO_RECORDS); None elsewhere.
    ulo = UNIT_LO_RECORDS.get(addr)
    if _os.environ.get("AE2RUN_CHAIN", "1") != "0":
        sys.path.insert(0, str(DECOMP / "tools" / "gl"))
        from ae2run_formed import run_case_rs
        try:
            return run_case_rs(orig, cand, addr, regs, image,
                               pokes, case, cap=cap,
                               call_model=call_model,
                               entry_apsr=ENTRY_APSR,
                               frame_relativize=FRAME_RELATIVIZE,
                               call_model_cand=model_cand,
                               callees=callees or None,
                               entry_regs_addr=er_addr,
                               cand_sp_shift=shift,
                               lo=ulo,
                               cand_addr=CAND_ADDR)
        except RuntimeError as e:
            # Task GU: an oversize formed scratch image
            # (> the 64 KB modelled VMA_SCRATCH window)
            # faults the setup write UC_ERR_WRITE_UNMAPPED
            # in BOTH backends (ae2._run_vma's mem_write
            # (VMA_SCRATCH, scratch_in); the daemon surfaces
            # the same write as a job error). The image is
            # shared by both sides, so the case is unrunnable
            # by construction — a run outcome ("skip": the
            # original cannot complete under the model),
            # never a record-aborting exception (the GJ/GT
            # tooling-error class; convicted on 0x0820ca18,
            # image 65,537 bytes). Any other job error, and
            # this error with an in-bounds image, stays loud.
            if "UC_ERR_WRITE_UNMAPPED" in str(e) and \
                    len(image) > 0x10000:
                return ("skip",
                        f"formed scratch image {len(image)} "
                        f"bytes exceeds the 64 KB modelled "
                        f"window (setup write fault, both "
                        f"backends)")
            raise
    kw = {"cap": cap, "pokes": pokes or None}
    if call_model:
        kw["call_model"] = call_model
    if ENTRY_APSR is not None:
        kw["entry_apsr"] = ENTRY_APSR
    if callees:
        kw["callees"] = callees
    # Task HW: the extent floor applies to the original
    # side only (the candidate blob is entry-anchored by
    # construction); ae2._run_vma's own `lo` parameter.
    okw = dict(kw)
    if ulo is not None:
        okw["lo"] = ulo
    o, oerr, _ = ae2._run_vma(orig, addr, regs, image, case, **okw)
    if o is None:
        return "skip", oerr
    if model_cand is not None:
        kw = dict(kw)
        kw["call_model"] = model_cand
    # Task PZ2 (mirror of the PR-P1-W4 daemon fix): the
    # candidate side runs at CAND_ADDR when set (its link
    # VMA), exactly as the daemon's pair jobs now do; the
    # original side above always runs at the entry. Unset
    # (None) = addr, byte-identical to before.
    c, cerr, _ = ae2._run_vma(cand, addr if CAND_ADDR is None
                              else CAND_ADDR, regs, image, case,
                              sp_shift=shift, **kw)
    if c is None:
        return "nonreturn", cerr
    if shift:
        # Task HM item 2: normalise the candidate's exit
        # SP back (it ran with its entry SP raised by the
        # frame-base alignment), as semantic_check_vma
        # does for cand_sp_shift.
        c = (c[0], c[1] - shift, c[2])
    diffs = [i for i in CMP_REGS if o[0][i] != c[0][i]]
    o_mem = {k: v for k, v in o[2].items() if k != "stack"}
    c_mem = {k: v for k, v in c[2].items() if k != "stack"}
    if (diffs or o[1] != c[1] or o_mem != c_mem) and \
            FRAME_RELATIVIZE and \
            ae2.frame_delta_explains(o, c, CMP_REGS) is not None:
        return "pass", ""
    if diffs or o[1] != c[1] or o_mem != c_mem:
        if diffs:
            why = f"r{diffs[0]} differs"
        elif o[1] != c[1]:
            why = "sp differs"
        else:
            keys = [k for k in o_mem if o_mem.get(k) != c_mem.get(k)]
            why = f"memory writes differ ({keys[:2]})"
        return "fail", why
    return "pass", ""


# ------------------------------------------------------------ Task FW
# Conviction fixes for the FT divergence class (RESULTS-FW),
# default-off so this module's Task FT behaviour is unchanged
# unless a caller opts in:
#   BUILD_EXTRA_FLAGS — extra candidate-build flags. Task FW
#     sets -fno-isolate-erroneous-paths-dereference +
#     -fno-delete-null-pointer-checks: GCC otherwise emits a
#     udf trap on any rendered dereference it can prove
#     invalid (e.g. a pool-folded zero address the harness's
#     mapped zero window tolerates), faulting the candidate
#     where the original completes.
#   PREFIX_MOD4_2 — for functions at addr % 4 == 2, compile
#     the candidate with a 2-byte section prefix inserted at
#     assembly time and strip it after extraction. GAS
#     computes pc-relative (literal-pool / adr) displacements
#     for a 4-aligned section base; placing the unrelocated
#     blob at a 2-mod-4 address shifts every such read by
#     2 bytes. The prefix makes GAS compute the displacements
#     for exactly the 2-mod-4 placement geometry.
BUILD_EXTRA_FLAGS = []
PREFIX_MOD4_2 = False
#   VMA_LINK — build the candidate by LINKING its object at
#     the function's real VMA (the cprobe.vma_bytes path the
#     std chain uses), binding ext_<addr> undefined symbols
#     to their addresses and a func_<own addr> undefined
#     symbol (a recursive self-call render) to the entry.
#     section_bytes extraction applies NO relocations: ext_
#     call targets, self-calls and ABS32 data references
#     (e.g. the gen_band shift helpers' static _shc in .bss)
#     are left as placeholders, corrupting any candidate
#     that carries them.
VMA_LINK = False
#   CAND_ADDR (Task OA) — when set to an address, the
#     candidate blob is executed at that address (its link
#     VMA) instead of the function's entry: the relocated
#     gate for entry-thunk rescue ports, whose compiled form
#     lives in a cave. The original always runs at the
#     entry. None (default) = the standing in-place gate,
#     unchanged. Set only by the OA relocated-gate driver,
#     together with a compile_candidate that links the
#     candidate at CAND_ADDR.
CAND_ADDR = None


# Task HF: the pristine run_case, captured before any
# driver/harness can rebind the module global. run_all's
# batch path engages only while the global is still this
# function — a harness that wraps run_case (timing, trace
# capture) gets the serial loop it wrapped, unchanged.
_RUN_CASE_IMPL = run_case


def _run_cases(orig, cand, addr, case_list, cap, start_idx):
    """run_all's case executor: [(status, detail)] in list
    order. On the daemon path the whole list goes in one
    pair_batch job (ae2run_formed.run_cases_rs); per-case
    error entries get run_case's own conversion (oversize
    formed image -> "skip", anything else raises). Off the
    daemon path — or when run_case has been rebound — this
    is exactly the serial run_case loop it replaces."""
    import os as _os
    if globals().get("run_case") is not _RUN_CASE_IMPL or \
            _os.environ.get("AE2RUN_CHAIN", "1") == "0":
        return [run_case(orig, cand, addr, cs["regs"], cs["image"],
                         cs["pokes"], start_idx + i, cap=cap)
                for i, cs in enumerate(case_list)]
    sys.path.insert(0, str(DECOMP / "tools" / "gl"))
    from ae2run_formed import run_cases_rs
    batch = [(cs["regs"], cs["image"], cs["pokes"], start_idx + i)
             for i, cs in enumerate(case_list)]
    # Task HE, carried through the batch by Task HH: run_case
    # declares the original's callees and seeds the entry-LR
    # page on every case (see the Task HE block at run_case);
    # the batch must carry the same declaration or it would
    # silently drop that model. Both are functions of
    # (orig, addr) only, so they are computed once here,
    # exactly as run_case computes them.
    callees = _callees_for(orig, addr)
    er_addr = None
    if addr in ENTRY_LR_RECORDS:
        gen_band.ENTRY_REGS.add(addr)
        er_addr = gen_band.ENTRY_REGS_ADDR
    # Task HW: likewise the original's extent floor (see
    # UNIT_LO_RECORDS) — a function of (addr) only.
    raw = run_cases_rs(orig, cand, addr, batch, cap=cap,
                       entry_apsr=ENTRY_APSR,
                       frame_relativize=FRAME_RELATIVIZE,
                       callees=callees or None,
                       entry_regs_addr=er_addr,
                       lo=UNIT_LO_RECORDS.get(addr),
                       cand_addr=CAND_ADDR)
    out = []
    for (st, detail), cs in zip(raw, case_list):
        if st == "error":
            # run_case's conversion of the daemon's job
            # error (see run_case's RuntimeError handler).
            if "UC_ERR_WRITE_UNMAPPED" in detail and \
                    len(cs["image"]) > 0x10000:
                out.append((
                    "skip",
                    f"formed scratch image {len(cs['image'])} "
                    f"bytes exceeds the 64 KB modelled "
                    f"window (setup write fault, both "
                    f"backends)"))
                continue
            raise RuntimeError(detail)
        out.append((st, detail))
    return out


def _link_extract(cfg, obj, symbol, addr, span, tag, base):
    """Link obj with .text.<symbol> placed at `base`,
    extract that section. Mirrors cprobe.vma_bytes' script
    and orphan tripwire; additionally binds a recursive
    self-reference func_<addr> to the entry address."""
    import re as _re
    import subprocess as _sp
    r = _sp.run([cfg["nm"], "-u", str(obj)],
                capture_output=True, text=True)
    assigns = []
    for line in r.stdout.splitlines():
        parts = line.split()
        if not parts:
            continue
        sym = parts[-1]
        # Task IT: one shared resolver (name_registry) — the
        # legacy ext_<addr> / func_ self-call forms plus
        # registered clean callee names.
        import name_registry as _nr
        _b = _nr.binding_for(sym, addr, symbol)
        if _b is not None:
            assigns.append(_b)
        else:
            raise RuntimeError(
                f"undefined symbol {sym} is not an ext_<addr> "
                f"binding, a registered clean name, or the "
                f"record's own func_ self-call")
    build = cprobe.BUILD
    script = build / f"{tag}_vma.ld"
    # Task HE: the candidate's own read-only data sections
    # (.rodata, .rodata.* — compiler-emitted lookup tables
    # and literal data the render references PC-relatively)
    # are placed immediately after the text section and
    # extracted with it. Before HE only .text.<symbol> was
    # extracted, so the compiled candidate read the
    # ORIGINAL image's bytes as its table (convicted on
    # 0x08228f7c: the deciding load's effective address sat
    # past the extracted blob, in original-image bytes).
    # The blob becomes text + alignment gap + rodata at
    # exactly the linked offsets; a candidate with no
    # rodata extracts exactly as before.
    script.write_text(
        "\n".join(assigns) + "\nSECTIONS {\n"
        f"  .text.{symbol} {base:#x} : "
        f"{{ *(.text.{symbol}) }}\n"
        f"  .cand_rodata {base:#x} + SIZEOF(.text.{symbol}) : "
        "{ *(.rodata) *(.rodata.*) }\n"
        "  /DISCARD/ : { *(.ARM.attributes) *(.comment) "
        "*(.note*) }\n}\n")
    elf = build / f"{tag}_vma.elf"
    cprobe.run([cfg["ld"], "-T", str(script), "-o", str(elf),
                str(obj)])
    out = build / f"{tag}_vma.bin"
    cprobe.run([cfg["objcopy"], "-O", "binary",
                f"--only-section=.text.{symbol}", str(elf),
                str(out)])
    data = out.read_bytes()
    if not data:
        raise RuntimeError(
            f"section .text.{symbol} empty after VMA link")
    # Append the rodata section at its linked offset.
    import subprocess as _sp2
    r = _sp2.run([cprobe._readelf(cfg), "-S", "-W", str(elf)],
                 capture_output=True, text=True)
    for line in r.stdout.splitlines():
        m = _re.search(r"\]\s+\.cand_rodata\s+PROGBITS\s+"
                       r"([0-9a-f]+)\s+[0-9a-f]+\s+([0-9a-f]+)",
                       line)
        if m and int(m.group(2), 16) > 0:
            raddr = int(m.group(1), 16)
            rout = build / f"{tag}_vma_ro.bin"
            cprobe.run([cfg["objcopy"], "-O", "binary",
                        "--only-section=.cand_rodata",
                        str(elf), str(rout)])
            rdata = rout.read_bytes()
            gap = raddr - base - len(data)
            if gap < 0:
                raise RuntimeError(
                    "cand_rodata overlaps text section")
            data = data + b"\x00" * gap + rdata
            break
    cprobe._check_vma_orphans(cfg, elf, symbol, base, data)
    return data


def _fp_hard_flags(src):
    """Task GU: a candidate source carrying the FI bit-view
    render (_f32/_u32f helpers) does C float arithmetic;
    built soft-float it lowers to __aeabi_* libcalls, which
    do not exist in this hard-float image (the originals
    execute VFP instructions inline) — the GJ/GT
    tooling-error class that aborted formed adjudication
    at the link step. Such a source must build hard-float,
    the same flag swap the std chain applies to FP_HARD
    records (verify_band). Returns the swapped flag list,
    or None for a non-FP source."""
    try:
        text = Path(src).read_text(errors="ignore")
    except OSError:
        return None
    if "_f32(" not in text and "_u32f(" not in text:
        return None
    return ["-mfloat-abi=hard" if f == "-mfloat-abi=soft"
            else f for f in cprobe.CPU_FLAGS]


def _check_fp_libcalls(cfg, obj, addr):
    """Task GU: after a hard-float build, the candidate
    must pull in no __aeabi FP libcall (verify_dn's nm
    half). A surviving libcall means the flag did not take
    — a tooling error, never a verdict. (The VFP-presence
    half of verify_dn's check is not repeated: a source
    whose FP ops all folded away pulls no libcall either,
    and the differential decides — GJ's void-option
    precedent in verify_band.)"""
    import re as _re
    import subprocess as _sp
    r = _sp.run([cfg["nm"], "-u", str(obj)],
                capture_output=True, text=True)
    bad = [ln.split()[-1] for ln in r.stdout.splitlines()
           if _re.search(r"__aeabi_(f|d|i2f|ui2f|f2|d2)", ln)]
    if bad:
        raise RuntimeError(
            f"FP-hard build void for 0x{addr:08x}: candidate "
            f"still pulls FP libcalls {bad}")


def compile_candidate(cfg, src, opt, symbol, addr, span, tag):
    """The candidate build, honouring the Task FW hooks.
    Default (all hooks off) is exactly Task FT's build:
    compile_obj + section_bytes."""
    flags = _fp_hard_flags(src)
    prefixed = PREFIX_MOD4_2 and addr % 4 == 2
    if VMA_LINK:
        if prefixed:
            obj = _assemble_prefixed(cfg, src, opt, symbol, tag,
                                     flags)
            data = _link_extract(cfg, obj, symbol, addr, span,
                                 tag, addr - 2)
            assert data[:2] == b"\x00\xbf", data[:4].hex()
            data = data[2:]
        else:
            obj = cprobe.compile_obj(cfg, src, opt, tag,
                                     flags=flags)
            data = _link_extract(cfg, obj, symbol, addr, span,
                                 tag, addr)
    elif prefixed:
        obj = _assemble_prefixed(cfg, src, opt, symbol, tag,
                                 flags)
        data = cprobe.section_bytes(cfg, obj, symbol,
                                    f"{tag}_p_x")
        assert data[:2] == b"\x00\xbf", data[:4].hex()
        data = data[2:]
    else:
        obj = cprobe.compile_obj(cfg, src, opt, tag,
                                 flags=flags)
        data = cprobe.section_bytes(cfg, obj, symbol,
                                    f"{tag}_x")
    if flags is not None:
        _check_fp_libcalls(cfg, obj, addr)
    return data


def _assemble_prefixed(cfg, src, opt, symbol, tag, flags=None):
    """The -S half of compile_prefixed, returning the object
    (for callers that link instead of extracting)."""
    build = cprobe.BUILD
    build.mkdir(parents=True, exist_ok=True)
    asm = build / f"{tag}.s"
    cpu = cprobe.CPU_FLAGS if flags is None else flags
    cprobe.run([cfg["cc"], *cfg.get("extra", []),
                *cpu, opt, "-S", str(src),
                "-o", str(asm)])
    sec = f".text.{symbol}"
    out = []
    inserted = False
    for ln in asm.read_text().splitlines(keepends=True):
        out.append(ln)
        if not inserted and ln.strip().startswith(".section") \
                and sec in ln:
            out.append("\t.short 0xbf00\n")
            inserted = True
    if not inserted:
        raise RuntimeError(f"section {sec} not found in {asm}")
    asm2 = build / f"{tag}_p.s"
    asm2.write_text("".join(out))
    obj = build / f"{tag}_p.o"
    cprobe.run([cfg["cc"], *cpu, "-c", str(asm2),
                "-o", str(obj)])
    return obj


def compile_prefixed(cfg, src, opt, symbol, tag, flags=None):
    """Compile via -S with a 2-byte nop prefix at the head of
    .text.<symbol>, assemble, extract, strip the prefix."""
    obj = _assemble_prefixed(cfg, src, opt, symbol, tag, flags)
    data = cprobe.section_bytes(cfg, obj, symbol, f"{tag}_p_x")
    assert data[:2] == b"\x00\xbf", data[:4].hex()
    return data[2:]


# ------------------------------------------------------------ Task FZ
# Joint-value steering, default-off (JOINT_STEERING). The
# one-change-at-a-time steering sweep above stalls where an
# uncovered arm is gated on a COMBINATION of input values
# (RESULTS-FX §3: 963 coverage-partial PASSes; for 514 the
# sweep had no scalar field left to vary). The joint phase
# derives the required combinations from the function's own
# compare instructions instead of drawing them blind:
#   * derive(sites=...) records, per flag-setting
#     instruction, the provenance of the compared operands
#     (scalar field / global / nested field / scalar arg /
#     callee return / constant);
#   * the block graph is walked backwards from each
#     uncovered block to the function's ENTRY (paths of
#     <= JOINT_MAX_DEPTH edges — a block the base cases
#     already cover still has to be ENTERED under this
#     case's own assignments, so every edge on the path
#     from the entry contributes its predicate); every
#     edge contributes the predicate its governing compare
#     must satisfy (taken edge: the branch condition;
#     fall-through edge: its inverse; tbb/tbh edge:
#     index == case ordinal);
#   * the predicates over one steerable location are
#     solved JOINTLY (a location on several edges of the
#     path must satisfy all of them at once); predicates
#     over a callee's return value become an ae2 call_model
#     entry, applied identically to both sides.
# A joint case is an ordinary formed case beyond that: the
# original must complete on it (else it is discarded as
# malformed, never counted) and the candidate must compare
# identical (else the record fails, exactly as a steering
# case would). Mechanism-checked per record: every joint
# case's target block and solved assignments are recorded
# in the raw entry's case list.
JOINT_STEERING = False
JOINT_BUDGET = 32        # joint cases per record, max
JOINT_MAX_DEPTH = 6      # path edges from the entry block

_INV_CC = {1: 2, 2: 1, 3: 4, 4: 3, 5: 6, 6: 5, 7: 8, 8: 7,
           9: 10, 10: 9, 11: 12, 12: 11, 13: 14, 14: 13}
_M32 = 0xFFFFFFFF


def _cond_true(kind, cc, lhs, rhs):
    """Truth of condition cc (capstone arm_cc numbering)
    for a comparison of the given kind over 32-bit values.
    Returns None where the kind cannot decide the
    condition (carry/overflow conditions after tst, any
    non-sign condition after mov/movn)."""
    lhs &= _M32
    rhs &= _M32
    if kind in ("lsl", "lsr", "asr"):
        # Task GI: flags of the shifted value (an S-suffix
        # shift site): N/Z exact, C is the last bit shifted
        # out; V is whatever it was before the shift, so
        # V-dependent conditions are undecidable -> None.
        if cc in (7, 8, 11, 12, 13, 14):
            return None
        k = rhs
        if kind == "lsl":
            if k == 0:
                if cc in (3, 4, 9, 10):
                    return None   # C unchanged by lsl #0
                d = lhs
                c = 0
            elif k >= 32:
                d = 0
                c = int(k == 32 and (lhs & 1))
            else:
                d = (lhs << k) & _M32
                c = (lhs >> (32 - k)) & 1
        elif kind == "lsr":
            kk = 32 if k == 0 else k
            if kk >= 32:
                d = 0
                c = (lhs >> 31) & 1 if kk == 32 else 0
            else:
                d = lhs >> kk
                c = (lhs >> (kk - 1)) & 1
        else:
            kk = 32 if k == 0 else k
            sx = lhs - (1 << 32) if lhs >> 31 else lhs
            if kk >= 32:
                d = _M32 if lhs >> 31 else 0
                c = (lhs >> 31) & 1
            else:
                d = (sx >> kk) & _M32
                c = (lhs >> (kk - 1)) & 1
        n = d >> 31
        z = int(d == 0)
        return {1: z == 1, 2: z == 0, 3: c == 1, 4: c == 0,
                5: n == 1, 6: n == 0, 9: c == 1 and z == 0,
                10: c == 0 or z == 1, 15: True}[cc]
    if kind == "cmp":
        d = (lhs - rhs) & _M32
        n = d >> 31
        z = int(d == 0)
        c = int(lhs >= rhs)
        v = int(bool((lhs ^ rhs) & (lhs ^ d) & 0x80000000))
    elif kind == "cmn":
        s = lhs + rhs
        d = s & _M32
        n = d >> 31
        z = int(d == 0)
        c = int(s > _M32)
        v = int(bool((lhs ^ d) & (rhs ^ d) & 0x80000000))
    elif kind == "tst":
        if cc in (3, 4, 7, 8, 9, 10):
            return None
        d = lhs & rhs
        n = d >> 31
        z = int(d == 0)
        c = v = 0
    elif kind in ("mov", "movn"):
        if cc not in (1, 2, 5, 6):
            return None
        d = lhs if kind == "mov" else (~lhs) & _M32
        n = d >> 31
        z = int(d == 0)
        c = v = 0
    else:
        return None
    return {1: z == 1, 2: z == 0, 3: c == 1, 4: c == 0,
            5: n == 1, 6: n == 0, 7: v == 1, 8: v == 0,
            9: c == 1 and z == 0, 10: c == 0 or z == 1,
            11: n == v, 12: n != v, 13: z == 0 and n == v,
            14: z == 1 or n != v, 15: True}[cc]


def _cands(v):
    out = []
    for x in (v, v - 1, v + 1, v ^ 1, 0, 1, 2, 3, 5, 8, 16,
              (-v) & _M32, 0x7FFFFFFF, 0x80000000, _M32):
        x &= _M32
        if x not in out:
            out.append(x)
    return out


def _formed_addr_pf(struct, a, o):
    """The address build_case assigns to pointer field
    (a, o)'s sub-buffer under the base layout: sub_idx is
    a single counter over pointer fields in (arg, field)
    sorted order across args 0..3 (form_arg_buffer order).
    Replicated exactly; smoke-checked against a real
    build_case image in gi_smoke."""
    fields = _fields(struct)
    idx = 0
    for (fa, fo), fv in sorted(fields.items()):
        if not fv["pointer"]:
            continue
        if (fa, fo) == (a, o):
            return SUB_BASE + idx * SUB_SIZE
        idx += 1
    return None


def _formed_addr_pg(struct, g):
    """The GLOB_BUF address build_case assigns to pointer
    global g: a counter over pointer globals in sorted
    address order."""
    idx = 0
    for gkey, gv in sorted(struct["globals"].items()):
        if not gv["pointer"]:
            continue
        if int(gkey, 16) == g:
            return GLOB_BUF + idx * 0x400
        idx += 1
    return None


def _rep_ok(loc, x, struct, fields):
    """Representability: the value x, seeded at loc's
    width, reads back as x (build_case masks to the field
    width; a signed load sign-extends). Locations without
    a recorded width accept everything."""
    x &= _M32
    w = sgn = None
    if loc[0] == "f":
        fv = fields.get((loc[1], loc[2]))
        w = fv["width"] if fv else None
    elif loc[0] == "g":
        gv = struct["globals"].get(f"0x{loc[1] & 0xFFFFFFFF:08x}")
        w = gv["width"] if gv else None
    elif loc[0] == "n":
        for nacc in _nested(struct).get((loc[1], loc[2]), []):
            if nacc["off"] == loc[3]:
                w = nacc["width"]
                break
    elif loc[0] in ("R", "A", "EP", "S"):
        w, sgn = loc[-2], loc[-1]
    if not w or w >= 4:
        return True
    v = x & ((1 << (8 * w)) - 1)
    if sgn:
        if v >> (8 * w - 1):
            v -= 1 << (8 * w)
        return (v & _M32) == x
    return v == x


_IMG_CACHE = None


def _img_bytes():
    global _IMG_CACHE
    if _IMG_CACHE is None:
        _IMG_CACHE = IMAGE.read_bytes()
    return _IMG_CACHE


def _operand_form(op, struct, fields):
    """Classify a compare-site operand:
    -> (fixed value | None, location | None, form name).
    Locations: ('f', arg, off) scalar field; ('g', gaddr)
    scalar global; ('n', arg, poff, noff) nested field;
    ('a', k) scalar argument; ('r', target|None) callee
    return; pointer forms ('pf', arg, off) / ('pg', gaddr)
    / ('pa', k) — the pointer itself is compared."""
    if op is None:
        return None, None, "no-operand"
    if op[0] in ("imm", "const"):
        return op[1] & _M32, None, op[0]
    if GI_EXT:
        # Task GI forms (see the GI_EXT block comment).
        if op[0] == "rld":
            return None, ("R", op[1], op[2], op[3], op[4],
                          op[5]), "callret-field"
        if op[0] == "garr":
            return None, ("A", op[1], op[2], op[3], op[4],
                          op[5], op[6]), "global-array-field"
        if op[0] == "ftab":
            return None, ("T", op[1], op[2], op[3], op[4],
                          op[5], op[6]), "flash-table-field"
        if op[0] == "fld+":
            # resolve() produces fld+ from ANY derived
            # field value: for a pointer field the register
            # holds (pointer + delta) — a pv location; for
            # a scalar field it holds (value + delta) — an
            # affine transform of the field location.
            fv = fields.get((op[1], op[2]))
            if fv is not None and not fv["pointer"]:
                return None, ("X", ("f", op[1], op[2]),
                              "add", op[3]), \
                    "derived-scalar-field"
            return None, ("pv", ("pf", op[1], op[2]), op[3]), \
                "derived-pointer-field"
        if op[0] == "gld+":
            gv = struct["globals"].get(f"0x{op[1] & 0xFFFFFFFF:08x}")
            if gv is not None and not gv["pointer"]:
                return None, ("X", ("g", op[1]), "add",
                              op[2]), "derived-scalar-global"
            return None, ("pv", ("pg", op[1]), op[2]), \
                "derived-pointer-global"
        if op[0] in ("pand", "pbic", "porr", "peor"):
            inner = op[1]
            if inner is not None and \
                    inner[0] not in ("imm", "const"):
                _, iloc, iform = _operand_form(inner, struct,
                                               fields)
                if iloc is not None and \
                        iloc[0] not in ("pv", "X"):
                    xf = {"pand": "and", "pbic": "and",
                          "porr": "orr", "peor": "eor"}[op[0]]
                    xv = op[2] if op[0] != "pbic" else \
                        (~op[2]) & _M32
                    return None, ("X", iloc, xf, xv), \
                        f"masked-{iform}"
            return None, None, f"{op[0]}-unmodelled"
        if op[0] in ("shl", "shr", "sar"):
            inner = op[1]
            if inner is not None and \
                    inner[0] not in ("imm", "const"):
                _, iloc, iform = _operand_form(inner, struct,
                                               fields)
                if iloc is not None and \
                        iloc[0] not in ("pv", "X"):
                    return None, ("X", iloc, op[0], op[2]), \
                        f"shifted-{iform}"
            elif inner is not None:
                v = _shift_val(op[0], inner[1], op[2])
                return v, None, "shifted-const"
            return None, None, f"{op[0]}-unmodelled"
    if HA_EXT:
        # Task HA forms (RESULTS-HA §3/§4). Every location
        # below is production-gated: HA_ENTRY is the
        # per-record table ha_produce computed from
        # verified callers; a form whose producing path
        # does not exist is reported unproduced, never
        # drawn.
        if op[0] == "entry":
            gate = HA_ENTRY.get(("E", op[1]))
            if gate is None:
                return None, None, "entry-unproduced"
            if gate[0] == "const":
                return gate[1] & _M32, None, "entry-const"
            return None, ("E", op[1]), "entry-reg"
        if op[0] == "eld":
            gate = HA_ENTRY.get(("E", op[1]))
            if gate is None:
                return None, None, "entry-unproduced"
            if gate[0] == "const":
                a = (gate[1] + op[2]) & _M32
                img = _img_bytes()
                if FLASH <= a and a + op[3] <= \
                        FLASH + len(img):
                    v = int.from_bytes(
                        img[a - FLASH: a - FLASH + op[3]],
                        "little")
                    if op[4] and op[3] < 4 and \
                            v >> (8 * op[3] - 1):
                        v -= 1 << (8 * op[3])
                    return v & _M32, None, \
                        "entry-const-flash"
                if _in_ram(a):
                    return None, ("g", a), \
                        "entry-const-global"
                return None, None, "entry-const-unmodelled"
            if gate[0] != "ptr":
                return None, None, "entry-not-pointer"
            return None, ("EP", op[1], op[2], op[3],
                          op[4]), "entry-field"
        if op[0] == "stackin":
            gate = HA_ENTRY.get(("S", op[1]))
            if gate is None:
                return None, None, "stackin-unproduced"
            if gate[0] == "const":
                return gate[1] & _M32, None, "stack-arg-const"
            return None, ("S", op[1], op[2], op[3]), \
                "stack-arg"
        if op[0] == "derived":
            _, iloc, iform = _operand_form(op[1], struct,
                                           fields)
            if iloc is None:
                return None, None, iform
            if iloc[0] == "pv":
                return None, None, "derived-pointer"
            if iloc[0] == "X":
                if iloc[2] == "add":
                    return None, ("X", iloc[1], "add",
                                  iloc[3] + op[2]), \
                        "derived-scalar"
                return None, None, "derived-transform"
            return None, ("X", iloc, "add", op[2]), \
                "derived-scalar"
        if op[0] == "cretd":
            return None, None, "callret-pointer-arith"
    if op[0] == "arg":
        k, off = op[1], op[2]
        if off != 0:
            if GI_EXT:
                if str(k) in struct["args"] or \
                        any(a == k for (a, _) in fields):
                    return None, ("pv", ("pa", k), off), \
                        "derived-pointer-arg"
                return None, ("X", ("a", k), "add", off), \
                    "derived-scalar-arg"
            return None, None, "derived-pointer"
        if str(k) in struct["args"] or \
                any(a == k for (a, _) in fields):
            if GI_EXT:
                return None, ("pv", ("pa", k), 0), "pointer-arg"
            return None, ("pa", k), "pointer-arg"
        return None, ("a", k), "scalar-arg"
    if op[0] == "fld":
        fv = fields.get((op[1], op[2]))
        if fv is None:
            return None, None, "unknown-field"
        if fv["pointer"]:
            if GI_EXT:
                return None, ("pv", ("pf", op[1], op[2]), 0), \
                    "pointer-field"
            return None, ("pf", op[1], op[2]), "pointer-field"
        return None, ("f", op[1], op[2]), "scalar-field"
    if op[0] == "nld":
        return None, ("n", op[1], op[2], op[3]), "nested-field"
    if op[0] == "gld":
        gv = struct["globals"].get(f"0x{op[1] & 0xFFFFFFFF:08x}")
        if gv and gv["pointer"]:
            if GI_EXT:
                return None, ("pv", ("pg", op[1]), 0), \
                    "pointer-global"
            return None, ("pg", op[1]), "pointer-global"
        return None, ("g", op[1]), "scalar-global"
    if op[0] == "callret":
        if M1 and len(op) > 2 and op[2] is not None:
            return None, ("r", op[1], op[2]), "callee-return"
        return None, ("r", op[1]), "callee-return"
    return None, None, op[0]


def _shift_val(form, v, k):
    """Forward evaluation of a unary value transform
    (the X-location transforms): shifts, affine add, and
    the immediate logic forms."""
    v &= _M32
    if form == "add":
        return (v + k) & _M32
    if form == "and":
        return v & k
    if form == "orr":
        return v | k
    if form == "eor":
        return v ^ k
    if form == "shl":
        return (v << k) & _M32 if k < 32 else 0
    if form == "shr":
        return v >> k if k < 32 else 0
    sx = v - (1 << 32) if v >> 31 else v
    if k >= 32:
        return _M32 if v >> 31 else 0
    return (sx >> k) & _M32


def _invert_cands(xform, other):
    """Candidate location values for a transformed
    requirement: pre-images of the fixed side's candidate
    values under the transform (the forward check in
    _solve_reqs_gi.sat filters the inexact ones)."""
    form, k = xform
    out = []
    for o in _cands(other):
        if form == "add":
            out.append((o - k) & _M32)
        elif form == "shl":
            out += [o >> k, (o >> k) | 1]
        elif form in ("shr", "sar"):
            out += [(o << k) & _M32,
                    ((o << k) | ((1 << k) - 1)) & _M32]
        elif form == "and":
            out.append(o)
        elif form == "orr":
            out.append(o)
        elif form == "eor":
            out.append(o ^ k)
    return out


def _base_value(loc, struct, fields, regs0):
    """The location's value under the steering base case
    (the count2 profile), or None if not determinable."""
    if loc[0] == "f":
        fv = fields.get((loc[1], loc[2]))
        return (2 if fv and fv["scalar"] else 0)
    if loc[0] == "g":
        gv = struct["globals"].get(f"0x{loc[1] & 0xFFFFFFFF:08x}")
        return (2 if gv and gv["scalar"] else 0)
    if loc[0] == "n":
        return 0
    if loc[0] == "a":
        return regs0[loc[1]]
    if GI_EXT:
        if loc[0] in ("R", "A"):
            return 0
        if HA_EXT and loc[0] == "E":
            return regs0[int(loc[1][1:])]
        if loc[0] == "pv":
            base, delta = loc[1], loc[2]
            if base[0] == "pf":
                v = _formed_addr_pf(struct, base[1], base[2])
            elif base[0] == "pg":
                v = _formed_addr_pg(struct, base[1])
            else:
                v = regs0[base[1]]
            return None if v is None else (v + delta) & _M32
        if loc[0] == "X":
            b = _base_value(loc[1], struct, fields, regs0)
            return None if b is None else \
                _shift_val(loc[2], b, loc[3])
        if loc[0] == "T":
            _, base, k, scale, off, w, sgn = loc
            img = _img_bytes()
            a = base + regs0[k] * scale + off
            if not (FLASH <= a and a + w <= FLASH + len(img)):
                return None
            v = int.from_bytes(img[a - FLASH: a - FLASH + w],
                               "little")
            if sgn and w < 4 and v >> (8 * w - 1):
                v -= 1 << (8 * w)
            return v & _M32
    return None


def _mk_req(loc, kind, cc, other, side):
    """A joint requirement tuple. Plain locations give
    the FZ 5-tuple; a shifted operand ('X', inner, form,
    k) unwraps to a 6-tuple carrying the transform, which
    only _solve_reqs_gi consumes (X locations exist only
    under GI_EXT, where the GI solver runs)."""
    if loc[0] == "X":
        return (loc[1], kind, cc, other, side,
                (loc[2], loc[3]))
    return (loc, kind, cc, other, side)


def _ftab_scan(loc, kind, cc, fixed, side):
    """Task GI: find an index into a flash-resident array
    whose field value satisfies the gate predicate, or
    None. The table is the image itself; the scan is
    bounded by the image end and 4096 entries."""
    _, base, k, scale, off, w, sgn = loc
    img = _img_bytes()
    for idx in range(4096):
        a = base + idx * scale + off
        if not (FLASH <= a and a + w <= FLASH + len(img)):
            break
        v = int.from_bytes(img[a - FLASH: a - FLASH + w],
                           "little")
        if sgn and w < 4 and v >> (8 * w - 1):
            v = (v - (1 << (8 * w))) & _M32
        t = _cond_true(kind, cc, v, fixed) if side == "lhs" \
            else _cond_true(kind, cc, fixed, v)
        if t:
            return idx
    return None


def _solve_site(site, cc_req, struct, fields, regs0):
    """Solve one compare site under a required condition.
    -> (direct, reqs, reason): direct maps exact-assignment
    locations (('null', a, off) / ('gn', gaddr) /
    ('pa', k)) to values; reqs is a list of
    (location, kind, cc, other_fixed, side) predicates the
    location's value must jointly satisfy (side: which side
    of the comparison the location sits on); reason is None
    on success, else the named ceiling shape."""
    kind = site["kind"]
    if kind == "alu2":
        return None, None, "gate on a logic/shift result " \
            "the solver does not invert"
    lf, lloc, lform = _operand_form(site["lhs"], struct, fields)
    if kind in ("mov", "movn"):
        rf, rloc = 0, None
    else:
        rf, rloc, _ = _operand_form(site["rhs"], struct, fields)
    if GI_EXT and kind in ("lsl", "lsr", "asr"):
        # Task GI: an immediate-shift site's flags are the
        # shifted value's flags; rhs is ('imm', k).
        k = site["rhs"][1] if site["rhs"] and \
            site["rhs"][0] == "imm" else None
        if k is None:
            return None, None, "shift site without an " \
                "immediate amount"
        if lf is not None:
            t = _cond_true(kind, cc_req, lf, k)
            if t:
                return {}, [], None
            return None, None, "gate on fixed values the " \
                "formed input cannot change"
        if lloc is not None:
            return {}, [_mk_req(lloc, kind, cc_req, k,
                                "lhs")], None
        return None, None, f"gate value provenance not " \
            f"steerable ({lform})"
    if GI_EXT:
        # Task GI: a flash-table field's value is chosen by
        # the index argument — scan the image for an index
        # whose field satisfies the predicate and assign
        # the argument directly.
        for loc, fixed, side in ((lloc, rf, "lhs"),
                                 (rloc, lf, "rhs")):
            if loc is not None and loc[0] == "T":
                if fixed is None:
                    return None, None, "flash-table field " \
                        "coupled to a non-fixed value"
                idx = _ftab_scan(loc, kind, cc_req, fixed,
                                 side)
                if idx is None:
                    return None, None, "flash-table scan " \
                        "found no index satisfying the gate"
                return {("a", loc[2]): idx}, [], None
    # pointer-valued operand: only a NULL test is drawable
    for loc, fixed in ((lloc, rf), (rloc, lf)):
        if loc is not None and loc[0] in ("pf", "pg", "pa"):
            if fixed == 0 and cc_req in (1, 2):
                if cc_req == 2:
                    return {}, [], None   # base is non-NULL
                if loc[0] == "pf":
                    key = ("null", loc[1], loc[2])
                elif loc[0] == "pg":
                    key = ("gn", loc[1])
                else:
                    key = ("pa", loc[1])
                return {key: 0}, [], None
            return None, None, "gate on a pointer value " \
                "beyond a NULL test"
    if lf is not None and rf is not None:
        t = _cond_true(kind, cc_req, lf, rf)
        if t:
            return {}, [], None
        return None, None, "gate on fixed values the " \
            "formed input cannot change"
    if lloc is not None and rf is not None:
        return {}, [_mk_req(lloc, kind, cc_req, rf, "lhs")], None
    if rloc is not None and lf is not None:
        return {}, [_mk_req(rloc, kind, cc_req, lf, "rhs")], None
    if lloc is not None and rloc is not None:
        base_r = _base_value(rloc, struct, fields, regs0)
        if base_r is None:
            return None, None, f"gate couples {lform} to a " \
                f"value with no drawable base"
        return {}, [_mk_req(lloc, kind, cc_req, base_r,
                            "lhs")], None
    bad = lform if lloc is None and lf is None else "rhs"
    return None, None, f"gate value provenance not " \
        f"steerable ({bad})"


def _solve_reqs(reqs, struct, fields, regs0):
    """Solve the joint requirements per location: one
    value satisfying every predicate on that location.
    -> (assignments, reason)."""
    by_loc = {}
    for loc, kind, cc, other, side in reqs:
        by_loc.setdefault(loc, []).append((kind, cc, other, side))
    out = {}
    for loc, rs in by_loc.items():
        cands = []
        for _, _, other, _ in rs:
            for x in _cands(other):
                if x not in cands:
                    cands.append(x)
        base = _base_value(loc, struct, fields, regs0)
        if base is not None and base not in cands:
            cands.append(base)

        def sat(x, kind, cc, other, side):
            if side == "lhs":
                return _cond_true(kind, cc, x, other) is True
            return _cond_true(kind, cc, other, x) is True

        val = None
        for x in cands:
            if all(sat(x, kind, cc, other, side)
                   for kind, cc, other, side in rs):
                val = x
                break
        if val is None:
            return None, "joint predicates on one location " \
                "have no common value in the candidate set"
        out[loc] = val
    return out, None


def _pv_candidates(loc, struct, fields, regs0):
    """Drawable base values for a pointer-value location
    ('pv', base_loc, delta): the addresses the formed
    input can place at the pointer's home, in preference
    order (the base-case address first)."""
    base = loc[1]
    if base[0] == "pf":
        fa = _formed_addr_pf(struct, base[1], base[2])
        cands = [fa, 0, ARG_BASE[base[1]]]
        if fa is not None:
            if fa + SUB_SIZE < SCRATCH + 0x10000:
                cands.append(fa + SUB_SIZE)
            if fa - SUB_SIZE >= SUB_BASE:
                cands.append(fa - SUB_SIZE)
        return [c for c in cands if c is not None]
    if base[0] == "pg":
        ga = _formed_addr_pg(struct, base[1])
        return [c for c in (ga, 0, GLOB_BUF) if c is not None]
    return [regs0[base[1]], 0, ARG_BASE[base[1]],
            SPARE[base[1]]]


def _solve_reqs_gi(reqs, struct, fields, regs0):
    """Task GI joint solver: _solve_reqs plus transform
    reqs (a shifted operand's predicate applies to the
    shifted value), pointer-value locations (candidates
    from _pv_candidates), and representability filtering
    (a drawn value the location's width cannot represent
    is not a solution — build_case masks on write)."""
    by_loc = {}
    for r in reqs:
        loc, kind, cc, other, side = r[:5]
        xform = r[5] if len(r) > 5 else None
        by_loc.setdefault(loc, []).append(
            (kind, cc, other, side, xform))
    out = {}
    for loc, rs in by_loc.items():
        if loc[0] == "pv":
            cands = _pv_candidates(loc, struct, fields, regs0)
            # a gate comparing the pointer against a fixed
            # address is drawable too: store exactly that
            # address at the pointer's home (the runner
            # maps the whole scratch window; an address
            # outside every window faults on the original
            # and the case is discarded, never counted)
            for _, _, other, _, _ in rs:
                for x in _cands(other):
                    v = (x - loc[2]) & _M32
                    if v not in cands:
                        cands.append(v)
        else:
            cands = []
            for _, _, other, _, xform in rs:
                src = _invert_cands(xform, other) if xform \
                    else _cands(other)
                for x in src:
                    if x not in cands:
                        cands.append(x)
            base = _base_value(loc, struct, fields, regs0)
            if base is not None and base not in cands:
                cands.append(base)
            if loc[0] in ("f", "g", "n", "R", "A"):
                cands = [x for x in cands
                         if _rep_ok(loc, x, struct, fields)]
            if loc[0] == "S":
                gate = HA_ENTRY.get(("S", loc[1]))
                if gate is not None and \
                        gate[0] == "coupled" and \
                        loc[2] == gate[1][3]:
                    # Task HM item 3: the slot's value is
                    # produced from an entry register —
                    # the only drawable value is the
                    # coupled one (against regs0 here;
                    # _joint_case re-checks against the
                    # final registers and refuses any
                    # draw an ('a',…) override falsifies).
                    # Widths must match the producing
                    # store's; a wider/narrower location
                    # is policed byte-wise by the
                    # _joint_case backstop instead.
                    cands = [_coupled_value(gate, regs0)]

        def sat(x, kind, cc, other, side, xform):
            v = x
            if loc[0] == "pv":
                v = (x + loc[2]) & _M32
            if xform:
                v = _shift_val(xform[0], v, xform[1])
            if side == "lhs":
                return _cond_true(kind, cc, v, other) is True
            return _cond_true(kind, cc, other, v) is True

        val = None
        for x in cands:
            if all(sat(x, *r) for r in rs):
                val = x
                break
        if val is None:
            return None, "joint predicates on one location " \
                "have no common value in the candidate set"
        out[loc] = val
    return out, None


def _block_graph(fn, fn_blocks):
    """Successor edges over the in-span blocks:
    (succ, edge) with edge None (unconditional),
    ('br', addr, cc) a conditional branch under required
    condition cc, ('cbz', addr, want_zero), or
    ('tbb', addr, case_index) a dispatch-table edge."""
    starts = sorted(fn_blocks)
    graph = {s: [] for s in starts}
    for idx, s in enumerate(starts):
        insns = fn_blocks[s]
        last = insns[-1]
        bend = last.address + last.size
        nxt = starts[idx + 1] if idx + 1 < len(starts) and \
            starts[idx + 1] == bend else None
        mn = last.mnemonic.replace(".w", "")
        if last.address in fn.tbb_targets:
            for k, t in enumerate(fn.tbb_targets[last.address]):
                if t in graph:
                    graph[s].append((t, ("tbb", last.address, k)))
            continue
        if last.address in fn.wtab_targets:
            for k, t in enumerate(fn.wtab_targets[last.address]):
                if t in graph:
                    graph[s].append((t, ("tbb", last.address, k)))
            continue
        if gen_band.is_branch(last):
            t = last.operands[-1].imm
            cc = fn.eff_cc.get(last.address, last.cc)
            if cc == 15:
                if t in graph:
                    graph[s].append((t, None))
            else:
                if t in graph:
                    graph[s].append((t, ("br", last.address, cc)))
                if nxt is not None:
                    graph[s].append(
                        (nxt, ("br", last.address, _INV_CC[cc])))
            continue
        if mn in ("cbz", "cbnz"):
            t = last.operands[-1].imm
            if t in graph:
                graph[s].append(
                    (t, ("cbz", last.address, mn == "cbz")))
            if nxt is not None:
                graph[s].append(
                    (nxt, ("cbz", last.address, mn != "cbz")))
            continue
        if mn == "bx" or (gen_band.base_mnemonic(last) == "pop"
                         and gen_band.has_pc(last)):
            continue
        if nxt is not None:
            graph[s].append((nxt, None))
    return graph


def _paths_to(pred, reached, target, maxdepth, maxpaths):
    """Up to maxpaths shortest paths (lists of
    (src, edge, dst)) from any reached block to target,
    walking predecessor edges backwards."""
    found = []

    def dfs(node, depth, acc, seen):
        if len(found) >= maxpaths:
            return
        if acc and node in reached:
            found.append(list(reversed(acc)))
            return
        if depth == 0:
            return
        for (s, e) in pred.get(node, []):
            if s in seen:
                continue
            acc.append((s, e, node))
            seen.add(s)
            dfs(s, depth - 1, acc, seen)
            acc.pop()
            seen.discard(s)

    for d in range(1, maxdepth + 1):
        dfs(target, d, [], {target})
        if found:
            break
    return found


def _joint_case(struct, assignments, regs0, img, gi=False,
                m1v=None):
    """Build the formed case for a solved joint assignment:
    -> (regs, image, pokes, call_model). gi=True (Task GI)
    additionally materialises: ('pv', base, delta) pointer
    values via pointer_overrides (a no-op when the value
    equals the formed base-case address); ('R', tgt,
    callsite, off, w, sgn) callret-object fields via a
    per-(target, callsite) return buffer seeded into the
    image plus a call_model entry; ('poke', addr, width)
    absolute writes (global-array steering). m1v (Task GW
    additive fix): override for the M1 materialisation of
    'r'/'R' locations in THIS build only — the joint loop
    builds the per-target variant (m1v=False, the pre-GW
    semantics) and the per-callsite variant (m1v=True) of
    one assignment set and tries them in that order, so
    M1 widens the search instead of replacing it."""
    M1V = M1 if m1v is None else m1v
    scalar_overrides = {}
    nested_overrides = {}
    null_fields = set()
    regs = list(regs0)
    extra_pokes = {}
    call_model = {}
    pointer_overrides = {}
    rbuf = {}          # (tgt, callsite) -> buffer address
    n_ptr = sum(1 for fv in _fields(struct).values()
                if fv["pointer"])
    rbase = SUB_BASE + n_ptr * SUB_SIZE
    ebuf = {}          # Task HA: entry reg -> buffer addr
    if gi and HA_EXT:
        # entry-pointer buffers sit above the return
        # buffers; allocation order is sorted so addresses
        # are deterministic across draws.
        for key in sorted(assignments, key=str):
            if key[0] == "EP":
                if key[1] not in ebuf:
                    ebuf[key[1]] = SCRATCH + 0xC000 + \
                        len(ebuf) * 0x400
        if ebuf and SCRATCH + 0xC000 + len(ebuf) * 0x400 > \
                SCRATCH + 0x10000:
            return None, None, None, None
    getter_fix = {}
    if gi:
        # Task HM item 3: ('r', tgt) draws against a
        # global-getter body (see _getter_model) are
        # decided from the body, not drawn blindly: a
        # flash-backed getter fixes the return (any
        # other draw refuses the case in the 'r'
        # branch); a RAM-backed getter's draw stands
        # but is materialised as a poke at the global
        # instead of a call-model return, so the real
        # callee — declared to both runners — reads the
        # same bytes the draw intends.
        gdraws = {}
        for key, val in assignments.items():
            if key[0] != "r" or \
                    not isinstance(key[1], int):
                continue
            gm = _getter_model(key[1], img)
            if gm is None:
                continue
            getter_fix[key] = gm
            if gm[0] == "global":
                prev = gdraws.get(gm[1])
                if prev is not None and prev != val:
                    return None, None, None, None
                gdraws[gm[1]] = val
        for key, val in assignments.items():
            if key[0] == "g" and key[1] in gdraws:
                for gk, gv in getter_fix.items():
                    if gv[0] == "global" and \
                            gv[1] == key[1]:
                        mask = (1 << (8 * gv[2])) - 1
                        if (val & mask) != \
                                (gdraws[key[1]] & mask):
                            return None, None, None, None
    for key, val in assignments.items():
        if key[0] == "f":
            scalar_overrides[(key[1], key[2])] = val
        elif key[0] == "g":
            scalar_overrides[("g", key[1])] = val
        elif key[0] == "n":
            nested_overrides[(key[1], key[2], key[3])] = val
        elif key[0] == "a":
            regs[key[1]] = val
        elif key[0] == "null":
            null_fields.add((key[1], key[2]))
        elif key[0] == "gn":
            extra_pokes[key[1]] = b"\x00\x00\x00\x00"
        elif key[0] == "pa":
            regs[key[1]] = 0
        elif key[0] == "r":
            gm = getter_fix.get(key)
            if gm is not None and gm[0] == "global":
                # Task HM item 3: materialise the draw
                # at the getter's global; no call-model
                # entry — the declared callee executes.
                extra_pokes[gm[1]] = \
                    (val & ((1 << (8 * gm[2])) - 1)).to_bytes(
                        gm[2], "little")
            elif gm is not None and val != gm[1]:
                # flash-backed getter: the return is
                # image-fixed; any other draw is
                # unrealisable.
                return None, None, None, None
            elif M1V and len(key) > 2 and key[2] is not None:
                # Task GW: steer this callsite's return
                # only; a conflicting spec for the same
                # site in one draw is unsolvable.
                sk = f"site:0x{key[2]:08x}"
                if sk in call_model and \
                        call_model[sk] != [val]:
                    return None, None, None, None
                call_model[sk] = [val]
            else:
                cm_key = key[1] if key[1] is not None \
                    else "indirect"
                call_model[cm_key] = [val]
        elif gi and key[0] == "pv":
            base = key[1]
            if base[0] == "pf":
                pointer_overrides[(base[1], base[2])] = val
            elif base[0] == "pg":
                pointer_overrides[("g", base[1])] = val
            else:
                regs[base[1]] = val
        elif gi and key[0] == "R":
            # Without M1, call_model is keyed by target
            # only, so all callsites of one target share
            # one return buffer; a field seeded twice with
            # different values is an unsolvable draw
            # (sentinel). With M1 (Task GW), the buffer is
            # per (target, callsite) and the model entry
            # sits under the callsite's "site:" key, so
            # callsites of one target may hold different
            # object fields in one draw; the sentinel then
            # only fires within one callsite's buffer.
            site = key[2] if M1V else None
            rk = (key[1], site) if site is not None \
                else key[1]
            if rk not in rbuf:
                rbuf[rk] = rbase + len(rbuf) * 0x400
            seeds = extra_pokes.setdefault("__rseed__", {})
            sk = (rbuf[rk] + key[3], key[4])
            if sk in seeds and seeds[sk] != val:
                return None, None, None, None
            seeds[sk] = val
            if site is not None:
                sk2 = f"site:0x{site:08x}"
                if sk2 in call_model and \
                        call_model[sk2] != [rbuf[rk]]:
                    return None, None, None, None
                call_model[sk2] = [rbuf[rk]]
            else:
                cm_key = key[1] if key[1] is not None \
                    else "indirect"
                call_model[cm_key] = [rbuf[rk]]
        elif gi and key[0] == "poke":
            extra_pokes[key[1]] = \
                (val & ((1 << (8 * key[2])) - 1)).to_bytes(
                    key[2], "little")
        elif gi and HA_EXT and key[0] == "E":
            # Task HA: entry register value. Refused when
            # the production table does not cover the
            # register, covers it as a constant (constants
            # are fixed operands, never drawn), or covers
            # it as a set the draw falls outside; also
            # refused when an entry-pointer field in the
            # same draw claims the register for its buffer.
            gate = HA_ENTRY.get(("E", key[1]))
            if gate is None or gate[0] == "const":
                return None, None, None, None
            if gate[0] == "set" and val not in gate[1]:
                return None, None, None, None
            if key[1] in ebuf and ebuf[key[1]] != val:
                return None, None, None, None
            regs[int(key[1][1:])] = val
        elif gi and HA_EXT and key[0] == "EP":
            # Task HA: field of the object an entry
            # register points at. The register is claimed
            # for the formed buffer; the field is seeded
            # through the same __rseed__ channel as the
            # callret-object fields.
            gate = HA_ENTRY.get(("E", key[1]))
            if gate is None or gate[0] != "ptr":
                return None, None, None, None
            regs[int(key[1][1:])] = ebuf[key[1]]
            seeds = extra_pokes.setdefault("__rseed__", {})
            sk = (ebuf[key[1]] + key[2], key[3])
            if sk in seeds and seeds[sk] != val:
                return None, None, None, None
            seeds[sk] = val
        elif gi and HA_EXT and key[0] == "S":
            # Task HA: incoming stack argument, seeded as
            # an absolute poke at the runner's entry sp.
            # (Task HM item 2: run_case aligns the
            # candidate's frame base to that entry sp
            # via cand_sp_shift for S-carrying cases.)
            gate = HA_ENTRY.get(("S", key[1]))
            if gate is None or gate[0] == "const":
                return None, None, None, None
            if gate[0] == "set" and val not in gate[1]:
                return None, None, None, None
            extra_pokes[STACK_ENTRY_SP + key[1]] = \
                (val & ((1 << (8 * key[2])) - 1)).to_bytes(
                    key[2], "little")
    if gi and HA_EXT:
        # Task HM item 3 backstop: a coupled S draw must
        # equal the value the FINAL entry registers
        # produce (an ('a',…) override applied after the
        # solver saw regs0 can falsify the solver's
        # restriction). Byte-wise over the overlap of
        # the location's width and the producing
        # store's width.
        for key, val in assignments.items():
            if key[0] != "S":
                continue
            gate = HA_ENTRY.get(("S", key[1]))
            if gate is None or gate[0] != "coupled":
                continue
            forced = _coupled_value(gate, regs)
            sw = gate[1][3]
            n = min(key[2], sw)
            fb = forced.to_bytes(sw, "little")
            db = (val & _M32).to_bytes(4, "little")
            if db[:n] != fb[:n]:
                return None, None, None, None
    if gi and rbase + len(rbuf) * 0x400 > SCRATCH + 0x10000:
        return None, None, None, None
    if gi and HA_EXT and ebuf and \
            rbase + len(rbuf) * 0x400 > SCRATCH + 0xC000:
        return None, None, None, None
    image, pokes = build_case(struct, "count2", PROFILES[2][1],
                              img, null_fields=null_fields,
                              scalar_overrides=scalar_overrides
                              or None,
                              nested_overrides=nested_overrides
                              or None,
                              pointer_overrides=pointer_overrides
                              or None)
    pokes = dict(pokes)
    seeds = extra_pokes.pop("__rseed__", None)
    pokes.update(extra_pokes)
    if gi and CURRENT_FN is not None:
        # Task HM item 3 (undrawn getters): a joint case
        # whose path calls a global getter WITHOUT
        # drawing its return leaves the two sides
        # executing different semantics — the original
        # runs the getter body (reading the case's
        # seeded RAM byte), the candidate's call is
        # abstracted to a default. Complete the model
        # from the body: pin the getter's global in the
        # case (the case's own poked value when it has
        # one, else 0) and model the return as exactly
        # what the getter reads there, for both sides.
        drawn_r = {key[1] for key in assignments
                   if key[0] == "r"}
        caddr, csize = CURRENT_FN
        corig = img[caddr - FLASH: caddr - FLASH + csize]
        for tgt in _callees_for(corig, caddr):
            if tgt in drawn_r or tgt in call_model:
                continue
            gm = _getter_model(tgt, img)
            if gm is None or gm[0] != "global":
                continue
            _, gaddr, gw = gm
            pv = None
            for pa, pb in pokes.items():
                if pa <= gaddr < pa + len(pb):
                    pv = int.from_bytes(
                        pb[gaddr - pa: gaddr - pa + gw],
                        "little")
                    break
            if pv is None:
                pokes[gaddr] = (0).to_bytes(gw, "little")
                pv = 0
            call_model[tgt] = [pv]
    if seeds:
        img2 = bytearray(image)
        for (a, w), v in seeds.items():
            img2[a - SCRATCH: a - SCRATCH + w] = \
                (v & ((1 << (8 * w)) - 1)).to_bytes(
                    w, "little")
        image = bytes(img2)
    return regs, image, pokes, (call_model or None)


def _loc_str(key):
    if key[0] == "f":
        return f"fld{key[1]}:{key[2]}"
    if key[0] == "g":
        return f"glob{key[1]:#x}"
    if key[0] == "n":
        return f"nest{key[1]}:{key[2]}:{key[3]}"
    if key[0] == "a":
        return f"arg{key[1]}"
    if key[0] == "null":
        return f"null{key[1]}:{key[2]}"
    if key[0] == "gn":
        return f"gnull{key[1]:#x}"
    if key[0] == "pa":
        return f"ptrarg{key[1]}=NULL"
    if key[0] == "r":
        if len(key) > 2 and key[2] is not None:
            # Task GW (M1): per-callsite return location.
            return f"ret{key[1]:#x}@{key[2]:#x}" \
                if key[1] is not None else \
                f"ret-ind@{key[2]:#x}"
        return f"ret{key[1]:#x}" if key[1] is not None \
            else "ret-indirect"
    if key[0] == "pv":
        b = key[1]
        if b[0] == "pf":
            bn = f"fld{b[1]}:{b[2]}"
        elif b[0] == "pg":
            bn = f"glob{b[1]:#x}"
        else:
            bn = f"arg{b[1]}"
        return f"ptr({bn})+{key[2]}"
    if key[0] == "R":
        return f"retobj{key[1]:#x}@{key[2]:#x}+{key[3]}" \
            if key[1] is not None else \
            f"retobj-ind@{key[2]:#x}+{key[3]}"
    if key[0] == "A":
        return f"garr{key[1]:#x}[arg{key[2]}*{key[3]}]+{key[4]}"
    if key[0] == "poke":
        return f"poke{key[1]:#x}:{key[2]}"
    if key[0] == "E":
        return f"entry{key[1]}"
    if key[0] == "EP":
        return f"entryobj{key[1]}+{key[2]}"
    if key[0] == "S":
        return f"stackarg+{key[1]:#x}"
    return str(key)


def adjudicate(addr_s, prior, img, md):
    addr = int(addr_s, 16)
    led = json.loads((DECOMP / "ledger.json").read_text())
    size = led[addr_s]["size"]
    sc = prior.get("size_correction")
    if sc:
        size = sc.get("adjudicated_span") or size
    global CURRENT_FN
    CURRENT_FN = (addr, size)
    orig = img[addr - FLASH: addr - FLASH + size]
    src = DECOMP / prior["probe_source"]
    cname, opt = prior["probe_semantic_build"].split("@")
    cfg = dict(cprobe.COMPILERS[cname])
    cfg["extra"] = list(cfg.get("extra", [])) + \
        ["-include", str(HERE / "ghidra_types.h")] + \
        list(BUILD_EXTRA_FLAGS)
    symbol = f"fn_{addr:08x}"
    cand = compile_candidate(cfg, src, opt, symbol, addr, size,
                             f"ft_{symbol}_{cname}")
    struct = derive(addr, size, img)
    fn = None
    span_growth = 0
    for growth in (0, 64, 256, 512, 1024, 2048, 4096):
        try:
            fn = gen_band.Func(addr, size + growth, md)
            span_growth = growth
            break
        except Exception:
            continue
    if fn is None:
        raise RuntimeError("gen_band.Func failed at all span growths")
    # blocks are counted only inside the adjudicated span;
    # span growth exists solely so tbb/tbh table bytes past
    # the span do not abort the Func construction
    fn_blocks = {b: blk for b, blk in fn.blocks.items()
                 if b < addr + size}
    total_blocks = len(fn_blocks)
    regs0 = base_regs(struct)
    fields = _fields(struct)

    cases = []        # {name, regs, image, pokes}
    for name, prof in PROFILES:
        image, pokes = build_case(struct, name, prof, img)
        cases.append({"name": name, "regs": list(regs0),
                      "image": image, "pokes": pokes})
    ptr_fields = [(a, o) for (a, o), v in fields.items()
                  if v["pointer"]]
    if ptr_fields:
        image, pokes = build_case(struct, "count2", PROFILES[2][1],
                                  img, null_fields={ptr_fields[0]})
        cases.append({"name": "null-first-ptr", "regs": list(regs0),
                      "image": image, "pokes": pokes})
    image, pokes = build_case(struct, "count2", PROFILES[2][1], img,
                              str_variant=True)
    cases.append({"name": "string", "regs": list(regs0),
                  "image": image, "pokes": pokes})
    # scalar-arg sweep variants (args with no pointer accesses)
    ptr_args = {a for (a, _) in fields} | \
        {int(k) for k in struct["args"]}
    sweep_vals = scalar_arg_values(struct, img)
    for k in range(4):
        if k in ptr_args:
            continue
        for v in sweep_vals[:24]:
            r = list(regs0)
            r[k] = v
            image, pokes = build_case(struct, "count2",
                                      PROFILES[2][1], img)
            cases.append({"name": f"arg{k}={v:#x}", "regs": r,
                          "image": image, "pokes": pokes})
    # Task HT: directed entry-register cases (declared
    # per record in DIRECTED_REGS; absent = none added).
    for dname, dregs in DIRECTED_REGS.get(addr, []):
        r = list(regs0)
        r[0:4] = dregs
        image, pokes = build_case(struct, "count2",
                                  PROFILES[2][1], img)
        cases.append({"name": dname, "regs": r,
                      "image": image, "pokes": pokes})

    hit = set()
    results = []
    comparable = 0
    fail_detail = None
    nonreturn_detail = None

    def run_all(case_list, cap, tag, start_idx):
        nonlocal comparable, fail_detail, nonreturn_detail
        outcomes = _run_cases(orig, cand, addr, case_list, cap,
                              start_idx)
        for i, cs in enumerate(case_list):
            idx = start_idx + i
            st, detail = outcomes[i]
            results.append({"case": cs["name"] + tag,
                            "status": st, "detail": detail})
            if st == "pass":
                comparable += 1
                vb._run_cov(orig, addr, cs["regs"], cs["image"],
                            idx, False, hit,
                            lo=UNIT_LO_RECORDS.get(addr))
            elif st == "fail" and fail_detail is None:
                fail_detail = f"case {cs['name']}{tag}: {detail}"
            elif st == "nonreturn" and nonreturn_detail is None:
                nonreturn_detail = \
                    f"case {cs['name']}{tag}: {detail}"

    run_all(cases, 40000, "", 1000)
    if comparable == 0 and fail_detail is None:
        # high-cap retry of the whole set (slow formed walks)
        run_all(cases, 300000, "@300k", 5000)
    if nonreturn_detail is not None and fail_detail is None:
        # candidate nonreturn at base cap: retry those cases
        # at the raised cap before calling it a divergence
        nr = [r for r in results if r["status"] == "nonreturn"]
        still = 0
        for j, r in enumerate(nr):
            cs = cases[j] if j < len(cases) else None
            if cs is None:
                continue
            st, detail = run_case(orig, cand, addr, cs["regs"],
                                  cs["image"], cs["pokes"],
                                  9000 + j, cap=300000)
            if st == "nonreturn":
                still += 1
        if still:
            fail_detail = (f"candidate did not return at cap "
                           f"300000 where the original completed "
                           f"({still} case(s); first: "
                           f"{nonreturn_detail})")

    def covered_now():
        cov = []
        for baddr, blk in sorted(fn_blocks.items()):
            bend = blk[-1].address + blk[-1].size
            if any(baddr <= h < bend for h in hit):
                cov.append(baddr)
        return cov

    covered = covered_now()
    steered = 0
    if comparable and fail_detail is None and \
            len(covered) < total_blocks:
        tries = []
        for (a, off), fv in sorted(fields.items()):
            if fv["pointer"]:
                tries.append(("null", (a, off), None))
            elif fv["scalar"]:
                for v in (0, 1, 3, 5, 8, 16, 32):
                    tries.append(("scalar", (a, off), v))
        for gkey, gv in sorted(struct["globals"].items()):
            if not gv["pointer"] and gv["scalar"]:
                for v in (0, 1, 2, 3, 4, 5, 6, 8, 16):
                    tries.append(("gscalar", int(gkey, 16), v))
        for ti, (kind, key, val) in enumerate(tries):
            if len(covered) >= total_blocks:
                break
            if kind == "null":
                image, pokes = build_case(
                    struct, "count2", PROFILES[2][1], img,
                    null_fields={key})
                cs = {"name": f"steer-null{key}", "regs": list(regs0),
                      "image": image, "pokes": pokes}
            elif kind == "scalar":
                image, pokes = build_case(
                    struct, "count2", PROFILES[2][1], img,
                    scalar_overrides={key: val})
                cs = {"name": f"steer-scalar{key}={val}",
                      "regs": list(regs0), "image": image,
                      "pokes": pokes}
            else:
                image, pokes = build_case(
                    struct, "count2", PROFILES[2][1], img,
                    scalar_overrides={("g", key): val})
                cs = {"name": f"steer-gscalar{key:#x}={val}",
                      "regs": list(regs0), "image": image,
                      "pokes": pokes}
            st, detail = run_case(orig, cand, addr, cs["regs"],
                                  cs["image"], cs["pokes"],
                                  7000 + ti)
            steered += 1
            results.append({"case": cs["name"], "status": st,
                            "detail": detail})
            if st == "fail":
                fail_detail = f"steering {cs['name']}: {detail}"
                break
            if st == "nonreturn":
                st2, detail2 = run_case(orig, cand, addr, cs["regs"],
                                        cs["image"], cs["pokes"],
                                        7000 + ti, cap=300000)
                if st2 == "nonreturn":
                    fail_detail = (f"steering {cs['name']}: "
                                   f"candidate did not return at "
                                   f"cap 300000")
                    break
                st = st2
            if st == "pass":
                comparable += 1
                vb._run_cov(orig, addr, cs["regs"], cs["image"],
                            7000 + ti, False, hit,
                            lo=UNIT_LO_RECORDS.get(addr))
                covered = covered_now()
    joint_tries = 0
    joint_diag = {}
    if JOINT_STEERING and comparable and fail_detail is None and \
            len(covered) < total_blocks:
        sites = []
        derive(addr, size, img, sites=sites)
        graph = _block_graph(fn, fn_blocks)
        pred = {}
        for s, outs in graph.items():
            for (t, e) in outs:
                pred.setdefault(t, []).append((s, e))
        site_by_addr = {s["at"]: s for s in sites}

        def gov_site(block_start, branch_addr):
            cand = [s for s in sites
                    if block_start <= s["at"] < branch_addr]
            return cand[-1] if cand else None

        def edge_req(src, e):
            """-> (direct, reqs, reason) for one graph edge."""
            if e is None:
                return {}, [], None
            if e[0] == "br":
                site = gov_site(src, e[1])
                if site is None:
                    return None, None, "no flag-setting site " \
                        "governs the gate branch"
                return _solve_site(site, e[2], struct, fields,
                                   regs0)
            if e[0] == "cbz":
                site = site_by_addr.get(e[1])
                if site is None:
                    return None, None, "no compare site at " \
                        "the gate branch"
                return _solve_site(
                    dict(site, kind="cmp", rhs=("imm", 0)),
                    1 if e[2] else 2, struct, fields, regs0)
            if e[0] == "tbb":
                site = site_by_addr.get(e[1])
                if site is None or site["kind"] != "tbb":
                    return None, None, "no dispatch-index site"
                return _solve_site(
                    dict(site, kind="cmp", rhs=("imm", e[2])),
                    1, struct, fields, regs0)
            return None, None, f"unknown edge {e[0]}"

        seen_specs = set()
        attempted = {}
        while len(covered) < total_blocks and \
                joint_tries < JOINT_BUDGET and \
                fail_detail is None:
            progressed = False
            for B in [b for b in sorted(fn_blocks)
                      if b not in covered]:
                if joint_tries >= JOINT_BUDGET or \
                        fail_detail is not None:
                    break
                paths = _paths_to(pred, {addr}, B,
                                  JOINT_MAX_DEPTH, 3)
                if not paths:
                    attempted[B] = ("no path of <= "
                                    f"{JOINT_MAX_DEPTH} edges "
                                    "from the entry block")
                    continue
                for path in paths:
                    direct = {}
                    reqs = []
                    reason = None
                    for (src, e, dst) in path:
                        d2, r2, rsn = edge_req(src, e)
                        if d2 is None:
                            reason = rsn
                            break
                        for k2, v2 in d2.items():
                            if k2 in direct and \
                                    direct[k2] != v2:
                                reason = "path constraints " \
                                    "conflict on one location"
                                break
                            direct[k2] = v2
                        if reason:
                            break
                        reqs.extend(r2)
                    if reason:
                        attempted[B] = reason
                        continue
                    solved, rsn = _solve_reqs(reqs, struct,
                                              fields, regs0)
                    if solved is None:
                        attempted[B] = rsn
                        continue
                    assignments = dict(direct)
                    conflict = False
                    for k2, v2 in solved.items():
                        if k2 in assignments and \
                                assignments[k2] != v2:
                            conflict = True
                            break
                        assignments[k2] = v2
                    if conflict:
                        attempted[B] = "path constraints " \
                            "conflict on one location"
                        continue
                    key = frozenset(assignments.items())
                    if key in seen_specs:
                        attempted.setdefault(
                            B, "joint assignment already drawn")
                        continue
                    seen_specs.add(key)
                    # Task GW additive M1: build the
                    # per-target variant first (the pre-GW
                    # materialisation — verdicts for draws
                    # it wins are unchanged), then, when the
                    # draw carries callee-return locations
                    # and M1 is on, the per-callsite variant
                    # as a second attempt on the same
                    # assignment set. A fail on either
                    # variant is a drawn case diverging
                    # (record FAIL, as any steering fail);
                    # the site variant is only reached when
                    # the target variant did not pass-and-hit.
                    variants = [_joint_case(struct, assignments,
                                            regs0, img, m1v=False)]
                    if M1 and any(k2[0] in ("r", "R")
                                  for k2 in assignments):
                        variants.append(_joint_case(
                            struct, assignments, regs0, img,
                            m1v=True))
                    parts = []
                    for k2, v2 in sorted(
                            assignments.items(),
                            key=lambda kv: str(kv[0])):
                        if k2[0] in ("null", "gn", "pa"):
                            parts.append(_loc_str(k2))
                        else:
                            parts.append(f"{_loc_str(k2)}={v2:#x}")
                    name = f"joint@{B:08x}:" + ",".join(parts)
                    hit_b = False
                    passed_any = False
                    for vi, (regs_j, image_j, pokes_j,
                             cm_j) in enumerate(variants):
                        if regs_j is None:
                            continue
                        vname = name if vi == 0 else \
                            name + " [per-callsite]"
                        idx_j = 20000 + joint_tries
                        st, detail = run_case(
                            orig, cand, addr, regs_j, image_j,
                            pokes_j, idx_j, call_model=cm_j)
                        joint_tries += 1
                        entry = {"case": vname, "status": st,
                                 "detail": detail, "joint": True,
                                 "target": f"0x{B:08x}",
                                 "assignments": {
                                     _loc_str(k2): (
                                         "NULL" if k2[0] in
                                         ("null", "gn", "pa")
                                         else f"{v2:#x}")
                                     for k2, v2 in
                                     assignments.items()}}
                        results.append(entry)
                        if st == "fail":
                            fail_detail = (
                                f"joint steering {vname}: "
                                f"{detail}")
                            break
                        if st == "nonreturn":
                            st2, detail2 = run_case(
                                orig, cand, addr, regs_j,
                                image_j, pokes_j, idx_j,
                                cap=300000, call_model=cm_j)
                            if st2 == "nonreturn":
                                fail_detail = (
                                    f"joint steering {vname}: "
                                    f"candidate did not return "
                                    f"at cap 300000")
                                break
                            st = st2
                            entry["status"] = st
                        if st == "pass":
                            passed_any = True
                            comparable += 1
                            vb._run_cov(orig, addr, regs_j,
                                        image_j, idx_j, False,
                                        hit, pokes=pokes_j,
                                        call_model=cm_j,
                                        lo=UNIT_LO_RECORDS.get(addr))
                            covered = covered_now()
                            progressed = True
                            if B in covered:
                                hit_b = True
                                break
                            attempted[B] = \
                                "joint case satisfied its " \
                                "derived predicates and " \
                                "passed, but the target block " \
                                "was not entered — a further " \
                                "condition on the path is " \
                                "not modelled"
                        else:
                            attempted[B] = \
                                "joint assignment drawn but " \
                                "the original does not " \
                                "complete on it (not " \
                                "completable under the full " \
                                "contract)"
                    if fail_detail is not None or passed_any:
                        break
            if not progressed:
                break
        for b in sorted(fn_blocks):
            if b not in covered:
                joint_diag[f"0x{b:08x}"] = attempted.get(
                    b, "joint case budget exhausted"
                    if joint_tries >= JOINT_BUDGET else
                    "no joint case drawn")
    uncovered = [f"0x{baddr:08x}" for baddr, blk in
                 sorted(fn_blocks.items()) if baddr not in covered]
    return {"address": addr_s, "size": size,
            "coverage_span_growth": span_growth,
            "structure": struct, "cases": results,
            "comparable": comparable, "fail_detail": fail_detail,
            "blocks_total": total_blocks,
            "blocks_covered": len(covered),
            "blocks_uncovered": uncovered,
            "steering_tries": steered,
            "joint_tries": joint_tries, "joint_diag": joint_diag,
            "symbol": symbol}


HEADER = """/*
 * app_fn_{addr:08X} -- S865 stock function at 0x{addr:08X}.
 *
 * C conversion (Task FT, 2026-12-20) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner, formed-input cases, fresh
 * Task FT run, 2026-12-20): the seeded flat-fill corpora
 * produced no comparable case for this record in its band
 * (the original faults / never returns on flat inputs).
 * Formed-input generation (tools/ft_formed.py): the input
 * structure was derived from the function's own instruction
 * stream ({structure_summary}); pointer arguments were
 * seeded with self-consistent formed buffers (pointer
 * fields at formed sub-buffers, scalar/count fields at
 * small profile values, counts matching touched extents,
 * global state fields seeded by absolute pokes where the
 * function's contract reads them). {comparable} formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage {covered}/{total} (full).
 * Candidate generated locally by tools/gen_band.py (sim
 * backend); source of record for the proof is
 * {probe_source}.
 */
"""


def stage(addr_s, raw, prior):
    addr = int(addr_s, 16)
    src = DECOMP / prior["probe_source"]
    body = src.read_text()
    if body.startswith("/*"):
        body = body[body.index("*/") + 2:].lstrip("\n")
    flds = raw["structure"]["fields"]
    summary = (f"{raw['structure']['n_accesses']} pointer-arg "
               f"accesses, {len(flds)} arg fields, "
               f"{len(raw['structure']['globals'])} global fields")
    header = HEADER.format(
        addr=addr, structure_summary=summary,
        comparable=raw["comparable"],
        covered=raw["blocks_covered"], total=raw["blocks_total"],
        probe_source=prior["probe_source"])
    out_dir = DECOMP / "src" / "app" / f"{addr >> 16:04x}"
    out_dir.mkdir(parents=True, exist_ok=True)
    out_path = out_dir / f"app_fn_{addr:08x}.c"
    out_path.write_text(header + body)
    return str(out_path.relative_to(DECOMP))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--addrs", default=None)
    ap.add_argument("--out", default="adjudication-ft-raw.json")
    args = ap.parse_args()
    pop = json.loads((HERE.parent / "population-fs-band4-formed.json")
                     .read_text())["functions"]
    addrs = [f["address"] for f in pop]
    fs = json.loads((HERE.parent / "adjudication-fs.json").read_text())
    addrs += [a for a, e in fs.items()
              if "no-comparable" in (e.get("verdict") or "")]
    priors = {}
    for f in ("adjudication-fq.json", "adjudication-fr.json",
              "adjudication-fs.json"):
        d = json.loads((HERE.parent / f).read_text())
        for a in addrs:
            if a in d:
                priors[a] = d[a]
    only = None
    if args.addrs:
        only = set(args.addrs.split(","))
    outp = HERE.parent / args.out
    raw = {}
    if outp.exists():
        raw = json.loads(outp.read_text())
    img = IMAGE.read_bytes()
    for addr_s in sorted(set(addrs)):
        if only is not None and addr_s not in only:
            continue
        if addr_s in raw:
            continue
        try:
            rec = adjudicate(addr_s, priors[addr_s], img, MD)
        except Exception as e:
            rec = {"address": addr_s,
                   "error": f"{type(e).__name__}: {e}"}
        raw[addr_s] = rec
        st = ("ERR " + rec["error"][:70] if "error" in rec else
              f"comparable={rec['comparable']} "
              f"cov={rec['blocks_covered']}/{rec['blocks_total']} "
              f"fail={rec['fail_detail']}")
        print(f"{addr_s}: {st}", flush=True)
        outp.write_text(json.dumps(raw, indent=1))
    print(f"done: {len(raw)} records")


if __name__ == "__main__":
    main()
