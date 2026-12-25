#!/usr/bin/env python3
"""gx_dive — Task GX: reproduce one record's first failing
formed case on the Python ground-truth pair (self-declaring
gate harness: AE2RUN_GROUND_TRUTH=1; Python here is the
reference, never the adjudicator) and print both sides'
entry/exit register state for the diverging case.

Usage: gx_dive.py 0xADDR [0xADDR ...]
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
ft.GI_EXT = True

CAP = {}
orig_run_case = ft.run_case


def spy(orig, cand, addr, regs, image, pokes, case, cap=40000,
        call_model=None, **kw):
    st, det = orig_run_case(orig, cand, addr, regs, image,
                            pokes, case, cap=cap,
                            call_model=call_model)
    if st in ("fail", "nonreturn") and "case" not in CAP:
        CAP.update(orig=orig, cand=cand, addr=addr, regs=regs,
                   image=image, pokes=pokes, case=case,
                   detail=det, status=st)
    return st, det


ft.run_case = spy
gi_formed.run_case = spy

pop = {r["address"]: r for r in
       json.loads((HERE.parent / "population-gx-formed.json")
                  .read_text())["functions"]}
img = ft.IMAGE.read_bytes()
REGNAMES = ["r0", "r1", "r2", "r3", "r4", "r5", "r6", "r7",
            "r8", "r9", "r10", "r11", "r12", "sp", "lr", "pc"]

for ADDR_S in sys.argv[1:]:
    CAP.clear()
    rec = pop[ADDR_S]
    res = gi_formed.adjudicate_sized(ADDR_S, rec["prior"], img,
                                     fwr.MD, rec["size"])
    print(f"== {ADDR_S} size={rec['size']} verdict={res['fail_detail']}")
    if "case" not in CAP:
        print("   no failing case captured; formed outcome:",
              res.get("fail_detail"), "| comparable:",
              res.get("comparable"))
        continue
    print("   captured status:", CAP.get("status"))
    kw = {"cap": 40000, "pokes": CAP["pokes"] or None}
    if ft.ENTRY_APSR is not None:
        kw["entry_apsr"] = ft.ENTRY_APSR
    o, oerr, _ = ae2._run_vma(CAP["orig"], CAP["addr"], CAP["regs"],
                              CAP["image"], CAP["case"], **kw)
    c, cerr, _ = ae2._run_vma(CAP["cand"], CAP["addr"], CAP["regs"],
                              CAP["image"], CAP["case"], **kw)
    if o is None or c is None:
        print("   rerun: orig err:", oerr, "cand err:", cerr)
        continue
    entry = CAP["regs"]
    nreg = min(len(o[0]), len(c[0]), len(REGNAMES))
    for i in range(nreg):
        name = REGNAMES[i]
        ev = entry[i] if i < len(entry) else None
        ov, cv = o[0][i], c[0][i]
        mark = "  <<< DIFF" if ov != cv else ""
        if ov != cv or name in ("r0", "sp"):
            print(f"   {name}: entry={ev:#010x} orig={ov:#010x} "
                  f"cand={cv:#010x}{mark}")
    addr = int(ADDR_S, 16)
    print("   orig bytes:", img[addr - ft.FLASH:
                                 addr - ft.FLASH + rec["size"]].hex())
    print("   cand source:", rec["prior"]["probe_source"])
    om = {k: v for k, v in o[2].items() if k != "stack"}
    cm = {k: v for k, v in c[2].items() if k != "stack"}
    if om != cm:
        keys = [k for k in om if om.get(k) != cm.get(k)]
        print("   mem diff windows:", keys[:3])
    print("   case:", CAP["case"], "| detail:", CAP["detail"])
