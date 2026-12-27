#!/usr/bin/env python3
"""Task HL experiment 2d -- 0x0824f230 evidenced case,
both sides run directly (ground-truth gate harness) with
full snapshots + first-divergence trace, to localise the
remaining r0 difference under the evidenced draws
(slots 1/0x56 from the real callee, veneer return 0 from
the real getter body)."""
import json
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
os.environ["AE2RUN_CHAIN"] = "0"
os.environ["AE2RUN_GROUND_TRUTH"] = "1"

import unicorn
from unicorn import UC_HOOK_CODE
from unicorn.arm_const import UC_ARM_REG_APSR
import ft_formed as ft
import gi_formed
import ha_produce
import fw_readjudicate as fwr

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

IMAGE = ft.IMAGE.read_bytes()
FLASH = ft.FLASH
tgt = 0x0824F230
size = 112
pops = json.load(open("population-hb.json"))["functions"]
hb = {int(r["address"], 16): r for r in pops}
prior = hb[tgt]["prior"]

table, _p, _e = ha_produce.analyse(tgt, size, IMAGE)
ft.HA_EXT = True
ft.HA_ENTRY = table
structd = ft.derive(tgt, size, IMAGE)
regs0 = gi_formed.base_regs(structd)
FAIL = {("S", -32, 4, False): 0x1, ("S", -28, 4, False): 0x56,
        ("r", 0x81FDB00): 0x20}
r = gi_formed._joint_case(structd, FAIL, regs0, IMAGE,
                          gi=True)
ft.HA_EXT = False
ft.HA_ENTRY = {}
regs, image, pokes, cm = list(r[0]), r[1], dict(r[2]), dict(r[3])
# evidenced overrides (hl-exp2-linked.json)
pokes[ft.STACK_ENTRY_SP - 32] = (1).to_bytes(4, "little")
pokes[ft.STACK_ENTRY_SP - 28] = (0x56).to_bytes(4, "little")
cm[0x81FDB00] = [0]

orig = IMAGE[tgt - FLASH:tgt - FLASH + size]
import re as _re
src = ft.DECOMP / prior["probe_source"]
cname, opt = prior["probe_semantic_build"].split("@")
cfg = dict(ft.cprobe.COMPILERS[cname])
cfg["extra"] = list(cfg.get("extra", [])) + \
    ["-include", str(ft.HERE / "ghidra_types.h")] + \
    list(ft.BUILD_EXTRA_FLAGS)
symbol = f"fn_{tgt:08x}"
m = _re.search(r"^uint32_t ((?:fn|func)_[0-9a-f]{8})"
               r"\(uint32_t a0", src.read_text(), _re.M)
if m:
    symbol = m.group(1)
cand = ft.compile_candidate(cfg, src, opt, symbol, tgt, size,
                            f"ft_{symbol}_{cname}")

callees = ft._callees_for(orig, tgt)
kw = {"cap": 300000, "pokes": pokes, "call_model": cm,
      "entry_apsr": 0, "callees": callees}
o, oerr, _ = ft.ae2._run_vma(orig, tgt, regs, image, 20000,
                             **kw)
c, cerr, _ = ft.ae2._run_vma(cand, tgt, regs, image, 20000,
                             **kw)
out = {"oerr": oerr, "cerr": cerr}
if o and c:
    names = [f"r{i}" for i in range(13)]
    out["orig_regs"] = {names[i]: f"{o[0][i]:#x}"
                        for i in range(13)}
    out["cand_regs"] = {names[i]: f"{c[0][i]:#x}"
                        for i in range(13)}
    out["orig_sp"] = f"{o[1]:#x}"
    out["cand_sp"] = f"{c[1]:#x}"
    om = {k: v for k, v in o[2].items() if k != "stack"}
    cmem = {k: v for k, v in c[2].items() if k != "stack"}
    md = []
    for k in sorted(set(om) | set(cmem)):
        if om.get(k) != cmem.get(k):
            md.append(k)
    out["mem_diffs"] = md
    out["frame_delta"] = ft.ae2.frame_delta_explains(
        o, c, ft.CMP_REGS)
print(json.dumps(out, indent=1))
with open("hl-exp2d.json", "w") as f:
    json.dump(out, f, indent=1)
