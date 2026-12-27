#!/usr/bin/env python3
"""ha_produce — Task HA production analysis (RESULTS-HA
§4): for one census record, compute the HA_ENTRY table
ft_formed consults — which entry registers and stack
slots have a PRODUCING PATH in the image, and of what
kind. The sweep proposes locations; this analysis
disposes. A value with no producing path is not formed.

Production rules (depth 1):

- Callers of the target = ledger `calls` inversion union
  oracle `ext_calls` inversion, each caller VERIFIED by
  an actual bl/blx to the target inside its extent
  (oracle span, else ledger size). No verified caller ->
  no entry/stack production.
- Entry registers r4-r12: a light linear tracker over
  each caller values the register at each call site.
  Kinds, aggregated over all verified call sites:
  const v (same constant everywhere) -> ("const", v);
  differing constants -> ("set", frozenset); any
  environment-derived value (the caller's argument, a
  field or global load, a callee return, the caller's
  own entry register, its stack buffer) -> ("free",
  path); pointer-custody production (an argument passed
  through, a callee-returned object, a load through the
  caller's own entry pointer, a stack-buffer address)
  -> ("ptr", path). The path names caller, call site and
  producing form.
- Stack arguments (entry offset >= 0): produced when a
  verified caller stores to that entry-relative slot
  before the call (its outgoing-argument area, mapped
  through the caller's sp delta at the call). Kinds as
  above from the stored value.
- Callee-written stack slots (entry offset < 0): the
  target passes a stack-buffer pointer to a callee; the
  slot is produced when (a) the callee's own stream
  stores through that argument pointer at exactly the
  slot's offset from the buffer base, and (b) the call
  dominates every load of the slot in the target
  (block-graph dominators). Kinds from the callee's
  stored value.
- Depth-2 callee stores (Task HB): the depth-1 callee
  forwards the buffer pointer to a sub-callee, whose
  own stream stores through it. The guard set mirrors
  depth 1 exactly — no more, no less: (a) the
  forwarding call is a real bl/blx in the depth-1
  callee and the pointer's offset at that call is
  PATH-EXACT (meet-over-paths over the callee's block
  graph: every reaching path agrees on the offset, any
  other writer voids it); (b) the sub-callee's store
  is evidenced by the same linear `track` as depth 1;
  (c) the depth-1 guards (outer-call dominance over
  the target's loads) hold unchanged. Depth 1 does not
  require the callee's store to dominate the callee's
  returns, so depth 2 does not require the forwarding
  call to dominate the depth-1 callee's returns
  either: production claims a realisable post-call
  content, as at depth 1.
- Depth 3 (Task HB, fall-out): where the depth-2
  function forwards AGAIN through a direct call, the
  same chase recurses one more hop — identical guards
  per hop, the full hop chain named in the path
  string. It fell out of the depth-2 code as the same
  loop, so it is built; a fourth hop is not. Chains
  that end in indirect dispatch (a tail call through
  a loaded pointer) still refuse: no static hop can
  evidence them, and that refusal is the soundness
  rule working, not a missing hop.
- Frame guard: every sp-modifying instruction before a
  stackin load must lie in the prologue (the maximal
  prefix with no conditional branch and no branch
  target past the entry); otherwise the linear sp delta
  is not path-true and ALL stack production is refused
  for the record.
- Pop pairing: a pop/ldm-restored register keeps its
  entry production only when the slot it restores from
  was last written by the prologue push of that same
  register (or by a store of the register's own entry
  value). Failures are returned as exclusions.

Returns (table, paths, excluded): table maps
("E", reg) / ("S", eoff) -> (kind, value-or-None);
paths maps the same keys to the producing-path string;
excluded is a set of registers whose entry production
the pairing check voided.
"""
import json
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))

import cprobe  # noqa: E402
import ft_formed as ft  # noqa: E402
import gen_band  # noqa: E402

from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS  # noqa: E402
from capstone.arm import ARM_OP_REG, ARM_OP_IMM, ARM_OP_MEM  # noqa: E402

MD = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
MD.detail = True

CW = DECOMP / "cwork"
FLASH = ft.FLASH
LOAD_MN = {"ldr", "ldrb", "ldrh", "ldrsb", "ldrsh",
           "ldrd", "vldr"}
STORE_MN = {"str", "strb", "strh", "strd", "vstr"}
MOV_MN = {"mov", "movs", "movw", "mvn", "mvns"}

_LEDGER = None
_ORACLE = None


def _ledger():
    global _LEDGER
    if _LEDGER is None:
        _LEDGER = json.loads((DECOMP / "ledger.json")
                             .read_text())
    return _LEDGER


def _oracle():
    global _ORACLE
    if _ORACLE is None:
        _ORACLE = json.loads(
            (CW / "extent-oracle-gz.json").read_text())[
                "extents"]
    return _ORACLE


def extent_of(addr):
    o = _oracle().get(f"0x{addr:08x}")
    if o and o.get("span"):
        return o["span"]
    row = _ledger().get(f"0x{addr:08x}")
    return row["size"] if row else 0


def disasm(addr, size, img):
    code = img[addr - FLASH: addr - FLASH + size]
    return list(MD.disasm(code, addr))


def base_mn(ins):
    return ins.mnemonic.split(".")[0]


def reg_of(ins, op):
    return ins.reg_name(op.reg)


def call_sites(caller, size, target, img):
    out = []
    for ins in disasm(caller, size, img):
        if base_mn(ins) in ("bl", "blx") and ins.operands \
                and ins.operands[0].type == ARM_OP_IMM and \
                (ins.operands[0].imm & ~1) == target:
            out.append(ins.address)
    return out


def verified_callers(target, img):
    """-> {caller_addr: [call site addrs]}"""
    cand = set()
    for a, row in _ledger().items():
        if target in (row.get("calls") or []):
            cand.add(int(a, 16))
    for a, o in _oracle().items():
        if target in (o.get("ext_calls") or []):
            cand.add(int(a, 16))
    out = {}
    for c in sorted(cand):
        sz = extent_of(c)
        if not sz:
            continue
        sites = call_sites(c, sz, target, img)
        if sites:
            out[c] = sites
    return out


# ------------------------------------------------------------
# reduced linear tracker. A tracked value is (cat, val,
# desc): cat "const" (val = the constant), "env"
# (environment-derived scalar), "ptr" (pointer custody),
# "spaddr" (val = entry-relative offset), "none".
# ------------------------------------------------------------

def _pool_word(ins, img):
    disp = ins.operands[-1].mem.disp \
        if ins.operands and \
        ins.operands[-1].type == ARM_OP_MEM else 0
    pool = ((ins.address + 4) & ~3) + disp
    if FLASH <= pool < FLASH + len(img):
        return int.from_bytes(img[pool - FLASH:
                                  pool - FLASH + 4], "little")
    return None


def track(insns, img, want_sites=(), want_stores=False):
    """Linear provenance tracker (reduced algebra).
    Returns (at_site, stores): at_site maps each wanted
    call-site address to (regs snapshot, outgoing stack
    stores {target_eoff: (cat, val, desc)}, sp delta);
    stores (want_stores) maps (argk, disp) -> (cat, val,
    desc) for stores through argument pointers."""
    prov = {f"r{i}": ("ptr", None, f"arg{i}")
            for i in range(4)}
    prov.update({f"r{i}": ("ptr", None, f"entry r{i}")
                 for i in range(4, 13)})
    prov["lr"] = ("none", None, "lr")
    slots = {}          # disp -> tracked value
    outgoing = {}       # entry-rel offset -> tracked value
    delta = 0
    at_site = {}
    stores = {}
    want = set(want_sites)
    for ins in insns:
        mn = base_mn(ins)
        ops = ins.operands
        if ins.address in want:
            at_site[ins.address] = (dict(prov),
                                    dict(outgoing), delta)
        # sp delta maintenance
        if mn == "push":
            delta -= 4 * len([o for o in ops
                              if o.type == ARM_OP_REG])
        elif mn == "pop":
            delta += 4 * len([o for o in ops
                              if o.type == ARM_OP_REG])
        elif mn in ("add", "adds", "addw", "sub", "subs",
                    "subw") and len(ops) >= 2 and \
                ops[0].type == ARM_OP_REG and \
                reg_of(ins, ops[0]) == "sp":
            imm = None
            if len(ops) >= 3 and \
                    ops[1].type == ARM_OP_REG and \
                    reg_of(ins, ops[1]) == "sp" and \
                    ops[2].type == ARM_OP_IMM:
                imm = ops[2].imm
            elif ops[1].type == ARM_OP_IMM:
                imm = ops[1].imm
            if imm is not None:
                delta += imm if mn.startswith("add") \
                    else -imm
        mem = None
        for o in ops:
            if o.type == ARM_OP_MEM:
                mem = o
                break
        if mem is not None and mem.mem.base != 0:
            bname = ins.reg_name(mem.mem.base)
            disp = mem.mem.disp
            is_load = mn in LOAD_MN
            dst = reg_of(ins, ops[0]) if ops and \
                ops[0].type == ARM_OP_REG else None
            bp = prov.get(bname)
            if bname == "sp":
                if is_load and dst:
                    prov[dst] = slots.get(
                        disp, ("env", None,
                               "stack-unwritten"))
                elif not is_load and dst:
                    v = prov.get(dst, ("none", None, "?"))
                    slots[disp] = v
                    if disp + delta >= 0:
                        outgoing[disp + delta] = v
                continue
            if bname == "pc" and is_load and dst:
                w = _pool_word(ins, img)
                prov[dst] = ("const", w, "pool") if \
                    w is not None else ("none", None, "?")
                continue
            if is_load and dst:
                if bp is None:
                    prov[dst] = ("none", None, "?")
                elif bp[0] == "const" and bp[1] is not None:
                    a = (bp[1] + disp) & 0xFFFFFFFF
                    if ft._in_ram(a):
                        prov[dst] = ("env", None,
                                     f"gld {a:#x}")
                    elif FLASH <= a < FLASH + len(img):
                        v = int.from_bytes(
                            img[a - FLASH: a - FLASH + 4],
                            "little")
                        prov[dst] = ("const", v, "flash")
                    else:
                        prov[dst] = ("env", None, "mmio")
                elif bp[0] == "spaddr":
                    prov[dst] = ("env", None, "stack-buffer")
                elif _is_plain_arg(prov, bname):
                    prov[dst] = ("env", None,
                                 f"fld {bname}+{disp:#x}")
                else:
                    prov[dst] = ("env", None,
                                 f"load via {bp[2]}")
                continue
            if not is_load and dst and want_stores:
                # store through an argument pointer?
                if bname in ("r0", "r1", "r2", "r3") and \
                        _is_plain_arg(prov, bname):
                    # Task HM item 3: the store width
                    # travels with the observation — the
                    # coupling in analyse extracts the
                    # producing register's value at
                    # exactly this width.
                    w = {"strb": 1, "strh": 2}.get(mn, 4)
                    stores[(int(bname[1:]), disp)] = \
                        prov.get(dst, ("none", None, "?")) + \
                        (w,)
                continue
        if mn in ("bl", "blx"):
            tgt = None
            if ops and ops[0].type == ARM_OP_IMM:
                tgt = ops[0].imm & ~1
            for r in ("r1", "r2", "r3", "r12"):
                prov[r] = ("env", None, "call-clobbered")
            prov["r0"] = ("ptr", None,
                          f"callret {tgt!r}")
            prov["lr"] = ("none", None, "lr")
            continue
        if mn == "pop" or mn.startswith("ldm"):
            reg_ops = ops[1:] if mn.startswith("ldm") \
                else ops
            for o in reg_ops:
                if o.type == ARM_OP_REG:
                    nm = reg_of(ins, o)
                    prov[nm] = ("ptr", None, f"entry {nm}")
            continue
        if mn in MOV_MN:
            if len(ops) >= 2 and \
                    ops[0].type == ARM_OP_REG:
                dst = reg_of(ins, ops[0])
                if ops[1].type == ARM_OP_REG:
                    src = reg_of(ins, ops[1])
                    prov[dst] = ("spaddr", delta, "sp") \
                        if src == "sp" else \
                        prov.get(src, ("none", None, "?"))
                elif ops[1].type == ARM_OP_IMM:
                    prov[dst] = ("const",
                                 ops[1].imm & 0xFFFFFFFF,
                                 "imm")
            continue
        if mn == "movt":
            if ops and ops[0].type == ARM_OP_REG and \
                    len(ops) >= 2 and \
                    ops[1].type == ARM_OP_IMM:
                dst = reg_of(ins, ops[0])
                cur = prov.get(dst)
                if cur and cur[0] == "const" and \
                        cur[1] is not None:
                    prov[dst] = ("const",
                                 (cur[1] & 0xFFFF) |
                                 ((ops[1].imm & 0xFFFF) << 16),
                                 "imm")
            continue
        if mn in ("add", "adds", "addw", "sub", "subs",
                  "subw"):
            if ops and ops[0].type == ARM_OP_REG:
                dst = reg_of(ins, ops[0])
                regs = [o for o in ops
                        if o.type == ARM_OP_REG]
                imms = [o for o in ops
                        if o.type == ARM_OP_IMM]
                srcp = None
                srcname = None
                if len(regs) >= 2:
                    srcname = reg_of(ins, regs[1])
                    srcp = prov.get(srcname)
                elif len(regs) == 1:
                    srcname = dst
                    srcp = prov.get(dst)
                sign = -1 if mn.startswith("sub") else 1
                if imms and srcname == "sp":
                    prov[dst] = ("spaddr",
                                 delta + sign * imms[0].imm,
                                 "stack-buffer")
                elif imms and srcp is not None:
                    if srcp[0] == "spaddr":
                        prov[dst] = ("spaddr",
                                     srcp[1] +
                                     sign * imms[0].imm,
                                     "stack-buffer")
                    elif srcp[0] == "const" and \
                            srcp[1] is not None:
                        prov[dst] = ("const",
                                     (srcp[1] + sign *
                                      imms[0].imm) &
                                     0xFFFFFFFF, "imm-arith")
                    else:
                        prov[dst] = srcp
                elif srcp is not None:
                    prov[dst] = srcp
            continue
        # immediate shifts of a plain argument / constant
        # keep a "shift" provenance (Task HM item 3): a
        # callee store of such a value can be coupled to
        # the producing register instead of being drawn
        # independently (RESULTS-HL exp 2c: the gated
        # byte is arg1 & 0xff, resp. arg1 >> 16 & 0xff).
        if mn in ("lsrs", "lsls", "asrs", "rors",
                  "lsr", "lsl", "asr", "ror"):
            op = mn.rstrip("s")
            if len(ops) >= 3 and \
                    ops[0].type == ARM_OP_REG and \
                    ops[1].type == ARM_OP_REG and \
                    ops[2].type == ARM_OP_IMM:
                dst = reg_of(ins, ops[0])
                srcp = prov.get(reg_of(ins, ops[1]))
                if srcp is not None and \
                        srcp[0] in ("ptr", "const"):
                    prov[dst] = (
                        "shift", (srcp, op, int(ops[2].imm)),
                        f"{op} {ops[2].imm} of {srcp[2]}")
                else:
                    prov[dst] = ("env", None, mn)
            elif len(ops) >= 2 and \
                    ops[0].type == ARM_OP_REG and \
                    ops[1].type == ARM_OP_IMM:
                dst = reg_of(ins, ops[0])
                srcp = prov.get(dst)
                if srcp is not None and \
                        srcp[0] in ("ptr", "const"):
                    prov[dst] = (
                        "shift", (srcp, op, int(ops[1].imm)),
                        f"{op} {ops[1].imm} of {srcp[2]}")
                else:
                    prov[dst] = ("env", None, mn)
            elif ops and ops[0].type == ARM_OP_REG:
                prov[reg_of(ins, ops[0])] = ("env", None, mn)
            continue
        # any other writing instruction: value unknown
        if ops and ops[0].type == ARM_OP_REG and \
                mn not in ("cmp", "cmn", "tst", "b", "bx",
                           "cbz", "cbnz") and \
                not mn.startswith(("b", "str", "stm",
                                   "push", "it")):
            prov[reg_of(ins, ops[0])] = ("env", None, mn)
    return at_site, stores


def _shift_apply(v, op, k):
    v &= 0xFFFFFFFF
    if op == "lsr":
        return (v >> k) & 0xFFFFFFFF
    if op == "lsl":
        return (v << k) & 0xFFFFFFFF
    if op == "asr":
        sv = v - (1 << 32) if v & 0x80000000 else v
        return (sv >> k) & 0xFFFFFFFF
    if op == "ror":
        k %= 32
        return ((v >> k) |
                (v << ((32 - k) % 32))) & 0xFFFFFFFF
    return v


def _resolve_store(cat, val, desc, width, snap, tgt, site,
                   argk, off):
    """Task HM item 3: resolve one callee-store
    observation against the target-side callsite
    snapshot. A store of a plain callee argument
    (possibly shifted — track's "shift" provenance)
    whose callsite register still holds one of the
    target's entry registers becomes a "coupled"
    observation: the slot's value is a function of
    that entry register, not a free draw (RESULTS-HL
    exp 2c: the gated byte at entry-0x12 is
    arg1 & 0xff). A store of a constant, or of a shift
    of a constant, stays constant. Anything else keeps
    its previous observation shape; a shift whose base
    cannot be resolved is refused (None) rather than
    drawn freely."""
    path = (f"callee 0x{tgt:08x} called @0x{site:08x} "
            f"stores [arg{argk}{off:+#x}]: {desc}")
    if cat == "shift":
        base, op, k = val
        if base[0] == "const" and base[1] is not None:
            return ("const",
                    _shift_apply(base[1], op, k), path)
        m = re.fullmatch(r"arg([0-3])", base[2] or "") \
            if base[0] == "ptr" else None
        if m:
            src = snap.get(f"r{m.group(1)}")
            if src is not None and src[0] == "entry":
                return ("coupled",
                        (f"r{src[1]}", op, k, width), path)
        return None
    if cat == "ptr":
        m = re.fullmatch(r"arg([0-3])", desc or "")
        if m:
            src = snap.get(f"r{m.group(1)}")
            if src is not None and src[0] == "entry":
                return ("coupled",
                        (f"r{src[1]}", None, 0, width), path)
    return (cat, val, path)


def _is_plain_arg(prov, reg):
    v = prov.get(reg)
    return v is not None and v[0] == "ptr" and \
        v[2] == f"arg{reg[1:]}"


def _aggregate(obs):
    """obs: list of (cat, val, path). -> (kind, value,
    path) per the production rules, or None."""
    if not obs:
        return None
    consts = [v for c, v, _ in obs if c == "const"]
    if len(consts) == len(obs):
        if len(set(consts)) == 1:
            return ("const", consts[0], obs[0][2])
        return ("set", frozenset(consts), obs[0][2])
    ptr = [p for c, _, p in obs if c == "ptr"]
    if ptr:
        return ("ptr", None, ptr[0])
    # Task HM item 3: coupled observations (the slot's
    # value is a function of one entry register) form a
    # production only when every observation couples
    # identically; any mix refuses.
    coupled = [o for o in obs if o[0] == "coupled"]
    if coupled:
        if len(coupled) == len(obs) and \
                len({o[1] for o in coupled}) == 1:
            return ("coupled", coupled[0][1],
                    coupled[0][2])
        return None
    env = [p for c, _, p in obs if c in ("env", "spaddr")]
    if env:
        return ("free", None, env[0])
    return None


def _frame_guard_and_loads(addr, size, img):
    """-> (stackin loads {eoff: [load addrs]}, bad eoffs).
    Mirrors the sweep's stackin rule linearly: sp loads
    from slots never stored in-span whose entry offset is
    >= 0 or escaped-covered. An eoff is BAD when an
    sp-modifying instruction outside the prologue
    precedes one of its loads: the linear sp delta is not
    path-true for that slot, so it gets no production."""
    insns = disasm(addr, size, img)
    targets = set()
    first_cond = None
    for ins in insns:
        if base_mn(ins) in ("bl", "blx", "bx"):
            pass
        ops = ins.operands
        if ops and ops[-1].type == ARM_OP_IMM and \
                (base_mn(ins).startswith("b") or
                 base_mn(ins) in ("cbz", "cbnz")) and \
                base_mn(ins) not in ("bl", "blx", "bic"):
            targets.add(ops[-1].imm & ~1)
        if first_cond is None and \
                (getattr(ins, "cc", 15) not in (15, None)
                 or base_mn(ins) in ("cbz", "cbnz")):
            first_cond = ins.address
    prologue_end = addr + size
    cand = [a for a in targets if a > addr]
    if cand:
        prologue_end = min(prologue_end, min(cand))
    if first_cond is not None:
        prologue_end = min(prologue_end, first_cond)
    delta = 0
    stored = set()
    escaped = set()
    prov = {}
    loads = {}
    spmods = []
    for ins in insns:
        mn = base_mn(ins)
        ops = ins.operands
        is_spmod = False
        if mn == "push":
            delta -= 4 * len([o for o in ops
                              if o.type == ARM_OP_REG])
            is_spmod = True
        elif mn == "pop":
            delta += 4 * len([o for o in ops
                              if o.type == ARM_OP_REG])
            is_spmod = True
        elif mn in ("add", "adds", "addw", "sub", "subs",
                    "subw") and len(ops) >= 2 and \
                ops[0].type == ARM_OP_REG and \
                reg_of(ins, ops[0]) == "sp":
            imm = None
            if len(ops) >= 3 and \
                    ops[1].type == ARM_OP_REG and \
                    reg_of(ins, ops[1]) == "sp" and \
                    ops[2].type == ARM_OP_IMM:
                imm = ops[2].imm
            elif ops[1].type == ARM_OP_IMM:
                imm = ops[1].imm
            if imm is not None:
                delta += imm if mn.startswith("add") \
                    else -imm
                is_spmod = True
        if is_spmod:
            spmods.append(ins.address)
        mem = None
        for o in ops:
            if o.type == ARM_OP_MEM:
                mem = o
                break
        if mn in ("bl", "blx"):
            for r in ("r0", "r1", "r2", "r3"):
                p = prov.get(r)
                if p and p[0] == "spaddr":
                    escaped.add(p[1])
            prov["r0"] = ("callret",)
            for r in ("r1", "r2", "r3", "r12"):
                prov[r] = None
            continue
        if mn in ("add", "adds", "addw", "sub", "subs",
                  "subw") and ops and \
                ops[0].type == ARM_OP_REG:
            dst = reg_of(ins, ops[0])
            regs = [o for o in ops if o.type == ARM_OP_REG]
            imms = [o for o in ops if o.type == ARM_OP_IMM]
            sign = -1 if mn.startswith("sub") else 1
            srcp = None
            srcname = None
            if len(regs) >= 2:
                srcname = reg_of(ins, regs[1])
                srcp = prov.get(srcname)
            if imms and srcname == "sp":
                prov[dst] = ("spaddr",
                             delta + sign * imms[0].imm)
            elif imms and srcp and srcp[0] == "spaddr":
                prov[dst] = ("spaddr",
                             srcp[1] + sign * imms[0].imm)
            else:
                prov[dst] = None
            continue
        if mn in MOV_MN and len(ops) >= 2 and \
                ops[0].type == ARM_OP_REG:
            dst = reg_of(ins, ops[0])
            if ops[1].type == ARM_OP_REG:
                src = reg_of(ins, ops[1])
                prov[dst] = ("spaddr", delta) \
                    if src == "sp" else prov.get(src)
            else:
                prov[dst] = None
            continue
        if mem is not None and mem.mem.base != 0:
            bname = ins.reg_name(mem.mem.base)
            disp = mem.mem.disp
            if bname == "sp" and mem.mem.index == 0 and \
                    mn not in ("ldrd", "strd"):
                if mn in LOAD_MN:
                    if disp not in stored:
                        eoff = disp + delta
                        if eoff >= 0 or any(
                                0 <= eoff - b < 0x100
                                for b in escaped):
                            loads.setdefault(
                                eoff, []).append(ins.address)
                elif mn in STORE_MN:
                    stored.add(disp)
                continue
            if ops and ops[0].type == ARM_OP_REG and \
                    mn in LOAD_MN:
                prov[reg_of(ins, ops[0])] = None
            continue
    bad = set()
    for eoff, addrs in loads.items():
        for la in addrs:
            if any(prologue_end <= m < la for m in spmods):
                bad.add(eoff)
                break
    return loads, bad


def _dominators(addr, size, img):
    """Block dominators via gen_band blocks; None when
    the block graph cannot be built."""
    fn = None
    for growth in (0, 64, 256, 512, 1024, 2048, 4096):
        try:
            fn = gen_band.Func(addr, size + growth, MD)
            break
        except Exception:
            continue
    if fn is None:
        return None
    blocks = {b: blk for b, blk in fn.blocks.items()
              if b < addr + size}
    if addr not in blocks:
        return None
    graph = ft._block_graph(fn, blocks)
    pred = {b: set() for b in blocks}
    for s, succs in graph.items():
        for t, _ in succs:
            if t in pred:
                pred[t].add(s)
    dom = {b: set(blocks) for b in blocks}
    dom[addr] = {addr}
    changed = True
    while changed:
        changed = False
        for b in blocks:
            if b == addr or not pred[b]:
                continue
            new = set.intersection(
                *[dom[p] for p in pred[b]]) | {b}
            if new != dom[b]:
                dom[b] = new
                changed = True
    block_of = {}
    for b, blk in blocks.items():
        for ins in blk:
            block_of[ins.address] = b
    return dom, block_of


def _track_block(insns, state):
    """Offset tracker over one basic block. `state` maps
    register name -> exact offset from the buffer base,
    or None (unknown / voided). Only mov and
    add/sub-immediate chains propagate; any other writer
    voids the register. Returns (exit state, snapshots)
    where a snapshot is (site, target, j, delta): at
    call `site` to `target`, register rj holds
    buffer_base + delta."""
    val = dict(state)
    out = []
    for ins in insns:
        mn = base_mn(ins)
        ops = ins.operands
        if mn in ("bl", "blx"):
            tgt = None
            if ops and ops[0].type == ARM_OP_IMM:
                tgt = ops[0].imm & ~1
            if tgt is not None:
                for j in range(4):
                    d = val.get(f"r{j}")
                    if d is not None:
                        out.append((ins.address, tgt, j, d))
            for r in ("r0", "r1", "r2", "r3", "r12"):
                val[r] = None
            continue
        if mn == "pop" or mn.startswith("ldm"):
            reg_ops = ops[1:] if mn.startswith("ldm") \
                else ops
            for o in reg_ops:
                if o.type == ARM_OP_REG:
                    val[reg_of(ins, o)] = None
            continue
        if mn in MOV_MN:
            if len(ops) >= 2 and \
                    ops[0].type == ARM_OP_REG:
                dst = reg_of(ins, ops[0])
                plain_copy = (
                    ops[1].type == ARM_OP_REG
                    and mn not in ("mvn", "mvns")
                    and ops[1].shift.type == 0)
                if plain_copy:
                    val[dst] = val.get(reg_of(ins, ops[1]))
                else:
                    val[dst] = None
            continue
        if mn in ("add", "adds", "addw", "sub", "subs",
                  "subw"):
            if ops and ops[0].type == ARM_OP_REG:
                dst = reg_of(ins, ops[0])
                regs = [o for o in ops
                        if o.type == ARM_OP_REG]
                imms = [o for o in ops
                        if o.type == ARM_OP_IMM]
                srcv = None
                if imms:
                    if len(regs) >= 2:
                        srcv = val.get(reg_of(ins, regs[1]))
                    elif len(regs) == 1:
                        srcv = val.get(dst)
                    if srcv is not None:
                        sign = -1 if mn.startswith("sub") \
                            else 1
                        val[dst] = srcv + sign * imms[0].imm
                    else:
                        val[dst] = None
                else:
                    val[dst] = None
            continue
        # any other writing instruction voids its dst
        if ops and ops[0].type == ARM_OP_REG and \
                mn not in ("cmp", "cmn", "tst", "b", "bx",
                           "cbz", "cbnz") and \
                not mn.startswith(("b", "str", "stm",
                                   "push", "it")):
            val[reg_of(ins, ops[0])] = None
    return val, out


def _blocks_of(addr, size, img):
    """-> (blocks, graph) for one function extent, or
    None when the block graph cannot be built. Same
    construction as _dominators."""
    fn = None
    for growth in (0, 64, 256, 512, 1024, 2048, 4096):
        try:
            fn = gen_band.Func(addr, size + growth, MD)
            break
        except Exception:
            continue
    if fn is None:
        return None
    blocks = {b: blk for b, blk in fn.blocks.items()
              if b < addr + size}
    if addr not in blocks:
        return None
    return blocks, ft._block_graph(fn, blocks)


def _forward_of(tgt, argk, img):
    """Path-exact forwarding sites of callee `tgt` for
    its buffer argument `argk`: [(fsite, h2, j, delta)]
    where at fsite tgt calls h2 with rj = buffer +
    delta, and EVERY path from tgt's entry to fsite
    agrees on that offset (meet over paths; a register
    carried around a loop or merged from disagreeing
    paths is void). Mirrors depth 1's guard standard:
    no dominance requirement on the forwarding call
    itself. Empty when tgt's block graph cannot be
    built."""
    tsz = extent_of(tgt)
    if not tsz:
        return []
    bg = _blocks_of(tgt, tsz, img)
    if bg is None:
        return []
    blocks, graph = bg
    preds = {b: set() for b in blocks}
    for s, succs in graph.items():
        for t, _ in succs:
            if t in preds:
                preds[t].add(s)
    # reverse postorder over reachable blocks
    reach = []
    seen = set()
    stack = [(tgt, False)]
    while stack:
        b, expanded = stack.pop()
        if expanded:
            reach.append(b)
            continue
        if b in seen or b not in blocks:
            continue
        seen.add(b)
        stack.append((b, True))
        for t, _ in graph.get(b, []):
            stack.append((t, False))
    rpo = reach[::-1]
    entry_state = {f"r{i}": None for i in range(13)}
    entry_state[f"r{argk}"] = 0
    entry_state["lr"] = None
    in_state = {tgt: entry_state}
    out_state = {}
    # values only degrade (offset -> None on merge
    # disagreement), so the iteration converges;
    # unprocessed preds contribute void, which is the
    # refusal-safe direction.
    for _ in range(4 * len(blocks) + 4):
        changed = False
        for b in rpo:
            st = in_state.get(b)
            if st is None:
                continue
            exit_st, _ = _track_block(blocks[b], st)
            if out_state.get(b) != exit_st:
                out_state[b] = exit_st
                changed = True
            for t, _ in graph.get(b, []):
                if t not in blocks or t == tgt:
                    continue
                cur = in_state.get(t)
                if cur is None:
                    in_state[t] = dict(exit_st)
                    changed = True
                else:
                    merged = {
                        r: (exit_st.get(r)
                            if exit_st.get(r) ==
                            cur.get(r) else None)
                        for r in cur}
                    if merged != cur:
                        in_state[t] = merged
                        changed = True
        if not changed:
            break
    out = []
    for b in rpo:
        st = in_state.get(b)
        if st is None:
            continue
        _, snaps = _track_block(blocks[b], st)
        out.extend(snaps)
    return out


def _deep_store_obs(fn, argk, off, img, store_cache,
                    fwd_cache, hops=(), depth_left=2,
                    seen=frozenset()):
    """Obs for stores at buffer offset `off` (relative
    to fn's argument `argk`) in functions fn forwards
    the pointer to, over at most `depth_left`
    forwarding hops (2 = through depth 3). Every hop is
    a path-exact forward (_forward_of); the final store
    is evidenced by the same linear `track` as depth 1.
    Returns [(cat, val, path)] with the full hop chain
    in the path string."""
    if (fn, argk) in seen:
        return []
    seen = seen | {(fn, argk)}
    out = []
    if (fn, argk) not in fwd_cache:
        fwd_cache[(fn, argk)] = _forward_of(fn, argk, img)
    for fsite, h2, j, fd in fwd_cache[(fn, argk)]:
        need = off - fd
        hop = (f"0x{fn:08x} forwards arg{argk}{fd:+#x} "
               f"to 0x{h2:08x} @0x{fsite:08x} as arg{j}")
        if h2 not in store_cache:
            h2sz = extent_of(h2)
            if not h2sz:
                store_cache[h2] = {}
            else:
                _, st2 = track(disasm(h2, h2sz, img), img,
                               want_stores=True)
                store_cache[h2] = st2
        st2 = store_cache[h2]
        if (j, need) in st2:
            cat, val, desc, _w = st2[(j, need)]
            if cat != "spaddr":
                chain = "; ".join(hops + (hop,))
                out.append((cat, val,
                            f"depth-{len(hops) + 2}: "
                            f"{chain}; 0x{h2:08x} stores "
                            f"[arg{j}{need:+#x}]: {desc}"))
        if depth_left > 1:
            out.extend(_deep_store_obs(
                h2, j, need, img, store_cache, fwd_cache,
                hops + (hop,), depth_left - 1, seen))
    return out


def _reg_order(regs):
    def key(r):
        if r[1:].isdigit():
            return int(r[1:])
        return 14 if r == "lr" else 15
    return sorted(regs, key=key)


def _pop_pairing(addr, size, img):
    """-> set of restored registers whose pairing FAILS.
    Simulates slot writers in entry-relative offsets:
    a pop/ldm-restored register pairs when its slot's
    last writer is the prologue push of the same register
    or a store of that register's own entry value."""
    insns = disasm(addr, size, img)
    delta = 0
    slot_writer = {}    # entry-rel offset -> desc
    eprov = {f"r{i}": ("entry", f"r{i}")
             for i in range(4, 13)}
    failed = set()
    for ins in insns:
        mn = base_mn(ins)
        ops = ins.operands
        if mn == "push":
            regs = [reg_of(ins, o) for o in ops
                    if o.type == ARM_OP_REG]
            base = delta - 4 * len(regs)
            for i, r in enumerate(_reg_order(regs)):
                slot_writer[base + 4 * i] = ("push", r)
            delta -= 4 * len(regs)
            continue
        if mn == "pop" or (mn.startswith("ldm") and ops
                           and ops[0].type == ARM_OP_REG
                           and reg_of(ins, ops[0]) == "sp"):
            reg_ops = ops[1:] if mn.startswith("ldm") \
                else ops
            regs = [reg_of(ins, o) for o in reg_ops
                    if o.type == ARM_OP_REG]
            for i, r in enumerate(_reg_order(regs)):
                if r in ("pc", "lr"):
                    continue
                w = slot_writer.get(delta + 4 * i)
                if w == ("push", r) or \
                        w == ("store", ("entry", r)):
                    eprov[r] = ("entry", r)
                else:
                    failed.add(r)
                    eprov[r] = None
            delta += 4 * len(regs)
            continue
        if mn in ("add", "adds", "addw", "sub", "subs",
                  "subw") and len(ops) >= 2 and \
                ops[0].type == ARM_OP_REG and \
                reg_of(ins, ops[0]) == "sp":
            imm = None
            if len(ops) >= 3 and \
                    ops[1].type == ARM_OP_REG and \
                    reg_of(ins, ops[1]) == "sp" and \
                    ops[2].type == ARM_OP_IMM:
                imm = ops[2].imm
            elif ops[1].type == ARM_OP_IMM:
                imm = ops[1].imm
            if imm is not None:
                delta += imm if mn.startswith("add") \
                    else -imm
            continue
        mem = None
        for o in ops:
            if o.type == ARM_OP_MEM:
                mem = o
                break
        if mem is not None and mem.mem.base != 0 and \
                ins.reg_name(mem.mem.base) == "sp" and \
                mn in STORE_MN and ops and \
                ops[0].type == ARM_OP_REG:
            src = reg_of(ins, ops[0])
            slot_writer[delta + mem.mem.disp] = \
                ("store", eprov.get(src))
            continue
        if mn in MOV_MN and len(ops) >= 2 and \
                ops[0].type == ARM_OP_REG:
            dst = reg_of(ins, ops[0])
            if ops[1].type == ARM_OP_REG:
                eprov[dst] = eprov.get(reg_of(ins, ops[1]))
            else:
                eprov[dst] = None
            continue
        if mn in ("bl", "blx"):
            for r in ("r0", "r1", "r2", "r3", "r12"):
                eprov[r] = None
            continue
        if ops and ops[0].type == ARM_OP_REG and \
                mn not in ("cmp", "cmn", "tst", "b", "bx",
                           "cbz", "cbnz") and \
                not mn.startswith(("b", "str", "stm",
                                   "push", "it")):
            eprov[reg_of(ins, ops[0])] = None
    return failed


def analyse(addr, size, img):
    """-> (table, paths, excluded). See module docstring."""
    table = {}
    paths = {}
    excluded = set()
    callers = verified_callers(addr, img)
    # a recursive call site produces the recursive
    # invocation's entry state, which is itself a
    # function of the outer entry state: it is not a
    # producer of the entry state under test.
    callers.pop(addr, None)
    if not callers:
        return table, paths, excluded
    # --- entry registers + incoming stack args, from
    # verified callers
    reg_obs = {f"r{i}": [] for i in range(4, 13)}
    stack_obs = {}
    for c, sites in sorted(callers.items()):
        csz = extent_of(c)
        insns = disasm(c, csz, img)
        at_site, _ = track(insns, img, want_sites=sites)
        for s in sites:
            snap = at_site.get(s)
            if snap is None:
                continue
            prov, outgoing, cdelta = snap
            for r, obs in reg_obs.items():
                v = prov.get(r)
                if v is None:
                    continue
                cat, val, desc = v
                if cat == "spaddr":
                    cat = "ptr"
                obs.append((cat, val,
                            f"caller 0x{c:08x} @0x{s:08x}: "
                            f"{desc}"))
            for abs_off, v in outgoing.items():
                teoff = abs_off - cdelta
                if teoff < 0:
                    continue
                cat, val, desc = v
                if cat == "spaddr":
                    continue
                stack_obs.setdefault(teoff, []).append(
                    (cat, val,
                     f"caller 0x{c:08x} @0x{s:08x} stores "
                     f"[sp{teoff:+#x}]: {desc}"))
    for r, obs in reg_obs.items():
        agg = _aggregate(obs)
        if agg:
            kind, val, path = agg
            table[("E", r)] = (kind, val)
            paths[("E", r)] = path
    for eoff, obs in stack_obs.items():
        agg = _aggregate(obs)
        if agg:
            kind, val, path = agg
            table[("S", eoff)] = (kind, val)
            paths[("S", eoff)] = path
    # --- frame guard + callee-written stack slots
    loads, bad_eoffs = _frame_guard_and_loads(addr, size,
                                              img)
    for eoff in bad_eoffs:
        table.pop(("S", eoff), None)
        paths.pop(("S", eoff), None)
    if True:
        neg = [e for e in loads
               if e < 0 and e not in bad_eoffs]
        if neg:
            dom = _dominators(addr, size, img)
            tinsns = disasm(addr, size, img)
            # calls in the target carrying stack pointers
            esc_calls = []   # (site, callee, argk, base,
            #                  snap) — snap: target-side
            # provenance of r0-r3 at the callsite
            # (Task HM item 3: ("entry", j) = the
            # register still holds the target's entry
            # r{j}; the coupling resolution reads it)
            prov = {f"r{j}": ("entry", j) for j in range(4)}
            delta = 0
            for ins in tinsns:
                mn = base_mn(ins)
                ops = ins.operands
                if mn == "push":
                    delta -= 4 * len([o for o in ops
                                      if o.type == ARM_OP_REG])
                elif mn == "pop":
                    delta += 4 * len([o for o in ops
                                      if o.type == ARM_OP_REG])
                elif mn in ("add", "adds", "addw", "sub",
                            "subs", "subw") and \
                        len(ops) >= 2 and \
                        ops[0].type == ARM_OP_REG and \
                        reg_of(ins, ops[0]) == "sp":
                    imm = None
                    if len(ops) >= 3 and \
                            ops[1].type == ARM_OP_REG and \
                            reg_of(ins, ops[1]) == "sp" and \
                            ops[2].type == ARM_OP_IMM:
                        imm = ops[2].imm
                    elif ops[1].type == ARM_OP_IMM:
                        imm = ops[1].imm
                    if imm is not None:
                        delta += imm if mn.startswith(
                            "add") else -imm
                if mn in ("bl", "blx"):
                    tgt = None
                    if ops and ops[0].type == ARM_OP_IMM:
                        tgt = ops[0].imm & ~1
                    if tgt is not None:
                        snap = {f"r{j}": prov.get(f"r{j}")
                                for j in range(4)}
                        for k in range(4):
                            p = prov.get(f"r{k}")
                            if p and p[0] == "spaddr":
                                esc_calls.append(
                                    (ins.address, tgt, k,
                                     p[1], snap))
                    prov["r0"] = None
                    for r in ("r1", "r2", "r3", "r12"):
                        prov[r] = None
                    continue
                if mn in ("add", "adds", "addw", "sub",
                          "subs", "subw") and ops and \
                        ops[0].type == ARM_OP_REG:
                    dst = reg_of(ins, ops[0])
                    regs = [o for o in ops
                            if o.type == ARM_OP_REG]
                    imms = [o for o in ops
                            if o.type == ARM_OP_IMM]
                    sign = -1 if mn.startswith("sub") else 1
                    srcp = None
                    srcname = None
                    if len(regs) >= 2:
                        srcname = reg_of(ins, regs[1])
                        srcp = prov.get(srcname)
                    if imms and srcname == "sp":
                        prov[dst] = ("spaddr",
                                     delta + sign *
                                     imms[0].imm)
                    elif imms and srcp and \
                            srcp[0] == "spaddr":
                        prov[dst] = ("spaddr",
                                     srcp[1] + sign *
                                     imms[0].imm)
                    else:
                        prov[dst] = None
                    continue
                if mn in MOV_MN and len(ops) >= 2 and \
                        ops[0].type == ARM_OP_REG:
                    dst = reg_of(ins, ops[0])
                    if ops[1].type == ARM_OP_REG:
                        src = reg_of(ins, ops[1])
                        prov[dst] = ("spaddr", delta) \
                            if src == "sp" else \
                            prov.get(src)
                    else:
                        prov[dst] = None
                    continue
                mem = None
                for o in ops:
                    if o.type == ARM_OP_MEM:
                        mem = o
                        break
                if mem is not None and ops and \
                        ops[0].type == ARM_OP_REG and \
                        mn in LOAD_MN:
                    prov[reg_of(ins, ops[0])] = None
            callee_stores = {}
            fwd_cache = {}
            h2_stores = {}
            cw_obs = {}
            for site, tgt, argk, base, snap in esc_calls:
                if tgt not in callee_stores:
                    tsz = extent_of(tgt)
                    if not tsz:
                        callee_stores[tgt] = {}
                    else:
                        _, st = track(
                            disasm(tgt, tsz, img), img,
                            want_stores=True)
                        callee_stores[tgt] = st
                st = callee_stores[tgt]
                for eoff in neg:
                    off = eoff - base
                    # dominator guard: the call must
                    # dominate every load of this slot
                    ok = dom is not None
                    if ok:
                        dmap, block_of = dom
                        call_blk = block_of.get(site)
                        for la in loads[eoff]:
                            lb = block_of.get(la)
                            if lb is None or call_blk \
                                    not in dmap.get(lb, set()):
                                ok = False
                                break
                    if not ok:
                        continue
                    if (argk, off) in st:
                        cat, val, desc, width = \
                            st[(argk, off)]
                        if cat != "spaddr":
                            obs = _resolve_store(
                                cat, val, desc, width, snap,
                                tgt, site, argk, off)
                            if obs is not None:
                                cw_obs.setdefault(
                                    eoff, []).append(obs)
                    # --- depth-2/3: tgt forwards the
                    # buffer pointer onward; the chase
                    # follows evidenced hops to the
                    # function whose stream stores it
                    for cat2, val2, path2 in \
                            _deep_store_obs(
                                tgt, argk, off, img,
                                h2_stores, fwd_cache):
                        obs = (cat2, val2,
                               f"callee 0x{tgt:08x} called "
                               f"@0x{site:08x}; {path2}")
                        cw_obs.setdefault(
                            eoff, []).append(obs)
            for eoff, obs in cw_obs.items():
                agg = _aggregate(obs)
                if agg:
                    kind, v2, path = agg
                    table[("S", eoff)] = (kind, v2)
                    paths[("S", eoff)] = path
    # --- pop pairing exclusions
    excluded = _pop_pairing(addr, size, img)
    for r in excluded:
        table.pop(("E", r), None)
        paths.pop(("E", r), None)
    return table, paths, excluded
