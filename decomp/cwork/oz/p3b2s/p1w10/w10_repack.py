#!/usr/bin/env python3
"""PR-P1-W9: pack the v10 candidate. pack_w7.py generalised to the
v10 tag. One named deviation from pack_w7: the v10 tag is 24 B vs
the v5 base tag's 23 B, so the naive same-length FC06 byte replace
cannot run; the FC06 sector is instead rebuilt with the builder's
own method (nvdm_assemble sector repack: offsets, size field and
record checksum recomputed, trailing 0xFF) scoped to the single
sector holding FC06. Tag budget check: 24 + NUL = 25 <= 28
(nvdm-defaults max_tag_bytes_incl_nul). Everything else verbatim
from pack_w7 (same v5 base package, mover-table rewrite, extended
bounds, round-trip unpack == raw asserted)."""
import hashlib
import json
import struct
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent.parent
DECOMP = HERE.parent.parent.parent
sys.path.insert(0, str(DECOMP / "tools"))
import fota_pack as fp  # noqa: E402
import nvdm_assemble as nv  # noqa: E402

TAG = b"V310.1.865.10.CUSTOM.v10"
OLD_TAG = b"V310.1.865.10.CUSTOM.v5"
SEG = HERE / "segment-w9.bin"
PKG_BASE = Path("/home/hatch/workspace/airreps/fork-rewrite/"
                "public/firmware/custom/"
                "V310.1.865.10_custom_fota.bin")
PKG_OUT = HERE / "p1w10" / "V310.1.865.10_custom_fota_v10-rebuilt.bin"
assert len(TAG) + 1 <= 28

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
assert base_sha == "2bf34988bfe18fe7eb3493b12a6f743690f71e137e62f1e88da06ed856df46ee", base_sha
raw_base = fp.unpack(base_pkg, kv, bounds)
assert raw_base[bounds[1]:bounds[2]] != seg[:0x19D000]

raw = bytearray(raw_base[:bounds[1]] + seg + raw_base[bounds[2]:])
assert len(raw) == len(raw_base) + EXT
n = bytes(raw).count(OLD_TAG)
assert n == 1, n  # exactly the NVDM FC06 record in the raw image

# Rebuild the FC06 sector (builder's repack method, one sector).
fc06_sector = None
for sector in range(bounds[2] + EXT, bounds[3] + EXT, nv.SECTOR):
    pos = sector + 12
    parsed = []
    while pos < sector + nv.SECTOR and raw[pos] == nv.RECORD_MAGIC:
        hdr = bytearray(raw[pos:pos + 20])
        _, _, _, _, _, g_len, i_len, size, _, _, _, _ = \
            struct.unpack("<BBBBHBBHBBII", hdr)
        names = bytes(raw[pos + 20:pos + 20 + g_len + i_len])
        data_end = pos + 20 + g_len + i_len + size
        assert nv.record_checksum(bytes(raw[pos:data_end])) == \
            bytes(raw[data_end:data_end + 2])
        payload = bytes(raw[pos + 20 + g_len + i_len:data_end])
        if names == b"AB15\x00FC06\x00":
            assert payload == OLD_TAG, payload
            payload = TAG
            fc06_sector = sector
        parsed.append((hdr, names, payload))
        pos = data_end + 2
    if fc06_sector == sector:
        rebuilt = bytearray(b"\xff" * nv.SECTOR)
        rebuilt[:12] = raw[sector:sector + 12]
        cursor = 12
        for hdr, names, payload in parsed:
            hdr[1] = (sector - (bounds[2] + EXT)) // nv.SECTOR
            struct.pack_into("<H", hdr, 4, cursor - 12)
            struct.pack_into("<H", hdr, 8, len(payload))
            rec = bytes(hdr) + names + payload
            end = cursor + len(rec) + 2
            assert end <= nv.SECTOR, "FC06 sector overflow"
            rebuilt[cursor:end] = rec + nv.record_checksum(rec)
            cursor = end
        raw[sector:sector + nv.SECTOR] = rebuilt
        break
assert fc06_sector is not None
raw = bytes(raw)
assert raw.count(TAG) == 1 and raw.count(OLD_TAG) == 0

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
(HERE / "p1w10/raw-w10-rebuilt.bin").write_bytes(raw)
(HERE / "p1w10/pack-leg-w10-rebuild.json").write_text(json.dumps({
    "ext": EXT,
    "ext_bounds": [hex(b) for b in ext_bounds],
    "stock_bounds": [hex(b) for b in bounds],
    "base_pkg": str(PKG_BASE),
    "base_pkg_sha256": base_sha, "base_pkg_bytes": len(base_pkg),
    "raw_len_base": len(raw_base), "raw_len_v10": len(raw),
    "segment_ext_sha256": hashlib.sha256(seg).hexdigest(),
    "segment_ext_len": len(seg),
    "fc06_tag_replacements": n,
    "fc06_sector_repack": hex(fc06_sector),
    "mover_table_before": before, "mover_table_after": entries,
    "v10_pkg_sha256": hashlib.sha256(pkg).hexdigest(),
    "v10_pkg_bytes": len(pkg),
    "roundtrip_unpack_equals_raw": True,
}, indent=1))
print("PKG", PKG_OUT.name, hashlib.sha256(pkg).hexdigest(), len(pkg))
print("SEG", hashlib.sha256(seg).hexdigest(), len(seg))
