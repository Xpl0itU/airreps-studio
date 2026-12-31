# RESULTS-PA — Apple firmware deep-dive, second pass: candidate dossier

Date: 2026-12-31. Coordinator PA. Branch `pa-apple`. Companions:
`RESULTS-PA-P0.md` (corpus audit + C1–C9 dispositions),
`RESULTS-PA-P1.md` (method + index), `SPEC-connection-pairing.md`,
`SPEC-power.md`, `SPEC-volume.md`, `SPEC-events.md`, `SPEC-anc.md`.

## Boundary (explicit)

Independent implementation only. Apple's code, bytes, coefficients and
assets are **never** copied into any source file, package or deliverable
of this programme. What transfers is specifications — behaviour, state
machines, algorithm structures, parameter shapes, thresholds as concepts —
reimplemented from scratch for AB1571AM. (Technical fact, not just policy:
H2/RTKitOS code cannot run on AB1571AM/FreeRTOS.) Apple binaries never
left this box. No ledger standings changed, no package built, nothing
flashed.

## Authoring rule applied to every sketch

Per the maintainer's order (2026-12-31 21:15, verbatim: "Write new custom
code in rust directly"), every implementation sketch below is **Rust-first**:
new logic is authored directly in Rust under idiom standard v2
(`docs/rust-idiom-standard.md` + the IX compatibility table; chain-REFUSED
idioms stay refused). Where a candidate integrates with existing C
machinery, the sketch separates a **thin C-facing integration surface**
(calls into/out of stock-converted code) from the new Rust logic, and says
so. Stock conversion keeps its C-first treatment — conversion is not
custom code. General effect on cost/risk: Rust-first lowers defect risk
(the MagicPairing-Rust module is the worked precedent: 93/93 harness,
in v7) and adds one small integration surface per candidate; NVKEY-class
candidates are data, unaffected.

Feasibility classes: **[NVKEY]** config/store-level · **[CODE]** CM4
code-level · **[DSP]** needs DSP-side work · **[NO]** impossible here.
Safety caps (documented, programme-standing): ANC trim −6…+3 dB,
PassThru −6…+6 dB, 0.01 dB steps. No candidate below proposes exceeding
them; clamp points are named where a candidate touches gain.

Phase 0 outcome, for reference: corpus **clean** (all recorded hashes
exact). C1 SUPERSEDED (NR landed a different fix for the same bug),
C2–C7 STILL OPEN, C8/C9 INVALID.

---

## Ranked candidates (gain-per-risk)

### PA-1 — ANC tuning deltas as versioned NVKEY data [NVKEY] · realises C3, SPEC-anc T1
- **Apple does:** tuning addressed by (Type, Id, Len) triples, delivered
  whole by (physaddr, size), runtime-replaceable via a bounded staging
  buffer + Updated flag; AUxx payloads are versioned tuning *data*
  (40 B header parsed, SPEC-anc §2).
- **TB today:** PEQ is already NVKEY data (`0xE42C..` AB157x) with a
  working Studio NVKEY lab; ANC tuning deltas were never moved
  (Phase 0, C3). Apply path exists: CCNI 0x0D33.
- **Sketch (Rust-first):** data-first — versioned ANC-delta records beside
  the PEQ slots. The only new logic is parse/validate/clamp, authored in
  Rust as a small module; thin C-facing surface = the existing CCNI apply
  call. **Clamps at both boundaries** (record write in Studio/tooling and
  at apply): ANC trim −6…+3 dB, PassThru −6…+6 dB, 0.01 dB steps.
- **Gain/risk:** high gain (tuning iteration without reflashing code) /
  low risk (data path + one clamp module). **Studio:** satisfied by the
  existing NVKEY lab; add a named editor view for the delta records.
- **Queue:** future .CUSTOM build + audio loop.

### PA-2 — Disconnect reason codes + teardown reason logging [CODE, small] · C1 residual, SPEC-connection-pairing §2
- **Apple does:** 15 role-qualified disconnect reason codes (table at
  rkof 0x24bc25+), logged at the link adapter callbacks; every teardown
  carries a diagnosable cause.
- **TB today:** the NR fix stops the convicted teardown; nothing records
  *why* any given teardown happened. The hardware verdict on the drop
  fix is still owed, and the trial protocol (OV) will run blind without
  reasons.
- **Sketch (Rust-first):** the reason taxonomy + formatter as a Rust
  module; thin C-facing surface = one call at each teardown site in the
  converted connection code, emitting over the existing RACE/UART log.
- **Gain/risk:** high diagnostic gain (every future hardware observation
  becomes attributable) / low risk (log-only, no behaviour change).
  **Studio:** none needed — diagnostic output, not a user feature; stated
  per the configurability rule.
- **Queue:** future .CUSTOM build; directly feeds the OV trial protocol.

### PA-3 — Volume-family state echo + single gain authority [CODE] · C2 rescoped, SPEC-volume §§2–4
- **Apple does:** one gain authority (property group rkof 0x253aed:
  request/actual gain, ramp time/shape, duck request/level); AVRCP
  Target+Controller both held; conflict = last request wins, applied
  ramped and timestamped so both buds stay coherent. `Set Stream Volume`
  is internal only — **no AACP stream-volume command exists** (decoded
  handler 0x12dfe0; LibrePods rescope confirmed from code evidence).
- **TB today:** zero volume-family implementation; MagicPairing applies
  the push/echo pattern only for case-tone 0x31/0x40 and explicitly
  returns 0 for 0x1F (Phase 0, C2). This is the hypothesised root area
  of the replica macOS volume weirdness.
- **Sketch (Rust-first):** echo/coherence logic as a Rust module beside
  MagicPairing-Rust (same proven pattern): after 0x000F registration,
  service + echo state for 0x1F / 0x23 / 0x25 / 0x26 / 0x27, kept
  coherent with AVRCP absolute volume; gain application ramped and
  MCSync-timestamped. Thin C-facing surface = the AACP dispatch hook.
- **Gain/risk:** high gain (a named user-visible bug class) / medium
  risk — exact echo semantics are specced from the LibrePods contract +
  Apple structure, but a real Apple-host AACP capture would settle the
  remainder (see hardware list). **Studio:** echo enable + default
  levels as .CUSTOM options.
- **Queue:** future .CUSTOM build.

### PA-4 — Transactional pairing-record persistence [CODE] · C4, SPEC-connection-pairing §5
- **Apple does:** full temp→commit lifecycle, now specified end to end:
  per-entity temp slots (self bud / other bud / case), typed flush gate
  (record type ∈ {0x1004, 3}), byte-sum checksum on flush, dual 32-byte
  field checksums verified on load, temp is write-only staging,
  ClearTemp aborts enrolment leaving the committed record intact,
  delete/clear-all/unenroll are distinct reason-coded operations.
- **TB today:** link keys / EMP 0xF204 written in place (Phase 0, C4).
- **Sketch (Rust-first):** the two-phase store as a Rust module over
  NVDM primitives (record state machine + checksums); thin C-facing
  surface = NVDM read/write calls and the pairing call sites.
- **Gain/risk:** medium-high gain (removes a "forgotten after reset /
  corrupt pairing" bug class) / medium risk (touches link-key records;
  gate = emulator pairing scenarios incl. formed state).
  **Studio:** none needed — persistence semantics, not a user feature.
- **Queue:** future .CUSTOM build.

### PA-5 — ANC mode-change arbitration [CODE, small] · SPEC-anc T4
- **Apple does:** audio and ANC state are separate variables; a mode
  request arriving while an audio callback is pending is arbitrated
  ("Aud mode req while CB pending… ANCCur/ANCNew/Ref Cnt", rkof
  0x252B20), not applied mid-callback.
- **TB today:** ANC mode changes run through `anc_control` records with
  no evidenced pending-callback arbitration.
- **Sketch (Rust-first):** defer-and-apply arbitration logic in Rust;
  thin C-facing surface = the ANC control entry points.
- **Gain/risk:** medium gain (removes a mode-switch race class) / low
  risk. **Studio:** none needed. **Queue:** audio loop / .CUSTOM build.

### PA-6 — Response-wait gating for role/handover + peer rejection as a coded outcome [CODE] · C1 residual, SPEC-connection-pairing §§1, 4
- **Apple does:** every peer action parks in a named WAIT_*_RESP state;
  a response-wait timeout logs the full state vector incl. isPrimary;
  peer rejection is a first-class coded outcome
  (`ULLA_MODE_CHANGE_SETUP_REJECTED_BY_PEER_ERROR`). Role adoption
  (SETTING_ROLE) sits after POST_CONNECT_BUSY and ENFORCING_POLICY.
- **TB today:** NR gates finalisation on a *sticky* link byte (proves a
  link existed, not that the partner is present now). SPEC-connection-
  pairing's verdict: Apple's design validates NR's predicate and is
  stronger — it gates on the current exchange.
- **Sketch (Rust-first):** a wait-state machine module in Rust around
  the handover request/response; thin C-facing surface = the two NR
  units' call sites. Gate = NR-style scenario differential + OY
  formed-state legs, before any build.
- **Gain/risk:** medium gain (robustness margin on the programme's most
  convicted path) / medium-high risk — ranked below PA-2/PA-4 because
  the convicted case is already fixed; this hardens, it does not repair.
  **Studio:** none needed. **Queue:** .CUSTOM build, after PA-2 lands
  (reasons first, so its hardware behaviour is diagnosable).

### PA-7 — Wear-state single-commit edge event [CODE, small] · SPEC-events §4
- **Apple does:** the wear decision (function 0xdf3d0, fully decoded) is
  multi-channel gated (ch44/45/46 gate trust in ch47, fallback ch4c),
  committed **edge-triggered only** to one location, and read from that
  one place — never re-derived from a partner mirror.
- **TB today:** insertion is temporally adjacent to the drop (~1 s) and
  the insertion→teardown hop is honestly unproven; the convicted
  decision point *is* a mirror re-derivation.
- **Sketch (Rust-first):** a small Rust state machine: gated candidate →
  single committed edge event consumed by connection logic.
- **Gain/risk:** medium gain **if** the hypothesis holds (stated as
  hypothesis, not finding) / low risk (event hygiene, no link change).
  **Studio:** none needed. **Queue:** .CUSTOM build; hypothesis test
  needs the insertion capture in the hardware list.

### PA-8 — Atomic staging buffer for tuning objects [CODE] · SPEC-anc T6
- **Apple does:** runtime tuning replacement is whole-object: bounded
  staging buffer + Updated flag, never partial writes (SPEC-anc §2).
- **TB today:** the PEQ shared-window pattern exists per-feature; no
  general atomic-replace discipline.
- **Sketch (Rust-first):** a Rust buffer manager generalising the PEQ
  window; thin C-facing surface = the DSP shared-window writes.
  Supports PA-1. **Gain/risk:** medium / low. **Studio:** none (it is
  the mechanism under PA-1's editor). **Queue:** audio loop.

### PA-9 — AutoANC scalar overlay [DSP/CODE] · SPEC-anc T2
- **Apple does:** AutoANC adjusts exactly two scalars
  (`kAANCStrength`, `kAANCAtten`) under a host-set config, driven by
  context + error-mic/occlusion inputs, as an overlay on ANC — not a
  peer mode; update loop is a cancellable periodic task (no numeric
  period in evidence).
- **TB today:** adaptive passthrough ([ADAP_PT]) already adapts gains —
  **do not duplicate it**. The overlay is only worth building on TB's
  own observables, whose DSP origin is PLAUSIBLE-grade in the spec and
  **must be verified in the DSP emulator first**.
- **Sketch (Rust-first):** scalar-overlay logic + ramping in Rust on
  the CM4 side; DSP-facing surface = the existing gain-apply path,
  clamped to the standing caps. **Gain/risk:** medium / medium-high
  until the verification leg runs. **Studio:** strength range as a
  .CUSTOM option, within caps. **Queue:** audio loop, after the DSP
  verification leg.

### PA-10 — Caps discipline: service what you advertise [NVKEY/CODE, small] · C5 reframed
- **Apple does (reframed by the LibrePods reference):** identity + host
  feature flags (0x004D) + state push for serviced identifiers — not a
  generated caps packet.
- **TB today:** the static opcode-0x0002 blob stands unchanged; inside
  MagicPairing the discipline is already applied (advertises only
  0x31/0x40, which it services).
- **Sketch (Rust-first):** flag evaluation in the Rust AACP module;
  trim the advertised list to what the live handler services.
  **Gain/risk:** medium (stops hosts driving features that dead-end) /
  low. **Studio:** the flags *are* .CUSTOM options — this candidate is
  the configurability rule applied to caps. **Queue:** .CUSTOM build.

### PA-11 — Heart-rate data path: trace first, then align [CODE, investigation-led] · C6
- **Apple does:** Pro 3-only full HR pipeline behind the same
  declarations TB carries (HRM control identifier 0x30 in the AACP
  reference).
- **TB today (Phase 0, C6):** declarations exist **only in the stock
  image**; zero traced sensor→reporting path in sources or ledger
  (11,650 records searched). The product has a real sensor; the
  firmware path is unmapped.
- **Sketch:** first a trace tranche on the conversion line (find the
  sensor driver and its reporting path in stock code — stock code, so
  C-first conversion rules apply to that part). Any *new* reporting/
  alignment logic found necessary is Rust-first. **Gain/risk:**
  unknown until traced — ranked here on cost of finding out (low)
  against a real product feature being possibly dead-ended.
  **Studio:** none until the path is known. **Queue:** conversion line
  (trace), then .CUSTOM build if a fix emerges.

### PA-12 — Conversation-awareness duck [DSP/CODE] · SPEC-events §§2–3
- **Apple does:** own-voice VAD score vs downlink signal → downlink
  duck in dB (`kDuckLeveldB`) + optional source pause; **no ANC-mode
  change**; metrics persisted (cdmode/cdAt/cdDaily). Numeric thresholds
  are DSP-resident and were not extracted.
- **TB today:** no VAD-score observable is evidenced on the TB DSP
  path; the duck *mechanism* is exactly PA-3's gain authority.
- **Sketch (Rust-first):** decision logic (score compare, hangover
  shape, duck/pause) in Rust; blocked on a DSP VAD observable.
  **Gain/risk:** medium / medium-high (observable unproven).
  **Studio:** enable + duck level as .CUSTOM options. **Queue:** audio
  loop, after PA-3 and a DSP-observable leg.

### PA-13 — Versioned seal/occlusion model byte [NVKEY, tiny] · SPEC-anc T3
- Apple versions its occlusion model as its own object
  (`kANCOcclusionModelVersion`); TB has the occlusion flag path in the
  DSP. One versioned NVKEY byte beside PA-1's records so seal-model
  behaviour is identifiable per build. Near-zero risk, small gain;
  bundle with PA-1. **Studio:** via PA-1's editor. **Queue:** audio loop.

### PA-14 — OMIX profile-set manifest hygiene [build-only] · SPEC-anc T5
- Apple pins every L* profile-set member by SHA-256 in the `lpda`
  manifest. TB has 11 existing OMIX tables with no equivalent manifest.
  Build-side hashing + a manifest record; no runtime code. Low gain
  (drift detection), near-zero risk. **Studio:** none. **Queue:**
  build tooling.

### PA-15 — Diagnostics bundle: wake-cause + sleep/wake registration log [CODE, small] · SPEC-power
- Apple records wake cause (BT_WAKE) and logs registered SLEEP
  transitions; posture is an explicit global state. TB equivalent is
  cheap: a Rust logging shim at the sleep/wake registration points.
  Low gain alone; natural bundle with PA-2. **Studio:** none.
  **Queue:** .CUSTOM build (with PA-2).

### PA-16 — Loudness EQ as an NVKEY step table [DSP/NVKEY] · SPEC-volume §3
- Apple's shape is clean (gain-step index → coefficient set, DSP-side
  update), but no TB DSP loudness-EQ node is evidenced; the table
  without the node is inert. Below PA-12 for that reason. Coefficients
  would be TB's own, derived on TB hardware — Apple's are neither
  extracted nor transferable. **Studio:** table selection as a .CUSTOM
  option if the node ever lands. **Queue:** audio loop (DSP leg first).

### PA-17 — Adaptive Volume [DSP] · SPEC-volume §5
- Pro 3-only even at Apple (zero `adaptive` strings in Pro 2's 9B47
  rkof); driven by raw + smoothed eardrum SPL. No eardrum-SPL
  observable is evidenced on the TB DSP. Speculative; recorded, not
  queued beyond a DSP-observable investigation shared with PA-9/PA-12.

### PA-18 — Event tone maps as data [NVKEY] · C7
- Apple's TMAP bplists map events→tones declaratively; TB's selection
  is code-bound. Low value, low risk; only if per-model sound
  variation is ever wanted. **Studio:** NVKEY lab. **Queue:** none
  active.

---

## What did NOT transfer, and why

- **LEAP loadable DSP graph engine** (SPEC-anc T7): Apple loads counted
  graph packages via LEAPLoader/Cluster nodes (anc1/anc2/anc_var). TB
  has no such loader and building one is a platform project, not an
  improvement candidate. Not proposed.
- **Hearing health / hearing aid** (C8, INVALID): spans an audiogram
  pipeline + an ATT side-channel (handle 0x2A) with no TB evidence and
  no TB calibration path. Effectively [NO].
- **Find My network / UWB precision finding** (C9, INVALID): needs
  Apple's network keys and a UWB radio (ROSE/R1FW class) that
  AB1571AM does not have. TB's ceiling stays RACE FindMe sound.
- **The case as a computer:** Apple's case runs its own RTKit-class
  firmware with a lid-state machine; the TB case exposes a version
  byte + battery level and no code surface exists in the FOTA image.
  Expectations gap only; nothing to implement against.
- **ULLA wholesale:** the 17-state machine belongs to Apple's own link
  layer. TB's link is Airoha's stack; only the *patterns* transfer
  (wait states, reason codes, late role adoption) — PA-2/PA-6 are
  exactly those patterns, sized to TB.
- **Apple DSP internals:** `sbd1` is an Apple Kessel image — not
  Ghidra-loadable, different silicon, and its tuning data is outside
  the transfer boundary regardless. ANC *topology* was never Apple's
  edge; parameterisation discipline was (PA-1/PA-8/PA-13).
- **Per-unit factory calibration:** Apple's AUxx sharing/versioning
  shape transfers; the values do not (no calibration rig, and values
  are Apple's data). PA-1 adopts the shape with TB's own values.
- **Dynamic caps negotiation as a whole:** Apple negotiates; TB hosts
  expect the static packet shape. Only the discipline transfers
  (PA-10).

## What would need hardware captures to decide

All gated by the maintainer's per-step approval; **none requested by
this dossier**:

1. **AACP session capture, TB buds ↔ an Apple host (macOS)** — settles
   PA-3's remaining echo semantics and either confirms or kills the
   macOS-volume hypothesis with evidence instead of inference.
2. **Insertion-event capture (HCI/UART) on the real pair** — tests
   PA-7's hypothesis about the insertion→teardown hop, the one hop
   emulation has never proven; also gives PA-2's reason codes their
   first real data.
3. Not hardware: PA-9/PA-12/PA-17's observables are a **DSP-emulator**
   verification leg (OY's line), decidable on this box.

## Recommended first tranche (coordinator's call, per standing delegation)

PA-1 + PA-13 (one data tranche), PA-2 + PA-15 (one diagnostics tranche),
PA-10 (small, unblocks honest caps) — all low-risk, all Rust-first where
code exists, none touching the convicted handover path. PA-3 follows
once its capture question is answered or accepted as specced; PA-6 only
after PA-2 has produced real reason data.
