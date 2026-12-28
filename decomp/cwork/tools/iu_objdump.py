#!/usr/bin/env python3
"""iu_objdump — Task IU outlier investigation helper.

For one record, compile the recovered C source and the
Rust port with the chain's own recipes (cprobe.compile_obj
/ fw_opt_driver_rs.rust_compile, same configs the drivers
use) into cwork/iu/obj/, then disassemble both objects'
entry sections with arm-none-eabi-objdump and print a
mnemonic histogram per side plus both listings. Used to
classify ratio outliers from the actual codegen, not from
the sources alone.

Usage: iu_objdump.py 0xADDR
Writes cwork/iu/obj/<addr>_c.dis / <addr>_rs.dis.
"""
import json
import re
import subprocess
import sys
from collections import Counter
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CWTOOLS = DECOMP / "cwork" / "tools"
sys.path.insert(0, str(CWTOOLS))
sys.path.insert(0, str(DECOMP / "tools"))
sys.path.insert(0, str(DECOMP / "tools" / "fw-opt"))

import iu_run  # noqa: E402
import fw_opt_driver_rs as rsdrv  # noqa: E402

ft = rsdrv.gi_formed.ft
OBJ = DECOMP / "cwork" / "iu" / "obj"
TC = Path.home() / "workspace/airreps/decomp-tools" / \
    "arm-gnu-toolchain-13.2.Rel1-x86_64-arm-none-eabi" / "bin"
OBJDUMP = str(TC / "arm-none-eabi-objdump")


def disasm(obj, symbol, tag):
    out = subprocess.run([OBJDUMP, "-d", str(obj)],
                         capture_output=True, text=True).stdout
    # keep only the entry symbol's section listing
    lines, keep = [], False
    for ln in out.splitlines():
        if ln.startswith("Disassembly of section"):
            keep = f".text.{symbol}" in ln
        if keep:
            lines.append(ln)
    text = "\n".join(lines) + "\n"
    (OBJ / f"{tag}.dis").write_text(text)
    mn = Counter()
    for ln in lines:
        m = re.match(r"\s*[0-9a-f]+:\s+(?:[0-9a-f]{4,8}\s+)+"
                     r"([a-z][a-z0-9.]*)", ln)
        if m:
            mn[m.group(1).rstrip(".w").rstrip(".n")] += 1
    return text, mn


def main():
    addr = sys.argv[1]
    sel = {r["address"]: r for r in iu_run.load_selection()}
    rec = sel[addr]
    iu_run.recover_c_source(rec)
    OBJ.mkdir(parents=True, exist_ok=True)
    cname, opt = rec["build"].split("@")
    cfg = dict(ft.cprobe.COMPILERS[cname])
    cfg["extra"] = list(cfg.get("extra", [])) + \
        ["-include", str(CWTOOLS / "ghidra_types.h")] + \
        list(ft.BUILD_EXTRA_FLAGS)
    c_src = DECOMP / f"cwork/iu/csrc/{rec['c_symbol']}.c"
    c_obj = ft.cprobe.compile_obj(
        cfg, c_src, opt, f"iu_{rec['c_symbol']}_{cname}",
        flags=ft._fp_hard_flags(c_src))
    rs_obj = rsdrv.rust_compile(
        cfg, DECOMP / rec["rs_source"], opt,
        f"iu_{rec['rs_symbol']}")
    _, c_mn = disasm(c_obj, rec["c_symbol"],
                     f"{addr[2:]}_c")
    _, r_mn = disasm(rs_obj, rec["rs_symbol"],
                      f"{addr[2:]}_rs")
    keys = sorted(set(c_mn) | set(r_mn),
                  key=lambda k: -(c_mn.get(k, 0) +
                                  r_mn.get(k, 0)))
    print(f"{addr} C {rec['c_symbol']} vs RS "
          f"{rec['rs_symbol']} (static section histograms)")
    for k in keys:
        d = r_mn.get(k, 0) - c_mn.get(k, 0)
        if d or k in ("bl", "b", "push", "pop"):
            print(f"  {k:10s} C={c_mn.get(k, 0):4d} "
                  f"RS={r_mn.get(k, 0):4d} ({d:+d})")


if __name__ == "__main__":
    main()
