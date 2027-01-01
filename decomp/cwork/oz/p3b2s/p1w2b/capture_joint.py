#!/usr/bin/env python3
"""PR-P1-W2C: capture every joint-steering run_case invocation
(case idx >= 20000) during oa_fn_diff's corpus-a adjudication of
0x0828f5bc (C leg and Rust leg), with full args, then replay the
failing spec stock-vs-stock (identity) and stock-vs-Rust through
the same daemon run_case. Decides whether the joint@0828f620
divergence exists on an identity pair (instrument artefact) or
only on the Rust pair."""
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parents[3]
sys.path.insert(0, str(DECOMP / "cwork/tools"))
sys.path.insert(0, str(DECOMP / "tools"))

import os
os.environ.pop("NY_C_OPT", None)
os.environ.pop("NY_C_EXTRA", None)

import fn_diff_test as fdt  # noqa: E402
import oa_reloc  # noqa: E402
import gi_formed  # noqa: E402

ft = fdt.ft
ADDR = 0x0828F5BC
CAVE = 0x838FC08

RS = fdt._load_rs_driver()
fdt.RS = RS
RS.rs_compile_candidate = oa_reloc.make_relocated_compile(RS, CAVE)

orig_adjudicate = fdt.adjudicate


def adjudicate_at(addr_, size, src_rel, build):
    ft.CAND_ADDR = CAVE if str(src_rel).endswith(".rs") else None
    try:
        return orig_adjudicate(addr_, size, src_rel, build)
    finally:
        ft.CAND_ADDR = None


fdt.adjudicate = adjudicate_at

captured = []
real_run_case = ft.run_case


def cap_run_case(orig, cand, addr, regs, image, pokes, case,
                 cap=40000, call_model=None):
    st, detail = real_run_case(orig, cand, addr, regs, image,
                                pokes, case, cap=cap,
                                call_model=call_model)
    if case >= 20000:
        captured.append({
            "idx": case, "status": st, "detail": detail,
            "regs": list(regs), "image": bytes(image),
            "pokes": pokes, "call_model": call_model,
            "orig": bytes(orig), "cand": bytes(cand),
            "cand_is_rust": bytes(cand) != bytes(orig),
            "cap": cap})
    return st, detail


gi_formed.run_case = cap_run_case
ft.run_case = cap_run_case

rec = fdt.resolve_record(ADDR, fdt.registry(), fdt.ledger())
res = fdt.corpus_a(ADDR, rec)
for leg in ("C", "R"):
    fails = [c for c in res[leg] if c["status"] == "fail"]
    print(leg, "cases", len(res[leg]), "fails",
          [(c["case"], c["detail"]) for c in fails])

# The Rust-leg joint captures: find the failing one.
fails = [c for c in captured if c["cand_is_rust"]
         and c["status"] == "fail"]
print("captured joint runs:", len(captured),
      "rust joint fails:", len(fails))
out = []
for c in captured:
    if c["cand_is_rust"]:
        out.append({"idx": c["idx"], "status": c["status"],
                    "detail": c["detail"],
                    "regs": c["regs"],
                    "call_model": repr(c["call_model"]),
                    "pokes": repr(c["pokes"])})
(HERE / "capture-joint.json").write_text(json.dumps(out, indent=1))

if fails:
    c = fails[0]
    print("replaying failing spec idx", c["idx"],
          "call_model", c["call_model"], "pokes", c["pokes"])
    ft.CAND_ADDR = None
    st_id, det_id = real_run_case(
        c["orig"], c["orig"], ADDR, c["regs"], c["image"],
        c["pokes"], 99001, cap=c["cap"],
        call_model=c["call_model"])
    print("identity replay (stock vs stock):", st_id, det_id)
    ft.CAND_ADDR = CAVE
    st_r, det_r = real_run_case(
        c["orig"], c["cand"], ADDR, c["regs"], c["image"],
        c["pokes"], 99002, cap=c["cap"],
        call_model=c["call_model"])
    print("pair replay (stock vs rust):", st_r, det_r)
    ft.CAND_ADDR = None

    # W2C mechanism variants: per-target steered-value list
    for label, model in [
            ("pair model [0,0]", {0x0828F5A4: [0, 0]}),
            ("pair model [0x11111111,0]",
             {0x0828F5A4: [0x11111111, 0]}),
            ("identity model [0,0]", None)]:
        ft.CAND_ADDR = CAVE if label.startswith("pair") else None
        cand = c["cand"] if label.startswith("pair") else c["orig"]
        mdl = model if model is not None else {0x0828F5A4: [0, 0]}
        st_v, det_v = real_run_case(
            c["orig"], cand, ADDR, c["regs"], c["image"],
            c["pokes"], 99010, cap=c["cap"], call_model=mdl)
        print(label, "->", st_v, det_v)
    ft.CAND_ADDR = None

    # W2C: in-place (entry-linked) Rust blob, same spec/model
    import cprobe as _cp
    _cname, _opt = rec["build"].split("@")
    _cfg = dict(_cp.COMPILERS[_cname])
    _cfg["extra"] = list(_cfg.get("extra", [])) + \
        ["-include", str(DECOMP / "cwork/tools/ghidra_types.h")] + \
        list(ft.BUILD_EXTRA_FLAGS)
    _orig_rs = RS.rs_compile_candidate
    RS.rs_compile_candidate = _orig_rs
    inplace = _orig_rs(_cfg, DECOMP / rec["rs_src"], _opt,
                       rec["rs_symbol"], ADDR, rec["size"],
                       "lz_r_inplace_0828f5bc")
    ft.CAND_ADDR = None
    st_i, det_i = real_run_case(
        c["orig"], inplace, ADDR, c["regs"], c["image"],
        c["pokes"], 99020, cap=c["cap"],
        call_model=c["call_model"])
    print("in-place pair replay ->", st_i, det_i)
    (HERE / "capture-replay.json").write_text(json.dumps({
        "idx": c["idx"], "regs": c["regs"],
        "call_model": repr(c["call_model"]),
        "pokes": repr(c["pokes"]),
        "identity": [st_id, det_id], "pair": [st_r, det_r]},
        indent=1))
