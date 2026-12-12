#!/usr/bin/env python3
"""Self-test for the dsp_emu scaffold.

Runs against a synthetic fixture (no firmware file needed), and against
the real extracted DSP0 image if it is present in the firmware corpus.

Usage: python3 -m dsp_emu.selftest [path_to_dsp0.bin]
"""
import os
import struct
import sys

sys.path.insert(0, os.path.join(os.path.dirname(__file__), ".."))

from dsp_emu import DspImage, XtensaHiFiCore, UnimplementedExecution
from dsp_emu import memory_map


def fixture() -> bytes:
    data = bytearray(memory_map.IMAGE_LENGTH)
    # corpus preamble (32 bytes, incl. word0=6): identical in all images
    data[0:32] = bytes.fromhex(
        "060000000c0000e41300a01300a1133020000c0000d11300d21300d31300d413"
    )
    struct.pack_into("<I", data, 0x48, 0x15)
    struct.pack_into("<I", data, 0x50, 0x04540FF0)
    struct.pack_into("<I", data, 0x5C, 0x04691E70)
    return bytes(data)


def check(img: DspImage, label: str):
    s = img.summary()
    assert img.word0 == 6, s
    assert img.header_count_word == 0x15, s
    assert 0x04540FF0 in img.header_dsp_addresses, s
    assert memory_map.region_for(0x04540FF0) is not None
    print(f"[{label}] loader OK: sha256={s['sha256'][:16]}... "
          f"dsp_addrs={s['header_dsp_addresses']}")


def main():
    check(DspImage(fixture(), source="<fixture>"), "fixture")
    path = sys.argv[1] if len(sys.argv) > 1 else os.path.expanduser(
        "~/workspace/airreps/firmware/dsp0_s865_V310.1.865.10.CC.bin")
    if os.path.exists(path):
        from dsp_emu import load_dsp_image
        check(load_dsp_image(path), "real image")
    else:
        print(f"[real image] skipped (not found: {path})")
    core = XtensaHiFiCore()
    core.reset()
    try:
        core.step()
        raise AssertionError("step() must raise UnimplementedExecution")
    except UnimplementedExecution:
        print("[core] step() raises UnimplementedExecution as documented")
    print("selftest PASSED")


if __name__ == "__main__":
    main()
