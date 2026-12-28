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

## Task JA refinement (format v2)

The v2 refinement re-audited the harvest against the evidence gaps
open at the end of 2026-12 and extended it to capture everything
missing that the command surface can actually take. New in v2:

- **Agent full flash** (Phase B): the whole flash of the connected
  bud via the same 0x0403 page reads (`dumpFlashRegion` from 0, the
  AB157x 8 MB span by default; a smaller physical part ends the read
  at its size boundary — 0x200000 / 0x400000 / 0x800000 — and the
  captured partial bytes are the whole part, recorded as a complete
  leg). This is the one capture that can settle whether any DSP
  module lives outside the FOTA raw image: the package image spans
  only 0x297000 of the 8 MB flash (Task IZ,
  `~/workspace/research_notes/dsp-dump-flash-20261228/report.md`).
  It also gives the first byte-for-byte comparison of on-device DSP0
  (flash [0x14000, 0xBC000)) against the packaged segment, and a
  census of all non-FOTA flash content.
- **Partner bud, read-only** (Phase B): the partner is located with
  the existing relay discovery (`RaceClient.currentPeer` /
  `getPeerDestination`, RACE 0x0D00) and read through the 0x0D01
  relay — the same 13 identity records (`readPeerNvkey`, the path
  `YfyDevice.readNameRecords` already proves on this family), its DSP
  NVKEY state (ANC status + runtime gain, A2DP latency, chime volume,
  the four custom PEQ coefficient slots, raw + parsed), and four
  flash legs (boot region, both NVDM areas, full flash) through the
  dumper's relayed page reads (`dumpFlashRegion` with a `peer`
  destination, the path the dual-cup dump UI already uses). The
  partner is never exercised and never written; a leg that the relay
  refuses is recorded as failed in the manifest — on real hardware
  that failure is itself surface evidence (relayed 0x0403 is
  implemented in-tree but was not capture-proven on AB157x before
  this). No partner connected is a recorded state
  (`partner.status: "no-partner"`), not an error.
- **Stream-state probes** (Phase C): around the ANC cycle the harvest
  records the ANC status NVKEY (raw hex + parsed runtime gain) and
  the packet log's high-water mark — before the cycle, after each
  mode step, and after the revert. ANC mode changes drive the DSP
  stream framework's hear-through transitions, and these probes are
  the host-visible shadow of those transitions: they segment
  `packet-log.json` at each transition and pin the runtime gain the
  DSP reports in each mode. There is no host-side control that opens
  an A2DP stream (playback belongs to the phone), so the ANC cycle
  remains the stream-framework exercise this surface offers.

### Needs audit — what a real pair can and cannot settle

| Open gap | Capture that would serve it | Taken by the harvest? | Can this surface take it? |
|---|---|---|---|
| DSP companion module bytes (audio loop reopening observation 1; RESULTS-IO/IQ: the word at vivid base + 0x149C8 occurs in no held file; all held images hold the same 11 DSOs) | Full-flash dump of a real stock pair, both buds, diffed against the FOTA raw image | **Yes, new in v2** (agent + partner full-flash legs) | Yes — 0x0403 page reads, direct and relayed (`src/lib/dumper.ts`) |
| Stream-open module load **order** (reopening observation 1, second half) | A runtime capture of the DSP loader's placement during a multi-stream open | No — and no phase can add it | **No.** DSP RAM and the module table are not host-readable through any surface in-tree; the firmware's DSP fault-dump facility is a speculative window only (Task IZ §2 route 4). The full-flash legs + the stream-state probes narrow the inventory half; the order half stays open |
| DSP runtime/module state at stream open | DSP RAM / register read at the transition | Partially: stream-state probes (ANC status NVKEY + runtime gain + packet-log marks) at each ANC transition | Only the NVKEY shadow. The DSP_REALTIME commands (0x0E03/0x0E06) drive handlers but expose no register-level result |
| Vendor encoding row semantics (audit I-1: r=8/r=9, maddn.s, MAC word, trace-hook word, the FE family) | A hardware differential with a consumed result, a vendor TIE definition, a symbolised build, or a licensed ISS | No | **No.** The RACE surface cannot execute chosen DSP functions or read DSP registers; a full-flash dump adds bytes, not semantics (Task IZ §4) |
| NVDM contents beyond the two captured areas | Full flash (subsumes every NVDM region) | **Yes, new in v2** (full-flash legs) | Yes — 0x0403 |
| Per-bud differences (left vs right) | Partner identity + DSP NVKEYs + partner flash legs via the relay | **Yes, new in v2** (partner phase) | Yes — `readPeerNvkey` proven on this family; relayed 0x0403 implemented, capture-proven only by the first real run |
| Calibration / security-register state (audit B-1 §5.1 item 1) | External SPI read of the security registers | No (the evidence manifest records the verdict) | **No.** Proven no host route (Tasks BO + CJ, re-verified on stock and ULTRA) |
| B-1 first-exception source (analogue/ASIC behaviour outside the digital model) | A hardware boot trace | No | **No.** Not a RACE-surface capture |
| On-device DSP0 vs packaged DSP0 byte equality (never yet compared; Task IZ §4) | Full-flash dump, DSP0 range [0x14000, 0xBC000) | **Yes, new in v2** | Yes — 0x0403 |
| S705/S605 boot-region captures (audit B-4 evidence half) | The same button on those buds | Yes (unchanged; the boot leg is model-agnostic) | Yes — those models are parked, so this is future use |

### What the first real run will and will not settle

Will settle: whether any DSP module (or anything else) lives in
flash outside the FOTA raw image, on both buds; whether on-device
DSP0 is byte-identical to the packaged segment; the complete
per-bud NVDM/identity/DSP-state difference set of a real pair; the
runtime gain the DSP reports in each hear-through mode.

Will not settle: the stream-open module load order, the vendor
encoding row's semantics, the security registers, or the B-1
exception source. Those need evidence classes this surface cannot
produce (a runtime DSP capture, vendor TIE material, an SPI read, a
hardware boot trace) — they stay open after the run, by design of
the surface, not by omission in the harvest.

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

- `manifest.json` — format `airreps-parity-harvest-v2`: `createdAt`,
  `partial`, `errors[]`, `evidenceOnly: true` (dumped material is
  evidence for comparison, never a firmware build input), a `device`
  block (firmware version + classified variant, SDK version, build
  info, model, names, serials), and `phases` — snapshot status;
  the dump record (the embedded evidence manifest, the boot-region
  leg, the agent full-flash leg — each leg `{status, file,
  startAddr, length, sha256}`); the partner record (`status`:
  `ok` / `partial` / `no-partner`, the peer destination, identity
  record count, the parsed DSP state, and the four partner legs in
  the same leg shape); the stream-state probe list; the exercise
  step list (`item/from/to/observed/status`); and the revert record
  (`attempted`, `verifiedAll`, per-item results). `files[]` lists
  the bundle contents.
- `settings-baseline.json` / `settings-after-revert.json` — settings
  snapshots in the existing `airreps-studio-backup-v1` shape, so a
  diff against the emulator's seeded state (or between the two) is
  mechanical field-by-field JSON comparison.
- `identity.json` — the 13 records as `{key, id, hex, text}`.
- `battery.json`, `packet-log.json` — as captured.
- `emulator-evidence.zip` — the existing evidence bundle, unchanged.
- `flash-boot-region_0x00000-0x14000.bin` — raw boot region bytes.
- `flash-full_0x000000-0x800000.bin` — the agent's full flash (the
  filename's end address is the captured length; a smaller part ends
  at its size boundary).
- `partner-identity.json` / `partner-dsp.json` — the partner's 13
  records (same shape as `identity.json`) and its DSP NVKEY state
  (raw hex + parsed fields, custom PEQ slots raw).
- `partner-flash-boot-region_0x00000-0x14000.bin`,
  `partner-flash-nvdm-area_0x408000-0x428000.bin`,
  `partner-flash-nvdm-area0_0x7F0000-0x800000.bin`,
  `partner-flash-full_0x000000-0x800000.bin` — the partner's flash
  legs, read through the relay.
- `stream-state.json` — the stream-state probes
  (`{point, ancStatusHex, ancRuntimeGain, packetLogEntries}`).

## Tests

`src/lib/parityHarvest.test.ts` runs the full harvest against the
simulated YFY device (`DemoTransport`, the same vehicle the settings
backup/restore tests use): full sequence with revert verified and the
device back at baseline afterwards — including the v2 assertions
(agent + partner full-flash legs with SHA-256, partner identity/DSP
capture, stream-state probe points bracketing the ANC cycle);
a no-partner run completes with `partner.status: "no-partner"` and
no error; a relay that refuses storage reads leaves every partner
flash leg recorded as failed while the agent legs, the partner NVKEY
reads and the revert stay intact; a silent ANC status key degrades
the stream-state probes to nulls without failing the harvest;
revert correctness when a setter is made to fail mid-cycle; an
aborted run changes nothing; the structural no-flash-path assertion
(extended in v2: no NVKEY-write frame builder, and no generic relay
send — the partner is reached only through the read paths); bundle
schema shape (manifest round-trip, baseline snapshot parses,
identity records present). The simulator's relay now answers inner
0x0403 page reads with the same reply shape as its direct handler,
so the partner legs are exercised end-to-end in simulation.
Full-suite results are recorded in the commit message / sync state.

No real device was available to this task: all verification is
simulator-side. The maintainer runs the button on real V7 TB hardware
himself; the first real-device run is the remaining check.
