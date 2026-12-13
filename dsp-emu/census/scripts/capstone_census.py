#!/usr/bin/env python3
"""Seeded recursive-descent Xtensa decode with Capstone 6 (independent
second decoder for the DSP census; Ghidra is the reference decoder).

Method
------
* Start from the seed sets built by prep_seeds.py (function starts,
  ENTRY-pattern scan, address-taken pointer scan, ELF entry/ctors/
  relocations for the DSOs).
* Decode function by function: follow fallthrough, conditional-branch
  targets, direct call targets (registered as callees, not absorbed)
  and jump targets. Indirect calls/jumps end the static path.
* Fixpoint: call/jump targets that decode as ENTRY and are not known
  function starts become new function seeds; L32R literal words that
  point into the code region (under the proven runtime-view deltas for
  the raw images, directly for the DSO ELFs) become address-taken
  seeds and are walked as orphan code.
* Every byte of the code region ends up classified: instruction /
  data (literal pool or pointer-claimed) / undecided. Undecided runs
  are emitted for the coverage audit.

Capstone 6 notes: PC-relative flow targets print in op_str as
". +0xNNN" / ". -0xNNN" relative to the instruction address (verified
against Ghidra on beqz/j/call samples); L32R prints its literal-pool
address as ". 0xXXXX". Capstone's Xtensa backend has NO HiFi AE
instruction definitions (LLVM-derived) — like Ghidra it will fail or
mis-decode AE encodings; disagreements are census signal, not noise.

Usage: capstone_census.py <seed-json> <out-prefix>
Requires: capstone >= 6.0 (CS_ARCH_XTENSA).
"""
import json
import re
import struct
import sys
from collections import Counter, defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from xtensa_elf import parse_elf, section_bytes  # noqa: E402

import capstone
from capstone import Cs, CS_ARCH_XTENSA, CS_MODE_LITTLE_ENDIAN

RET = {"ret", "retw", "ret.n", "retw.n", "rfe", "rfi", "rfde", "rfdd",
       "rfwo", "rfwu"}
REL_RE = re.compile(r"\.\s*([+-]0x[0-9a-fA-F]+)")
ABS_RE = re.compile(r"\.\s*(0x[0-9a-fA-F]+)")


class Image:
    """Byte source + address mapping for one census image."""

    def __init__(self, spec):
        self.spec = spec
        self.name = spec["image"]
        raw = Path(spec["file"]).read_bytes()
        if spec["kind"] == "raw":
            self.data = raw
            self.base = 0            # address == file offset
            lo, hi = spec["region"]
            self.region = (lo, hi)
            self.view_deltas = (0x08014000, 0x08010000, 0x841F0000)
        else:
            elf = parse_elf(raw)
            secs = {s["name"]: s for s in elf["sections"]}
            text = secs[".text"]
            self.data = section_bytes(raw, text)
            self.base = spec["ghidra_base"] + text["addr"]
            self.region = (self.base, self.base + text["size"])
            self.view_deltas = None  # DSO pointers are plain vaddrs
            self.elf = elf
        self.md = Cs(CS_ARCH_XTENSA, CS_MODE_LITTLE_ENDIAN)
        self.md.detail = False

    def bytes_at(self, addr, n):
        off = addr - self.base
        if off < 0 or off >= len(self.data):
            return None
        return self.data[off:off + n]

    def word_at(self, addr):
        b = self.bytes_at(addr, 4)
        if b is None or len(b) < 4:
            return None
        return struct.unpack("<I", b)[0]

    def in_region(self, addr):
        return self.region[0] <= addr < self.region[1]

    densx = False  # set by main() when --densx is passed

    def decode1(self, addr):
        """Return (size, mnemonic, op_str) or None."""
        b = self.bytes_at(addr, 4)
        if not b:
            return None
        for ins in self.md.disasm(b, addr, count=1):
            return (ins.size, ins.mnemonic, ins.op_str)
        if self.densx and (b[0] & 0x0F) in range(0x8, 0xE) and len(b) >= 2:
            # Unmodelled code-density encoding. The Xtensa length
            # rule is architectural: op0 in 8..D => 16-bit
            # instruction, whether or not the decoder knows the
            # operation. Record it as an opaque density slot.
            return (2, "dens?", "")
        return None

    def ptr_targets(self, word):
        """Code-region addresses a stored word may point at."""
        out = []
        if self.view_deltas is None:
            v = word + self.base  # stored vaddr -> ghidra-space addr
            if self.in_region(v):
                out.append(v)
        else:
            for d in self.view_deltas:
                t = word - d
                if self.in_region(t):
                    out.append(t)
        return out


def flow_successors(ins, addr):
    """(successors, call_targets) from a decoded instruction tuple."""
    size, m, op_str = ins
    fall = addr + size
    if m in RET or m == "jx":
        return [], []
    rel = REL_RE.search(op_str)
    tgt = addr + int(rel.group(1), 16) if rel else None
    if m.startswith("callx"):
        return [fall], []
    if m.startswith("call"):
        return [fall], ([tgt] if tgt is not None else [])
    if m == "j":
        return ([tgt] if tgt is not None else []), []
    if m[0] == "b" and m not in ("break", "break.n"):
        out = [fall]
        if tgt is not None:
            out.append(tgt)
        return out, []
    if m.startswith("loop"):
        out = [fall]
        if tgt is not None:
            out.append(tgt)
        return out, []
    return [fall], []


class Census:
    def __init__(self, spec):
        self.img = Image(spec)
        self.insns = {}            # addr -> (size, mnemonic)
        self.func_of = {}          # insn addr -> function entry (or None)
        self.functions = {}        # entry -> {"insns": int, "hist": Counter}
        self.call_edges = Counter()
        self.literal_words = set()  # addresses claimed as literal data
        self.bad_seeds = []         # seeds that did not decode
        self.indirect = Counter()   # callx/jx sites by mnemonic

    def walk(self, start, func_entry):
        """Recursive-descent walk from `start`. Returns new ENTRY
        function candidates discovered via call targets."""
        img = self.img
        new_funcs = []
        stack = [start]
        while stack:
            a = stack.pop()
            if a in self.insns or not img.in_region(a):
                continue
            ins = img.decode1(a)
            if ins is None:
                continue
            self.insns[a] = (ins[0], ins[1])
            if func_entry is not None:
                self.func_of[a] = func_entry
                f = self.functions[func_entry]
                f["insns"] += 1
                f["hist"][ins[1]] += 1
            if ins[1] == "l32r":
                mabs = ABS_RE.search(ins[2])
                if mabs:
                    lit = int(mabs.group(1), 16)
                    self.literal_words.add(lit)
                    w = img.word_at(lit)
                    if w is not None:
                        for t in img.ptr_targets(w):
                            if t not in self.insns:
                                stack.append(t)
                                if t not in self.func_of:
                                    self.func_of.setdefault(t, func_entry)
            if ins[1].startswith("callx") or ins[1] == "jx":
                self.indirect[ins[1]] += 1
            succ, calls = flow_successors(ins, a)
            for t in calls:
                self.call_edges[(func_entry, t)] += 1
                if t in self.functions or t in self.insns:
                    continue
                probe = img.decode1(t) if img.in_region(t) else None
                if probe is not None and probe[1] == "entry":
                    new_funcs.append(t)
                elif probe is not None:
                    stack.append(t)  # mid-function tail: walk as orphan
                    self.func_of.setdefault(t, func_entry)
            for s in succ:
                if s in self.functions and s != func_entry:
                    continue  # fell into another function's entry
                stack.append(s)
        return new_funcs

    def run(self):
        spec = self.img.spec
        func_seeds = list(spec["func_seeds"])
        extra = list(spec["extra_seeds"])
        if self.img.spec["kind"] == "elf":
            base = self.img.base
            func_seeds = [s + base for s in func_seeds]
            extra = [s + base for s in extra]
        queue = list(func_seeds)
        seen_funcs = set()
        while queue:
            entry = queue.pop(0)
            if entry in seen_funcs or entry in self.insns:
                continue
            seen_funcs.add(entry)
            probe = self.img.decode1(entry)
            if probe is None:
                self.bad_seeds.append(entry)
                continue
            self.functions[entry] = {"insns": 0, "hist": Counter()}
            queue.extend(self.walk(entry, entry))
        for s in extra:
            if s in self.insns:
                continue
            probe = self.img.decode1(s)
            if probe is None:
                self.bad_seeds.append(s)
                continue
            self.walk(s, None)
        # Linear-sweep fill: Ghidra (the reference) disassembles
        # linearly through function bodies once a function exists,
        # reaching blocks a pure flow walk cannot (computed-jump
        # targets, blocks past an instruction this decoder rejects).
        # Mirror that so the cross-check covers the same ground.
        func_seed_set = set(func_seeds)
        for entry in func_seeds:
            if entry not in self.functions:
                self.functions.setdefault(entry,
                                          {"insns": 0, "hist": Counter()})
            cursor = entry
            steps = 0
            while self.img.in_region(cursor) and steps < 8192:
                if cursor in self.insns:
                    cursor += self.insns[cursor][0]
                    steps += 1
                    continue
                if cursor in func_seed_set and cursor != entry:
                    break
                ins = self.img.decode1(cursor)
                if ins is None:
                    break
                self.insns[cursor] = (ins[0], ins[1])
                self.func_of.setdefault(cursor, entry)
                f = self.functions[entry]
                f["insns"] += 1
                f["hist"][ins[1]] += 1
                cursor += ins[0]
                steps += 1
        # orphan walks may have revealed new functions; one more pass
        again = [a for a, (sz, m) in list(self.insns.items())
                 if m == "entry" and a not in self.functions]
        for entry in again:
            self.functions.setdefault(entry, {"insns": 0,
                                              "hist": Counter()})
        return self

    def coverage(self):
        lo, hi = self.img.region
        cls = bytearray(hi - lo)  # 0 undecided, 1 insn, 2 data
        for a, (sz, _m) in self.insns.items():
            for k in range(a, min(a + sz, hi)):
                cls[k - lo] = 1
        for a in self.literal_words:
            if self.img.in_region(a):
                for k in range(a, min(a + 4, hi)):
                    if cls[k - lo] == 0:
                        cls[k - lo] = 2
        runs = []
        a = lo
        while a < hi:
            c = cls[a - lo]
            b = a
            while b < hi and cls[b - lo] == c:
                b += 1
            runs.append((a, b - a, c))
            a = b
        return cls, runs


def main():
    argv = [a for a in sys.argv[1:] if not a.startswith("--")]
    spec = json.loads(Path(argv[0]).read_text())
    out_prefix = argv[1]
    cen = Census(spec)
    cen.img.densx = "--densx" in sys.argv
    cen.run()
    cls, runs = cen.coverage()
    lo, hi = cen.img.region
    hist = Counter()
    for _a, (_sz, m) in cen.insns.items():
        hist[m] += 1
    n_insn_bytes = sum(1 for c in cls if c == 1)
    n_data_bytes = sum(1 for c in cls if c == 2)
    gaps = [(a, n) for a, n, c in runs if c == 0]
    result = {
        "image": cen.img.name,
        "decoder": f"capstone {capstone.__version__}",
        "region": [lo, hi],
        "region_bytes": hi - lo,
        "instructions": len(cen.insns),
        "distinct_mnemonics": len(hist),
        "histogram": dict(hist.most_common()),
        "functions_walked": len(cen.functions),
        "insn_bytes": n_insn_bytes,
        "data_bytes_literal_claimed": n_data_bytes,
        "undecided_bytes": (hi - lo) - n_insn_bytes - n_data_bytes,
        "coverage_pct_insn_bytes": round(100.0 * n_insn_bytes / (hi - lo), 3),
        "bad_seeds": len(cen.bad_seeds),
        "indirect_sites": dict(cen.indirect),
        "gap_runs": len(gaps),
        "gap_bytes_total": sum(n for _a, n in gaps),
        "largest_gaps": sorted(gaps, key=lambda g: -g[1])[:40],
    }
    Path(out_prefix + ".summary.json").write_text(json.dumps(result, indent=1))
    with open(out_prefix + ".insns.tsv", "w") as f:
        f.write("addr\tsize\tmnemonic\tfunc\n")
        for a in sorted(cen.insns):
            sz, m = cen.insns[a]
            f.write(f"{a:#x}\t{sz}\t{m}\t{cen.func_of.get(a, '')}\n")
    with open(out_prefix + ".funcs.tsv", "w") as f:
        f.write("func_entry\tinsns\tdistinct_mnemonics\n")
        for e in sorted(cen.functions):
            d = cen.functions[e]
            f.write(f"{e:#x}\t{d['insns']}\t{len(d['hist'])}\n")
    with open(out_prefix + ".gaps.tsv", "w") as f:
        f.write("addr\tlen\n")
        for a, n in gaps:
            f.write(f"{a:#x}\t{n}\n")
    print(f"{cen.img.name}: insns={len(cen.insns)} mnemonics={len(hist)} "
          f"funcs={len(cen.functions)} insn_bytes={n_insn_bytes} "
          f"({result['coverage_pct_insn_bytes']}%) undecided="
          f"{result['undecided_bytes']} bad_seeds={len(cen.bad_seeds)}")


if __name__ == "__main__":
    main()
