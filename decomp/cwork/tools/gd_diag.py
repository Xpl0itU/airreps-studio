#!/usr/bin/env python3
"""gd_diag — Task GD diagnostic: rerun one GC fragment-parent
record's formed cases on both sides with FULL exit-state
comparison (all compared regs, SP, memory-write windows),
plus a traced original run (executed-address range, exit
route). Diagnosis only; no verdicts.

Mirrors gc_formed_run's configuration exactly: FW build
fixes, FRAME_RELATIVIZE on, ENTRY_APSR = 0, candidate built
through gc_formed's compile path.

Usage: gd_diag.py <addr> [case_name]
Run with the decomp-tools venv python."""
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))

import cprobe  # noqa: E402
import gc_formed  # noqa: E402
import fw_trace  # noqa: E402

ft = gc_formed.ft
ft.BUILD_EXTRA_FLAGS = [
    "-fno-isolate-erroneous-paths-dereference",
    "-fno-delete-null-pointer-checks"]
ft.PREFIX_MOD4_2 = True
ft.VMA_LINK = True
ft.FRAME_RELATIVIZE = True
ft.ENTRY_APSR = 0
ft.JOINT_STEERING = True

ae2 = ft.ae2
CW = DECOMP / "cwork"
FLASH = cprobe.FLASH_OF_RAW0
REGNAMES = ["r0", "r1", "r2", "r3", "r4", "r5", "r6", "r7",
            "r8", "r9", "r10", "r11", "r12"]


def build(addr_s):
    prior = json.loads((CW / "adjudication-gc.json")
                       .read_text())[addr_s]
    led = json.loads((DECOMP / "ledger.json").read_text())
    size = led[addr_s]["size"]
    sc = prior.get("size_correction")
    if sc:
        size = sc.get("adjudicated_span") or size
    img = cprobe.IMAGE.read_bytes()
    addr = int(addr_s, 16)
    orig = img[addr - FLASH: addr - FLASH + size]
    src = DECOMP / prior["probe_source"]
    cname, opt = prior["probe_semantic_build"].split("@")
    cfg = dict(cprobe.COMPILERS[cname])
    cfg["extra"] = list(cfg.get("extra", [])) + \
        ["-include", str(HERE / "ghidra_types.h")] + \
        list(ft.BUILD_EXTRA_FLAGS)
    symbol = f"fn_{addr:08x}"
    cand = ft.compile_candidate(cfg, src, opt, symbol, addr, size,
                                f"gd_{symbol}_{cname}")
    struct = ft.derive(addr, size, img)
    regs0 = ft.base_regs(struct)
    cases = {}
    for name, prof in ft.PROFILES:
        if prof is None:
            continue
        image, pokes = ft.build_case(struct, name, prof, img)
        cases[name] = {"name": name, "regs": list(regs0),
                       "image": image, "pokes": pokes}
    return addr, size, orig, cand, struct, cases, prior


PROFILE_IDX = {name: 1000 + i
               for i, (name, _) in enumerate(ft.PROFILES)}


def full_run(code, addr, case, cap=40000, idx=None):
    if idx is None:
        idx = PROFILE_IDX.get(case.get("name"), 0)
    kw = {"cap": cap, "pokes": case["pokes"] or None,
          "entry_apsr": 0}
    return ae2._run_vma(code, addr, case["regs"], case["image"],
                        idx, **kw)


def main():
    addr_s = sys.argv[1]
    want = sys.argv[2] if len(sys.argv) > 2 else None
    addr, size, orig, cand, struct, cases, prior = build(addr_s)
    print(f"{addr_s} size={size} frag={prior.get('gc_fragment')}")
    print(f"GC verdict: {prior['verdict'][:200]}")
    print(f"struct: args={struct.get('args')} globals="
          f"{len(struct.get('globals', {}))}")
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB)
    print("span disassembly:")
    for i in md.disasm(orig, addr):
        print(f"  {i.address:#010x}: {i.mnemonic:8s} {i.op_str}")
    for name, case in cases.items():
        if want and name != want:
            continue
        o, oerr, _ = full_run(orig, addr, case)
        c, cerr, _ = full_run(cand, addr, case)
        print(f"case {name}: orig={'None:' + str(oerr) if o is None else 'ok'} "
              f"cand={'None:' + str(cerr) if c is None else 'ok'}")
        if o is None or c is None:
            continue
        for i in ft.CMP_REGS:
            if o[0][i] != c[0][i]:
                print(f"  {REGNAMES[i]}: orig {o[0][i]:#010x} "
                      f"cand {c[0][i]:#010x}")
        if o[1] != c[1]:
            print(f"  SP: orig {o[1]:#010x} cand {c[1]:#010x} "
                  f"(delta {o[1] - c[1]:+#x})")
        o_mem = {k: v for k, v in o[2].items() if k != "stack"}
        c_mem = {k: v for k, v in c[2].items() if k != "stack"}
        if o_mem != c_mem:
            keys = [k for k in set(o_mem) | set(c_mem)
                    if o_mem.get(k) != c_mem.get(k)]
            print(f"  mem windows differ: {keys}")
            for k in keys[:3]:
                ov, cv = o_mem.get(k), c_mem.get(k)
                if isinstance(ov, (bytes, bytearray)) and \
                        isinstance(cv, (bytes, bytearray)):
                    ds = [j for j in range(min(len(ov), len(cv)))
                          if ov[j] != cv[j]]
                    print(f"    {k}: {len(ds)} bytes differ, "
                          f"first at {ds[:6] if ds else []}")
        else:
            print("  memory writes equal (non-stack)")
        # traced original run for the exit route
        t = fw_trace.run_traced(orig, addr, case["regs"],
                                case["image"], 0,
                                pokes=case["pokes"])
        tr = t["trace"]
        if tr:
            print(f"  orig trace tail: "
                  f"{[hex(x) for x in tr[-8:]]} pc={t['pc']:#x} "
                  f"err={t['err']}")


if __name__ == "__main__":
    main()
