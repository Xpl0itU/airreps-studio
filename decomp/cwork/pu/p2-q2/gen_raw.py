#!/usr/bin/env python3
"""Regenerate the raws for the P2-Q2 trace runs without the FOTA keys.

The FOTA key file (gitignored fota-keys.env) is absent from every
worktree on this host in this session, so fota_pack.unpack() cannot
run. Equivalent route, self-verifying against the shipped packages'
own mover SHA-256 table (package[0x16E:0x1EE], no keys needed):

* stock raw: the corpus unpack, on disk.
* v8 raw, assembled exactly as scripts/build_custom_firmware.py
  build_model() assembles it, but with OZ's extended bounds and the
  v8 version tag (RESULTS-OZ-P3B2: FC06 = "V310.1.865.10.CUSTOM.v8"):
  stock segment 0 (DSP0) + the OZ build's CM4 segment output
  (oz-wt/decomp/build/segment/865-custom/segment.bin) +
  nvdm_assemble.assemble_nvdm() applied in place (OZ tree tools) +
  rofs_build.build_rofs() for the last segment.
* v7b raw: stock raw with the JV4 extended CM4 segment on disk
  (its other segments are stock — JV4 used stock bounds shifted by
  the same +0x84; verified the same way).

Every assembled raw is checked slice-by-slice against the shipped
package's mover hashes; a mismatch aborts. The emulator's loadImage
re-verifies the same hashes before boot.
"""
import hashlib
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
STOCK_RAW = Path("/home/hatch/workspace/airreps/firmware/unpacked_V310.1.865.10_fota.bin.raw")
SB = (0x0, 0xA8000, 0x245000, 0x265000, 0x297000)  # stock bounds
V8B = (0x0, 0xA8000, 0x2593E8, 0x2793E8, 0x2AB3E8)  # OZ extended bounds
V7BB = (0x0, 0xA8000, 0x245084, 0x265084, 0x297084)  # JV4 extended bounds


def mover_hashes(raw, bounds):
    return b"".join(hashlib.sha256(raw[a:b]).digest()
                    for a, b in zip(bounds, bounds[1:]))


def check(raw, bounds, pkg_path, label):
    pkg = Path(pkg_path).read_bytes()
    ok = mover_hashes(raw, bounds) == pkg[0x16E:0x1EE]
    print(label, "mover-hash check vs shipped package:", "PASS" if ok else "FAIL")
    if not ok:
        for i, (a, b) in enumerate(zip(bounds, bounds[1:])):
            h = hashlib.sha256(raw[a:b]).digest()
            print(f"  seg{i} {'OK' if h == pkg[0x16E + 32 * i:0x16E + 32 * (i + 1)] else 'MISMATCH'}")
        raise SystemExit(f"{label}: raw assembly does not match the shipped package")


def build_v8():
    sys.path.insert(0, "/home/hatch/workspace/airreps/oz-wt/decomp/tools")
    import nvdm_assemble as nv
    import rofs_build as rb
    stock = STOCK_RAW.read_bytes()
    seg1 = Path("/home/hatch/workspace/airreps/oz-wt/decomp/build/segment/865-custom/segment.bin").read_bytes()
    assert len(seg1) == V8B[2] - V8B[1]
    raw = bytearray(stock[:SB[1]] + seg1 + stock[SB[2]:SB[3]] + stock[SB[3]:SB[4]])
    assert len(raw) == V8B[-1], hex(len(raw))
    nv.assemble_nvdm(raw, V8B, b"V310.1.865.10.CUSTOM.v8", b"V310.1.865.10",
                     expected_records=320)
    rofs_segment, _inv = rb.build_rofs(stock, SB)  # reads the stock ROFS slice only
    raw[V8B[3]:V8B[4]] = rofs_segment
    raw = bytes(raw)
    check(raw, V8B, "/home/hatch/workspace/airreps/oz-wt/public/firmware/custom/V310.1.865.10_custom_fota.bin", "v8")
    (HERE / "v8.raw").write_bytes(raw)
    print("v8 cm4 sha256", hashlib.sha256(raw[V8B[1]:V8B[2]]).hexdigest())


def build_v7b():
    for p in list(sys.path):
        if "oz-wt" in p:
            sys.path.remove(p)
    sys.path.insert(0, "/home/hatch/workspace/airreps/jv4-wt/decomp/tools")
    import nvdm_assemble as nv2
    import rofs_build as rb2
    stock = STOCK_RAW.read_bytes()
    seg1 = Path("/home/hatch/workspace/airreps/jv4-wt/decomp/build/segment/865-custom/segment.bin").read_bytes()
    assert len(seg1) == V7BB[2] - V7BB[1], hex(len(seg1))
    raw = bytearray(stock[:SB[1]] + seg1 + stock[SB[2]:SB[3]] + stock[SB[3]:SB[4]])
    nv2.assemble_nvdm(raw, V7BB, b"V310.1.865.10.CUSTOM.v7", b"V310.1.865.10",
                      expected_records=320)
    rofs_segment, _inv = rb2.build_rofs(stock, SB)
    raw[V7BB[3]:V7BB[4]] = rofs_segment
    raw = bytes(raw)
    check(raw, V7BB, "/home/hatch/workspace/airreps/jv4-wt/decomp/cwork/jv4/extended/V310.1.865.10_custom_fota_v7-extended.bin", "v7b")
    (HERE / "v7b.raw").write_bytes(raw)
    print("v7b cm4 sha256", hashlib.sha256(raw[V7BB[1]:V7BB[2]]).hexdigest())


if __name__ == "__main__":
    stock = STOCK_RAW.read_bytes()
    (HERE / "stock.raw").write_bytes(stock)
    print("stock cm4 sha256", hashlib.sha256(stock[SB[1]:SB[2]]).hexdigest())
    build_v8()
    build_v7b()
