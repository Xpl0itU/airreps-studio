# RESULTS-PB — Task PB tranche 1: PA-1+PA-13, PA-2+PA-15, PA-10

Date: 2026-12-31. Coordinator PB. Branch `pb-tranche1` (off origin/main
f17cbfc17). Design authority: Task PA dossier (branch `pa-apple`,
decomp/cwork/pa/RESULTS-PA.md + SPEC-anc / SPEC-connection-pairing /
SPEC-power). Recon: decomp/cwork/pb/INTEGRATION-MAP.md (Phase A).
Per-area detail + full gate logs: decomp/cwork/pb/b1/NOTES-B1.md,
b2/NOTES-B2.md, b3/NOTES-B3.md.

All new logic is Rust-first (maintainer's order, 2026-12-31 21:15),
idiom standard v2 + IX table; C-facing surfaces are thin and named.
No Apple code, bytes or coefficients anywhere — specifications only.
Nothing was built into any package, no package was built, no ledger
standing changed, nothing flashed. Every module is default-off: the
merged tree's default segment build reproduces the standing segment
byte-for-byte (proof in §4).

## 1. PA-1 + PA-13 — ANC tuning deltas as versioned NVKEY data

Implemented (worker B1, branch pb-b1, merged):
- `decomp/src/rust/anc_delta.rs` — 16-byte versioned record: magic
  'AD', layout version, content version, slot id, **PA-13
  seal/occlusion model-version byte at byte 5**, flags, ANC delta and
  PassThru delta as s16 in 0.01 dB, NVDM-convention checksum pair
  (convention taken from decomp/src/nvdm/nvdm_cksum.c). Parse rejects
  bad length/magic/version, stale content version, reserved values
  and bad checksum. **Clamps at apply: ANC −6.00..+3.00 dB, PassThru
  −6.00..+6.00 dB** (the documented caps); the Studio side clamps at
  write with the same bounds (below). Absent / invalid / disabled
  record → the stock gain passes through unchanged.
- NVKEY ids allocated in the programme's FC block after verification
  against the 102-entry stock NVDM registry (raw 0x15EA38, parsed
  this tranche): **slots 0xFC23..0xFC26** (four, mirroring the PEQ
  custom slots 0xE42C..0xE42F); none of 0xFC23..0xFC27 appears in the
  registry. Defines landed in `decomp/src/include/nvkey.h` (the
  single Phase B edit of that file), which also corrects the stale
  PEQ defines the recon found (was AB1562 0xF27C / count 10; now
  AB157x 0xE42C / count 4, legacy values kept in a comment).
- Thin C hooks, one call each, compiled only under
  `#ifdef PB_ANC_DELTA_HOOK`: `app_fn_0824d420.c` (apply) and
  `app_fn_082fd8ae.c` (event). Mode-mapping, from evidence: the RACE
  0x0E06/0x0F selector never reaches either site (the parser calls
  the apply fn with (ctx, gain) only), and both sites are the ANC
  apply/event path — so the **ANC delta is wired; the PassThru delta
  is parsed, clamped, harness-proven and Studio-editable but NOT
  wired** (gap G2 — no site evidences a PassThru gain flow; wiring it
  anywhere would be a guess). Double-apply is designed out: the apply
  fn adjusts only its stored/queued copies and passes the original
  gain on; the event fn adjusts after its 0x7FFF sentinel check.
- Build: `build_anc_delta_module_rust` + `ANC_DELTA_RUST=1` in
  build_segment.py, mirroring the MagicPairing recipe; builds
  standalone (8,192 B nominal), **not placed** — no slot allocated
  this tranche.
- Studio (the dossier's PA-1 surface): `src/lib/ancDelta.ts`
  (parse/encode/clamp mirroring the Rust logic and the dspControls.ts
  clamp precedent) + tests; `src/controls/AncDeltaEditor.tsx` named
  editor view (ANC delta, PassThru delta, seal model version; writes
  through the existing session NVKEY write path), mounted in
  `src/controls/yfy.tsx`; `ancDelta.*` i18n keys (en + zh).

Gate evidence: Unicorn harness battery vs an independent Python
reference model — `checks: 64 passed, 0 failed` / `RESULT: all checks
passed` (clamp edges at both caps and both signs, step handling,
checksum/version/stale rejection, absent-record identity, seal-byte
round-trip, slot scan over a stubbed NVKEY read). fn_diff on the two
touched records returned **UNTESTABLE** (`0x0824d420` — no ledger
size for the record; `0x082fd8ae` — no Rust port for this record);
identical UNTESTABLE lines on the pristine tree prove the cause
pre-exists this change (gap G3). Supplementary leg: both touched
files' default-build objects are byte-identical before/after; with
`-DPB_ANC_DELTA_HOOK` both reference exactly `anc_delta_adjust_anc`.

## 2. PA-2 + PA-15 — disconnect reasons, teardown logging, wake cause

Implemented (worker B2, branch pb-b2, merged):
- `decomp/src/rust/teardown_log.rs` — the 15-code role-qualified
  disconnect-reason taxonomy (names and storage order exactly per
  SPEC-connection-pairing §1c) + formatter `pb_log_teardown(reason,
  role, site_id)` emitting through the stock syslog logger the sites
  already use (0x081FC310), with the site-family tags (AWS
  0x0832E2E4, RHOS 0x08338D4C) and one new message id per family
  (**AWS 0x0603FF01, RHOS 0x0602FF01**, verified absent tree-wide).
  The module's undefined surface is exactly its two boundary externs.
- Thin C calls at 9 teardown sites + the PA-15 pair (10 files, 22
  insertions, 0 deletions; one call beside the existing syslog call
  per site; the NR-fix logic in rhos_event_handler untouched).
  **Honest mapping:** no site evidences a role family or a specific
  ULLA precondition, so every site logs REASON_NO_SPECIFIC with role
  UNKNOWN (context_reset: REASON_NOT_APPLICABLE) — assigning family
  codes would invent both a role and a precondition. The taxonomy,
  formatter and role plumbing are in place; per-site evidence and the
  named near-miss cases are in NOTES-B2. This still gives the OV
  trial protocol a uniform, parseable teardown line at every site;
  richer codes land when a site's semantics are proven, not before.
- PA-15: a fixed-capacity (8) sleep/wake registration registry in
  the same module (register + notify-in-order; capacity refusal
  returns rc=1 **and logs** — no silent drop), a wake-cause enum
  with only the values the TB code evidences (UNKNOWN, INTERRUPT),
  and `pb_sleep_enter()` / `pb_wake(cause)` calls bracketing the
  wfi arm in `app_fn_08344e98.c`. Wake cause persists to NVKEY
  **0xFC27** (NVKEY_PB_WAKE_CAUSE; layout [cause, version 1,
  wake_count u16 LE]), Studio-readable through the generic NVKEY
  lab with zero new plumbing. Stated plainly: **the registry is new
  mechanism** — no TB sleep/wake registration structure exists in
  converted code (recon §5); nothing registers a callback yet.
- Build: `build_teardown_log_module_rust` + `TEARDOWN_LOG_RUST=1`,
  own region in build_segment.py; boundary externs bound to the
  S865 stock addresses in the link script (non-865 refuses loudly).
  Module builds standalone (teardown_module.bin 1,032 B), not placed.

Gate evidence: Unicorn harness vs independent Python reference —
`checks: 72, failures: 0` / `RESULT: all checks passed` (all 15
codes with role qualification, registry order + capacity edge,
wake-cause encode). fn_diff on all 10 touched records:
**UNTESTABLE across the board, for two named reasons** — 8 records
have no Rust port (fn_diff's pre-existing ledger precondition), and
2 (0x082954DC, 0x082966B8) hit the chain's symbol-binding rule: a
call to a new module entry with no stock address is not an
adjudicable binding. Those two records therefore lose C-leg fn_diff
adjudication until the chain learns a module-entry binding (a chain
extension, outside this tranche's ownership). No verdict is claimed
for any of the 10 beyond UNTESTABLE; the calls are insertions only,
proven by diff (22 insertions, 0 deletions).

## 3. PA-10 — caps discipline: service what you advertise

Implemented (worker B3, branch pb-b3, merged):
- `decomp/src/rust/aacp_caps.rs` — pure safe Rust, no refused
  idioms. STOCK_ADVERTISED table: the stock 0x0002 blob's 46
  (id, value) pairs, transcribed from the programme's own §9
  dissection and cross-checked byte-for-byte against the unpacked
  stock image (fragment sha256 9769bcc9…). SERVICED set verified
  against current source: opcodes 0x30/0x31/0x32 consumed; opcode
  0x09 services only control ids 0x31/0x40 — the serviced subset of
  the advertised set is exactly {(0x40,0x01), (0x31,0x01)}.
  `evaluate(flags)`: default flags reproduce STOCK_ADVERTISED
  element-for-element; per-feature flags remove exactly their
  feature's pairs; the TRIM_TO_SERVICED flag (bit 2, default OFF)
  reduces the set to the serviced subset. The module header states
  the bud-side-only scope and does NOT assume the host 0x004D flags
  are honoured (recon gap 5).
- `decomp/src/rust/magicpairing.rs` +28/−0: a `#[path]` submodule
  declaration + one pure query entry `mp_pb_caps_advertised(flags,
  out, out_cap) -> u16` beside `mp_aacp_handle_ext`. No dispatch
  path, return value or state push touched; nothing calls it yet.
- Studio: `src/lib/aacpCaps.ts` + tests — flag definitions mirroring
  the Rust module (bits 0/1/2, defaults = stock set) with labels;
  `aacpCaps.*` i18n keys (en + zh). No options-UI wiring (named
  remaining work, below); custom-manifest.json untouched.

Gate evidence: MagicPairing feature harness (865) pre- and
post-change both rc 0, 93 [PASS], `RESULT: all checks passed`,
full outputs byte-identical. Caps battery, exhaustive over the 3
defined bits against an independent Python reference + the stock
image cross-check: `checks=49 fails=0` — obligations (a) default =
stock exactly, (b) trim = serviced subset exactly, (c) clearing a
serviced flag removes exactly its pairs, all verified. Unicorn
probe on the built module: flags=3 → the 92-byte stock body;
flags=7 → `40013101`; truncated/null outputs → len 0. Segment build
(MP_RUST=1, 865/custom): confinement_pass true before and after
(7,980 → 7,974 diff bytes, all inside the change set); the
pre-vs-post segment diff is 528 bytes in 7 clusters, 521 inside the
module slot (size unchanged, 8,064 B) and 7 bytes of branch-immediate
retargets at 5 existing MP call sites; rebuild reproduced the post
segment sha256 bit-for-bit.

**Scope limit, stated plainly:** the evaluated set does not reach
the wire. The blob's replay site is unconverted stock code, so
PA-10's runtime effect awaits a conversion tranche for that site.
NOTES-B3 §5 carries the payload proposal, including the exact trim
diff (46 advertised pairs → 2) a future integration would produce.

## 4. Coordinator verification on the merged tree (Phase C)

Fresh runs in pb-wt after merging B1 → B3 → B2 (the build_segment.py
conflict was the predicted shared-file collision; resolved by
keeping both builder functions complete and sequential — combined
diff reviewed, `python3 -m ast` parse OK, both switch blocks live):
- Segment builds (865/custom), all rc 0, `confinement_pass: true`:
  default → built_sha256 **3996c307f25244d30b1203a457f44abb0a5c29f3
  b6bf5d3087e59e3e681a2148** (the standing segment sha; 8,012 diff
  bytes inside / 0 outside) — the whole tranche is default-off
  inert. ANC_DELTA_RUST=1 and TEARDOWN_LOG_RUST=1 → same 8,012 diff
  bytes, modules built, segment unchanged. MP_RUST=1 → 7,974 diff
  bytes, matching B3's post-change figure.
- Harness re-runs: B1 battery `64 passed, 0 failed`; B2 battery
  `checks: 72, failures: 0`; B3 reference check `checks=49 fails=0`.
- Studio tests on the merged tree: ancDelta + aacpCaps +
  dspControls — `Test Files 3 passed (3)`, `Tests 47 passed (47)`.
  (Full-suite runs by B1/B3 showed only pre-existing load flakes in
  untouched timing tests, reproduced on the pristine tree; tsc
  errors are confined to e2e/ playwright-core resolution from the
  borrowed node_modules — pre-existing.)
- Tranche diff vs origin/main: 41 files, +4,291 / −4; every file
  inside the Phase A ownership tables. Name-scrub over the full
  diff: 0 hits.

## 5. Flag list — for the maintainer, before any .CUSTOM build includes these

1. **PA-10 TRIM_TO_SERVICED (aacp_caps bit 2, default OFF).**
   Enabling it cuts the advertised AACP set from the stock 46 pairs
   to the 2 serviced pairs {(0x40,0x01), (0x31,0x01)} — a
   host-visible behaviour change, deliberate and off by default.
   It also cannot reach the wire until the blob replay site is
   converted (§3). The per-feature flags (bits 0/1) with defaults
   reproduce the stock set exactly and change nothing.
2. **PA-1 delta activation is per-record and opt-in.** Writing a
   PA-1 record from the Studio editor changes the applied ANC gain
   by the clamped delta (ANC −6..+3 dB, PassThru −6..+6 dB caps
   enforced at write and at apply). No record = exact stock
   behaviour. The PassThru half is stored/proven/editable but not
   yet wired to any gain path (gap G2) — a build must not claim
   PassThru adjustment works.
3. **PA-2/PA-15 change no behaviour** (log-only insertions +
   one NVKEY record written at wake). The cost to accept knowingly:
   records 0x082954DC and 0x082966B8 lose C-leg fn_diff
   adjudication until the chain learns module-entry bindings (§2).
4. **Placement is not done.** None of the three modules sits in a
   segment slot yet (anc_delta 8,192 B nominal standalone;
   teardown_log 1,032 B; aacp_caps rides inside the MagicPairing
   module, +0 B slot growth). A package tranche must allocate
   slots, bind the C hooks in the shipped build (the PA-1 hooks
   are currently `#ifdef`-gated off everywhere), and re-run
   confinement + boot legs on the placed bytes.
5. **PA-15's registry has no registrants yet** — the mechanism and
   the wfi-arm logging pair are live, but no subsystem registers a
   sleep/wake callback. Do not describe sleep/wake notification as
   a working feature until one does.

## 6. What remains for package inclusion

- Placement tranche: slot allocation for anc_delta + teardown_log
  in the segment layout (MagicPairing's targets.json is the
  precedent), hook binding for the PA-1 `#ifdef` sites and the
  PA-2 call sites in the shipped build form (several PA-2 sites'
  shipped forms are cluster .S, which this tranche did not touch),
  then confinement + boot + witness on the placed candidate.
- Chain extension: a module-entry binding rule so fn_diff can
  adjudicate records that call programme modules (unblocks the
  §2 cost and PA-1's G3-class records when they gain ports/sizes).
- PA-1 PassThru wiring: needs a converted site where a PassThru
  gain demonstrably flows (conversion-line work, not a guess).
- PA-10 wire-up: conversion of the AACP blob replay site, then the
  evaluated set can replace the replay under the flags.
- Studio options UI for the PA-10 flags (definitions + labels
  landed; the .CUSTOM options surface itself is Phase-C-deferred
  per the recon's serial order) and, if wanted, listing the flags
  in src/lib/custom-manifest.json.
- 705/605: anc_delta's builder is model-generic but unrun there;
  teardown_log's boundary bindings are S865-only by design this
  tranche. Both need their own legs before any multi-model build.

Token-savers: rtk 47 calls, ctx 0 calls (coordinator count of own
rtk-prefixed invocations across the task; worker reports carry
their own lines: PB-A ~16, B1 18, B2 9, B3 8. Bulk evidence was
retrieved in full via direct reads per the carve-out; one plain-git
fallback was required where rtk truncated dossier content, and one
plain-command fallback for content extraction throughout.)

---

## Correction (Task PD, 2026-12-31) — §1 superseded

§1 (PA-1 + PA-13) duplicated a capability the Studio already
shipped: `src/lib/dspControls.ts` drives the stock ANC /
Transparency runtime gains (NVKEY 0xE1E0 + RACE 0x0E06 subcmd
0x0F, caps −6..+3 / −6..+6 dB) via the FineLevel card, on stock
and ULTRA firmware, with no custom firmware involved. All
PA-1 + PA-13 code surfaces were retired on branch
`pd-consolidation` (PB history not rewritten). §5 flag item 2
and the PA-1 bullets of §6 are withdrawn. Full audit,
dispositions and re-run gates: `decomp/cwork/pd/RESULTS-PD.md`.
§§2–3 (PA-2/PA-15, PA-10) are unaffected.
