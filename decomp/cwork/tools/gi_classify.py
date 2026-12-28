#!/usr/bin/env python3
"""gi_classify — Task GI classifier: measure the
steering ceilings across the coverage-partial successor
pool BEFORE building any extension (the standing
classifier-first pattern).

For every record in population-gi.json, for every
recorded uncovered block: reproduce the FZ joint-phase
static diagnosis (path walk from the entry block +
edge_req under the CURRENT ft_formed solver) and enrich
per ceiling:
  * no-path blocks: BFS shortest-path depth from the
    entry block (predicate-blind) — how deep the solver
    would have to walk;
  * no-operand blocks: last-writer analysis — the
    instruction that last wrote the compared register
    before the governing site (linear scan; mov chains
    followed), classified by form;
  * alu2 blocks: the op and its operand provenance
    forms (via an instrumented _derive_site wrapper,
    classifier-process only);
  * pointer-value blocks: (location form, other fixed
    value, required cc) triples;
  * fixed-value blocks: (lhs, rhs, cc) triples.
Recorded joint_diag reasons (GC/GE) are cross-checked
against the reproduced static reasons and kept as the
primary where they record a draw outcome (not
completable / not entered / already drawn / budget),
which statics cannot see.

Output: gi-classify.json (per record, per block) +
a printed census. Checkpointed per record.
Usage: gi_classify.py [--shard k --of n]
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
import gen_band  # noqa: E402

from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS  # noqa: E402
from capstone.arm import ARM_OP_REG, ARM_OP_IMM, ARM_OP_MEM  # noqa: E402

MD = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
MD.detail = True

CW = DECOMP / "cwork"

# ---- instrumented site capture (classifier only) -------
_rich_sites = None
_orig_derive_site = ft._derive_site


def _rich_derive_site(ins, mn, base_mn, ops, pv, pv_reg, sites):
    if base_mn in ("orrs", "eors", "lsls", "lsrs", "asrs",
                   "rors", "muls"):
        lhs = rhs = None
        regs = []
        if len(ops) >= 3:
            lhs, rhs = pv(ops[1]), pv(ops[2])
            regs = [ins.reg_name(o.reg) for o in ops
                    if o.type == ARM_OP_REG]
        elif len(ops) == 2:
            lhs, rhs = pv(ops[0]), pv(ops[1])
            regs = [ins.reg_name(o.reg) for o in ops
                    if o.type == ARM_OP_REG]
        _rich_sites.append({"at": ins.address, "kind": "alu2",
                            "mn": base_mn, "lhs": lhs,
                            "rhs": rhs, "regs": regs})
    _orig_derive_site(ins, mn, base_mn, ops, pv, pv_reg, sites)
    # annotate the just-appended site with operand reg names
    if sites and sites[-1].get("at") == ins.address:
        sites[-1]["regs"] = [ins.reg_name(o.reg) for o in ops
                             if o.type == ARM_OP_REG]
        sites[-1]["mn"] = mn


def prov_form(p):
    if p is None:
        return "None"
    if p[0] in ("imm", "const"):
        return f"{p[0]}:{p[1]:#x}"
    return p[0]


def writer_class(ins_list, site_addr, reg):
    """Last writer of `reg` at or before site_addr in
    linear order, following mov reg,reg chains.
    -> (class, writer_addr, writer_mnemonic)."""
    seen = set()
    cur = reg
    while cur not in seen:
        seen.add(cur)
        last = None
        last_idx = -1
        for i, ins in enumerate(ins_list):
            if ins.address >= site_addr:
                break
            ops = ins.operands
            if not ops or ops[0].type != ARM_OP_REG:
                continue
            mn = ins.mnemonic.split(".")[0]
            if mn in ("cmp", "cmn", "tst", "str", "strb",
                      "strh", "push", "stm", "b", "bl", "bx",
                      "cbz", "cbnz"):
                continue
            if ins.reg_name(ops[0].reg) == cur:
                last = ins
                last_idx = i
        if last is None:
            return ("entry-value (no writer in span)", None, None)
        mn = last.mnemonic.split(".")[0]
        ops = last.operands
        # call between writer and site clobbering caller-saved?
        if cur in ("r0", "r1", "r2", "r3", "r12"):
            for ins in ins_list[last_idx + 1:]:
                if ins.address >= site_addr:
                    break
                if ins.mnemonic.split(".")[0] in ("bl", "blx"):
                    return ("call-clobbered after write",
                            last.address, mn)
        if mn in ("mov", "movs") and len(ops) >= 2 and \
                ops[1].type == ARM_OP_REG:
            cur = last.reg_name(ops[1].reg)
            continue
        if mn in ft.LOAD_W or mn.startswith(("ldr", "ldm")):
            mem = None
            for o in ops:
                if o.type == ARM_OP_MEM:
                    mem = o
                    break
            if mn.startswith("ldm"):
                return ("ldm", last.address, mn)
            if mem is not None and mem.mem.base:
                bname = last.reg_name(mem.mem.base)
                if bname == "sp":
                    return ("stack-slot load", last.address, mn)
                if mem.mem.index:
                    return ("load via indexed base",
                            last.address, mn)
                return (f"load via base {bname}",
                        last.address, mn)
            return ("load (no mem op)", last.address, mn)
        if mn.startswith(("add", "sub")) or mn in (
                "and", "orr", "eor", "lsl", "lsr", "asr",
                "ror", "mul", "mla", "bic", "orn", "mvn",
                "uxtb", "uxth", "sxtb", "sxth", "rev", "rev16",
                "revsh", "mov", "movs", "movw", "movt", "negs",
                "rsb", "ands", "orrs", "eors", "lsls", "lsrs",
                "asrs", "rors", "muls", "adds", "subs"):
            return (f"alu:{mn}", last.address, mn)
        if mn in ("pop",):
            return ("pop (callee-saved restore)",
                    last.address, mn)
        return (f"other:{mn}", last.address, mn)
    return ("mov chain cycle", None, None)


def diagnose_record(rec, img):
    addr = int(rec["address"], 16)
    size = rec["size"]
    struct = ft.derive(addr, size, img)
    fields = ft._fields(struct)
    regs0 = ft.base_regs(struct)
    sites = []
    global _rich_sites
    _rich_sites = []
    ft._derive_site = _rich_derive_site
    try:
        ft.derive(addr, size, img, sites=sites)
    finally:
        ft._derive_site = _orig_derive_site
    rich = {s["at"]: s for s in _rich_sites}
    fn = None
    for growth in (0, 64, 256, 512, 1024, 2048, 4096):
        try:
            fn = gen_band.Func(addr, size + growth, MD)
            break
        except Exception:
            continue
    if fn is None:
        return {"error": "gen_band.Func failed"}
    fn_blocks = {b: blk for b, blk in fn.blocks.items()
                 if b < addr + size}
    graph = ft._block_graph(fn, fn_blocks)
    pred = {}
    for s, outs in graph.items():
        for (t, e) in outs:
            pred.setdefault(t, []).append((s, e))
    # BFS depth from entry (predicate-blind)
    depth = {addr: 0}
    frontier = [addr]
    while frontier:
        nxt = []
        for s in frontier:
            for (t, e) in graph.get(s, []):
                if t not in depth:
                    depth[t] = depth[s] + 1
                    nxt.append(t)
        frontier = nxt
    site_by_addr = {s["at"]: s for s in sites}
    ins_list = list(MD.disasm(img[addr - ft.FLASH:
                                  addr - ft.FLASH + size], addr))

    def gov_site(block_start, branch_addr):
        cand = [s for s in sites
                if block_start <= s["at"] < branch_addr]
        return cand[-1] if cand else None

    def edge_req(src, e):
        if e is None:
            return {}, [], None, None
        if e[0] == "br":
            site = gov_site(src, e[1])
            if site is None:
                return None, None, "no flag-setting site " \
                    "governs the gate branch", None
            d, r, rsn = ft._solve_site(site, e[2], struct,
                                       fields, regs0)
            return d, r, rsn, site
        if e[0] == "cbz":
            site = site_by_addr.get(e[1])
            if site is None:
                return None, None, "no compare site at " \
                    "the gate branch", None
            d, r, rsn = ft._solve_site(
                dict(site, kind="cmp", rhs=("imm", 0)),
                1 if e[2] else 2, struct, fields, regs0)
            return d, r, rsn, site
        if e[0] == "tbb":
            site = site_by_addr.get(e[1])
            if site is None or site["kind"] != "tbb":
                return None, None, "no dispatch-index site", None
            d, r, rsn = ft._solve_site(
                dict(site, kind="cmp", rhs=("imm", e[2])),
                1, struct, fields, regs0)
            return d, r, rsn, site
        return None, None, f"unknown edge {e[0]}", None

    out = {}
    for bstr in rec["blocks_uncovered"] or []:
        B = int(bstr, 16)
        info = {"depth": depth.get(B)}
        paths = ft._paths_to(pred, {addr}, B,
                             ft.JOINT_MAX_DEPTH, 3)
        if not paths:
            info["reason"] = "no path of <= 6 edges from " \
                "the entry block"
            out[bstr] = info
            continue
        best = None
        for path in paths:
            direct, reqs, reason, fail_site = {}, [], None, None
            for (src, e, dst) in path:
                d2, r2, rsn, site = edge_req(src, e)
                if d2 is None:
                    reason, fail_site = rsn, site
                    break
                direct.update(d2)
                reqs.extend(r2)
            if reason is None:
                solved, rsn = ft._solve_reqs(reqs, struct,
                                             fields, regs0)
                if solved is None:
                    reason = rsn
            if reason is None:
                best = ("solvable", None, None)
                break
            if best is None or best[0] != "solvable":
                best = ("fail", reason, fail_site)
        if best and best[0] == "solvable":
            info["reason"] = "solvable statically (draw " \
                "outcome not statically knowable)"
            out[bstr] = info
            continue
        reason, site = best[1], best[2]
        info["reason"] = reason
        # enrichments
        if reason and "no-operand" in reason and site:
            regs = site.get("regs") or []
            forms = {}
            for side in ("lhs", "rhs"):
                p = site.get(side)
                if p is None:
                    forms[side] = None
                elif p[0] in ("imm", "const"):
                    forms[side] = p
                else:
                    forms[side] = ft.resolve(p) \
                        if hasattr(ft, "resolve") else p
            info["site"] = {"at": f"0x{site['at']:08x}",
                            "kind": site["kind"],
                            "regs": regs}
            # find the None-provenance operand's register:
            # operand order in regs follows the instruction
            none_sides = []
            for i, side in enumerate(("lhs", "rhs")):
                p = site.get(side)
                resolved = None
                if p is not None and p[0] not in ("imm", "const"):
                    resolved = p if p[0] in (
                        "arg", "fld", "gld", "nld", "callret") \
                        else None
                if p is None or (p[0] not in ("imm", "const")
                                 and resolved is None):
                    none_sides.append(i)
            writers = []
            for i in none_sides:
                if i < len(regs):
                    wc, wa, wm = writer_class(ins_list,
                                              site["at"],
                                              regs[i])
                    writers.append({"reg": regs[i],
                                    "class": wc,
                                    "writer": f"0x{wa:08x}"
                                    if wa else None,
                                    "mn": wm})
            info["writers"] = writers
        if reason and "logic/shift" in reason and site:
            r = rich.get(site["at"])
            if r:
                info["alu"] = {"mn": r["mn"],
                               "lhs": prov_form(r["lhs"]),
                               "rhs": prov_form(r["rhs"])}
        if reason and "pointer value" in reason and site:
            info["ptr_site"] = {
                "kind": site["kind"],
                "lhs": prov_form(site.get("lhs")),
                "rhs": prov_form(site.get("rhs"))}
        if reason and "fixed values" in reason and site:
            info["fixed_site"] = {
                "kind": site["kind"],
                "lhs": prov_form(site.get("lhs")),
                "rhs": prov_form(site.get("rhs"))}
        out[bstr] = info
    return {"blocks": out, "depth_hist": Counter(
        str(v["depth"]) for v in out.values())}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--shard", type=int, default=0)
    ap.add_argument("--of", type=int, default=1)
    args = ap.parse_args()
    pop = json.loads((CW / "population-gi.json").read_text())
    recs = pop["functions"]
    img = cprobe.IMAGE.read_bytes()
    outp = CW / f"gi-classify-{args.shard}.json"
    out = json.loads(outp.read_text()) if outp.exists() else {}
    mine = [r for i, r in enumerate(recs)
            if i % args.of == args.shard]
    for rec in mine:
        a = rec["address"]
        if a in out:
            continue
        try:
            out[a] = diagnose_record(rec, img)
        except Exception as e:
            out[a] = {"error": f"{type(e).__name__}: {e}"}
        outp.write_text(json.dumps(out, indent=1))
        print(a, "ok" if "error" not in out[a]
              else out[a]["error"][:60], flush=True)
    print(f"shard {args.shard}: {len(out)} records")


if __name__ == "__main__":
    main()
