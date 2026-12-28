#!/usr/bin/env python3
"""fy_trace1 — Task FY: instruction-level trace of ONE side
(orig or cand) of one record's all-zero formed case under the
FIXED build, printing PC + APSR before each in-span
instruction and the exit registers. Diagnosis only.
Usage: fy_trace1.py <addr> <orig|cand>"""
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
fw_trace = _load("fw_trace", "fw_trace.py")

ft.BUILD_EXTRA_FLAGS = ["-fno-isolate-erroneous-paths-dereference",
                        "-fno-delete-null-pointer-checks"]
ft.PREFIX_MOD4_2 = True
ft.VMA_LINK = True

FLASH = cprobe.FLASH_OF_RAW0

from unicorn import UC_HOOK_CODE  # noqa: E402
from unicorn.arm_const import UC_ARM_REG_APSR  # noqa: E402


def main():
    addr_s, side = sys.argv[1], sys.argv[2]
    fv = json.loads((HERE.parent / "adjudication-fv.json").read_text())
    led = json.loads((DECOMP / "ledger.json").read_text())
    prior = dict(fv[addr_s])
    if not prior.get("probe_semantic_build"):
        prior["probe_semantic_build"] = "gcc13@-Os"
    addr = int(addr_s, 16)
    size = led[addr_s]["size"]
    sc = prior.get("size_correction")
    if sc:
        size = sc.get("adjudicated_span") or size
    img = cprobe.IMAGE.read_bytes()
    orig = img[addr - FLASH: addr - FLASH + size]
    src = DECOMP / prior["probe_source"]
    cname, opt = prior["probe_semantic_build"].split("@")
    cfg = dict(cprobe.COMPILERS[cname])
    cfg["extra"] = list(cfg.get("extra", [])) + \
        ["-include", str(HERE / "ghidra_types.h")] + \
        list(ft.BUILD_EXTRA_FLAGS)
    symbol = f"fn_{addr:08x}"
    cand = ft.compile_candidate(cfg, src, opt, symbol, addr, size,
                                f"fy_{symbol}_{cname}")
    code = orig if side == "orig" else cand
    struct = ft.derive(addr, size, img)
    regs0 = ft.base_regs(struct)
    image, pokes = ft.build_case(struct, "all-zero",
                                 dict(ft.PROFILES)["all-zero"], img)
    # monkeypatch: add APSR trace via a wrapped run
    from unicorn import Uc, UC_ARCH_ARM, UC_MODE_THUMB, UC_MODE_MCLASS
    # reuse fw_trace.run_traced but add an APSR hook first
    import unicorn
    orig_run = fw_trace.run_traced

    def run_traced_apsr(code_, addr_, regs_in, scratch_in, case,
                        cap=40000, pokes=None, trace_n=40):
        # replicate fw_trace.run_traced with APSR printout
        uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
        img2 = cprobe.IMAGE.read_bytes()
        base, size2 = ae2.IMG_WINDOW
        uc.mem_map(base, size2)
        uc.mem_write(cprobe.FLASH_OF_RAW0, img2)
        uc.mem_write(addr_, code_)
        for wbase, wsize in ae2.RAM_WINDOWS:
            uc.mem_map(wbase, wsize)
            uc.mem_write(wbase, ae2._seeded_window(wbase, wsize, case))
        uc.mem_map(ae2.VMA_STACK, 0x10000)
        uc.mem_map(ae2.VMA_SCRATCH, 0x10000)
        uc.mem_write(ae2.VMA_SCRATCH, scratch_in)
        uc.mem_map(ae2.VMA_SENTINEL, 0x1000)
        uc.mem_write(ae2.VMA_SENTINEL, b"\x70\x47" * (0x1000 // 2))
        if pokes:
            for paddr, data in pokes.items():
                try:
                    uc.mem_write(paddr, data)
                except Exception:
                    page = paddr & ~0xFFF
                    uc.mem_map(page, 0x1000)
                    uc.mem_write(page, ae2._seeded_page(page, case))
                    uc.mem_write(paddr, data)
        from unicorn import (UC_HOOK_MEM_INVALID, UC_MEM_FETCH_UNMAPPED,
                             UC_MEM_READ_UNMAPPED, UC_MEM_WRITE_UNMAPPED,
                             UcError)
        def hook(uc, access, address, size_, value, _):
            page = address & ~0xFFF
            if page + 0x1000 >= 0x100000000:
                return False
            if access == UC_MEM_FETCH_UNMAPPED:
                try:
                    uc.mem_map(page, 0x1000)
                except UcError:
                    return False
                uc.mem_write(page, b"\x70\x47" * (0x1000 // 2))
                return True
            if access in (UC_MEM_READ_UNMAPPED, UC_MEM_WRITE_UNMAPPED):
                try:
                    uc.mem_map(page, 0x1000)
                except UcError:
                    return False
                uc.mem_write(page, ae2._seeded_page(page, case))
                return True
            return False
        uc.hook_add(UC_HOOK_MEM_INVALID, hook)
        span_lo, span_hi = addr_, addr_ + len(code_)
        from unicorn.arm_const import (UC_ARM_REG_R0, UC_ARM_REG_LR,
                                       UC_ARM_REG_PC, UC_ARM_REG_SP)
        reg_ids = fw_trace.REG_IDS
        def chook(uc, address, size_, _):
            if span_lo <= address < span_hi:
                apsr = uc.reg_read(UC_ARM_REG_APSR)
                print(f"    @{address:#010x} APSR={apsr:#010x} "
                      f"N={(apsr>>31)&1} Z={(apsr>>30)&1} "
                      f"C={(apsr>>29)&1} V={(apsr>>28)&1} "
                      f"r0={uc.reg_read(UC_ARM_REG_R0):#010x}")
                return
            if ae2.VMA_SENTINEL <= address < ae2.VMA_SENTINEL + 0x1000:
                return
            uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))
        uc.hook_add(UC_HOOK_CODE, chook)
        for rid, val in zip(reg_ids, regs0):
            uc.reg_write(rid, val)
        uc.reg_write(UC_ARM_REG_SP, ae2.VMA_STACK + 0x8000)
        uc.reg_write(UC_ARM_REG_LR, ae2.VMA_SENTINEL | 1)
        print(f"  entry APSR={uc.reg_read(UC_ARM_REG_APSR):#010x}")
        err = None
        try:
            uc.emu_start(addr_ | 1, ae2.VMA_SENTINEL, count=40000)
        except Exception as e:
            err = str(e)
        regs_out = [uc.reg_read(r) for r in reg_ids]
        return {"regs": regs_out, "err": err,
                "sp": uc.reg_read(UC_ARM_REG_SP)}
    print(f"== {addr_s} side={side} size={size}")
    print("ORIGINAL disasm:" if side == "orig" else "CAND disasm:")
    print(fw_trace.disas(code, addr, 40))
    r = run_traced_apsr(code, addr, regs0, image, 1000, pokes=pokes)
    print(f"  exit regs: {[hex(v) for v in r['regs']]} err={r['err']}")


if __name__ == "__main__":
    main()
