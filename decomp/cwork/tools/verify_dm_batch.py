#!/usr/bin/env python3
"""verify_dm_batch — Task DM re-adjudication of asm records < 128 B.

Modes per entry:
  std            — verify_band adjudication (128-case VMA
                   differential + block coverage), gcc13@-Os build.
  byteprobe      — for the FP-register-aware DM candidates: compile
                   matrix (4 compilers x 4 opts x softfp/hard ABI)
                   with manual flags; C-byte iff any build's section
                   bytes equal the original bytes exactly.
  directed_list  — std plus directed valid-object list cases in
                   VMA_SCRATCH (082d2f80 / 082d32a0 list walks).
  directed_stack — std machinery plus a DM runner that pokes the
                   entry [sp] word (082331d8 reads its second
                   pointer from [sp]); differential + coverage use
                   the poked runner.

Output: adjudication-dm-batch.json (incremental, resumable).
Run with the decomp-tools venv python from decomp/.
"""
import importlib.util
import json
import random
import struct
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))

import cprobe  # noqa: E402
import gen_band  # noqa: E402

_spec = importlib.util.spec_from_file_location("ae2_probe",
                                               HERE / "ae2_probe.py")
ae2 = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(ae2)
_spec2 = importlib.util.spec_from_file_location("verify_band",
                                                HERE / "verify_band.py")
vb = importlib.util.module_from_spec(_spec2)
_spec2.loader.exec_module(vb)

OUT = DECOMP / "cwork/adjudication-dm-batch.json"

ENTRIES = [
    # addr, symbol, src, size, leaf, mode
    ("0x081cc354", "fn_081cc354", "cwork/dm/fn_081cc354__081cc354.c", 4, True, "std"),
    ("0x08291a60", "leaf_cbz_ldrh_asr_and", "cwork/sample/leaf_cbz_ldrh_asr_and__08291a60.c", 14, True, "std"),
    ("0x082a35e4", "fn_082a35e4", "cwork/dm/fn_082a35e4__082a35e4.c", 22, True, "std"),
    ("0x083046e8", "fn_083046e8", "cwork/dm/fn_083046e8__083046e8.c", 6, True, "byteprobe"),
    ("0x08303ab0", "fn_08303ab0", "cwork/dm/fn_08303ab0__08303ab0.c", 14, True, "byteprobe"),
    ("0x08305330", "fn_08305330", "cwork/dm/fn_08305330__08305330.c", 18, True, "byteprobe"),
    ("0x082d2f80", "fn_082d2f80", "cwork/residue2/fn_082d2f80__082d2f80.c", 26, True, "directed_list"),
    ("0x082d32a0", "fn_082d32a0", "cwork/residue2/fn_082d32a0__082d32a0.c", 26, True, "directed_list"),
    ("0x082331d8", "fn_082331d8", "cwork/dm/fn_082331d8__082331d8.c", 14, True, "directed_stack"),
    ("0x08287cb0", "fn_08287cb0", "cwork/residue2/fn_08287cb0__08287cb0.c", 16, True, "std"),
    ("0x0834328e", "fn_0834328e", "cwork/residue2/fn_0834328e__0834328e.c", 16, True, "std"),
    ("0x081f99ae", "fn_081f99ae", "cwork/residue2/fn_081f99ae__081f99ae.c", 4, True, "std"),
    ("0x08281ef2", "func_08281ef2", "cwork/band-sim/func_08281ef2__08281ef2.c", 32, True, "std"),
    ("0x0827a380", "func_0827a380", "cwork/band-sim/func_0827a380__0827a380.c", 44, False, "std"),
    ("0x08279c4c", "func_08279c4c", "cwork/band-sim/func_08279c4c__08279c4c.c", 58, False, "std"),
    ("0x08267dd4", "func_08267dd4", "cwork/band-sim/func_08267dd4__08267dd4.c", 64, False, "std"),
    ("0x08267e20", "func_08267e20", "cwork/band-sim/func_08267e20__08267e20.c", 70, False, "std"),
    ("0x0827a318", "func_0827a318", "cwork/band-sim/func_0827a318__0827a318.c", 90, False, "std"),
    ("0x0826e178", "func_0826e178", "cwork/band-sim/func_0826e178__0826e178.c", 120, False, "std"),
    ("0x08275c98", "func_08275c98", "cwork/band-sim/func_08275c98__08275c98.c", 106, False, "std"),
    ("0x0827cd28", "func_0827cd28", "cwork/band-sim/func_0827cd28__0827cd28.c", 114, False, "std"),
    ("0x0829598c", "func_0829598c", "cwork/band-sim/func_0829598c__0829598c.c", 118, False, "std"),
]


def build_cand(symbol, src, addr, size, leaf):
    cfg = dict(cprobe.COMPILERS["gcc13"])
    cfg["extra"] = list(cfg.get("extra", [])) + \
        ["-include", str(HERE / "ghidra_types.h")]
    obj = cprobe.compile_obj(cfg, DECOMP / src, "-Os", f"dm_{symbol}_gcc13")
    if leaf:
        return cprobe.section_bytes(cfg, obj, symbol, f"dm_{symbol}_gcc13_x")
    return cprobe.vma_bytes(cfg, obj, symbol, addr, size,
                            f"dm_{symbol}_gcc13_x")


def byteprobe(symbol, src, orig):
    hits = []
    for cname, cfg in cprobe.COMPILERS.items():
        for abi in ("softfp", "hard"):
            for opt in ("-Os", "-O2", "-O1", "-O0"):
                obj = DECOMP / "cwork/build/cprobe" / \
                    f"dmbp_{symbol}_{cname}_{abi}_{opt[1:]}.o"
                obj.parent.mkdir(parents=True, exist_ok=True)
                cmd = [cfg["cc"], *cfg.get("extra", []),
                       "-mcpu=cortex-m4", "-mthumb",
                       f"-mfloat-abi={abi}", "-mfpu=fpv4-sp-d16",
                       opt, "-ffunction-sections", "-c",
                       str(DECOMP / src), "-o", str(obj)]
                r = subprocess.run(cmd, capture_output=True, text=True)
                if r.returncode != 0:
                    continue
                try:
                    data = cprobe.section_bytes(cfg, obj, symbol,
                                                f"dmbp_{symbol}_{cname}_{abi}_{opt[1:]}_x")
                except Exception:
                    continue
                if data == orig:
                    hits.append(f"{cname}@{opt} float-abi={abi}")
    return hits


def list_cases(key_off):
    """(regs, scratch, seed, zero_ram) valid-object list cases."""
    out = []
    S = ae2.VMA_SCRATCH
    head, nB, nC = S + 0x200, S + 0x240, S + 0x280
    for key_b, key_c, want in ((0x11111111, 0x22222222, 0x11111111),
                               (0x11111111, 0x22222222, 0x22222222),
                               (0x11111111, 0x22222222, 0x33333333),
                               (0x00000000, 0x00000000, 0x00000000)):
        scr = bytearray(0x10000)
        struct.pack_into("<I", scr, 0x204, nB)
        struct.pack_into("<I", scr, 0x244, nC)
        struct.pack_into("<I", scr, 0x284, head)
        struct.pack_into("<I", scr, 0x240 + key_off, key_b)
        struct.pack_into("<I", scr, 0x280 + key_off, key_c)
        regs = [want, head] + [S + 0x100 + 4 * k for k in range(11)]
        out.append((regs, bytes(scr), 4100, False))
    # empty list: head.next == head
    scr = bytearray(0x10000)
    struct.pack_into("<I", scr, 0x204, head)
    regs = [0x11111111, head] + [S + 0x100 + 4 * k for k in range(11)]
    out.append((regs, bytes(scr), 4101, False))
    return out


def dm_run(code, addr, regs_in, scratch_in, case, zero_ram, stack_word,
           hit=None):
    """ae2._run_vma / vb._run_cov twin with an entry [sp] poke."""
    from unicorn import (Uc, UC_ARCH_ARM, UC_MODE_THUMB, UC_MODE_MCLASS,
                         UC_HOOK_MEM_INVALID, UC_HOOK_CODE,
                         UC_MEM_FETCH_UNMAPPED, UC_MEM_READ_UNMAPPED,
                         UC_MEM_WRITE_UNMAPPED, UcError)
    from unicorn.arm_const import (UC_ARM_REG_R0, UC_ARM_REG_R1,
                                   UC_ARM_REG_R2, UC_ARM_REG_R3,
                                   UC_ARM_REG_R4, UC_ARM_REG_R5,
                                   UC_ARM_REG_R6, UC_ARM_REG_R7,
                                   UC_ARM_REG_R8, UC_ARM_REG_R9,
                                   UC_ARM_REG_R10, UC_ARM_REG_R11,
                                   UC_ARM_REG_R12, UC_ARM_REG_SP,
                                   UC_ARM_REG_LR, UC_ARM_REG_PC)
    uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
    img = cprobe.IMAGE.read_bytes()
    base, size = ae2.IMG_WINDOW
    uc.mem_map(base, size)
    uc.mem_write(cprobe.FLASH_OF_RAW0, img)
    uc.mem_write(addr, code)
    for wbase, wsize in ae2.RAM_WINDOWS:
        uc.mem_map(wbase, wsize)
        uc.mem_write(wbase, b"\x00" * wsize if zero_ram
                     else ae2._seeded_window(wbase, wsize, case))
    uc.mem_map(ae2.VMA_STACK, 0x10000)
    uc.mem_write(ae2.VMA_STACK + 0x8000, struct.pack("<I", stack_word))
    uc.mem_map(ae2.VMA_SCRATCH, 0x10000)
    uc.mem_write(ae2.VMA_SCRATCH, scratch_in)
    uc.mem_map(ae2.VMA_SENTINEL, ae2.PAGE)
    uc.mem_write(ae2.VMA_SENTINEL, b"\x70\x47" * (ae2.PAGE // 2))
    demand = {}

    def hook(uc, access, address, sz, value, _):
        page = address & ~(ae2.PAGE - 1)
        if access == UC_MEM_FETCH_UNMAPPED:
            try:
                uc.mem_map(page, ae2.PAGE)
            except UcError:
                return False
            uc.mem_write(page, b"\x70\x47" * (ae2.PAGE // 2))
            return True
        if access in (UC_MEM_READ_UNMAPPED, UC_MEM_WRITE_UNMAPPED):
            try:
                uc.mem_map(page, ae2.PAGE)
            except UcError:
                return False
            uc.mem_write(page, ae2._seeded_page(page, case))
            demand[page] = "data"
            return True
        return False

    uc.hook_add(UC_HOOK_MEM_INVALID, hook)
    span_lo, span_hi = addr, addr + len(code)

    def chook(uc, address, sz, _):
        if hit is not None and span_lo <= address < span_hi:
            hit.add(address)
            return
        if span_lo <= address < span_hi or \
                ae2.VMA_SENTINEL <= address < ae2.VMA_SENTINEL + ae2.PAGE:
            return
        uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, chook)
    reg_ids = [UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3,
               UC_ARM_REG_R4, UC_ARM_REG_R5, UC_ARM_REG_R6, UC_ARM_REG_R7,
               UC_ARM_REG_R8, UC_ARM_REG_R9, UC_ARM_REG_R10, UC_ARM_REG_R11,
               UC_ARM_REG_R12]
    for rid, val in zip(reg_ids, regs_in):
        uc.reg_write(rid, val)
    uc.reg_write(UC_ARM_REG_SP, ae2.VMA_STACK + 0x8000)
    uc.reg_write(UC_ARM_REG_LR, ae2.VMA_SENTINEL | 1)
    try:
        uc.emu_start(addr | 1, ae2.VMA_SENTINEL, count=40000)
    except UcError as e:
        if uc.reg_read(UC_ARM_REG_PC) != ae2.VMA_SENTINEL:
            return None, f"fault: {e}", None
    if uc.reg_read(UC_ARM_REG_PC) != ae2.VMA_SENTINEL:
        return None, "did not return", None
    regs_out = [uc.reg_read(r) for r in reg_ids]
    sp = uc.reg_read(UC_ARM_REG_SP)
    mem = {"scratch": bytes(uc.mem_read(ae2.VMA_SCRATCH, 0x10000)),
           "stack": bytes(uc.mem_read(ae2.VMA_STACK + 0x4000, 0x4000))}
    for wbase, wsize in ae2.RAM_WINDOWS:
        mem[f"win_{wbase:08x}"] = bytes(uc.mem_read(wbase, wsize))
    for page, kind in demand.items():
        if kind == "data":
            content = bytes(uc.mem_read(page, ae2.PAGE))
            if content != ae2._seeded_page(page, case):
                mem[f"page_{page:08x}"] = content
    return (regs_out, sp, mem), None, None


def stack_cases():
    out = []
    S = ae2.VMA_SCRATCH
    for r3off, tgt_off in ((0x300, 0x400), (0x500, 0x600), (0x300, 0x300)):
        scr = bytes(random.Random(9).randrange(256)
                    for _ in range(4096)) + b"\x00" * (0x10000 - 4096)
        regs = [S + 0x100 + 4 * k for k in range(13)]
        regs[3] = S + r3off
        out.append((regs, scr, 4200, False, S + tgt_off))
    return out


def main():
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    img = cprobe.IMAGE.read_bytes()
    out = {}
    if OUT.exists():
        out = json.loads(OUT.read_text())["adjudications"]
    only = set(sys.argv[1:])
    for addr_s, symbol, src, size, leaf, mode in ENTRIES:
        if addr_s in out or (only and addr_s not in only):
            continue
        addr = int(addr_s, 16)
        orig = img[addr - cprobe.FLASH_OF_RAW0:
                   addr - cprobe.FLASH_OF_RAW0 + size]
        adj = {"address": addr_s, "symbol": symbol, "mode": mode}
        if mode == "byteprobe":
            hits = byteprobe(symbol, src, orig)
            adj["byte_passes"] = hits
            adj["adjudication"] = ("confirmed C-byte" if hits else
                                   "STAYS asm: no byte-identical build")
            out[addr_s] = adj
            print(json.dumps(adj), flush=True)
            OUT.write_text(json.dumps({"adjudications": out}, indent=1))
            continue
        cand = build_cand(symbol, src, addr, size, leaf)
        verdict, detail = ae2.semantic_check_vma(orig, cand, addr,
                                                 cases=128,
                                                 returns_value=True)
        adj["extended_verdict"] = verdict
        adj["extended_detail"] = detail
        fn = gen_band.Func(addr, size, md)
        covered, uncovered, completed = vb.block_coverage(fn, orig)
        extra_detail = None
        if mode == "directed_list":
            key_off = 0x1C if addr_s == "0x082d2f80" else 0x8
            cases = list_cases(key_off)
            dc = df = 0
            fail = None
            hit = set()
            for regs, scratch, seed, zr in cases:
                o, oe, _ = ae2._run_vma(orig, addr, regs, scratch, seed,
                                        zero_ram=zr)
                if o is None:
                    fail = f"directed: original {oe}"
                    break
                c, ce, _ = ae2._run_vma(cand, addr, regs, scratch, seed,
                                        zero_ram=zr)
                if c is None:
                    fail = f"directed: candidate {ce}"
                    break
                dc += 1
                om = {k: v for k, v in o[2].items() if k != "stack"}
                cm = {k: v for k, v in c[2].items() if k != "stack"}
                cr = [0] + list(range(4, 12))
                if [i for i in cr if o[0][i] != c[0][i]] or o[1] != c[1] \
                        or om != cm:
                    fail = f"directed case {dc}: state differs"
                    break
                if vb._run_cov(orig, addr, regs, scratch, seed, zr, hit):
                    df += 1
            for baddr, blk in sorted(fn.blocks.items()):
                bend = blk[-1].address + blk[-1].size
                if any(baddr <= h < bend for h in hit) and \
                        baddr in uncovered:
                    uncovered.remove(baddr)
                    covered.append(baddr)
            extra_detail = (f"directed list cases compared={dc} "
                            f"coverage_completed={df} fail={fail}")
            adj["directed_detail"] = extra_detail
            if fail:
                verdict = "FAIL"
                adj["extended_verdict"] = "PASS (std) / directed FAIL"
        if mode == "directed_stack":
            cases = stack_cases()
            dc = 0
            fail = None
            hit = set()
            for regs, scratch, seed, zr, sword in cases:
                o, oe, _ = dm_run(orig, addr, regs, scratch, seed, zr,
                                  sword)
                if o is None:
                    fail = f"directed: original {oe}"
                    break
                c, ce, _ = dm_run(cand, addr, regs, scratch, seed, zr,
                                  sword)
                if c is None:
                    fail = f"directed: candidate {ce}"
                    break
                dc += 1
                om = {k: v for k, v in o[2].items() if k != "stack"}
                cm = {k: v for k, v in c[2].items() if k != "stack"}
                cr = [0] + list(range(4, 12))
                if [i for i in cr if o[0][i] != c[0][i]] or o[1] != c[1] \
                        or om != cm:
                    fail = "directed: state differs"
                    break
                dm_run(orig, addr, regs, scratch, seed, zr, sword,
                       hit=hit)
            for baddr, blk in sorted(fn.blocks.items()):
                bend = blk[-1].address + blk[-1].size
                if any(baddr <= h < bend for h in hit) and \
                        baddr in uncovered:
                    uncovered.remove(baddr)
                    covered.append(baddr)
            adj["directed_detail"] = (f"directed stack cases "
                                       f"compared={dc} fail={fail}")
            if fail:
                adj["extended_verdict"] = \
                    f"{verdict} (std) / directed FAIL"
                verdict = "FAIL"
        adj["blocks_total"] = len(fn.blocks)
        adj["blocks_covered"] = len(covered)
        adj["blocks_uncovered"] = [f"0x{b:08x}" for b in uncovered]
        adj["coverage_cases_completed"] = completed
        if verdict == "PASS" and not uncovered:
            adj["adjudication"] = "confirmed C-semantic"
        elif verdict == "PASS":
            adj["adjudication"] = ("STAYS asm: differentials PASS but "
                                   "blocks unexercised: "
                                   + ", ".join(adj["blocks_uncovered"]))
        else:
            adj["adjudication"] = f"STAYS asm: differential {verdict}"
        out[addr_s] = adj
        print(json.dumps(adj), flush=True)
        OUT.write_text(json.dumps({"adjudications": out}, indent=1))


if __name__ == "__main__":
    main()
