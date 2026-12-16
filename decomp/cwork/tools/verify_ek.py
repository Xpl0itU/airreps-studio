#!/usr/bin/env python3
"""verify_ek — Task EK wrapper: verify_band retargeted to S705.

Patches the S865 image globals in verify_band's own module copies
(cprobe, its private ae2_probe instance, gen_band path) to the S705
image, then delegates to verify_band.main() with argv passthrough.
FLASH_OF_RAW0 is unchanged (0x08122000 for both images).

Usage: verify_ek.py --merged <json> --out <json>
                     [--dispositions <path>] [--addrs <json>]
Run with the decomp-tools venv python.
"""
import importlib.util
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))

S705_IMAGE = Path.home() / "workspace/airreps/firmware/unpacked_V310.1.705.59_fota.bin.raw"

_spec = importlib.util.spec_from_file_location("verify_band", HERE / "verify_band.py")
vb = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(vb)

import functools as _ft
vb.ae2._seeded_window = _ft.lru_cache(maxsize=48)(
    vb.ae2._seeded_window.__wrapped__)
vb.IMAGE = S705_IMAGE
vb.gen_band.IMAGE = S705_IMAGE
vb.cprobe.IMAGE = S705_IMAGE
vb.ae2.IMAGE = S705_IMAGE
vb.ae2.SYMBOL_OVERRIDES = {}
vb.ae2.SPAN_OVERRIDES = {}
vb.ae2.RETURNS_VALUE = {}

if __name__ == "__main__":
    vb.main()
