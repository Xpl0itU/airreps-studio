# RESULTS-JB — S865 .CUSTOM v4 build from the integrated C tree

Task JB, 2026-12-28. The maintainer approved this build explicitly
(2026-12-28, tapped option: "Build S865 v4 now from the C tree, and
commission the Rust→package path for v5"). Building and publishing to
the repo/site exactly as v3 was is authorised. Flashing is NOT
authorised by this task and nothing was flashed; flashing remains a
separate per-step decision.

## 1. Build provenance and isolation

- Built in a pristine detached checkout of origin/main HEAD:
  `~/workspace/airreps/jb-build` at commit
  **cc72d4c40ab314bf548a05f67e125459b4438561** (an IR5 checkpoint).
  The dirty main tree (8 tranches in flight) was never a build input.
- Witness check first: `scripts/build_custom_firmware.py --check`
  in the pristine tree reproduced all three committed packages and
  the manifest byte-identically — "check OK: rebuild matches the
  committed packages + manifest" — so HEAD's tree and toolchain
  reproduce v3 exactly before any v4 change was made.
- Env: FOTA_KEY_HEX/FOTA_IV_HEX sourced from the gitignored
  `~/workspace/airreps/work/fota-keys.env` (values never printed);
  MP_GCC = Arm GCC 15.2.1; CHOKIDAR_USEPOLLING=1; harness Python =
  decomp-tools venv.

## 2. Version string

The manifest/stock-tag convention gives the stock tag
`V310.1.865.10` (fota_pack.MODELS), so the v4 generation tag is
**`V310.1.865.10.CUSTOM.v4`**. The brief's suggested
`V310.1.865.11.CUSTOM.v4` does not match that convention (the .10 is
the stock package's own version field, not a counter we increment);
the manifest-derived string was used. Package filename unchanged:
`V310.1.865.10_custom_fota.bin`. Label: "Emulator-verified — not
tested on real hardware", auditStatus "verified".

Script edits (made in the pristine tree, carried into the release
commit): in `scripts/build_custom_firmware.py` — TAG_SUFFIX
`.CUSTOM.v3` → `.CUSTOM.v4`; MODELS["865"]["tag_suffix"] →
`.CUSTOM.v4` (705 stays v3, 605 stays v2); the MODELS comment block
gained the v4 generation note; one stale changes-listing clause
corrected ("S865: 999 functions are byte-identical source" → the
full-census figures: 7,238 in C of 11,228 active census).
`tagSuffix` in `src/lib/customFirmware.ts` is a type-only field,
never validated at runtime, so the bump is safe there.

## 3. The v4 package

- **S865 v4: 1,616,128 bytes, SHA-256
  `427ff193d836a2e26fbbab6d6117a0035642074b485d898d09e3ff928ed2337d`,
  tag `V310.1.865.10.CUSTOM.v4`.**
- CM4 segment sha256
  `3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148`
  — byte-identical to v3's CM4 segment.
- Manifest twins (`public/firmware/custom/manifest.json` and
  `src/lib/custom-manifest.json`) byte-identical to each other,
  sha256 `4365739df6f67700b7d6c02eb10644a7b81052eefc7b27c4443558b18b9264a0`;
  top-level tagSuffix now `.CUSTOM.v4`.
- S705/S605: their rebuilt packages came out byte-identical to the
  committed ones (S705 `b63d2eb8438a07993020d9ae7c00b0379d8ce7de26c65e9c0ce0d59165c9038f`,
  S605 `0f19df7b5b0efccae70d633336f81c73e2666f7438f656c4c135919ea2ab626e`);
  not rebuilt in substance, manifest entries unchanged, per the
  parked-models rule.

## 4. Gates (all from the v4 build run, log jb-build-v4.log)

- Stock confinement: PASS — the custom segment differs from stock
  in exactly 17 change-set regions / 8,012 bytes, 0 bytes outside
  the proven placed set (placed set: 1,002 functions; provenance
  source 305,442 B, module-c-source 8,064 B, source-native 300 B,
  hooks/pointers/data ~52 B; residue 1,377,790 B = 81.4% stock).
- MagicPairing harness battery: 93/93.
- Emulator boot trace identical to stock (24,002,595 instructions,
  50,000,001 cycles, stopReason budget, pc 0x4000920).
- Package audit: header SHA-256 valid; TLV 0x0014 region SHAs
  recomputed and matching; round-trip decrypt/re-extract exact;
  DSP0 == stock; NVDM diff vs stock exactly {3901, F202, F203,
  FC06}; ROFS asserted per-content — 35 files (3 ours, 28 adopted
  ULTRA v1.7.0 chime contents, stock remainder), ROFS sha256
  `f4cca883…` identical to v3.

## 5. Content delta v4 vs v3 (the "ALL changes" enumeration)

Measured by unpacking both packages and diffing segment by segment
(v3 package extracted from git HEAD):

- CM4: identical. DSP0: identical. ROFS: identical.
- NVDM: differs in exactly **2 bytes** — the FC06 version-tag byte
  ('3' → '4', NVDM segment offset 0x813) and the FC06 record
  checksum byte (offset 0x814: 0x1b → 0x1c).
- Package header: differs only in the knock-ons of the tag
  (version TLV 0x0013, header SHA-256, TLV 0x0014 NVDM region
  hash). Total package size identical (1,616,128 B).

Per-category placed-byte delta vs v3 — **empty in every category**,
stated plainly:

- Conversions landed since v3 (the full-census programme reaching
  7,238 in C of 11,228 active census): zero placed bytes. The
  ~6,236 conversions outside the custom baseline's 1,002-function
  placed set are proven in the whole-segment stock-baseline build
  but are not placed into the custom package — true for v1–v3 and
  still true for v4.
- Readability rewrites (IJ–IJ4 C-semantic, IJ5/IJ7/IJ8 C-byte):
  zero placed bytes — the placed functions compile to identical
  section bytes from the rewritten sources (the same CM4 sha
  3996c307… every tranche's confinement rebuild reported).
- Optimisation keeps (IE −120 B candidate set, IG's gcc15@-Os
  keep): zero placed bytes in this package (none of the kept
  records is in the placed set).
- Declaration fixes (IG/IH): zero placed bytes.
- Clean-name migrations (IS renames, IT registry pilot): zero
  placed bytes (same section bytes; the built sha never moved).
- Rust ports (IR–IR4, 209 records): not in this package by
  construction — no Rust→package build route existed at build
  time. That route is the commissioned v5 work.

v4's substance: the current integrated tree re-audited end-to-end
under the new generation tag, with the placed functions' sources
now the current (rewritten, renamed, declaration-fixed) ones. A
package whose placed bytes actually carry the full C tree and the
Rust ports is the v5 build, behind its own flag-before-package
list and approval.

## 6. Site build and test suite

Environment note: the box is a ~1.5-core / ~6 GB shared cgroup with
multiple tranche workloads (ae2run daemons, other chats' compiles)
running throughout; the monolithic `npm run build` (tsc -b) was
OOM-killed three times in the type-check phase and vite build was
killed in the transform phase (OOM, then SIGTERM) under that
contention. The build was therefore verified in split form in the
pristine tree (after a real `npm ci`, which the tree needed — the
first attempt's 188 errors were all in e2e/** and traced to a
missing playwright-core when node_modules was borrowed):

- Type-check, src program (`tsc -p` over src/**): exit 0, 0 errors.
- Type-check, e2e program: 0 errors in e2e/**; the only errors
  (5, in src files) are an artefact of the split config — the
  e2e-only program does not pull in src/vite-env.d.ts's
  `/// <reference types="vite/client" />`, which the src program
  (exit 0) includes.
- Full test suite (vitest run, 2 workers), figures from its own
  completion notice: **Tests 8 failed | 3,227 passed | 34 skipped
  (3,269); Test Files 14 failed | 173 passed | 9 skipped (196)**,
  duration 2,724.92 s, plus 2 unhandled worker-start timeouts
  (emulator/audioLoop.test.ts and src/s52/onlyWay.test.ts never
  started). Classification by solo re-runs (convention: straight to
  solos, never a second full run):
  - Release-caused (2): the generation pins —
    src/lib/customFirmware.test.ts ("lists exactly the three
    source-built models…", hardcoded ".CUSTOM.v3" for S865) and
    emulator/customFirmware.test.ts (smoke flash expecting
    "…CUSTOM.v3"). Both fixed (S865 → v4; comment updated) and
    pass solo: 7/7 and 3/3 — the smoke flash flashes the v4
    package end-to-end on the virtual device and reboots into
    V310.1.865.10.CUSTOM.v4.
  - Contention/environment class (all pass solo): controls 30/30,
    useBluetrumFlasher 6/6, identity 11/11, parityHarvest 4/4,
    flashTexts 19/19, catalogFlashable 59/59 (first solo attempt
    died at load on the 20 s ViewLoadError under load), fotaResume
    17/17, FirmwareTab.ios 2/2, lab 25/25, EqTab 4/4, chimes 36/36,
    audioLoop 14/14, onlyWay 47/47, huilianOutcome 35/35 (first
    solo attempt died on a transient ENOSPC during transform;
    disk verified 146 GB free).
  - Net: after the two generation-pin fixes, every test file in
    the suite passes; the full-run failures were the two pins
    plus the known contention class, each convicted by its solo
    re-run.

## 7. Commits

- Release commit **f173018d** (pushed; in origin/main): the v4
  package, both manifest twins, and the build-script bump —
  exactly 4 files; each staged file's sha256 verified against the
  pristine build's outputs before committing.
- Test-pin commit **1c9d717b** (on local main): the two
  generation-pin test updates. Its push raced the parent's
  parallel integration pushes (origin/main advanced with IR6/IU
  folds in the meantime; local main and origin/main currently
  diverge by a few integration commits). It is in local main's
  history and rides the parent's next fold; nothing was
  force-pushed.
- This RESULTS file is committed on local main on the same basis.

## 8. Incidents

- First `--check` run was killed by a runtime restart with no
  confirmed result; recovered by inspecting state and re-running
  in full (PASS).
- First worktree attempt in /tmp failed (512 MB tmpfs: "Could not
  reset index file to revision 'HEAD'"); the workspace path was
  used instead.
- Site-build saga as in §6 (symlinked node_modules →
  playwright-core gap → npm ci; repeated OOM under shared-cgroup
  contention → split verification).

## §gates

(a) Gate figures above are read from the build's own report/log
    artefacts, not from summaries. (b) Package/manifests: sha256
    of every committed artefact verified byte-equal to the
    pristine build's outputs. (c) Sources staged for the release
    commit were exactly the 4 release files. (d) Name-scrub: no
    maintainer personal name anywhere in this file or the commit
    messages. (e) Confinement rebuild PASS is the build's own
    gate (§4). Nothing flashed; no DSP content changed; S705/S605
    untouched in substance.
