#!/usr/bin/env python3
"""Function census of the S865 CM4 application segment — v2, traversal-based.

Why v2: a pure linear scan desynchronises in the segment's large data
regions (tables, strings, plists), and the garbage instructions it
produces there invent thousands of fake prologues and fake call
targets. This version discovers functions the way a loader/linker
sees them: by control-flow traversal from proven roots.

Method:
  Roots (all proven, see s865-app-map.md):
    * reset / main / pre-main / cache setup / scatter helpers /
      builder-cited functions;
    * interrupt-vector entries, translated from their SRAM / second-
      window runtime addresses back to flash via the scatter table
      (vector table flash copy at 0x08342828 -> SRAM 0x04000000;
      0x14200000 window <- flash 0x083394E0).
  Traversal: from each root, follow fallthrough, conditional and
  unconditional intra-function branches, and record bl/blx-immediate
  targets as new function entries (worklist to saturation).
  pc-relative literal loads mark their pool words as DATA so later
  scans never treat them as code.
  After saturation, scan still-unexplored, non-data bytes for
  push{...,lr} / push.w prologues: those become "heuristic" roots
  (functions reachable only via function pointers, typically) and are
  traversed the same way. Repeat until no new prologue appears.

  Confidence:
    * "confirmed" — a root, a vector entry, or the direct target of a
      call from traversed code. Near-certain real function starts.
    * "heuristic" — prologue-scan roots never called directly from
      traversed code. Mostly real (vtable / callback functions), with
      a residual false-positive rate from data that decodes as a
      prologue; the Ghidra sample cross-check bounds it.
  Extents are [entry, last visited instruction end]; interleaved
  literal-pool bytes inside that span are flagged (has_literal_pool).
  A bl target landing inside an already-known function is kept as an
  entry (alternate entry points are real in this codebase).

Pure static analysis; no target code is executed. Output:
census-s865.json next to this file's parent directory.
"""
import json
import struct
import sys
from collections import Counter, defaultdict
from pathlib import Path

from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
from capstone.arm import ARM_OP_IMM, ARM_OP_MEM, ARM_OP_REG
from capstone.arm_const import ARM_REG_PC

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent
IMAGE = Path.home() / "workspace/airreps/firmware/unpacked_V310.1.865.10_fota.bin.raw"
APP_RAW, APP_LEN, APP_BASE = 0xA8000, 0x19D000, 0x081CA000
APP_END = APP_BASE + APP_LEN
OUT = DECOMP / "census-s865.json"
FLASH_OF_RAW0 = 0x08122000

KNOWN = {
    0x081CA000: "reset", 0x081CA180: "scatter_copy", 0x081CA190: "scatter_zero",
    0x08261ABC: "main", 0x08266268: "pre_main", 0x08266298: "cache_setup",
    0x081E64C0: "nvdm_cksum_section", 0x081F7E14: "crc8_airoha",
}
# scatter-table translations: runtime window base -> flash source base
WINDOWS = [(0x04000000, 0x08342828, 0x243CC),   # SRAM copy (vector table + data/code)
           (0x14200000, 0x083394E0, 0x6D20),    # second window, part 1
           (0x14206D20, 0x08340200, 0x22A0)]    # second window, part 2


def translate_runtime(addr: int):
    for base, flash, size in WINDOWS:
        if base <= addr < base + size:
            f = flash + (addr - base)
            return f if APP_BASE <= f < APP_END else None
    return None


class Census:
    def __init__(self, app: bytes):
        self.app = app
        self.md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
        self.md.detail = True
        self.insns = {}               # addr -> insn (visited code only)
        self.data = set()             # addrs known to be data (literal pools)
        self.entries = {}             # addr -> set(evidence)
        self.calls = defaultdict(set) # caller entry -> callee addrs
        self.call_sites = defaultdict(list)
        self.extents = {}             # entry -> dict

    def off(self, addr): return addr - APP_BASE

    def decode(self, addr):
        if addr in self.insns:
            return self.insns[addr]
        if addr in self.data or not (APP_BASE <= addr < APP_END):
            return None
        got = list(self.md.disasm(self.app[self.off(addr):self.off(addr) + 4], addr, count=1))
        if not got:
            return None
        self.insns[addr] = got[0]
        return got[0]

    def add_entry(self, addr, evidence):
        addr &= ~1
        if APP_BASE <= addr < APP_END:
            self.entries.setdefault(addr, set()).add(evidence)
            return addr
        return None

    call_evidence = "call_target"   # set to call_target_h during heuristic phase

    def traverse(self, root):
        """CFG traversal of one function; returns extent info."""
        visited = set()
        pools = set()
        stack = [root]
        has_call = False
        max_end = root
        while stack:
            addr = stack.pop()
            while True:
                if addr in visited or addr in self.data:
                    break
                ins = self.decode(addr)
                if ins is None:
                    break
                visited.add(addr)
                max_end = max(max_end, addr + ins.size)
                m, ops = ins.mnemonic, ins.operands
                # literal pool marking
                if m.startswith("ldr") and "[pc" in ins.op_str:
                    for op in ops:
                        if op.type == ARM_OP_MEM and op.mem.base == ARM_REG_PC:
                            ea = ((addr + 4) & ~3) + op.mem.disp
                            if APP_BASE <= ea < APP_END:
                                for a in range(ea, ea + 4, 2):
                                    self.data.add(a)
                                    pools.add(a)
                nxt = addr + ins.size
                if m in ("bl", "blx") and ops and ops[0].type == ARM_OP_IMM:
                    t = self.add_entry(ops[0].imm, self.call_evidence)
                    if t is not None:
                        has_call = True
                        self.calls[root].add(t)
                        self.call_sites[t].append(addr)
                    addr = nxt
                    continue
                if m in ("blx",) :  # register-indirect call
                    has_call = True
                    addr = nxt
                    continue
                if m in ("b", "b.w") and ops and ops[0].type == ARM_OP_IMM:
                    t = ops[0].imm & ~1
                    if t == root or (APP_BASE <= t < APP_END and t not in self.entries):
                        stack.append(t)          # intra-function jump
                    else:
                        if APP_BASE <= t < APP_END:
                            has_call = True      # tail call to another entry
                            self.calls[root].add(t)
                    break
                if m.startswith("b") and m not in ("bic", "bfc", "bfi", "bkpt", "blx") \
                        and ops and ops[0].type == ARM_OP_IMM and ins.cc != 0:
                    # conditional branch: follow both paths
                    stack.append(ops[0].imm & ~1)
                    addr = nxt
                    continue
                if m in ("cbz", "cbnz") and ops and ops[-1].type == ARM_OP_IMM:
                    stack.append(ops[-1].imm & ~1)
                    addr = nxt
                    continue
                if m in ("tbb", "tbh"):
                    break  # jump table: block ends (table bytes are data)
                if m in ("pop", "pop.w") and any(o.type == ARM_OP_REG and o.reg == ARM_REG_PC for o in ops):
                    break
                if m == "bx":
                    if ins.op_str.strip() == "lr":
                        break
                    has_call = has_call or ins.op_str.strip() != "lr"
                    break
                if m.startswith("ldr") and ins.op_str.startswith("pc,"):
                    break
                if m == "mov" and ins.op_str.replace(" ", "") == "pc,lr":
                    break
                addr = nxt
        return {"visited": visited, "size": max_end - root,
                "has_call": has_call, "pools": pools, "end": max_end}


def main() -> int:
    raw = IMAGE.read_bytes()
    app = raw[APP_RAW:APP_RAW + APP_LEN]
    cz = Census(app)

    # roots: known + vector table (read from the flash copy of the table)
    vt_raw = 0x08342828 - FLASH_OF_RAW0
    vec_targets = set()
    for i in range(64):
        v = struct.unpack_from("<I", raw, vt_raw + 4 * i)[0]
        if v & 1 and v > 0x10000:
            f = translate_runtime(v & ~1)
            if f is not None:
                vec_targets.add(f)
    for a in KNOWN:
        cz.add_entry(a, "known")
    for a in sorted(vec_targets):
        cz.add_entry(a, "vector_table")

    # worklist traversal to saturation
    done = set()
    work = list(cz.entries)
    while work:
        e = work.pop()
        if e in done:
            continue
        done.add(e)
        before = set(cz.entries)
        ext = cz.traverse(e)
        cz.extents[e] = ext
        work.extend(a for a in cz.entries if a not in done and a not in before or a not in done)
        work = list(dict.fromkeys(work))

    # ---- pointer-target phase -------------------------------------------
    # RTOS task entries, callback tables and vtables reference functions
    # by address|1 stored as data words. Scan every aligned word of the
    # segment (plus scatter-window translations) for such pointers:
    # targets that decode as code become "probable" roots.
    cz.call_evidence = "call_target_p"
    ptr_roots = set()
    for off in range(0, APP_LEN - 4, 4):
        v = struct.unpack_from("<I", app, off)[0]
        if not (v & 1):
            continue
        t = v & ~1
        cand = t if APP_BASE <= t < APP_END else translate_runtime(t)
        if cand is None or cand in cz.entries or cand in cz.data:
            continue
        if cz.decode(cand) is not None:
            ptr_roots.add(cand)
    for t in sorted(ptr_roots):
        cz.add_entry(t, "pointer_target")
    work = [a for a in cz.entries if a not in done]
    while work:
        e = work.pop()
        if e in done:
            continue
        done.add(e)
        cz.extents[e] = cz.traverse(e)
        work.extend(a for a in cz.entries if a not in done)
    cz.call_evidence = "call_target"

    # prologue scan over unexplored, non-data bytes -> heuristic roots
    def scan_prologues():
        found = []
        off = 0
        while off < APP_LEN - 4:
            addr = APP_BASE + off
            if addr in cz.insns or addr in cz.data or addr in cz.entries:
                off += 2
                continue
            hw = struct.unpack_from("<H", app, off)[0]
            hw2 = struct.unpack_from("<I", app, off)[0]
            if 0xB500 <= hw <= 0xB5FF or hw2 & 0xFFFFFE00 == 0xE92D4000:
                found.append(addr)
            off += 2
        return found

    rounds = 0
    cz.call_evidence = "call_target_h"   # provenance: reachable only from heuristic roots
    while True:
        cand = scan_prologues()
        new = [c for c in cand if cz.add_entry(c, "prologue_scan")]
        if not new:
            break
        rounds += 1
        for e in new:
            if e not in done:
                done.add(e)
                cz.extents[e] = cz.traverse(e)
        # traverse may have added call targets; drain them too
        work = [a for a in cz.entries if a not in done]
        while work:
            e = work.pop()
            if e in done:
                continue
            done.add(e)
            cz.extents[e] = cz.traverse(e)
            work.extend(a for a in cz.entries if a not in done)
        if rounds > 6:
            break
    cz.call_evidence = "call_target"

    # pointer-reference signal: any aligned word in the segment holding
    # (entry|1) is evidence the entry is referenced as data (vtable,
    # callback table, vector copy) — strong for heuristic roots.
    entry_set = set(cz.entries)
    ptr_refs = Counter()
    for off in range(0, APP_LEN - 4, 4):
        v = struct.unpack_from("<I", app, off)[0]
        if v & 1 and (v & ~1) in entry_set:
            ptr_refs[v & ~1] += 1

    # build function records
    funcs = []
    for e in sorted(cz.entries):
        ext = cz.extents.get(e, {"size": 0, "has_call": False, "pools": set(), "end": e})
        ev = cz.entries[e]
        if ev & {"known", "vector_table", "call_target"}:
            conf = "confirmed"
        elif ev & {"pointer_target", "call_target_p"} or ptr_refs.get(e, 0) > 0:
            conf = "probable"
        else:
            conf = "heuristic"
        funcs.append({
            "address": e,
            "size": ext["size"],
            "leaf": not ext["has_call"],
            "calls": sorted(cz.calls.get(e, ())),
            "called_by_sites": len(cz.call_sites.get(e, [])),
            "evidence": sorted(ev),
            "confidence": conf,
            "pointer_refs": ptr_refs.get(e, 0),
            "has_literal_pool": bool(ext["pools"]),
            "name": KNOWN.get(e),
        })
    site_owner = {}
    for f in funcs:
        for a in range(f["address"], f["address"] + max(f["size"], 2)):
            site_owner.setdefault(a, f["address"])
    callers = defaultdict(set)
    for t, sites in cz.call_sites.items():
        for s in sites:
            o = site_owner.get(s)
            if o is not None and o != t:
                callers[t].add(o)
    for f in funcs:
        f["caller_count"] = len(callers.get(f["address"], ()))

    code_bytes = len(cz.insns) and sum(i.size for i in cz.insns.values())
    summary = {
        "segment": {"base": APP_BASE, "length": APP_LEN, "raw_offset": APP_RAW,
                    "image": IMAGE.name},
        "function_count_total": len(funcs),
        "function_count_confirmed": sum(1 for f in funcs if f["confidence"] == "confirmed"),
        "function_count_heuristic_only": sum(1 for f in funcs if f["confidence"] == "heuristic"),
        "function_count_probable": sum(1 for f in funcs if f["confidence"] == "probable"),
        "pointer_target_roots": len(ptr_roots),
        "heuristic_with_pointer_ref": sum(1 for f in funcs if f["confidence"] == "heuristic" and f["pointer_refs"] > 0),
        "heuristic_without_any_ref": sum(1 for f in funcs if f["confidence"] == "heuristic" and f["pointer_refs"] == 0 and f["called_by_sites"] == 0),
        "leaf_count": sum(1 for f in funcs if f["leaf"]),
        "leaf_confirmed": sum(1 for f in funcs if f["leaf"] and f["confidence"] == "confirmed"),
        "instructions_visited": len(cz.insns),
        "code_bytes_visited": code_bytes,
        "code_coverage_of_segment": round(code_bytes / APP_LEN, 4),
        "literal_pool_halfwords_marked": len(cz.data),
        "vector_table_roots": len(vec_targets),
        "prologue_scan_rounds": rounds,
        "size_buckets": dict(Counter(
            "<=16" if f["size"] <= 16 else "17-32" if f["size"] <= 32 else
            "33-64" if f["size"] <= 64 else "65-128" if f["size"] <= 128 else
            "129-256" if f["size"] <= 256 else "257-1024" if f["size"] <= 1024 else ">1024"
            for f in funcs)),
        "tiers_initial": {
            "identified/bounded": len(funcs),
            "decompiled-to-C": 0,
            "byte-identical-recompiled": 1,      # scatter_copy, harness PASS
            "semantically-verified-only": 1,     # nvdm_cksum_section, 320/320
        },
        "method": ("CFG traversal from proven roots (known entries + scatter-translated "
                   "vector-table entries); bl/blx targets become entries; pc-relative "
                   "literal pools marked as data; saturation, then prologue scan of "
                   "unexplored non-data bytes for pointer-only functions (heuristic tier), "
                   "traversed likewise; repeat to fixpoint"),
        "confidence_notes": [
            "Confirmed = root, vector entry, or direct call target of traversed code: "
            "near-certain function starts; extents cover all traversed paths.",
            "Heuristic = found only by the residual prologue scan (never directly called "
            "from traversed code): mostly genuine callback/vtable functions; a residual "
            "false-positive rate from data decoding as push{lr} remains and is bounded "
            "by the Ghidra sample cross-check.",
            "Extent size spans entry..last visited instruction and includes interleaved "
            "literal-pool bytes (flagged has_literal_pool); functions whose jump tables "
            "(tbb/tbh) hide paths may be under-extended.",
            "Functions reachable only through computed jumps with no prologue and no "
            "direct call are missed: the count is a defensible lower bound for real "
            "functions plus a bounded heuristic margin.",
        ],
    }
    OUT.write_text(json.dumps({"summary": summary, "functions": funcs}, indent=1))
    print(json.dumps(summary, indent=1))
    print(f"wrote {OUT}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
