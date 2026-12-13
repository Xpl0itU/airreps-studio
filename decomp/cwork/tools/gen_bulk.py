#!/usr/bin/env python3
"""gen_bulk — pattern-based C candidate generator for small leaves.

Task AE2, step 5: the sample proved the pipeline; the bulk tranche
needs candidates at scale. This generator disassembles each small
promoted leaf (capstone) and translates the shapes that have an
unambiguous C rendering:

  - return constant (mov/movw, or ldr from the literal pool)
  - identity / move between argument registers
  - single field load (ldr/ldrh/ldrb/ldrsb/ldrsh [rB, #imm])
  - single field store (str/strh/strb)
  - one ALU op on arguments (add/sub/and/orr/eor/mul/shifts/mvn)
  - load-then-ALU and ALU-then-store two-op chains
  - cbz/cbnz guard around a single load/ALU
  - cmp + IT predicated constant select

Anything else is skipped (counted, not attempted). The generator
only AUTHORS candidates — conversion happens solely through the
ae2_probe proof ladder (byte-compare, then semantic check).

Usage: gen_bulk.py [--max-size 24] [--out-dir cwork/bulk]
                   [--manifest cwork/bulk-manifest.json]
Run with the decomp-tools venv python (capstone lives there).
"""
import argparse
import json
import struct
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
IMAGE = Path.home() / "workspace/airreps/firmware/unpacked_V310.1.865.10_fota.bin.raw"
FLASH_OF_RAW0 = 0x08122000

LOADS = {  # mnemonic -> (ctype, signed)
    "ldr": ("uint32_t", False), "ldrh": ("uint16_t", False),
    "ldrb": ("uint8_t", False), "ldrsh": ("int16_t", True),
    "ldrsb": ("int8_t", True),
}
STORES = {"str": "uint32_t", "strh": "uint16_t", "strb": "uint8_t"}
ALU2 = {"add": "+", "adds": "+", "sub": "-", "subs": "-", "and": "&",
        "ands": "&", "orr": "|", "eor": "^", "eors": "^",
        "mul": "*", "lsl": "<<", "lsls": "<<", "lsr": ">>",
        "lsrs": ">>", "asr": ">>", "asrs": ">>"}


def regname(idx):
    return f"a{idx}"


def translate(insns, code, addr):
    """Return C body lines (list) + return kind, or None."""
    from capstone.arm import ARM_OP_REG, ARM_OP_IMM, ARM_OP_MEM

    def ops(i):
        return i.operands

    def reg_idx(i, o):
        name = i.reg_name(o.reg)
        if name and name.startswith("r") and name[1:].isdigit():
            return int(name[1:])
        return None

    def imm_val(o):
        return o.imm

    # strip trailing bx lr
    if not insns or insns[-1].mnemonic != "bx":
        return None
    body = insns[:-1]
    if any(i.mnemonic in ("push", "pop", "bl", "blx", "b", "svc")
           for i in body):
        return None

    def load_expr(i):
        o = ops(i)
        if len(o) != 2 or o[1].type != ARM_OP_MEM:
            return None
        rd = reg_idx(i, o[0])
        base_name = i.reg_name(o[1].mem.base)
        if base_name == "pc":
            # literal-pool load: the constant itself
            pool = (i.address + 4) & ~3
            pool += o[1].mem.disp
            idx = pool - addr
            if 0 <= idx and idx + 4 <= len(code):
                val = struct.unpack("<I", code[idx:idx + 4])[0]
                return rd, f"0x{val:08X}u"
            return None
        if not (base_name.startswith("r") and base_name[1:].isdigit()):
            return None
        rb = int(base_name[1:])
        if o[1].mem.index != 0 or rb > 3:
            return None
        ctype = LOADS[i.mnemonic][0]
        disp = o[1].mem.disp
        return rd, (f"*({ctype} *)((uint8_t *){regname(rb)} + {disp})")

    def alu_expr(i, cur):
        """ALU op whose result lands in r0; cur maps reg->expr."""
        o = ops(i)
        m = i.mnemonic
        if m in ("uxtb", "uxth", "sxtb", "sxth"):
            if len(o) != 2:
                return None
            rd, rs = reg_idx(i, o[0]), reg_idx(i, o[1])
            if rd != 0:
                return None
            bits = {"uxtb": 8, "uxth": 16, "sxtb": 8, "sxth": 16}[m]
            src = cur.get(rs, regname(rs))
            if m.startswith("ux"):
                return f"({src} & {hex((1 << bits) - 1)})"
            return f"((int32_t)({src} << {32 - bits}) >> {32 - bits})"
        if m in ("mov", "movs"):
            if len(o) != 2 or reg_idx(i, o[0]) != 0:
                return None
            if o[1].type == ARM_OP_IMM:
                return str(imm_val(o[1]))
            rs = reg_idx(i, o[1])
            return cur.get(rs, regname(rs)) if rs is not None else None
        if m == "mvn":
            if len(o) != 2 or reg_idx(i, o[0]) != 0:
                return None
            rs = reg_idx(i, o[1])
            return f"~{cur.get(rs, regname(rs))}" if rs is not None else None
        if m in ALU2:
            if len(o) == 3:
                rd, ra, ob = reg_idx(i, o[0]), reg_idx(i, o[1]), o[2]
            elif len(o) == 2:
                rd, ra, ob = reg_idx(i, o[0]), reg_idx(i, o[0]), o[1]
            else:
                return None
            if rd != 0 or ra is None:
                return None
            lhs = cur.get(ra, regname(ra))
            if ob.type == ARM_OP_IMM:
                rhs = str(imm_val(ob))
            elif ob.type == ARM_OP_REG:
                rb = reg_idx(i, ob)
                rhs = cur.get(rb, regname(rb)) if rb is not None else None
                if rhs is None:
                    return None
            else:
                return None
            if m in ("asr", "asrs"):
                return f"((int32_t){lhs} >> {rhs})"
            return f"({lhs} {ALU2[m]} {rhs})"
        return None

    def store_stmt(i, value_expr=None):
        o = ops(i)
        if len(o) != 2 or o[1].type != ARM_OP_MEM:
            return None
        rs = reg_idx(i, o[0])
        base_name = i.reg_name(o[1].mem.base)
        if not (base_name.startswith("r") and base_name[1:].isdigit()):
            return None
        rb = int(base_name[1:])
        if o[1].mem.index != 0 or rb > 3 or rs is None or rs > 3:
            return None
        ctype = STORES[i.mnemonic]
        val = value_expr if value_expr is not None else regname(rs)
        return (f"*({ctype} *)((uint8_t *){regname(rb)} + "
                f"{o[1].mem.disp}) = {val};")

    n = len(body)
    if n == 0:
        return (["return a0;"], "value")
    if n == 1:
        i = body[0]
        if i.mnemonic in LOADS:
            r = load_expr(i)
            if r and r[0] == 0:
                return ([f"return {r[1]};"], "value")
            return None
        if i.mnemonic in STORES:
            s = store_stmt(i)
            return ([s], "void") if s else None
        if i.mnemonic in ALU2 or i.mnemonic in \
                ("mov", "movs", "mvn", "uxtb", "uxth", "sxtb", "sxth"):
            e = alu_expr(i, {})
            return ([f"return {e};"], "value") if e else None
        return None
    if n == 2:
        i, j = body
        # load then ALU on the loaded value
        if i.mnemonic in LOADS and j.mnemonic not in LOADS and \
                j.mnemonic not in STORES:
            r = load_expr(i)
            if r:
                e = alu_expr(j, {r[0]: r[1]})
                if e:
                    return ([f"return {e};"], "value")
            return None
        # ALU then store of r0
        if j.mnemonic in STORES:
            e = alu_expr(i, {})
            if e:
                o = ops(j)
                if reg_idx(j, o[0]) == 0:
                    s = store_stmt(j, value_expr=e)
                    if s:
                        return ([s], "void")
                else:
                    s = store_stmt(j)
                    if s:
                        return ([f"(void)({e});", s], "void")
            return None
        # guard: cbz/cbnz rX, ->ret around a single op
        if i.mnemonic in ("cbz", "cbnz"):
            o = ops(i)
            if len(o) == 2 and o[1].type == ARM_OP_IMM:
                rx = reg_idx(i, o[0])
                inner, kind = (translate([j, insns[-1]], code, addr)
                               or (None, None))
                if inner and rx is not None:
                    cond = f"{regname(rx)} == 0" if i.mnemonic == "cbz" \
                        else f"{regname(rx)} != 0"
                    if kind == "value":
                        return ([f"if ({cond}) {{",
                                 f"    return a0;",
                                 "}",
                                 ] + inner, "value")
                    return ([f"if (!({cond})) {{",
                             ] + [f"    {ln}" for ln in inner] + ["}"],
                            "void")
            return None
        # two ALU ops chained through r0
        e1 = alu_expr(i, {})
        if e1:
            e2 = alu_expr(j, {0: e1})
            if e2:
                return ([f"return {e2};"], "value")
        return None
    return None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--max-size", type=int, default=24)
    ap.add_argument("--out-dir", default="cwork/bulk")
    ap.add_argument("--manifest", default="cwork/bulk-manifest.json")
    args = ap.parse_args()
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
    led = json.loads((DECOMP / "ledger.json").read_text())["functions"]
    sample = json.loads((DECOMP / "cwork/sample/sample.json").read_text())
    sampled = {f["address"].lower() for f in sample["functions"]}
    img = IMAGE.read_bytes()
    out_dir = DECOMP / args.out_dir
    out_dir.mkdir(parents=True, exist_ok=True)
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    entries, skipped = [], 0
    used_names = set()
    for key, row in sorted(led.items()):
        if row.get("tier") != "byte-identical-recompiled":
            continue
        if not row.get("leaf") or row["size"] > args.max_size:
            continue
        if key.lower() in sampled:
            continue
        addr = row["address"]
        code = img[addr - FLASH_OF_RAW0: addr - FLASH_OF_RAW0 + row["size"]]
        insns = list(md.disasm(code, addr))
        if not insns or sum(i.size for i in insns) < row["size"] - 2:
            skipped += 1
            continue
        t = translate(insns, code, addr)
        if t is None:
            skipped += 1
            continue
        lines, kind = t
        name = row.get("name") or f"func_{addr:08x}"
        if not name.isidentifier() or name in used_names:
            name = f"func_{addr:08x}"
        used_names.add(name)
        dis = "\n".join(f" *   {i.mnemonic} {i.op_str}" for i in insns)
        ret = "uint32_t" if kind == "value" else "void"
        body = "\n".join(f"    {ln}" for ln in lines)
        src = f"""/*
 * {name} — S865 CM4 image, flash 0x{addr:08X}, {row['size']} bytes, leaf.
 * GENERATED candidate (tools/gen_bulk.py) from the original:
{dis}
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>

{ret} {name}(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{{
{body}
}}
"""
        fname = f"{name}__{addr:08x}.c"
        (out_dir / fname).write_text(src)
        entries.append({"address": f"0x{addr:08x}", "symbol": name,
                        "source": f"{args.out_dir}/{fname}",
                        "size": row["size"], "leaf": True,
                        "group": "bulk"})
    doc = {"purpose": "AE2 bulk tranche: generated candidates for "
                      "small promoted leaves (pattern translation; "
                      "proof via ae2_probe ladder)",
           "functions": entries}
    (DECOMP / args.manifest).write_text(json.dumps(doc, indent=1))
    print(f"generated {len(entries)} candidates, skipped {skipped}")


if __name__ == "__main__":
    main()
