#!/usr/bin/env python3
"""test_kz — Task KZ regression tests for the
gen_band.derive (ft_formed.derive) literal-provenance
poisoning root-caused by Task KS phase 3.

The defect: derive's provenance sweep is linear (address
order). A register holding a literal-pool pointer is
redefined by an immediate `movs` on a SIBLING arm that
the linear order visits before a branch-only-reachable
use; the use is then keyed by the sibling's immediate
instead of the pointer. Proven instance: record
0x08346a0c — `movs r3, #1` at 0x08346a28 overwrote the
pool-loaded pointer 0x0402445c, so the load at
0x08346a46 keyed ('gld', 1) and the joint solver poked
address 0x1 instead of the real gate byte 0x0402445c.

Checks (synthetic Thumb blobs assembled with the
toolchain; derive is a static sweep, no daemon):
  T1  the proven pattern (sibling `movs` between a pool
      load and its beq-only use): the gate-2 load must
      key the global at the pool pointer (0x0402445c),
      and NO phantom global 0x00000001 may be derived.
      Pre-fix: keys ('gld', 1), phantom present -> FAIL.
  T2  positive control: the same function WITHOUT the
      sibling redefinition keys 0x0402445c both before
      and after the fix (the fix must not lose the
      legitimate derivation).
  T3  diamond honesty: two arms load DIFFERENT pool
      pointers into one register and the join loads
      through it. The join load must key NEITHER
      sibling's global (provenance at a genuine join
      is unknown, never the linearly-last sibling's).
      Pre-fix: keys the second arm's global -> FAIL.
  T4  end-to-end (daemon): record 0x08346a0c re-run on
      the fixed chain under the Task GU configuration.
      Pass condition: the run completes on the daemon
      and the joint diag for block 0x08346a4c no longer
      carries the "further condition ... not modelled"
      string from a mis-poked case — the record either
      covers 7/7 (converts on its merits) or the block
      stays uncovered for a stated, different reason.

Run with the decomp-tools venv python, from anywhere:
  python3 test_kz.py [--only T1,T2] [--keep]
Scratch lives under KZ_SCRATCH (default /tmp/kz-tests).
Exit 0 iff every selected check passes.
"""
import argparse
import json
import os
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))

VENV_PY = Path.home() / "workspace" / "airreps" / \
    "decomp-tools" / "venv" / "bin" / "python"
TCBIN = Path.home() / "workspace" / "airreps" / \
    "decomp-tools" / \
    "arm-gnu-toolchain-13.2.Rel1-x86_64-arm-none-eabi" / "bin"
SCRATCH = Path(os.environ.get("KZ_SCRATCH", "/tmp/kz-tests"))

import cprobe  # noqa: E402
import ft_formed as ft  # noqa: E402

FLASH = cprobe.FLASH_OF_RAW0
CODE_OFF = 0x10000

SRC_A = """
    .thumb
    .syntax unified
    .cpu cortex-m4
_start:
    push {r4, lr}
    ldr  r3, ptr_a
    ldrb r2, [r3, #0x68]
    cmp  r2, #1
    beq  gate2
    movs r3, #1
    strb r3, [r4]
    b    out
gate2:
    ldrb r3, [r3]
    cmp  r3, #8
    bhi  out
    nop
out:
    pop  {r4, pc}
ptr_a:
    .word 0x0402445c
"""

SRC_A_CTRL = """
    .thumb
    .syntax unified
    .cpu cortex-m4
_start:
    push {r4, lr}
    ldr  r3, ptr_a
    ldrb r2, [r3, #0x68]
    cmp  r2, #1
    beq  gate2
    strb r3, [r4]
    b    out
gate2:
    ldrb r3, [r3]
    cmp  r3, #8
    bhi  out
    nop
out:
    pop  {r4, pc}
ptr_a:
    .word 0x0402445c
"""

SRC_C = """
    .thumb
    .syntax unified
    .cpu cortex-m4
_start:
    push {r4, lr}
    cmp  r0, #0
    beq  arm2
arm1:
    ldr  r3, ptr_c1
    b    join
arm2:
    ldr  r3, ptr_c2
join:
    ldrb r3, [r3]
    cmp  r3, #8
    bhi  out
    nop
out:
    pop  {r4, pc}
ptr_c1:
    .word 0x0402445c
ptr_c2:
    .word 0x0402455c
"""


def assemble(name, src):
    d = SCRATCH / name
    d.mkdir(parents=True, exist_ok=True)
    s = d / "f.s"
    s.write_text(src)
    o = d / "f.o"
    b = d / "f.bin"
    subprocess.run([str(TCBIN / "arm-none-eabi-as"), "-mthumb",
                    "-o", str(o), str(s)], check=True)
    subprocess.run([str(TCBIN / "arm-none-eabi-objcopy"),
                    "-O", "binary", str(o), str(b)], check=True)
    return b.read_bytes()


def code_size(blob):
    """Code size = offset of the first pool word (the
    trailing .word constants). The synthetic sources put
    exactly the pool at the end; find the last code byte
    by locating the first pool value's little-endian
    bytes at a 4-aligned tail position."""
    for val in (0x0402445c, 0x0402455c):
        needle = val.to_bytes(4, "little")
        i = blob.find(needle)
        if i >= 0:
            return i
    raise RuntimeError("pool word not found")


def run_derive(blob):
    size = code_size(blob)
    img = bytearray(FLASH and 0x400000 or 0x400000)
    img = bytearray(0x400000)
    addr = FLASH + CODE_OFF
    img[CODE_OFF:CODE_OFF + len(blob)] = blob
    st = ft.derive(addr, size, bytes(img))
    sites = []
    ft.derive(addr, size, bytes(img), sites=sites)
    return st, sites


def check_t1():
    blob = assemble("t1", SRC_A)
    st, sites = run_derive(blob)
    globs = set(st["globals"])
    gate2 = [s for s in sites if s["kind"] == "cmp"
             and s.get("rhs") == ("imm", 8)]
    lhs = gate2[-1]["lhs"] if gate2 else None
    ok = ("0x0402445c" in globs and "0x00000001" not in globs
          and lhs == ("gld", 0x0402445c))
    return ok, (f"globals={sorted(globs)} gate2_lhs={lhs}")


def check_t2():
    blob = assemble("t2", SRC_A_CTRL)
    st, sites = run_derive(blob)
    globs = set(st["globals"])
    gate2 = [s for s in sites if s["kind"] == "cmp"
             and s.get("rhs") == ("imm", 8)]
    lhs = gate2[-1]["lhs"] if gate2 else None
    ok = ("0x0402445c" in globs and "0x00000001" not in globs
          and lhs == ("gld", 0x0402445c))
    return ok, (f"globals={sorted(globs)} gate2_lhs={lhs}")


def check_t3():
    blob = assemble("t3", SRC_C)
    st, sites = run_derive(blob)
    globs = set(st["globals"])
    join_cmp = [s for s in sites if s["kind"] == "cmp"
                and s.get("rhs") == ("imm", 8)]
    lhs = join_cmp[-1]["lhs"] if join_cmp else None
    ok = ("0x0402445c" not in globs
          and "0x0402455c" not in globs
          and not (lhs and lhs[0] == "gld"))
    return ok, (f"globals={sorted(globs)} join_lhs={lhs}")


def check_t4():
    import gi_formed
    import fw_readjudicate as fwr
    f = gi_formed.ft
    f.BUILD_EXTRA_FLAGS = [
        "-fno-isolate-erroneous-paths-dereference",
        "-fno-delete-null-pointer-checks"]
    f.PREFIX_MOD4_2 = True
    f.VMA_LINK = True
    f.FRAME_RELATIVIZE = True
    f.ENTRY_APSR = 0
    f.JOINT_STEERING = True
    f.JOINT_MAX_DEPTH = 12
    f.JOINT_BUDGET = 48
    f.GI_EXT = True
    prior = {
        "probe_source": "cwork/fp-band1/sim/"
                        "fn_08346a0c__08346a0c.c",
        "probe_semantic_build": "gcc13@-Os",
        "size_correction": {"adjudicated_span": 92,
                            "census_span": 96966},
    }
    img = cprobe.IMAGE.read_bytes()
    res = gi_formed.adjudicate_sized("0x08346a0c", prior, img,
                                     fwr.MD, 92)
    diag = (res.get("joint_diag") or {}).get("0x08346a4c", "")
    covered = res["blocks_covered"] >= res["blocks_total"]
    ok = res["fail_detail"] is None and (
        covered or "further condition" not in diag)
    return ok, (f"comparable={res['comparable']} "
                f"coverage={res['blocks_covered']}/"
                f"{res['blocks_total']} fail={res['fail_detail']} "
                f"diag[0x08346a4c]={diag!r}")


CHECKS = {"T1": check_t1, "T2": check_t2, "T3": check_t3,
          "T4": check_t4}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--only", default=None)
    ap.add_argument("--keep", action="store_true")
    args = ap.parse_args()
    SCRATCH.mkdir(parents=True, exist_ok=True)
    want = (args.only.split(",") if args.only
            else list(CHECKS))
    nfail = 0
    for name in want:
        try:
            ok, detail = CHECKS[name]()
        except Exception as e:  # noqa: BLE001
            ok, detail = False, f"EXC {type(e).__name__}: {e}"
        print(f"{name}: {'PASS' if ok else 'FAIL'} — {detail}")
        nfail += 0 if ok else 1
    print(f"test_kz: {len(want) - nfail}/{len(want)} PASS")
    return 1 if nfail else 0


if __name__ == "__main__":
    sys.exit(main())
