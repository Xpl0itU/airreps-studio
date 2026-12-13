#!/usr/bin/env python3
"""FOTA package pack/unpack — the neutral format machinery.

This is the AB157x FOTA container code (header TLVs, AES-CBC +
LZMA payload, per-segment mover SHA-256s) with no firmware-content
knowledge in it: it packs and unpacks raw images, nothing more.
The custom firmware build (scripts/build_custom_firmware.py) uses
this module; the ULTRA verification oracle
(decomp/tools/verify_ultra_oracle.py) keeps its own copy for its
reference builds and is never imported by a build path.

Format facts (docs/firmware-analysis.md): the header SHA-256 at
offset 0 covers file[0x100:]; the payload descriptor at 0x106 is
[0x1000, fileSize - 0x1000]; the version tag lives in TLV 0x0013
at 0x112 (28 bytes, NUL-terminated, 0xFF-padded); the per-segment
SHA-256s sit at 0x16E (the TLV 0x0014 region hashes, stored with a
4-byte count prefix in the TLV stream — the mover table this
module reads/writes is the raw 4 x 32-byte block); the payload is
the LZMA1 stream (lc=3, lp=0, pb=2, dict 0x4000) of the raw image,
AES-CBC encrypted with the shared AB157x key/IV from the
environment (FOTA_KEY_HEX / FOTA_IV_HEX; values never printed).

MODELS carries only stock facts: segment bounds within the raw
image, the stock package SHA-256 (identity check for build
inputs) and the stock version tag.
"""
import hashlib
import lzma
import struct
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parents[1] / "scripts"))
import unpack_tb  # noqa: E402  (pure-Python AES + key handling)

CM4_FLASH_BASE = 0x081CA000  # flash address of CM4 segment start

MODELS = {
    "865": {
        "bounds": (0x000000, 0x0A8000, 0x245000, 0x265000, 0x297000),
        "stock_sha": "47e72be03d235be7607bf3ec632df9a8120a7c6a1815623709a33dbfcad44615",
        "stock_tag": b"V310.1.865.10",
        "stock_pkg": "V310.1.865.10_fota.bin",
    },
    "705": {
        "bounds": (0x000000, 0x0A8000, 0x23D000, 0x25D000, 0x28F000),
        "stock_sha": "0fcdac7dcb2796e792811268cc6e22719f26db4f516f4b474ae1f727161d30d9",
        "stock_tag": b"V310.1.705.59",
        "stock_pkg": "V310.1.705.59_fota.bin",
    },
    # S605 (AirPods 4 V3 TB, same AB1571AM): bounds proven by the
    # package's own TLV 0x0014 region SHA-256s in the census
    # (decomp/tools/census_s605.py); the DSP0 mover is longer
    # (0xBE000), which shifts every later bound.
    "605": {
        "bounds": (0x000000, 0x0BE000, 0x257000, 0x277000, 0x2A9000),
        "stock_sha": "a7f2fe024271b0df3f1f760646da9ad94a3ea207690155368405ba96432dc0d8",
        "stock_tag": b"V310.1.605.27",
        "stock_pkg": "V310.1.605.27_fota.bin",
    },
}
SEG_NAMES = ("DSP0", "CM4", "NVDM", "ROFS")


def require(ok, message):
    if not ok:
        raise ValueError(message)


def digest(data):
    return hashlib.sha256(data).digest()


def key_iv():
    kv = unpack_tb.key_from_env()
    require(kv is not None,
            "FOTA_KEY_HEX / FOTA_IV_HEX not set in environment")
    return kv


def mover_hashes(raw, bounds):
    return b"".join(digest(raw[a:b])
                    for a, b in zip(bounds, bounds[1:]))


def unpack(package, kv, bounds):
    """Decrypt + decompress a FOTA package to its raw image,
    asserting the header SHA-256 and the per-segment mover
    SHA-256s on the way."""
    require(digest(package[0x100:]) == package[:32],
            "Bad package header SHA-256")
    payload_off, payload_len = struct.unpack_from("<II", package, 0x106)
    require((payload_off, payload_len) == (0x1000, len(package) - 0x1000),
            "Bad payload size")
    payload = unpack_tb.aes_cbc_decrypt(kv[0], kv[1],
                                        package[payload_off:])
    raw = lzma.decompress(payload, format=lzma.FORMAT_ALONE)
    require(len(raw) == bounds[-1],
            f"Unexpected unpacked length {len(raw):#x}")
    require(mover_hashes(raw, bounds) == package[0x16E:0x1EE],
            "Mover SHA-256 mismatch")
    return raw


def pack(header, raw, kv, bounds, version_tag):
    """Inverse of unpack: compress + encrypt the raw image under
    the stock header block, writing our version tag (TLV 0x0013),
    the recomputed mover SHA-256s and the header SHA-256."""
    compressed = lzma.compress(
        raw, format=lzma.FORMAT_RAW,
        filters=[dict(id=lzma.FILTER_LZMA1, lc=3, lp=0, pb=2,
                      dict_size=0x4000)],
    )
    stream = struct.pack("<BIQ", 0x5D, 0x4000, len(raw)) + compressed
    body = unpack_tb.aes_cbc_encrypt(
        kv[0], kv[1], stream + b"\xff" * (-len(stream) % 256))
    hdr = bytearray(header)
    struct.pack_into("<II", hdr, 0x106, 0x1000, len(body))
    require(len(version_tag) + 1 <= 28,
            "Version tag too long for TLV 0x0013")
    hdr[0x112:0x12E] = (version_tag + b"\0").ljust(28, b"\xff")
    hdr[0x16E:0x1EE] = mover_hashes(raw, bounds)
    hdr[:32] = digest(hdr[0x100:] + body)
    return bytes(hdr) + body
