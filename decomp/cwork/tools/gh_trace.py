#!/usr/bin/env python3
"""GH diagnosis: reproduce a GE candidate-nontermination case and trace
where the candidate's execution goes. Builds the candidate exactly as
ae2_probe.probe_fn does (gcc13 -Os; section_bytes for leaf records,
vma_bytes otherwise), then runs case 0 of semantic_check_vma's case
generation for both sides with a PC trace on the candidate.

Usage: gh_trace.py <addr> [case] [cap]
"""
import importlib.util
import json
import random
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))


def _load(name, fname):
    spec = importlib.util.spec_from_file_location(name, HERE / fname)
    m = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(m)
    return m


ae2 = _load("ae2_probe", "ae2_probe.py")
cprobe = _load("cprobe", "cprobe.py")
gen_band = ae2.gen_band

ADDR = int(sys.argv[1], 16)
CASE = int(sys.argv[2]) if len(sys.argv) > 2 else 0
CAP = int(sys.argv[3]) if len(sys.argv) > 3 else 40000

led = json.loads((DECOMP / "ledger.json").read_text())
row = led.get(f"0x{ADDR:08x}") or led.get(f"0x{ADDR:08X}")
ge = json.loads((HERE.parent / "adjudication-ge.json").read_text())
ge_e = ge.get(f"0x{ADDR:08x}") or ge.get(f"0x{ADDR:08X}")
size = (row or {}).get("size") or (ge_e or {}).get("size")
src_rel = (ge_e or {}).get("probe_source")
print("ge entry:", json.dumps(ge_e)[:400])
print("size:", size, "source:", src_rel)

img = cprobe.IMAGE.read_bytes()
orig = img[ADDR - cprobe.FLASH_OF_RAW0: ADDR - cprobe.FLASH_OF_RAW0 + size]

# --- build candidate as probe_fn does (gcc13 -Os) ---
src = DECOMP / src_rel.replace("cwork/", "cwork/", 1) if src_rel else None
if src_rel and src_rel.startswith("cwork/"):
    src = DECOMP / src_rel
symbol = f"fn_{ADDR:08x}"
cfg = dict(cprobe.COMPILERS["gcc13"])
cfg["extra"] = list(cfg.get("extra", [])) + ["-include", str(HERE / "ghidra_types.h")]
obj = cprobe.compile_obj(cfg, src, "-Os", f"{symbol}_gcc13")
leaf = True
try:
    cand = cprobe.section_bytes(cfg, obj, symbol, f"{symbol}_gcc13_Os")
except Exception as e:
    print("section_bytes failed:", e)
    cand = cprobe.vma_bytes(cfg, obj, symbol, ADDR, size, f"{symbol}_gcc13_Os")
    leaf = False
print(f"candidate: {len(cand)} bytes (leaf-section={leaf})")
print("cand hex:", cand.hex())

# --- case generation identical to semantic_check_vma ---
rng_master = random.Random(ADDR)
for case in range(CASE + 1):
    rng = random.Random(rng_master.randrange(1 << 30) + case)
    zero_ram = (case % 4 == 3)
    scratch = b"\x00" * 0x10000 if zero_ram else \
        bytes(rng.randrange(256) for _ in range(4096)) + \
        b"\x00" * (0x10000 - 4096)
    family = case % 3
    if family == 0:
        regs = [rng.randrange(0, 256) for _ in range(13)]
    elif family == 1:
        base = ae2.VMA_SCRATCH + 0x100
        offs = sorted(rng.randrange(0, 0x40) * 4 for _ in range(4))
        regs = [base + o for o in offs] + [rng.randrange(0, 256) for _ in range(9)]
    else:
        regs = []
        for _ in range(13):
            kind = rng.randrange(4)
            if kind == 0:
                regs.append(rng.randrange(0, 64))
            elif kind == 1:
                regs.append(ae2.VMA_SCRATCH + rng.randrange(0, 0x800) * 4)
            elif kind == 2:
                regs.append(rng.randrange(0, 2 ** 32))
            else:
                regs.append(ae2.VMA_SCRATCH + rng.randrange(0, 0x1000))

o, oerr, _ = ae2._run_vma(orig, ADDR, regs, scratch, CASE,
                          zero_ram=zero_ram, cap=CAP)
print("orig:", "completed" if o is not None else oerr)
c, cerr, _ = ae2._run_vma(cand, ADDR, regs, scratch, CASE,
                          zero_ram=zero_ram, cap=CAP)
print("cand:", "completed" if c is not None else cerr)

# --- trace the candidate with a raw Unicorn run replicating _run_vma ---
from unicorn import (Uc, UC_ARCH_ARM, UC_MODE_THUMB, UC_MODE_MCLASS,
                     UC_HOOK_CODE, UC_HOOK_MEM_INVALID, UC_MEM_FETCH_UNMAPPED,
                     UC_MEM_READ_UNMAPPED, UC_MEM_WRITE_UNMAPPED, UcError)
from unicorn.arm_const import (UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2,
                               UC_ARM_REG_R3, UC_ARM_REG_R4, UC_ARM_REG_R5,
                               UC_ARM_REG_R6, UC_ARM_REG_R7, UC_ARM_REG_R8,
                               UC_ARM_REG_R9, UC_ARM_REG_R10, UC_ARM_REG_R11,
                               UC_ARM_REG_R12, UC_ARM_REG_SP, UC_ARM_REG_LR,
                               UC_ARM_REG_PC)

uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
base, wsize = ae2.IMG_WINDOW
uc.mem_map(base, wsize)
uc.mem_write(cprobe.FLASH_OF_RAW0, img)
uc.mem_write(ADDR, cand)
for wbase, wsz in ae2.RAM_WINDOWS:
    uc.mem_map(wbase, wsz)
    uc.mem_write(wbase, b"\x00" * wsz if zero_ram
                 else ae2._seeded_window(wbase, wsz, CASE))
uc.mem_map(ae2.VMA_STACK, 0x10000)
uc.mem_map(ae2.VMA_SCRATCH, 0x10000)
uc.mem_write(ae2.VMA_SCRATCH, scratch)
uc.mem_map(ae2.VMA_SENTINEL, ae2.PAGE)
uc.mem_write(ae2.VMA_SENTINEL, b"\x70\x47" * (ae2.PAGE // 2))


def hook(uc, access, address, size_, value, _):
    page = address & ~(ae2.PAGE - 1)
    if page + ae2.PAGE >= 0x100000000:
        return False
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
        uc.mem_write(page, ae2._seeded_page(page, CASE))
        return True
    return False


uc.hook_add(UC_HOOK_MEM_INVALID, hook)
trace = []
span_lo, span_hi = ADDR, ADDR + len(cand)


def chook(uc, address, size_, _):
    trace.append(address)
    if span_lo <= address < span_hi:
        return
    if ae2.VMA_SENTINEL <= address < ae2.VMA_SENTINEL + ae2.PAGE:
        return
    uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))


uc.hook_add(UC_HOOK_CODE, chook)
reg_ids = [UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3,
           UC_ARM_REG_R4, UC_ARM_REG_R5, UC_ARM_REG_R6, UC_ARM_REG_R7,
           UC_ARM_REG_R8, UC_ARM_REG_R9, UC_ARM_REG_R10, UC_ARM_REG_R11,
           UC_ARM_REG_R12]
for rid, val in zip(reg_ids, regs):
    uc.reg_write(rid, val)
uc.reg_write(UC_ARM_REG_SP, ae2.VMA_STACK + 0x8000)
uc.reg_write(UC_ARM_REG_LR, ae2.VMA_SENTINEL | 1)
try:
    uc.emu_start(ADDR | 1, ae2.VMA_SENTINEL, count=CAP)
    print("trace run: emu_start returned; final PC =",
          hex(uc.reg_read(UC_ARM_REG_PC)))
except UcError as e:
    print("trace run: UcError", e, "PC =", hex(uc.reg_read(UC_ARM_REG_PC)))
print(f"trace: {len(trace)} instructions")
# compress: show first 60 PCs and, if looping, the repeating cycle tail
seq = [hex(a) for a in trace[:60]]
print("first PCs:", " ".join(seq))
if len(trace) > 60:
    tail = trace[-2000:]
    # find smallest repeating period in the tail
    from collections import Counter
    cnt = Counter(tail)
    print("tail hot PCs:", cnt.most_common(12))
