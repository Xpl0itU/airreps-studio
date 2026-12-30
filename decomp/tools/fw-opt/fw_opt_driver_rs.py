#!/usr/bin/env python3
"""fw_opt_driver_rs — one-record adjudication of a Rust
candidate for fw-opt-style iteration (Task IR).

A sibling of fw_opt_driver.py with the identical standing
chain configuration (hm_run's: HA_EXT on, per-record
ha_produce analysis, HM frame-shift calibration). The
two differences, and only these:

  1. compile_candidate is patched in both the ft_formed
     and gi_formed namespaces with a Rust-aware version:
     for a `.rs` probe source it builds the object with
     rustc (thumbv7em-none-eabi, or -eabihf when the
     source does float arithmetic — the FP_HARD mirror)
     and feeds the chain's own _link_extract, honouring
     the PREFIX_MOD4_2 geometry with an assembled nop
     prefix object merged by ld -r; for a `.c` source it
     delegates to the original compile_candidate, so this
     driver is a strict superset of the C driver.
  2. The standalone section-form compile (size + byte
     tier) builds the Rust object and extracts
     .text.<symbol> through cprobe.section_bytes.

All execution runs on the ae2run daemon through the
chain's default wiring — the GV guard refuses Python
adjudication, so a daemon/admission failure surfaces as
an exception and a nonzero exit, never a substitute
verdict. A Rust object carrying any undefined symbol
that is not an ext_<addr8> binding (or the record's own
func_ self-call) is refused by _link_extract itself;
an FP libcall in a float-using port is refused by the
GU scan mirrored here. Both are loud tooling errors.

Usage:
  fw_opt_driver_rs.py <addr> <size> <source-rel-to-decomp> \
      <semantic-build> <entry-symbol>
Emits exactly one flat JSON object on stdout.

Symbol naming (Task IR, maintainer's naming rule,
2026-12-28): a port's entry symbol is either
`fn_<addr8>` (no evidence-supported descriptive name —
counted unnamed in RESULTS-IR) or
`<descriptive_snake>__<addr8>` — descriptive part from
the C source's behaviour/call context only, address
suffix retained so the record is derivable from the
name alone. The chain's inline symbol derivation
(gi_formed.adjudicate_sized) reads C source text and
cannot see a Rust entry, so for `.rs` candidates
rs_compile_candidate substitutes the entry symbol this
driver was invoked with (RS_ENTRY_SYMBOL, set from
argv in main) for the chain-derived default. The
substitution is verified in RESULTS-IR §3: a
descriptive-named port holds its standing exactly
through this driver, and invoking the driver with a
symbol the source does not export is refused by
_link_extract (empty entry section), never verdicted.
"""
import json
import os
import re
import shutil
import subprocess
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CWTOOLS = DECOMP / "cwork" / "tools"
sys.path.insert(0, str(CWTOOLS))
sys.path.insert(0, str(DECOMP / "tools"))

import fw_readjudicate as fwr  # noqa: E402
import gi_formed  # noqa: E402
import ha_produce  # noqa: E402

ft = gi_formed.ft

# hm_run standing configuration (identical to
# fw_opt_driver.py).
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

_shifts = DECOMP / "cwork" / "hm-frame-shift.json"
if _shifts.exists():
    ft.S_FRAME_SHIFT = {
        int(a, 16): int(d) for a, d in
        json.loads(_shifts.read_text()).items() if d}

MD = fwr.MD

RUSTC = shutil.which("rustc") or str(
    Path.home() / ".cargo" / "bin" / "rustc")
GCC13_BIN = Path.home() / "workspace/airreps/decomp-tools" / \
    "arm-gnu-toolchain-13.2.Rel1-x86_64-arm-none-eabi" / "bin"
AS = str(GCC13_BIN / "arm-none-eabi-as")

OPT_MAP = {"-Os": "s", "-O2": "2", "-O1": "1", "-O0": "0", "-Oz": "z"}
# z only: LLVM's machine outliner emits OUTLINED_FUNCTION_* symbols the build audit refuses; inert where nothing was outlined (MT-C byte-identity proof, RESULTS-MT2).
Z_NO_OUTLINER = ["-C", "llvm-args=-enable-machine-outliner=never"]


def _uses_float(src: Path) -> bool:
    text = src.read_text(errors="ignore")
    return re.search(r"\bf32\b|\bf64\b", text) is not None


def rust_compile(cfg, src: Path, opt: str, tag: str) -> Path:
    """Compile one record's .rs crate root to an object.
    Mirrors cprobe.compile_obj's contract (object under
    cprobe.BUILD named by tag+opt)."""
    build = ft.cprobe.BUILD
    build.mkdir(parents=True, exist_ok=True)
    obj = build / f"{tag}_rs_{opt[1:]}.o"
    target = "thumbv7em-none-eabihf" if _uses_float(src) \
        else "thumbv7em-none-eabi"
    cmd = [RUSTC, "--edition", "2021", "--crate-type", "lib",
           "--emit", "obj", "--target", target,
           "-C", f"opt-level={OPT_MAP[opt]}",
           "-C", "codegen-units=1", "-C", "panic=abort",
           "-C", "overflow-checks=off", "-C", "debuginfo=0",
           "-C", "target-cpu=cortex-m4"]
    if OPT_MAP[opt] == "z":
        cmd += Z_NO_OUTLINER
    # Task NY (worktree-only experiment hook, NOT part of
    # the standing recipe): env overrides for recipe
    # exploration. Unset = the standing recipe exactly.
    if os.environ.get("NY_RS_OPT"):
        cmd[cmd.index(f"opt-level={OPT_MAP[opt]}")] = \
            f"opt-level={os.environ['NY_RS_OPT']}"
    if os.environ.get("NY_RS_TARGET_DIR"):
        # Custom target JSON route (frame-pointer shed):
        # spec + build-std core/compiler_builtins rlibs
        # live side by side in the target dir, one pair
        # per float-ness, chosen exactly as the standing
        # target is chosen above.
        import glob as _glob
        tdir = os.environ["NY_RS_TARGET_DIR"]
        kind = "ny-eabihf" if _uses_float(src) else "ny-eabi"
        deps = os.path.join(tdir, f"{kind}-deps")
        core = _glob.glob(os.path.join(deps, "libcore-*.rlib"))
        builtins = _glob.glob(
            os.path.join(deps, "libcompiler_builtins-*.rlib"))
        if not core or not builtins:
            raise RuntimeError(
                f"NY_RS_TARGET_DIR {tdir}: build-std rlibs "
                f"missing for {kind}")
        cmd[cmd.index(target)] = os.path.join(
            tdir, f"{kind}.json")
        cmd[1:1] = ["-Z", "unstable-options"]
        cmd += ["--extern", f"core={core[0]}",
                "--extern",
                f"compiler_builtins={builtins[0]}",
                "-L", f"dependency={deps}"]
    if os.environ.get("NY_RS_EXTRA"):
        cmd += os.environ["NY_RS_EXTRA"].split()
    cmd += [str(src), "-o", str(obj)]
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode != 0:
        raise RuntimeError(
            f"rustc failed for {src.name}: "
            f"{(r.stderr or r.stdout).strip().splitlines()[-1]}")
    return obj


def _check_fp_libcalls_rs(cfg, obj, addr):
    """The GU scan, mirrored for Rust objects: a float-
    using port must pull in no __aeabi FP libcall."""
    r = subprocess.run([cfg["nm"], "-u", str(obj)],
                       capture_output=True, text=True)
    bad = [ln.split()[-1] for ln in r.stdout.splitlines()
           if re.search(r"__aeabi_(f|d|i2f|ui2f|f2|d2)", ln)]
    if bad:
        raise RuntimeError(
            f"FP build void for 0x{addr:08x}: Rust candidate "
            f"pulls FP libcalls {bad}")


def _prefixed_obj(cfg, obj, symbol, tag):
    """Merge a 2-byte nop prefix object ahead of the
    entry section (the C path's _assemble_prefixed
    geometry): the entry section's alignment is forced
    to 2 first, and the merged section size is asserted
    to be exactly prefix + body — padding would be a
    silent 2-byte shift of the candidate, so it aborts."""
    build = ft.cprobe.BUILD
    asm = build / f"{tag}_pfx.s"
    asm.write_text(
        f'\t.section .text.{symbol},"ax",%progbits\n'
        "\t.short 0xbf00\n")
    pfx = build / f"{tag}_pfx.o"
    ft.cprobe.run([AS, "-mcpu=cortex-m4", "-mthumb",
                   str(asm), "-o", str(pfx)])
    aligned = build / f"{tag}_al.o"
    ft.cprobe.run([cfg["objcopy"],
                   "--set-section-alignment",
                   f".text.{symbol}=2",
                   str(obj), str(aligned)])
    body = ft.cprobe.section_bytes(cfg, obj, symbol,
                                   f"{tag}_body")
    merged = build / f"{tag}_mrg.o"
    ft.cprobe.run([cfg["ld"], "-r", "-o", str(merged),
                   str(pfx), str(aligned)])
    got = ft.cprobe.section_bytes(cfg, merged, symbol,
                                  f"{tag}_mrg")
    if len(got) != len(body) + 2 or got[:2] != b"\x00\xbf":
        raise RuntimeError(
            f"prefix merge for {symbol} produced "
            f"{len(got)} bytes vs body {len(body)} + 2 "
            f"(alignment padding in the merged section)")
    return merged


_orig_compile_candidate = ft.compile_candidate

# The entry symbol this driver was invoked with (set in
# main from argv). For .rs candidates it replaces the
# chain-derived symbol, which targets C source text.
RS_ENTRY_SYMBOL = None


def rs_compile_candidate(cfg, src, opt, symbol, addr, span,
                          tag):
    if Path(src).suffix != ".rs":
        return _orig_compile_candidate(cfg, src, opt, symbol,
                                       addr, span, tag)
    if RS_ENTRY_SYMBOL is not None:
        symbol = RS_ENTRY_SYMBOL
    obj = rust_compile(cfg, Path(src), opt, tag)
    if _uses_float(Path(src)):
        _check_fp_libcalls_rs(cfg, obj, addr)
    prefixed = ft.PREFIX_MOD4_2 and addr % 4 == 2
    if prefixed:
        merged = _prefixed_obj(cfg, obj, symbol, tag)
        data = ft._link_extract(cfg, merged, symbol, addr,
                                span, tag, addr - 2)
        assert data[:2] == b"\x00\xbf", data[:4].hex()
        data = data[2:]
    else:
        data = ft._link_extract(cfg, obj, symbol, addr,
                                span, tag, addr)
    return data


ft.compile_candidate = rs_compile_candidate
gi_formed.compile_candidate = rs_compile_candidate


def verdict_of(res):
    if res["fail_detail"]:
        return "FAIL"
    if res["comparable"] == 0:
        return "no-comparable"
    if res["blocks_covered"] >= res["blocks_total"]:
        return "C-semantic"
    return "coverage-partial"


def main():
    addr_s, size_s, src_rel, build, symbol = sys.argv[1:6]
    global RS_ENTRY_SYMBOL
    RS_ENTRY_SYMBOL = symbol
    size = int(size_s)
    src = DECOMP / src_rel
    img = ft.IMAGE.read_bytes()
    addr = int(addr_s, 16)
    orig = img[addr - ft.FLASH: addr - ft.FLASH + size]

    try:
        table, _paths, _ex = ha_produce.analyse(addr, size, img)
    except Exception:
        table = {}
    ft.HA_ENTRY = table
    ft.HA_EXT = True

    prior = {"probe_source": src_rel,
             "probe_semantic_build": build}
    t0 = time.time()
    res = gi_formed.adjudicate_sized(addr_s, prior, img, MD,
                                     size)
    secs_adj = time.time() - t0
    formed_verdict = verdict_of(res)
    failures = sum(1 for c in res["cases"]
                   if c.get("status") == "fail")

    # Standalone section-form compile for size + byte tier
    # (the Rust object where the C driver uses
    # cprobe.compile_obj).
    cname, opt = build.split("@")
    cfg = dict(ft.cprobe.COMPILERS[cname])
    cfg["extra"] = list(cfg.get("extra", [])) + \
        ["-include", str(CWTOOLS / "ghidra_types.h")] + \
        list(ft.BUILD_EXTRA_FLAGS)
    tag = f"fwoptrs_{symbol}_{cname}"
    obj = rust_compile(cfg, src, opt, tag)
    cand = ft.cprobe.section_bytes(cfg, obj, symbol,
                                   f"{tag}_x")
    undef = ft.cprobe.undefined_symbols(cfg, obj)
    byte_identical = (not undef) and cand == orig

    if byte_identical and formed_verdict == "FAIL":
        verdict = "FAIL"
    elif byte_identical:
        verdict = "C-byte"
    else:
        verdict = formed_verdict

    out = {
        "address": addr_s,
        "verdict": verdict,
        "formed_verdict": formed_verdict,
        "byte_identical": byte_identical,
        "comparable": res["comparable"],
        "failures": failures,
        "fail_detail": res["fail_detail"],
        "blocks_total": res["blocks_total"],
        "blocks_covered": res["blocks_covered"],
        "cand_text_bytes": len(cand),
        "orig_bytes": size,
        "secs": round(time.time() - t0, 1),
        "secs_adjudicate": round(secs_adj, 1),
    }
    print(json.dumps(out))


if __name__ == "__main__":
    main()
