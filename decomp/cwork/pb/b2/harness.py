#!/usr/bin/env python3
"""PB-B2 Unicorn harness battery for the teardown_log
module (PA-2 + PA-15), MagicPairing harness shape:
build the real Rust module, link it with recording C
stubs for its firmware boundary, run it on a Unicorn
Cortex-M4, and assert every observable against an
independent Python reference model written from the
specifications (SPEC-connection-pairing §1c,
SPEC-power §§2+4, INTEGRATION-MAP §§4+5) — not from
the Rust source.

Checks:
  * taxonomy: the module's REASON_NAMES table holds
    the 15 specified names in the specified order;
  * formatter: all 15 reason codes x both site
    families format to the expected syslog tuple
    (family tag, the family's one new message id,
    level, reason, role, site); out-of-range reasons
    clamp to REASON_NOT_APPLICABLE;
  * site-id coverage: sites 1..9 each land in their
    family's tag/id;
  * registry: register/notify in registration order,
    capacity edge (9th registration refused with
    return 1 AND a log line — no silent drop), null
    callback refused (return 2 + log line);
  * wake cause: pb_wake record encode (key 0xFC27,
    [cause, version 1, wake_count u16 LE]), cause
    clamping, sleep/wake log lines, registry notify
    on both transitions.

Run with the decomp-tools venv python:
  harness.py [--work DIR]
Exit 0 + "RESULT: all checks passed" on success.
"""
import argparse
import os
import struct
import subprocess
import sys
from pathlib import Path

from unicorn import Uc, UC_ARCH_ARM, UC_MODE_THUMB, UC_MODE_MCLASS
from unicorn.arm_const import (
    UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3,
    UC_ARM_REG_SP, UC_ARM_REG_LR,
)

HERE = Path(__file__).resolve().parent
REPO = HERE.parents[3]
BASE = 0x10000000
SIZE = 0x200000
STACK = 0x20000000
RET = STACK + 0x3000

# ---- independent reference model (from the specs) ----
SPEC_NAMES = [
    "REASON_NO_SPECIFIC",
    "REASON_SECONDARY_ROLE_NOT_INITIATED",
    "REASON_SECONDARY_DISALLOWED_ACTIVITY",
    "REASON_SECONDARY_UTP_NOT_IN_ACTIVE_MODE",
    "REASON_SECONDARY_ILLEGAL_NUM_CONNECTIONS",
    "REASON_SECONDARY_INVALID_SOURCE_CONNECTION",
    "REASON_PRIMARY_ROLE_NOT_INITIATED",
    "REASON_PRIMARY_ULLA_ALREADY_CONNECTED",
    "REASON_PRIMARY_DISALLOWED_ACTIVITY",
    "REASON_PRIMARY_UTP_NOT_IN_ACTIVE_MODE",
    "REASON_PRIMARY_ILLEGAL_NUM_CONNECTIONS",
    "REASON_PRIMARY_INVALID_SOURCE_CONNECTION",
    "REASON_PRIMARY_SNOOP_DISCONNECTED",
    "REASON_ULLA_LITE_UTP_DISCONNECTED",
    "REASON_NOT_APPLICABLE",
]
TAG_AWS, ID_AWS = 0x0832E2E4, 0x0603FF01
TAG_RHOS, ID_RHOS = 0x08338D4C, 0x0602FF01
ID_SW = 0x0603FF02
NVKEY_WAKE = 0xFC27
LEVEL = 2

CHECKS = 0
FAILS = []


def check(name, cond, detail=""):
    global CHECKS
    CHECKS += 1
    if cond:
        print(f"[PASS] {name}")
    else:
        print(f"[FAIL] {name} {detail}")
        FAILS.append(name)


def run(cmd):
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode != 0:
        raise SystemExit(f"FAILED: {' '.join(map(str, cmd))}\n{r.stderr}")
    return r.stdout


def build(work):
    gcc15 = (Path.home() / "workspace/airreps/mp-build/toolchains"
             / "gcc15/bin/arm-none-eabi-gcc")
    gcc = str(gcc15) if gcc15.exists() else "arm-none-eabi-gcc"
    rustc = str(Path.home() / ".cargo/bin/rustc")
    obj = work / "teardown_log.o"
    run([rustc, "--edition", "2021", "--crate-type", "lib",
         "--emit", "obj", "--target", "thumbv7em-none-eabi",
         "-C", "opt-level=z", "-C", "target-cpu=cortex-m4",
         "-C", "codegen-units=1", "-C", "panic=abort",
         "-C", "overflow-checks=off", "-C", "debuginfo=0",
         "-C", "llvm-args=-enable-machine-outliner=never",
         str(REPO / "decomp/src/rust/teardown_log.rs"),
         "-o", str(obj)])
    sobj = work / "stub.o"
    run([gcc, "-mcpu=cortex-m4", "-mthumb", "-Os", "-ffreestanding",
         "-fno-builtin", "-c", str(HERE / "stub.c"), "-o", str(sobj)])
    script = (
        f"MEMORY {{ M (rwx) : ORIGIN = {BASE:#x}, LENGTH = {SIZE:#x} }}\n"
        "SECTIONS {\n"
        f"    .text {BASE:#x} : {{ *(.text*) }} > M\n"
        "    .rodata : { *(.rodata*) } > M\n"
        "    .data : { *(.data*) } > M\n"
        "    .bss : { *(.bss*) *(COMMON) } > M\n"
        "    /DISCARD/ : { *(.ARM.exidx*) *(.ARM.extab*) "
        "*(.ARM.attributes*) *(.comment*) *(.note*) }\n}\n")
    ld = work / "harness.ld"
    ld.write_text(script)
    elf = work / "module.elf"
    cmd = [gcc, "-T", str(ld), str(obj), str(sobj), "-nostdlib",
           "-Wl,--build-id=none"]
    for sym in ("pb_log_teardown", "pb_register_sleep_wake",
                "pb_notify_sleep_wake", "pb_sleep_enter", "pb_wake",
                "pb_registry_reset"):
        cmd.append(f"-Wl,-u,{sym}")
    cmd += ["-o", str(elf)]
    run(cmd)
    raw = work / "module.bin"
    objcopy = str(Path(gcc).parent / "arm-none-eabi-objcopy")
    run([objcopy, "-O", "binary", str(elf), str(raw)])
    nm = str(Path(gcc).parent / "arm-none-eabi-nm")
    syms = {}
    for line in run([nm, str(elf)]).splitlines():
        parts = line.split()
        if len(parts) == 3:
            syms[parts[2]] = int(parts[0], 16)
    return raw.read_bytes(), syms


class Module:
    def __init__(self, img, syms):
        self.uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
        self.uc.mem_map(BASE, SIZE)
        self.uc.mem_write(BASE, img)
        self.uc.mem_map(STACK, 0x4000)
        self.syms = syms

    def call(self, name, a0=0, a1=0, a2=0):
        uc = self.uc
        uc.reg_write(UC_ARM_REG_SP, STACK + 0x2000)
        uc.reg_write(UC_ARM_REG_R0, a0)
        uc.reg_write(UC_ARM_REG_R1, a1)
        uc.reg_write(UC_ARM_REG_R2, a2)
        uc.reg_write(UC_ARM_REG_R3, 0)
        uc.reg_write(UC_ARM_REG_LR, RET)
        uc.emu_start(self.syms[name] | 1, RET, count=200000)
        return uc.reg_read(UC_ARM_REG_R0)

    def log(self):
        n = struct.unpack("<I", self.uc.mem_read(
            self.syms["pb_stub_n"], 4))[0]
        out = []
        for i in range(n):
            w = struct.unpack("<8I", self.uc.mem_read(
                self.syms["pb_stub_log"] + 32 * i, 32))
            out.append(w)
        return out

    def clear_log(self):
        self.uc.mem_write(self.syms["pb_stub_n"], struct.pack("<I", 0))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--work", default="/tmp/pb-b2-harness")
    args = ap.parse_args()
    work = Path(args.work)
    work.mkdir(parents=True, exist_ok=True)
    img, syms = build(work)
    m = Module(img, syms)

    # --- taxonomy names, read from the module's own
    # REASON_NAMES pointer/length table in the image ---
    names_sym = [s for s in syms if s.endswith("REASON_NAMES")]
    check("taxonomy: REASON_NAMES table present", len(names_sym) == 1)
    tab = syms[names_sym[0]]
    got = []
    for i in range(15):
        ptr, ln = struct.unpack("<II", m.uc.mem_read(tab + 8 * i, 8))
        got.append(m.uc.mem_read(ptr, ln).decode())
    check("taxonomy: 15 names in specified storage order",
          got == SPEC_NAMES, f"got {got}")

    # --- formatter: all 15 codes, RHOS site + AWS site
    for reason in range(15):
        m.clear_log()
        m.call("pb_log_teardown", reason, 1, 2)
        exp = (1, TAG_RHOS, ID_RHOS, LEVEL, reason, 1, 2, 0)
        check(f"formatter RHOS reason {reason}", m.log() == [exp],
              f"got {m.log()}")
        m.clear_log()
        m.call("pb_log_teardown", reason, 2, 6)
        exp = (1, TAG_AWS, ID_AWS, LEVEL, reason, 2, 6, 0)
        check(f"formatter AWS reason {reason}", m.log() == [exp],
              f"got {m.log()}")

    # out-of-range reasons clamp to NOT_APPLICABLE (14)
    for bad in (15, 0xFFFFFFFF):
        m.clear_log()
        m.call("pb_log_teardown", bad, 0, 9)
        exp = (1, TAG_AWS, ID_AWS, LEVEL, 14, 0, 9, 0)
        check(f"formatter clamp reason {bad:#x}", m.log() == [exp],
              f"got {m.log()}")

    # --- site-id coverage: 1..9 land in their family ---
    for site in range(1, 10):
        m.clear_log()
        m.call("pb_log_teardown", 0, 0, site)
        tag, mid = (TAG_RHOS, ID_RHOS) if site <= 3 else (TAG_AWS, ID_AWS)
        exp = (1, tag, mid, LEVEL, 0, 0, site, 0)
        check(f"site coverage site {site}", m.log() == [exp],
              f"got {m.log()}")

    # --- registry: order, capacity edge, null refusal ---
    m.call("pb_registry_reset")
    cbs = ["pb_cb_a", "pb_cb_b", "pb_cb_c", "pb_cb_d",
           "pb_cb_e", "pb_cb_f", "pb_cb_g", "pb_cb_h"]
    for i, cb in enumerate(cbs):
        r = m.call("pb_register_sleep_wake", syms[cb] | 1, (i + 1) * 10)
        check(f"registry register {cb}", r == 0, f"rc={r}")
    m.clear_log()
    r = m.call("pb_register_sleep_wake", syms["pb_cb_i"] | 1, 90)
    log = m.log()
    check("registry capacity: 9th refused rc=1", r == 1, f"rc={r}")
    check("registry capacity: refusal logged (no silent drop)",
          len(log) == 1 and log[0][0] == 1 and log[0][2] == ID_SW
          and log[0][4] == 0xF1 and log[0][5] == 90 and log[0][6] == 8,
          f"got {log}")
    m.clear_log()
    r = m.call("pb_register_sleep_wake", 0, 77)
    log = m.log()
    check("registry null callback refused rc=2", r == 2, f"rc={r}")
    check("registry null refusal logged",
          len(log) == 1 and log[0][0] == 1 and log[0][4] == 0xF0
          and log[0][5] == 77, f"got {log}")
    m.clear_log()
    r = m.call("pb_notify_sleep_wake", 0)
    cblog = [tuple(w) for w in m.log()]
    exp = [(3, (i + 1) * 10, 0, 0, 0, 0, 0, 0) for i in range(8)]
    check("registry notify: 8 notified", r == 8, f"rc={r}")
    check("registry notify: registration order preserved",
          cblog == exp, f"got {cblog}")

    # --- sleep/wake: logs, notify order, record encode
    m.call("pb_registry_reset")
    m.call("pb_register_sleep_wake", syms["pb_cb_a"] | 1, 10)
    m.call("pb_register_sleep_wake", syms["pb_cb_b"] | 1, 20)
    m.clear_log()
    m.call("pb_sleep_enter")
    log = m.log()
    sw_tag = log[0][1] if log else 0
    check("sleep: SLEEP transition logged",
          len(log) == 3 and log[0][0] == 1 and log[0][2] == ID_SW
          and log[0][3] == LEVEL and log[0][4] == 0, f"got {log}")
    check("sleep: module tag is its own (not AWS/RHOS)",
          sw_tag not in (TAG_AWS, TAG_RHOS) and sw_tag != 0,
          f"tag={sw_tag:#x}")
    check("sleep: registry notified in order (event 0)",
          [tuple(w) for w in log[1:]] ==
          [(3, 10, 0, 0, 0, 0, 0, 0), (3, 20, 0, 0, 0, 0, 0, 0)],
          f"got {log[1:]}")

    wakes = [(1, 1), (0, 2), (99, 3), (1, 4)]  # (arg, count)
    for arg, count in wakes:
        want_cause = arg if arg <= 1 else 0
        m.clear_log()
        m.call("pb_wake", arg)
        log = m.log()
        word = want_cause | (1 << 8) | (count << 16)
        nv = [w for w in log if w[0] == 2]
        check(f"wake {arg}: NVKEY record encode",
              nv == [(2, NVKEY_WAKE, 4, word, 0, 0, 0, 0)],
              f"got {nv}")
        sl = [w for w in log if w[0] == 1]
        check(f"wake {arg}: wake logged (cause {want_cause}, count {count})",
              len(sl) == 1 and sl[0][1] == sw_tag and sl[0][2] == ID_SW
              and sl[0][4] == 1 and sl[0][5] == want_cause
              and sl[0][6] == count, f"got {sl}")
        cb = [tuple(w) for w in log if w[0] == 3]
        check(f"wake {arg}: registry notified in order (event 1)",
              cb == [(3, 10, 1, 0, 0, 0, 0, 0),
                     (3, 20, 1, 0, 0, 0, 0, 0)], f"got {cb}")

    print(f"checks: {CHECKS}, failures: {len(FAILS)}")
    if FAILS:
        print("RESULT: FAILURES: " + ", ".join(FAILS))
        return 1
    print("RESULT: all checks passed")
    return 0


if __name__ == "__main__":
    sys.exit(main())
