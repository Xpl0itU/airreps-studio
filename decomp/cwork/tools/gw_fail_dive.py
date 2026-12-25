#!/usr/bin/env python3
"""gw_fail_dive — Task GW: reproduce one FAIL record's
failing joint case on the Python ground-truth pair and
trace both sides' executions from the drawn callsite to
classify the divergence (genuine candidate defect vs
model expressiveness vs pairing).
Usage: gw_fail_dive.py 0x081e3ea0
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
ft.M1 = True
ft.GI_EXT = True

ADDR_S = sys.argv[1]
CAP = {}


orig_run_case = ft.run_case


def spy(orig, cand, addr, regs, image, pokes, case, cap=40000,
        call_model=None, **kw):
    st, det = orig_run_case(orig, cand, addr, regs, image,
                            pokes, case, cap=cap,
                            call_model=call_model)
    if st == "fail" and "case" not in CAP:
        CAP.update(orig=orig, cand=cand, addr=addr, regs=regs,
                   image=image, pokes=pokes, case=case,
                   model=call_model, detail=det)
    return st, det


ft.run_case = spy
gi_formed.run_case = spy
pop = {r["address"]: r for r in
       json.loads((HERE.parent / "population-gw.json")
                  .read_text())["functions"]}
rec = pop[ADDR_S]
img = ft.IMAGE.read_bytes()
res = gi_formed.adjudicate_sized(ADDR_S, rec["prior"], img,
                                 fwr.MD, rec["size"])
print("verdict:", res["fail_detail"])
if "case" not in CAP:
    print("no failing case captured")
    sys.exit(1)
model = CAP["model"]
cand_model = ft._translate_model(model, CAP["orig"],
                                 CAP["cand"], CAP["addr"])
print("orig model:", model)
print("cand model:", cand_model)
o_sites = ft._span_callsites(CAP["orig"], CAP["addr"])
c_sites = ft._span_callsites(CAP["cand"], CAP["addr"])
for tgt, sites in o_sites.items():
    print(f"orig sites to {tgt:#x}: {[hex(s) for s in sites]}"
          f" | cand: {[hex(s) for s in c_sites.get(tgt, [])]}")

# trace both sides in Python
from unicorn import Uc, UC_ARCH_ARM, UC_MODE_THUMB, UC_HOOK_CODE


def traced(code, model):
    pcs = []
    o, err, _ = ae2._run_vma(code, CAP["addr"], CAP["regs"],
                             CAP["image"], CAP["case"],
                             cap=300000, pokes=CAP["pokes"],
                             call_model=model)
    return o, err


o, oerr = traced(CAP["orig"], model)
c, cerr = traced(CAP["cand"], cand_model)
print("orig exit r0..r3:", None if o is None else
      [hex(x) for x in o[0][:4]], "err:", oerr)
print("cand exit r0..r3:", None if c is None else
      [hex(x) for x in c[0][:4]], "err:", cerr)
if o and c:
    diffs = [i for i in range(12) if o[0][i] != c[0][i]]
    print("differing regs:", diffs)
    om = {k: v for k, v in o[2].items() if k != "stack"}
    cm = {k: v for k, v in c[2].items() if k != "stack"}
    for k in sorted(set(om) | set(cm)):
        if om.get(k) != cm.get(k):
            print(f"mem diff {k}: orig {om.get(k)} cand "
                  f"{cm.get(k)}")
