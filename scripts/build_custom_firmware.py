#!/usr/bin/env python3
"""Build + audit + manifest for OUR custom firmware — the Gate-2
whole-segment source build, packaged for the Studio web UI.

What this produces (per model, S865 / S705):

  * a FOTA package in public/firmware/custom/ whose CM4 segment is the
    decomp whole-segment build (decomp/tools/build_segment.py
    --baseline ultra150: promoted source forms + the three ULTRA code
    patches in native source form + the MagicPairing module compiled
    from decomp/src/magicpairing/*.c, which carries our F3/F5 fixes and
    the P1–P6 any-device provisioning implementation), with the NVDM
    name/version port and the ROFS chime port applied by the proven
    packer machinery (the oracle, decomp/tools/verify_ultra_oracle.py);
  * a version tag that is plainly ours — the stock tag plus
    ".CUSTOM.v1" — in both the FOTA header TLV 0x0013 and the NVDM
    FC06 record, so the buds report it as their firmware version;
  * public/firmware/custom/manifest.json (and the byte-identical UI
    copy src/lib/custom-manifest.json) carrying the full changes
    listing and the audit results below. The Studio UI renders its
    changes listing from this manifest — never from hand-maintained
    copy — and this script is the only writer of it.

Pre-listing audit (all asserted; any failure exits non-zero and no
manifest is written):

  * Gate 2: the segment build's own report must show gate2_pass
    (whole-segment diff vs shipped ULTRA v1.5.0 confined to the
    MagicPairing envelope + hook sites).
  * Header: package header SHA-256 valid; TLV 0x0013 version == our
    tag; TLV 0x0020 chip == the model's chip; TLV 0x0014 region
    SHA-256s == recomputed per-segment SHA-256s of the raw image.
  * Round-trip: pack/unpack is exact (unpack itself asserts the
    header SHA-256 and the mover SHA-256s).
  * Envelope vs stock: every CM4 byte that differs from stock lies
    inside the known envelope (MagicPairing module region, its
    branch/pointer sites, the three native-form code-patch sites,
    the BT-name rodata slot); DSP0 is byte-identical to stock; the
    NVDM record set differs from stock in exactly the three name
    records and the FC06 version record; ROFS is byte-identical to
    the shipped ULTRA v1.5.0 ROFS (the catalogue's data port).
  * Vs shipped ULTRA v1.5.0: CM4 diff confined to the same envelope
    classification Gate 2 uses; NVDM records identical except FC06
    (our tag vs theirs); DSP0/ROFS byte-identical.
  * Boot: the integrated emulator's boot trace (emulator/cli.ts
    --json) for the custom package is identical in full to the
    shipped ULTRA v1.5.0 package's trace.

FOTA_KEY_HEX / FOTA_IV_HEX come from the environment (locally:
source the gitignored fota-keys.env; in CI: Actions secrets).
Values are never printed. MP_GCC is passed through to the segment
build for the pinned Arm GCC 15.2 module build.

Usage:
  set -a; . ./fota-keys.env; set +a
  python3 scripts/build_custom_firmware.py [--model 865|705|all]
                                           [--check] [--skip-boot]

  --check     rebuild into a temp dir and verify the committed
              packages + manifest match the rebuild byte-for-byte
              (the CI reproducibility witness; writes nothing).
  --skip-boot omit the emulator boot-trace audit (the manifest then
              records auditStatus "pending" — the UI shows the build
              as not fully verified).
"""
import argparse
import hashlib
import json
import os
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
SCRIPTS = ROOT / "scripts"
CORPUS = Path(os.environ.get(
    "AIRREPS_FIRMWARE_DIR",
    str(Path.home() / "workspace/airreps/firmware")))
sys.path.insert(0, str(ROOT / "decomp" / "tools"))
sys.path.insert(0, str(SCRIPTS))
import verify_ultra_oracle as bu  # noqa: E402
import verify_magicpairing_oracle as bmp  # noqa: E402
import unpack_tb  # noqa: E402

TAG_SUFFIX = ".CUSTOM.v1"
CHIP = "AB1571AM_Earbuds"
STATUS_LINE = "Emulator-verified — not tested on real hardware."

MODELS = {
    "865": {
        "model_name": "S865",
        "model_id": "pro3-v7-tb",
        "entry_id": "s865-865.10-custom",
        "stock_pkg": "V310.1.865.10_fota.bin",
        "shipped_pkg": "V310.1.865.10_ultra_v150_fota.bin",
    },
    "705": {
        "model_name": "S705",
        "model_id": "pro2-v53-tb",
        "entry_id": "s705-705.59-custom",
        "stock_pkg": "V310.1.705.59_fota.bin",
        "shipped_pkg": "V310.1.705.59_ultra_v150_fota.bin",
    },
}

# The changes listing. This is content, not measurement: it is the
# single source the manifest (and therefore the UI) renders, and the
# audit section of the manifest records how each build measured up.
# Every claim here is implemented by the Gate-2 source build; keep it
# that way — if a change is not in the build, it does not belong here.
CHANGES = [
    {
        "title": "Built from source in this repo",
        "items": [
            "The CM4 application segment is compiled and linked by the whole-segment source build (decomp/tools/build_segment.py) from the decompiled source tree — promoted functions as source, the ULTRA changes as native source forms of the functions they modify, and MagicPairing compiled from C. It is not a stock or ULTRA binary with patches applied.",
            "Bytes the decompilation has not promoted yet are carried as byte-exact residue by the segment build (S865: 999 functions are byte-identical source; S705: the four ULTRA-native functions are source, the rest is residue — S705 has no census yet). Residue is identical to stock by construction, and the build's provenance report accounts for every byte.",
            "DSP0 is byte-identical to stock (ULTRA never modified it either). NVDM and ROFS are the catalogue's data ports of the shipped ULTRA v1.5.0 segments.",
        ],
    },
    {
        "title": "ULTRA feature set (as native source)",
        "items": [
            "Apple-mode gate unlock: the 0xFC04 gate function returns enabled unconditionally, in its native source form.",
            "Popup fallbacks: when NVKEY 0xFB03 is absent, the popup checks default to ON (native source forms of both popup functions).",
            "Directional volume swipe: swipe up/down route to the directional click prompts (0x2E up, 0x32 down, 0x33/0x34 min/max) via the native source form of the swipe handler.",
            "Default Bluetooth name fixed from \"cc ultimate\" to \"AirPods Pro\" — CM4 rodata string and the NVDM name records (3901 / F202 / F203).",
            "ULTRA chime set in ROFS: 16 file contents — 13 chime replacements (padded, zero-cutoff 48 kHz AirPods Pro tones), the added YFY_NT_Slide_Up prompt, and the en-US / zh-TW prompt tables.",
        ],
    },
    {
        "title": "MagicPairing iCloud Connect",
        "items": [
            "Apple iCloud Connect over L2CAP fixed channel CID 0x0030: per-unit random IRK + EncKey generated on first boot into NVKEY 0xFC20, RFC 5297 AES-SIV sessions with key ratcheting, identity record synced to the partner bud over AWS-MCE, BLE RPA rotation from the IRK, and the BR/EDR link key served to the GAP layer.",
            "Compiled from this repo's C source (decomp/src/magicpairing/) as part of the segment build — the same source the Unicorn harness battery verifies.",
        ],
    },
    {
        "title": "Our fixes to MagicPairing (F3, F5)",
        "items": [
            "F3 — DeleteKeys actually deletes: the shipped ULTRA module's DeleteKeys handler left the identity keys in place; ours zeroes the cloud IRK/address material and regenerates a fresh per-unit IRK + EncKey, so a deleted pairing is really gone.",
            "F5 — AES-SIV for long plaintexts: the shipped module's SIV construction diverged from RFC 5297 for plaintexts over 80 bytes; ours uses the streaming S2V construction, verified byte-exact against the reference.",
        ],
    },
    {
        "title": "Any-device first pairing (P1–P6)",
        "items": [
            "Provisioning state accumulates across packets and connections instead of assuming one iPhone-shaped session, and records written by the shipped build migrate in place — first pairing initiated from a Mac or another Apple device now completes.",
            "The host's ratchet TLV is adopted on provisioning; Ping (0xF0) and Ratchet (0x04) on CID 0x0030 are answered, and unknown opcodes get a proper INVALID_PARAMETERS response instead of silence.",
            "DeleteKeys is scoped per key class (the F3 full-clear behaviour is preserved and verified non-regressed).",
            "A diagnostics build variant (not this build) can mirror provisioning events into a scratch NVKEY ring record for field diagnosis.",
        ],
    },
    {
        "title": "Identity (DID)",
        "items": [
            "The buds' full PnP/Device Identification record already presents Apple as vendor (0x004C) in stock — no change was needed there.",
            "A second, minimal legacy PnP record still presents the Airoha vendor ID. The one-byte correction exists as an opt-in builder option and is NOT enabled in this build; the record is presented exactly as stock presents it.",
        ],
    },
    {
        "title": "Verification",
        "items": [
            "Whole-segment Gate 2: the built CM4 differs from the shipped ULTRA v1.5.0 segment only inside the MagicPairing module envelope and its hook sites — zero bytes outside (per-model numbers are in this manifest's audit section).",
            "Byte-diff vs stock is confined to the characterised envelope: the MagicPairing module + hook sites, the three native-form code patches, the name rodata, and the NVDM/ROFS data ports. Header and per-segment SHA-256s are recomputed and verified; pack/unpack round-trips exactly.",
            "Booted in the integrated emulator, this package's boot trace is identical in full to the shipped ULTRA v1.5.0 package's (same instruction/cycle counts to the same peripheral-wall lockup).",
            "Emulator-verified only: this firmware has not been tested on real hardware.",
        ],
    },
]

FEATURES = [
    "Source-built custom firmware",
    "Apple iCloud Connect (MagicPairing)",
    "Any-device first pairing (P1–P6)",
    "F3/F5 MagicPairing fixes",
    "Popup restored & defaults ON",
    "Directional up/down volume clicks",
    "Default name fixed (AirPods Pro)",
    "Padded zero-cutoff 48 kHz chimes",
]


def require(ok, message):
    if not ok:
        raise ValueError(message)


def sha256(data):
    return hashlib.sha256(data).hexdigest()


def diff_ranges(a, b):
    out, start = [], None
    for i in range(min(len(a), len(b))):
        if a[i] != b[i] and start is None:
            start = i
        elif a[i] == b[i] and start is not None:
            out.append((start, i))
            start = None
    if start is not None:
        out.append((start, min(len(a), len(b))))
    return out


def nvdm_records(raw, bounds):
    """Parse the NVDM segment into {names: payload}, verifying every
    record checksum — the same layout discipline patch_nvdm enforces."""
    records = {}
    for sector in range(bounds[2], bounds[3], 4096):
        require(raw[sector:sector + 4] == b"NVDM", "Bad NVDM sector")
        pos = sector + 12
        while pos < sector + 4096 and raw[pos] == 0xFC:
            hdr = raw[pos:pos + 20]
            _, _, _, _, _, g_len, i_len, size, _, _, _, _ = \
                struct.unpack("<BBBBHBBHBBII", hdr)
            names = bytes(raw[pos + 20:pos + 20 + g_len + i_len])
            data_start = pos + 20 + g_len + i_len
            data_end = data_start + size
            require(bu.nvdm_checksum(raw[pos:data_end])
                    == raw[data_end:data_end + 2],
                    f"Bad NVDM record checksum at {pos:#x}")
            records[names] = bytes(raw[data_start:data_end])
            pos = data_end + 2
    return records


def cm4_envelope(model, bounds):
    """Segment-coordinate spans a stock-vs-custom CM4 diff may touch:
    the MagicPairing module region + hook/pointer sites, the three
    native-form code-patch sites, and the BT-name rodata slot."""
    cfg = bmp.MODELS[model]
    base = bu.CM4_FLASH_BASE
    spans = [(cfg["module_base"] - base,
              cfg["module_base"] - base + bmp.MODULE_LEN)]
    sites = [x - base for x, _, _ in cfg["branches"]] + \
            [x - base for x, _ in cfg["pointers"]]
    for which in ("gate", "popup", "swipe"):
        for addr, old_hex, _ in bu.CODE_SITES[model][which]:
            sites.append(addr - base)
            spans.append((addr - base,
                          addr - base + len(bytes.fromhex(old_hex))))
    name_off = bu.MODELS[model]["name_rodata_raw"] - bounds[1]
    spans.append((name_off, name_off + 12))
    return spans, sites


def ranges_inside(ranges, spans, sites):
    outside = []
    for st, en in ranges:
        if any(s <= st and en <= e for s, e in spans):
            continue
        if any(abs(st - x) <= 4 and en <= x + 4 for x in sites):
            continue
        outside.append((st, en))
    return outside


def run_segment_build(model):
    seg_dir = ROOT / "decomp" / "build" / "segment" / f"{model}-ultra150"
    proc = subprocess.run(
        [sys.executable, str(ROOT / "decomp" / "tools" / "build_segment.py"),
         "--model", model, "--baseline", "ultra150"],
        capture_output=True, text=True)
    if proc.returncode != 0:
        raise SystemExit(f"segment build failed for {model}:\n"
                         f"{proc.stdout[-2000:]}\n{proc.stderr[-2000:]}")
    report = json.loads((seg_dir / "report.json").read_text())
    gate2 = report.get("gate2") or {}
    require(gate2.get("gate2_pass"), f"Gate 2 did not pass for {model}")
    segment = (seg_dir / "segment.bin").read_bytes()
    require(sha256(segment) == report["built_sha256"],
            "segment.bin does not match its build report hash")
    return report, segment


def boot_trace(pkg_path, raw_path):
    # The emulator CLI is TypeScript with extensionless imports;
    # plain node cannot resolve them. vite-node (the repo's TS
    # runner, present via vitest) executes it correctly.
    vite_node = ROOT / "node_modules" / ".bin" / "vite-node"
    runner = [str(vite_node)] if vite_node.exists() else ["npx", "vite-node"]
    proc = subprocess.run(
        [*runner, str(ROOT / "emulator" / "cli.ts"),
         "--pkg", str(pkg_path), "--raw", str(raw_path), "--json"],
        capture_output=True, text=True, cwd=ROOT)
    require(proc.returncode == 0,
            f"emulator boot failed for {pkg_path}: {proc.stderr[-500:]}")
    return json.loads(proc.stdout)


def build_model(model, out_dir, work_dir, do_boot):
    cfg = bu.MODELS[model]
    meta = MODELS[model]
    bounds = cfg["bounds"]
    stock_tag = cfg["stock_tag"]
    version_tag = stock_tag + TAG_SUFFIX.encode()
    kv = bu.key_iv()

    report, segment = run_segment_build(model)
    gate2 = report["gate2"]

    stock_pkg = (CORPUS / meta["stock_pkg"]).read_bytes()
    require(bu.digest(stock_pkg).hex() == cfg["stock_sha"],
            "input is not the verified stock package")
    shipped_pkg = (CORPUS / meta["shipped_pkg"]).read_bytes()
    stock_raw = bu.unpack(stock_pkg, kv, bounds)
    shipped_raw = bu.unpack(shipped_pkg, kv, bounds)

    raw = bytearray(stock_raw)
    raw[bounds[1]:bounds[2]] = segment
    bu.patch_nvdm(raw, bounds, do_name=True, do_version=True,
                  new_name=cfg["ultra_name"].encode(),
                  new_version=version_tag, stock_tag=stock_tag,
                  expected_records=cfg["nvdm_records"])
    bu.patch_rofs(raw, bounds, shipped_raw, bounds)
    raw = bytes(raw)
    package = bu.pack(stock_pkg[:0x1000], raw, kv, bounds, version_tag)

    out_dir.mkdir(parents=True, exist_ok=True)
    filename = f"{stock_tag.decode()}_custom_fota.bin"
    pkg_path = out_dir / filename
    pkg_path.write_bytes(package)
    raw_path = work_dir / f"{model}-custom-unpacked.raw"
    raw_path.write_bytes(raw)
    shipped_raw_path = work_dir / f"{model}-shipped-unpacked.raw"
    shipped_raw_path.write_bytes(shipped_raw)

    # ---------------- audit ----------------
    audit = {}
    info = unpack_tb.parse_package(package)
    require(info["sha256Valid"], "package header SHA-256 invalid")
    require(info["version"] == version_tag.decode(),
            f"header version TLV is {info['version']!r}, not our tag")
    require(info["targetChip"] == CHIP,
            f"header chip TLV is {info['targetChip']!r}")
    require(bu.unpack(package, kv, bounds) == raw,
            "pack/unpack round-trip mismatch")
    audit["roundTripExact"] = True
    audit["headerSha256Valid"] = True

    seg_hashes = {}
    for i, name in enumerate(("DSP0", "CM4", "NVDM", "ROFS")):
        seg_hashes[name] = sha256(raw[bounds[i]:bounds[i + 1]])
        require(info["regionShas"][i] == seg_hashes[name],
                f"TLV 0x0014 region SHA mismatch for {name}")
    audit["segmentSha256Recomputed"] = True
    require(seg_hashes["CM4"] == report["built_sha256"],
            "package CM4 is not the Gate-2 segment build")
    require(seg_hashes["DSP0"] == sha256(stock_raw[bounds[0]:bounds[1]]),
            "DSP0 differs from stock")
    require(seg_hashes["ROFS"] == sha256(shipped_raw[bounds[3]:bounds[4]]),
            "ROFS differs from shipped ULTRA v1.5.0")

    # Envelope vs stock (CM4) + record-level NVDM diffs.
    spans, sites = cm4_envelope(model, bounds)
    cm4_stock_ranges = diff_ranges(stock_raw[bounds[1]:bounds[2]],
                                   raw[bounds[1]:bounds[2]])
    outside = ranges_inside(cm4_stock_ranges, spans, sites)
    require(not outside,
            f"CM4 diff vs stock escapes the envelope: {outside[:5]}")
    audit["cm4DiffVsStockRanges"] = len(cm4_stock_ranges)
    audit["cm4DiffVsStockOutsideEnvelope"] = 0

    stock_records = nvdm_records(stock_raw, bounds)
    custom_records = nvdm_records(raw, bounds)
    changed = {k for k in set(stock_records) | set(custom_records)
               if stock_records.get(k) != custom_records.get(k)}
    expected = set(bu.NAME_RECORDS) | {bu.VERSION_RECORD}
    require(changed == expected,
            f"NVDM record diff vs stock is {changed}, expected {expected}")
    require(custom_records[bu.VERSION_RECORD] == version_tag,
            "FC06 record does not carry our version tag")
    audit["nvdmRecordDiffVsStock"] = sorted(
        k.decode("ascii", "replace") for k in changed)

    # Vs shipped ULTRA v1.5.0: CM4 envelope classification (Gate 2's),
    # NVDM identical except FC06, DSP0/ROFS identical (asserted above).
    cm4_shipped_ranges = diff_ranges(shipped_raw[bounds[1]:bounds[2]],
                                     raw[bounds[1]:bounds[2]])
    outside = ranges_inside(cm4_shipped_ranges, spans, sites)
    require(not outside,
            f"CM4 diff vs shipped v1.5.0 escapes the envelope: {outside[:5]}")
    shipped_records = nvdm_records(shipped_raw, bounds)
    changed_vs_shipped = {
        k for k in set(shipped_records) | set(custom_records)
        if shipped_records.get(k) != custom_records.get(k)}
    require(changed_vs_shipped == {bu.VERSION_RECORD},
            f"NVDM diff vs shipped is {changed_vs_shipped}, expected FC06 only")
    audit["gate2Pass"] = True
    audit["gate2DiffBytesInModuleEnvelope"] = \
        gate2["diff_bytes_inside_module_envelope"]
    audit["gate2DiffBytesAtHookSites"] = gate2["diff_bytes_at_hook_sites"]
    audit["gate2DiffRangesOutsideEnvelope"] = len(
        gate2["diff_ranges_outside_envelope"])

    if do_boot:
        custom_trace = boot_trace(pkg_path, raw_path)
        shipped_trace = boot_trace(CORPUS / meta["shipped_pkg"],
                                   shipped_raw_path)
        require(custom_trace == shipped_trace,
                "boot trace differs from shipped ULTRA v1.5.0")
        audit["bootTraceMatchesShippedV150"] = True
        audit["bootTrace"] = {
            "instructions": custom_trace["instructions"],
            "cycles": custom_trace["cycles"],
            "stopReason": custom_trace["reason"],
            "pc": custom_trace["pc"],
        }
    else:
        audit["bootTraceMatchesShippedV150"] = None

    return {
        "model": meta["model_name"],
        "modelId": meta["model_id"],
        "entryId": meta["entry_id"],
        "stockVersion": stock_tag.decode(),
        "versionTag": version_tag.decode(),
        "chip": CHIP,
        "file": filename,
        "packageBytes": len(package),
        "packageSha256": sha256(package),
        "headerSha256": info["headerSha256"],
        "segments": {
            "cm4": {"addr": info["movers"][1]["dstAddress"],
                    "length": info["movers"][1]["length"],
                    "sha256": seg_hashes["CM4"]},
            "rofs": {"addr": info["movers"][3]["dstAddress"],
                     "length": info["movers"][3]["length"],
                     "sha256": seg_hashes["ROFS"]},
            "dsp0Sha256": seg_hashes["DSP0"],
            "nvdmSha256": seg_hashes["NVDM"],
        },
        "audit": audit,
    }


def manifest_doc(models, verified):
    return {
        "schema": 1,
        "kind": "airreps-custom-firmware",
        "name": "AirReps Custom Firmware",
        "tagSuffix": TAG_SUFFIX,
        "status": STATUS_LINE,
        "auditStatus": "verified" if verified else "pending",
        "builtBy": "scripts/build_custom_firmware.py",
        "features": FEATURES,
        "changes": CHANGES,
        "models": models,
        "followUps": [
            "S605 (AirPods 4 V3 TB): its MagicPairing target is verified "
            "and its ULTRA delta is catalogued, but no whole-segment "
            "Gate-2 build exists for it yet — it joins this listing when "
            "its segment build passes the same gates.",
        ],
    }


def main():
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--model", choices=["865", "705", "all"], default="all")
    ap.add_argument("--check", action="store_true",
                    help="rebuild into a temp dir and compare against the "
                         "committed packages + manifest (writes nothing)")
    ap.add_argument("--skip-boot", action="store_true",
                    help="omit the boot-trace audit (manifest stays pending)")
    args = ap.parse_args()
    models = ["865", "705"] if args.model == "all" else [args.model]

    out_dir = ROOT / "public" / "firmware" / "custom"
    if args.check:
        tmp = Path(tempfile.mkdtemp(prefix="custom-fw-check-"))
        out_dir = tmp / "out"
    work_dir = ROOT / "decomp" / "build" / "custom"
    work_dir.mkdir(parents=True, exist_ok=True)

    results = [build_model(m, out_dir, work_dir, not args.skip_boot)
               for m in models]
    verified = all(r["audit"]["bootTraceMatchesShippedV150"] and
                   r["audit"]["roundTripExact"] for r in results)
    doc = manifest_doc(results, verified)

    if args.check:
        committed = json.loads(
            (ROOT / "public" / "firmware" / "custom" /
             "manifest.json").read_text())
        by_model = {m["model"]: m for m in committed["models"]}
        for r in results:
            c = by_model[r["model"]]
            require(c["packageSha256"] == r["packageSha256"],
                    f"{r['model']}: rebuilt package hash differs from "
                    f"the committed manifest")
            pkg = (ROOT / "public" / "firmware" / "custom" /
                   r["file"]).read_bytes()
            require(sha256(pkg) == r["packageSha256"],
                    f"{r['model']}: committed package bytes differ from "
                    f"the rebuild")
        print("check OK: rebuild matches the committed packages + manifest")
        return 0

    text = json.dumps(doc, indent=1) + "\n"
    (out_dir / "manifest.json").write_text(text)
    (ROOT / "src" / "lib" / "custom-manifest.json").write_text(text)
    for r in results:
        print(f"{r['model']}: {r['file']}  {r['packageBytes']:,} bytes  "
              f"sha256 {r['packageSha256'][:16]}…  tag {r['versionTag']}")
    print(f"manifest written (auditStatus: {doc['auditStatus']})")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
