#!/usr/bin/env python3
"""hg_repro3 — Task HG: bisect the pooled-daemon
pollution. Captures a record's formed cases on the
Python reference (gate harness, ground truth only),
then replays them in order through the daemon in this
process (one daemon session).

Modes:
  scan            replay all; print the first failing
                  case and its ordinal in the sequence.
  prefix N CASE   replay the first N captured cases,
                  then CASE; print CASE's daemon result.
Usage: hg_repro3.py 0xADDR scan|prefix [N] [CASE]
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
MODE = sys.argv[2]

pop = {}
for r in json.loads((HERE.parent / "population-gx-formed.json")
                    .read_text())["functions"]:
    pop[r["address"]] = r
rec = pop[ADDR]

ORDER = []
CAPTURED = {}
_real_run_case = ft.run_case


def spy(orig, cand, addr, regs, image, pokes, case, cap=40000,
        call_model=None, **kw):
    st, det = _real_run_case(orig, cand, addr, regs, image, pokes,
                             case, cap=cap, call_model=call_model)
    if case not in CAPTURED:
        CAPTURED[case] = (orig, cand, addr, list(regs), image,
                          pokes, cap, call_model, st, det)
        ORDER.append(case)
    return st, det


ft.run_case = spy
gi_formed.run_case = spy
gi_formed.adjudicate_sized(ADDR, rec["prior"], IMG, fwr.MD,
                           rec["size"])
print(f"captured {len(ORDER)} cases in adjudication order")
for c in ORDER[:4]:
    a = CAPTURED[c]
    print(f"  case {c}: regs={[hex(r) for r in a[3][:4]]} "
          f"call_model={'yes' if a[7] else 'no'} "
          f"python=({a[8]},{a[9]!r})")

os.environ["AE2RUN_CHAIN"] = "1"


def replay(case):
    (orig, cand, addr, regs, image, pokes, cap, call_model,
     pst, pdet) = CAPTURED[case]
    return _real_run_case(orig, cand, addr, regs, image, pokes,
                          case, cap=cap, call_model=call_model)


if MODE == "scan":
    for i, case in enumerate(ORDER):
        dst, ddet = replay(case)
        pst, pdet = CAPTURED[case][8], CAPTURED[case][9]
        if (dst, ddet) != (pst, pdet):
            print(f"first divergence at ordinal {i}: case {case} "
                  f"python=({pst},{pdet!r}) daemon=({dst},{ddet!r})")
            break
    else:
        print("no divergence in full replay")
elif MODE == "plant":
    side, pre, target = sys.argv[3], int(sys.argv[4], 0), \
        int(sys.argv[5], 0)
    (po, pc, paddr, pregs, pimage, ppokes, pcap, pcm,
     _, _) = CAPTURED[pre]
    o, c = (po, po) if side == "orig" else (pc, pc)
    _real_run_case(o, c, paddr, pregs, pimage, ppokes, pre,
                   cap=pcap, call_model=pcm)
    (orig, cand, addr, regs, image, pokes, cap, call_model,
     pst, pdet) = CAPTURED[target]
    dst, ddet = _real_run_case(orig, cand, addr, regs, image,
                               pokes, target, cap=cap,
                               call_model=call_model)
    print(f"plant {side}-only {pre}: case {target} "
          f"daemon=({dst},{ddet!r})")
elif MODE == "post":
    pre, target = int(sys.argv[3], 0), int(sys.argv[4], 0)
    replay(pre)
    (orig, cand, addr, regs, image, pokes, cap, call_model,
     pst, pdet) = CAPTURED[target]
    for name, o, c in (("orig/orig", orig, orig),
                       ("cand/cand", cand, cand),
                       ("orig/cand", orig, cand)):
        dst, ddet = _real_run_case(o, c, addr, regs, image, pokes,
                                   target, cap=cap,
                                   call_model=call_model)
        print(f"post-{pre} selfpair {name}: daemon=({dst},{ddet!r})")
elif MODE == "selfpair":
    target = int(sys.argv[3], 0)
    (orig, cand, addr, regs, image, pokes, cap, call_model,
     pst, pdet) = CAPTURED[target]
    for name, o, c in (("orig/orig", orig, orig),
                       ("cand/cand", cand, cand),
                       ("orig/cand", orig, cand)):
        dst, ddet = _real_run_case(o, c, addr, regs, image, pokes,
                                   target, cap=cap,
                                   call_model=call_model)
        print(f"selfpair {name}: daemon=({dst},{ddet!r})")
elif MODE == "prefix":
    n, target = int(sys.argv[3]), int(sys.argv[4], 0)
    for case in ORDER[:n]:
        replay(case)
    dst, ddet = replay(target)
    pst, pdet = CAPTURED[target][8], CAPTURED[target][9]
    print(f"after prefix {n}: case {target} "
          f"python=({pst},{pdet!r}) daemon=({dst},{ddet!r})")
