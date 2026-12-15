#!/usr/bin/env python3
"""VMA-linked asm-exact promotion for non-leaf CM4 functions (Task U).

The batch pipeline's object-only path (tools/pipeline.py) cannot
express functions with external BL calls and literal pools: the
extracted object section carries unresolved relocations and no VMA.
This tool is the generalisation of the route Task R proved by hand
in src/ultra/ (assemble -> link at the real flash VMA with the
external targets bound by address -> byte-compare over the full
span, code + pad + literal pool).

Method per function:
  1. Analyse: linear-disassemble from the entry with capstone,
     skipping literal-pool slots as they become known (an LDR
     literal's target is always ahead of it, so by the time the
     decode reaches a pool word it has already been referenced).
     Jump tables (tbb/tbh) are sized from their own entries.
     External branch/call targets become ext_<addr> symbols.
  2. Render GNU-as source in the tree's STYLE.md shape: real
     assembly for every code byte; raw .word/.byte emission ONLY
     for (a) literal-pool slots referenced by the code, (b) tbb/tbh
     table bytes, (c) alignment padding of <=3 bytes made of
     0x0000/0xBF00 halfwords. Any other undecoded byte, any gap,
     any branch leaving the extent that is not a call/tail-call,
     and any pool reference outside the extent makes the function
     RESIST: it is reported, not forced.
  3. Verify standalone: assemble, link at the entry VMA with the
     ext symbols bound, objcopy, byte-compare against the image
     over the analysed span. Only a byte-identical span is a
     promotion candidate.

The ledger verdict still comes from tools/pipeline.py, which has a
matching VMA mode for manifest entries carrying "vma_span".

Usage:
  gen_asm_vma.py --addr 0x0825CDB4 [--span N] [--out staging_dir]
  gen_asm_vma.py --tags [--limit N] [--subsystem NAME]  (batch over
                 tags-high-interest.json in the task's priority
                 order; writes staging candidates + a JSON report)

Run with the decomp-tools venv python (capstone):
  ~/workspace/airreps/decomp-tools/venv/bin/python tools/gen_asm_vma.py ...
"""
import argparse
import json
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent
sys.path.insert(0, str(HERE))
import pipeline as P  # noqa: E402

from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS  # noqa: E402
from capstone.arm import (ARM_OP_IMM, ARM_OP_MEM, ARM_OP_REG,  # noqa: E402
                          ARM_REG_PC)

TC_BIN = P.TC_BIN
AS = str(TC_BIN / "arm-none-eabi-as")
LD = str(TC_BIN / "arm-none-eabi-ld")
OBJCOPY = str(TC_BIN / "arm-none-eabi-objcopy")
NM = str(TC_BIN / "arm-none-eabi-nm")

CCNAMES = {1: "eq", 2: "ne", 3: "hs", 4: "lo", 5: "mi", 6: "pl", 7: "vs",
           8: "vc", 9: "hi", 10: "ls", 11: "ge", 12: "lt", 13: "gt", 14: "le"}
PAD_HALFWORDS = {0x0000, 0xBF00}


class Resist(Exception):
    pass


def img_bytes(image, addr, n):
    return image[addr - P.FLASH_OF_RAW0: addr - P.FLASH_OF_RAW0 + n]


def pc_base(insn_addr):
    return (insn_addr + 4) & ~3


class Insn:
    """A walked instruction: capstone fields plus the effective
    condition code. Capstone applies IT-block predication only when
    disassembling a continuous stream, so the walker consumes a
    chunked stream (see analyse) and stamps each instruction with
    the cc capstone reported for it in-stream."""
    __slots__ = ("address", "size", "mnemonic", "op_str", "cc",
                 "operands")

    def __init__(self, cs_insn):
        self.address = cs_insn.address
        self.size = cs_insn.size
        self.mnemonic = cs_insn.mnemonic
        self.op_str = cs_insn.op_str
        self.cc = cs_insn.cc
        self.operands = cs_insn.operands


def analyse(addr, size_hint, image, next_start):
    """Linear decode with pool skipping. Returns a dict:
    insns: [Insn], pool: {addr: size}, tables: [(start, bytes)],
    externs: {target_addr}, extent: total span length,
    code_end: end of last instruction."""
    max_end = min(next_start if next_start else addr + 0x10000,
                  addr + 0x10000)
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    insns = []
    pool = {}
    tables = []
    table_cover = {}   # addr -> True for table bytes
    pads = {}          # addr -> bytes (alignment pads found mid-walk)
    late_pool = {}     # pool slots referenced only after their address
    externs = set()
    internal_targets = set()
    pc = addr
    stop = None
    stream = {}        # addr -> Insn from the current chunk
    it_left = 0        # predicated instructions remaining (stream mode)

    def refill(frm):
        """(Re)disassemble a chunk starting at frm; returns the
        number of contiguous instructions decoded."""
        stream.clear()
        cur = frm
        raw = img_bytes(image, frm, max_end - frm)
        n = 0
        for cs_insn in md.disasm(raw, frm):
            if cs_insn.address != cur:
                break
            stream[cs_insn.address] = Insn(cs_insn)
            cur += cs_insn.size
            n += 1
        return n

    while pc < max_end:
        if pc in pool:
            pc += pool[pc]
            continue
        if pc in table_cover:
            pc += 1
            continue
        if pc % 2 == 1:
            # halfword alignment pad (e.g. after an odd-length tbb
            # table): a single 0x00 byte; anything else is a resist
            if img_bytes(image, pc, 1) != b"\x00":
                raise Resist(f"odd address 0x{pc:08X} not a zero pad")
            pads[pc] = b"\x00"
            pc += 1
            stream.clear()   # chunk decode cannot span a pad
            continue
        ins = stream.get(pc)
        if ins is None:
            if it_left > 0:
                raise Resist(f"stream diverges inside an IT block "
                             f"at 0x{pc:08X}")
            if refill(pc) == 0:
                stop = f"decode fails at 0x{pc:08X}"
                break
            ins = stream[pc]
        m = ins.mnemonic
        if (m.startswith("it") and m[2:] and
                all(c in "te" for c in m[2:])) or m == "it":
            it_left = max(1, len(m) - 1)
        elif it_left > 0:
            it_left -= 1
        # pc-relative memory operand -> literal pool slot
        for op in ins.operands:
            if op.type == ARM_OP_MEM and op.mem.base == ARM_REG_PC:
                tgt = pc_base(pc) + op.mem.disp
                if m in ("tbb", "tbh"):
                    continue  # handled below as a table
                stem0 = m.split(".")[0]
                for suf in ("eq", "ne", "hs", "lo", "mi", "pl", "vs", "vc",
                            "hi", "ls", "ge", "lt", "gt", "le"):
                    if stem0.endswith(suf) and len(stem0) > len(suf) + 2:
                        stem0 = stem0[:-len(suf)]
                        break
                width = 4
                if stem0 in ("ldrb", "ldrsb", "strb"):
                    width = 1
                elif stem0 in ("ldrh", "ldrsh", "strh"):
                    width = 2
                elif stem0 in ("ldrd", "strd"):
                    width = 8
                elif stem0 == "vldr":
                    width = 8 if ins.op_str.startswith("d") else 4
                if tgt > pc:
                    pool[tgt] = max(pool.get(tgt, 0), width)
                elif tgt < addr:
                    # a previous function's pool, shared: the load
                    # renders verbatim (its encoding does not depend
                    # on the target's bytes); nothing to emit here.
                    externs.add(tgt)
                else:
                    # pool slot earlier in this same extent (shared
                    # pool ahead of the code): only OK if the walk
                    # did not already decode those bytes as code —
                    # checked in the coverage audit via late_pool.
                    late_pool[tgt] = max(late_pool.get(tgt, 0), width)
        if m in ("tbb", "tbh"):
            base = pc + 4
            step = 1 if m == "tbb" else 2
            raw = img_bytes(image, base, 2 * 128)

            def entry(i):
                if step == 1:
                    return base + 2 * raw[i]
                return base + 2 * struct.unpack_from("<H", raw, 2 * i)[0]

            def valid(t, i):
                return t != base and addr <= t < max_end and \
                    not (base <= t < base + step * (i + 1))

            # primary sizing: the compiler's own bound check — a
            # cmp on the index register, guarded by a conditional
            # branch over the switch, in the instructions just
            # before the tbb (the standard ARM Compiler pattern:
            # cmp rN, #k ; bhi default ; tbb [pc, rN] -> k+1 cases)
            n = None
            idx_reg = None
            for op in ins.operands:
                if op.type == ARM_OP_MEM:
                    idx_reg = op.mem.index
            if idx_reg is not None:
                recent = insns[-8:]
                for j in range(len(recent) - 1, -1, -1):
                    ci = recent[j]
                    if ci.mnemonic.split(".")[0] == "cmp" and \
                            len(ci.operands) == 2 and \
                            ci.operands[0].type == ARM_OP_REG and \
                            ci.operands[0].reg == idx_reg and \
                            ci.operands[1].type == ARM_OP_IMM:
                        guarded = any(
                            b.mnemonic.startswith("b") and
                            not b.mnemonic.startswith(
                                ("bic", "bfc", "bfi", "bkpt")) and
                            b.cc not in (0, 15) and
                            b.operands and
                            b.operands[-1].type == ARM_OP_IMM and
                            (b.operands[-1].imm & ~1) > pc
                            for b in recent[j + 1:])
                        if guarded:
                            cand = ci.operands[1].imm + 1
                            if 0 < cand <= 128 and all(
                                    valid(entry(i), i)
                                    for i in range(cand)):
                                n = cand
                        break
            if n is None:
                # fallback: size by entry validity — an entry is
                # valid while its target is a plausible case target
                # (inside the window, not the table base, not inside
                # the table). The boundary audit + byte-compare
                # remain the final gate.
                n = 0
                for i in range(128):
                    if not valid(entry(i), i):
                        break
                    n += 1
            if n == 0:
                raise Resist("tbb/tbh table cannot be sized")
            targets = [entry(i) for i in range(n)]
            tbytes = img_bytes(image, base, step * n)
            tables.append((base, tbytes))
            for i in range(step * n):
                table_cover[base + i] = True
            for t in targets:
                internal_targets.add(t)
            stream.clear()   # chunk decode cannot span a jump table
        # branch handling
        if ins.operands and ins.operands[-1].type == ARM_OP_IMM and \
                (m.startswith("b") and not m.startswith(("bic", "bfc", "bfi", "bkpt"))) \
                or m in ("cbz", "cbnz"):
            t = ins.operands[-1].imm & ~1
            if addr <= t < max_end:
                internal_targets.add(t)
            else:
                externs.add(t)
        insns.append(ins)
        pc += ins.size
    if stop and not (pc in pool or pc in table_cover):
        # decode stopped somewhere that is not accounted data
        raise Resist(stop)
    if not insns:
        raise Resist("no instructions decoded")
    code_end = max(i.address + i.size for i in insns)
    content_end = code_end
    for a, w in pool.items():
        content_end = max(content_end, a + w)
    for a, b in tables:
        content_end = max(content_end, a + len(b))
    # late-referenced pool slots (shared pool ahead of its code):
    # adopt them only if the walk did not decode their bytes as code
    code_bytes = set()
    for i in insns:
        for k in range(i.size):
            code_bytes.add(i.address + k)
    for a, w in late_pool.items():
        if any((a + k) in code_bytes for k in range(w)):
            raise Resist(f"pool slot 0x{a:08X} (referenced late) was "
                         "decoded as code — extent structure unclear")
        pool[a] = max(pool.get(a, 0), w)
        content_end = max(content_end, a + w)
    # coverage audit over [addr, content_end)
    covered = {}
    for i in insns:
        for k in range(i.size):
            covered[i.address + k] = "code"
    for a, w in pool.items():
        for k in range(w):
            if covered.get(a + k) == "code":
                raise Resist(f"pool slot 0x{a:08X} overlaps code")
            covered[a + k] = "pool"
    for a, b in tables:
        for k in range(len(b)):
            covered[a + k] = "table"
    for a, b in pads.items():
        for k in range(len(b)):
            covered[a + k] = "pad"
    extent = content_end - addr
    gaps = []
    cur = addr
    while cur < content_end:
        if cur not in covered:
            start = cur
            while cur < content_end and cur not in covered:
                cur += 1
            gaps.append((start, cur - start))
        else:
            cur += 1
    for gstart, glen in gaps:
        raw = img_bytes(image, gstart, glen)
        if glen == 1:
            ok = raw == b"\x00"
        elif glen % 2 == 0 and glen <= 4:
            ok = all(struct.unpack_from("<H", raw, i)[0] in PAD_HALFWORDS
                     for i in range(0, glen, 2))
        else:
            ok = False
        if not ok:
            raise Resist(f"unaccounted gap of {glen} B at 0x{gstart:08X}")
        pads[gstart] = raw
    # internal targets must be instruction boundaries inside extent
    starts = {i.address for i in insns}
    for t in internal_targets:
        if t not in starts and t != content_end:
            raise Resist(f"internal branch target 0x{t:08X} is not an "
                         "instruction boundary")
    # a return path must exist (bx lr / pop{pc} / tail branch out)
    has_ret = any(
        (i.mnemonic == "bx" and i.op_str.strip() == "lr") or
        (i.mnemonic == "pop" and "pc" in i.op_str) or
        (i.mnemonic.startswith("b") and i.operands and
         i.operands[-1].type == ARM_OP_IMM and
         not (addr <= (i.operands[-1].imm & ~1) < content_end))
        for i in insns)
    if not has_ret:
        raise Resist("no return path decoded (extent may be truncated)")
    if extent < size_hint:
        raise Resist(f"structural extent {extent} < census size "
                     f"{size_hint} (would truncate census code)")
    return {"insns": insns, "pool": pool, "tables": tables,
            "pads": pads, "externs": externs, "extent": extent,
            "code_end": code_end}


def split_mnemonic(ins):
    """gen_asm.py's stem/cc/wide normalisation, reused verbatim."""
    m = ins.mnemonic
    qual = ""
    stem = m
    if "." in m:
        stem, q = m.split(".", 1)
        if q == "w":
            qual = ""
        else:
            qual = "." + q
    wide = (".w" in m or ins.size == 4) and not qual
    existing_cc = ""
    if len(stem) > 2:
        for ccname in sorted(CCNAMES.values(), key=len, reverse=True):
            if stem.endswith(ccname) and stem[:-len(ccname)]:
                existing_cc = ccname
                stem = stem[:-len(ccname)]
                break
    return stem, existing_cc, wide, qual


def render(addr, an, image):
    """Render the analysed function as GNU-as source (body only,
    no header). Labels are namespaced per function."""
    sym = f"func_{addr:08x}"
    insns = an["insns"]
    by_addr = {i.address: i for i in insns}
    targets = set()
    for ins in insns:
        if ins.operands and ins.operands[-1].type == ARM_OP_IMM:
            t = ins.operands[-1].imm & ~1
            if addr <= t < addr + an["extent"]:
                targets.add(t)
    pool = an["pool"]
    tables = dict(an["tables"])
    pads = dict(an["pads"])
    lines = []
    it_left = 0
    pc = addr
    end = addr + an["extent"]
    while pc < end:
        if pc in pool:
            w = pool[pc]
            raw = img_bytes(image, pc, w)
            if w == 4:
                val = struct.unpack("<I", raw)[0]
                lines.append(f"    .word 0x{val:08x}  @ pool +0x{pc - addr:x}")
            elif w == 2:
                val = struct.unpack("<H", raw)[0]
                lines.append(f"    .hword 0x{val:04x}  @ pool +0x{pc - addr:x}")
            elif w == 1:
                lines.append(f"    .byte 0x{raw[0]:02x}  @ pool +0x{pc - addr:x}")
            else:
                val = struct.unpack("<Q", raw)[0]
                lines.append(f"    .quad 0x{val:016x}  @ pool +0x{pc - addr:x}")
            pc += w
            continue
        if pc in tables:
            raw = tables[pc]
            bs = ", ".join(f"0x{b:02x}" for b in raw)
            lines.append(f"    .byte {bs}  @ jump table +0x{pc - addr:x}")
            pc += len(raw)
            continue
        if pc in pads:
            raw = pads[pc]
            bs = ", ".join(f"0x{b:02x}" for b in raw)
            lines.append(f"    .byte {bs}  @ alignment pad")
            pc += len(raw)
            continue
        ins = by_addr.get(pc)
        if ins is None:
            raise Resist(f"render: no instruction at 0x{pc:08X}")
        if pc in targets:
            lines.append(f".L{pc:x}_{addr:08x}:")
        m = ins.mnemonic
        ops = ins.op_str
        if (m.startswith("it") and m[2:] and all(c in "te" for c in m[2:])) or m == "it":
            it_left = max(1, len(m) - 1)
            lines.append(f"    {m} {ops}")
            pc += ins.size
            continue
        stem, existing_cc, wide, qual = split_mnemonic(ins)
        cc = existing_cc
        if it_left > 0:
            it_left -= 1
            cc = CCNAMES.get(ins.cc, existing_cc)
        is_branch = ins.operands and ins.operands[-1].type == ARM_OP_IMM and \
            ((m.startswith("b") and not m.startswith(("bic", "bfc", "bfi", "bkpt")))
             or m in ("cbz", "cbnz"))
        if is_branch:
            t = ins.operands[-1].imm & ~1
            if addr <= t < end:
                tgt = f".L{t:x}_{addr:08x}"
            else:
                tgt = f"ext_{t:08x}"
            if m in ("cbz", "cbnz"):
                ops = ops.rsplit(",", 1)[0] + f", {tgt}"
            else:
                ops = tgt
            if stem in ("bl", "blx"):
                wide = False
        lines.append(f"    {stem}{cc}{'.w' if wide else ''}{qual}"
                     + (f" {ops}" if ops else ""))
        pc += ins.size
    return lines


def assemble_at_vma(body_lines, addr, externs, workdir):
    """Assemble one function body and link at its VMA; return bytes."""
    sym = f"func_{addr:08x}"
    src = workdir / f"{sym}.S"
    text = ["    .thumb", "    .syntax unified", "    .fpu fpv4-sp-d16",
            f"    .section .text.{sym}, \"ax\", %progbits",
            f"    .global {sym}", f"    .type {sym}, %function",
            f"{sym}:"] + body_lines + [f"    .size {sym}, .-{sym}", ""]
    src.write_text("\n".join(text))
    obj = workdir / f"{sym}.o"
    r = subprocess.run([AS, "-mcpu=cortex-m4", "-mthumb",
                        "-mfpu=fpv4-sp-d16", "-o", str(obj), str(src)],
                       capture_output=True, text=True)
    if r.returncode != 0:
        raise Resist(f"as: {r.stderr.strip().splitlines()[-1] if r.stderr else '?'}")
    assigns = "\n".join(f"ext_{t:08x} = {t:#x};" for t in sorted(externs))
    script = workdir / f"{sym}.ld"
    script.write_text(
        f"{assigns}\nSECTIONS {{\n"
        f"  .text {addr:#x} : {{ *(.text.{sym}) }}\n"
        f"  /DISCARD/ : {{ *(.ARM.attributes) *(.comment) *(.note*) }}\n}}\n")
    elf = workdir / f"{sym}.elf"
    r = subprocess.run([LD, "-T", str(script), "-o", str(elf), str(obj)],
                       capture_output=True, text=True)
    if r.returncode != 0:
        raise Resist(f"ld: {r.stderr.strip().splitlines()[-1] if r.stderr else '?'}")
    out = workdir / f"{sym}.bin"
    r = subprocess.run([OBJCOPY, "-O", "binary", str(elf), str(out)],
                       capture_output=True, text=True)
    if r.returncode != 0:
        raise Resist(f"objcopy: {r.stderr.strip()}")
    return out.read_bytes()


def promote_candidate(addr, census_entry, image, next_start, workdir):
    """Returns (body_lines, analysis) or raises Resist."""
    an = analyse(addr, census_entry["size"], image, next_start)
    lines = render(addr, an, image)
    got = assemble_at_vma(lines, addr, an["externs"], workdir)
    want = img_bytes(image, addr, an["extent"])
    if got != want:
        n = min(len(got), len(want))
        diffs = [i for i in range(n) if got[i] != want[i]]
        first = diffs[0] if diffs else -1
        raise Resist(f"byte-compare FAIL: len {len(got)} vs {len(want)}; "
                     f"{len(diffs)} bytes differ; first at +0x{first:X}")
    return lines, an


def priority_order():
    """Tagged addresses in the task's priority order:
    (1) RHO/role-switch + connection-manager, (2) AWS-MCE,
    (3) profile-sequencing only; ascending census size inside a
    group (renderer robustness builds up), largest last."""
    tags = json.loads((DECOMP / "tags-high-interest.json").read_text())
    census = json.loads(P.CENSUS.read_text())
    cen = {f["address"]: f for f in census["functions"]}
    groups = {}
    for sub, items in tags["subsystems"].items():
        for it in items:
            groups.setdefault(int(it["address"], 16), set()).add(sub)
    # Task DZ: the ledger's top level IS the address-keyed row
    # mapping (the old {"functions": {...}} wrapper is gone);
    # rows still carry "tier" — same fix class as Task DV's
    # build_segment reader.
    led = json.loads(P.LEDGER.read_text())

    def group_of(subs):
        if subs & {"rho-role-switch", "bt-connection-manager"}:
            return 0
        if "aws-mce-bud-link" in subs:
            return 1
        return 2

    todo = [a for a in groups
            if led[f"0x{a:08x}"]["tier"] != "byte-identical-recompiled"]
    todo.sort(key=lambda a: (group_of(groups[a]), cen[a]["size"]))
    return todo, groups, cen


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--addr", type=lambda x: int(x, 0))
    ap.add_argument("--tags", action="store_true",
                    help="batch over tags-high-interest.json")
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--out", type=Path, default=P.BUILD / "vma-staging")
    args = ap.parse_args()
    census = json.loads(P.CENSUS.read_text())
    cen = {f["address"]: f for f in census["functions"]}
    starts = sorted(cen)
    import bisect
    image = P.IMAGE.read_bytes()
    args.out.mkdir(parents=True, exist_ok=True)

    def next_start(a):
        i = bisect.bisect_right(starts, a)
        return starts[i] if i < len(starts) else None

    with tempfile.TemporaryDirectory() as td:
        wd = Path(td)
        if args.addr:
            a = args.addr
            try:
                lines, an = promote_candidate(a, cen[a], image,
                                              next_start(a), wd)
            except Resist as e:
                print(f"0x{a:08X}: RESIST {e}")
                return 1
            dest = args.out / f"func_{a:08x}.S"
            dest.write_text("\n".join(lines) + "\n")
            print(f"0x{a:08X}: PASS extent={an['extent']} "
                  f"(census {cen[a]['size']}) pool={len(an['pool'])} "
                  f"externs={len(an['externs'])} -> {dest}")
            return 0
        if args.tags:
            todo, groups, _ = priority_order()
            if args.limit:
                todo = todo[:args.limit]
            report = {}
            for a in todo:
                try:
                    lines, an = promote_candidate(a, cen[a], image,
                                                  next_start(a), wd)
                except Resist as e:
                    report[f"0x{a:08x}"] = {
                        "verdict": "RESIST", "reason": str(e),
                        "subsystems": sorted(groups[a]),
                        "census_size": cen[a]["size"]}
                    print(f"0x{a:08X}: RESIST {e}")
                    continue
                dest = args.out / f"func_{a:08x}.S"
                dest.write_text("\n".join(lines) + "\n")
                report[f"0x{a:08x}"] = {
                    "verdict": "PASS", "extent": an["extent"],
                    "census_size": cen[a]["size"],
                    "pool_words": len(an["pool"]),
                    "externs": sorted(f"0x{t:08x}" for t in an["externs"]),
                    "subsystems": sorted(groups[a])}
                print(f"0x{a:08X}: PASS extent={an['extent']} "
                      f"(census {cen[a]['size']})")
            (args.out / "report.json").write_text(
                json.dumps(report, indent=1, sort_keys=True))
            npass = sum(1 for r in report.values()
                        if r["verdict"] == "PASS")
            print(f"batch: {npass}/{len(report)} PASS")
            return 0
    return 0


if __name__ == "__main__":
    sys.exit(main())
