# RESULTS — Task NL: upstream sync §22 (Studio v2.6.0 + v2.7.0)

Standing rule (2026-12-13): always merge and adapt upstream changes
to our format, direct push to the fork, never a PR; read the delta for
reusable material and report folded-in vs noted-only.

## 1. Upstream sync

Upstream head 513bd1dd1582f6f789a823352eb9ab4e7809b0dd (v2.7.0) vs
last integrated 19f50f03 (v2.5.3). Delta: 14 commits, 79 files,
+1,630/−396 upstream; +1,641/−398 as merged (the difference is the
fork-union resolutions in §2). NO new firmware packages:
`public/firmware/` untouched, zero `.bin` changes anywhere in the
batch — nothing new to byte-verify, no new PORT candidates, .CUSTOM
unchanged. The one catalogue status change (S505 iCloud Connect
graduating from tester to finished, 52e07fb2) reuses the already
bundled, already hashed files (sha256 7d50a27f…, right d2c859209…).
Catalogue §22 appended to docs/ultra-delta-catalogue.md (301ec2a7);
reuse review in the goal hidden_files
(reuse-review-2026-12-30-v270.md).

Merge: bc3fef01 on branch sync-v270, a true git merge of upstream
main into fork main at ad6b6806. Fork main then advanced during the
test phase (Task NX landing, 63dda2cd) and was merged in cleanly
before the push (68b82f4c), as in §21/NK.

## 2. Conflicts and unions (3 files, all in the Apple-mode area)

Upstream's S505 work (a6ab4156) landed on files the fork had already
extended for .CUSTOM. Resolved by hand as unions:

- `src/lib/appleModeBuilds.ts`: `repairFirmwareOk` keeps the fork's
  ULTRA-or-.CUSTOM repairable checks and gains upstream's S505
  early return (`isS505WithSwitch` on 505.190). Upstream renamed
  the hint gate to `appleModeWorthAHint`; the fork's name
  `canRepairAppleModeOn` survives as an alias (identical semantics:
  both are hides-features projects ∧ repairFirmwareOk).
- `src/lib/iphoneIdentity.ts`: upstream refactored `IdentityRules`
  from a boolean to a `needed` set. The merged interface carries
  BOTH `needed` and the fork's `fillsGaps` — identical semantics
  (`needed` is {mode, serial, model} exactly when `fillsGaps` is
  true; .CUSTOM stays fillsGaps:false, it loads records with the
  stock code) — and S505_RULES gains `fillsGaps: true` (the 505.190
  firmware sends built-in defaults for missing records).
- `src/lib/iphoneIdentity.test.ts`: import list unioned (fork's
  .CUSTOM helpers + upstream's `appleModeWorthAHint`).

Fork-feature unions verified in the merged tree and re-verified
after the fork-main re-merge: `src/i18n/de.ts` keeps the fork's
German `lab.*` keys (204 `lab.` matches, as in §21); `models.ts`
keeps the manifest-driven custom-build wiring; `race.ts`, `fota.ts`,
`firmwareVerify.ts` have ZERO diff vs the fork parent;
`emulator/` has ZERO files in the merge diff. Union-critical tests
green after both merges: iphoneIdentity 66/66, models 44/44
(110/110 together after the re-merge).

## 3. Tests — full numbers and the load problem

The box ran at load 25–55 for most of this sync (parallel tranches;
two VM restarts). Every full-suite attempt was polluted by
wall-clock timeouts; per AGENTS.md the classification went straight
to solo re-runs, never a second full run as a classification run.
Two full runs did complete or nearly complete:

- Run A (killed after stalling at load ~55): failures seen were
  race.test.ts (pre-existing, below), settingsBackup and nod —
  both pass solo (20/20, 27/27).
- Run B (completed): 203 files — 180 passed / 9 skipped / 14
  failed; tests 3,466 — 3,416 passed / 34 skipped / 16 failed.
  The 16: 1× the pre-existing race failure; 15 timeout-class
  failures across 10 files (per-test 20–30 s timeouts at 21–64 s
  wall, plus 4 suites that never loaded: the app-level 20 s
  `fetchPart` watchdog fired during transform, which took up to
  220 s under load). ZERO assertion failures anywhere.

Solo classification of every Run-B failure file (single worker,
watchdog retries): GREEN — huilianOutcome 52/52, useHuilianFlasher
32/32, setups 57/57, fotaInterrupted 74/74, fotaResume 17/17,
rules 37/37, ab1562 23/23, identityGuard 35/35, otaClient 7/7,
audioBench 6/6; plus the delta-touched files builds 38/38,
send 48/48, huilian-fota 17/17, flashGolden/submit/help-builds/
StatusPage/afterUpdate/huilianMaker in the touched batch's passed
set. RESIDUE (timeout-only, never an assertion): s52/flow (2 of
122, both "Test timed out in 30000ms"), deviceView (1, 30 s
timeout; a different test than Run B's — load lottery within the
file), settings (1, simulated YFY device answer timeout under
load 24). Controls on the pre-merge fork head ad6b6806 (worktree
ctl-v270): deviceView 18/18 green; settings could not even load
(watchdog on both tries) — the load failure is tree-independent.
None of the three residue files' failing tests touches code this
merge changed (zero delta in s52/settings/deviceView logic paths
they exercise beyond the merged models.ts, whose own tests are
44/44 green). This is the same environmental-timing class §21
recorded for two Huilian files; here it is wider because the box
load was far higher. Named, not hidden: those three files are
uncertified under today's load, everything else is certified.

Pre-existing failure (not merge-caused, not fixed by the sync):
src/lib/race.test.ts "ignores late diagnostic replies during a
subsequent user dump" — fails in Run B (165 ms, real assertion),
fails identically solo, and §21 already proved it identical on
the pre-merge fork head; the merge changed race.ts/race.test.ts
by 0 lines.

## 4. Reuse review (summary; full text in the goal hidden_files)

Folded in by the merge: S505 iCloud graduation + the
`onlyFrom`/`startVersions` generalisation; the S505 Apple-mode
facts (505.190 fills missing identity records with defaults and
truncates long ones, so the switch alone suffices; no partner
version in 0xFC06 on S505; version-keyed check excludes the S52
board); test-build "starts switched off" routing to the Advanced
Lab; the S505 demo's Apple-mode-off default (demo fidelity).
Noted only: Huilian EQ2P original-sound read via `C0 83`
(Huilian protocol, no TB/RACE analogue; the read-the-baseline and
re-read-to-verify patterns are recorded, our TB path already
reads live PEQ coefficients back); the ULTRA hiss note (DSP part
identical in every version — consistent with our DSP0
byte-identical finding, closes rather than opens a DSP hunt);
reports now requiring the model (future failed-connection
reports become usable double-connection evidence).

## 5. Push

Direct push of sync-v270 to Xpl0itU/airreps-studio main (no PR),
after the clean fork-main re-merge (68b82f4c). Verified by
ls-remote read-back and content checks on origin/main
(catalogue §22 present, de.ts lab.* keys, union helpers).
