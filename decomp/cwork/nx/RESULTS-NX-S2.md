# RESULTS-NX-S2 — Package-level stress on the JV3 .CUSTOM v6 CANDIDATE (Task NX, Scope C(ii))

Test only; nothing was fixed. Worktree `~/workspace/airreps/nx-s2-wt`,
branch `nx-s2` at `origin/jv3` (`ca3e16969`). Artefacts in
`decomp/cwork/nx/s2/`.

Artefact under test: S865 candidate package
`public/firmware/custom/V310.1.865.10_custom_fota.bin`, sha256
`997abfc2ef8a792dc7ffc05ba1405180ba33fcf10aa907e884648eec287b1b76`,
1,619,712 bytes — re-derived this run by `s2/unpack.py` (log
`s2/unpack.log`); stock .10 control sha
`47e72be03d235be7607bf3ec632df9a8120a7c6a1815623709a33dbfcad44615`
(matches the fota_pack config digest); v5 control extracted from
`origin/main`, sha
`2bf34988bfe18fe7eb3493b12a6f743690f71e137e62f1e88da06ed856df46ee`.

Expectation correction, recorded: the brief's pinned boot figure
(24,002,675 insns) is JV3's *noaudio revert* boot. JV3's pinned
candidate profile (RESULTS-JV3 §6 + `decomp/cwork/jv3/boots/full3/boot.json`,
used here as the expectation, per the brief's own instruction to read
the exact figures from those sources) is **20,216,853 instructions /
50,000,001 cycles / reason `budget` / end PC `0x826934c`**, exactly one
fault event (BusFault exc 5, read of `0x1c20b608` at PC `0x081e50d2`,
cycle 6,938,000 — stock's own event).

Boot runner (S1's route, not reinvented): packages unpacked with
`decomp/tools/fota_pack.py` (`s2/unpack.py`), boots run with
`npx -y tsx emulator/cli.ts --pkg <pkg> --raw <unpacked.raw> --json`
(default 50,000,000-cycle budget). Vitest legs used the worktree's
`node_modules` (symlinked from the `jv3` worktree's install; package.json
and lockfile are identical there — an `npm ci` attempt under box load
did not complete and was abandoned for the symlink).

Routing note: per the maintainer's 2026-12-30 12:13 routing change,
`ctx_execute` was attempted for the boot batch; the Context Mode
server answers within a 120 s cap and a single boot takes ~2 min at
solo load (far longer under the box load recorded below), so the call
timed out at the server while its child completed boot 13 cleanly.
The remaining batches therefore ran as background exec with output to
files, and all verdict-deciding evidence was read back in full
directly. No proof was truncated by routing.

Box load throughout legs 2–3 was extreme (load average 20–43 on
1.5 shared CPUs, sibling NX work running); every load-class failure
below is documented with its solo re-run, per the standing rule.

## Leg 1 — Repeated boots (N=20, candidate)

Command: `s2/run_boots.sh` + resumption batches (log
`s2/run_boots.log`, all 20 exits 0; one batch was interrupted by a
runtime restart after 8 boots and resumed from boot 09, and boot 13
completed via the ctx_execute child described above).

- **20/20 byte-identical**: one distinct sha256 across the 20 full
  JSON reports (`0141e4645b2525bc9ca6498de71af04e2ca553aea14fecc69c81a2b072f36708`).
- **20/20 deep-equal to JV3's pinned `full3/boot.json`** on every
  field, including the full `mmioFirstTouch` list: 20,216,853 insns /
  50,000,001 cycles / `budget` / PC `0x826934c` / SP `0x142411b8` /
  sole fault event as pinned above.
- Divergent cycles: **none. No finding.**

Artefacts: `s2/boot-v6-01..20.json`.

## Leg 2 — Studio emulator smoke suite

Command: `npx vitest run emulator/ src/lib/customFirmware.test.ts`
(full output `s2/smoke-suite.log`), on this branch (the suite sees
the v6 candidate).

First (parallel, under load) run:

```
Test Files  9 failed | 16 passed | 9 skipped (34)
Tests       6 failed | 330 passed | 34 skipped (370)   Errors  4
```

Failure inventory of that run: 5 test timeouts (audioLoop probe
corpus 30 s, evidenceBundle register entry 30 s, cm4 watchpoints
30 s, cm4 AES-SIV 60 s, mmioTriage DSP window 50 s — all "Test timed
out", no assertion), 4 suite-load failures (emulator/customFirmware,
settingsBackup, dspControls, audioBridge — ViewLoadError 20 s /
vitest-worker fetch timeouts), 4 unhandled vitest-worker RPC
`onTaskUpdate` timeouts, and 1 deterministic assertion failure
(src/lib/customFirmware catalog, below).

Solo re-runs (standing rule; logs `s2/smoke-solo-*.log`,
`s2/smoke-solo2-*.log`, `s2/smoke-solo3-*.log`):

- `emulator/evidenceBundle.test.ts`: **4/4 pass**.
- `emulator/mmioTriage.test.ts`: **17/17 pass**.
- `emulator/dspControls.test.ts`: **7/7 pass**.
- `emulator/audioBridge.test.ts`: **5/5 pass** (after two suite-load
  ViewLoadError attempts).
- `emulator/settingsBackup.test.ts`: **5/5 pass** with
  `--testTimeout=600000` (first solo attempt: the one backup test
  timed out at its 60 s limit having run 97 s, no assertion; second
  attempt died at suite load).
- `emulator/audioLoop.test.ts`: **14/14 pass** with
  `--testTimeout=600000` (the probe-corpus test needs >30 s under
  this load; S1 measured it at 6.6 s). Vitest exit code was 1 solely
  from an unhandled worker RPC `onTaskUpdate` timeout — zero test
  failures.
- `emulator/cm4.test.ts`: **68 passed / 1 skipped / 0 failed** with
  `--testTimeout=600000` (same RPC-only exit-code pollution).

Deterministic failures (NOT load class) — **FINDING F1 (branch
state, not candidate bytes)**:

- `src/lib/customFirmware.test.ts`: 4/5 pass solo; the catalog test
  fails identically in both runs:
  `AssertionError: expected [ 's865-865.10-custom' ] to deeply equal
  [ 's605-605.27-custom', …(2) ]` — the branch manifest
  (`src/lib/custom-manifest.json`, tagSuffix `.CUSTOM.v6`) contains
  only the S865 entry, while the test expects the three-model
  v5-era catalog. The S865-specific test passes in full: "S865:
  package parses, is tagged ours, and matches every manifest hash".
- `emulator/customFirmware.test.ts`: suite setup throws
  deterministically, solo, in 2 ms of test time:
  `Error: custom manifest has no entry for S705`
  (`emulator/customFirmware.test.ts:31`).

Both are the same root: JV3 built the v6 candidate for S865 only and
publication (models.ts entries + all-model manifest) is HELD for NX
clearance (RESULTS-JV3 §7). The branch's catalog/generation-pin tests
were not adapted to that held state, so they are red on `jv3`
regardless of the candidate's correctness. No test that exercises
the v6 package itself failed on any run.

## Leg 3 — Install-over paths (emulator flasher)

Route: `flashTwsFota` + `RaceClient` + `VirtualTbDevice` (S1's
route), harness `s2/install-over.test.ts` adapted to the v6 tag.
Per path: package parses (header SHA valid, AB1571-compatible,
version `V310.1.865.10.CUSTOM.v6`, project S865), flash reaches
`ready-to-commit`, commit completes (`complete` stage), device
disconnects, **NVKEY 0xFC06 read-back = `V310.1.865.10.CUSTOM.v6`**.

- stock .10 → v6: **PASS** (`s2/install-over-stock.log`, 148 s under
  load).
- v5 → v6: **PASS** (`s2/install-over-v5-rerun3.log`, 47 s).

Load history, for the record: the first combined run died at suite
load (ViewLoadError); the second hit the harness's original 180 s
per-test timeout on both cases with no assertion failing (the first
case's reported duration was 270 s — the timeout itself fired late
under load); per the standing rule the harness timeout was raised
to 900 s (test-only change, in the committed harness) and each case
was re-run solo: stock passed first try, v5 passed after three
further suite-load ViewLoadError/fetch-timeout attempts. No path
was NOT RUNNABLE; nothing was simulated. Post-install boot verdict
for the installed bytes: leg 1, 20/20 clean budget boots of the
identical package.

## Leg 4 — In-situ diff (script `s2/segdiff.py`, output `s2/segdiff.log`)

Segments sliced from the unpacked images at the fota_pack 865
bounds (DSP0 / CM4 / NVDM / ROFS).

(a) Candidate CM4 vs stock .10 CM4, against JV3's declared change
set (`decomp/cwork/jv3/on-report-2.json`: 203 regions, merged 200):

- **954 diff ranges / 23,352 diff bytes, 0 ranges and 0 bytes
  outside the declared change set** — digit-identical to JV3 §6's
  own figures. Confinement PASS, independently re-derived.
- Whole-image: DSP0 0 diff bytes (sha-equal); NVDM 1,283 diff bytes
  (JV3 §6: changed records exactly {3901, F202, F203, FC06}); ROFS
  193,821 diff bytes vs stock but **0 vs v5** (the custom ROFS is
  carried unchanged from v5, as JV3 §6 recorded).

(b) Candidate CM4 vs v5 CM4: **265 diff ranges / 9,270 diff bytes**,
classified by range containment:

| class | bytes |
|---|---|
| new placements (v6 change-set regions absent from v5's) | 2,688 |
| MP module region `0x822f300` (8,064 B span; C→Rust swap) | 6,488 |
| `0x08210a60` span (88 B span, 70 diff bytes) | 70 |
| shared hook/pointer regions (declared in both change sets) | 24 |
| **other / unexplained** | **0** |

- The `0x08210a60` span in the candidate is **byte-identical to
  stock** over the full 88 B span (v5's span is not) — the brief's
  "reverting to stock" class, verified byte-for-byte.
- The 24 shared hook/pointer bytes sit in the eleven 4 B
  `source-hook`/`source-pointer` regions declared in *both*
  generations' change sets (0x8219038, 0x8219246, 0x821e724,
  0x825aa72, 0x825ae30, 0x825afc8, 0x825bae0, 0x825f67c, 0x827b5f0,
  0x83118d0, 0x8311950) — retarget values for the changed module /
  placements, all inside declared regions of both builds.
- NVDM v6-vs-v5: 2 diff bytes (the FC06 `.CUSTOM.v5`→`.CUSTOM.v6`
  tag byte + record checksum, as in S1's v4→v5 leg). DSP0 and ROFS
  v6-vs-v5: 0 diff bytes.

Every expected class is present and nothing else is. **No finding.**

## Findings summary

- Leg 1: none (20/20 deterministic, deep-equal to JV3's pinned
  profile).
- Leg 2: **F1** — two catalog/manifest tests are deterministically
  red on branch `jv3` because the manifest carries only the S865 v6
  entry while publication is held (JV3 §7); branch/test state, not
  candidate behaviour. Every other full-run failure was load-class
  (test/suite-load timeouts at load average 20–43) and is green on
  solo re-run, several requiring raised test timeouts; two solo
  runs show vitest exit code 1 from worker RPC timeouts with zero
  test failures, reported as observed.
- Leg 3: none (both install-over paths complete, version read
  back); the 180 s harness timeout is too small for this box's
  current load and was raised to 900 s in the harness.
- Leg 4: none (diff confined to JV3's declared set; v6-vs-v5 fully
  classified, 0 unexplained bytes).

## Limits

- Emulator/virtual-device numbers only; nothing flashed, no
  hardware claim.
- Leg 2's full-suite run was taken under heavy sibling load; the
  solo re-runs are the load-clean evidence. A full-suite solo
  re-run was not repeated (per-file solo re-runs instead, per the
  standing rule — same as S1).
- The unpacked raw images and the extracted v5 package are
  regenerable (`s2/unpack.py`) and are not committed; all boot
  JSONs, logs and scripts are.
