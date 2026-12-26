#!/usr/bin/env python3
"""gx_declared — Task GX declared-model re-verdicts.

For each residue record: build the candidate from its
prior source (linked at the real VMA, the GH build), and
run the DAEMON semantic check (ae2run_client — the
adjudicating backend; no Python adjudication) with every
direct call target outside the span DECLARED (abstracted
identically on both sides — the Task EB / GH stage-X
model) and frame relativization on. A record that PASSes
under the declared model has its formed divergence
convicted as undeclared-callee asymmetry; its promotion
bar is the same 128 cases + full block coverage (daemon
coverage via verify_band's delegation).

Usage: gx_declared.py addr... (default: gx-dive-todo list)
Output: gx-declared.json (checkpointed per record).
"""
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CW = DECOMP / "cwork"
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))
sys.path.insert(0, str(DECOMP / "tools" / "gl"))

import cprobe  # noqa: E402
import ft_formed as ftf  # noqa: E402
import verify_band as vb  # noqa: E402
import gen_band  # noqa: E402
from ae2run_client import semantic_check_vma_rs  # noqa: E402
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, \
    CS_MODE_MCLASS  # noqa: E402

md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
md.detail = True
IMG = cprobe.IMAGE.read_bytes()
FLASH = cprobe.FLASH_OF_RAW0

pop = {r["address"]: r for r in
       json.loads((CW / "population-gx-formed.json")
                  .read_text())["functions"]}
import os as _os
OUT = CW / _os.environ.get("GX_DECLARED_OUT", "gx-declared.json")
out = json.loads(OUT.read_text()) if OUT.exists() else {}


def call_targets(addr, size):
    blob = IMG[addr - FLASH: addr - FLASH + size]
    tgts = set()
    for ins in md.disasm(blob, addr):
        if ins.mnemonic.startswith("bl") and ins.operands:
            op = ins.operands[-1]
            if op.type == 2:
                t = op.imm
                if not (addr <= t < addr + size):
                    tgts.add(t)
    return sorted(tgts)


def main():
    addrs = sys.argv[1:]
    if not addrs:
        addrs = json.loads((CW / _os.environ.get(
            "GX_DECLARED_TODO", "gx-dive-todo.json")).read_text())
    for addr_s in addrs:
        if addr_s in out:
            continue
        rec = pop[addr_s]
        addr, size = int(addr_s, 16), rec["size"]
        prior = rec["prior"]
        cname, opt = prior["probe_semantic_build"].split("@")
        cfg = dict(cprobe.COMPILERS[cname])
        cfg["extra"] = list(cfg.get("extra", [])) + \
            ["-include", str(HERE / "ghidra_types.h")]
        src = DECOMP / prior["probe_source"]
        symbol = f"fn_{addr:08x}"
        import re as _re
        m = _re.search(r"^uint32_t ((?:fn|func)_[0-9a-f]{8})"
                       r"\(uint32_t a0",
                       src.read_text(errors="replace"), _re.M)
        if m:
            symbol = m.group(1)
        try:
            obj = cprobe.compile_obj(cfg, src, opt,
                                     f"gx_{symbol}")
            cand = ftf._link_extract(cfg, obj, symbol, addr,
                                     size, f"gx_{symbol}", addr)
        except Exception as e:
            out[addr_s] = {"verdict": "BUILD-ERROR",
                           "detail": f"{type(e).__name__}: {e}"}
            OUT.write_text(json.dumps(out, indent=1))
            print(addr_s, "BUILD-ERROR", e, flush=True)
            continue
        orig = IMG[addr - FLASH: addr - FLASH + size]
        callees = call_targets(addr, size)
        try:
            verdict, detail = semantic_check_vma_rs(
                orig, cand, addr, cases=128, returns_value=True,
                callees=callees or None, relativize_frame=True)
        except Exception as e:
            verdict, detail = "ERROR", f"{type(e).__name__}: {e}"
        entry = {"verdict": verdict, "detail": detail,
                 "callees_declared": [f"0x{t:08x}" for t in callees]}
        if verdict == "PASS":
            try:
                fn = gen_band.Func(addr, size, md)
                covered, uncovered, completed = vb.block_coverage(
                    fn, orig)
                entry["blocks_total"] = len(fn.blocks)
                entry["blocks_covered"] = len(covered)
                entry["blocks_uncovered"] = [f"0x{b:08x}"
                                             for b in uncovered]
            except Exception as e:
                entry["coverage_error"] = \
                    f"{type(e).__name__}: {e}"
        out[addr_s] = entry
        OUT.write_text(json.dumps(out, indent=1))
        print(addr_s, verdict, entry.get("blocks_covered"),
              "/", entry.get("blocks_total"), flush=True)
    print("done:", len(out))


if __name__ == "__main__":
    main()
