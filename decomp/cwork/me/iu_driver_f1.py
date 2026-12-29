#!/usr/bin/env python3
"""iu_driver_f1 — Task ME Part 2 only: iu_driver (mode rs)
with the Rust recipe variant `-C force-frame-pointers=no`
(IU §6 F1) patched into fw_opt_driver_rs.rust_compile.

The standing driver is NOT modified; this wrapper imports
it, wraps rust_compile so every rustc invocation in the
run (candidate compile and the section-form compile)
carries the extra flag, and otherwise runs iu_driver's
own capture/main path unchanged. Verdicts and counts from
this driver are F1-sample evidence, never standing-recipe
results.

Usage: iu_driver_f1.py rs <addr> <size> <source-rel> \
    <semantic-build> <entry-symbol>   (same as iu_driver)
"""
import atexit
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(DECOMP / "cwork" / "tools"))
sys.path.insert(0, str(DECOMP / "tools"))
sys.path.insert(0, str(DECOMP / "tools" / "gl"))
sys.path.insert(0, str(DECOMP / "tools" / "fw-opt"))

import iu_driver  # noqa: E402
import fw_opt_driver_rs as rsdrv  # noqa: E402

_orig_rust_compile = rsdrv.rust_compile


def rust_compile_f1(cfg, src, opt, tag):
    """rust_compile with the F1 flag: intercept at the
    subprocess boundary is fragile, so re-implement the
    command exactly as fw_opt_driver_rs.rust_compile does
    (same flags, same output naming) plus
    -C force-frame-pointers=no."""
    build = rsdrv.ft.cprobe.BUILD
    build.mkdir(parents=True, exist_ok=True)
    obj = build / f"{tag}_rs_{opt[1:]}.o"
    target = "thumbv7em-none-eabihf" if rsdrv._uses_float(src) \
        else "thumbv7em-none-eabi"
    cmd = [rsdrv.RUSTC, "--edition", "2021",
           "--crate-type", "lib", "--emit", "obj",
           "--target", target,
           "-C", f"opt-level={rsdrv.OPT_MAP[opt]}",
           "-C", "codegen-units=1", "-C", "panic=abort",
           "-C", "overflow-checks=off", "-C", "debuginfo=0",
           "-C", "target-cpu=cortex-m4",
           "-C", "force-frame-pointers=no",
           str(src), "-o", str(obj)]
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode != 0:
        raise RuntimeError(
            f"rustc (F1) failed for {src.name}: "
            f"{(r.stderr or r.stdout).strip().splitlines()[-1]}")
    return obj


def main():
    assert sys.argv[1] == "rs", "F1 driver is rs-mode only"
    rsdrv.rust_compile = rust_compile_f1
    iu_driver._install_patch()
    atexit.register(iu_driver._dump_capture)
    sys.argv = [sys.argv[0]] + sys.argv[2:]
    rsdrv.main()


if __name__ == "__main__":
    main()
