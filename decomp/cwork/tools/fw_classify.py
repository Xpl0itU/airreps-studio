#!/usr/bin/env python3
"""fw_classify — Task FW Phase 2: classify the 84 FT formed-input
divergences (and FT's 12 promotions as control) by candidate-side
shape:
  POOLMIS  addr % 4 == 2 and the compiled candidate contains a
           pc-relative literal load whose pool target lies inside
           the candidate blob (GAS assembled the displacement for
           a 4-aligned section base; placement at a 2-mod-4
           address shifts the read by 2 bytes).
  TRAP     the candidate's decoded instruction stream contains
           a udf (GCC -fisolate-erroneous-paths-dereference trap
           for a provably-invalid rendered dereference).
  ABIEXIT  on the all-zero formed case the original completes
           with callee-saved registers changed from entry, the
           candidate completes with them restored to entry, and
           every compared diff is of that kind.
  OTHER    none of the above.
Static candidate analysis uses recursive-descent disassembly
of the candidate blob (pools are data, never decoded).
Output: fw-classify.json in cwork.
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
gb = _load("gen_band", "gen_band.py")

from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS  # noqa: E402
from capstone.arm import ARM_OP_MEM, ARM_OP_IMM, ARM_OP_REG  # noqa: E402

MD = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
MD.detail = True


def cand_static(cand, addr):
    """Recursive-descent decode of the candidate blob.
    Returns dict(ldr_pc_inblob, ldr_pc_total, has_udf, pool_words)."""
    end = addr + len(cand)
    seen = {}
    work = [addr]
    ldr_in = 0
    ldr_tot = 0
    has_udf = False
    pools = []
    while work:
        a = work.pop()
        while addr <= a < end and a not in seen:
            got = list(MD.disasm(cand[a - addr:a - addr + 4], a,
                                 count=1))
            if not got:
                break
            ins = got[0]
            seen[a] = ins
            mn = ins.mnemonic
            if mn == "udf":
                has_udf = True
            if mn == "ldr" and ins.operands and \
                    ins.operands[-1].type == ARM_OP_MEM and \
                    ins.operands[-1].mem.base != 0 and \
                    ins.reg_name(ins.operands[-1].mem.base) == "pc":
                ldr_tot += 1
                pool = ((a + 4) & ~3) + ins.operands[-1].mem.disp
                if addr <= pool < end:
                    ldr_in += 1
                    pools.append(pool)
            # control flow
            nxt = a + ins.size
            if mn in ("b", "b.w") or (mn.startswith("b") and
                                     mn not in ("bic", "bkpt") and
                                     ins.operands and
                                     ins.operands[-1].type == ARM_OP_IMM
                                     and "." not in mn):
                t = ins.operands[-1].imm
                if addr <= t < end:
                    work.append(t)
                if mn in ("b", "b.w"):
                    break
            elif mn in ("bx", "pop") or "pc" in ins.op_str.split(",")[-1] \
                    and mn in ("mov", "ldr"):
                break
            elif mn in ("bl", "blx", "cbz", "cbnz"):
                if ins.operands and ins.operands[-1].type == ARM_OP_IMM:
                    t = ins.operands[-1].imm
                    if addr <= t < end:
                        work.append(t)
            elif mn.startswith("b") and ins.operands and \
                    ins.operands[-1].type == ARM_OP_IMM and \
                    mn not in ("bic",):
                t = ins.operands[-1].imm
                if addr <= t < end:
                    work.append(t)
            a = nxt
    return {"ldr_pc_inblob": ldr_in, "ldr_pc_total": ldr_tot,
            "has_udf": has_udf, "pools": [hex(p) for p in pools]}


def build_cand(prior, addr_s):
    src = DECOMP / prior["probe_source"]
    cname, opt = prior["probe_semantic_build"].split("@")
    cfg = dict(cprobe.COMPILERS[cname])
    cfg["extra"] = list(cfg.get("extra", [])) + \
        ["-include", str(HERE / "ghidra_types.h")]
    symbol = f"fn_{int(addr_s, 16):08x}"
    obj = cprobe.compile_obj(cfg, src, opt, f"fwc_{symbol}_{cname}")
    return cprobe.section_bytes(cfg, obj, symbol, f"fwc_{symbol}_x")


def main():
    img = cprobe.IMAGE.read_bytes()
    FLASH = cprobe.FLASH_OF_RAW0
    led = json.loads((DECOMP / "ledger.json").read_text())
    pay = json.loads((HERE.parent / "adjudication-ft.json").read_text())
    priors = {}
    for f in ("adjudication-fq.json", "adjudication-fr.json",
              "adjudication-fs.json"):
        d = json.loads((HERE.parent / f).read_text())
        priors.update(d)
    targets = {}
    for a, e in pay.items():
        v = e.get("verdict") or ""
        if "divergence" in v:
            targets[a] = "div"
        elif v.startswith("PROMOTE"):
            targets[a] = "promo"
    out = {}
    for addr_s in sorted(targets):
        addr = int(addr_s, 16)
        prior = priors.get(addr_s) or pay[addr_s]
        size = led[addr_s]["size"]
        sc = prior.get("size_correction")
        if sc:
            size = sc.get("adjudicated_span") or size
        orig = img[addr - FLASH: addr - FLASH + size]
        try:
            cand = build_cand(prior, addr_s)
            st = cand_static(cand, addr)
        except Exception as e:
            out[addr_s] = {"group": targets[addr_s],
                           "error": f"{type(e).__name__}: {e}"}
            print(addr_s, "ERR", e, flush=True)
            continue
        # all-zero formed case, both sides
        struct = ft.derive(addr, size, img)
        regs0 = ft.base_regs(struct)
        image, pokes = ft.build_case(struct, "all-zero",
                                     ft.PROFILES[0][1], img)
        o, oerr, _ = ae2._run_vma(orig, addr, regs0, image, 1000,
                                  cap=40000, pokes=pokes or None)
        c, cerr, _ = ae2._run_vma(cand, addr, regs0, image, 1000,
                                  cap=40000, pokes=pokes or None)
        rec = {"group": targets[addr_s], "size": size,
               "addr_mod4": addr % 4, "cand_len": len(cand), **st}
        if o is None:
            rec["az_orig"] = f"skip: {oerr}"
        elif c is None:
            rec["az_orig"] = "complete"
            rec["az_cand"] = f"nonreturn: {cerr}"
        else:
            diffs = [i for i in ft.CMP_REGS if o[0][i] != c[0][i]]
            rec["az_orig"] = "complete"
            rec["az_cand"] = "complete"
            rec["az_diffs"] = [f"r{i}" for i in diffs]
            rec["az_sp_diff"] = o[1] != c[1]
            o_mem = {k: v for k, v in o[2].items() if k != "stack"}
            c_mem = {k: v for k, v in c[2].items() if k != "stack"}
            rec["az_mem_diff"] = o_mem != c_mem
            # ABIEXIT: every reg diff is r4-r11, candidate exit ==
            # entry there, original exit != entry
            rec["az_abiexit"] = bool(diffs) and all(
                4 <= i <= 11 and c[0][i] == regs0[i] and
                o[0][i] != regs0[i] for i in diffs) and \
                not rec["az_sp_diff"] and not rec["az_mem_diff"]
        rec["poolmis"] = addr % 4 == 2 and st["ldr_pc_inblob"] > 0
        rec["trap"] = st["has_udf"]
        out[addr_s] = rec
        print(addr_s, rec["group"], "mod4", addr % 4,
              "ldr_in", st["ldr_pc_inblob"], "udf", st["has_udf"],
              "az", rec.get("az_cand"), rec.get("az_diffs", ""),
              "abi", rec.get("az_abiexit", ""), flush=True)
    (HERE.parent / "fw-classify.json").write_text(
        json.dumps(out, indent=1))
    print("wrote fw-classify.json", len(out))


if __name__ == "__main__":
    main()
