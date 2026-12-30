#!/usr/bin/env python3
"""nx_handover_seq — Task NX-M1 Leg 2: joint stateful
sequence differential for the handover cluster's three
landed Rust keeps (Task NE-T3):

  0x082954dc aws_mce_partner_state_update
  0x08295d64 aws_mce_partner_state_query
  0x0827cbd8 bt_l2cap_rho_update_context_internal

Pattern: NR's scenario driver (branch origin/nr-fix,
decomp/cwork/nr/nr_scenario_diff.py) — ft_formed.run_case
(the ae2run daemon pair job) over directed state at the
records' real addresses. Extension over NR: steps are
chained into sequences. After every step the daemon
adjudicates C-twin vs Rust-port over (returns + shared
globals + written memory); the post-step global state is
then harvested from the chain's Python ground-truth engine
(ae2_probe._run_vma, the engine the daemon is parity-proven
against — used here ONLY to carry state forward, never to
adjudicate) on the C-twin side and re-poked into the next
step, identically for both sides. The Rust side's Python
post-state is cross-checked against the C side's every step
as a secondary signal.

The records under test are the STOCK-FAITHFUL ports on
main (src/rust/*__082954dc.rs etc. and their C twins in
src/app/), NOT the nr-fix units — NR's fix is not in these
sources.

Env: AE2RUN_BIN pinned to the NX x86-64-v2 daemon,
AE2RUN_HOST_OFF=1 (NR's pattern). Run with the decomp-tools
venv python.
"""
import json
import random
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent.parent
sys.path.insert(0, str(DECOMP / "cwork" / "tools"))
sys.path.insert(0, str(DECOMP / "tools"))
sys.path.insert(0, str(DECOMP / "tools" / "fw-opt"))
sys.path.insert(0, str(DECOMP / "tools" / "gl"))

import cprobe  # noqa: E402
import ft_formed as ft  # noqa: E402
import fn_diff_test as fdt  # noqa: E402  (applies the
# tester's build configuration to ft on import)
import fw_opt_driver_rs as rsdrv  # noqa: E402

CTX = 0x142318B0
AWS = 0x1424193C
SCRATCH = ft.SCRATCH
PEERBUF = SCRATCH + 0x2000
ALTBUF = SCRATCH + 0x3000
EMPTY_IMG = bytes(0x10000)
CASE_BASE = 810000

UNITS = {
    0x082954DC: {
        "size": 66,
        "c": "src/app/0829/aws_mce_partner_state_update__082954dc.c",
        "rs": "src/rust/aws_mce_partner_state_update__082954dc.rs",
        "sym": "aws_mce_partner_state_update__082954dc",
    },
    0x08295D64: {
        "size": 124,
        "c": "src/app/0829/aws_mce_partner_state_query__08295d64.c",
        "rs": "src/rust/aws_mce_partner_state_query__08295d64.rs",
        "sym": "aws_mce_partner_state_query__08295d64",
    },
    0x0827CBD8: {
        "size": 72,
        "c": "src/app/0827/bt_l2cap_rho_update_context_internal__0827cbd8.c",
        "rs": "src/rust/bt_l2cap_rho_update_context_internal__0827cbd8.rs",
        "sym": "bt_l2cap_rho_update_context_internal__0827cbd8",
    },
}

LOOKUP_UPDATE = 0x082950F2
LOOKUP_QUERY = 0x08282898
SCAN = 0x082966B8
COPY_THUNK = 0x08283798

LINK_CODES = [0x00, 0x10, 0x20, 0x30, 0x34, 0x38, 0x40, 0xFF]
SCAN_RESULTS = [0, 0x03FFFFF9, 0x03FFFFF1, 0x1234, 1]


def compile_c(rel, addr, size, tag):
    cfg = dict(cprobe.COMPILERS["gcc13"])
    cfg["extra"] = list(cfg.get("extra", [])) + \
        ["-include", str(DECOMP / "cwork" / "tools" /
                         "ghidra_types.h")] + \
        list(ft.BUILD_EXTRA_FLAGS)
    src_text = (DECOMP / rel).read_text()
    sym = fdt.derive_symbol(src_text, addr, fdt.registry())
    return ft.compile_candidate(cfg, DECOMP / rel, "-Os",
                                sym, addr, size, tag)


def compile_rs(rel, addr, size, tag, sym):
    cfg = dict(cprobe.COMPILERS["gcc13"])
    rsdrv.RS_ENTRY_SYMBOL = sym
    return rsdrv.rs_compile_candidate(
        cfg, DECOMP / rel, "-Os", sym, addr, size, tag)


class Unit:
    def __init__(self, addr, u):
        self.addr = addr
        self.size = u["size"]
        self.c_blob = compile_c(u["c"], addr, u["size"],
                                f"nxm1_c_{addr:08x}")
        self.rs_blob = compile_rs(u["rs"], addr, u["size"],
                                  f"nxm1_r_{addr:08x}", u["sym"])
        img = ft.IMAGE.read_bytes()
        struct = ft.derive(addr, u["size"], img)
        self.base_regs = ft.base_regs(struct)
        self.callees = ft._callees_for(self.c_blob, addr)

    def regs(self, r0, r1, r2, r3):
        regs = list(self.base_regs)
        regs[0], regs[1], regs[2], regs[3] = r0, r1, r2, r3
        return regs


def tracked_from(mem):
    """Extract the tracked regions from a _run_vma snapshot."""
    win = mem["win_14000000"]
    base = 0x14000000
    aws = win[AWS - base: AWS - base + 0x40]
    ctx = win[CTX - base: CTX - base + 0x100]
    scr = mem["scratch"]
    peer = scr[PEERBUF - SCRATCH: PEERBUF - SCRATCH + 0x100]
    alt = scr[ALTBUF - SCRATCH: ALTBUF - SCRATCH + 0x100]
    return {AWS: bytes(aws), CTX: bytes(ctx),
            PEERBUF: bytes(peer), ALTBUF: bytes(alt)}


def py_run(unit, blob, regs, pokes, cm, case_id, sp_shift=0):
    """Ground-truth engine run for state harvesting only."""
    res, err, _fault = ft.ae2._run_vma(
        blob, unit.addr, regs, EMPTY_IMG, case_id,
        pokes=pokes, call_model=cm, callees=unit.callees,
        entry_apsr=ft.ENTRY_APSR, sp_shift=sp_shift)
    return res, err


# --- step generation -------------------------------------------
def gen_step(rng, copy_model):
    unit_addr = rng.choices(list(UNITS), weights=[3, 4, 2])[0]
    step = {"unit": unit_addr, "env": {}}
    # environment actions between cluster calls (the rest of
    # the firmware): link byte, latch, mirror, ctx fields.
    if rng.random() < 0.35:
        step["env"]["link"] = rng.choice(LINK_CODES)
    if rng.random() < 0.25:
        step["env"]["latch"] = rng.choice([0, 1])
    if rng.random() < 0.25:
        step["env"]["mirror"] = rng.randbytes(6).hex()
    if rng.random() < 0.3:
        step["env"]["ctx6"] = rng.choice([0x00, 0x20, 0x40, 0x60])
    if rng.random() < 0.3:
        step["env"]["ctx7"] = rng.choice([0, 1])
    if rng.random() < 0.3:
        step["env"]["ctx8"] = rng.choice([0, 0x1000, PEERBUF, CTX + 0x40])
    if rng.random() < 0.3:
        step["env"]["ctx4"] = rng.choice([0, PEERBUF, ALTBUF, CTX + 0x40])
    if rng.random() < 0.2:
        step["env"]["ctx14"] = rng.choice([0x60, 0x00, 0xFF])
    step["peer"] = rng.randbytes(16).hex()
    if unit_addr == 0x082954DC:
        step["args"] = [rng.choice(LINK_CODES), 0, 0, 0]
        step["cm"] = {LOOKUP_UPDATE: [rng.choice([0, 1, 2])]}
    elif unit_addr == 0x08295D64:
        step["args"] = [CTX, PEERBUF, rng.choice([0, 1]),
                        rng.choice([0, 0x1000])]
        cm = {LOOKUP_QUERY: [rng.choice([0, 1])],
              SCAN: [rng.choice(SCAN_RESULTS)]}
        if copy_model:
            peer6 = bytes.fromhex(step["peer"])[:6]
            cm[COPY_THUNK] = [{"ret": 0, "abs_writes":
                               [[AWS + 0xA, peer6]]}]
        step["cm"] = cm
    else:
        step["args"] = [rng.choice([0x40, 0x20, 0x00, 0x34, 0xFF]),
                        rng.choice([CTX, 0, ALTBUF]),
                        rng.choice([0, 1]), rng.choice([0, 0x78])]
        step["cm"] = {}
    # call_model keys must be ints for the Python engine and
    # are passed through run_case the same way (NR's shape).
    step["cm"] = {int(k): v for k, v in step["cm"].items()}
    return step


def apply_env(state, env):
    aws = bytearray(state[AWS])
    ctx = bytearray(state[CTX])
    if "link" in env:
        aws[8] = env["link"]
    if "latch" in env:
        aws[9] = env["latch"]
    if "mirror" in env:
        aws[0xA:0x10] = bytes.fromhex(env["mirror"])
    if "ctx6" in env:
        ctx[6] = env["ctx6"]
    if "ctx7" in env:
        ctx[7] = env["ctx7"]
    if "ctx8" in env:
        ctx[8:12] = env["ctx8"].to_bytes(4, "little")
    if "ctx4" in env:
        ctx[4:8] = env["ctx4"].to_bytes(4, "little")
    if "ctx14" in env:
        ctx[0x14] = env["ctx14"]
    state[AWS] = bytes(aws)
    state[CTX] = bytes(ctx)


def run_scenario(units, steps, case_id, seed_state):
    """-> dict with steps_executed, divergence info or None,
    noncomparable info, python cross-check mismatches."""
    state = dict(seed_state)
    executed = 0
    py_mismatch = []
    for i, step in enumerate(steps):
        unit = units[step["unit"]]
        apply_env(state, step["env"])
        state[PEERBUF] = bytes.fromhex(step["peer"]) + \
            state[PEERBUF][16:]
        pokes = dict(state)
        regs = unit.regs(*step["args"])
        cm = step["cm"] or None
        try:
            status, detail = ft.run_case(
                unit.c_blob, unit.rs_blob, unit.addr, regs,
                EMPTY_IMG, pokes, case_id, call_model=cm)
        except Exception as e:
            return {"steps_executed": executed,
                    "divergence": {"step": i, "step_spec": step,
                                   "kind": "run_case exception",
                                   "detail": f"{type(e).__name__}: {e}"[:300]},
                    "py_mismatch": py_mismatch}
        executed += 1
        if status == "fail":
            return {"steps_executed": executed,
                    "divergence": {"step": i, "step_spec": step,
                                   "kind": "daemon fail",
                                   "detail": detail},
                    "py_mismatch": py_mismatch}
        if status != "pass":
            return {"steps_executed": executed,
                    "noncomparable": {"step": i, "status": status,
                                      "detail": detail,
                                      "step_spec": step},
                    "py_mismatch": py_mismatch}
        # harvest post-state (C side) + cross-check (RS side)
        res_c, err_c = py_run(unit, unit.c_blob, regs, pokes,
                              cm, case_id)
        if res_c is None:
            return {"steps_executed": executed,
                    "noncomparable": {"step": i,
                                      "status": "py-harvest",
                                      "detail": err_c,
                                      "step_spec": step},
                    "py_mismatch": py_mismatch}
        shift = ft._cand_sp_shift(unit.addr, pokes)
        res_r, err_r = py_run(unit, unit.rs_blob, regs, pokes,
                              cm, case_id, sp_shift=shift)
        if res_r is None:
            py_mismatch.append({"step": i, "detail":
                                f"rs py run failed: {err_r}"})
        else:
            tc, tr = tracked_from(res_c[2]), tracked_from(res_r[2])
            if tc != tr or res_c[0][0] != res_r[0][0]:
                py_mismatch.append(
                    {"step": i,
                     "detail": "python post-state differs "
                               "(daemon said pass)"})
        state = tracked_from(res_c[2])
    return {"steps_executed": executed, "divergence": None,
            "py_mismatch": py_mismatch}


def minimize_scenario(units, steps, case_id, seed_state,
                      budget_s=900):
    """Greedy chunk-then-single removal; a candidate step
    list still diverges iff its run reports a daemon fail
    at any step."""
    t0 = time.time()
    seq = list(steps)

    def diverges(s):
        r = run_scenario(units, s, case_id, seed_state)
        return r.get("divergence") is not None, r

    ok, _ = diverges(seq)
    if not ok:
        return seq, "prefix did not reproduce"
    chunk = max(1, len(seq) // 2)
    while chunk >= 1 and time.time() - t0 < budget_s:
        i = 0
        while i + chunk < len(seq) and time.time() - t0 < budget_s:
            cand = seq[:i] + seq[i + chunk:]
            ok, _ = diverges(cand)
            if ok:
                seq = cand
            else:
                i += chunk
        chunk //= 2
    changed = True
    while changed and time.time() - t0 < budget_s:
        changed = False
        for i in range(len(seq) - 1):
            cand = seq[:i] + seq[i + 1:]
            ok, _ = diverges(cand)
            if ok:
                seq = cand
                changed = True
                break
    _, r = diverges(seq)
    return seq, r.get("divergence")


def seed_state(rng, case_id):
    """Initial tracked state: the engine's own seeded fill
    for the case (so un-poked bytes match what the daemon
    seeds), with the AWS/CTX regions then overridden by the
    scenario's chosen starting combination."""
    win = ft.ae2._seeded_window(0x14000000, 0x400000, case_id)
    aws = bytearray(win[AWS - 0x14000000: AWS - 0x14000000 + 0x40])
    ctx = bytearray(win[CTX - 0x14000000: CTX - 0x14000000 + 0x100])
    aws[8] = rng.choice(LINK_CODES)
    aws[9] = rng.choice([0, 1])
    aws[0xA:0x10] = rng.randbytes(6)
    ctx[6] = rng.choice([0x00, 0x20, 0x40])
    ctx[7] = rng.choice([0, 1])
    ctx[8:12] = rng.choice([0, 0x1000, PEERBUF]).to_bytes(4, "little")
    ctx[4:8] = rng.choice([0, PEERBUF, ALTBUF]).to_bytes(4, "little")
    ctx[0x14] = rng.choice([0x60, 0x00])
    return {AWS: bytes(aws), CTX: bytes(ctx),
            PEERBUF: bytes(0x100), ALTBUF: bytes(0x100)}


def main():
    seed = int(sys.argv[1]) if len(sys.argv) > 1 else 20261230
    n_scen = int(sys.argv[2]) if len(sys.argv) > 2 else 24
    n_steps = int(sys.argv[3]) if len(sys.argv) > 3 else 100
    units = {a: Unit(a, u) for a, u in UNITS.items()}
    print("compiled C + Rust blobs for", 
          ", ".join(f"0x{a:08x}" for a in units), flush=True)
    rng = random.Random(seed)
    findings = []
    rows = []
    total = 0
    t0 = time.time()
    for s in range(n_scen):
        case_id = CASE_BASE + s * 7
        copy_model = (s % 2 == 0)
        steps = [gen_step(rng, copy_model) for _ in range(n_steps)]
        st0 = seed_state(rng, case_id)
        r = run_scenario(units, steps, case_id, st0)
        total += r["steps_executed"]
        row = {"scenario": s, "case_id": case_id,
               "copy_model": copy_model,
               "steps_executed": r["steps_executed"],
               "divergence": r.get("divergence"),
               "noncomparable": r.get("noncomparable"),
               "py_mismatch": r["py_mismatch"]}
        if r.get("divergence"):
            div = r["divergence"]
            prefix = steps[:div["step"] + 1]
            mini, mdet = minimize_scenario(units, prefix,
                                           case_id, st0)
            row["minimized_len"] = len(mini)
            findings.append({
                "scenario": s, "model": "865",
                "minimized_sequence": mini,
                "minimized_detail": mdet,
                "original_detail": div})
            print(f"scenario {s}: DIVERGENCE at step "
                  f"{div['step']}: {div['detail']}; "
                  f"minimized to {len(mini)}", flush=True)
        elif r.get("noncomparable"):
            print(f"scenario {s}: stopped at step "
                  f"{r['noncomparable']['step']} "
                  f"({r['noncomparable']['status']}: "
                  f"{r['noncomparable']['detail']})", flush=True)
        else:
            print(f"scenario {s}: {r['steps_executed']} steps "
                  f"identical, py mismatches "
                  f"{len(r['py_mismatch'])}", flush=True)
        rows.append(row)
    out = {"seed": seed, "total_steps_executed": total,
           "scenarios": rows, "findings": findings,
           "wall_s": round(time.time() - t0, 1)}
    (HERE / "leg2-handover.json").write_text(json.dumps(out, indent=1))
    print(f"leg2: {total} steps, {len(findings)} findings, "
          f"{out['wall_s']}s")
    return 1 if findings else 0


if __name__ == "__main__":
    sys.exit(main())
