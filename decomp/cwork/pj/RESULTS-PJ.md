# RESULTS-PJ — Task PJ: PF-3 readiness preflight wired into the flasher screen

Date: 2027-01-01. Branch `pj-wiring` off `pg-tranche` (tip 6d0b3dd62).
Scope: `src/firmware/useTbFlasher.ts`, `src/firmware/useTbFlasher.test.ts` (new),
`src/i18n/{en,de,es,it,ru,vi,zh}.ts`. No firmware, no package built, nothing
flashed, no ledger, no other surface.

## Verdict

Three of PG's four dormant legs are now **live in the shipped UI**;
`pending-version-conflict` stays **dormant-with-reason** (no caller-side source
exists — §2). One wiring decision and one wiring bug were caught by the proof
tests and are recorded in §3.

## 1. Wiring diff summary

In `useTbFlasher.ts`, the existing `planYfyFlash({...})` call now also passes:

- `deviceVersion: info?.firmwareVersion ?? null` — the running version, already
  on screen as `info.firmwareVersion` (used today for the project check and the
  maker's-server ask). The package version was already reaching the plan via
  `pkg.version`, so `offer-not-newer` needed only this one input.
- `battery: pkg ? (info ?? null) : undefined` — `DeviceInfo extends
  BatterySnapshot` (src/lib/yfy.ts:427), so `info` itself is the snapshot PG's
  leg consumes; no new plumbing. Gated on a loaded package: with nothing
  chosen, the battery check already owns the unread/low wording and the plan
  has nothing to protect yet (an incumbent i18n render test pins that state —
  see §3).
- `minChargePercent: MIN_BATTERY` — the screen's own floor (20,
  src/firmware/builds.ts), already shown in the battery check title and passed
  to the flashers as `minBatteryPercent`. PG's flashGates default (50) was
  deliberately NOT adopted here: wiring must not silently change the policy
  the screen displays.
- `pendingVersion`: left out, with the reason in a code comment (§2).

`older`/`olderAck` moved above the plan call (they depend only on `info`,
`catalogEntry`, `pkg`, `confirming` — all already defined there) so the plan
can defer to them; their later duplicate definitions were deleted.

Wording: four new branches in the incumbent `flashPlanMessage` chain, backed
by new `firmware.gate*` keys — `gatePendingVersionConflict`,
`gateOfferNotNewer`, `gateChargeTooLow` (with `{min}`),
`gateChargeUnknown` — in the same plain voice as `gatePairNeedsPartner` and
its neighbours. Charge refusals surface on the **battery** check (new
`chargeRefusal` exclusion in `planIsAboutTheFile`; the battery check's detail
prefers the plan message when the plan refused on charge); the other two
surface on the model check like the existing file refusals. All seven locales
carry the keys: en + zh are full dictionaries, and de/es/it/ru/vi are enforced
complete by `src/i18n.test.ts` (same placeholders included).

## 2. Per-leg status

| Leg | Status | Evidence |
|---|---|---|
| `offer-not-newer` | **LIVE** | Hook test: buds reporting the loaded build's exact version (`V310.1.865.10.PATCH-DEMO`) → model check failed, detail "already run this version or a newer one", `canInstall` false even after the risk ack. |
| `charge-too-low` | **LIVE** | Hook test: `batteryLeft: 10` → battery check failed, detail "below 20%, the charge an update needs" (the screen floor, not 50). |
| `charge-unknown` | **LIVE** | Hook test: all four bud levels null, package loaded → battery check failed, detail "cannot tell whether they have enough", `canInstall` false. |
| `pending-version-conflict` | **DORMANT — no source exists** | `fotaResume.ts` stores no version and no pending-session object exists anywhere in screen state. Resume is resolved inside the flashers (`countStagedPages`/`planResume` in fota.ts, hrFota.ts) by first-page byte identity with the loaded file: a staged copy of a different build reads as "not this file" and the transfer restarts — it is never identified by a version string, so there is no value to pass. Not faked with a stub. The wording branch and translations are in place for the day a source exists. |
| tws `pair-needs-partner` (PG) | already live | `partnerLinked: linked` was already passed before PJ; unchanged. |

Baseline sanity: with a newer package (buds on .8, demo package .10) at full
charge, model and battery checks pass and `canInstall` becomes true after the
risk ack — the wiring refuses nothing it should not.

## 3. Two findings from the proof tests

1. **Older-build deferral (design).** The screen deliberately allows older
   builds behind the `older` confirmation (the maker's stock-revert group;
   "Not a gate" in the source). Wiring `deviceVersion` unconditionally would
   have made `offer-not-newer` kill that flow outright. The plan therefore
   omits `deviceVersion` only when an older build is present AND its
   acknowledgement is ticked for this exact package/connection
   (`older && olderAckFor === confirming`). Hook test: buds on .11, package
   .10 → refused until the older ack is ticked, then the model check passes.
2. **Deferral-condition bug (caught by the same-build test, fixed).** The
   first cut used `olderAck`, which is `!older || acked` — true for every
   non-older build, which would have disabled the leg in exactly the
   same-build case it exists for. The same-build hook test failed on it
   (model check stayed "ok"); the condition now names the older build
   itself, and all five hook tests pass.

## 4. Proof (exact commands, full counts, against PG's baseline)

Node modules borrowed via symlink from `../fork-rewrite/node_modules`
(removed before the final commit, never committed).

- Wiring tests (new): `./node_modules/.bin/vitest run src/firmware/useTbFlasher.test.ts`
  → 1 file passed, **5/5 tests passed** (baseline pass; offer-not-newer;
  older-ack deferral; charge-too-low; charge-unknown). The hook loads the real
  demo package through its own `loadFiles`, with `useSession`,
  `useMakerServer` and `useMaxLayout` stubbed.
- PG targeted set + neighbours: `rtk test -- ./node_modules/.bin/vitest run
  src/lib/flashGates.test.ts src/lib/fotaResume.test.ts
  src/lib/fotaInterrupted.test.ts src/lib/batteryHistory.test.ts
  src/lib/models.test.ts src/lib/catalogFlashable.test.ts
  src/lib/flashTexts.test.ts src/firmware/useTbFlasher.test.ts`
  → Test Files 8 passed (8); **Tests 263 passed (263)** — PG's 239/239 set
  stays green inside it.
- i18n set: `src/i18n.test.ts`, `src/tabs/FirmwareTab.i18n.test.tsx`,
  `src/lib/flashTexts.test.ts` green (in the targeted runs above / full suite).
- Full suite: `./node_modules/.bin/vitest run` → Test Files 2 failed | 197
  passed | 9 skipped (208); **Tests 3 failed | 3605 passed | 34 skipped
  (3642)**. The 3 failures are exactly PG's proven pre-existing set, no new
  failure: `decomp/cwork/nx/s2/install-over.test.ts` ×2 (expect the cancelled
  v6 package) and `src/lib/race.test.ts` ×1 (H22 timing). An intermediate run
  with only en+zh keys added showed 7 extra i18n failures; those are fixed by
  the complete locale coverage in §1 and do not recur in this final run.
- Typecheck: `./node_modules/.bin/tsc -b` → **192 errors, all in
  `e2e/*.e2e.ts`** (playwright-core types absent from the borrowed
  node_modules), **zero in `src/`** — identical to PG's baseline count.

## 5. Commits

- ee494bf — phase 1: wiring + en wording (+ STATE-PJ).
- 0d045db — phase 2: wiring tests + the olderAck-condition fix.
- cd1ed0f — zh keys (ZH is a full `Record`).
- 49ce7fc — de/es/it/ru/vi keys; battery input gated on a loaded package;
  zh formal-address fix.
- this report.

Token-savers: rtk 22 calls, ctx 0 calls
