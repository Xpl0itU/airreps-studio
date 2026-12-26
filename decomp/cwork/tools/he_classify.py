#!/usr/bin/env python3
"""he_classify — Task HE: mechanical pre-classification of
he_trace output into the two candidate-placement shapes
convicted on the lead records, for human confirmation:

(c1) ext-target-in-blob: the original has a direct call
  target T outside its own span but inside the (longer)
  candidate blob, and the candidate's trace executes at
  T — the candidate runs its own bytes as the callee
  while the original gets the harness abstraction.
(c2) table-not-materialised: the candidate's deciding
  register/memory value is produced by a load whose
  effective address lies outside the candidate blob
  (a .rodata/literal table the .text-only extraction
  never placed); the run reads original-image bytes
  there instead.

Everything not matching stays UNCLASSIFIED for manual
trace review. Reads he-traces.json + he-trace-<addr>.json
+ the GX/HB priors (for orig/cand code bytes via a fresh
capture-free rebuild: orig bytes come from the image,
cand length from the trace entry; the cand code bytes
are re-derived from the per-record trace file's steps
only for pc disassembly — EA computation uses the step
register state recorded in the analysis).

Usage: he_classify.py [0xADDR ...]
"""
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
CW = HERE.parent
sys.path.insert(0, str(HERE))

import ft_formed as ft  # noqa: E402
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB  # noqa: E402

_md = Cs(CS_ARCH_ARM, CS_MODE_THUMB)
_md.detail = True
_md.skipdata = True
IMG = ft.IMAGE.read_bytes()
FLASH = ft.FLASH
REGNAMES = ["r0", "r1", "r2", "r3", "r4", "r5", "r6", "r7",
            "r8", "r9", "r10", "r11", "r12", "sp", "lr"]


def call_targets(code, base):
    """Direct bl/blx immediate targets of a code blob."""
    out = set()
    for ins in _md.disasm(code, base):
        if ins.mnemonic.startswith("bl") and \
                ins.operands and ins.operands[0].type == 2:
            out.add(ins.operands[0].imm)
    return out


def load_ea(ins, regs):
    """Effective address of a load instruction from the
    recorded register state (dict name->int), or None."""
    if not ins.operands:
        return None
    mem = None
    for opn in ins.operands:
        if opn.type == 3:  # mem
            mem = opn.mem
    if mem is None:
        return None
    base = ins.reg_name(mem.base)
    ea = regs.get(base)
    if ea is None:
        return None
    if mem.index:
        idx = ins.reg_name(mem.index)
        v = regs.get(idx)
        if v is None:
            return None
        sh = mem.shift
        if sh.type == 1 and sh.value:  # LSL
            v = (v << sh.value) & 0xFFFFFFFF
        ea += v
    ea += mem.disp
    return ea & 0xFFFFFFFF


def classify(addr_s):
    addr = int(addr_s, 16)
    summ = json.loads((CW / "he-traces.json").read_text())
    e = summ[addr_s]
    an = e["analysis"]
    full = json.loads((CW / f"he-trace-{addr_s}.json")
                      .read_text())
    olen, clen = e["orig_len"], e["cand_len"]
    orig = IMG[addr - FLASH: addr - FLASH + olen]
    res = {"address": addr_s, "kind": an["kind"],
           "class": "UNCLASSIFIED", "evidence": ""}
    # (c1): orig out-of-span call target inside cand blob,
    # executed by cand
    targets = {t for t in call_targets(orig, addr)
               if not (addr <= t < addr + olen)}
    inblob = {t for t in targets
              if addr + olen <= t < addr + clen}
    if inblob:
        cand_pcs = {s[0] for s in full["cand_steps_full"]}
        hit = inblob & cand_pcs
        if hit:
            res["class"] = "(c1) ext-target-in-blob"
            res["evidence"] = (
                f"orig call target(s) {[hex(t) for t in hit]} "
                f"outside orig span ({olen} B) but inside cand "
                f"blob ({clen} B); cand trace executes there; "
                f"orig gets the harness abstraction")
            return res
    # (c2): deciding cand load EA outside cand blob. The
    # trace recorded the writer's insn text + register
    # state; parse the common load forms to get the EA.
    import re as _re

    def load_ea_text(lw):
        if not lw:
            return None
        insn = lw["insn"]
        if not insn.startswith(("ldr", "ldrb", "ldrh",
                                "ldrsb", "ldrsh", "ldrd")):
            return None
        m = _re.search(r"\[(pc|sp|r\d+)(?:, ([^\]]+))?\]", insn)
        if not m:
            return None
        regs = {k: int(v, 16) for k, v in lw["regs"].items()}
        pc = int(lw["pc"], 16)
        base = (pc + 4) & ~3 if m.group(1) == "pc" \
            else regs.get(m.group(1))
        if base is None:
            return None
        ea = base
        if m.group(2):
            t = m.group(2).strip()
            if t.startswith("#"):
                ea += int(t[1:], 0)
            else:
                parts = [p.strip() for p in t.split(",")]
                v = regs.get(parts[0])
                if v is None:
                    return None
                if len(parts) > 1 and parts[1].startswith(
                        "lsl"):
                    v = (v << int(parts[1][3:].strip()
                                  .lstrip("#"), 0)) & 0xFFFFFFFF
                ea += v
        return ea & 0xFFFFFFFF

    if an["kind"] in ("exit-reg", "write"):
        lws = []
        if an["kind"] == "exit-reg":
            for rn, sides in an["sides"].items():
                lws.append(sides["cand"]["last_writer"])
        else:
            at = an["sides"]["cand"].get("at_step")
            if at:
                lws.append(at)
        for lw in lws:
            ea = load_ea_text(lw)
            if ea is not None and \
                    not (addr <= ea < addr + clen) and \
                    FLASH <= ea < FLASH + len(IMG):
                res["class"] = "(c2) table-not-materialised"
                res["evidence"] = (
                    f"cand deciding load {lw['insn']} at "
                    f"{lw['pc']} reads EA 0x{ea:08x}, outside "
                    f"cand blob ({clen} B) — original-image "
                    f"byte there is 0x{IMG[ea - FLASH]:02x}")
                return res
    return res


if __name__ == "__main__":
    summ = json.loads((CW / "he-traces.json").read_text())
    addrs = sys.argv[1:] or sorted(summ)
    for a in addrs:
        if a not in summ or "analysis" not in summ[a]:
            print(a, "not traced")
            continue
        r = classify(a)
        print(a, r["kind"], "->", r["class"],
              r["evidence"][:140])
