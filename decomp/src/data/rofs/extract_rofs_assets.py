#!/usr/bin/env python3
"""Extract the ULTRA ROFS asset set into this directory as native
build inputs, with a manifest.

The ULTRA delta's ROFS part (docs/ultra-delta-catalogue.md §6) is
exactly 16 file-content changes vs stock. In the patch layer those
contents are taken from a shipped ULTRA package at build time
(scripts/ultra/build_ultra.py --rofs-assets-from). In our native
system they are build inputs in the tree: this script extracts the
16 changed contents from the shipped ULTRA v1.5.0 packages (the
baseline generation) and writes manifest.json with sizes and
SHA-256 hashes.

Provenance notes (catalogue §6): the contents are identical in the
S865 and S705 packages (verified here); the MP3s under
public/chimes/ultra/ are Studio web assets and are NOT these bytes
(only the three Slide files coincide), so they are not used. The
v1.4.x-generation encodes differ for 14 of the files (the v1.4.2
chime-tail revision, catalogue §7); the baseline is v1.5.0, so the
v1.5.0 set is what is landed here.

Inputs are the shipped ULTRA v1.5.0 packages in the repo
(public/firmware/), unpacked with the project's proven tooling
(scripts/ultra/build_ultra.py; FOTA keys from the environment only,
the usual contract). NOTE: the corpus files named
unpacked_*_ultra_fota.bin.raw are the v1.4.x-era ULTRA, whose chime
encodes differ — they are deliberately NOT used here.
Nothing here touches hardware.
"""
import hashlib
import json
import os
import struct
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
WORK = HERE.parents[3]
sys.path.insert(0, str(WORK / "scripts" / "ultra"))
sys.path.insert(0, str(WORK / "scripts"))
import build_ultra as bu  # noqa: E402

BOUNDS = {model: cfg["bounds"] for model, cfg in bu.MODELS.items()}
PACKAGES = {
    "865": WORK / "public/firmware/V310.1.865.10_ultra_fota.bin",
    "705": WORK / "public/firmware/V310.1.705.59_ultra_fota.bin",
}
# The 16 content changes of catalogue §6: name -> stock size (None = added file)
CHANGED = {
    "YFY_NT_Connect_or_InEar.mp3": 4825,
    "YFY_NT_Disconnected.mp3": 5017,
    "Doorbell.mp3": 4557,
    "Failed.mp3": 2256,
    "YFY_NT_Low_Bat.mp3": 7417,
    "YFY_NT_Noise_Adaptive.mp3": 4825,
    "YFY_NT_Noise_Anc_Off.mp3": 5689,
    "YFY_NT_Noise_Anc_On.mp3": 4153,
    "YFY_NT_Noise_Trans.mp3": 4249,
    "mic-close-16kHz-16bit.mp3": 3264,
    "YFY_NT_Slide_Max.mp3": 1152,
    "YFY_NT_Slide_Min.mp3": 1056,
    "YFY_NT_Slide_Normal.mp3": 768,
    "YFY_NT_Slide_Up.mp3": None,
    "en-US.bin": 155,
    "zh-TW.bin": 113,
}


def rofs_entries(rofs: bytes):
    magic, _, _, count = struct.unpack_from("<4sIII", rofs, 0)
    assert magic == b"ROFS", "bad ROFS magic"
    out = {}
    for i in range(count):
        entry = rofs[16 + 72 * i:16 + 72 * (i + 1)]
        rid = struct.unpack_from("<H", entry, 0)[0]
        name = entry[4:36].split(b"\0")[0].decode()
        offset, size = struct.unpack_from("<II", entry, 40)
        out[name] = (rid, bytes(rofs[offset:offset + size]))
    return out


def main() -> int:
    kv = bu.key_iv()
    per_model = {}
    for model, bounds in BOUNDS.items():
        raw = bu.unpack(PACKAGES[model].read_bytes(), kv, bounds)
        per_model[model] = rofs_entries(raw[bounds[3]:bounds[4]])

    manifest = {
        "source": "shipped ULTRA v1.5.0 packages (S865 + S705), ROFS segment",
        "provenance": "extracted by extract_rofs_assets.py from the shipped "
                      "ULTRA v1.5.0 packages in public/firmware/ (unpacked "
                      "with the project's proven tooling); contents verified "
                      "identical across both models",
        "baseline_generation": "ULTRA v1.5.0 (the v1.4.x encodes differ for "
                               "14 files — catalogue §7)",
        "note": "public/chimes/ultra/ MP3s are Studio web assets, not these "
                "bytes (catalogue §6); do not substitute them",
        "files": [],
    }
    for name, stock_size in CHANGED.items():
        rid865, content = per_model["865"][name]
        rid705, content705 = per_model["705"][name]
        assert content == content705 and rid865 == rid705, \
            f"{name}: models disagree (rid {rid865:#x}/{rid705:#x})"
        (HERE / name).write_bytes(content)
        manifest["files"].append({
            "name": name,
            "rid": f"0x{rid865:04X}",
            "size": len(content),
            "stock_size": stock_size,
            "sha256": hashlib.sha256(content).hexdigest(),
            "change": "added" if stock_size is None else "replaced",
        })
        print(f"{name}: rid 0x{rid865:04X}, {len(content)} bytes, "
              f"{'added' if stock_size is None else f'stock {stock_size}'}")
    (HERE / "manifest.json").write_text(json.dumps(manifest, indent=1) + "\n")
    print(f"manifest.json written: {len(manifest['files'])} files")
    return 0


if __name__ == "__main__":
    sys.exit(main())
