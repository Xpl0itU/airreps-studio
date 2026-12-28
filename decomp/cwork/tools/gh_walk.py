#!/usr/bin/env python3
"""gh_walk — Task GH walk-record diagnosis + block reachability.

reach: build the original's static instruction graph (capstone
over the record's span plus declared callees' spans) and report
whether each given block address is statically reachable from
the record's entry.

walk: regenerate a named semantic_check_vma case exactly (the
gh_diag3 pattern), then run the original and the linked
candidate via ae2._run_vma at escalating instruction caps and
report completion + exit r0-r3 at each cap.

Usage: gh_walk.py reach <addr> <blk,blk,...>
       gh_walk.py walk <addr> <case>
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
ftf = _load("ft_formed", "ft_formed.py")
gen_band = ae2.gen_band

CLS = json.loads((HERE.parent / "gh-classify.json").read_text())
GE = json.loads((HERE.parent / "adjudication-ge.json").read_text())
SPAN_OVERRIDE = {"0x082f81a0": 92}
DECLARED = {"0x082355bc": [0x08235620, 0x082357f0]}


def size_of(addr_s):
    return SPAN_OVERRIDE.get(addr_s, CLS[addr_s]["size"])


def linked_cand(addr_s):
    addr = int(addr_s, 16)
    size = size_of(addr_s)
    src = DECOMP / GE[addr_s]["probe_source"]
    symbol = f"fn_{addr:08x}"
    cfg = dict(cprobe.COMPILERS["gcc13"])
    cfg["extra"] = list(cfg.get("extra", [])) + \
        ["-include", str(HERE / "ghidra_types.h")]
    obj = cprobe.compile_obj(cfg, src, "-Os", f"ghw_{symbol}")
    cand = ftf._link_extract(cfg, obj, symbol, addr, size,
                             f"ghw_{symbol}", addr)
    img = cprobe.IMAGE.read_bytes()
    orig = img[addr - cprobe.FLASH_OF_RAW0:
               addr - cprobe.FLASH_OF_RAW0 + size]
    return orig, cand, size


def reach(addr_s, targets):
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, \
        CS_MODE_MCLASS
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    addr = int(addr_s, 16)
    img = cprobe.IMAGE.read_bytes()
    spans = [(addr, size_of(addr_s))]
    for c in DECLARED.get(addr_s, []):
        cs = f"0x{c:08x}"
        if cs in CLS:
            spans.append((c, size_of(cs)))
    edges = {}
    for base, span in spans:
        code = img[base - cprobe.FLASH_OF_RAW0:
                   base - cprobe.FLASH_OF_RAW0 + span]
        for ins in md.disasm(code, base):
            nxt = ins.address + ins.size
            edges.setdefault(ins.address, set()).add(nxt)
            if ins.mnemonic.startswith("b") and \
                    ins.op_str.startswith("#"):
                try:
                    edges[ins.address].add(
                        int(ins.op_str[1:], 0) & ~1)
                except ValueError:
                    pass
    seen = set()
    stack = [addr]
    while stack:
        pc = stack.pop()
        if pc in seen:
            continue
        seen.add(pc)
        stack.extend(t for t in edges.get(pc, ())
                     if t not in seen)
    return {t: (int(t, 16) in seen) for t in targets}


def case_inputs(addr, case_idx):
    rng_master = random.Random(addr)
    for ci in range(case_idx + 1):
        rng = random.Random(rng_master.randrange(1 << 30) + ci)
        zero_ram = (ci % 4 == 3)
        scratch = b"\x00" * 0x10000 if zero_ram else \
            bytes(rng.randrange(256) for _ in range(4096)) + \
            b"\x00" * (0x10000 - 4096)
        family = ci % 3
        if family == 0:
            regs = [rng.randrange(0, 256) for _ in range(13)]
        elif family == 1:
            base = ae2.VMA_SCRATCH + 0x100
            offs = sorted(rng.randrange(0, 0x40) * 4
                          for _ in range(4))
            regs = [base + o for o in offs] + \
                [rng.randrange(0, 256) for _ in range(9)]
        else:
            regs = []
            for _ in range(13):
                kind = rng.randrange(4)
                if kind == 0:
                    regs.append(rng.randrange(0, 64))
                elif kind == 1:
                    regs.append(ae2.VMA_SCRATCH +
                                rng.randrange(0, 0x800) * 4)
                elif kind == 2:
                    regs.append(rng.randrange(0, 2 ** 32))
                else:
                    regs.append(ae2.VMA_SCRATCH +
                                rng.randrange(0, 0x1000))
    return regs, scratch, zero_ram


def walk(addr_s, case_idx):
    addr = int(addr_s, 16)
    orig, cand, size = linked_cand(addr_s)
    regs, scratch, zero_ram = case_inputs(addr, case_idx)
    callees = {int(a) for a in DECLARED.get(addr_s, [])} or None
    rel = addr_s == "0x082355bc"
    print(f"{addr_s} case {case_idx} regs r0-r3:",
          [hex(r) for r in regs[:4]], "zero_ram:", zero_ram)
    o, oerr, _ = ae2._run_vma(orig, addr, regs, scratch, case_idx,
                              zero_ram=zero_ram, cap=40000,
                              callees=callees)
    print("  orig @40k:", "completed" if o else oerr,
          [hex(x) for x in o[0][:4]] if o else "")
    for cap in (300000, 1000000, 3000000, 10000000):
        c, cerr, _ = ae2._run_vma(cand, addr, regs, scratch,
                                  case_idx, zero_ram=zero_ram,
                                  cap=cap, callees=callees)
        print(f"  cand @{cap}:", "completed" if c else cerr,
              [hex(x) for x in c[0][:4]] if c else "")
        if c:
            break


if __name__ == "__main__":
    if sys.argv[1] == "reach":
        print(json.dumps(reach(sys.argv[2],
                               sys.argv[3].split(",")),
                         indent=1))
    else:
        walk(sys.argv[2], int(sys.argv[3]))
