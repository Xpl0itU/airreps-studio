#!/usr/bin/env python3
"""GM iteration 2, fail-path probe: the 44-record parity
sample produced pass/nonreturn/skip outcomes only, so the
compare's fail branches (r differs / sp differs / memory
writes differ, with their detail strings) were never
exercised. This probe compiles stub candidates from C
(via the chains' own compile_candidate) against real
formed cases whose original completes:

  stub A: returns 0x41 -> r0 differs (unless orig_r0 is
          0x41 and everything else matches too)
  stub B: unbalanced push {r4}, returns orig_r0
          -> sp differs or nonreturn; agreement is the gate
  stub C: stores a flipped word at the scratch base and
          returns orig_r0 -> memory writes differ

Python ft_formed.run_case vs the daemon pair job must
agree exactly on (status, detail) for every stub, under
both flag configurations.
"""
import json
import struct
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
TOOLS = DECOMP / "cwork" / "tools"
sys.path.insert(0, str(TOOLS))
sys.path.insert(0, str(DECOMP / "tools"))
sys.path.insert(0, str(DECOMP / "tools" / "gl"))
sys.path.insert(0, str(HERE))

import ae2_probe as ae2  # noqa: E402
import cprobe  # noqa: E402
import ft_formed as ft  # noqa: E402
from ft_formed import compile_candidate, run_case  # noqa: E402
from ae2run_formed import run_case_rs  # noqa: E402
import formed_parity as fp  # noqa: E402

import os as _os
# Gate harness (Task GV): the Python runners are the
# ground-truth reference for this harness's comparisons,
# so it self-declares ground-truth mode -- the only mode
# in which the chain modules will run Python (adjudication
# on them is banned; see verify_band._rs_enabled).
_os.environ.setdefault("AE2RUN_CHAIN", "0")
_os.environ.setdefault("AE2RUN_GROUND_TRUTH", "1")


SCRATCH = 0x30000000


def build_stub(prior, addr, size, body, tag):
    src_dir = Path(tempfile.mkdtemp(prefix="gmstub"))
    src = src_dir / f"fn_{addr:08x}.c"
    src.write_text(f"unsigned fn_{addr:08x}(void) {{ {body} }}\n")
    cname, opt = prior["probe_semantic_build"].split("@")
    cfg = dict(cprobe.COMPILERS[cname])
    cfg["extra"] = list(cfg.get("extra", [])) + \
        ["-include", str(TOOLS / "ghidra_types.h")] + \
        list(ft.BUILD_EXTRA_FLAGS)
    return compile_candidate(cfg, src, opt, f"fn_{addr:08x}",
                             addr, size, f"gm_{tag}_{addr:08x}")


def main():
    sample, priors, sizes, corrections = fp.load_sample()
    img = cprobe.IMAGE.read_bytes()
    tally = {}
    total = mism = 0
    used = 0
    for addr_s, fname in sample:
        if used >= 6:
            break
        orig, cand, addr, cases = fp.build_record(
            addr_s, priors[addr_s], sizes, corrections, img)
        size = len(orig)
        cs = cases[2]  # count2 profile
        o, oerr, _ = ae2._run_vma(orig, addr, cs["regs"],
                                  cs["image"], 1000 + 2,
                                  cap=40000,
                                  pokes=cs["pokes"] or None)
        if o is None:
            continue
        used += 1
        orig_r0 = o[0][0]
        smem = o[2].get("scratch") or {}
        sword = None
        if isinstance(smem, dict) and smem:
            first = next(iter(smem.values()))
            if len(first) >= 4:
                sword = struct.unpack("<I", first[:4])[0]
        word = (sword ^ 1) if sword is not None else 0xDEADBEEF
        stubs = {
            "A-rdiff": build_stub(
                priors[addr_s], addr, size,
                "return 0x41u;", "a"),
            "B-spdiff": build_stub(
                priors[addr_s], addr, size,
                '__asm__ volatile ("push {r4}"); '
                f"return {orig_r0}u;", "b"),
            "C-memdiff": build_stub(
                priors[addr_s], addr, size,
                f"*(volatile unsigned *)0x30000000u = {word}u; "
                f"return {orig_r0}u;", "c"),
        }
        for sname, stub in stubs.items():
            for cname, relativize, apsr in fp.CONFIGS:
                ft.FRAME_RELATIVIZE = relativize
                ft.ENTRY_APSR = apsr
                kw = {}
                if apsr is not None:
                    kw["entry_apsr"] = apsr
                oo, oe, _ = ae2._run_vma(
                    orig, addr, cs["regs"], cs["image"], 1000 + 2,
                    cap=40000, pokes=cs["pokes"] or None, **kw)
                if oo is None:
                    continue
                py = run_case(orig, stub, addr, cs["regs"],
                              cs["image"], cs["pokes"], 1000 + 2,
                              cap=40000)
                rs = run_case_rs(orig, stub, addr, cs["regs"],
                                 cs["image"], cs["pokes"], 1000 + 2,
                                 cap=40000, entry_apsr=apsr,
                                 frame_relativize=relativize)
                total += 1
                key = py[0] + ("|" + py[1].split(" (")[0]
                               if py[1] else "")
                tally[key] = tally.get(key, 0) + 1
                mark = "MATCH" if py == rs else "MISMATCH"
                if py != rs:
                    mism += 1
                print(f"{addr_s} {sname} {cname}: py={py} "
                      f"rs={rs} {mark}", flush=True)
    print(json.dumps({"records_used": used, "comparisons": total,
                      "mismatches": mism, "tally": tally},
                     indent=1))


if __name__ == "__main__":
    main()
