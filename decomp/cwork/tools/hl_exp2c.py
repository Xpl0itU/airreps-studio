#!/usr/bin/env python3
"""Task HL experiment 2c -- linked original runs in the
FAILING joint cases' own environments (ground-truth gate
harness; evidence capture only).

For 0x0824cec0 and 0x0824f230: capture the failing joint
case (regs, image, pokes, case index) from a Python-mode
adjudication, then re-run the ORIGINAL with its real
callee bytes linked (0x08252500 resp. 0x08255704, plus
the 0x81fdb00 veneer body 0x08221b84 via the lo floor),
probing the coupled slot values at the target's compares.
Output: hl-exp2-linked.json (sets for the daemon
evidenced runs in hl_exp2.py evidence mode).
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
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_SP
import ft_formed as ft
import gi_formed
import ha_produce
import fw_readjudicate as fwr

IMAGE = ft.IMAGE.read_bytes()
FLASH = ft.FLASH
real_run = ft.ae2._run_vma

FAILING = {
    0x0824cec0: {("S", -18, 1): 0x3},
    0x0824f230: {("S", -32, 4): 0x1, ("S", -28, 4): 0x56,
                 ("r", 0x81FDB00): 0x20},
}
pops = json.load(open("population-hb.json"))["functions"]
hb = {int(r["address"], 16): r for r in pops}

state = {"probes": None}
real_uc = unicorn.Uc


def factory(*a, **kw):
    uc = real_uc(*a, **kw)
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


def capture_failing(tgt):
    """Construct the failing joint case directly via
    _joint_case (the Python reference adjudication of
    0x0824cec0 diverges from the daemon -- non-completion
    -- so the case is built, not captured; construction is
    the same code path the adjudication uses)."""
    rec = hb[tgt]
    size = rec["size"]
    table, _p, _e = ha_produce.analyse(tgt, size, IMAGE)
    ft.HA_EXT = True
    ft.HA_ENTRY = table
    try:
        structd = ft.derive(tgt, size, IMAGE)
        regs0 = gi_formed.base_regs(structd)
        r = gi_formed._joint_case(structd, FAILING[tgt],
                                  regs0, IMAGE, gi=True)
    finally:
        ft.HA_EXT = False
        ft.HA_ENTRY = {}
    if r[0] is None:
        return {"fail_detail": "joint case refused"}, None
    env = (list(r[0]), r[1], dict(r[2]), r[3], 20000)
    return {"fail_detail": "constructed"}, env


def linked(tgt, slice_hi, env, probes, lo=None):
    regs, image, pokes, _cm, idx = env
    code = IMAGE[tgt - FLASH:slice_hi - FLASH]
    state["probes"] = probes
    unicorn.Uc = factory
    try:
        r = real_run(code, tgt, list(regs), image,
                     idx if idx is not None else 20000,
                     pokes=pokes, cap=40000, lo=lo)
    finally:
        unicorn.Uc = real_uc
        state["probes"] = None
    return r


out = {}

# ---- 0x0824cec0
res, env = capture_failing(0x0824cec0)
seen = {}


def p_cec0(u):
    sp = u.reg_read(UC_ARM_REG_SP)
    seen["byte_m12"] = u.mem_read(sp + 0x16, 1)[0]
    seen["byte_m11"] = u.mem_read(sp + 0x17, 1)[0]


r = linked(0x0824cec0, 0x08252500 + 12, env,
           {0x0824cee0: p_cec0})
out["cec0"] = dict(capture_fail=res["fail_detail"],
                   env_regs=[f"{v:#x}" for v in env[0][:4]],
                   linked_err=str(r[1])[:60],
                   linked_exit_r0=(f"{r[0][0][0]:#x}"
                                   if r[0] else None),
                   probe=seen)
print("cec0:", out["cec0"], flush=True)

# ---- 0x0824f230
res, env = capture_failing(0x0824f230)
seen2 = {}


def p_entry(u):
    seen2["esp"] = u.reg_read(UC_ARM_REG_SP)


def p_words(u):
    esp = seen2.get("esp")
    if esp is None:
        return
    seen2["w10"] = int.from_bytes(u.mem_read(esp - 0x20, 4),
                                  "little")
    seen2["w14"] = int.from_bytes(u.mem_read(esp - 0x1c, 4),
                                  "little")
    seen2["w18"] = int.from_bytes(u.mem_read(esp - 0x18, 4),
                                  "little")


def p_ret(u):
    seen2["veneer_ret"] = u.reg_read(UC_ARM_REG_R0)


r = linked(0x0824f230, 0x08255704 + 70, env,
           {0x0824f230: p_entry, 0x0824f24c: p_words,
            0x0824f260: p_ret},
           lo=0x08221B84)
out["f230"] = dict(capture_fail=res["fail_detail"],
                   env_regs=[f"{v:#x}" for v in env[0][:4]],
                   linked_err=str(r[1])[:60],
                   linked_exit_r0=(f"{r[0][0][0]:#x}"
                                   if r[0] else None),
                   probe={k: v for k, v in seen2.items()
                          if k != "esp"})
print("f230:", out["f230"], flush=True)

with open("hl-exp2-linked.json", "w") as f:
    json.dump(out, f, indent=1, default=str)
print("wrote hl-exp2-linked.json")
