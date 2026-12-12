#!/usr/bin/env python3
"""Extract the candidate DSP0 firmware segment (FOTA mover segment 0) from
unpacked AB157x images in ~/workspace/airreps/firmware/.

Rationale (see docs/dsp-firmware-map.md): segment 0 contains no ARM Thumb
code, decodes as Xtensa throughout, and carries the DSP0 build's own rodata
(dsp0_headset_ref_design syscalls, dspfw anc_control). The community builder
scripts historically labelled this region "bootloader"; the byte evidence
says it is the DSP0 (Cadence HiFi Mini) firmware image.

Usage: python3 extract_dsp.py [firmware_dir] [out_dir]
Writes dsp0_<model>_<version>.bin files + dsp_segments_manifest.json.
"""
import hashlib, json, os, sys

SEG0_LEN = 0xA8000          # mover[0] length, identical across AB157x corpus
FLASH_DST = 0x14000         # mover[0] destination in flash
JOBS = [
    ("unpacked_V310.1.865.10_fota.bin.raw",        "s865", "V310.1.865.10.CC"),
    ("unpacked_V310.1.865.10_ultra_fota.bin.raw",  "s865", "V310.1.865.10.ULTRA"),
    ("unpacked_V310.1.705.59_fota.bin.raw",        "s705", "V310.1.705.59.CC"),
    ("unpacked_V310.1.605.27_host-stock_fota.bin.raw", "s605", "V310.1.605.27.CC"),
]

def main():
    fw_dir = sys.argv[1] if len(sys.argv) > 1 else os.path.expanduser("~/workspace/airreps/firmware")
    out_dir = sys.argv[2] if len(sys.argv) > 2 else fw_dir
    manifest = []
    for fname, model, ver in JOBS:
        path = os.path.join(fw_dir, fname)
        if not os.path.exists(path):
            print(f"skip (missing): {fname}"); continue
        raw = open(path, "rb").read()
        seg = raw[:SEG0_LEN]
        out_name = f"dsp0_{model}_{ver}.bin"
        with open(os.path.join(out_dir, out_name), "wb") as f:
            f.write(seg)
        manifest.append({
            "model": model, "firmware_version": ver, "source_image": fname,
            "segment_index": 0, "unpacked_offset": 0, "flash_dst": FLASH_DST,
            "length": len(seg), "sha256": hashlib.sha256(seg).hexdigest(),
            "identity": "candidate DSP0 (HiFi Mini) firmware image - see docs/dsp-firmware-map.md",
        })
        print(f"{out_name}: {len(seg)} bytes sha256={manifest[-1]['sha256'][:16]}...")
    with open(os.path.join(out_dir, "dsp_segments_manifest.json"), "w") as f:
        json.dump(manifest, f, indent=2)
    print("manifest written:", os.path.join(out_dir, "dsp_segments_manifest.json"))

if __name__ == "__main__":
    main()
