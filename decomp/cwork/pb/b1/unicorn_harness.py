#!/usr/bin/env python3
"""Unicorn harness battery for the PA-1 ANC delta Rust module
(Task PB-B1), in the MagicPairing harness shape: build the module
with the recorded recipe (via build_segment.py's
build_anc_delta_module_rust), load its ELF into a Unicorn
Cortex-M4, stub the one fw_* boundary (NVKEY read at the S865
stock address) with a Python mock, and check every case against
the independent reference model in reference_model.py.

Run with the decomp-tools venv python:
  ~/workspace/airreps/decomp-tools/venv/bin/python \
    decomp/cwork/pb/b1/unicorn_harness.py
Exit 0 and 'RESULT: all checks passed' on success.
"""
import subprocess
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))

import reference_model as ref  # noqa: E402

from unicorn import Uc, UC_ARCH_ARM, UC_MODE_THUMB, UC_HOOK_CODE  # noqa: E402
from unicorn.arm_const import (  # noqa: E402
    UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_LR,
    UC_ARM_REG_SP, UC_ARM_REG_PC,
)

NVKEY_READ_ADDR = 0x081E63E0  # S865 (targets block, no cfg flag)
RAM = 0x20000000
RAM_LEN = 0x10000
BUF = RAM + 0x1000
OUT = RAM + 0x2000
RET = RAM + 0xF000  # return sentinel (thumb bit set at call time)

PASS = 0
FAIL = 0


def check(name, got, want):
    global PASS, FAIL
    if got == want:
        PASS += 1
        print(f"[PASS] {name}: {got}")
    else:
        FAIL += 1
        print(f"[FAIL] {name}: got {got}, want {want}")


def build_module(work: Path):
    import build_segment
    tcfg = {"define": "TARGET_865"}
    content, elf = build_segment.build_anc_delta_module_rust(
        "865", tcfg, work)
    (work / "module.bin").write_bytes(content)
    return Path(elf)


def symbols(elf: Path):
    nm = subprocess.run(["arm-none-eabi-nm", str(elf)],
                        capture_output=True, text=True)
    if nm.returncode != 0:
        # fall back to the toolchain beside the gcc build_segment uses
        raise SystemExit(f"nm failed: {nm.stderr}")
    out = {}
    for line in nm.stdout.splitlines():
        parts = line.split()
        if len(parts) == 3:
            out[parts[2]] = int(parts[0], 16)
    return out


class Harness:
    def __init__(self, elf: Path):
        self.syms = symbols(elf)
        data = elf.read_bytes()
        # Load PT_LOAD segments via readelf-free parse: the module
        # is linked at a nominal base with a single .text section;
        # use objcopy output instead (module.raw beside the elf).
        raw = (elf.parent / "anc-delta-module.raw").read_bytes()
        import build_segment
        base = 0x083A0000
        self.base = base
        self.uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB)
        self.uc.mem_map(base, 0x10000)
        self.uc.mem_write(base, raw)
        self.uc.mem_map(RAM, RAM_LEN)
        self.uc.mem_map(NVKEY_READ_ADDR & ~0xFFFFF, 0x100000)
        self.nvkeys = {}
        self.uc.hook_add(UC_HOOK_CODE, self._hook)

    def _hook(self, uc, address, size, _):
        if address == NVKEY_READ_ADDR:
            key = uc.reg_read(UC_ARM_REG_R0)
            buf = uc.reg_read(UC_ARM_REG_R1)
            sizep = uc.reg_read(UC_ARM_REG_R2)
            raw = self.nvkeys.get(key)
            if raw is None:
                uc.reg_write(UC_ARM_REG_R0, 0xFFFFFFFF)  # rc = -1
            else:
                uc.mem_write(buf, raw)
                uc.mem_write(sizep, len(raw).to_bytes(4, "little"))
                uc.reg_write(UC_ARM_REG_R0, 0)
            uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

    def call(self, name, *args):
        uc = self.uc
        uc.mem_write(RAM, b"\x00" * 0x100)  # keep RAM tidy per call
        for i, a in enumerate(args):
            uc.reg_write([UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2][i],
                         a & 0xFFFFFFFF)
        uc.reg_write(UC_ARM_REG_SP, RAM + 0x8000)
        uc.reg_write(UC_ARM_REG_LR, RET | 1)
        uc.emu_start(self.syms[name] | 1, RET, count=100000)
        return uc.reg_read(UC_ARM_REG_R0)

    def call_record(self, name, stock, raw):
        if raw is None:
            return self.s32(self.call(name, stock & 0xFFFFFFFF, 0, 0))
        self.uc.mem_write(BUF, raw)
        return self.s32(self.call(name, stock & 0xFFFFFFFF, BUF, len(raw)))

    @staticmethod
    def s32(v):
        return v - 0x100000000 if v >= 0x80000000 else v


def main():
    work = Path(tempfile.mkdtemp(prefix="anc-delta-harness-"))
    elf = build_module(work)
    h = Harness(elf)
    enc = ref.encode

    # --- clamp edges, both caps, both signs (via apply entries) ---
    for delta, want_anc, want_pt in [
        (999, 300, 600), (-999, -600, -600),
        (300, 300, 300), (-600, -600, -600),
        (301, 300, 301), (-601, -600, -600),
        (600, 300, 600), (0, 0, 0), (1, 1, 1), (-1, -1, -1),
    ]:
        raw = enc(slot=0, anc=delta, passthru=delta)
        check(f"apply_anc clamp delta={delta}",
              h.call_record("anc_delta_apply_anc_record", 100, raw),
              ref.apply_anc(100, raw))
        check(f"apply_passthru clamp delta={delta}",
              h.call_record("anc_delta_apply_passthru_record", 100, raw),
              ref.apply_passthru(100, raw))
        assert ref.apply_anc(100, raw) == 100 + want_anc
        assert ref.apply_passthru(100, raw) == 100 + want_pt

    # --- step handling: 1 centi-dB (0.01 dB) applies exactly ---
    raw = enc(slot=0, anc=1, passthru=-1)
    check("step 0.01dB anc", h.call_record("anc_delta_apply_anc_record", 0, raw), 1)
    check("step 0.01dB passthru",
          h.call_record("anc_delta_apply_passthru_record", 0, raw), -1)

    # --- ANC vs PassThru selection ---
    raw = enc(slot=0, anc=150, passthru=-250)
    check("selection anc", h.call_record("anc_delta_apply_anc_record", 0, raw), 150)
    check("selection passthru",
          h.call_record("anc_delta_apply_passthru_record", 0, raw), -250)

    # --- rejections: identity on both entries ---
    bad_cksum = bytearray(enc(slot=0, anc=100)); bad_cksum[8] ^= 0xFF
    cases = {
        "bad checksum": bytes(bad_cksum),
        "bad magic": enc(slot=0, anc=100, magic=b"XX"),
        "bad layout version": enc(slot=0, anc=100, layout=2),
        "stale content version": enc(slot=0, anc=100, content=2),
        "slot out of range": enc(slot=9, anc=100),
        "reserved flag bits": enc(slot=0, anc=100, flags_extra=0x02),
        "reserved byte 7": enc(slot=0, anc=100, reserved7=1),
        "reserved bytes 12..13": enc(slot=0, anc=100, reserved12=1),
        "disabled record": enc(slot=0, anc=100, enabled=False),
    }
    for name, raw in cases.items():
        check(f"identity on {name} (anc)",
              h.call_record("anc_delta_apply_anc_record", 77, raw), 77)
        check(f"identity on {name} (passthru)",
              h.call_record("anc_delta_apply_passthru_record", 77, raw), 77)

    # --- absent record = identity ---
    check("absent record (null buf)",
          h.call_record("anc_delta_apply_anc_record", 77, None), 77)
    check("short record",
          h.call_record("anc_delta_apply_anc_record", 77, enc(slot=0, anc=100)[:12]), 77)

    # --- seal byte round-trip (PA-13) ---
    for seal in (0, 1, 0xAB, 0xFF):
        raw = enc(slot=0, seal=seal, anc=10)
        h.uc.mem_write(BUF, raw)
        check(f"seal byte round-trip {seal:#x}",
              h.s32(h.call("anc_delta_seal_model_version", BUF, len(raw))), seal)
    check("seal byte on invalid record",
          h.s32(h.call("anc_delta_seal_model_version", BUF, 3)), -1)

    # --- parse entry: fields + rejection ---
    raw = enc(slot=2, seal=9, anc=-125, passthru=250)
    h.uc.mem_write(BUF, raw)
    rc = h.call("anc_delta_parse", BUF, len(raw), OUT)
    check("parse valid rc", rc, 1)
    out = h.uc.mem_read(OUT, 8)
    check("parse out slot/seal/flags", list(out[:3]), [2, 9, 1])
    anc_v = int.from_bytes(out[4:6], "little", signed=True)
    pt_v = int.from_bytes(out[6:8], "little", signed=True)
    # AncDeltaRecord: slot u8, seal u8, flags u8, pad u8, anc i16, pt i16
    check("parse out anc", anc_v, -125)
    check("parse out passthru", pt_v, 250)
    h.uc.mem_write(BUF, bytes(bad_cksum))
    check("parse bad checksum rc", h.call("anc_delta_parse", BUF, 16, OUT), 0)
    check("parse null rc", h.call("anc_delta_parse", 0, 16, OUT), 0)

    # --- firmware entry (fw_nvkey_read stubbed) ---
    def adjust(stock, nvkeys):
        h.nvkeys = nvkeys
        return h.s32(h.call("anc_delta_adjust_anc", stock & 0xFFFFFFFF))

    check("adjust: no records = identity", adjust(50, {}), 50)
    check("adjust: slot0 enabled",
          adjust(50, {0xFC23: enc(slot=0, anc=100)}), 150)
    check("adjust: slot2 wins when 0/1 absent",
          adjust(50, {0xFC25: enc(slot=2, anc=-50)}), 0)
    check("adjust: slot-id mismatch skipped",
          adjust(50, {0xFC23: enc(slot=1, anc=100)}), 50)
    check("adjust: disabled slot0, enabled slot1 applies",
          adjust(50, {0xFC23: enc(slot=0, anc=100, enabled=False),
                      0xFC24: enc(slot=1, anc=25)}), 75)
    check("adjust: bad checksum = identity",
          adjust(50, {0xFC23: bytes(bad_cksum)}), 50)
    check("adjust: clamp at cap",
          adjust(50, {0xFC23: enc(slot=0, anc=999)}), 350)
    for stock, nv in [(50, {}), (50, {0xFC23: enc(slot=0, anc=100)})]:
        check(f"adjust matches reference (stock={stock}, {len(nv)} keys)",
              adjust(stock, nv), ref.adjust_anc(stock, nv))

    print(f"checks: {PASS} passed, {FAIL} failed")
    if FAIL:
        print("RESULT: FAILURES PRESENT")
        return 1
    print("RESULT: all checks passed")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
