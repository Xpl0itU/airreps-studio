# Parity evidence harvest (Task GO)

One button in the Lab tab's Firmware Dumper — **"Capture parity
evidence (full harvest)"** — collects, from a connected real
TigerBuilder device, everything the fork's emulator and firmware work
can use to verify parity against the real V7 TB (and the other YFY
models the dumper already supports). Implementation:
`src/lib/parityHarvest.ts` (`runParityHarvest`), UI:
`ParityHarvestButton` in `src/tabs/LabTab.tsx`, next to the existing
emulator-evidence button.

## Upstream first

Upstream advanced from the previously integrated `eb45c033`
(v1.16.8) to `ceddc93c` (v1.17.1): 15 commits, v1.16.9–v1.17.1 —
ULTRA v1.8.0 Test 1 for Pro 3 V7 TB offered to testers, a serial-length
identity fix (the firmware drops model + serials when 0xFB01 exceeds
the length it accepts), BLE connect/retry cleanup (link state read
from the device's own GATT object, pending-setup release), Max
factory names kept out of identity restores, 5.2 TB version acceptance
for the test builds. Merged in an isolated clone; one conflict
(`src/lib/firmwareVerify.ts`) resolved as a union — upstream's
knownBuilds/catalogEntries split kept, sourced from the fork's
`CATALOG_WITH_CUSTOM` so custom builds stay recognized and tester
builds are recognized when installed but never recommended. All fork
surfaces preserved (emulator, custom manifests, `fotaResume`,
`budSimulator`, dumper presets, CATALOG_WITH_CUSTOM).

Reuse review (detail in the goal's hidden reuse-review file): the
serial-length facts and the BLE/transport fixes land in-tree via the
merge; the ULTRA v1.8.0 Test 1 package is catalogue material for the
ULTRA delta track (a binary, not a build input). Nothing upstream
added a new dumper or logging surface — the harvest is built entirely
on the fork's existing surfaces below.

## Surveyed surface (what already existed)

- **Identity**: the 0xFB00–0xFB24 record set (`IDENTITY_RECORDS` in
  `iphoneIdentity.ts`: mode, serial, serial L/R, model, maker, build,
  extra) plus the name records 0xF202/0xF203/0x3901, the user-config
  record 0xFB05 and the firmware-version record 0xFC06.
- **Settings**: the full YFY settings read (`YfyDevice.readSettings`,
  ~40 fields with supported-flags) and the settings-backup capture
  (`captureYfySettingsBackup`), which adds the DSP NVKEY reads (A2DP
  latency, chime volume, ANC runtime gain) and the custom PEQ slots.
- **Bulk reads**: the RACE 0x0403 storage dumper — both NVDM areas and
  the security-register verdict via `dumpEmulatorEvidence`, the boot
  region via `dumpBootRegion`, plus the preset ranges.
- **State**: battery snapshot (bud/case levels, charging, role).
- **Logs**: the session's RACE packet log (`RaceClient.onLog`;
  private NVKEY replies are redacted by the client itself).
- The flash security registers have no host route (proven earlier);
  the embedded evidence manifest records that verdict, as before.

## What the button captures

Phase A — snapshot (read-only): the settings-backup snapshot
(settings + DSP + custom PEQ slots + device block), the 13 identity /
name / config records (hex + printable text), the battery snapshot.

Phase B — dump (read-only): the emulator-evidence bundle (both NVDM
areas + its manifest) nested byte-for-byte, and the 80 KB boot region.

Phase C — exercise + revert: ANC mode cycled through every mode other
than the current one; the EQ preset advanced to the next slot; each
supported toggle flipped once (case chime, game mode, conversation
awareness, adaptive ANC, vivid transparency, in-ear detection). The
observed state after each change is recorded. Then the Phase A
snapshot is restored and every exercised item is verified by re-read.

Plus the harvest's own RACE packet log (capped at 20,000 entries).

## Revert contract

- Nothing is exercised unless Phase A captured its current value
  first; without a baseline snapshot the exercise phase is skipped.
- The revert runs in a finally path — a failed step, a failed dump or
  an abort still reverts, and still yields a bundle (marked partial).
- The restore is the existing settings restore with the Bluetooth
  name and custom PEQ slots excluded (the harvest never changes them,
  so it never writes them). NVKEY writes occur only inside that
  restore, putting back values this harvest changed, to the captured
  originals.
- Verification is a fresh settings capture after the restore: the
  manifest carries a per-item `{baseline, afterRevert, verified}`
  record and an overall `verifiedAll`.
- No flash path: the harvest module never calls a FOTA / flash-write
  / erase API — asserted structurally by a test that scans its source
  for `writeNvkey`, FOTA-module imports and storage program/erase
  commands. Dumping is read-only (0x0403 page reads).

## Bundle schema

`airreps-parity-harvest-<timestamp>.zip`, a stored ZIP
(`src/lib/zipStore.ts`) containing:

- `manifest.json` — format `airreps-parity-harvest-v1`: `createdAt`,
  `partial`, `errors[]`, `evidenceOnly: true` (dumped material is
  evidence for comparison, never a firmware build input), a `device`
  block (firmware version + classified variant, SDK version, build
  info, model, names, serials), and `phases` — snapshot status,
  the embedded evidence manifest + boot-region leg, the exercise
  step list (`item/from/to/observed/status`), and the revert record
  (`attempted`, `verifiedAll`, per-item results). `files[]` lists the
  bundle contents.
- `settings-baseline.json` / `settings-after-revert.json` — settings
  snapshots in the existing `airreps-studio-backup-v1` shape, so a
  diff against the emulator's seeded state (or between the two) is
  mechanical field-by-field JSON comparison.
- `identity.json` — the 13 records as `{key, id, hex, text}`.
- `battery.json`, `packet-log.json` — as captured.
- `emulator-evidence.zip` — the existing evidence bundle, unchanged.
- `flash-boot-region_0x00000-0x14000.bin` — raw boot region bytes.

## Tests

`src/lib/parityHarvest.test.ts` runs the full harvest against the
simulated YFY device (`DemoTransport`, the same vehicle the settings
backup/restore tests use): full sequence with revert verified and the
device back at baseline afterwards; revert correctness when a setter
is made to fail mid-cycle; an aborted run changes nothing; the
structural no-flash-path assertion; bundle schema shape (manifest
round-trip, baseline snapshot parses, identity records present).
Full-suite results are recorded in the commit message / sync state.

No real device was available to this task: all verification is
simulator-side. The maintainer runs the button on real V7 TB hardware
himself; the first real-device run is the remaining check.
