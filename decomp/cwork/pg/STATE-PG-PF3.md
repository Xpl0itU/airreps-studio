# STATE-PG-PF3 — PF-3 Studio FOTA readiness preflight (flashGates)

Branch `pg-pf3`, worktree `~/workspace/airreps/pg3-wt`. Worker under PG coordinator.

## Design authority
- PF RESULTS-PF §2 PF-3 (branch pf-apple2): extend flashGates plan input with
  device version vs package version vs resumable pending version, both-buds-present,
  charge floor from battery.ts BatterySnapshot; coded refusals only; no new flasher/write path.
- SPEC-bud-case-pair §2 hops 3-4 + §5.3: offer vs current AND pending comparison,
  readiness = function of charging/lid state, `Deny %s(%u) offer` first-class,
  interruption leaves pending bank unselected.

## Incumbent findings (checked, phase 0)
- flashGates.ts: planYfyFlash pure, codes: ble-ios, dual-cup-needs-pair,
  dual-cup-needs-partner, pair-needs-partner, side-specific-file, withheld-build,
  tester-other-version. No settings file of its own: configuration idiom = optional
  plan-input fields (testerBaseOk, packageWithheld). => charge floor follows same
  idiom (optional input + exported default constant); NO extra settings file needed.
- Both-buds: input already carries partnerLinked, enforced for dual-cup / pair /
  AB1562 routes. Gap: final `tws` fallback (unified AB157x, mirrored to both buds)
  returns ok with partner unlinked. Leg to add there, reusing `pair-needs-partner`.
  Single-unit Max headset route legitimately has no partner: exempt.
- Version: pkg.version already in input (Pick<FotaPackageInfo,"version"|"targetBoard">).
  No deviceVersion / pendingVersion fields. No dotted-version comparator in
  flashGates; models.ts readBaseVersion exists but models.ts imports flashGates
  (cycle) => small self-contained parser in flashGates.
- fotaResume.ts stores NO version (resume keyed by file bytes/unit). Pending leg
  therefore consumes an optional `pendingVersion` the caller derives from the staged
  package; fotaResume itself unchanged (boundary: only flashGates.ts/.test.ts).
- battery.ts BatterySnapshot: batteryLeft/Right/Case/Agent/Partner (number|null).

## Plan
1. flashGates.ts: new optional inputs deviceVersion, pendingVersion, battery
   (Pick<BatterySnapshot, levels>), minChargePercent; export
   DEFAULT_MIN_CHARGE_PERCENT = 50 (chosen Studio default, NOT Apple evidence).
   New refusal codes: `offer-not-newer`, `pending-version-conflict`, `charge-too-low`,
   `charge-unknown`. Order: after ble-ios/withheld/tester (existing first), readiness
   legs before routing legs. Absent optional fields = leg skipped (existing callers/tests
   unchanged).
2. tws fallback: partnerLinked false (and not Max headset) => `pair-needs-partner`.
3. Tests in flashGates.test.ts idiom: three-way version (advance ok, equal refuse,
   downgrade refuse, pending match ok/resume, pending conflict refuse, unparseable
   skip), charge below/at/above floor, unknown levels refuse, custom floor, both-buds
   tws leg, all-green path ok.
4. Run vitest on flashGates + neighbouring fota/flash suites, full suite, tsc typecheck.

## Status
- Phase 0 (recon + this state): done, committing.
- Phase 1 (code): pending. Phase 2 (tests+proof): pending. Phase 3 (RESULTS-PG-PF3.md): pending.
