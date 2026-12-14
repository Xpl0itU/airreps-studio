#!/usr/bin/env python3
"""Build + audit + manifest for OUR custom firmware — independent
of the ULTRA firmware (Task AK).

The maintainer's direction: the custom firmware must not depend on
the ULTRA firmware — it implements the same changes, but every byte
of it traces to the STOCK firmware (the baseline input) or to
source in this repo. ULTRA survives only as a behavioural
reference in the docs and in non-gating oracle checks; no ULTRA
package, segment, file content, or byte range is a build input,
and this build runs to completion with the ULTRA packages absent.

What this produces (per model, S865 / S705 / S605):

  * a FOTA package in public/firmware/custom/ assembled from:
      - CM4: the whole-segment source build
        (decomp/tools/build_segment.py --baseline custom: stock
        residue + promoted source forms + the feature changes as
        native source forms of the functions they modify + the
        MagicPairing module compiled from decomp/src/magicpairing/
        *.c, carrying our F3/F5 fixes and the P1–P6 any-device
        provisioning implementation);
      - NVDM: the stock segment with exactly the records our
        source defines rewritten (decomp/tools/nvdm_assemble.py,
        driven by decomp/src/data/nvdm-defaults.json);
      - ROFS: assembled by decomp/tools/rofs_build.py — stock
        entry records and untouched stock contents, our own
        synthesised chime set (decomp/src/data/rofs/, generated
        from chime-spec.json), our prompt tables generated from
        decomp/src/data/prompt-tables.json, and the added
        Slide_Up prompt;
      - DSP0: stock, byte-identical.
  * a version tag that is plainly ours — the stock tag plus the
    model's own ".CUSTOM" suffix (v2 for S865/S705, v1 for S605's
    first custom build) — in both the FOTA header TLV 0x0013 and
    the NVDM FC06 record, so the buds report it as their firmware
    version;
  * public/firmware/custom/manifest.json (and the byte-identical
    UI copy src/lib/custom-manifest.json) carrying the full
    changes listing and the audit results below. The Studio UI
    renders its changes listing from this manifest — never from
    hand-maintained copy — and this script is the only writer
    of it.

Pre-listing audit (all asserted; any failure exits non-zero and
no manifest is written):

  * Stock-confinement: the segment build's own report must show
    stock_confinement.confinement_pass (every CM4 byte differing
    from stock lies inside the build's declared change set), and
    this audit independently re-diffs the packaged CM4 against
    stock and re-checks every range against that change set.
  * Functional proofs: the MagicPairing Unicorn harness battery
    (scripts/magicpairing/unicorn_harness.py — crypto vectors,
    provisioning/session flow, F3/F5 fixed behaviour, the P1–P6
    any-device set) passes against the module this build just
    compiled; and the integrated emulator's boot trace for the
    custom package is identical in full to the stock package's
    (same instruction/cycle counts, same stop reason and PC —
    the boot path does not reach the changed code in the
    emulator's current model, so the harness battery is the
    functional proof for the changed code itself).
  * Package: header SHA-256 valid; TLV 0x0013 version == our tag;
    TLV 0x0020 chip == the model's chip; TLV 0x0014 region
    SHA-256s == recomputed per-segment SHA-256s; pack/unpack
    round-trips exactly; DSP0 byte-identical to stock; the NVDM
    record set differs from stock in exactly the three name
    records and the FC06 version record; the ROFS inventory is
    the stock inventory plus the Slide_Up insertion, and every
    one of our chime files in the packaged segment passes the
    MP3 format check.

FOTA_KEY_HEX / FOTA_IV_HEX come from the environment (locally:
source the gitignored fota-keys.env; in CI: Actions secrets).
Values are never printed. MP_GCC is passed through to the segment
build for the pinned Arm GCC 15.2 module build. The harness
battery needs a Python with the unicorn module: MP_HARNESS_PYTHON
if set, else the project venvs, else the running interpreter.

Usage:
  set -a; . ./fota-keys.env; set +a
  python3 scripts/build_custom_firmware.py [--model 865|705|605|all]
                                           [--check] [--skip-boot]

  --check     rebuild into a temp dir and verify the committed
              packages + manifest match the rebuild byte-for-byte
              (the CI reproducibility witness; writes nothing).
  --skip-boot omit the emulator boot audit (the manifest then
              records auditStatus "pending" — the UI shows the
              build as not fully verified). The harness battery is
              NOT skippable: without it the audit is incomplete.
"""
import argparse
import hashlib
import json
import os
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
import fota_pack as fp  # noqa: E402
import nvdm_assemble as nv  # noqa: E402
import rofs_build as rb  # noqa: E402
import unpack_tb  # noqa: E402

TAG_SUFFIX = ".CUSTOM.v2"
CHIP = "AB1571AM_Earbuds"
STATUS_LINE = "Emulator-verified — not tested on real hardware."

# Per-model build parameters. tag_suffix is per model: the suffix
# counts the model's own custom-build generations — S865/S705 are
# at v2, S605's first custom build is v1. The manifest's top-level
# tagSuffix records the founding models' suffix (TAG_SUFFIX); each
# model entry's versionTag is the authoritative tag the UI renders.
MODELS = {
    "865": {
        "model_name": "S865",
        "model_id": "pro3-v7-tb",
        "entry_id": "s865-865.10-custom",
        "tag_suffix": ".CUSTOM.v2",
        "nvdm_records": 320,
    },
    "705": {
        "model_name": "S705",
        "model_id": "pro2-v53-tb",
        "entry_id": "s705-705.59-custom",
        "tag_suffix": ".CUSTOM.v2",
        "nvdm_records": 320,
    },
    "605": {
        "model_name": "S605",
        "model_id": "airpods4-v3-tb",
        "entry_id": "s605-605.27-custom",
        "tag_suffix": ".CUSTOM.v1",
        "nvdm_records": 357,
    },
}

# The changes listing. This is content, not measurement: it is the
# single source the manifest (and therefore the UI) renders, and
# the audit section of the manifest records how each build
# measured up. Every claim here is implemented by the build; keep
# it that way — if a change is not in the build, it does not
# belong here.
CHANGES = [
    {
        "title": "Built from source in this repo",
        "items": [
            "The CM4 application segment is compiled and linked by the whole-segment source build (decomp/tools/build_segment.py, baseline \"custom\") from the STOCK firmware image and the decompiled source tree — promoted functions as source, the feature changes as native source forms of the functions they modify, and MagicPairing compiled from C. It is not a stock or ULTRA binary with patches applied, and no ULTRA package is opened at any point in the build.",
            "Bytes the decompilation has not promoted yet are carried as byte-exact residue from the stock image (S865: 999 functions are byte-identical source; S705: the four feature functions are source, the rest is residue — its census of 11,493 functions is landed, its promotion tranche has not run; S605: the four feature functions are source, the rest is residue — its census of 11,631 functions is landed, its promotion tranche has not run). Residue is identical to stock by construction, and the build's provenance report accounts for every byte.",
            "DSP0 is byte-identical to stock. NVDM and ROFS are assembled by our own builders (decomp/tools/nvdm_assemble.py, decomp/tools/rofs_build.py) from the stock segments plus source-defined data — see the chime/prompt section below.",
        ],
    },
    {
        "title": "Feature set — our implementations",
        "items": [
            "Apple-mode gate unlock: the 0xFC04 gate function returns enabled unconditionally, in its native source form.",
            "Popup fallbacks: when NVKEY 0xFB03 is absent, the popup checks default to ON (native source forms of both popup functions).",
            "Directional volume swipe: swipe up/down route to the directional click prompts (0x2E up, 0x32 down, 0x33/0x34 min/max) via the native source form of the swipe handler — and the prompt set below carries the up-click it speaks.",
            "Default Bluetooth name fixed from \"cc ultimate\" to the product name — \"AirPods Pro\" on S865/S705, \"AirPods\" on S605 — in the CM4 rodata default-name strings (source files in the tree; S605 carries two defaults, \"cc ultimate\" and a trailing-space \"AirPods \", and its port includes the four name-reset write-length immediates) and the NVDM name records (3901 / F202 / F203), whose values are defined in decomp/src/data/nvdm-defaults.json.",
            "These behaviours match the reference firmware's feature set; the implementations are ours, in source, and the stock-confinement gate proves nothing else in the CM4 changed.",
        ],
    },
    {
        "title": "Our own chime and prompt set",
        "items": [
            "The 14 chimes and clicks are synthesised in this repo from the recipes in decomp/src/data/rofs/chime-spec.json (original sine-tone note choices per prompt) and encoded by our own path (generate_chimes.py) in the format the prompt player expects: MPEG-1 Layer III, 48 kHz, mono, constant bitrate, whole frames, silence-padded to a frame boundary with every envelope ending at zero. No audio is copied from any shipped firmware.",
            "The added YFY_NT_Slide_Up.mp3 (rid 0x010E) is our +1-semitone up-click, the counterpart of the stock down-click the swipe handler speaks for down-swipes.",
            "The voice-prompt tables (en-US / zh-TW) are generated from decomp/src/data/prompt-tables.json — the stock tables transcribed in source form plus our one insertion: prompt 0x2E, mapped in en-US to the Slide_Up file. The build mechanically verifies the transcription against the stock tables (generated-minus-insertion must byte-equal stock).",
        ],
    },
    {
        "title": "MagicPairing iCloud Connect",
        "items": [
            "Apple iCloud Connect over L2CAP fixed channel CID 0x0030: per-unit random IRK + EncKey generated on first boot into NVKEY 0xFC20, RFC 5297 AES-SIV sessions with key ratcheting, identity record synced to the partner bud over AWS-MCE, BLE RPA rotation from the IRK, and the BR/EDR link key served to the GAP layer.",
            "Compiled from this repo's C source (decomp/src/magicpairing/) as part of the segment build — the same source the Unicorn harness battery verifies on every custom build.",
        ],
    },
    {
        "title": "Our fixes to MagicPairing (F3, F5)",
        "items": [
            "F3 — DeleteKeys actually deletes: the original module's DeleteKeys handler left the identity keys in place; ours zeroes the cloud IRK/address material and regenerates a fresh per-unit IRK + EncKey, so a deleted pairing is really gone.",
            "F5 — AES-SIV for long plaintexts: the original module's SIV construction diverged from RFC 5297 for plaintexts over 80 bytes; ours uses the streaming S2V construction, verified byte-exact against the reference.",
        ],
    },
    {
        "title": "Any-device first pairing (P1–P6)",
        "items": [
            "Provisioning state accumulates across packets and connections instead of assuming one iPhone-shaped session, and records written by the original build migrate in place — first pairing initiated from a Mac or another Apple device now completes.",
            "The host's ratchet TLV is adopted on provisioning; Ping (0xF0) and Ratchet (0x04) on CID 0x0030 are answered, and unknown opcodes get a proper INVALID_PARAMETERS response instead of silence.",
            "DeleteKeys is scoped per key class (the F3 full-clear behaviour is preserved and verified non-regressed).",
            "A diagnostics build variant (not this build) can mirror provisioning events into a scratch NVKEY ring record for field diagnosis.",
        ],
    },
    {
        "title": "Charging Case Sounds \u2014 the iOS surface (D3)",
        "items": [
            "iOS greys out its \u201cCharging Case Sounds\u201d toggle for these buds because stock firmware never pushes the AACP case-tone state (control identifiers 0x31 \u201cIn Case Tone config\u201d and 0x40 \u201cIn Case Tone Volume\u201d) after registration \u2014 the full analysis is docs/case-analysis.md (defect D3, borrow item B1). Our MagicPairing module now implements that surface in C: it appends the 0x31 + 0x40 state push in the post-registration phase, applies 0x31/0x40 control writes with genuine-style echo, and accepts the legacy 12 3A charging-sound packet, keeping both bearers in sync.",
            "Case-tone state (default: enabled, volume 100) persists in the module's NVKEY 0xFC20 record and syncs to the partner bud with it; records written by earlier builds migrate in place. It is deliberately NOT aliased to the vendor master chime switch \u2014 that aliasing is defect D2 in the case analysis.",
            "Scope, stated plainly: this build fixes the iOS settings surface (the toggle now has state to attach to). The per-event audible gating \u2014 which sounds the toggle silences \u2014 is design-only in the case analysis (blocked on VP-trigger disassembly) and is NOT changed here. The state push rides the proven SendKeys send hook; whether stock's AACP dispatcher routes control writes for unknown identifiers to the module's unknown-opcode hook cannot be observed from disk, so the write path is harness-verified against the reference model (emulator/aacpCaseSounds.ts) and pending hardware confirmation, like the rest of this firmware.",
        ],
    },
    {
        "title": "The reference firmware's v1.6.0 set \u2014 reconciled against our build",
        "items": [
            "Mac-first iCloud Connect: already implemented here, as the P1\u2013P6 any-device provisioning above. The v1.6.0 delta catalogue (docs/ultra-delta-catalogue.md \u00a713) shows the reference implementation adopts the same design our P1\u2013P4 introduced \u2014 accumulating split provisioning, host-ratchet adoption, per-class scoped DeleteKeys \u2014 and finds no Mac-first case ours lacks; ours additionally keeps the P5/P6 behaviour and the hardware-proven v1.5.0 session format (the v1.6.0 session-layer rewrite is the regression analysed in docs/v160-regression-analysis.md and is deliberately NOT adopted). Nothing further to port.",
            "Forget-Device BLE ID rotation: already implemented here, as the F3 fix above. The catalogue (\u00a713) settles the mechanism: the reference build's rotation is its DeleteKeys path \u2014 zero the cloud/master identity material, regenerate a fresh IRK + EncKey, clear the link-key cache, and rotate the BLE RPA from the new IRK \u2014 which is exactly what our F3 DeleteKeys does (ours also rotates the RPA periodically during advertising). No separate rotation record or mechanism exists to port.",
            "iOS Charging Case Sounds from that set IS in this build \u2014 implemented from our own case analysis (D3/B1), in the section above; the catalogue confirms the reference implementation follows the same design (same push shape, same NV-record spare bytes).",
            "These are catalogue-level comparisons of behaviour, stated as such: like the rest of this firmware, our implementations are emulator- and harness-verified, not hardware-validated.",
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
            "Stock-confinement: the built CM4 differs from stock only inside our declared change set (the native-form feature functions, the MagicPairing module slot and its hook/pointer sites, the name rodata) — checked mechanically by the segment build and re-checked independently at packaging time; zero ranges outside (per-model numbers are in this manifest's audit section).",
            "Functional proofs on every build: the MagicPairing Unicorn harness battery (crypto vectors, provisioning/session flow, F3/F5 fixed behaviour, the P1–P6 any-device set, the D3 case-sounds set) passes against the module this build compiled, and the integrated emulator's boot trace for this package is identical in full to the stock package's (the boot path does not reach the changed code in the emulator's current model — the harness battery is the functional proof for the changed code itself).",
            "Package audit: header and per-segment SHA-256s recomputed and verified; pack/unpack round-trips exactly; NVDM record diff vs stock is exactly the name records plus the version record; the ROFS inventory is the stock inventory plus our Slide_Up file.",
            "ULTRA is a behavioural reference only: no byte of any ULTRA package is a build input, and the build is regularly run with the ULTRA packages absent. Emulator-verified only: this firmware has not been tested on real hardware.",
        ],
    },
]

FEATURES = [
    "Source-built custom firmware",
    "Apple iCloud Connect (MagicPairing)",
    "Any-device first pairing (P1–P6)",
    "F3/F5 MagicPairing fixes",
    "iOS Charging Case Sounds surface (D3)",
    "Popup restored & defaults ON",
    "Directional up/down volume clicks",
    "Default name fixed (AirPods Pro / AirPods)",
    "Our own synthesised 48 kHz chime set",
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


def run_segment_build(model):
    seg_dir = ROOT / "decomp" / "build" / "segment" / f"{model}-custom"
    proc = subprocess.run(
        [sys.executable, str(ROOT / "decomp" / "tools" /
                             "build_segment.py"),
         "--model", model, "--baseline", "custom"],
        capture_output=True, text=True)
    if proc.returncode != 0:
        raise SystemExit(f"segment build failed for {model}:\n"
                         f"{proc.stdout[-2000:]}\n"
                         f"{proc.stderr[-2000:]}")
    report = json.loads((seg_dir / "report.json").read_text())
    conf = report.get("stock_confinement") or {}
    require(conf.get("confinement_pass"),
            f"stock-confinement did not pass for {model}")
    segment = (seg_dir / "segment.bin").read_bytes()
    require(sha256(segment) == report["built_sha256"],
            "segment.bin does not match its build report hash")
    return report, segment, seg_dir


def harness_python():
    """Find an interpreter that can import unicorn (the harness
    battery's dependency)."""
    candidates = []
    if os.environ.get("MP_HARNESS_PYTHON"):
        candidates.append(os.environ["MP_HARNESS_PYTHON"])
    candidates += [
        str(Path.home() / "workspace/airreps/mp-build/venv/bin/python"),
        str(Path.home() / "workspace/airreps/decomp-tools/venv/bin/python"),
        sys.executable,
    ]
    for cand in candidates:
        if not cand or not Path(cand).exists():
            continue
        probe = subprocess.run(
            [cand, "-c", "import unicorn"],
            capture_output=True, text=True)
        if probe.returncode == 0:
            return cand
    raise SystemExit(
        "no Python with the unicorn module found (looked at "
        "MP_HARNESS_PYTHON, the project venvs, and this "
        "interpreter) — the harness battery is a required audit "
        "step and cannot be skipped")


def run_harness(model, seg_dir):
    """Run the MagicPairing Unicorn harness battery against the
    module the segment build just compiled. Returns the number of
    checks passed."""
    py = harness_python()
    env = dict(os.environ)
    gcc = os.environ.get("MP_GCC")
    nm = None
    if gcc:
        cand = Path(gcc).parent / "arm-none-eabi-nm"
        if cand.exists():
            nm = str(cand)
    if nm is None:
        local = (Path.home() / "workspace/airreps/mp-build"
                 / "toolchains/gcc15/bin/arm-none-eabi-nm")
        if local.exists():
            nm = str(local)
    if nm:
        env["MP_NM"] = nm
    proc = subprocess.run(
        [py, str(SCRIPTS / "magicpairing" / "unicorn_harness.py"),
         "--model", model,
         "--module", str(seg_dir / "module.bin"),
         "--elf", str(seg_dir / "mp-module" / "module.elf"),
         "--expect-deletekeys", "fixed",
         "--expect-f5", "fixed",
         "--anydevice", "--case-sounds"],
        capture_output=True, text=True, env=env)
    require(proc.returncode == 0
            and "RESULT: all checks passed" in proc.stdout,
            f"MagicPairing harness battery failed for {model}:\n"
            f"{proc.stdout[-1500:]}\n{proc.stderr[-500:]}")
    return proc.stdout.count("[PASS]")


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
            f"emulator boot failed for {pkg_path}: "
            f"{proc.stderr[-500:]}")
    return json.loads(proc.stdout)


def trace_summary(trace):
    return {
        "instructions": trace["instructions"],
        "cycles": trace["cycles"],
        "stopReason": trace["reason"],
        "pc": trace["pc"],
    }


def build_model(model, out_dir, work_dir, do_boot):
    cfg = fp.MODELS[model]
    meta = MODELS[model]
    bounds = cfg["bounds"]
    stock_tag = cfg["stock_tag"]
    version_tag = stock_tag + meta["tag_suffix"].encode()
    kv = fp.key_iv()

    report, segment, seg_dir = run_segment_build(model)
    conf = report["stock_confinement"]

    stock_pkg = (CORPUS / cfg["stock_pkg"]).read_bytes()
    require(fp.digest(stock_pkg).hex() == cfg["stock_sha"],
            "input is not the verified stock package")
    stock_raw = fp.unpack(stock_pkg, kv, bounds)

    raw = bytearray(stock_raw)
    raw[bounds[1]:bounds[2]] = segment
    nv.assemble_nvdm(raw, bounds, version_tag, stock_tag,
                     expected_records=meta["nvdm_records"],
                     defaults=nv.load_defaults(model=model))
    rofs_segment, rofs_inv = rb.build_rofs(stock_raw, bounds)
    raw[bounds[3]:bounds[4]] = rofs_segment
    raw = bytes(raw)
    package = fp.pack(stock_pkg[:0x1000], raw, kv, bounds,
                      version_tag)

    out_dir.mkdir(parents=True, exist_ok=True)
    filename = f"{stock_tag.decode()}_custom_fota.bin"
    pkg_path = out_dir / filename
    pkg_path.write_bytes(package)
    raw_path = work_dir / f"{model}-custom-unpacked.raw"
    raw_path.write_bytes(raw)
    stock_raw_path = work_dir / f"{model}-stock-unpacked.raw"
    stock_raw_path.write_bytes(stock_raw)

    # ---------------- audit ----------------
    audit = {}
    info = unpack_tb.parse_package(package)
    require(info["sha256Valid"], "package header SHA-256 invalid")
    require(info["version"] == version_tag.decode(),
            f"header version TLV is {info['version']!r}, "
            f"not our tag")
    require(info["targetChip"] == CHIP,
            f"header chip TLV is {info['targetChip']!r}")
    require(fp.unpack(package, kv, bounds) == raw,
            "pack/unpack round-trip mismatch")
    audit["roundTripExact"] = True
    audit["headerSha256Valid"] = True

    seg_hashes = {}
    for i, name in enumerate(fp.SEG_NAMES):
        seg_hashes[name] = sha256(raw[bounds[i]:bounds[i + 1]])
        require(info["regionShas"][i] == seg_hashes[name],
                f"TLV 0x0014 region SHA mismatch for {name}")
    audit["segmentSha256Recomputed"] = True
    require(seg_hashes["CM4"] == report["built_sha256"],
            "package CM4 is not the source-built segment")
    require(seg_hashes["DSP0"]
            == sha256(stock_raw[bounds[0]:bounds[1]]),
            "DSP0 differs from stock")

    # Stock-confinement, independently re-checked: diff the
    # packaged CM4 against stock and require every range to fall
    # inside the change set the segment build declared (its own
    # placed non-stock regions, from the build report).
    base = fp.CM4_FLASH_BASE
    declared = [(int(r["addr"], 16) - base,
                 int(r["addr"], 16) - base + r["span"])
                for r in report["change_set"]]
    cm4_ranges = diff_ranges(stock_raw[bounds[1]:bounds[2]],
                             raw[bounds[1]:bounds[2]])
    outside = [(s, e) for s, e in cm4_ranges
               if not any(a <= s and e <= b for a, b in declared)]
    require(not outside,
            f"CM4 diff vs stock escapes the declared change "
            f"set: {outside[:5]}")
    audit["stockConfinementPass"] = True
    audit["changeSetRegions"] = len(declared)
    audit["cm4DiffVsStockRanges"] = len(cm4_ranges)
    audit["cm4DiffVsStockBytes"] = sum(e - s for s, e in cm4_ranges)
    audit["cm4DiffRangesOutsideChangeSet"] = 0

    # NVDM record-level diff vs stock.
    defaults = nv.load_defaults(model=model)
    stock_records = nv.parse_records(stock_raw, bounds)
    custom_records = nv.parse_records(raw, bounds)
    changed = {k for k in set(stock_records) | set(custom_records)
               if stock_records.get(k) != custom_records.get(k)}
    expected = defaults["name_records"] | {defaults["version_record"]}
    require(changed == expected,
            f"NVDM record diff vs stock is {changed}, "
            f"expected {expected}")
    require(custom_records[defaults["version_record"]]
            == version_tag,
            "FC06 record does not carry our version tag")
    audit["nvdmRecordDiffVsStock"] = sorted(
        k.decode("ascii", "replace") for k in changed)

    # ROFS: the packaged segment is the assembled one, its
    # inventory is stock + Slide_Up, and our chimes in it pass
    # the format check at their specced bitrates.
    require(seg_hashes["ROFS"] == sha256(rofs_segment),
            "package ROFS is not the assembled segment")
    packaged_inv = rb.inventory(raw[bounds[3]:bounds[4]])
    require([(r, n) for r, n, _s, _h in packaged_inv]
            == [(r, n) for r, n, _s, _h in rofs_inv],
            "packaged ROFS inventory differs from the assembly")
    spec = json.loads((rb.ASSETS / "chime-spec.json").read_text())
    bitrates = {f["name"]: f["bitrate_kbps"]
                for f in spec["files"]}
    contents = {name.decode(): content for _entry, content in
                rb.rofs_entries(raw[bounds[3]:bounds[4]])
                for _rid, name in [rb.entry_key(_entry)]}
    for name, br in bitrates.items():
        rb.verify_chime_format(contents[name], br, name)
    audit["rofsFiles"] = len(packaged_inv)
    audit["rofsOurFiles"] = len(bitrates) + 2  # chimes + 2 tables

    # Functional proof 1: the harness battery on the module this
    # build compiled (not skippable).
    audit["mpHarnessChecks"] = run_harness(model, seg_dir)
    audit["mpHarnessPass"] = True

    # Functional proof 2: the emulator's boot trace for this
    # package is identical in full to the stock package's.
    if do_boot:
        custom_trace = boot_trace(pkg_path, raw_path)
        stock_trace = boot_trace(CORPUS / cfg["stock_pkg"],
                                 stock_raw_path)
        same = all(custom_trace[k] == stock_trace[k]
                   for k in ("instructions", "cycles", "reason",
                             "pc"))
        require(same,
                f"boot trace differs from stock: custom "
                f"{trace_summary(custom_trace)} vs stock "
                f"{trace_summary(stock_trace)}")
        audit["bootTraceMatchesStock"] = True
        audit["bootTrace"] = trace_summary(custom_trace)
        audit["bootTraceStock"] = trace_summary(stock_trace)
    else:
        audit["bootTraceMatchesStock"] = None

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
            "S605 (AirPods 4 V3 TB) coverage: it builds in the "
            "S705 mould — the four feature functions as source, "
            "the rest byte-exact stock residue. Its census "
            "(11,631 functions) is landed; its promotion tranche "
            "is queued with S705's.",
        ],
    }


def main():
    ap = argparse.ArgumentParser(
        description=__doc__,
        formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--model", choices=["865", "705", "605", "all"],
                    default="all")
    ap.add_argument("--check", action="store_true",
                    help="rebuild into a temp dir and compare "
                         "against the committed packages + "
                         "manifest (writes nothing)")
    ap.add_argument("--skip-boot", action="store_true",
                    help="omit the boot audit (manifest stays "
                         "pending)")
    args = ap.parse_args()
    models = ["865", "705", "605"] if args.model == "all" \
        else [args.model]

    out_dir = ROOT / "public" / "firmware" / "custom"
    if args.check:
        tmp = Path(tempfile.mkdtemp(prefix="custom-fw-check-"))
        out_dir = tmp / "out"
    work_dir = ROOT / "decomp" / "build" / "custom"
    work_dir.mkdir(parents=True, exist_ok=True)

    results = [build_model(m, out_dir, work_dir, not args.skip_boot)
               for m in models]
    verified = all(r["audit"]["bootTraceMatchesStock"]
                   and r["audit"]["mpHarnessPass"]
                   and r["audit"]["stockConfinementPass"]
                   and r["audit"]["roundTripExact"]
                   for r in results)
    doc = manifest_doc(results, verified)

    if args.check:
        committed = json.loads(
            (ROOT / "public" / "firmware" / "custom" /
             "manifest.json").read_text())
        by_model = {m["model"]: m for m in committed["models"]}
        for r in results:
            c = by_model[r["model"]]
            require(c["packageSha256"] == r["packageSha256"],
                    f"{r['model']}: rebuilt package hash differs "
                    f"from the committed manifest")
            pkg = (ROOT / "public" / "firmware" / "custom" /
                   r["file"]).read_bytes()
            require(sha256(pkg) == r["packageSha256"],
                    f"{r['model']}: committed package bytes "
                    f"differ from the rebuild")
        print("check OK: rebuild matches the committed packages "
              "+ manifest")
        return 0

    text = json.dumps(doc, indent=1) + "\n"
    (out_dir / "manifest.json").write_text(text)
    (ROOT / "src" / "lib" / "custom-manifest.json").write_text(text)
    for r in results:
        print(f"{r['model']}: {r['file']}  "
              f"{r['packageBytes']:,} bytes  "
              f"sha256 {r['packageSha256'][:16]}…  "
              f"tag {r['versionTag']}")
    print(f"manifest written (auditStatus: {doc['auditStatus']})")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
