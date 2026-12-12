#!/usr/bin/env python3
"""Semantic (not byte) verification of decomp/src/nvdm/nvdm_cksum.c.

Compiles the candidate C for the HOST, then runs it over every NVDM
record in the real S865 image, chaining the three record sections
exactly as the firmware caller does, and compares the resulting pair
against (a) the checksum stored in the image and (b) the independent
Python ground truth from scripts/build_ultra_launch.py: checksum().

This proves the reimplementation is functionally identical to the
firmware routine even where its bytes (compiled with GCC instead of
the original ARM Compiler) differ.
"""
import ctypes
import struct
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent
IMAGE = Path.home() / "workspace/airreps/firmware/unpacked_V310.1.865.10_fota.bin.raw"
NVDM_START, ROFS_START = 0x245000, 0x265000


def py_checksum(record: bytes) -> bytes:
    """Ground truth, copied from scripts/build_ultra_launch.py."""
    names_end = 20 + record[6] + record[7]
    sections = (record[1:20], record[20:names_end], record[names_end:])
    return bytes(sum(sum(b[k::2]) for b in sections) % 256 for k in (0, 1))


def main() -> int:
    lib_path = DECOMP / "build" / "libnvdm_cksum_host.so"
    (DECOMP / "build").mkdir(exist_ok=True)
    subprocess.run(["cc", "-shared", "-fPIC", "-O2",
                    str(DECOMP / "src" / "nvdm" / "nvdm_cksum.c"), "-o", str(lib_path)],
                   check=True)
    lib = ctypes.CDLL(str(lib_path))
    lib.nvdm_cksum_section.restype = ctypes.c_uint16
    lib.nvdm_cksum_section.argtypes = [ctypes.c_uint16, ctypes.c_char_p, ctypes.c_int]

    def c_checksum(record: bytes) -> bytes:
        names_end = 20 + record[6] + record[7]
        sections = (record[1:20], record[20:names_end], record[names_end:])
        acc = 0
        for sec in sections:
            acc = lib.nvdm_cksum_section(acc, sec, len(sec))
        return bytes((acc & 0xFF, acc >> 8))

    raw = IMAGE.read_bytes()
    checked = bad = 0
    for sector in range(NVDM_START, ROFS_START, 4096):
        assert raw[sector:sector + 4] == b"NVDM", f"bad sector at {sector:#x}"
        pos = sector + 12
        while pos < sector + 4096 and raw[pos] == 0xFC:
            hdr = raw[pos:pos + 20]
            _, _, _, _, _, g_len, i_len, size, _, _, _, _ = struct.unpack(
                "<BBBBHBBHBBII", hdr)
            data_end = pos + 20 + g_len + i_len + size
            record = raw[pos:data_end]
            stored = raw[data_end:data_end + 2]
            checked += 1
            if c_checksum(record) != stored or py_checksum(record) != stored:
                bad += 1
                print(f"MISMATCH at {pos:#x}: C={c_checksum(record).hex()} "
                      f"py={py_checksum(record).hex()} stored={stored.hex()}")
            pos = data_end + 2
    print(f"NVDM records checked: {checked}, mismatches: {bad}")
    print("SEMANTIC MATCH" if bad == 0 and checked > 0 else "SEMANTIC FAILURE")
    return 0 if bad == 0 and checked > 0 else 1


if __name__ == "__main__":
    sys.exit(main())
