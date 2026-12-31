#!/usr/bin/env python3
"""nr_scenario_diff — Task NR scenario differential for the
role-adoption fix (INVESTIGATION-T1 §10).

fn_diff_test.py proper returns UNTESTABLE for both records
(no Rust port exists for either), and its auto-derived
corpora have no axis for absolute-address global state —
the scenario that defines this fix (the AWS link byte at
0x14241944, the RHOS ctx object at 0x142318B0) is presented
by neither the formed corpus nor the boundary derivation.
This driver therefore runs the tester's own execution
engine (ft_formed.run_case, the ae2run daemon pair job,
the same compare semantics) over a directed scenario
corpus that pokes exactly that state at its real
addresses and steers the two callee returns the scenario
turns on (the mirror-byte getter 0x081FDB00 and the
payload lookup 0x08295E70) via run_case's call_model.

Per case, two pair runs under the SAME case id (the
daemon seeds its fills from the case id):
  control: stock bytes vs the stock-faithful C source
           (git HEAD, in cwork/nr/faithful_*.c) — must
           PASS on every comparable case;
  test:    stock bytes vs the fixed C source — must PASS
           outside the partner-absent finalisation class
           and FAIL inside it.
A case is in the divergent class iff the unit reaches its
finalising block with adopted byte == 0x40 while the AWS
link byte != 0x40 (refresh: ctx+7 == 0, ctx+8 != 0,
payload ptr != 0; handler id-9: arg1 == 0, payload
ptr != 0).

Run with the decomp-tools venv python; AE2RUN_BIN pinned
to the in-worktree v2 daemon build, AE2RUN_HOST_OFF=1.
"""
import itertools
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parents[2]
sys.path.insert(0, str(DECOMP / "cwork" / "tools"))
sys.path.insert(0, str(DECOMP / "tools"))

import cprobe  # noqa: E402
import ft_formed as ft  # noqa: E402
import fn_diff_test as fdt  # noqa: E402  (applies the
# tester's build configuration to ft on import)

CTX = 0x142318B0
AWS = 0x1424193C
GETTER = 0x081FDB00
PAYLOAD = 0x08295E70
BUF_FETCH = 0x081FA204
PTR = 0x14236A00
BUF = 0x14236B00
EMPTY_IMG = bytes(0x10000)
CASE0 = 700000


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


def ctx_pokes(role_pre, ctx7, ctx8, link, budget=0):
    img = bytearray(0x100)
    img[6] = role_pre
    img[7] = ctx7
    img[8:12] = ctx8.to_bytes(4, "little")
    img[0x2C:0x30] = budget.to_bytes(4, "little")
    aws = bytearray(16)
    aws[8] = link
    return {CTX: bytes(img), AWS: bytes(aws)}


def run_pair(orig, cand, addr, regs, pokes, cm, cid):
    try:
        return ft.run_case(orig, cand, addr, regs, EMPTY_IMG,
                           pokes, cid, call_model=cm)
    except Exception as e:
        return ("error", f"{type(e).__name__}: {e}"[:200])


def refresh_cases(base_regs):
    links = [0x00, 0x10, 0x30, 0x34, 0x38, 0x40]
    for adopted, link, ctx7, ctx8, ptr in itertools.product(
            [0x00, 0x20, 0x34, 0x40], links, [0, 1],
            [0, 0x1000], [0, PTR]):
        pokes = ctx_pokes(0x20, ctx7, ctx8, link)
        cm = {GETTER: [adopted], PAYLOAD: [ptr]}
        div = (adopted == 0x40 and link != 0x40 and
               ctx7 == 0 and ctx8 != 0 and ptr != 0)
        yield (f"adopted={adopted:#04x},link={link:#04x},"
               f"ctx7={ctx7},ctx8={ctx8:#x},ptr={ptr:#x}",
               list(base_regs), pokes, cm, div)


def handler_cases(base_regs):
    msg_addr = ft.SCRATCH + 0x100
    links = [0x00, 0x10, 0x30, 0x34, 0x38, 0x40]
    # id 9 — the changed case.
    for adopted, link, arg1, ptr, (h, w), buf in \
            itertools.product(
                [0x20, 0x40], links, [0, 1], [0, PTR],
                [(0, 0), (3, 0x14236C00)], [0, BUF]):
        pokes = ctx_pokes(0x20, 0, 0x1000, link)
        msg = bytearray(0x40)
        msg[0x24:0x26] = h.to_bytes(2, "little")
        msg[0x28:0x2C] = w.to_bytes(4, "little")
        pokes[msg_addr] = bytes(msg)
        regs = list(base_regs)
        regs[0] = 0x50000009
        regs[1] = arg1
        regs[2] = msg_addr
        cm = {GETTER: [adopted], PAYLOAD: [ptr],
              BUF_FETCH: [buf]}
        div = (adopted == 0x40 and link != 0x40 and
               arg1 == 0 and ptr != 0)
        yield (f"id9,adopted={adopted:#04x},link={link:#04x}"
               f",arg1={arg1},ptr={ptr:#x},h={h},buf={buf:#x}",
               regs, pokes, cm, div)
    # Control cases: the untouched ids under assorted state.
    for ev, adopted, link in itertools.product(
            [1, 2, 6, 7, 8], [0x20, 0x40], [0x00, 0x40]):
        pokes = ctx_pokes(0x20, 0, 0x1000, link)
        msg = bytearray(0x40)
        msg[0:4] = (0x1000).to_bytes(4, "little")
        msg[4] = 0x20
        pokes[msg_addr] = bytes(msg)
        regs = list(base_regs)
        regs[0] = 0x50000000 + ev
        regs[1] = 0
        regs[2] = msg_addr
        cm = {GETTER: [adopted], PAYLOAD: [PTR],
              BUF_FETCH: [BUF]}
        yield (f"id{ev},adopted={adopted:#04x},link={link:#04x}",
               regs, pokes, cm, False)


UNITS = {
    0x081FA540: {
        "size": 110,
        "fixed": "src/app/081f/app_fn_081fa540.c",
        "faithful": "cwork/jv4/nr/faithful_081fa540.c",
        "cases": refresh_cases,
    },
    0x081FAB14: {
        "size": 672,
        "fixed": "src/app/081f/rhos_event_handler__081fab14.c",
        "faithful": "cwork/jv4/nr/faithful_081fab14.c",
        "cases": handler_cases,
    },
}


def main():
    only = [int(a, 16) for a in sys.argv[1:]] or list(UNITS)
    img = ft.IMAGE.read_bytes()
    out = {}
    cid = [CASE0]
    for addr in only:
        u = UNITS[addr]
        orig = img[addr - ft.FLASH: addr - ft.FLASH + u["size"]]
        faithful = compile_c(u["faithful"], addr, u["size"],
                             f"nr_f_{addr:08x}")
        fixed = compile_c(u["fixed"], addr, u["size"],
                          f"nr_x_{addr:08x}")
        struct = ft.derive(addr, u["size"], img)
        regs0 = ft.base_regs(struct)
        rows = []
        for name, regs, pokes, cm, div in u["cases"](regs0):
            cid[0] += 1
            sc, dc = run_pair(orig, faithful, addr, regs,
                              pokes, cm, cid[0])
            st, dt = run_pair(orig, fixed, addr, regs,
                              pokes, cm, cid[0])
            rows.append({"case": name, "class": div,
                         "control": sc, "control_detail": dc,
                         "test": st, "test_detail": dt})
        comp = [r for r in rows
                if r["control"] in ("pass", "fail")]
        bad_control = [r for r in rows
                       if r["control"] == "fail"]
        in_class = [r for r in rows if r["class"]]
        out_class = [r for r in rows if not r["class"]]
        summary = {
            "cases": len(rows),
            "control_comparable": len(comp),
            "control_fail": len(bad_control),
            "in_class": len(in_class),
            "in_class_diverged":
                sum(1 for r in in_class if r["test"] == "fail"),
            "in_class_other":
                sum(1 for r in in_class if r["test"] != "fail"),
            "out_class": len(out_class),
            "out_class_identical":
                sum(1 for r in out_class if r["test"] == "pass"),
            "out_class_other":
                sum(1 for r in out_class if r["test"] != "pass"),
        }
        out[f"0x{addr:08x}"] = {"summary": summary,
                                "rows": rows}
        print(f"0x{addr:08x}: {summary}", flush=True)
    (HERE / "nr-scenario-results-jv4.json").write_text(
        json.dumps(out, indent=1))
    print("wrote nr-scenario-results-jv4.json")


if __name__ == "__main__":
    main()
