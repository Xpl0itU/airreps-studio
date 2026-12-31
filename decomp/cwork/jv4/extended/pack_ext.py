#!/usr/bin/env python3
"""Task JV4 Phase 5: pack artefact B (extended variant of v7).

OA tier2-probe boot_leg.py pattern, applied to artefact A
instead of stock: insert the extended segment (segment-ext.bin,
0x19D000 + 132) into artefact A's raw image at the CM4 raw
slot (later segments shift by EXT), rewrite TLV 0x0012 in the
header copy handed to fota_pack.pack() (CM4 mover length
0x19D000 -> 0x19D084; NVDM and ROFS srcOffset += EXT;
dstAddresses unchanged), pack under the extended bounds with
A's version tag. Round-trip unpack(pkg, ext bounds) == raw
asserted. A's package file is only read, never written.

Requires FOTA_KEY_HEX / FOTA_IV_HEX in the environment
(source work/fota-keys.env; values never printed).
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

EXT = 132
TAG = b"V310.1.865.10.CUSTOM.v7"
PKG_A = ROOT / "public/firmware/custom/V310.1.865.10_custom_fota.bin"
PKG_B = HERE / "V310.1.865.10_custom_fota_v7-extended.bin"

cfg = fp.MODELS["865"]
bounds = cfg["bounds"]
ext_bounds = (bounds[0], bounds[1], bounds[2] + EXT,
              bounds[3] + EXT, bounds[4] + EXT)
kv = fp.key_iv()

a_pkg = PKG_A.read_bytes()
a_sha = hashlib.sha256(a_pkg).hexdigest()
assert a_sha == "ceb2786692f056dfa6b84ff805bac95475301c494d770c692ce9770e2652c471", a_sha
a_raw = fp.unpack(a_pkg, kv, bounds)

seg = (HERE / "segment-ext.bin").read_bytes()
assert len(seg) == 0x19D000 + EXT, hex(len(seg))
raw = a_raw[:bounds[1]] + seg + a_raw[bounds[2]:]
assert len(raw) == len(a_raw) + EXT

hdr = bytearray(a_pkg[:0x1000])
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
PKG_B.write_bytes(pkg)
(HERE / "raw-ext.bin").write_bytes(raw)
(HERE / "pack-leg.json").write_text(json.dumps({
    "ext": EXT,
    "ext_bounds": [hex(b) for b in ext_bounds],
    "stock_bounds": [hex(b) for b in bounds],
    "a_pkg_sha256": a_sha, "a_pkg_bytes": len(a_pkg),
    "raw_len_a": len(a_raw), "raw_len_b": len(raw),
    "segment_ext_sha256": hashlib.sha256(seg).hexdigest(),
    "segment_ext_len": len(seg),
    "mover_table_before": before, "mover_table_after": entries,
    "b_pkg_sha256": hashlib.sha256(pkg).hexdigest(),
    "b_pkg_bytes": len(pkg),
    "roundtrip_unpack_equals_raw": True,
}, indent=1))
print("pack ok: raw", len(a_raw), "->", len(raw),
      "pkg B", len(pkg), hashlib.sha256(pkg).hexdigest())
