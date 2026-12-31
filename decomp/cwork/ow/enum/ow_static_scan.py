#!/usr/bin/env python3
"""OW-ENUM static scan: computed-reference sites in stock S865 CM4 segment.

Classes (site = instruction whose transfer target is not encoded as an
immediate in the instruction stream):
  TBB / TBH          table branch (table bytes follow the instruction)
  BX_REG             bx rN, rN != lr  (bx lr = plain return idiom, excluded)
  BLX_REG            blx rN (any rN; blx lr would be nonsense, none expected)
  LDR_PC             ldr pc, [...] (literal or register form)
  MOV_PC             mov pc, rN, rN != lr (mov pc, lr = return idiom, excluded)
  POP_PC             pop / ldmia sp!, {..., pc}  -- COUNTED SEPARATELY and
                     excluded from the headline universe: target is the
                     stacked return address supplied by a direct caller,
                     i.e. the ordinary call graph, not a computed
                     reference the relayout must recompute.
Exclusion rule (headline universe): return idioms BX LR, MOV PC,LR and
POP_PC are out; everything else whose target comes from a register or a
table is in.

Universe scope: instructions are decoded ONLY inside census spans
(decomp/census-s865.json) of the sha-proven stock segment (base
0x081CA000, raw offset 0xA8000, len 0x19D000 of
unpacked_V310.1.865.10_fota.bin.raw). Bytes outside census spans
(data, literal pools, unmodelled code) are not decoded, so the count
is the census-bounded approximation of the true site universe, not
the true universe. That gap is named in RESULTS-OW-ENUM.md.

Decode: capstone 5.0.7 Thumb+M-class over each span (the invocation
prior tasks use, e.g. fi_runtrace.py / ae2_probe.py), skipping bytes
capstone cannot decode inside a span (literal pools) and resyncing
at the next 2-byte boundary.
"""
import hashlib, json, sys
from pathlib import Path
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS, CS_OP_REG, CS_OP_MEM
from capstone.arm import ARM_REG_PC, ARM_REG_LR

ROOT = Path.home() / "workspace/airreps/ow-wt"
RAW = Path.home() / "workspace/airreps/firmware/unpacked_V310.1.865.10_fota.bin.raw"
BASE, RAW_OFF, SEG_LEN = 0x081CA000, 0xA8000, 0x19D000
OUT = Path(__file__).resolve().parent

raw = RAW.read_bytes()
seg = raw[RAW_OFF:RAW_OFF + SEG_LEN]
assert len(seg) == SEG_LEN
print("segment sha256:", hashlib.sha256(seg).hexdigest())

census = json.loads((ROOT / "decomp/census-s865.json").read_text())["functions"]
spans = sorted((r["address"], r["address"] + r["size"]) for r in census if r["size"] > 0)
print("census records:", len(spans))

md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
md.detail = True

def reg(i, k):
    return i.operands[k].reg if len(i.operands) > k and i.operands[k].type == CS_OP_REG else None

sites = []
for lo, hi in spans:
    code = seg[lo - BASE:hi - BASE]
    for ins in md.disasm(code, lo):
        m = ins.mnemonic.lower().replace(".w", "")
        cls = None
        if m in ("tbb", "tbh"):
            cls = m.upper()
        elif m == "bx":
            r = reg(ins, 0)
            if r is not None and r != ARM_REG_LR:
                cls = "BX_REG"
        elif m == "blx":
            if reg(ins, 0) is not None:
                cls = "BLX_REG"
        elif m == "ldr" and reg(ins, 0) == ARM_REG_PC:
            cls = "LDR_PC"
        elif m == "mov" and reg(ins, 0) == ARM_REG_PC:
            r = reg(ins, 1)
            if r is not None and r != ARM_REG_LR:
                cls = "MOV_PC"
        elif m in ("pop", "ldm", "ldmia", "ldm.w", "ldmia.w"):
            if any(o.type == CS_OP_REG and o.reg == ARM_REG_PC for o in ins.operands):
                cls = "POP_PC"
        if cls:
            sites.append({"pc": ins.address, "class": cls,
                          "bytes": ins.bytes.hex(), "text": f"{ins.mnemonic} {ins.op_str}",
                          "reg_name": (ins.reg_name(ins.operands[0].reg) if cls in ("BX_REG", "BLX_REG") and ins.operands else None)})

# Census spans overlap (contained records): the same PC is decoded
# once per containing span. Dedupe by PC — a site is an address.
seen = {}
for s in sites:
    seen.setdefault(s["pc"], s)
sites = sorted(seen.values(), key=lambda s: s["pc"])

from collections import Counter
cnt = Counter(s["class"] for s in sites)
print("sites by class:", dict(cnt))
headline = [s for s in sites if s["class"] != "POP_PC"]
print("headline universe (excl POP_PC):", len(headline), " POP_PC separate:", cnt["POP_PC"])
(OUT / "ow_sites.json").write_text(json.dumps(
    {"segment_sha256": hashlib.sha256(seg).hexdigest(), "base": BASE,
     "seg_len": SEG_LEN, "census_records": len(spans),
     "counts": dict(cnt), "headline_total": len(headline), "sites": sites}, indent=1))
print("wrote ow_sites.json")
