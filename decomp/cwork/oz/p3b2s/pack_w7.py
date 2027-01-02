#!/usr/bin/env python3
"""OZ P3-B2S: pack the rebuilt v8 candidate (JV4 pack_ext.py generalised).

Base components come from this branch's shipped v5 package
(public/firmware/custom/V310.1.865.10_custom_fota.bin): DSP0,
ROFS and the NVDM layout are the builder-audited v5 components;
the only component changes are the CM4 segment (replaced by the
v8 extended segment, inserted at the CM4 raw slot; later
segments shift by EXT) and the version tag (.CUSTOM.v5 ->
.CUSTOM.v8, same length) in TLV 0x0013 (written by fota_pack)
and in the NVDM FC06 record (byte-swapped in the raw image).
Header TLV 0x0012 mover table rewritten in the header copy
handed to fota_pack.pack(): CM4 mover length += EXT; NVDM and
ROFS srcOffsets += EXT; dstAddresses unchanged. Pack under the
extended bounds; round-trip unpack(pkg, ext bounds) == raw
asserted. The v5 package file is only read, never written.

Requires FOTA_KEY_HEX / FOTA_IV_HEX in the environment (source
the gitignored fota-keys.env; values never printed).
"""
import hashlib
import json
import struct
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent.parent
ROOT = DECOMP.parent
sys.path.insert(0, str(DECOMP / "tools"))
import fota_pack as fp  # noqa: E402

TAG = b"V310.1.865.10.CUSTOM.v9"
OLD_TAG = b"V310.1.865.10.CUSTOM.v5"
SEG = HERE / "segment-w7.bin"
# W7 deviation (named): oz-wt's public/ path now holds B2's
# v8 output (sha db039284...); the v5 base B2 packed from
# (sha 2bf34988...) survives at the fork-rewrite public path.
PKG_BASE = Path("/home/hatch/workspace/airreps/fork-rewrite/"
                "public/firmware/custom/"
                "V310.1.865.10_custom_fota.bin")
PKG_OUT = HERE / "V310.1.865.10_custom_fota_v9.bin"

cfg = fp.MODELS["865"]
bounds = cfg["bounds"]
seg = SEG.read_bytes()
EXT = len(seg) - 0x19D000
assert EXT > 0, EXT
ext_bounds = (bounds[0], bounds[1], bounds[2] + EXT,
              bounds[3] + EXT, bounds[4] + EXT)
kv = fp.key_iv()

base_pkg = PKG_BASE.read_bytes()
base_sha = hashlib.sha256(base_pkg).hexdigest()
raw_base = fp.unpack(base_pkg, kv, bounds)
assert raw_base[bounds[1]:bounds[2]] != seg[:0x19D000]

raw = raw_base[:bounds[1]] + seg + raw_base[bounds[2]:]
assert len(raw) == len(raw_base) + EXT
n = raw.count(OLD_TAG)
assert n == 1, n  # exactly the NVDM FC06 record in the raw image
# Locate the FC06 record in the base raw (valid checksums) and
# recompute its 2-byte record checksum after the tag swap —
# nvdm_assemble.record_checksum, the builder's own function.
sys.path.insert(0, str(DECOMP / "tools"))
import nvdm_assemble as nv  # noqa: E402
import struct as _struct  # noqa: E402
fc06 = None
for sector in range(bounds[2], bounds[3], nv.SECTOR):
    pos = sector + 12
    while pos < sector + nv.SECTOR and raw_base[pos] == nv.RECORD_MAGIC:
        hdr = raw_base[pos:pos + 20]
        _, _, _, _, _, g_len, i_len, size, _, _, _, _ = \
            _struct.unpack("<BBBBHBBHBBII", hdr)
        names = bytes(raw_base[pos + 20:pos + 20 + g_len + i_len])
        data_end = pos + 20 + g_len + i_len + size
        if names == b"AB15\x00FC06\x00":
            fc06 = (pos, data_end)
        pos = data_end + 2
assert fc06 is not None
raw = bytearray(raw.replace(OLD_TAG, TAG))
pos, data_end = fc06
shifted = pos + EXT  # NVDM sits after CM4 in the raw image
raw[shifted + (data_end - pos):shifted + (data_end - pos) + 2] = \
    nv.record_checksum(bytes(raw[shifted:shifted + (data_end - pos)]))
raw = bytes(raw)

hdr = bytearray(base_pkg[:0x1000])
tlv_type, tlv_len, count = struct.unpack_from("<HHI", hdr, 0x12E)
assert (tlv_type, tlv_len, count) == (0x0012, 0x34, 4), \
    (hex(tlv_type), hex(tlv_len), count)
entries = [list(struct.unpack_from("<III", hdr, 0x136 + 12 * i))
           for i in range(4)]
before = [list(e) for e in entries]
assert entries[1][1] == 0x19D000, entries[1]
entries[1][1] += EXT
entries[2][0] += EXT
entries[3][0] += EXT
for i, e in enumerate(entries):
    struct.pack_into("<III", hdr, 0x136 + 12 * i, *e)

pkg = fp.pack(bytes(hdr), raw, kv, ext_bounds, TAG)
assert fp.unpack(pkg, kv, ext_bounds) == raw
PKG_OUT.write_bytes(pkg)
(HERE / "raw-w7.bin").write_bytes(raw)
(HERE / "pack-leg-w7.json").write_text(json.dumps({
    "ext": EXT,
    "ext_bounds": [hex(b) for b in ext_bounds],
    "stock_bounds": [hex(b) for b in bounds],
    "base_pkg": str(PKG_BASE),
    "base_pkg_sha256": base_sha, "base_pkg_bytes": len(base_pkg),
    "raw_len_base": len(raw_base), "raw_len_v9": len(raw),
    "segment_ext_sha256": hashlib.sha256(seg).hexdigest(),
    "segment_ext_len": len(seg),
    "fc06_tag_replacements": n,
    "mover_table_before": before, "mover_table_after": entries,
    "v9_pkg_sha256": hashlib.sha256(pkg).hexdigest(),
    "v9_pkg_bytes": len(pkg),
    "roundtrip_unpack_equals_raw": True,
}, indent=1))
print("pack ok: raw", len(raw_base), "->", len(raw),
      "pkg v9", len(pkg), hashlib.sha256(pkg).hexdigest())
