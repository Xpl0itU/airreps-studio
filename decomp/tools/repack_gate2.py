#!/usr/bin/env python3
"""Gate R for the M3 segment build (Task W): repackage the Gate-2
whole-segment CM4 build into a complete FOTA package through the
oracle packer machinery (decomp/tools/verify_ultra_oracle.py), and
verify it end to end.

This is a VERIFICATION harness, not a build path (Task AD): the CM4
segment it packages is the source build of record
(build/segment/<model>-ultra150/segment.bin — its report must show
gate2_pass). NVDM/ROFS assembly from source is plan M4 and does not
exist yet, so — solely to reproduce the shipped slices this harness
verifies against — it borrows the oracle's NVDM name/version port
and ROFS port (assets from the shipped ULTRA v1.5.0 package). No
shipped or deployed package is produced by this file.

Construction: unpack the verified stock CC package, replace the CM4
segment slice with the Gate-2 segment build, apply the oracle's
NVDM name/version port and ROFS port, and pack with the stock
header. DSP0 is carried from stock (= ULTRA's; byte-identical
in the catalogue).

Verification (all asserted, any failure exits non-zero):
  * pack/unpack round-trip is exact, and unpack() itself asserts the
    header SHA-256 and the per-segment mover SHA-256s;
  * the repacked raw's CM4 slice is byte-identical to the Gate-2
    segment build;
  * DSP0 / NVDM / ROFS slices are byte-identical to the shipped
    ULTRA v1.5.0 package's slices.

The output package is a local corpus artifact only; nothing is
flashed (standing safety rule).

Usage (FOTA keys via the environment, as the oracle):
  set -a; . ./fota-keys.env; set +a
  python3 decomp/tools/repack_gate2.py --model 865
  python3 decomp/tools/repack_gate2.py --model 705
"""
import argparse
import hashlib
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent
WORK = DECOMP.parent
CORPUS = Path.home() / "workspace/airreps/firmware"
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(WORK / "scripts"))
import verify_ultra_oracle as bu  # noqa: E402

STOCK_PKG = {"865": "V310.1.865.10_fota.bin",
             "705": "V310.1.705.59_fota.bin"}
SHIPPED_PKG = {"865": "V310.1.865.10_ultra_v150_fota.bin",
               "705": "V310.1.705.59_ultra_v150_fota.bin"}
SEG_NAMES = ["DSP0", "CM4", "NVDM", "ROFS"]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--model", choices=["865", "705"], required=True)
    args = ap.parse_args()
    model = args.model
    cfg = bu.MODELS[model]
    bounds = cfg["bounds"]
    stock_tag = cfg["stock_tag"]
    version_tag = stock_tag + b".ULTRA.v1.5.0"

    seg_dir = DECOMP / "build" / "segment" / f"{model}-ultra150"
    report = json.loads((seg_dir / "report.json").read_text())
    if not (report.get("gate2") or {}).get("gate2_pass"):
        raise SystemExit("Gate-2 segment build did not pass; "
                         "refusing to repackage")
    segment = (seg_dir / "segment.bin").read_bytes()
    assert len(segment) == bounds[2] - bounds[1]

    kv = bu.key_iv()
    stock_pkg = (CORPUS / STOCK_PKG[model]).read_bytes()
    if bu.digest(stock_pkg).hex() != cfg["stock_sha"]:
        raise SystemExit("input is not the verified stock package")
    shipped_raw = bu.unpack((CORPUS / SHIPPED_PKG[model]).read_bytes(),
                            kv, bounds)

    raw = bytearray(bu.unpack(stock_pkg, kv, bounds))
    raw[bounds[1]:bounds[2]] = segment
    bu.patch_nvdm(raw, bounds, do_name=True, do_version=True,
                  new_name=b"AirPods Pro", new_version=version_tag,
                  stock_tag=stock_tag)
    bu.patch_rofs(raw, bounds, shipped_raw, bounds)
    raw = bytes(raw)

    package = bu.pack(stock_pkg[:0x1000], raw, kv, bounds, version_tag)
    if bu.unpack(package, kv, bounds) != raw:
        raise SystemExit("pack/unpack round-trip mismatch")

    out_dir = seg_dir / "repack"
    out_dir.mkdir(exist_ok=True)
    out_pkg = out_dir / f"V310.1.{model}.{_suffix(model)}" \
        "_ultra150_segbuild_fota.bin"
    out_pkg.write_bytes(package)
    (out_dir / "unpacked.raw").write_bytes(raw)

    checks = {}
    for i, name in enumerate(SEG_NAMES):
        s, e = bounds[i], bounds[i + 1]
        if name == "CM4":
            checks[name] = raw[s:e] == segment
        else:
            checks[name] = raw[s:e] == shipped_raw[s:e]
    result = {
        "model": f"S{model}",
        "package": str(out_pkg),
        "package_sha256": hashlib.sha256(package).hexdigest(),
        "package_bytes": len(package),
        "version_tag": version_tag.decode(),
        "cm4_is_gate2_segment": checks["CM4"],
        "dsp0_matches_shipped_v150": checks["DSP0"],
        "nvdm_matches_shipped_v150": checks["NVDM"],
        "rofs_matches_shipped_v150": checks["ROFS"],
        "header_and_mover_sha_verified_by_unpack": True,
        "pack_unpack_roundtrip_exact": True,
    }
    (out_dir / "repack-report.json").write_text(json.dumps(result,
                                                           indent=1))
    print(json.dumps(result, indent=1))
    return 0 if all(checks.values()) else 1


def _suffix(model):
    return "10" if model == "865" else "59"


if __name__ == "__main__":
    raise SystemExit(main())
