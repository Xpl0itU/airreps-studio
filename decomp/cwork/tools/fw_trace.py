#!/usr/bin/env python3
"""fw_trace — Task FW diagnostic: rerun one FT record's first
failing formed case on both sides with an instruction trace
(ring buffer), reporting exit registers, the candidate's
fault PC + bytes there, and the last instructions executed.
Mirrors ae2_probe._run_vma's machine setup (image, RAM
windows, scratch, sentinel, callee abstraction) exactly,
plus tracing. Diagnosis only; no verdicts.
Usage: fw_trace.py <addr> [case_name] [cap]
Run with the decomp-tools venv python."""
import importlib.util
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))

import cprobe  # noqa: E402


def _load(name, fn):
    spec = importlib.util.spec_from_file_location(name, HERE / fn)
    m = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(m)
    return m


ae2 = _load("ae2_probe", "ae2_probe.py")
ft = _load("ft_formed", "ft_formed.py")

from unicorn import (Uc, UC_ARCH_ARM, UC_MODE_THUMB, UC_MODE_MCLASS,
                     UC_HOOK_MEM_INVALID, UC_HOOK_CODE,
                     UC_MEM_FETCH_UNMAPPED, UC_MEM_READ_UNMAPPED,
                     UC_MEM_WRITE_UNMAPPED, UcError)
from unicorn.arm_const import (UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2,
                               UC_ARM_REG_R3, UC_ARM_REG_R4, UC_ARM_REG_R5,
                               UC_ARM_REG_R6, UC_ARM_REG_R7, UC_ARM_REG_R8,
                               UC_ARM_REG_R9, UC_ARM_REG_R10,
                               UC_ARM_REG_R11, UC_ARM_REG_R12,
                               UC_ARM_REG_SP, UC_ARM_REG_LR, UC_ARM_REG_PC)
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS

MD = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
MD.detail = True

REG_IDS = [UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3,
           UC_ARM_REG_R4, UC_ARM_REG_R5, UC_ARM_REG_R6, UC_ARM_REG_R7,
           UC_ARM_REG_R8, UC_ARM_REG_R9, UC_ARM_REG_R10, UC_ARM_REG_R11,
           UC_ARM_REG_R12]
PAGE = 0x1000


def run_traced(code, addr, regs_in, scratch_in, case, cap=40000,
               pokes=None, trace_n=40):
    uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
    img = cprobe.IMAGE.read_bytes()
    base, size = ae2.IMG_WINDOW
    uc.mem_map(base, size)
    uc.mem_write(cprobe.FLASH_OF_RAW0, img)
    uc.mem_write(addr, code)
    for wbase, wsize in ae2.RAM_WINDOWS:
        uc.mem_map(wbase, wsize)
        uc.mem_write(wbase, ae2._seeded_window(wbase, wsize, case))
    uc.mem_map(ae2.VMA_STACK, 0x10000)
    uc.mem_map(ae2.VMA_SCRATCH, 0x10000)
    uc.mem_write(ae2.VMA_SCRATCH, scratch_in)
    uc.mem_map(ae2.VMA_SENTINEL, PAGE)
    uc.mem_write(ae2.VMA_SENTINEL, b"\x70\x47" * (PAGE // 2))
    if pokes:
        for paddr, data in pokes.items():
            try:
                uc.mem_write(paddr, data)
            except UcError:
                page = paddr & ~(PAGE - 1)
                uc.mem_map(page, PAGE)
                uc.mem_write(page, ae2._seeded_page(page, case))
                uc.mem_write(paddr, data)
    demand = {}

    def hook(uc, access, address, size_, value, _):
        page = address & ~(PAGE - 1)
        if page + PAGE >= 0x100000000:
            return False
        if access == UC_MEM_FETCH_UNMAPPED:
            try:
                uc.mem_map(page, PAGE)
            except UcError:
                return False
            uc.mem_write(page, b"\x70\x47" * (PAGE // 2))
            demand[page] = "stub"
            return True
        if access in (UC_MEM_READ_UNMAPPED, UC_MEM_WRITE_UNMAPPED):
            try:
                uc.mem_map(page, PAGE)
            except UcError:
                return False
            uc.mem_write(page, ae2._seeded_page(page, case))
            demand[page] = "data"
            return True
        return False

    uc.hook_add(UC_HOOK_MEM_INVALID, hook)
    span_lo, span_hi = addr, addr + len(code)
    trace = []

    def chook(uc, address, size_, _):
        trace.append(address)
        if len(trace) > trace_n * 4:
            del trace[:trace_n * 2]
        if span_lo <= address < span_hi:
            return
        if ae2.VMA_SENTINEL <= address < ae2.VMA_SENTINEL + PAGE:
            return
        uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, chook)
    for rid, val in zip(REG_IDS, regs_in):
        uc.reg_write(rid, val)
    uc.reg_write(UC_ARM_REG_SP, ae2.VMA_STACK + 0x8000)
    uc.reg_write(UC_ARM_REG_LR, ae2.VMA_SENTINEL | 1)
    err = None
    try:
        uc.emu_start(addr | 1, ae2.VMA_SENTINEL, count=cap)
    except UcError as e:
        err = str(e)
    regs_out = [uc.reg_read(r) for r in REG_IDS]
    pc = uc.reg_read(UC_ARM_REG_PC)
    sp = uc.reg_read(UC_ARM_REG_SP)
    return {"regs": regs_out, "pc": pc, "sp": sp, "err": err,
            "trace": trace[-trace_n:], "uc": uc}


def disas(code, addr, n=24):
    out = []
    for ins in MD.disasm(code, addr):
        out.append(f"  {ins.address:#010x}: {ins.mnemonic} {ins.op_str}")
        if len(out) >= n:
            break
    return "\n".join(out)


FIXED = "--fixed" in sys.argv
if FIXED:
    sys.argv.remove("--fixed")


def main():
    addr_s = sys.argv[1]
    want_case = sys.argv[2] if len(sys.argv) > 2 else None
    cap = int(sys.argv[3]) if len(sys.argv) > 3 else 40000
    addr = int(addr_s, 16)
    img = cprobe.IMAGE.read_bytes()
    FLASH = cprobe.FLASH_OF_RAW0
    # prior payload entry (band of origin) for source/build
    prior = None
    for f in ("adjudication-fq.json", "adjudication-fr.json",
              "adjudication-fs.json", "adjudication-ft.json"):
        d = json.loads((HERE.parent / f).read_text())
        if addr_s in d:
            prior = d[addr_s]
            if f != "adjudication-ft.json":
                break
    led = json.loads((DECOMP / "ledger.json").read_text())
    size = led[addr_s]["size"]
    sc = prior.get("size_correction")
    if sc:
        size = sc.get("adjudicated_span") or size
    orig = img[addr - FLASH: addr - FLASH + size]
    src = DECOMP / prior["probe_source"]
    cname, opt = prior["probe_semantic_build"].split("@")
    cfg = dict(cprobe.COMPILERS[cname])
    cfg["extra"] = list(cfg.get("extra", [])) + \
        ["-include", str(HERE / "ghidra_types.h")]
    symbol = f"fn_{addr:08x}"
    if FIXED:
        cfg["extra"] += ["-fno-isolate-erroneous-paths-dereference",
                         "-fno-delete-null-pointer-checks"]
        ftm = ft  # ft_formed, imported by fw_classify chain below
        if addr % 4 == 2:
            cand = ftm.compile_prefixed(cfg, src, opt, symbol,
                                        f"fw_{symbol}_{cname}")
        else:
            obj = cprobe.compile_obj(cfg, src, opt,
                                     f"fw_{symbol}_{cname}")
            cand = cprobe.section_bytes(cfg, obj, symbol,
                                        f"fw_{symbol}_x")
    else:
        obj = cprobe.compile_obj(cfg, src, opt, f"fw_{symbol}_{cname}")
        cand = cprobe.section_bytes(cfg, obj, symbol,
                                    f"fw_{symbol}_x")
    print(f"{addr_s}: orig span {size} B, candidate {len(cand)} B")
    print("ORIGINAL disassembly:")
    print(disas(orig, addr))
    struct = ft.derive(addr, size, img)
    regs0 = ft.base_regs(struct)
    cases = []
    for name, prof in ft.PROFILES:
        image, pokes = ft.build_case(struct, name, prof, img)
        cases.append({"name": name, "regs": list(regs0),
                      "image": image, "pokes": pokes})
    for cs in cases:
        if want_case and cs["name"] != want_case:
            continue
        o = run_traced(orig, addr, cs["regs"], cs["image"], 1000,
                       cap=cap, pokes=cs["pokes"])
        c = run_traced(cand, addr, cs["regs"], cs["image"], 1000,
                       cap=cap, pokes=cs["pokes"])
        print(f"\n== case {cs['name']}")
        print(f"  orig: pc={o['pc']:#x} err={o['err']} sp={o['sp']:#x}")
        print(f"        regs={[hex(v) for v in o['regs']]}")
        print(f"  cand: pc={c['pc']:#x} err={c['err']} sp={c['sp']:#x}")
        print(f"        regs={[hex(v) for v in c['regs']]}")
        diffs = [i for i in ft.CMP_REGS if o["regs"][i] != c["regs"][i]]
        print(f"  cmp diffs: {[f'r{i}' for i in diffs]}")
        if c["err"] or c["pc"] != ae2.VMA_SENTINEL:
            print(f"  cand fault/end PC={c['pc']:#x}; trace tail:")
            for a in c["trace"]:
                print(f"    {a:#010x}")
            try:
                fb = bytes(c["uc"].mem_read(c["pc"] & ~1, 16))
                print(f"  bytes at cand PC: {fb.hex()}")
                print("  disasm at cand PC:")
                print(disas(fb, c["pc"] & ~1, 6))
            except UcError as e:
                print(f"  (cannot read at PC: {e})")
            if not c["err"]:
                from collections import Counter
                top = Counter(c["trace"]).most_common(8)
                print(f"  cand loop hot PCs: "
                      f"{[(hex(a), n) for a, n in top]}")
                for a, _n in top[:4]:
                    if addr <= a < addr + len(cand):
                        print(f"  cand disasm at {a:#x}:")
                        print(disas(cand[a - addr:a - addr + 24],
                                    a, 8))
        if want_case:
            break


if __name__ == "__main__":
    main()
