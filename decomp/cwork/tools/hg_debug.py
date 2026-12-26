#!/usr/bin/env python3
"""hg_debug — Task HG: per-side daemon snapshots for the
plant scenario (cand-only PRE, then TARGET pair), via
the pair job's AE2RUN_PAIR_DEBUG reply extension.
Python-side outcomes for the same inputs come from the
reference runner (gate harness, ground truth only).

Usage: hg_debug.py 0xADDR PRE TARGET
"""
import json
import os
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(HERE.parents[1] / "tools" / "gl"))
os.environ["AE2RUN_CHAIN"] = "0"
os.environ["AE2RUN_GROUND_TRUTH"] = "1"
os.environ["AE2RUN_PAIR_DEBUG"] = "1"

import ft_formed as ft  # noqa: E402
import gi_formed  # noqa: E402
import fw_readjudicate as fwr  # noqa: E402
import itstate_fix  # noqa: E402
from ae2run_client import run_job  # noqa: E402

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

IMG = ft.IMAGE.read_bytes()
ADDR = sys.argv[1]
PRE, TARGET = int(sys.argv[2], 0), int(sys.argv[3], 0)

pop = {}
for r in json.loads((HERE.parent / "population-gx-formed.json")
                    .read_text())["functions"]:
    pop[r["address"]] = r
rec = pop[ADDR]

CAPTURED = {}
_real_run_case = ft.run_case


def spy(orig, cand, addr, regs, image, pokes, case, cap=40000,
        call_model=None, **kw):
    st, det = _real_run_case(orig, cand, addr, regs, image, pokes,
                             case, cap=cap, call_model=call_model)
    if case not in CAPTURED:
        CAPTURED[case] = (orig, cand, addr, list(regs), image,
                          pokes, cap, call_model)
    return st, det


ft.run_case = spy
gi_formed.run_case = spy
gi_formed.adjudicate_sized(ADDR, rec["prior"], IMG, fwr.MD,
                           rec["size"])


def pair_job(orig, cand, addr, regs, image, pokes, case, cap,
             call_model):
    job = {
        "kind": "pair", "id": 1,
        "orig": bytes(orig).hex(), "cand": bytes(cand).hex(),
        "addr": addr, "regs": [int(r) for r in regs],
        "scratch": bytes(image).hex(), "case": int(case),
        "cap": cap, "frame_relativize": bool(ft.FRAME_RELATIVIZE),
        "it_arms_orig": sorted(itstate_fix.it_arm_addresses(orig, addr)),
        "it_arms_cand": sorted(itstate_fix.it_arm_addresses(cand, addr)),
    }
    if pokes:
        job["pokes"] = {f"0x{a:08x}": bytes(d).hex()
                        for a, d in pokes.items()}
    if ft.ENTRY_APSR is not None:
        job["entry_apsr"] = int(ft.ENTRY_APSR)
    callees = ft._callees_for(orig, addr)
    if callees:
        job["callees"] = [int(t) for t in callees]
    if call_model:
        from ae2run_formed import _spec_json
        job["call_model"] = {
            (k if isinstance(k, str) else f"0x{k:08x}"):
                [_spec_json(s) for s in v]
            for k, v in call_model.items()}
    return run_job(job)


def maps(tag):
    r = run_job({"kind": "hg_maps", "id": 99})
    regs = [(b, e) for b, e in r.get("regions", [])]
    print(f"  maps {tag}: {[(hex(b), hex(e)) for b, e in regs]}")
    return regs


po, pc, paddr, pregs, pimage, ppokes, pcap, pcm = CAPTURED[PRE]
r = pair_job(pc, pc, paddr, pregs, pimage, ppokes, PRE, pcap, pcm)
print(f"plant cand/cand {PRE}: ({r.get('status')},{r.get('detail')!r})")
maps("after plant")

(orig, cand, addr, regs, image, pokes, cap, call_model) = \
    CAPTURED[TARGET]
r = pair_job(orig, cand, addr, regs, image, pokes, TARGET, cap,
             call_model)
print(f"target {TARGET}: ({r.get('status')},{r.get('detail')!r})")
maps("after target")
for side in ("o_snap", "c_snap"):
    s = r.get(side)
    if s:
        print(f"  daemon {side}: r0={s['regs'][0]:#010x} "
              f"regs={[hex(v) for v in s['regs']]} "
              f"pages={[hex(p) for p in s['pages']]} "
              f"wins={[[hex(p) for p in w] for w in s['wins']]}")

kw = {"cap": cap, "pokes": pokes or None}
if call_model:
    kw["call_model"] = call_model
if ft.ENTRY_APSR is not None:
    kw["entry_apsr"] = ft.ENTRY_APSR
callees = ft._callees_for(orig, addr)
if callees:
    kw["callees"] = callees
for name, code in (("orig", orig), ("cand", cand)):
    out, err, _ = ft.ae2._run_vma(code, addr, regs, image, TARGET,
                                  **kw)
    if out is None:
        print(f"  python {name}: ERROR {err}")
    else:
        pages = sorted(k for k in out[2] if k.startswith("page_"))
        print(f"  python {name}: r0={out[0][0]:#010x} "
              f"regs={[hex(v) for v in out[0]]} pages={pages}")
