#!/usr/bin/env python3
"""ha_classify — Task HA pilot diagnostic: provenance-death
census over the no-operand wall.

For every coverage-partial record whose recorded joint
diagnosis (GU raws) carries a "(no-operand)" block, and
for every such block: reproduce the joint-diagnosis
statics (path walk + edge_req under the GU configuration,
as gi_classify does), find the governing compare site and
the operand register whose provenance the single-function
sweep lost, then classify WHERE the provenance died by a
recursive last-writer chain walk over the function's own
instruction stream (linear order — the same frame the
sweep itself uses):

  ENTRY-REG     the compared register has no writer in
                the span: live-in state from the caller
                (r4-r12, or a stack-restored value).
  ENTRY-PTR     the compared value was loaded through a
                base register that is live-in: a
                caller-held pointer.
  ENTRY-NEST    loaded through a pointer that was itself
                loaded from a caller-held pointer.
  DEPTH3        loaded through a pointer loaded from an
                argument struct field (arg -> struct ->
                sub-struct -> field): one dereference
                deeper than the ('n', ...) form models.
  CALLRET-LOAD  loaded through the pointer a callee
                returned (rld territory; detail records
                the target / displacement / index).
  CALLRET-NEST  loaded through a pointer stored inside
                a callee-returned object (rld+ territory).
  GLOBAL-NEST   loaded through a pointer loaded from a
                global (the gld chain one level deeper).
  STACK-IN      loaded from a stack slot no in-span store
                wrote: an incoming stack argument
                (caller-produced).
  STACK-VIA     the value came through a stack slot whose
                stored value's chain is the death class
                named in the detail.
  STACK-NEST    loaded through a pointer loaded from an
                incoming stack slot.
  CLOBBER       the register's last writer is followed
                by a call that clobbers it (r1-r3, r12):
                the gate value is the intervening
                callee's leftover.
  CONST-BASE    loaded through a constant base the sweep
                does not model.
  ALU-DROP      every operand of the last writer is
                modelled, but the writer op's own result
                provenance is dropped by the sweep.
  VIA-ALU       the death sits in an operand of an ALU
                writer (detail names the operand's class
                and the op).
  LOAD-VIA-*    the base register's chain ends in the
                named class.
  OTHER         anything else (detail string kept).

Output: ha-classify.json (per record, per block:
{class, detail, site, reg}) + a printed census.
Checkpointed per record.

Usage: ha_classify.py [--sample N] [--stride K]
       [--addrs a,b,c] [--out name]
Run with the decomp-tools venv python.
"""
import argparse
import json
import sys
from collections import Counter
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))

import cprobe  # noqa: E402
import ft_formed as ft  # noqa: E402
import gi_classify as gic  # noqa: E402

from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS  # noqa: E402
from capstone.arm import ARM_OP_REG, ARM_OP_MEM  # noqa: E402

MD = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
MD.detail = True

CW = DECOMP / "cwork"
ft.GI_EXT = True

NO_WRITE = {"cmp", "cmn", "tst", "str", "strb", "strh",
            "strd", "push", "stm", "stmia", "stmdb",
            "b", "bl", "bx", "blx", "cbz", "cbnz", "svc",
            "nop", "mrs", "msr", "dmb", "dsb", "isb",
            "vstr", "vpush"}
LOAD_MN = {"ldr", "ldrb", "ldrh", "ldrsb", "ldrsh",
           "ldrd", "vldr"}
MOV_MN = {"mov", "movs", "movw", "mvn", "mvns"}


def base_mn(ins):
    return ins.mnemonic.split(".")[0]


def reg_of(ins, op):
    return ins.reg_name(op.reg)


def writes_reg(ins, reg):
    mn = base_mn(ins)
    ops = ins.operands
    if mn == "pop":
        return any(o.type == ARM_OP_REG and
                   reg_of(ins, o) == reg for o in ops)
    if mn.startswith("ldm"):
        return any(o.type == ARM_OP_REG and
                   reg_of(ins, o) == reg for o in ops[1:])
    if mn in NO_WRITE or mn.startswith("it"):
        return False
    if mn == "ldrd":
        return any(o.type == ARM_OP_REG and
                   reg_of(ins, o) == reg for o in ops[:2])
    return bool(ops) and ops[0].type == ARM_OP_REG and \
        reg_of(ins, ops[0]) == reg


def is_call(ins):
    return base_mn(ins) in ("bl", "blx")


def call_target(ins):
    from capstone.arm import ARM_OP_IMM
    ops = ins.operands
    if ops and ops[0].type == ARM_OP_IMM:
        return ops[0].imm & ~1
    return None


def last_writer(insns, reg, before):
    """-> (writer ins | None, clobber call ins | None).
    r0's last writer may be a call itself."""
    w = None
    last_call = None
    for ins in insns:
        if ins.address >= before:
            break
        if is_call(ins):
            last_call = ins
            if reg == "r0":
                w = ins
            continue
        if writes_reg(ins, reg):
            w = ins
    clob = None
    if w is not None and last_call is not None and \
            last_call.address > w.address:
        if reg in ("r1", "r2", "r3", "r12"):
            clob = last_call
        elif reg == "r0":
            w = last_call
    return w, clob


IMG = None  # set by main()/diagnose(): the stock image


def classify(insns, reg, before, depth=0):
    """-> {"b": boundary, "n": load hops, "detail": str}
    or {"class": X, "detail": str} for structural classes.
    Boundaries: ARG (r0-r3 live-in), ENTRY (r4-r12
    live-in), CALLRET, GLOBAL (const RAM address), CONST,
    STACK-IN. Load hops count dereferences between the
    compared value and its boundary; mov and stack-slot
    round-trips are transparent (the sweep propagates
    provenance through both)."""
    if depth > 12:
        return {"class": "OTHER", "detail": "chain too deep"}
    w, clob = last_writer(insns, reg, before)
    if clob is not None:
        return {"class": "CLOBBER",
                "detail": f"callee {call_target(clob)!r} "
                          f"at 0x{clob.address:08x}"}
    if w is None:
        b = "ARG" if reg in ("r0", "r1", "r2", "r3") \
            else "ENTRY"
        return {"b": b, "n": 0, "detail": f"live-in {reg}"}
    mn = base_mn(w)
    ops = w.operands
    if mn in MOV_MN:
        if len(ops) >= 2 and ops[1].type == ARM_OP_REG:
            return classify(insns, reg_of(w, ops[1]),
                            w.address, depth + 1)
        from capstone.arm import ARM_OP_IMM
        if len(ops) >= 2 and ops[1].type == ARM_OP_IMM:
            return {"b": "CONST", "n": 0,
                    "detail": f"{mn} imm"}
        return {"class": "OTHER",
                "detail": f"mov-form at 0x{w.address:08x}"}
    if mn in ("movw", "movt"):
        return {"b": "CONST", "n": 0, "detail": mn}
    if mn == "pop" or mn.startswith("ldm"):
        return {"class": "STACK-RESTORE",
                "detail": f"{mn} at 0x{w.address:08x}"}
    if is_call(w):  # r0 written by the call itself
        return {"b": "CALLRET", "n": 0,
                "detail": f"target {call_target(w)!r}"}
    if mn in LOAD_MN:
        mem = None
        for o in ops:
            if o.type == ARM_OP_MEM:
                mem = o
                break
        if mem is None or mem.mem.base == 0:
            return {"class": "OTHER",
                    "detail": f"load-nomem {mn}"}
        bname = w.reg_name(mem.mem.base)
        disp = mem.mem.disp
        idx = " IDX" if mem.mem.index != 0 else ""
        if mem.mem.index != 0:
            # an indexed load dies in its INDEX register
            # whenever the index chain is unmodelled (the
            # sweep's array forms need a plain argument
            # index); a plain live-in argument index is
            # the one modelled shape
            ireg = w.reg_name(mem.mem.index)
            isub = classify(insns, ireg, w.address,
                            depth + 1)
            if not ("class" not in isub and
                    isub["b"] == "ARG" and isub["n"] == 0):
                named = name_class(isub)
                return {"class": "INDEX-" + named["class"],
                        "detail": named["detail"] +
                                  f" ; index {ireg}"}
        if bname == "pc":
            pool = ((w.address + 4) & ~3) + disp
            val = None
            if IMG is not None:
                val = int.from_bytes(
                    IMG[pool - ft.FLASH: pool - ft.FLASH + 4],
                    "little")
            return {"b": "CONST", "n": 0,
                    "detail": f"pool {val!r}", "val": val}
        if bname == "sp":
            store = None
            for ins in insns:
                if ins.address >= w.address:
                    break
                om = ins.operands
                if base_mn(ins) in ("str", "strb", "strh") \
                        and len(om) >= 2 and \
                        om[-1].type == ARM_OP_MEM and \
                        ins.reg_name(om[-1].mem.base) == "sp" \
                        and om[-1].mem.disp == disp:
                    store = ins
            if store is None:
                return {"b": "STACK-IN", "n": 0,
                        "detail": f"slot {disp:#x}{idx}"}
            sub = classify(insns,
                           reg_of(store, store.operands[0]),
                           store.address, depth + 1)
            if "b" in sub:
                sub = dict(sub)
                sub["detail"] += " via stack slot"
            return sub
        sub = classify(insns, bname, w.address, depth + 1)
        if "class" in sub:
            return {"class": "LOAD-VIA-" + sub["class"],
                    "detail": sub["detail"] + idx}
        out = dict(sub)
        if sub["b"] == "CONST":
            val = sub.get("val")
            if val is not None and IMG is not None and \
                    ft.FLASH <= val < ft.FLASH + len(IMG):
                # the base points into the image: the
                # loaded value is fixed by the image
                # itself, not steerable state
                return {"class": "FLASH-FIXED",
                        "detail": sub["detail"] +
                                  f" ; load [{bname}"
                                  f"{disp:+#x}]{idx}"}
            # a load through a constant RAM address is a
            # global load (gld at one hop, GLOBAL-NEST
            # deeper); the detail keeps the const's form
            out["b"] = "GLOBAL"
        out["n"] = sub["n"] + 1
        out["detail"] = sub["detail"] + \
            f" ; load [{bname}{disp:+#x}]{idx}"
        return out
    # ALU-style writer: chase register operands. A
    # pointer-carrying boundary in an operand means this
    # op transported the pointer (e.g. add on a callret
    # pointer); a death class in an operand is the death;
    # all-modelled operands mean the op itself drops the
    # provenance.
    opregs = [reg_of(w, o) for o in ops[1:]
              if o.type == ARM_OP_REG]
    for oreg in opregs:
        sub = classify(insns, oreg, w.address, depth + 1)
        if "class" in sub:
            return {"class": "VIA-ALU",
                    "detail": f"{mn} operand {oreg}: " +
                              sub["class"] + ": " +
                              sub["detail"]}
        if sub["b"] in ("ENTRY", "CALLRET", "GLOBAL",
                        "STACK-IN") or sub["n"] > 0:
            out = dict(sub)
            out["detail"] = sub["detail"] + \
                f" ; via {mn}"
            return out
    return {"class": "ALU-DROP", "detail": mn}


def name_class(r):
    """Name a classify() result."""
    if "class" in r:
        return r
    b, n = r["b"], r["n"]
    if b == "ARG":
        cls = {0: "MODELLED-ARG", 1: "MODELLED-FLD",
               2: "MODELLED-NLD"}.get(n, "DEPTH3")
    elif b == "CALLRET":
        cls = {0: "CALLRET-DIRECT", 1: "CALLRET-LOAD"}.get(
            n, "CALLRET-NEST")
    elif b == "ENTRY":
        cls = {0: "ENTRY-REG", 1: "ENTRY-PTR"}.get(
            n, "ENTRY-NEST")
    elif b == "GLOBAL":
        cls = "MODELLED-GLD" if n <= 1 else "GLOBAL-NEST"
    elif b == "STACK-IN":
        cls = "STACK-IN" if n == 0 else "STACK-NEST"
    elif b == "CONST":
        cls = "CONST-BASE"
    else:
        cls = "OTHER"
    return {"class": cls, "detail": r["detail"]}


def site_none_reg(insns, site):
    """The register name of the site's None-provenance
    operand (lhs preferred). "no-operand" in the solver
    means the raw provenance value is None."""
    at = site["at"]
    ins = None
    for i in insns:
        if i.address == at:
            ins = i
            break
    if ins is None:
        return None
    ops = ins.operands
    kind = site["kind"]
    lhs_none = site.get("lhs") is None
    rhs_none = site.get("rhs") is None

    def rg(o):
        return reg_of(ins, o) if o is not None and \
            o.type == ARM_OP_REG else None

    if kind in ("cmp", "cmn", "tst"):
        lreg = rg(ops[0]) if ops else None
        rreg = rg(ops[1]) if len(ops) > 1 else None
    elif kind in ("cbz", "cbnz"):
        lreg = rg(ops[0]) if ops else None
        rreg = None
    elif kind in ("mov", "movn"):
        lreg = rg(ops[1]) if len(ops) > 1 else None
        rreg = None
    elif kind == "tbb":
        lreg = None
        for o in ops:
            if o.type == ARM_OP_MEM and o.mem.index:
                lreg = ins.reg_name(o.mem.index)
        rreg = None
    else:  # S-ALU kinds recorded as cmp/cmn/tst/shift
        if len(ops) >= 3:
            lreg, rreg = rg(ops[1]), rg(ops[2])
        elif len(ops) == 2:
            lreg, rreg = rg(ops[0]), rg(ops[1])
        else:
            lreg = rreg = None
    if lhs_none and lreg:
        return lreg
    if rhs_none and rreg:
        return rreg
    return lreg or rreg


def diagnose(rec, img):
    global IMG
    IMG = img
    addr = int(rec["address"], 16)
    size = rec["size"]
    diag = gic.diagnose_record(rec, img)
    if "error" in diag:
        return diag
    code = img[addr - ft.FLASH: addr - ft.FLASH + size]
    insns = list(MD.disasm(code, addr))
    sites = []
    ft.derive(addr, size, img, sites=sites)
    site_by_addr = {s["at"]: s for s in sites}
    out = {}
    for bstr, info in (diag.get("blocks") or {}).items():
        reason = info.get("reason") or ""
        if "no-operand" not in reason:
            continue
        site = info.get("site") or {}
        sat = site.get("at")
        srec = site_by_addr.get(int(sat, 16)) if sat \
            else None
        if srec is None:
            out[bstr] = {"class": "OTHER",
                         "detail": "site not reproduced",
                         "site": sat}
            continue
        reg = site_none_reg(insns, srec)
        if reg is None:
            out[bstr] = {"class": "OTHER",
                         "detail": "no None register found",
                         "site": sat}
            continue
        r = name_class(classify(insns, reg, srec["at"]))
        r["site"] = sat
        r["reg"] = reg
        out[bstr] = r
    return {"blocks": out}


def population():
    recs = {}
    for f in ("gu-formed-raw-0.json",
              "gu-formed-raw-1.json"):
        raw = json.loads((CW / f).read_text())
        for a, e in raw.items():
            jd = e.get("joint_diag") or {}
            if any("(no-operand)" in v for v in jd.values()):
                recs[a] = e
    return recs


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--sample", type=int, default=100)
    ap.add_argument("--stride", type=int, default=10)
    ap.add_argument("--addrs", default=None)
    ap.add_argument("--out", default="ha-classify.json")
    args = ap.parse_args()
    pop = population()
    addrs = sorted(pop)
    if args.addrs:
        want = {f"0x{int(a, 16):08x}"
                for a in args.addrs.split(",")}
        addrs = [a for a in addrs if a in want]
    else:
        addrs = addrs[::args.stride][:args.sample]
    img = cprobe.IMAGE.read_bytes()
    outp = CW / args.out
    out = json.loads(outp.read_text()) if outp.exists() \
        else {}
    for a in addrs:
        if a in out:
            continue
        rec = {"address": a, "size": pop[a]["size"],
               "blocks_uncovered":
                   pop[a].get("blocks_uncovered") or []}
        try:
            out[a] = diagnose(rec, img)
        except Exception as e:
            out[a] = {"error": f"{type(e).__name__}: {e}"}
        outp.write_text(json.dumps(out, indent=1))
        nb = len((out[a].get("blocks") or {}))
        print(a, nb, "blocks", flush=True)
    census = Counter()
    for a, e in out.items():
        for b, info in (e.get("blocks") or {}).items():
            census[info["class"]] += 1
    print("population (no-operand records):", len(pop))
    print("classified records:", len(out))
    for c, n in census.most_common():
        print(f"  {n:5d}  {c}")


if __name__ == "__main__":
    main()
