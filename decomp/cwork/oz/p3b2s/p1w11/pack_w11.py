#!/usr/bin/env python3
"""PR-P1-W11 (Step 5): build the v10+PB working package.

segment-w11 = the accepted v10 segment (segment-w9.bin, sha256
5e09b923...) with ONLY the two PB module binaries written at
their allocated extension caves (both regions verified 0xFF in
the v10 segment and outside the v10 change set before writing):
  teardown_log  0x8394000, 1016 B (span reserved 0x400)
  aacp_caps     0x8394400,  236 B (span reserved 0x100)
The accepted v10 package file is not touched; this writes a NEW
package. Packing is pack_w9.py verbatim with the tag changed to
V310.1.865.10.CUSTOM.v10pb (26 B + NUL = 27 <= 28 budget).
"""
import hashlib
import json
import struct
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
P3B2S = HERE.parent
DECOMP = HERE.parents[3]
sys.path.insert(0, str(DECOMP / "tools"))
import fota_pack as fp  # noqa: E402
import nvdm_assemble as nv  # noqa: E402

TAG = b"V310.1.865.10.CUSTOM.v10pb"
OLD_TAG = b"V310.1.865.10.CUSTOM.v5"
SEG9 = P3B2S / "segment-w9.bin"
SEG = HERE / "segment-w11.bin"
PKG_BASE = Path("/home/hatch/workspace/airreps/fork-rewrite/"
                "public/firmware/custom/"
                "V310.1.865.10_custom_fota.bin")
PKG_OUT = HERE / "V310.1.865.10_custom_fota_v10pb.bin"
assert len(TAG) + 1 <= 28

APP = 0x81CA000
meta = json.loads((HERE / "modules.json").read_text())
seg = bytearray(SEG9.read_bytes())
assert hashlib.sha256(bytes(seg)).hexdigest() == \
    "5e09b923bfbec8d0cea0ea75a5fc923b8921377434445db68aea4a467bfe028c"
placed = []
for name, mod, span in (("teardown_log", "teardown_module.bin", 0x400),
                        ("aacp_caps", "aacp_module.bin", 0x100)):
    base = int(meta[name]["base"], 16)
    data = (HERE / "modules" / mod).read_bytes()
    assert len(data) == meta[name]["bytes"]
    assert hashlib.sha256(data).hexdigest() == meta[name]["sha256"]
    off = base - APP
    assert set(seg[off:off + span]) == {0xFF}, name  # free cave
    seg[off:off + len(data)] = data
    placed.append({"module": name, "addr": hex(base),
                   "bytes": len(data), "span": span,
                   "sha256": meta[name]["sha256"]})
SEG.write_bytes(bytes(seg))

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

raw = bytearray(raw_base[:bounds[1]] + seg + raw_base[bounds[2]:])
assert len(raw) == len(raw_base) + EXT
n = bytes(raw).count(OLD_TAG)
assert n == 1, n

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
(HERE / "pack-leg-w11.json").write_text(json.dumps({
    "ext": EXT,
    "placed_modules": placed,
    "segment_w11_sha256": hashlib.sha256(seg).hexdigest(),
    "segment_w11_len": len(seg),
    "fc06_sector_repack": hex(fc06_sector),
    "mover_table_before": before, "mover_table_after": entries,
    "pkg_sha256": hashlib.sha256(pkg).hexdigest(),
    "pkg_bytes": len(pkg),
    "roundtrip_unpack_equals_raw": True,
}, indent=1))
print("PKG", PKG_OUT.name, hashlib.sha256(pkg).hexdigest(), len(pkg))
print("SEG", hashlib.sha256(seg).hexdigest(), len(seg))
