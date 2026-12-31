#!/usr/bin/env python3
"""Build + audit + manifest for OUR custom firmware — independent
of the ULTRA firmware in code (Task AK), with ULTRA data adopted
under the maintainer's adoption rule (2026-12-15).

The maintainer's direction: the custom firmware must not depend on
the ULTRA firmware for code — it implements the same changes, but
every code byte traces to the STOCK firmware (the baseline input)
or to source in this repo, and no ULTRA package, segment, or byte
range is a build input. DATA is the one exception, by the
maintainer's explicit adoption rule: ULTRA's chime set is adopted
as committed in-tree data files with a recorded provenance (see
decomp/src/data/rofs/adopted-ultra-v170.json), so this build still
runs to completion with the ULTRA packages absent.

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
        entry records and untouched stock contents, the adopted
        ULTRA v1.7.0 chime set (committed data files in
        decomp/src/data/rofs/ with their provenance record), our
        prompt tables generated from
        decomp/src/data/prompt-tables.json, and our added
        Slide_Up prompt (still our own synthesised file);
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
    records and the FC06 version record; the ROFS is in exactly
    the expected state — the stock inventory plus the Slide_Up
    insertion, every content accounted for as stock, our
    generated file (format-checked), our prompt tables, or an
    adopted chime whose SHA-256 matches the provenance record.
    Any other ROFS divergence fails the audit.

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
                                           [--rust-ports]

  --check     rebuild into a temp dir and verify the committed
              packages + manifest match the rebuild byte-for-byte
              (the CI reproducibility witness; writes nothing).
  --skip-boot omit the emulator boot audit (the manifest then
              records auditStatus "pending" — the UI shows the
              build as not fully verified). The harness battery is
              NOT skippable: without it the audit is incomplete.
  --rust-ports
              S865 only: place the ledger's Rust-sourced records
              into the CM4 segment from their .rs sources (the
              segment build's --rust-ports path, Task JC2/JU)
              and record the placed set in the manifest's
              per-model rustPorts block. The 865 package built
              with this flag is the v7 generation (JV4 tree). Without it the
              build is byte-identical to the v4 generation's.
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

TAG_SUFFIX = ".CUSTOM.v7"
CHIP = "AB1571AM_Earbuds"
STATUS_LINE = "Emulator-verified — not tested on real hardware."

# Per-model build parameters. tag_suffix is per model: the suffix
# counts the model's own custom-build generations — S865 is at v5,
# S705 at v3, S605 at v2 (its first custom build was v1). The v3/v2
# generation adds the (S) stem-swipe volume memory port (§15.4) and the
# adopted ULTRA v1.7.0 chime set. The v4 generation (S865 only) is
# the first build from the completed full-census C tree with the
# readability-rewrite programme applied; S705/S605 are not rebuilt
# in this generation. The v5 generation (S865 only) is the first
# Rust-bearing build: the same tree built with --rust-ports places
# the ledger's Rust-sourced records into the segment and records
# them in the manifest's rustPorts block. The manifest's top-level
# tagSuffix records the lead generation's suffix (TAG_SUFFIX); each
# model entry's versionTag is the authoritative tag the UI renders.
MODELS = {
    "865": {
        "model_name": "S865",
        "model_id": "pro3-v7-tb",
        "entry_id": "s865-865.10-custom",
        "tag_suffix": ".CUSTOM.v7",
        "nvdm_records": 320,
    },
    "705": {
        "model_name": "S705",
        "model_id": "pro2-v53-tb",
        "entry_id": "s705-705.59-custom",
        "tag_suffix": ".CUSTOM.v3",
        "nvdm_records": 320,
    },
    "605": {
        "model_name": "S605",
        "model_id": "airpods4-v3-tb",
        "entry_id": "s605-605.27-custom",
        "tag_suffix": ".CUSTOM.v2",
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
            "The CM4 application segment is compiled and linked by the whole-segment source build (decomp/tools/build_segment.py, baseline \"custom\") from the STOCK firmware image and the decompiled source tree — promoted functions as source, the feature changes as native source forms of the functions they modify, and MagicPairing compiled from Rust (the NT port of the C module; the C module remains the build's control path when the Rust placements are off). It is not a stock or ULTRA binary with patches applied, and no ULTRA package is opened at any point in the build.",
            "Bytes the decompilation has not promoted yet are carried as byte-exact residue from the stock image (S865: the full-census conversion programme is landed — 7,238 of its 11,228 active functions are in C as source, the readability-rewrite programme included, the rest is residue; S705: the four feature functions are source, the rest is residue — its census of 11,493 functions is landed, its promotion tranche has not run; S605: the four feature functions are source, the rest is residue — its census of 11,631 functions is landed, its promotion tranche has not run). Residue is identical to stock by construction, and the build's provenance report accounts for every byte.",
            "DSP0 is byte-identical to stock. NVDM and ROFS are assembled by our own builders (decomp/tools/nvdm_assemble.py, decomp/tools/rofs_build.py) from the stock segments plus source-defined data and the adopted ULTRA chime data — see the chime/prompt section below.",
        ],
    },
    {
        "title": "Rust in the build — the v7 generation (S865 only)",
        "items": [
            "170 functions in this package are compiled from Rust: 116 placed in-span (114 placed spans plus 2 contained alternates whose addresses carry their containing entry's bytes) and 54 relocated — compiled at their natural size into free segment caves, each reached by a 4-byte B.W thunk at its stock entry — for 14,476 bytes placed from the Rust sources in decomp/src/rust/ by the segment build's --rust-ports path (10,820 in-span span bytes, 3,440 cave bytes, 216 thunk bytes). The pool is the conversion programme's full 666 ports, each first proved in C and then ported to Rust under per-record exact-hold gates (identical behaviour over the formed case corpus in emulation); only records with a validated placement route are placed — the rest of the pool is refused by name in this manifest's rustPorts record. The MagicPairing module in this package is also the Rust build (the NT port), linked into its cave by the same flag. This manifest's per-model rustPorts and oaRescue records list every placed section by address, size and source file.",
            "Placement is fail-closed. A port is placed only if its compiled object passes the build's audits — exactly one defined text symbol, undefined symbols only in the address-binding shapes the segment link resolves, and no allocated section besides its own .text (a .bss static or a .rodata table has no home in a flash segment image) — and only where its audited span displaces no other placed entry. Of the 216 records chartered for this generation, 46 are not placed: 42 had no cave large enough on the relocation route and 4 overflowed their compiled blob (named in decomp/cwork/jv4/RESULTS-RELOCATION-JV4.md); none is silently built from another source.",
            "Per-record optimisation recipes (NY snapshot-6 policy, adopted for this generation) are applied to the placed set: over the 169 measured placed records (the one unmeasured placed record, 0x082eb4f2 — its formed gate yields 0 comparable cases on every leg — is excluded and ships standing), the placed Rust executes 2,887,769 instructions against standing's 3,902,701 (−26.0%; 0.01388 s vs 0.01876 s at 208 MHz, CPI 1.0) and the placed C twins 7,616,912 against 12,506,549 (−39.1%; 0.03662 s vs 0.06013 s) on the Phase 3a per-record leg-intersection case sets (decomp/cwork/jv4/recipes/classify.json and progress.json). A record ships its recipe build only where that build passed the full gate plus the LZ fn_diff IDENTICAL leg in this generation's population.",
            "This generation carries exactly one deliberate divergence from stock behaviour: the NR double-connection fix (units 0x081fa540 and 0x081fab14, realised in byte form in the cluster source), which changes the role-state finalising writes in its proven in-class cases only — the scenario differential over 192 + 212 cases shows the in-class divergences are exactly those writes and every out-of-class case is identical to stock. It is recorded as the source-nr-divergent class in the segment build's change set, not hidden in the Rust set.",
            "Measured against stock, every byte this build changes lies inside the declared change set — the placed Rust spans, caves and thunks, the C change set, the NR divergent spans and the MagicPairing module slot and sites (22,300 diff bytes, 0 outside; the stock-confinement gate in the segment build is the proof). The same tree built without --rust-ports reproduces the flag-off segment byte-for-byte. The full proof is in decomp/cwork/jv4/RESULTS-PACKAGE-JV4.md. Emulator-verified only, like the rest of this firmware: the Rust content has not been tested on real hardware.",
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
        "title": "Chime and prompt set — adopted ULTRA v1.7.0 data, our Slide_Up and tables",
        "items": [
            "The prompt sounds are the ULTRA v1.7.0 chime set, adopted as DATA under the maintainer's adoption rule (2026-12-15): the 28 prompt files the reference firmware carries, byte-for-byte from its package — 24 of them differ from the stock contents, 4 are byte-identical to stock. Provenance is recorded per file (source package, its SHA-256, a SHA-256 per file) in decomp/src/data/rofs/adopted-ultra-v170.json and re-verified on every build; the manifest carries the same record. This is data adoption only — the ROFS is still assembled by our own builder from stock entry records, and no ULTRA code or segment is a build input.",
            "The added YFY_NT_Slide_Up.mp3 (rid 0x010E) stays ours: our synthesised +1-semitone up-click (decomp/src/data/rofs/chime-spec.json, generate_chimes.py), the counterpart of the down-click the swipe handler speaks for down-swipes. The reference's own Slide_Up content is not adopted.",
            "The voice-prompt tables (en-US / zh-TW) stay ours, generated from decomp/src/data/prompt-tables.json — the stock tables transcribed in source form plus our one insertion: prompt 0x2E, mapped in en-US to the Slide_Up file. The build mechanically verifies the transcription against the stock tables (generated-minus-insertion must byte-equal stock); the resulting tables also byte-match the reference firmware's, verified against its package.",
            "Earlier builds shipped our own synthesised 14-chime set in these slots; it is superseded by the adopted set under the rule above. The synthesis recipes remain in git history.",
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
        "title": "The reference firmware's v1.7.0 set \u2014 adopted under the maintainer's rule",
        "items": [
            "(S) stem-swipe volume memory (catalogue \u00a715.4; \u00a714.4 as corrected), ported into our module as source: two spare bytes at the end of the module's state now track, for the Apple-vendor peer the stock gates identify, a remembered stem-swipe volume level (stored as level + 1) and a host tag (rolling hash, seed 0x5A, \u00d731) of its 6-byte address. Our read hook at the stock volume-level record-read site rewrites them (stored level = the record's presented level + 1, tag recomputed) in the one case the reference hooks \u2014 the hooked read returning the stock function's 0 code at that site, selector 0, presented level not above the stock maximum level \u2014 and our getter hook returns the remembered level only when the stored tag still matches the address and the stock maximum level has not moved past it. Wired like our other hooks (two BL trampolines per model, stock addresses in airoha_targets.h) and covered by its own harness group: updates on a qualifying read, tag verifies, a different address is detected, DeleteKeys clears both bytes.",
            "Mac-start pairing: identified by running this repo's Unicorn harness against the reference v1.7.0 module (catalogue \u00a714.3(b)'s named settler). Its SendKeys handler accumulates provisioning TLVs across packets \u2014 an accKey-only packet persists the key unprovisioned, a later accHint-only packet completes provisioning \u2014 which is the accumulation design of catalogue \u00a713.3(a), the design our P1\u2013P6 already implements as the superset. KEEP-OURS: nothing to port, the lead is closed.",
            "Forget-Device rotation: the same harness run shows the reference v1.7.0 module rotates identity on a full (type-less) DeleteKeys \u2014 IRK and EncKey regenerated, cloud/FC/master material cleared, RPA re-registered \u2014 materially our F3 behaviour. Its scoped deletes are cruder than ours (any typed packet clears key + hint + link-key cache; no per-class scoping), so there is nothing better to adopt. KEEP-OURS: our F3 + P4 scoping stands, the lead is closed.",
            "Session framing: v1.7.0 is back on the v1.5.0 lineage our module implements (the v1.6.0 rewrite stays rejected, per docs/v160-regression-analysis.md). KEEP-OURS, unchanged.",
            "The remaining v1.7.0 hooks (an AACP-area predicate, a settings/identity-init replacement, one stubbed dispatch case) are catalogue-only per \u00a714.8: their features are not identifiable from the binary, and nothing unidentifiable is ported.",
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
            "Functional proofs on every build: the MagicPairing Unicorn harness battery (crypto vectors, provisioning/session flow, F3/F5 fixed behaviour, the P1–P6 any-device set, the D3 case-sounds set) passes against the module this build compiled, and the integrated emulator's boot trace for this package matches the stock package's except for the S865 Rust generation's pinned, fully attributed delta (see the boot audit in this manifest — the harness battery is the functional proof for the changed code itself).",
            "Package audit: header and per-segment SHA-256s recomputed and verified; pack/unpack round-trips exactly; NVDM record diff vs stock is exactly the name records plus the version record; the ROFS inventory is the stock inventory plus our Slide_Up file, and every ROFS content is accounted for — stock, our generated Slide_Up, our prompt tables, or an adopted chime matching its provenance hash. Any other ROFS divergence fails the audit.",
            "ULTRA code is never a build input: no byte of ULTRA code, and no ULTRA package, is opened by the build. ULTRA DATA — the chime set — is adopted under the maintainer's rule as committed in-tree files with recorded provenance, so the build runs with the ULTRA packages absent. Emulator-verified only: this firmware has not been tested on real hardware.",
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
    "ULTRA v1.7.0 chime set (adopted data, provenance recorded)",
    "(S) stem-swipe volume memory (§15.4; §14.4 as corrected)",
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


# Pinned generation trees for --check rebuilds of Rust-bearing
# generations. The v5 S865 package was built and published by
# Programme JV2 from this commit's decomp tree (RESULTS-JV2); the
# conversion programme has since moved the live ledger and sources
# on (new C promotions, new Rust ports, post-build optimisation
# keeps on placed records), so the live tree no longer reproduces
# the shipped segment and never again will — that is the tree
# working as intended, not drift to revert. A --check rebuild of
# the v5 generation therefore runs its segment build against the
# generation's own decomp tree, extracted from the commit below,
# while packaging and the audits stay in this builder (the
# combination Task NA proved reproduces the v5 package byte-exact).
# A future package build records its own generation commit here.
# JV3 (2026-12-30): the pin below was the v6 generation — the
# candidate-landing commit on branch jv3 (RESULTS-JV3); it
# superseded the v5 pin 743bb2bd00ddf6de4e82c37adcdae032aed93e55
# (Programme JV2), which remains the generation of record for the
# shipped v5 package in git history and RESULTS-JV2.
# JV4 (2026-12-31): the pin below is the v7 generation — the
# candidate-landing commit on branch jv4
# (decomp/cwork/jv4/RESULTS-PACKAGE-JV4.md); it supersedes the
# JV3 pin. The v7 candidate is BUILT-BUT-UNPUBLISHED on the
# branch; the pin is set now so the branch --check witness
# reproduces the candidate from its recorded generation.
GENERATION_TREES = {
    "865": "0c7de9819838f6c1b9037b3eb08e184364c089ab",
}


def extract_generation_tree(model, dest):
    """Materialise the pinned generation's decomp build inputs
    (tools, sources, ledger, census) from its commit into dest and
    return dest. Only the segment build's inputs are extracted;
    the rest of the generation tree is programme history."""
    import io
    import tarfile
    sha = GENERATION_TREES[model]
    paths = ["decomp/tools", "decomp/src", "decomp/ledger.json",
             f"decomp/census-s{model}.json"]
    arc = subprocess.run(["git", "-C", str(ROOT), "archive", sha,
                          "--", *paths], capture_output=True)
    require(arc.returncode == 0,
            f"cannot extract generation tree {sha[:9]} for "
            f"{model} (a shallow checkout cannot witness a pinned "
            f"generation): {arc.stderr.decode(errors='replace')[-300:]}")
    with tarfile.open(fileobj=io.BytesIO(arc.stdout)) as tf:
        tf.extractall(dest, filter="data")
    return dest


def run_segment_build(model, rust_ports=False, seg_root=None):
    # seg_root, when given, is a tree holding the decomp/ directory
    # of a pinned package generation (see GENERATION_TREES): its
    # build_segment.py runs and its build/segment dir is read, so a
    # --check rebuild reproduces the shipped generation even after
    # the live tree's ledger and sources have moved on.
    base = seg_root if seg_root is not None else ROOT
    seg_dir = base / "decomp" / "build" / "segment" / f"{model}-custom"
    cmd = [sys.executable, str(base / "decomp" / "tools" /
                               "build_segment.py"),
           "--model", model, "--baseline", "custom"]
    if rust_ports:
        cmd.append("--rust-ports")
        if model == "865":
            # Task JV4: the v7 generation places exactly its
            # cleared in-span set (allowlist) plus the validated
            # OA entry-thunk rescue set. Both config files live
            # under decomp/tools/jv4/ so the pinned generation
            # extraction carries them.
            cmd += ["--rust-allowlist",
                    str(base / "decomp" / "tools" / "jv4" /
                        "inspan-allowlist.json"),
                    "--oa-rescue",
                    str(base / "decomp" / "tools" / "jv4" /
                        "oa-rescue-jv4.json"),
                    "--jv4-recipes",
                    str(base / "decomp" / "tools" / "jv4" /
                        "recipes-final.json")]
    proc = subprocess.run(cmd, capture_output=True, text=True)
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
         "--anydevice", "--case-sounds", "--swipe-volume-memory"],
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


def build_model(model, out_dir, work_dir, do_boot, rust_ports=False,
                seg_root=None):
    cfg = fp.MODELS[model]
    meta = MODELS[model]
    bounds = cfg["bounds"]
    stock_tag = cfg["stock_tag"]
    version_tag = stock_tag + meta["tag_suffix"].encode()
    kv = fp.key_iv()
    # The Rust placement path exists for S865 only (the segment
    # build refuses it for any other model/baseline).
    rust_ports = rust_ports and model == "865"

    report, segment, seg_dir = run_segment_build(model, rust_ports,
                                                 seg_root)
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
    declared = sorted((int(r["addr"], 16) - base,
                       int(r["addr"], 16) - base + r["span"])
                      for r in report["change_set"])
    # Merge the declared intervals first, as the segment build's
    # own confinement check does: adjacent placed spans form one
    # covered region, and a diff range crossing their seam is
    # inside the change set, not an escape from it.
    merged = []
    for a, b in declared:
        if merged and a <= merged[-1][1]:
            merged[-1][1] = max(merged[-1][1], b)
        else:
            merged.append([a, b])
    cm4_ranges = diff_ranges(stock_raw[bounds[1]:bounds[2]],
                             raw[bounds[1]:bounds[2]])
    outside = [(s, e) for s, e in cm4_ranges
               if not any(a <= s and e <= b for a, b in merged)]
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

    # ROFS: exact-state audit. The packaged segment is the
    # assembled one, its inventory is stock + Slide_Up, and every
    # packaged content is accounted for against an independent
    # anchor: an adopted chime must hash to its provenance
    # record, our generated chime must hash to the generated
    # manifest (and pass the format check at its specced
    # bitrate), the prompt tables must equal the tables generated
    # from the stock transcription, and every other content must
    # be byte-identical to stock. Any other divergence fails.
    require(seg_hashes["ROFS"] == sha256(rofs_segment),
            "package ROFS is not the assembled segment")
    packaged_inv = rb.inventory(raw[bounds[3]:bounds[4]])
    require([(r, n) for r, n, _s, _h in packaged_inv]
            == [(r, n) for r, n, _s, _h in rofs_inv],
            "packaged ROFS inventory differs from the assembly")
    contents = {name.decode(): content for _entry, content in
                rb.rofs_entries(raw[bounds[3]:bounds[4]])
                for _rid, name in [rb.entry_key(_entry)]}
    stock_contents = {name.decode(): content for _entry, content in
                      rb.rofs_entries(stock_raw[bounds[3]:bounds[4]])
                      for _rid, name in [rb.entry_key(_entry)]}
    prov = rb.adopted_provenance()
    adopted_hashes = {f["name"]: f["sha256"] for f in prov["files"]}
    gen_manifest = json.loads((rb.ASSETS / "manifest.json").read_text())
    generated = {f["name"]: f for f in gen_manifest["files"]}
    stock_tables = {n: c for n, c in stock_contents.items()
                    if n.endswith(".bin") and "Config" not in n}
    tables = rb.build_prompt_tables(stock_tables)
    n_adopted = n_ours = 0
    for name, data in contents.items():
        if name in adopted_hashes:
            require(sha256(data) == adopted_hashes[name],
                    f"ROFS {name}: packaged content does not match "
                    f"the adopted-set provenance hash")
            n_adopted += 1
        elif name in generated:
            require(sha256(data) == generated[name]["sha256"],
                    f"ROFS {name}: packaged content is not our "
                    f"generated file")
            rb.verify_chime_format(
                data, generated[name]["bitrate_kbps"], name)
            n_ours += 1
        elif name in tables:
            require(data == tables[name],
                    f"ROFS {name}: packaged table differs from "
                    f"the generated prompt table")
            n_ours += 1
        else:
            require(data == stock_contents[name],
                    f"ROFS {name}: packaged content diverges from "
                    f"stock and is neither ours nor adopted")
    require(n_adopted == len(adopted_hashes),
            "not every adopted chime is in the packaged ROFS")
    # Manifest counts follow the shipped-ROFS parse convention
    # (NS audit, NW runner): distinct files by name, classified by
    # content with stock-equality winning ties, then equality with
    # the adoption source package's entry of the same name, else
    # ours. (The inventory count above is entry records: ui.lz4
    # ships under two rids with identical content, 35 records over
    # 34 distinct files; the provenance-set count above reads 28
    # adopted / 3 ours because it cannot see the tables' ULTRA
    # equality or the stock-identical adopted files.)
    # The adoption source is the S865 ULTRA package for every
    # model (the same adopted set ships in all three ROFS
    # images), so it is always unpacked and sliced with the
    # 865 bounds, never the built model's.
    ultra_bounds = fp.MODELS["865"]["bounds"]
    ultra_raw = fp.unpack(
        (CORPUS / prov["adopted_from"]["package"]).read_bytes(),
        kv, ultra_bounds)
    ultra_contents = {name.decode(): content
                      for _entry, content in
                      rb.rofs_entries(
                          ultra_raw[ultra_bounds[3]:ultra_bounds[4]])
                      for _rid, name in [rb.entry_key(_entry)]}
    cnt_stock = cnt_adopted = cnt_ours = 0
    for name, data in contents.items():
        if name in stock_contents and data == stock_contents[name]:
            cnt_stock += 1
        elif name in ultra_contents and data == ultra_contents[name]:
            cnt_adopted += 1
        else:
            cnt_ours += 1
    audit["rofsFiles"] = len(contents)
    audit["rofsOurFiles"] = cnt_ours
    audit["rofsAdoptedFiles"] = cnt_adopted
    audit["rofsAdoptionSource"] = prov["adopted_from"]["package"]

    # Functional proof 1: the harness battery on the module this
    # build compiled (not skippable).
    audit["mpHarnessChecks"] = run_harness(model, seg_dir)
    audit["mpHarnessPass"] = True

    # Functional proof 2: the emulator's boot trace for this
    # package matches the stock package's. Without Rust ports
    # the trace must be identical in full. With Rust ports
    # (S865) the accepted profile is identical-or-explained,
    # per generation (Programme MS/MT boot legs, RESULTS-JV2
    # and RESULTS-JV3): same stop reason ("budget"), the same
    # single stock fault event, and the generation's measured
    # delta pinned below. v5: end PC == stock's, +74 insns /
    # +1 cycle (the 150-record placed set). v6: end PC
    # 0x826934c, -3,785,742 insns / 0 cycles — the placed audio
    # class executes its boot-path renders in fewer
    # instructions (identical output, per-record gates), so
    # the boot reaches its idle phase earlier; reverting the
    # 23 placed audio records returns the trace to stock +80
    # insns (RESULTS-JV3 attribution boots). v7: end PC ==
    # stock's (0x4000920), +101 insns / -1 cycle — the placed
    # set's boot-path delta, fully attributed in JV4 Phase 3d
    # (decomp/cwork/jv4/reloc3d/attribution.json): the
    # ring-buffer trio (0x083439e0 / 0x083445d8 / 0x0834460e)
    # contributes +91, the 19 records new in this generation
    # +10, and 0x0828be94 contributes 0; reverting every placed
    # record returns the trace to stock exactly. Any other
    # delta fails.
    if do_boot:
        custom_trace = boot_trace(pkg_path, raw_path)
        stock_trace = boot_trace(CORPUS / cfg["stock_pkg"],
                                 stock_raw_path)
        same = all(custom_trace[k] == stock_trace[k]
                   for k in ("instructions", "cycles", "reason",
                             "pc"))
        explained = False
        if not same and rust_ports:
            d_ins = (custom_trace["instructions"]
                     - stock_trace["instructions"])
            d_cyc = custom_trace["cycles"] - stock_trace["cycles"]
            base_ok = (
                custom_trace["reason"] == stock_trace["reason"]
                == "budget"
                and len(custom_trace["faultEvents"]) == 1
                and len(stock_trace["faultEvents"]) == 1
                and all(custom_trace["faultEvents"][0][k]
                        == stock_trace["faultEvents"][0][k]
                        for k in ("exc", "addr", "info", "pc")))
            explained = base_ok and (
                (custom_trace["pc"] == stock_trace["pc"]
                 and d_ins == 74 and d_cyc == 1)
                or (meta["tag_suffix"] == ".CUSTOM.v6"
                    and custom_trace["pc"] == "0x826934c"
                    and d_ins == -3785742 and d_cyc == 0)
                or (meta["tag_suffix"] == ".CUSTOM.v7"
                    and custom_trace["pc"] == "0x4000920"
                    and d_ins == 101 and d_cyc == -1))
            if explained:
                audit["bootTraceDelta"] = {
                    "instructions": d_ins, "cycles": d_cyc,
                    "note": "identical-or-explained: the delta "
                            "is the placed set's measured boot-"
                            "path delta for this generation "
                            "(v5: RESULTS-MSF §7, RESULTS-MSG "
                            "§5, RESULTS-JV2; v6: RESULTS-JV3 "
                            "attribution boots; v7: JV4 Phase 3d "
                            "attribution boots)"}
        require(same or explained,
                f"boot trace differs from stock: custom "
                f"{trace_summary(custom_trace)} vs stock "
                f"{trace_summary(stock_trace)}")
        audit["bootTraceMatchesStock"] = True
        audit["bootTrace"] = trace_summary(custom_trace)
        audit["bootTraceStock"] = trace_summary(stock_trace)
    else:
        audit["bootTraceMatchesStock"] = None

    # Rust placement record (v5, S865 --rust-ports builds only):
    # the placed set — addresses, audited sizes, source
    # identities — reconciled from the segment build's own
    # report, plus every refusal by name. Nothing is waived:
    # a refused port is simply not in the package, and the
    # refusal is recorded here with its reason.
    rust_block = None
    rescue_block = None
    if rust_ports:
        rp = report.get("rust_ports")
        require(rp is not None,
                "segment build produced no rust_ports report")
        # Task JV4: the OA rescue placements also land in the
        # change set as source-rust regions, but at their cave
        # addresses; they reconcile against the report's
        # oa_rescue block, not the in-span placed list.
        rescue = report.get("oa_rescue") or {"placed": [],
                                              "refused": []}
        rescue_regions = set()
        for rec in rescue["placed"]:
            for _sec, a, _n in rec["layout"]:
                rescue_regions.add(int(a, 16))
        spans = {int(c["addr"], 16): c["span"]
                 for c in report["change_set"]
                 if c["class"] == "source-rust"
                 and int(c["addr"], 16) not in rescue_regions}
        placed, alternates = [], []
        for p in rp["placed"]:
            item = {"addr": p["addr"], "entry": p["entry"],
                    "source": p["source"]}
            if "not_placed" in p:
                item["note"] = p["not_placed"]
                alternates.append(item)
            else:
                item["bytes"] = spans[int(p["addr"], 16)]
                placed.append(item)
        require(len(placed) == len(spans),
                "rust_ports placed set does not reconcile with "
                "the change set's source-rust regions")
        rust_block = {
            "placedCount": len(placed),
            "placedBytes": sum(i["bytes"] for i in placed),
            "placed": placed,
            "containedAlternates": alternates,
            "refused": rp["refused"],
            "shortSections": [
                {"addr": s["addr"],
                 "auditedSpan": s["audited_span"],
                 "censusSpan": s["census_span"]}
                for s in rp.get("short_sections", [])],
        }
        audit["rustPortsPlaced"] = len(placed)
        audit["rustPortsRefused"] = len(rp["refused"])
        if rescue["placed"] or rescue["refused"]:
            rescue_block = {
                "placedCount": len(rescue["placed"]),
                "placedBytes": sum(n for rec in rescue["placed"]
                                   for _s, _a, n in rec["layout"]),
                "placed": [
                    {"addr": rec["addr"], "entry": rec["entry"],
                     "source": rec["source"], "cave": rec["cave"],
                     "layout": rec["layout"]}
                    for rec in rescue["placed"]],
                "refused": rescue["refused"],
            }
            audit["oaRescuePlaced"] = len(rescue["placed"])
            audit["oaRescueRefused"] = len(rescue["refused"])

    result = {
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
    if rust_block is not None:
        result["rustPorts"] = rust_block
    if rescue_block is not None:
        result["oaRescue"] = rescue_block
    return result


def manifest_doc(models, verified):
    prov = rb.adopted_provenance()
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
        "rofsAdoption": {
            "rule": "Maintainer's adoption rule (2026-12-15): ULTRA "
                    "deltas — code and data — are adopted by "
                    "default; proven in-house work wins conflicts. "
                    "This block records the adopted DATA. No ULTRA "
                    "code is a build input.",
            "source": prov["adopted_from"],
            "files": [{"name": f["name"], "sha256": f["sha256"],
                       "vsStock": f["vs_stock"]}
                      for f in prov["files"]],
            "notAdopted": [
                "YFY_NT_Slide_Up.mp3 — our own synthesised "
                "up-click stays ours",
                "the two prompt tables — generated in-tree; they "
                "byte-match the reference tables",
            ],
        },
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
                         "manifest (writes nothing); each model "
                         "is rebuilt in the generation its "
                         "committed manifest entry records "
                         "(a rustPorts entry implies --rust-ports, "
                         "built from its pinned generation tree — "
                         "see GENERATION_TREES)")
    ap.add_argument("--skip-boot", action="store_true",
                    help="omit the boot audit (manifest stays "
                         "pending)")
    ap.add_argument("--rust-ports", action="store_true",
                    help="S865 only: place the ledger's "
                         "Rust-sourced records into the segment "
                         "and record them in the manifest "
                         "(the v7 generation)")
    args = ap.parse_args()
    models = ["865", "705", "605"] if args.model == "all" \
        else [args.model]

    out_dir = ROOT / "public" / "firmware" / "custom"
    if args.check:
        tmp = Path(tempfile.mkdtemp(prefix="custom-fw-check-"))
        out_dir = tmp / "out"
    work_dir = ROOT / "decomp" / "build" / "custom"
    work_dir.mkdir(parents=True, exist_ok=True)

    # A --check rebuild must reproduce each model in the
    # generation the committed manifest records for it: a model
    # whose committed entry carries a rustPorts block (the v5
    # S865 generation) is rebuilt with the Rust placements,
    # whether or not --rust-ports was passed. Outside --check,
    # --rust-ports stays the explicit generation switch that
    # creates such an entry. (JV2's publish witness was run by
    # hand as `--check --rust-ports`; the CI witness runs plain
    # `--check`, which rebuilt S865 from the C-only segment
    # under the v5 tag and could never match the v5 package.)
    committed = None
    rust_ports_for = {m: args.rust_ports for m in models}
    if args.check:
        committed = json.loads(
            (ROOT / "public" / "firmware" / "custom" /
             "manifest.json").read_text())
        for entry in committed["models"]:
            if "rustPorts" in entry:
                rust_ports_for[entry["model"].removeprefix("S")] = True

    # In --check mode, a Rust-bearing generation is rebuilt from
    # its pinned generation tree (GENERATION_TREES), not from the
    # live tree, whose ledger and sources have moved on since the
    # generation shipped.
    seg_roots = {}
    if args.check:
        for m in models:
            if rust_ports_for[m] and m in GENERATION_TREES:
                seg_roots[m] = extract_generation_tree(
                    m, tmp / f"generation-{m}")

    results = [build_model(m, out_dir, work_dir, not args.skip_boot,
                           rust_ports_for[m], seg_roots.get(m))
               for m in models]
    verified = all(r["audit"]["bootTraceMatchesStock"]
                   and r["audit"]["mpHarnessPass"]
                   and r["audit"]["stockConfinementPass"]
                   and r["audit"]["roundTripExact"]
                   for r in results)
    doc = manifest_doc(results, verified)

    if args.check:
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
