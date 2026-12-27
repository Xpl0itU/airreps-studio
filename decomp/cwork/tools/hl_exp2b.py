#!/usr/bin/env python3
"""Task HL experiment 2b -- linked original runs for the two
callee-coupled trio records (0x0824cec0, 0x0824f230).

The caller harvest (hl_exp2.py) reached no call site: the
callers are barely reachable under the chain's case models
(0x0824f324 covers 3/27 blocks; it is a TBB dispatcher).
For these two records the coupled slots are produced by
the target's own callees, so the deciding execution is
the target run with the REAL callee bytes linked in:
  * 0x0824cec0: callee 0x08252500 (12 B) writes the gated
    byte at [sp+0x16] and its sibling at [sp+0x17]; probe
    both bytes at the target's load (0x0824cee0). Plus a
    standalone sweep of the callee over arg1 values.
  * 0x0824f230: callee 0x08255704 (70 B) writes the three
    out words; probe them at 0x0824f252, then run the real
    veneer body 0x08221b84 standalone on the produced word
    that feeds the 0x81fdb00 call.
Ground-truth gate harness: Python captures evidence only;
verdicts come from the daemon evidenced runs (hl_exp2.py
evidence mode, sets read from hl-exp2-linked.json).
"""
import json
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
os.environ["AE2RUN_CHAIN"] = "0"
os.environ["AE2RUN_GROUND_TRUTH"] = "1"

import unicorn
from unicorn import UC_HOOK_CODE
from unicorn.arm_const import UC_ARM_REG_SP
import ft_formed as ft
import gi_formed

IMAGE = ft.IMAGE.read_bytes()
FLASH = ft.FLASH
real_run = ft.ae2._run_vma
state = {"probes": None, "seen": {}}


def _factory():
    real = unicorn.Uc

    def factory(*a, **kw):
        uc = real(*a, **kw)
        orig_add = uc.hook_add

        def hook_add(htype, cb, *ha, **hkw):
            if htype == UC_HOOK_CODE:
                def wrapped(u, address, size_, user, _cb=cb):
                    fn = (state["probes"] or {}).get(address)
                    if fn is not None:
                        fn(u)
                    return _cb(u, address, size_, user)
                return orig_add(htype, wrapped, *ha, **hkw)
            return orig_add(htype, cb, *ha, **hkw)
        uc.hook_add = hook_add
        return uc
    return factory


factory = _factory()
real_uc = unicorn.Uc


def run_linked(tgt, slice_hi, regs, image, pokes, probes):
    code = IMAGE[tgt - FLASH:slice_hi - FLASH]
    state["probes"] = probes
    state["seen"] = {}
    unicorn.Uc = factory
    try:
        r = real_run(code, tgt, list(regs), image, 1000,
                     pokes=pokes, cap=40000)
    finally:
        unicorn.Uc = real_uc
        state["probes"] = None
    return r


def base_env(tgt, size):
    structd = ft.derive(tgt, size, IMAGE)
    regs0 = gi_formed.base_regs(structd)
    image, pokes = ft.build_case(structd, "count2",
                                 ft.PROFILES[2][1], IMAGE)
    return regs0, image, pokes


out = {}

# ---- 0x0824cec0
regs0, image, pokes = base_env(0x0824cec0, 172)
seen = {}


def probe_cec0(u):
    sp = u.reg_read(UC_ARM_REG_SP)
    seen["byte_m12"] = u.mem_read(sp + 0x16, 1)[0]
    seen["byte_m11"] = u.mem_read(sp + 0x17, 1)[0]
    seen["arg1"] = regs0[1]


r = run_linked(0x0824cec0, 0x08252500 + 12, regs0, image,
               pokes, {0x0824cee0: probe_cec0})
out["cec0_linked"] = dict(
    entry=[f"{v:#x}" for v in regs0[:4]], err=str(r[1])[:80],
    exit_r0=(f"{r[0][0][0]:#x}" if r[0] else None),
    probe=seen)

# callee standalone sweep
code = IMAGE[0x08252500 - FLASH:0x08252500 - FLASH + 12]
sweep = []
for a1 in (0x30003C00, 0, 1, 0x12345678, 0xDEADBEEF, 0x303,
           0xFF000003):
    rr = real_run(code, 0x08252500,
                  [a1, 0x30004000, 0x30004004] + [0] * 10,
                  bytes(0x10000), 0, cap=1000)
    scr = rr[0][2]["scratch"] if rr[0] else b""
    sweep.append(dict(
        arg1=f"{a1:#x}", err=str(rr[1])[:40],
        byte_at_r1=scr[0x4000] if len(scr) > 0x4000 else None,
        byte_at_r2=scr[0x4004] if len(scr) > 0x4004 else None,
        expect_r1=a1 & 0xFF, expect_r2=(a1 >> 16) & 0xFF))
out["cec0_callee_sweep"] = sweep
print("cec0 linked probe:", seen, flush=True)

# ---- 0x0824f230
regs0, image, pokes = base_env(0x0824f230, 112)
seen2 = {}


def probe_entry(u):
    seen2["esp"] = u.reg_read(UC_ARM_REG_SP)


def probe_words(u):
    esp = seen2.get("esp")
    if esp is None:
        return
    seen2["w10"] = int.from_bytes(u.mem_read(esp - 0x20, 4),
                                  "little")
    seen2["w14"] = int.from_bytes(u.mem_read(esp - 0x1c, 4),
                                  "little")
    seen2["w18"] = int.from_bytes(u.mem_read(esp - 0x18, 4),
                                  "little")


r = run_linked(0x0824f230, 0x08255704 + 70, regs0, image,
               pokes, {0x0824f230: probe_entry,
                       0x0824f252: probe_words})
rec = dict(entry=[f"{v:#x}" for v in regs0[:4]],
           err=str(r[1])[:80],
           exit_r0=(f"{r[0][0][0]:#x}" if r[0] else None),
           w10=seen2.get("w10"), w14=seen2.get("w14"),
           w18=seen2.get("w18"))
if seen2.get("w18") is not None:
    ora = json.load(open("extent-oracle-gz.json"))["extents"]
    vspan = ora["0x08221b84"]["span"]
    vcode = IMAGE[0x08221b84 - FLASH:
                  0x08221b84 - FLASH + vspan]
    vr = real_run(vcode, 0x08221b84,
                  [seen2["w18"]] + [0] * 12,
                  bytes(0x10000), 0, cap=40000)
    rec["veneer_err"] = str(vr[1])[:80]
    rec["veneer_ret"] = (f"{vr[0][0][0]:#x}"
                         if vr[0] else None)
    # also probe the veneer's return range over a spread of
    # inputs: is 0x20 (the drawn model return) reachable?
    rets = {}
    for v in (0, 1, 2, 0x10, 0x20, 0x56, 0x100, 0x30000100,
              seen2["w18"]):
        vr2 = real_run(vcode, 0x08221b84, [v] + [0] * 12,
                       bytes(0x10000), 0, cap=40000)
        rets[f"{v:#x}"] = (f"{vr2[0][0][0]:#x}"
                           if vr2[0] else str(vr2[1])[:40])
    rec["veneer_ret_spread"] = rets
out["f230_linked"] = rec
print("f230 linked:", rec, flush=True)

with open("hl-exp2-linked.json", "w") as f:
    json.dump(out, f, indent=1, default=str)
print("wrote hl-exp2-linked.json")
