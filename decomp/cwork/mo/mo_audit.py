#!/usr/bin/env python3
"""mo_audit — Task MO per-object symbol audit + fixed-form
disassembly for the four kept fixes.

Compiles each installed fixed port with the chain recipe
(fw_opt_driver_rs.rust_compile, same config the driver
uses) and checks, per object:
  * exactly one defined T (text) symbol: the entry;
  * undefined symbols are only the record's own ext_
    callee bindings (same surface as the standing port);
  * zero references to refused-class symbols
    (__aeabi_memcpy/memset/memclr*, panic_bounds_check,
    unwrap_failed, copy_from_slice, sort machinery).
Writes each entry section's disassembly under
cwork/mo/obj/<addr>_fix.dis.
"""
import re
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CWTOOLS = DECOMP / "cwork" / "tools"
sys.path.insert(0, str(CWTOOLS))
sys.path.insert(0, str(DECOMP / "tools"))
sys.path.insert(0, str(DECOMP / "tools" / "fw-opt"))

import mj_run  # noqa: E402
import fw_opt_driver_rs as rsdrv  # noqa: E402

ft = rsdrv.gi_formed.ft
OBJ = DECOMP / "cwork" / "mo" / "obj"
TC = Path.home() / "workspace/airreps/decomp-tools" / \
    "arm-gnu-toolchain-13.2.Rel1-x86_64-arm-none-eabi" / "bin"
NM = str(TC / "arm-none-eabi-nm")
OBJDUMP = str(TC / "arm-none-eabi-objdump")
REFUSED = ("__aeabi_memcpy", "__aeabi_memset", "__aeabi_memclr",
           "panic_bounds_check", "unwrap_failed", "copy_from_slice",
           "sort_unstable", "core::panicking")

ADDRS = ["0x082131d4", "0x082ee9f8", "0x081f2e9c", "0x0824b828"]


def main():
    sel = {r["address"]: r for r in mj_run.load_selection()}
    ok = True
    for addr in ADDRS:
        rec = sel[addr]
        cname, opt = rec["build"].split("@")
        cfg = dict(ft.cprobe.COMPILERS[cname])
        obj = rsdrv.rust_compile(
            cfg, DECOMP / rec["rs_source"], opt,
            f"mo_fix_{rec['rs_symbol']}")
        nm = subprocess.run([NM, str(obj)], capture_output=True,
                            text=True).stdout
        defined_t, undef = [], []
        for ln in nm.splitlines():
            parts = ln.split()
            if len(parts) >= 3 and parts[1] in ("T", "t"):
                defined_t.append(parts[2])
            elif len(parts) == 2 and parts[0] == "U":
                undef.append(parts[1])
        refused = [s for s in defined_t + undef
                   if any(r in s for r in REFUSED)]
        entry_ok = defined_t == [rec["rs_symbol"]]
        ext_ok = all(s.startswith("ext_") for s in undef)
        print(f"{addr} defined_T={defined_t} entry_ok={entry_ok} "
              f"undef={sorted(undef)} ext_only={ext_ok} "
              f"refused={refused}")
        ok = ok and entry_ok and ext_ok and not refused
        out = subprocess.run([OBJDUMP, "-d", str(obj)],
                             capture_output=True, text=True).stdout
        lines, keep = [], False
        for ln in out.splitlines():
            if ln.startswith("Disassembly of section"):
                keep = f".text.{rec['rs_symbol']}" in ln
            if keep:
                lines.append(ln)
        (OBJ / f"{addr[2:]}_fix.dis").write_text(
            "\n".join(lines) + "\n")
    print("AUDIT", "PASS" if ok else "FAIL")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
