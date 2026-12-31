# STATE-PD — Task PD: PA-1 duplication disposition (coordinator state)

Branch: `pd-consolidation` (off `pb-tranche1` 60008687e; PB history
NOT rewritten). Worktree: ~/workspace/airreps/pd-wt.
Scope: PB's PA-1 + PA-13 only. PA-2/PA-15 and PA-10 untouched.

## Phase A — audit (COMPLETE, evidence in RESULTS-PD.md)

Incumbent (origin/main, pre-PB): `src/lib/dspControls.ts`
("Calibration-safe live RACE DSP & Pro Controls") — stock
NVKEY 0xE1E0 (12 B, gains s16 0.01 dB at bytes 4..7), live apply
via stock RACE 0x0E06 subcmd 0x0F, ANC_GAIN_BOUNDS anc −6..+3 /
passthru −6..+6, clamp/parse/encode helpers, dual-bud write +
read-back verify; UI = FineLevel card (tigerBuilderExpert.tsx,
mounted yfy.tsx, tech "NVKEY 0xE1E0"); also used by
settingsBackup.ts. Works on stock/ULTRA, no custom firmware.

Dispositions (detail + citations in RESULTS-PD.md):
- 16-byte versioned record format — DUPLICATED → retire
- Slots 0xFC23..0xFC26 (+ nvkey.h defines) — DUPLICATED → retire
  (0xFC27 wake-cause define STAYS: PA-15, out of scope)
- anc_delta.rs firmware apply + clamps — DUPLICATED; the
  firmware-clamp advantage fails on its own terms (clamps the
  delta, not the summed gain; protects only PB-invented records;
  never placed/compiled in any build) → retire
- PA-13 seal byte (record byte 5) — no consumer anywhere
  (module getter has zero callers; only the PB editor writes it)
  → retire
- ancDelta.ts + AncDeltaEditor.tsx + ancDelta.* i18n — DUPLICATED
  (imports ANC_GAIN_BOUNDS from dspControls; same two sliders as
  FineLevel, mounted as the adjacent yfy card) → retire
- Hooks in app_fn_0824d420.c / app_fn_082fd8ae.c — serve only the
  retired module; both files' PB diff is hooks-only → restore
  origin/main form
- build_segment.py build_anc_delta_module_rust + ANC_DELTA_RUST
  switch — serves only the retired module → remove those hunks
  only (teardown_log / aacp_caps / MP builders stay)
- KEPT, not PA-1: nvkey.h PEQ define correction (recon by-catch,
  evidenced vs src/lib/peq.ts); decomp/cwork/pb/b1/ artefacts
  stay as the audit trail.

## Phase B — consolidation (TODO)
## Phase C — gates + RESULTS-PD + RESULTS-PB pointer (TODO)
