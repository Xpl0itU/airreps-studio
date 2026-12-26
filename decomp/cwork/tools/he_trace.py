#!/usr/bin/env python3
"""he_trace — Task HE: instruction-level first-divergence
traces for the undecidable divergence population (GX's 53
+ HB's 3 FAILs).

Self-declaring gate harness (AE2RUN_GROUND_TRUTH=1):
Python here captures traces only; it never adjudicates.

Method: spy on ae2_probe._run_vma while the record is
adjudicated in its origin configuration (GX: GU config;
HB: GU config + HA_EXT with the HB production table), so
the exact (code, kwargs) pair of the first failing case
is captured verbatim. Both sides are then re-run through
the REAL _run_vma with a TracedUc subclass patched into
the unicorn module: its hook_add wraps the chain's own
CODE hook to record the register file before every
in-span instruction, and a MEM_WRITE hook records the
write stream. Environment fidelity is therefore the
chain's own, by construction.

First observable divergence, localised from the traces:
- completion differs (one side faults / does not return);
- first memory write (outside the stack window, which is
  frame-local and never compared) whose (addr, size,
  value) differs, with the producing instruction on each
  side and a backward slice to the last writer of each
  register that instruction reads;
- identical write streams but differing exit registers:
  backward slice of each differing register on each side.

Usage: he_trace.py gx|hb 0xADDR [0xADDR ...]
Output: decomp/cwork/he-trace-<addr>.json per record;
summary in decomp/cwork/he-traces.json (checkpointed).
"""
import json
import os
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
os.environ["AE2RUN_CHAIN"] = "0"
os.environ["AE2RUN_GROUND_TRUTH"] = "1"

import ft_formed as ft  # noqa: E402
import gi_formed  # noqa: E402
import fw_readjudicate as fwr  # noqa: E402
import ae2_probe as ae2  # noqa: E402
import unicorn  # noqa: E402
from unicorn import Uc, UC_HOOK_CODE, UC_HOOK_MEM_WRITE  # noqa: E402
from unicorn.arm_const import (UC_ARM_REG_R0, UC_ARM_REG_R1,  # noqa: E402
                               UC_ARM_REG_R2, UC_ARM_REG_R3,
                               UC_ARM_REG_R4, UC_ARM_REG_R5,
                               UC_ARM_REG_R6, UC_ARM_REG_R7,
                               UC_ARM_REG_R8, UC_ARM_REG_R9,
                               UC_ARM_REG_R10, UC_ARM_REG_R11,
                               UC_ARM_REG_R12, UC_ARM_REG_SP,
                               UC_ARM_REG_LR, UC_ARM_REG_APSR)

ft.BUILD_EXTRA_FLAGS = [
    "-fno-isolate-erroneous-paths-dereference",
    "-fno-delete-null-pointer-checks"]
ft.PREFIX_MOD4_2 = True
ft.VMA_LINK = True
ft.FRAME_RELATIVIZE = True
ft.ENTRY_APSR = 0
ft.JOINT_STEERING = True
ft.JOINT_MAX_DEPTH = 12
ft.JOINT_BUDGET = 48
ft.GI_EXT = True
ft.M1 = False

MODE = sys.argv[1]
ADDRS = sys.argv[2:]

if MODE == "hb":
    import ha_produce  # noqa: E402
    ft.HA_EXT = True
    POP = {r["address"]: r for r in json.loads(
        (HERE.parent / "population-hb.json").read_text())["functions"]}
else:
    POP = {r["address"]: r for r in json.loads(
        (HERE.parent / "population-gx-formed.json")
        .read_text())["functions"]}

IMG = ft.IMAGE.read_bytes()

# ---------------- capture spies ----------------
VMA_CALLS = []
# ft_formed loads ae2_probe as its own module instance via
# _load(); patch THAT instance's _run_vma.
_real_run_vma = ft.ae2._run_vma


def vma_spy(code, addr, regs_in, scratch_in, case, **kw):
    VMA_CALLS.append({"code": code, "addr": addr,
                      "regs_in": regs_in, "scratch_in": scratch_in,
                      "case": case, "kw": kw})
    return _real_run_vma(code, addr, regs_in, scratch_in,
                         case, **kw)


ft.ae2._run_vma = vma_spy
ae2._run_vma = vma_spy

CAP = {}
_orig_run_case = ft.run_case


def spy(orig, cand, addr, regs, image, pokes, case, cap=40000,
        call_model=None, **kw):
    start = len(VMA_CALLS)
    st, det = _orig_run_case(orig, cand, addr, regs, image,
                             pokes, case, cap=cap,
                             call_model=call_model)
    if st in ("fail", "nonreturn") and "case" not in CAP:
        pair = {}
        for call in VMA_CALLS[start:]:
            if call["code"] == orig:
                pair["orig"] = call
            elif call["code"] == cand:
                pair["cand"] = call
        if "orig" in pair and "cand" in pair:
            CAP.update(pair=pair, detail=det, status=st,
                       case=case)
    return st, det


ft.run_case = spy
gi_formed.run_case = spy

# ---------------- traced re-run ----------------
REG_IDS = [UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2,
           UC_ARM_REG_R3, UC_ARM_REG_R4, UC_ARM_REG_R5,
           UC_ARM_REG_R6, UC_ARM_REG_R7, UC_ARM_REG_R8,
           UC_ARM_REG_R9, UC_ARM_REG_R10, UC_ARM_REG_R11,
           UC_ARM_REG_R12, UC_ARM_REG_SP, UC_ARM_REG_LR]
REGNAMES = ["r0", "r1", "r2", "r3", "r4", "r5", "r6", "r7",
            "r8", "r9", "r10", "r11", "r12", "sp", "lr"]
TRACE = {"on": False, "lo": 0, "hi": 0, "steps": [],
         "writes": []}


def _whoook(uc, access, address, size_, value, _):
    TRACE["writes"].append([len(TRACE["steps"]) - 1, address,
                             size_, value])


_RealUc = unicorn.Uc


def TracedUc(*a, **kw):
    """Factory wrapper (unicorn.Uc is itself a factory for
    arch classes; subclassing breaks it). Patches the
    instance's hook_add/emu_start instead."""
    uc = _RealUc(*a, **kw)
    orig_hook_add = uc.hook_add

    def hook_add(htype, cb, *ha, **hkw):
        if htype == UC_HOOK_CODE and TRACE["on"]:
            def wrapped(u, address, size_, user, _cb=cb):
                if TRACE["lo"] <= address < TRACE["hi"]:
                    TRACE["steps"].append(
                        [address] +
                        [u.reg_read(r) for r in REG_IDS] +
                        [u.reg_read(UC_ARM_REG_APSR)])
                return _cb(u, address, size_, user)
            return orig_hook_add(htype, wrapped, *ha, **hkw)
        return orig_hook_add(htype, cb, *ha, **hkw)

    uc.hook_add = hook_add
    orig_emu_start = uc.emu_start

    def emu_start(*ea, **ekw):
        if TRACE["on"]:
            orig_hook_add(UC_HOOK_MEM_WRITE, _whoook)
        return orig_emu_start(*ea, **ekw)

    uc.emu_start = emu_start
    return uc


def run_traced(call):
    TRACE["on"] = True
    TRACE["lo"] = call["addr"]
    TRACE["hi"] = call["addr"] + len(call["code"])
    TRACE["steps"] = []
    TRACE["writes"] = []
    unicorn.Uc = TracedUc
    try:
        snap, err, _fault = _real_run_vma(
            call["code"], call["addr"], call["regs_in"],
            call["scratch_in"], call["case"], **call["kw"])
    finally:
        unicorn.Uc = _RealUc
        TRACE["on"] = False
    if snap is None:
        status = err or "error"
        exit_regs = None
        exit_sp = None
    else:
        status = "returned"
        exit_regs = list(snap[0])
        exit_sp = snap[1]
    return {"status": status, "exit_regs": exit_regs,
            "exit_sp": exit_sp, "steps": TRACE["steps"],
            "writes": TRACE["writes"],
            "mem": snap[2] if snap else None}


# ---------------- analysis ----------------
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB  # noqa: E402

_md = Cs(CS_ARCH_ARM, CS_MODE_THUMB)
_md.detail = True


def disasm(code, pc, base):
    off = pc - base
    if off < 0 or off >= len(code):
        return f"<outside code at 0x{pc:08x}>"
    for ins in _md.disasm(code[off:off + 4], pc):
        return f"{ins.mnemonic} {ins.op_str}"
    return f"<undecodable at 0x{pc:08x}>"


def last_writer(steps, regidx, upto):
    n = len(steps)
    end = n - 1 if upto == -1 else upto
    for i in range(min(end, n - 2), -1, -1):
        if steps[i + 1][1 + regidx] != steps[i][1 + regidx]:
            return i
    return None


def step_info(steps, code, base, i):
    if i is None or i < 0 or i >= len(steps):
        return None
    pc = steps[i][0]
    return {"step": i, "pc": f"0x{pc:08x}",
            "insn": disasm(code, pc, base),
            "regs": {REGNAMES[j]: f"0x{steps[i][1 + j]:08x}"
                     for j in range(15)},
            "apsr": f"0x{steps[i][16]:08x}"}


def slice_for(steps, code, base, at_step):
    """Backward slice: for each register the instruction
    at at_step reads, its last writer before at_step."""
    info = step_info(steps, code, base, at_step)
    if not info:
        return {}
    pc = int(info["pc"], 16)
    sl = {}
    for ins in _md.disasm(code[pc - base:pc - base + 4], pc):
        for opn in ins.operands:
            if opn.type == 1:
                rn = ins.reg_name(opn.reg)
                if rn in REGNAMES:
                    wi = last_writer(steps, REGNAMES.index(rn),
                                     at_step - 1)
                    sl[rn] = step_info(steps, code, base, wi)
    return sl


def analyse(addr, o, c, ocode, ccode):
    out = {"orig_status": o["status"], "cand_status": c["status"],
           "orig_steps": len(o["steps"]),
           "cand_steps": len(c["steps"])}
    if o["status"] != c["status"] or \
            (o["exit_regs"] is None) != (c["exit_regs"] is None):
        out["kind"] = "completion"
        side = c if c["status"] != "returned" else o
        scode = ccode if side is c else ocode
        out["failing_side"] = "cand" if side is c else "orig"
        out["failing_tail"] = [
            step_info(side["steps"], scode, addr, i)
            for i in range(max(0, len(side["steps"]) - 12),
                           len(side["steps"]))]
        out["first_divergence"] = (
            f"completion differs: orig {o['status']}, "
            f"cand {c['status']}")
        return out
    ow = [w for w in o["writes"]
          if not (ae2.VMA_STACK <= w[1] < ae2.VMA_STACK + 0x10000)]
    cw = [w for w in c["writes"]
          if not (ae2.VMA_STACK <= w[1] < ae2.VMA_STACK + 0x10000)]
    div = None
    for i in range(min(len(ow), len(cw))):
        if ow[i][1:] != cw[i][1:]:
            div = i
            break
    if div is None and len(ow) != len(cw):
        div = min(len(ow), len(cw))
    if div is not None:
        out["kind"] = "write"
        out["write_index"] = div
        res = {}
        for name, s, code, ws in (("orig", o, ocode, ow),
                                  ("cand", c, ccode, cw)):
            if div < len(ws):
                si, wa, wsz, wv = ws[div]
                res[name] = {
                    "write": [f"0x{wa:08x}", wsz, f"0x{wv:08x}"],
                    "at_step": step_info(s["steps"], code, addr,
                                         si),
                    "slice": slice_for(s["steps"], code, addr,
                                       si)}
            else:
                res[name] = {"write": None,
                             "note": "stream ended"}
        out["sides"] = res
        return out
    # Write streams identical: compare the chain's own
    # observable set (CMP_REGS = r0 + r4..r11, sp, and the
    # non-stack memory windows).
    diff = [j for j in [0] + list(range(4, 12))
            if o["exit_regs"][j] != c["exit_regs"][j]]
    if not diff and o["mem"] and c["mem"]:
        om = {k: v for k, v in o["mem"].items() if k != "stack"}
        cm = {k: v for k, v in c["mem"].items() if k != "stack"}
        dw = []
        for k in sorted(set(om) | set(cm)):
            if om.get(k) != cm.get(k):
                ob, cb = om.get(k, b""), cm.get(k, b"")
                offs = [i for i in range(min(len(ob), len(cb)))
                        if ob[i] != cb[i]][:8]
                dw.append({"window": k, "first_diff_offsets": offs})
        if dw or o["exit_sp"] != c["exit_sp"]:
            out["kind"] = "mem-only"
            out["diff_windows"] = dw
            out["sp_equal"] = o["exit_sp"] == c["exit_sp"]
            return out
    out["kind"] = "exit-reg"
    out["diff_regs"] = [REGNAMES[j] for j in diff]
    out["sp_equal"] = o["exit_sp"] == c["exit_sp"]
    res = {}
    for j in diff:
        rn = REGNAMES[j]
        e = {}
        for name, s, code in (("orig", o, ocode),
                              ("cand", c, ccode)):
            wi = last_writer(s["steps"], j, -1)
            e[name] = {"exit": f"0x{s['exit_regs'][j]:08x}",
                       "last_writer": step_info(s["steps"],
                                                code, addr, wi)}
        res[rn] = e
    out["sides"] = res
    return out


SUMMARY = HERE.parent / "he-traces.json"
done = {}
if SUMMARY.exists():
    done = json.loads(SUMMARY.read_text())

for ADDR_S in ADDRS:
    addr = int(ADDR_S, 16)
    key = f"0x{addr:08x}"
    if key in done and "analysis" in done[key]:
        print(f"{key}: already traced, skip", flush=True)
        continue
    CAP.clear()
    rec = POP[key]
    if MODE == "hb":
        size = rec["size"]
        sc = rec["prior"].get("size_correction")
        if sc:
            size = sc.get("adjudicated_span") or size
        table, _paths, _ex = ha_produce.analyse(addr, size, IMG)
        ft.HA_ENTRY = table
    res = gi_formed.adjudicate_sized(key, rec["prior"], IMG,
                                     fwr.MD, rec["size"])
    entry = {"address": key, "mode": MODE,
             "adjudication": res["fail_detail"],
             "comparable": res["comparable"]}
    if "pair" not in CAP:
        entry["trace_error"] = "no failing case captured"
        done[key] = entry
        SUMMARY.write_text(json.dumps(done, indent=1))
        print(f"{key}: NO CAPTURE ({res['fail_detail']})",
              flush=True)
        continue
    o = run_traced(CAP["pair"]["orig"])
    c = run_traced(CAP["pair"]["cand"])
    an = analyse(addr, o, c, CAP["pair"]["orig"]["code"],
                 CAP["pair"]["cand"]["code"])
    entry["case"] = CAP["case"]
    entry["capture_detail"] = CAP["detail"]
    entry["orig_len"] = len(CAP["pair"]["orig"]["code"])
    entry["cand_len"] = len(CAP["pair"]["cand"]["code"])
    entry["analysis"] = an
    full = dict(entry)
    full["orig_steps_full"] = o["steps"]
    full["cand_steps_full"] = c["steps"]
    full["orig_writes"] = o["writes"]
    full["cand_writes"] = c["writes"]
    (HERE.parent / f"he-trace-{key}.json").write_text(
        json.dumps(full))
    done[key] = entry
    SUMMARY.write_text(json.dumps(done, indent=1))
    print(f"{key}: kind={an['kind']} "
          f"o={an['orig_status']} c={an['cand_status']} "
          f"osteps={an['orig_steps']} csteps={an['cand_steps']}",
          flush=True)
print("he_trace done", flush=True)
