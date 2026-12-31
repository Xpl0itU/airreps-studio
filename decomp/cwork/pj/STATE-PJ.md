# STATE-PJ — Task PJ: PF-3 caller wiring in useTbFlasher

Branch `pj-wiring` off `pg-tranche` (6d0b3dd62), worktree ~/workspace/airreps/pj-wt.

Phase 0 findings (from PG reports + code read):
- `info` is `DeviceInfo extends BatterySnapshot` (src/lib/yfy.ts:427) — the battery
  snapshot source already on screen is `info` itself.
- Running version source: `info.firmwareVersion`. Package version already reaches
  the plan via `pkg.version` (plan input `pkg`).
- `pendingVersion`: NO caller-side source exists. fotaResume stores nothing; resume
  is byte-keyed staged pages read back inside the flashers (countStagedPages /
  planResume in fota.ts/hrFota.ts), identified by first-page SHA match with the
  loaded file, never by a version string. Leg stays dormant-with-reason.
- Older-ack carve-out required: the screen deliberately allows older builds behind
  the `older` confirmation (stock revert group; "Not a gate" comment in
  useTbFlasher). Wiring deviceVersion unconditionally would kill that flow, so the
  leg is skipped once the older acknowledgement is ticked for this exact package.
- Charge floor: pass the screen's own MIN_BATTERY (20, src/firmware/builds.ts),
  not flashGates' default 50 — wiring must not silently change screen policy.
- Wording surface: flashPlanMessage chain in useTbFlasher + `firmware.gate*`
  keys in src/i18n/en.ts (other locales are Partial and fall back to English).
