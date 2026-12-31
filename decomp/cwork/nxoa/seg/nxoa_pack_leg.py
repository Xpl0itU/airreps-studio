#!/usr/bin/env python3
"""NXOA-SEG leg 6 pack round-trip, re-derived from OA's
tier2-probe/boot_leg.py method (pack half only; boot is the
BOOT shard's). Uses MY rebuilt segment-probe.bin. Asserts
fota_pack.unpack(pkg, extended bounds) == raw."""
import json
import os
import struct
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent.parent
sys.path.insert(0, str(DECOMP / "tools"))
# keys: source work/fota-keys.env into env if not already set
envf = Path.home() / "workspace" / "airreps" / "work" / "fota-keys.env"
if envf.exists() and "FOTA_KEY_HEX" not in os.environ:
    for line in envf.read_text().splitlines():
        line = line.strip()
        if line.startswith("export "):
            line = line[len("export "):]
        if "=" in line and not line.startswith("#"):
            k, v = line.split("=", 1)
            os.environ[k.strip()] = v.strip().strip('"').strip("'")
import fota_pack as fp  # noqa: E402

EXT = 132
CORPUS = Path.home() / "workspace" / "airreps" / "firmware"
cfg = fp.MODELS["865"]
bounds = cfg["bounds"]
ext_bounds = (bounds[0], bounds[1], bounds[2] + EXT,
              bounds[3] + EXT, bounds[4] + EXT)
kv = fp.key_iv()
stock_pkg = (CORPUS / cfg["stock_pkg"]).read_bytes()
assert fp.digest(stock_pkg).hex() == cfg["stock_sha"]
stock_raw = fp.unpack(stock_pkg, kv, bounds)
seg = (HERE / "segment-probe.bin").read_bytes()
assert len(seg) == 0x19D000 + EXT
raw = stock_raw[:bounds[1]] + seg + stock_raw[bounds[2]:]
hdr = bytearray(stock_pkg[:0x1000])
tlv_type, tlv_len, count = struct.unpack_from("<HHI", hdr, 0x12E)
assert (tlv_type, tlv_len, count) == (0x0012, 0x34, 4)
entries = [list(struct.unpack_from("<III", hdr, 0x136 + 12 * i))
           for i in range(4)]
before = [list(e) for e in entries]
entries[1][1] += EXT
entries[2][0] += EXT
entries[3][0] += EXT
for i, e in enumerate(entries):
    struct.pack_into("<III", hdr, 0x136 + 12 * i, *e)
pkg = fp.pack(bytes(hdr), raw, kv, ext_bounds, cfg["stock_tag"])
rt = fp.unpack(pkg, kv, ext_bounds) == raw
out = {"ext": EXT,
       "ext_bounds": [hex(b) for b in ext_bounds],
       "stock_bounds": [hex(b) for b in bounds],
       "raw_len_stock": len(stock_raw), "raw_len_probe": len(raw),
       "mover_table_before": before, "mover_table_after": entries,
       "roundtrip_unpack_equals_raw": rt,
       "pkg_equals_oa_probe_fota": pkg == (
           DECOMP / "cwork" / "oa" / "tier2-probe" /
           "probe-fota.bin").read_bytes(),
       "raw_equals_oa_probe_raw": raw == (
           DECOMP / "cwork" / "oa" / "tier2-probe" /
           "probe-raw.bin").read_bytes()}
(HERE / "nxoa-pack-leg.json").write_text(json.dumps(out, indent=1))
print(json.dumps(out, indent=1))
