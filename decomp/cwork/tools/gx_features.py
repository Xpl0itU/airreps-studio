#!/usr/bin/env python3
"""gx_features — per-record features for the non-fragment
GX FAIL residue: VFP density of the original span,
candidate-source FP markers, extended fragment test
(push/pop balance). Output: gx-features.json.
"""
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import ft_formed as ft  # noqa: E402
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB  # noqa: E402

CW = HERE.parent
IMG = ft.IMAGE.read_bytes()
FLASH = ft.FLASH
md = Cs(CS_ARCH_ARM, CS_MODE_THUMB)
md.detail = True

VFP_PREFIX = ("v", "fld", "fst", "fmrs", "fmsr", "fcpy", "fadd",
              "fsub", "fmul", "fdiv", "fcmp", "fconst", "fsqrt")


def features(addr, size, src_path):
    blob = IMG[addr - FLASH: addr - FLASH + size]
    n = 0
    vfp = 0
    pushes = 0
    pops_with_pc = 0
    bx_lr = 0
    for ins in md.disasm(blob, addr):
        n += 1
        m = ins.mnemonic
        if m.startswith(VFP_PREFIX) or m in ("vmov", "vldr",
                                             "vstr", "vpush",
                                             "vpop", "vcmp",
                                             "vadd", "vsub",
                                             "vmul", "vdiv"):
            vfp += 1
        if m == "push":
            pushes += 1
        if m == "pop":
            pops_with_pc += 1
        if m == "bx" and "lr" in ins.op_str:
            bx_lr += 1
    src_markers = {}
    if src_path:
        try:
            text = (CW.parent / src_path).read_text(errors="replace")
        except OSError:
            text = ""
        src_markers = {
            "aeabi": "__aeabi" in text,
            "f32_helpers": ("_f32" in text or "_u32f" in text),
            "double_ops": ("double" in text),
        }
    return {"insns": n, "vfp": vfp,
            "vfp_frac": round(vfp / n, 2) if n else 0,
            "pushes": pushes, "pops": pops_with_pc, "bx_lr": bx_lr,
            **src_markers}


def main():
    rest = json.loads(open("/tmp/gx-rest.json").read())
    pop = {r["address"]: r for r in
           json.loads((CW / "population-gx-formed.json")
                      .read_text())["functions"]}
    out = {}
    for addr_s in rest:
        rec = pop[addr_s]
        src = (rec.get("prior") or {}).get("probe_source")
        out[addr_s] = features(int(addr_s, 16), rec["size"], src)
    (CW / "gx-features.json").write_text(json.dumps(out, indent=1))
    from collections import Counter
    print("records:", len(out))
    print("vfp_frac>=0.3:", sum(1 for v in out.values()
                                if v["vfp_frac"] >= 0.3))
    print("aeabi in cand:", sum(1 for v in out.values()
                                if v.get("aeabi")))
    print("f32 helpers:", sum(1 for v in out.values()
                              if v.get("f32_helpers")))


if __name__ == "__main__":
    main()
