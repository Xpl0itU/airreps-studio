# Our custom firmware — independent, source-built, listed in Studio

The fork's own firmware, offered in the Studio web UI with a full
changes listing. Emulator-verified — **not tested on real
hardware**, and labelled that way in the UI.

**Independence (Task AK).** The maintainer's direction: the
custom firmware must not depend on the ULTRA firmware for code —
it implements the same changes, but every code byte traces to
the **stock** firmware (the baseline input) or to source in this
repo. No ULTRA package, segment, file content, or byte range is
a build input for code; the build runs to completion with the
ULTRA packages absent (proven, not just claimed — see the
audit). ULTRA remains a behavioural reference for the feature
set, and a non-gating parity report in CI.

**Adopted data (maintainer's adoption rule, 2026-12-15).**
ULTRA deltas — code and data — are adopted by default, unless
they would displace our own proven work (the keep-ours
exception; the MagicPairing session layer is the canonical
case). Under that rule the ROFS prompt sounds are now the
ULTRA v1.7.0 chime set, adopted as data: the 28 files are
committed in `decomp/src/data/rofs/` with a provenance record
(`adopted-ultra-v170.json` — source package, its hashes from
`docs/ultra-delta-catalogue.md` §14.0, a SHA-256 per file),
re-verified on every build, and the package audit asserts the
ROFS is exactly stock + the adopted set + our Slide_Up +
our prompt tables. Identity is not data: the .CUSTOM version
markers stay ours.

## The artefacts

| Model | Package | Version tag |
|---|---|---|
| S865 (Pro 3 V7 TB) | `public/firmware/custom/V310.1.865.10_custom_fota.bin` | `V310.1.865.10.CUSTOM.v3` |
| S705 (Pro 2 V5.3 TB) | `public/firmware/custom/V310.1.705.59_custom_fota.bin` | `V310.1.705.59.CUSTOM.v3` |
| S605 (AirPods 4 V3 TB) | `public/firmware/custom/V310.1.605.27_custom_fota.bin` | `V310.1.605.27.CUSTOM.v2` |

The suffix counts each model's own custom-build generations:
v3 for the founding models, v2 for S605. The v3/v2 generation
adds the §14.4 link-key record counter port and the adopted
ULTRA v1.7.0 chime set.

The tag is carried in the FOTA header (TLV 0x0013) and in the
NVDM FC06 record, so flashed buds report it as their firmware
version. Hashes live in the manifest (below), not in this doc —
docs drift, manifests are regenerated.

Construction (per model), all of it from stock + source:

- **CM4** — `decomp/tools/build_segment.py --baseline custom`:
  stock residue + promoted source forms + the feature changes as
  native source forms of the functions they modify + the
  MagicPairing module compiled from `decomp/src/magicpairing/*.c`
  (carrying the F3/F5 fixes, the P1–P6 any-device
  implementation, the D3 case-sounds surface below, and the
  §14.4 link-key record counter + checksum ported from the
  v1.7.0 catalogue), placed
  by the link. The stock image is the only firmware input.
- **NVDM** — `decomp/tools/nvdm_assemble.py`: the stock segment
  with exactly the records our source defines rewritten — the
  name records and the FC06 version record, driven by
  `decomp/src/data/nvdm-defaults.json`.
- **ROFS** — `decomp/tools/rofs_build.py`: stock entry records
  and untouched stock contents; the adopted ULTRA v1.7.0 chime
  set (committed data files in `decomp/src/data/rofs/` with
  their provenance record); our own synthesised Slide_Up file
  (generated from `chime-spec.json` by `generate_chimes.py`);
  the prompt tables generated from
  `decomp/src/data/prompt-tables.json`.
- **DSP0** — stock, byte-identical.
- Packing is the neutral format machinery
  (`decomp/tools/fota_pack.py`) — the custom build imports no
  ULTRA oracle code.

S605 (AirPods 4 V3 TB) joined in the S705 mould (Task BJ): the
same four feature functions as source (gate 0x08261EE0, the two
popup functions, the swipe handler — stock forms byte-verified
against the census bounds, native forms against the shipped
v1.5.0 spans), the MagicPairing module in its cave placement
form (the AT+EAUDIO cave at 0x0822FBF8, a single ATCI pointer
redirect, the tree's `airoha_605.ld` link), and a name port
shaped by this model's own stock contents: two CM4 rodata
defaults ("cc ultimate" and a trailing-space "AirPods ") both
become "AirPods", the four NAME_RESET write-length immediates
become 7, and the NVDM name records take "AirPods" (the model's
stock NVDM holds "cc ultimate" in all three name records, 357
records in total — the record policy is the other models', only
the product name differs). The ROFS decision: the model's stock
ROFS inventory and every file's contents are byte-identical to
S865's stock ROFS, so the entry-level assembly (our chimes, the
generated prompt tables, the Slide_Up insertion) carries over
unchanged — the wholesale ROFS transplant in the reference
build was its own port's shortcut, not a property of the model.
The boot gate for this model initially proved less than its
wording suggested, and the record is corrected here: the
emulator's flash model hardcoded its raw-image base from the
S865/S705 layout (whose 0xA8000-long DSP0 segment puts the CM4
segment at raw offset 0xA8000), but this model's DSP0 segment
is 0xBE000 long, so both S605 boots fetched DSP0-segment bytes
at the CM4 entry, slid through them as code, and stopped at
instruction 473 — identical traces, but over DSP0 data, never
over the boot path. Task BL derived the base from each
package's own mover table; the S605 boot now runs the genuine
reset path to the same erased-boot-region end state as the
other models' gate configuration (the registry search fault
and handler WFI park at instruction 1,447,659), with stock
and custom traces identical over the full path, and a full
rebuild refreshed the manifest's boot record (the three
package hashes unchanged). The one remaining asymmetry: no
S605 boot-region capture exists, so — as with the other
models' build gates — the erased configuration is what runs;
the mapped configuration, pinned for S865 in the emulator's
boot-acceptance tests, awaits a capture from a real S605
device. The harness battery is the functional proof for the
changed code, as on the other models.

## The v1.6.0 reference set (scope update)

The reference firmware's v1.6.0 added three behaviours. Under
the same independence rule (behavioural reference only, never a
build input), their status in .CUSTOM.v2:

- **iOS Charging Case Sounds — implemented, ours.** This one
  did not need the v1.6.0 catalogue: our own case analysis
  (`docs/case-analysis.md`, defect D3 / borrow item B1) already
  specified it, with a tested reference model
  (`emulator/aacpCaseSounds.ts`). The MagicPairing module now
  implements the AACP case-tone surface in C: the 0x31/0x40
  state push in the post-registration phase, 0x31/0x40 control
  writes with echo, the legacy `12 3A` bearer kept in sync, and
  state persisted in the module's NVKEY record (defaults
  enabled / volume 100, pre-feature records migrated in place).
  The harness battery asserts the wire bytes against the model
  (the `--case-sounds` set). Scope, as in the manifest: this
  fixes the iOS settings surface; the per-event audible gating
  (B2) remains design-only, blocked on VP-trigger disassembly,
  and the write path's reachability depends on stock's AACP
  dispatcher routing unknown control identifiers to the
  module's hook — not observable from disk, so hardware
  confirmation is pending like everything else here.
- **Mac-first iCloud Connect — already implemented** as the
  P1–P6 any-device provisioning above. The v1.6.0 delta
  catalogue (`docs/ultra-delta-catalogue.md` §13) has since
  landed and shows the reference implementation adopts the
  same design our P1–P4 introduced (accumulating split
  provisioning, host-ratchet adoption, per-class scoped
  DeleteKeys), with no Mac-first case ours lacks; ours is the
  superset and keeps the hardware-proven v1.5.0 session
  format — the v1.6.0 session-layer rewrite is the regression
  analysed in `docs/v160-regression-analysis.md` and is
  deliberately not adopted. Nothing further to port.
- **Forget-Device BLE ID rotation — already implemented**
  as the F3 fix above. The catalogue (§13) settles the
  mechanism: the reference build's rotation is its
  DeleteKeys path (zero the cloud/master identity material,
  regenerate IRK + EncKey, clear the link-key cache, rotate
  the RPA from the new IRK) — exactly our F3 behaviour, and
  ours also rotates the RPA periodically during
  advertising. No separate mechanism exists to port.

## The v1.7.0 reference set (adoption round)

Catalogued in `docs/ultra-delta-catalogue.md` §14; dispositions
per §14.8 under the adoption rule:

- **Link-key record counter + checksum (§14.4) — PORTED.**
  Implemented in our module source (`mp_lk_read_hook` /
  `mp_lk_getter_hook` in `decomp/src/magicpairing/magicpairing.c`,
  two BL trampolines per model, stock addresses in
  `airoha_targets.h`): for the Apple-vendor peer the stock
  gates identify, the module tracks a use counter and a
  rolling-hash checksum (seed 0x5A, ×31) of the peer's 6-byte
  address in the two bytes after its link-key cache. The hooked
  record read rewrites them in the one case the reference
  hooks — the read returning the stock function's 0 code at
  the modify site, selector 0, presented value not above the
  stock count byte — and the hooked getter returns counter − 1
  only while the checksum verifies. One correction to the
  catalogue's prose, from the bytes: the update fires on the
  stock read's 0 return at that site, not on a successful read.
  The harness battery carries a dedicated group for it
  (`--linkkey-counter`, 14 checks per model).
- **Chime set — ADOPTED as data.** See "Adopted data" above
  and the ROFS section below. Our Slide_Up and the prompt
  tables stay ours (the tables also byte-match the
  reference's).
- **Mac-start pairing — KEEP-OURS.** The harness
  identification named in §14.3(b) was run against the v1.7.0
  module in this repo's Unicorn harness: split provisioning
  completes there (accKey-only persists the key unprovisioned;
  a later accHint-only packet completes it) — the §13.3(a)
  accumulation design, which our P1–P6 already implements as
  the superset. The shipped v1.5.0 module, run as the control,
  does not complete split provisioning. Lead closed.
- **Forget-Device rotation — KEEP-OURS.** The same run shows
  v1.7.0 rotates identity on a full DeleteKeys (IRK + EncKey
  regenerated, cloud/FC/master cleared, RPA re-registered) —
  materially our F3. Its scoped deletes are cruder than ours
  (any typed packet clears key + hint + the link-key cache;
  no per-class scoping). Not different-and-better; lead
  closed.
- **Session framing, case sounds — KEEP-OURS.** v1.7.0 is
  back on the v1.5.0 framing our module implements, and its
  case-sounds surface is absent again (our D3 stands). The
  remaining v1.7.0 hooks are catalogue-only per §14.8.

## The dependency inventory (Phase 1 of Task AK)

Every place a ULTRA firmware artifact entered the v1 build, its
disposition in v2:

| # | Dependency (v1) | Kind | Disposition in v2 |
|---|---|---|---|
| 1 | NVDM/ROFS segments were **data ports of the shipped ULTRA v1.5.0 segments** (`patch_nvdm`/`patch_rofs` via the oracle; ROFS chimes were upstream's encodes) | input | **Removed.** NVDM assembled by `nvdm_assemble.py` from stock + `nvdm-defaults.json`; ROFS assembled by `rofs_build.py` from stock + our generated assets (below). |
| 2 | **Gate-2 byte-equality vs the shipped ULTRA segment** was the CM4 correctness gate, and the build imported the oracle for pack/NVDM/ROFS machinery | oracle + code | **Replaced.** The segment build gained a `custom` baseline whose verdict is stock-confinement against our own declared change set; packing moved to the neutral `fota_pack.py`. The Gate-2 check survives only as a non-gating CI reference (row 6). |
| 3 | Boot audit compared the custom package's emulator trace **against the shipped ULTRA package's** trace | oracle | **Replaced** by a trace comparison against the **stock** package (identical in full). |
| 4 | `decomp/src/data/rofs/` held chime/prompt files **extracted from the shipped ULTRA packages** (`extract_rofs_assets.py`) | input (in-tree) | **Removed and replaced.** The extracted files are deleted. The 14 chimes are synthesised from `chime-spec.json` by `generate_chimes.py` (original sine-tone recipes; the 48 kHz mono MPEG-1 L3 CBR format is the firmware's documented expectation, catalogue §6). The prompt tables are generated from `prompt-tables.json` (stock tables transcribed in source form + our prompt 0x2E insertion; the transcription is verified against stock mechanically at build time). |
| 5 | CI staging (`stage_corpus.py --for custom`) **decrypted the ULTRA v1.5.0 packages** to feed the custom build | input (CI) | **Removed.** The custom staging now stages stock packages + stock raws only (4 files). |
| 6 | CI verify job's ULTRA checks (v1.4.x byte-identity, Gate 2 envelope, native-form oracle check) gated the job | oracle (CI) | **Demoted to a non-gating reference report** in `verify-source-firmware.sh`: parity with the reference is useful signal about our native forms, but nothing shipped depends on it, so a divergence is reported, never gated. The verify staging still stages ULTRA raws for this report alone. The gating checks are now: stock baseline byte-identity + custom-baseline stock-confinement. |
| 7 | Manifest/UI copy framed the feature set as "ULTRA feature set (as native source)" and recorded Gate-2 audit fields | copy | **Rewritten.** Features are described as our implementations (ULTRA named only as behavioural reference); audit fields are the new gates (below). |
| 8 | `decomp/tools/repack_gate2.py` repackages the Gate-2 build and asserts segment equality vs shipped v1.5.0 | oracle (tooling) | **Kept, explicitly oracle-side.** It is a verification harness for the reference comparison, produces no shipped package, and the custom build does not use it. Same status as `verify_ultra_oracle.py` / `verify_magicpairing_oracle.py`: reference tooling, never a build path. |
| 9 | The Studio catalog's ULTRA listings (`public/firmware/*_ultra_fota.bin`) | not a build dependency | **Unchanged.** Those are upstream's product offered in the catalog, not an input to our firmware. They are also the reference packages the non-gating CI report unpacks. |

What still references a ULTRA artifact anywhere near the custom
firmware: the non-gating CI reference report (row 6) and the
oracle verification tools (row 8) — both read-only comparisons,
both outside the build path, both labelled as such.

## Phase-2 result: the CM4 needed no replacement bytes

The `custom` baseline's construction is the Gate-2 construction
with the oracle removed — and the byte comparison came out
clean: **the stock-only segment is byte-identical to the Gate-2
segment on both models** (S865 `029b5ef9…`, S705 `fc9e61da…`).
No byte differed, so no byte forced a source replacement: the
ultra150 construction already drew its residue from stock, and
the shipped ULTRA image had only ever been the comparison
target. The real artifact dependencies were the data segments
(rows 1/4) and the framing (rows 2/3/5/6/7) — exactly what this
rework removed. The v2 CM4 differs from stock in 8,012 bytes
(S865) / 8,023 bytes (S705), every one inside the 15 declared
change-set regions.

## Our data segments

**NVDM.** `nvdm-defaults.json` defines the only records we
rewrite: the three name records (value "AirPods Pro") and FC06
(the build's version tag, a parameter). The assembler parses the
stock segment, verifies every record checksum, rewrites those
payloads, and re-serialises with recomputed offsets/checksums.
The audit re-parses the packaged segment and requires the
record-level diff vs stock to be exactly that set. (As a one-off
cross-check during development, the assembler's output was
byte-identical to the old oracle port run with the same
parameters — a check, not an input.)

**ROFS.** Inventory: the stock 34 entries plus
`YFY_NT_Slide_Up.mp3` (rid 0x010E, entry record built from the
stock Slide_Normal record, inserted before `vpConfig.bin`) — 35
files, identical inventory to what the feature set needs.
Contents: 4 files are stock, carried untouched; 28 are the
adopted ULTRA v1.7.0 chime set; 3 are ours:

- The adopted set: the reference firmware's 28 prompt sounds,
  byte-for-byte from its package (24 differ from the stock
  contents; 4 are byte-identical to stock). They are the
  reference's own encodes — mostly MPEG-1 Layer III 48 kHz
  mono, two of them MPEG-2 24 kHz VBR, nine carrying ID3v2
  tags. Provenance is recorded per file in
  `decomp/src/data/rofs/adopted-ultra-v170.json` (source
  package `V310.1.865.10_ultra_v170_fota.bin`, package
  SHA-256 `a8507484…`, ROFS segment SHA-256 `b35fefee…`,
  per-file SHA-256), and the ROFS builder re-verifies every
  file against that record — hash and MP3 shape — on each
  build. The package audit asserts each packaged content
  matches its provenance hash. These are UI sounds; no
  ANC/DSP path touches them.
- Our Slide_Up, synthesised from `chime-spec.json` (the +1
  semitone counterpart of the stock down-click; MPEG-1 Layer
  III, 48 kHz, mono, CBR, whole frames, no ID3/Xing,
  silence-padded with every envelope ending at exactly zero).
  `generate_chimes.py` regenerates it byte-for-byte
  (checked). The reference's own Slide_Up content is not
  adopted.
- The two prompt tables, generated from `prompt-tables.json`:
  the stock tables transcribed entry-for-entry in source form,
  plus our insertion of prompt 0x2E (en-US maps it to Slide_Up,
  rid 0x010E; zh-TW carries flag 0). The builder proves the
  transcription on every build: generated-minus-insertion must
  byte-equal the stock table in the stock image. The resulting
  tables byte-match the reference firmware's — the same data,
  now with source provenance.

Earlier generations shipped our own synthesised 14-chime set
in the adopted files' slots; the recipes remain in git
history. The assembled ROFS is shared by all three models, as
the stock ROFS contents are byte-identical across them.

## Gates (what "verified" means for the current generation)

Per model, all asserted before the manifest is written:

1. **Stock-confinement** — the segment build's report shows
   every CM4 diff vs stock inside the declared change set (the
   regions the build itself placed from non-stock source: 4
   native-form functions, the module slot, 11 hook/pointer sites,
   the name rodata — 17 regions); the packaging audit
   independently re-diffs and re-checks. Zero ranges outside.
2. **Harness battery** — the MagicPairing Unicorn harness
   (crypto vectors, provisioning/session flow, F3/F5 fixed
   behaviour, the P1–P6 any-device set, the D3 case-sounds set,
   the §14.4 link-key counter set: 93 checks) passes against
   the module this build just
   compiled. Not skippable.
3. **Emulator boot** — the custom package's boot trace is
   identical in full to the stock package's (instructions,
   cycles, stop reason, PC). The boot path does not reach the
   changed code in the emulator's current model; the harness
   battery is the functional proof for the changed code itself.
4. **Package audit** — header SHA-256 valid, our tag in TLV
   0x0013 and FC06, chip TLV correct, TLV 0x0014 region SHA-256s
   recomputed, pack/unpack round-trip exact, DSP0 == stock,
   NVDM record diff == the defined set, ROFS inventory == stock
   + Slide_Up, and every ROFS content accounted for against an
   independent anchor: adopted chimes hash to the provenance
   record, our Slide_Up hashes to the generated manifest and
   passes its format check, the prompt tables equal the
   generated tables, everything else is byte-identical to
   stock. Any other ROFS divergence fails the audit.

## Build + audit

One entry point, from the repo root:

```bash
set -a; . ./fota-keys.env; set +a   # or CI secrets; never committed
export MP_GCC=/path/to/arm-none-eabi-gcc   # Arm GCC 15.2.x
python3 scripts/build_custom_firmware.py            # both models
python3 scripts/build_custom_firmware.py --check    # CI witness mode
```

The build refuses to list anything it has not audited.
`--skip-boot` exists for partial local runs and leaves the
manifest at `auditStatus: "pending"` — the UI then shows the
build as not fully verified. The harness battery has no skip.

## The manifest is the listing

`public/firmware/custom/manifest.json` (and its byte-identical
twin `src/lib/custom-manifest.json`, imported by the UI) is
written by the build script from the build + audit outputs — it
is the only writer. It carries the changes listing (our feature
implementations, MagicPairing, F3/F5, P1–P6, our chime/prompt
set, the DID status exactly as it stands: the legacy-record
vendor correction is opt-in and **not** enabled in this build),
per-model hashes, and the audit numbers. The Firmware tab
renders a dedicated "Custom source-built firmware" section from
it (`src/lib/customFirmware.ts` → `src/tabs/FirmwareTab.tsx`),
flashes through the same catalog flow and the same
`flashTwsFota` path as any other entry, and
`verifyInstalledFirmware` recognises the build by its active
partition hashes. `src/lib/customFirmware.test.ts` is the
listing gate: packages must parse, carry the tag, and match
every manifest hash; `emulator/customFirmware.test.ts`
smoke-flashes both packages through Studio's real flash code
against the virtual device.

## CI

`.github/workflows/pages.yml` has an independent
`firmware-custom` job (plus `scripts/ci/build-custom-firmware.sh`):
when the FOTA secrets are present it rebuilds both packages from
source — from a corpus staged with **stock packages only** — and
verifies they are byte-identical to the committed packages +
manifest. It produces no deployed artefacts and is not in the
deploy chain — a mismatch fails loudly in the job log while the
deploy serves the committed packages. Without secrets it skips
with a notice. The `firmware` verify job's gating checks are
the stock byte-identity and custom confinement checks; its
ULTRA-parity checks run as a non-gating reference report (see
the inventory, row 6).

## Safety

Nothing here changes the standing rule: flashing real buds needs
the maintainer's explicit per-step approval with the full audit
trail. The UI labelling says what is true — emulator-verified,
not hardware-tested — in one line, next to the build.
