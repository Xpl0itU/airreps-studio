# RESULTS-PG-PF3 — PF-3: Studio FOTA readiness preflight in flashGates

Branch `pg-pf3`. Commits: dc76784 (phase 0 STATE), 18431fc (phase 1 code),
9ad32d7 (phase 2 tests), this report. Files touched: `src/lib/flashGates.ts`,
`src/lib/flashGates.test.ts` only. No settings file was needed (see below).
No firmware, no package, no ledger, nothing flashed.

## What was added (all inside the incumbent `planYfyFlash`, refusal-only)

New optional plan inputs — a leg runs only when its input is supplied, so every
existing caller and test keeps its exact prior behaviour:

- `deviceVersion?: string | null` — version the connected buds report running.
- `pendingVersion?: string | null` — version of a resumable pending session.
- `battery?: Pick<BatterySnapshot, "batteryLeft"|"batteryRight"|"batteryAgent"|"batteryPartner"> | null`
  — the existing battery surface from `src/lib/battery.ts`, unchanged.
- `minChargePercent?: number` — charge floor override (configuration idiom:
  flashGates has no settings file of its own; its configuration surface is
  optional plan inputs, cf. `testerBaseOk`, `packageWithheld`. No extra file
  was touched for the floor.)

New refusal codes (incumbent style, code not sentence):

- `pending-version-conflict` — a pending session holds a different build than
  the loaded package. A pending session for the same build passes (the resume
  case). Checked first among the new legs.
- `offer-not-newer` — package does not advance past the buds' running version:
  numerically older, or the identical build (same dotted number AND same
  suffix). Same number with a different suffix (a `.CUSTOM` package over the
  stock build of that number) is a different build and passes. Unreadable
  versions skip the leg (some buds report none; the incumbent
  `tester-other-version` refusal already covers builds that name a base).
- `charge-too-low` — lowest readable bud level (left/right, else agent/partner)
  is below the floor.
- `charge-unknown` — a battery snapshot was supplied but holds no readable bud
  level (including `battery: null`): fail-closed, the floor cannot be proven.

Both-buds leg: the plan input already carried `partnerLinked`, already enforced
for the dual-cup, left+right-pair and AB156x routes. The one gap was the final
`tws` fallback (unified AB157x image, mirrored to both buds), which returned ok
with the partner unlinked. It now returns the existing code
`pair-needs-partner`. This is the one behaviour change to an existing route.
The single-unit Max-headset route is untouched (one device, no partner exists).

Version comparison is a small self-contained dotted-numeric comparator inside
flashGates.ts (missing parts = 0, suffix compared only for build identity).
`models.ts`'s `readBaseVersion` was NOT reused: models.ts imports flashGates,
so importing back would be a cycle.

## Charge floor default

`DEFAULT_MIN_FLASH_CHARGE_PERCENT = 50`, exported from flashGates.ts.
Status: a chosen Studio default, picked conservative. Apple evidence
(SPEC-bud-case-pair §2 hop 3) proves readiness is charge-dependent; it gives
no TB number, and 50 is NOT presented as Apple's. Overridable per plan via
`minChargePercent`.

## Checked and deliberately NOT changed

- `fotaResume.ts`: stores no version (resume is keyed by file bytes + unit).
  The pending leg therefore consumes a `pendingVersion` the caller derives
  from the staged package; fotaResume itself needed no change and was not
  touched (also outside the file boundary).
- `battery.ts`: `BatterySnapshot` already carries every level needed; the case
  level is deliberately not gated (the buds are what get written).
- Caller wiring (`src/firmware/useTbFlasher.ts`): outside the boundary. The
  screen does not yet pass the new inputs, so in the shipped UI the new legs
  are dormant until a caller supplies them; existing screen wording owns any
  new refusal text when wired. The preflight weakens no standing gate: it can
  only add refusals in front of the existing routes.
- Lid state (Apple's second readiness input): no TB battery/connection surface
  exposes case-lid state to flashGates; not modelled, not faked.

## Proof (exact commands, full counts)

Node modules borrowed via symlink from `../fork-rewrite/node_modules`
(same package.json; symlink removed before commit, never committed).

Targeted (affected + neighbouring fota/flash suites):
`rtk test -- ./node_modules/.bin/vitest run src/lib/flashGates.test.ts src/lib/fotaResume.test.ts src/lib/fotaInterrupted.test.ts src/lib/batteryHistory.test.ts src/lib/models.test.ts src/lib/catalogFlashable.test.ts`
→ Test Files 6 passed (6); Tests 239 passed (239).

Full suite: `rtk test -- ./node_modules/.bin/vitest run`
→ Test Files 5 failed | 193 passed | 9 skipped (207);
  Tests 3 failed | 3566 passed | 34 skipped (3603).
All failures verified pre-existing / environmental, none from this change:
- `decomp/cwork/nx/s2/install-over.test.ts` (2 tests, stock .10 -> v6 and
  v5 -> v6: the known pair expecting the cancelled v6 package) and
  `src/lib/race.test.ts` (1 timing test) fail identically on the clean tree
  (stash baseline rerun: same 3 failed, 28 passed).
- `flashTexts.test.ts`, `hosting.test.ts`, `platform/texts.test.ts` failed to
  collect in the full run only because the borrowed node_modules symlink was
  removed mid-run by this worker; with the symlink intact they pass
  (rerun of the 5 suspect files: 3 passed files, only the 3 pre-existing
  test failures above remain).

Typecheck: `./node_modules/.bin/tsc -b` → 192 errors, ALL in `e2e/*.e2e.ts`
(playwright-core types absent from the borrowed node_modules), zero in `src/`;
identical 192 on the clean tree (stash baseline).

New tests added: 6 cases in flashGates.test.ts (tws partner leg; PF-3 describe
block: all-green three-way, offer-not-newer incl. same-number-different-build
and unreadable-skip, pending conflict/resume/none, charge below/at/above +
custom floor + role fallback, charge-unknown incl. skipped-when-absent).
