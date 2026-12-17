#!/usr/bin/env python3
"""verify_ek — Task EK/EO wrapper: verify_band retargeted per model.

Model selected by LADDER_MODEL env (default s705 = Task EK behaviour;
s605 = Task EO). Patches the S865 image globals in verify_band's own
module copies (cprobe, its private ae2_probe instance, gen_band path)
to the model image and FLASH_OF_RAW0 (s705 0x08122000, s605
0x0810C000 — segment base minus census raw_offset, verified against
the scatter_copy bytes at 0x081CA180), then delegates to
verify_band.main() with argv passthrough.

Usage: verify_ek.py --merged <json> --out <json>
                     [--dispositions <path>] [--addrs <json>]
Run with the decomp-tools venv python.
"""
import importlib.util
import os
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))

_FW = Path.home() / "workspace/airreps/firmware"
MODELS = {
    "s705": (_FW / "unpacked_V310.1.705.59_fota.bin.raw", 0x08122000),
    "s605": (_FW / "unpacked_V310.1.605.27_host-stock_fota.bin.raw",
             0x0810C000),
}
MODEL = os.environ.get("LADDER_MODEL", "s705")
IMAGE_PATH, FLASH = MODELS[MODEL]

_spec = importlib.util.spec_from_file_location("verify_band", HERE / "verify_band.py")
vb = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(vb)

import functools as _ft
vb.ae2._seeded_window = _ft.lru_cache(maxsize=48)(
    vb.ae2._seeded_window.__wrapped__)
vb.IMAGE = IMAGE_PATH
vb.gen_band.IMAGE = IMAGE_PATH
vb.cprobe.IMAGE = IMAGE_PATH
vb.ae2.IMAGE = IMAGE_PATH
vb.FLASH_OF_RAW0 = FLASH
vb.gen_band.FLASH_OF_RAW0 = FLASH
vb.cprobe.FLASH_OF_RAW0 = FLASH
vb.ae2.FLASH_OF_RAW0 = FLASH
vb.ae2.SYMBOL_OVERRIDES = {}
vb.ae2.SPAN_OVERRIDES = {}
vb.ae2.RETURNS_VALUE = {}

if __name__ == "__main__":
    vb.main()
