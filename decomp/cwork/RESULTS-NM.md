# RESULTS — upstream sync §23 (Studio v2.7.1)

Standing rule (2026-12-13): always merge and adapt upstream changes
to our format, direct push to the fork, never a PR; read the delta for
reusable material and report folded-in vs noted-only. Execution
authorizations cited: 2026-12-13 (merge/adapt pre-approved),
2026-12-28/29 (all git/build/test code execution authorized).

## 1. Upstream sync

Upstream head 060fd67535b2d4507c2012245ced1d30f0c0f501 (v2.7.1) vs
last integrated 513bd1dd (v2.7.0). Delta: 4 commits (30459de5,
f9344c14, f482ca78, 060fd675), 28 files, +117/−62. NO new firmware
packages: `public/firmware/` untouched, zero `.bin` changes anywhere
in the batch (name-only diff, verified) — nothing to byte-verify, no
new PORT candidates, .CUSTOM unchanged. The S52 .27 support reuses
the already-bundled .128 package (sha256 ef100cf8…, unchanged).
Catalogue §23 appended to docs/ultra-delta-catalogue.md; reuse review
in the goal hidden_files (reuse-review-2026-12-31-v271.md).

Merge: 51c17717 on branch sync-v271, a true git merge of upstream
main into fork main at 2e444ad9 ("Task OH: RESULTS-OH"; fork had
advanced past the §22 tip during the interval, as in §21/§22).

## 2. Conflicts and unions

Zero conflicts — the merge completed with the ort strategy on the
first attempt. Fork-feature preservation verified in the merged tree
(diff vs fork parent 2e444ad9):

- `src/lib/race.ts`, `src/lib/fota.ts`, `src/lib/yfy.ts`,
  `src/lib/firmwareVerify.ts`: zero diff.
- `emulator/`: zero files in the merge diff.
- `src/lib/models.ts`: exactly one line changed — upstream's
  `fromVersions` addition of 130.6.52.27; the fork's manifest-driven
  custom-build wiring is byte-identical (custom mentions 3 = 3).
- `src/i18n/de.ts`: German `lab.*` keys intact (204 `lab.` matches,
  same as fork parent).
- package.json version: 2.7.1.

## 3. Tests

Full suite (`npm test`, merged tree): 207 test files — 196 passed /
9 skipped / 2 failed; 3,631 tests — 3,594 passed / 34 skipped /
3 failed. Duration 639 s.

The 3 failures, classified by solo re-run (single worker, 120 s
timeout) and by a control run of the same two files on the pre-merge
fork head 2e444ad9 in a scratch worktree:

- `src/lib/race.test.ts` > H22 diagnostic handoff > ignores late
  diagnostic replies during a subsequent user dump — AssertionError
  (length 2 vs 3). The known pre-existing failure from §21/§22.
- `decomp/cwork/nx/s2/install-over.test.ts` > stock .10 -> v6 and
  v5 -> v6 — AssertionError: expected 'V310.1.865.10.CUSTOM.v5' to be
  'V310.1.865.10.CUSTOM.v6'. Fork WIP: the test expects a .CUSTOM.v6
  package; v6 publication is cancelled and only v5 exists.

Control result on 2e444ad9: identical — same 2 files, same 3 tests,
same assertion messages (3 failed / 14 passed in the pair). The merge
introduced ZERO regressions: zero assertion failures in merge-changed
logic, and every merge-changed test file passed in the full run.
Residue named here and in catalogue §23, not hidden.

## 4. Reuse review (summary; full text in the goal hidden_files)

Reused: (a) update-note 0x0222 (maker restored chimes on ONE earbud)
vs 0x0322 (both) — either counts as finished only when chimes are
present; S52 update-state semantics for the emulator/virtual device.
(b) S52 .27 equivalence — same build time as maker .127, same memory
layout as .128, answers like .128, maker server sends .27→.128 with
the same files. (c) offline-copy service-worker `settled()` wait
pattern, folded in by the merge. Noted-only: (d) report-form scope
note (host UI copy, no device consequence) and the version chore.
