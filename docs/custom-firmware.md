# Our custom firmware — source-built, listed in Studio

The fork's own firmware: the Gate-2 whole-segment source build,
packaged and offered in the Studio web UI next to ULTRA, with a full
changes listing. Emulator-verified — **not tested on real
hardware**, and labelled that way in the UI.

## The artefacts

| Model | Package | Version tag |
|---|---|---|
| S865 (Pro 3 V7 TB) | `public/firmware/custom/V310.1.865.10_custom_fota.bin` | `V310.1.865.10.CUSTOM.v1` |
| S705 (Pro 2 V5.3 TB) | `public/firmware/custom/V310.1.705.59_custom_fota.bin` | `V310.1.705.59.CUSTOM.v1` |

The tag is carried in the FOTA header (TLV 0x0013) and in the NVDM
FC06 record, so flashed buds report it as their firmware version.
Hashes live in the manifest (below), not in this doc — docs drift,
manifests are regenerated.

Construction (per model): the CM4 segment is
`decomp/tools/build_segment.py --baseline ultra150` (promoted source
forms + the three ULTRA code patches in native source form +
MagicPairing compiled from `scripts/magicpairing/*.c`, carrying the
F3/F5 fixes and the P1–P6 any-device implementation); the segment
replaces the stock package's CM4 slice; the NVDM name/version port
and the ROFS chime port complete the image through the proven packer
machinery. DSP0 is byte-identical to stock.

S605 (AirPods 4 V3 TB) is a named follow-up: its MagicPairing target
is verified and its ULTRA delta catalogued, but no whole-segment
Gate-2 build exists for it yet.

## Build + audit

One entry point, from the repo root:

```bash
set -a; . ./fota-keys.env; set +a   # or CI secrets; never committed
export MP_GCC=/path/to/arm-none-eabi-gcc   # Arm GCC 15.2.x
python3 scripts/build_custom_firmware.py            # both models
python3 scripts/build_custom_firmware.py --check    # CI witness mode
```

The build refuses to list anything it has not audited. Per model it
asserts: Gate 2 passed in the segment build's own report; the
package header SHA-256 is valid with our version tag and the right
chip TLV; TLV 0x0014 region SHA-256s match recomputed per-segment
hashes; pack/unpack round-trips exactly; the CM4 byte-diff vs stock
is confined to the characterised envelope (MagicPairing module +
hook sites, the three native-form code patches, the name rodata);
the NVDM record set differs from stock in exactly the three name
records and FC06; DSP0/ROFS match stock / shipped ULTRA v1.5.0
respectively; vs shipped ULTRA v1.5.0 the only NVDM difference is
the FC06 tag; and the integrated emulator's boot trace for the
custom package is identical in full to the shipped v1.5.0
package's. `--skip-boot` exists for partial local runs and leaves
the manifest at `auditStatus: "pending"` — the UI then shows the
build as not fully verified.

## The manifest is the listing

`public/firmware/custom/manifest.json` (and its byte-identical twin
`src/lib/custom-manifest.json`, imported by the UI) is written by
the build script from the build + audit outputs — it is the only
writer. It carries the changes listing (ULTRA feature set,
MagicPairing, F3/F5, P1–P6, the DID status exactly as it stands:
the legacy-record vendor correction is opt-in and **not** enabled
in this build), per-model hashes, and the audit numbers. The
Firmware tab renders a dedicated "Custom source-built firmware"
section from it (`src/lib/customFirmware.ts` →
`src/tabs/FirmwareTab.tsx`), flashes through the same catalog flow
and the same `flashTwsFota` path as ULTRA, and
`verifyInstalledFirmware` recognises the build by its active
partition hashes. `src/lib/customFirmware.test.ts` is the listing
gate: packages must parse, carry the tag, and match every manifest
hash; `emulator/customFirmware.test.ts` smoke-flashes both packages
through Studio's real flash code against the virtual device.

## CI

`.github/workflows/pages.yml` gains an independent
`firmware-custom` job (plus `scripts/ci/build-custom-firmware.sh`):
when the FOTA secrets are present it rebuilds both packages from
source and verifies they are byte-identical to the committed
packages + manifest. It produces no deployed artefacts and is not
in the deploy chain — a mismatch fails loudly in the job log while
the deploy serves the committed packages, the same best-effort
pattern as the source-build verification job. Without secrets it
skips with a notice.

## Safety

Nothing here changes the standing rule: flashing real buds needs
the maintainer's explicit per-step approval with the full audit
trail. The UI labelling says what is true — emulator-verified, not
hardware-tested — in one line, next to the build.
