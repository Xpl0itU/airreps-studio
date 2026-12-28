#!/usr/bin/env python3
"""fw_readjudicate — Task FW: re-adjudicate the 84 FT
formed-input divergence records under the convicted fixes
(ft_formed BUILD_EXTRA_FLAGS trap suppression + PREFIX_MOD4_2
literal-pool placement surgery), checkpointing to
adjudication-fw-raw.json. Each record also gets a fw_diag
block: the all-zero formed case's exit state on both sides
under the fixed machinery, and the original span's exit
shape (does the span contain a restoring return at all).
Usage: fw_readjudicate.py [--addrs a,b,c] [--out name]
Run with the decomp-tools venv python."""
import argparse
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
gb = _load("gen_band", "gen_band.py")

ft.BUILD_EXTRA_FLAGS = ["-fno-isolate-erroneous-paths-dereference",
                        "-fno-delete-null-pointer-checks"]
ft.PREFIX_MOD4_2 = True
ft.VMA_LINK = True

from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS  # noqa: E402

MD = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
MD.detail = True


def span_shape(addr, size):
    """Exit shape of the original span: does recursive
    descent find a restoring return (pop {..pc} / bx lr /
    mov pc,lr / ldr pc)? Which r4-r11 does the span write?"""
    try:
        fn = gb.Func(addr, size, MD)
        insns = list(fn.insns.values())
    except Exception:
        return {"decode_error": True}
    has_return = False
    writes = set()
    for ins in insns:
        mn = ins.mnemonic
        ops = ins.op_str
        if mn == "pop" and "pc" in ops:
            has_return = True
        if mn == "bx" and ops.strip() == "lr":
            has_return = True
        if mn in ("mov", "ldr") and ops.split(",")[0].strip() == "pc":
            has_return = True
        if ins.operands:
            from capstone.arm import ARM_OP_REG
            o0 = ins.operands[0]
            if o0.type == ARM_OP_REG:
                rn = ins.reg_name(o0.reg)
                if rn in {f"r{i}" for i in range(4, 12)} and \
                        mn not in ("cmp", "cmn", "tst", "str",
                                   "strb", "strh", "push"):
                    writes.add(rn)
    return {"has_restoring_return": has_return,
            "r4_11_written": sorted(writes)}


def exit_diag(addr, size, img, prior, case_name="all-zero",
              case_idx=1000):
    """One formed case on both sides under the FIXED
    candidate build (same compile path as adjudicate)."""
    FLASH = cprobe.FLASH_OF_RAW0
    orig = img[addr - FLASH: addr - FLASH + size]
    src = DECOMP / prior["probe_source"]
    cname, opt = prior["probe_semantic_build"].split("@")
    cfg = dict(cprobe.COMPILERS[cname])
    cfg["extra"] = list(cfg.get("extra", [])) + \
        ["-include", str(HERE / "ghidra_types.h")] + \
        list(ft.BUILD_EXTRA_FLAGS)
    symbol = f"fn_{addr:08x}"
    cand = ft.compile_candidate(cfg, src, opt, symbol, addr,
                                size, f"fwd_{symbol}_{cname}")
    struct = ft.derive(addr, size, img)
    regs0 = ft.base_regs(struct)
    prof = dict(ft.PROFILES)[case_name]
    image, pokes = ft.build_case(struct, case_name, prof, img)
    o, oerr, _ = ae2._run_vma(orig, addr, regs0, image, case_idx,
                              cap=40000, pokes=pokes or None)
    c, cerr, _ = ae2._run_vma(cand, addr, regs0, image, case_idx,
                              cap=40000, pokes=pokes or None)
    d = {"entry_r4_11": [f"0x{v:08x}" for v in regs0[4:12]]}
    if o is None:
        d["orig"] = f"skip: {oerr}"
        return d
    if c is None:
        d["orig"] = "complete"
        d["cand"] = f"nonreturn: {cerr}"
        return d
    diffs = [i for i in ft.CMP_REGS if o[0][i] != c[0][i]]
    o_mem = {k: v for k, v in o[2].items() if k != "stack"}
    c_mem = {k: v for k, v in c[2].items() if k != "stack"}
    d["orig"] = "complete"
    d["cand"] = "complete"
    d["orig_sp"] = f"0x{o[1]:08x}"
    d["cand_sp"] = f"0x{c[1]:08x}"
    d["diffs"] = [f"r{i}" for i in diffs]
    d["sp_diff"] = o[1] != c[1]
    d["mem_diff"] = o_mem != c_mem
    d["orig_exit_r4_11"] = [f"0x{v:08x}" for v in o[0][4:12]]
    d["cand_exit_r4_11"] = [f"0x{v:08x}" for v in c[0][4:12]]
    d["abiexit"] = bool(diffs) and all(
        4 <= i <= 11 and c[0][i] == regs0[i] and
        o[0][i] != regs0[i] for i in diffs) and \
        not d["sp_diff"] and not d["mem_diff"]
    return d


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--addrs", default=None)
    ap.add_argument("--out", default="adjudication-fw-raw.json")
    args = ap.parse_args()
    pay = json.loads((HERE.parent / "adjudication-ft.json")
                     .read_text())
    addrs = [a for a, e in sorted(pay.items())
             if "divergence" in (e.get("verdict") or "")]
    priors = {}
    for f in ("adjudication-fq.json", "adjudication-fr.json",
              "adjudication-fs.json"):
        d = json.loads((HERE.parent / f).read_text())
        for a in addrs:
            if a in d:
                priors[a] = d[a]
    only = set(args.addrs.split(",")) if args.addrs else None
    outp = HERE.parent / args.out
    raw = {}
    if outp.exists():
        raw = json.loads(outp.read_text())
    img = cprobe.IMAGE.read_bytes()
    led = json.loads((DECOMP / "ledger.json").read_text())
    for addr_s in addrs:
        if only is not None and addr_s not in only:
            continue
        if addr_s in raw:
            continue
        addr = int(addr_s, 16)
        try:
            rec = ft.adjudicate(addr_s, priors[addr_s], img, MD)
            size = led[addr_s]["size"]
            sc = priors[addr_s].get("size_correction")
            if sc:
                size = sc.get("adjudicated_span") or size
            rec["fw_diag"] = exit_diag(addr, size, img,
                                       priors[addr_s])
            rec["fw_span"] = span_shape(addr, size)
        except Exception as e:
            rec = {"address": addr_s,
                   "error": f"{type(e).__name__}: {e}"}
        raw[addr_s] = rec
        st = ("ERR " + rec["error"][:70] if "error" in rec else
              f"comparable={rec['comparable']} "
              f"cov={rec['blocks_covered']}/{rec['blocks_total']} "
              f"fail={rec['fail_detail']}")
        print(f"{addr_s}: {st}", flush=True)
        outp.write_text(json.dumps(raw, indent=1))
    print(f"done: {len(raw)} records")


if __name__ == "__main__":
    main()
