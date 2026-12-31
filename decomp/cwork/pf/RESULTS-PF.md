# RESULTS-PF — Task PF Phase 2: refreshed inspiration dossier

Date: 2026-12-31. Branch `pf-apple2`. Inputs: RESULTS-PF-P0.md,
RESULTS-PF-P1.md, SPEC-case-system.md, SPEC-im4m.md,
SPEC-bud-openlegs.md, SPEC-bud-case-pair.md (this branch); PA's dossier
RESULTS-PA.md + SPECs (branch `pa-apple`); PD's retirement of PA-1
(branch `pd-consolidation`, RESULTS-PD.md); PE's classified candidates
(branch `pe-rtkit`, RESULTS-PE.md §3); TB-side ground
`~/workspace/airreps/case-analysis.md` + `case-analysis-tb-part.md`.

Boundary (same as PA): specifications and ideas only. No Apple code,
bytes or coefficients in this deliverable or in any sketch. Apple
material local-only. No ledger/package change, nothing flashed, no
other branch touched. Inferred items labelled **inferred**.

---

## 1. What the new material actually added

Short, no inflation:

- **One new packaging, zero new firmware.** zip1 is the standalone
  Pro 3 case asset A3122 — the first copy in the programme — and it is
  a second MobileAsset packaging of the *same* 9B47 superbinary the
  programme already held: same 19 payloads, every code/data segment
  byte-identical to the corpus bud asset A3064 (RESULTS-PF-P0 §§3–5).
  zip2 is byte-identical to the corpus bud OTA (P0 §0.1).
- **The only byte-level novelty is a signing value.** The two assets'
  FTAB/CTAB differ only in the IM4M global property `srvn` (20 B,
  per-bundle) plus the consequential re-signing — both signatures
  valid over their own MANB, certificate identical, all 10 component
  DGSTs identical and verified (SPEC-im4m §§2–6). `srvn` is
  payload-independent: characterised as a per-bundle signing-instance
  value (**inferred** nonce/personalisation token). Nothing
  functional differs between the assets.
- **Everything else Phase 1 produced is depth on already-held bytes:**
  CTAB's packing model + segment map (SPEC-case-system §1), the case
  system specified from BAPP/STFW plaintext (SPEC-case-system §2),
  the bud↔case pair specified hop-by-hop (SPEC-bud-case-pair), and
  four PA open legs sharpened (watchdog decoded, APMU format
  resolved, ULLA timeout narrowed, sbd block re-proven —
  SPEC-bud-openlegs).
- **There is no new build and no new code in this material.** It is
  the same 9B47 build PA analysed. Every disposition in §3 follows
  from that fact.

## 2. New candidates

Four only. Each was incumbent-checked against the Studio lib/controls
and firmware sources in this worktree before sketching (PD rule,
AGENTS.md). Candidates whose Apple behaviour has no TB home are not
here; they are in §4 with the reason.

### PF-1 — Decoder for the CTAB/sbd substring-dedup packing [host-side tooling]

- **Apple does (evidence):** CTAB is a plain FTAB-format bundle stored
  under a substring-deduplication packing: previously-seen substrings
  are deleted from the stored stream and represented by interleaved
  token blobs; table offsets/lengths refer to the unpacked layout.
  Segment map recovered; token-blob format unreversed — and the same
  encoding family blocks sbd1 (SPEC-case-system §§1.1–1.5;
  SPEC-bud-openlegs §b: aligned float32 scan proven non-diagnostic,
  5,167 distinct plausible values with histogram-like frequencies).
- **TB today:** not a TB feature — a programme tooling gap. No decoder
  or loader for this packing exists in the programme's tooling
  (SPEC-bud-openlegs §b: no Ghidra load spec; grep this run: no CTAB
  tool under `decomp/tools/`). This is the single blocker behind the
  DSP numeric thresholds PA-9/PA-12 wait on and behind a full CTAB
  unpack (SPEC-case-system §1.5).
- **Sketch (Rust-first):** a host-side decoder tool, new code in Rust
  directly (idiom standard v2; host tool, so the avoiding-unsafe /
  unsafe-review boundary rules apply to any new unsafe surface).
  Method is the one SPEC-case-system §1.5 names: align the packed
  stream against known plain anchors that exist per-segment (ls**
  RIFF/WAVE bodies, the rkof string cluster at CTAB 0x4DB340 vs bud
  rkof 0x24F3A0), infer the token format from the blobs' u16-pair
  tails (plausible (distance,length) pairs, **inferred**), then expand
  mechanically and validate: unpacked segment table must reproduce
  the recovered segment map, and every unpacked segment's SHA-384
  must match its IM4M DGST (SPEC-im4m §4 gives the verification
  shape: DGST = SHA-384 over segment bytes, 8/10 verified on FTAB).
- **Feasibility:** host-side. No firmware, no package, no flash path.
- **Gain/risk:** high gain — unblocks the sbd threshold leg, the full
  CTAB read (B2P numeric ids, CTAB-resident strings), and a retest of
  PE A1 (§3b) / low risk — offline analysis tooling; a wrong decoder
  fails its own DGST check, fail-closed by construction.
- **Safety caps:** untouched — this candidate reads data; it does not
  set any gain. Any thresholds it eventually surfaces enter the
  programme only as concepts under the standing caps (ANC trim
  −6…+3 dB, PassThru −6…+6 dB), exactly as PA stated.
- **Studio configurability:** none — analysis tooling, not a .CUSTOM
  addition. Stated per the rule.
- **Queue:** decoding/conversion line; prerequisite leg for PA-9 and
  PA-12's DSP questions.

### PF-2 — Per-class case-tone gating on the bud [CODE]

- **Apple does (evidence):** the case's sounds are a named trigger
  enum, not one class: STFW `tone:e<find|track|low_batt|pairs|pairc|
  pwr|miss|err|factory|uf|dt>` with `gain:f<-80,0>` (SPEC-bud-case-pair
  §4). The gating split is documented behaviour (case-analysis.md §2):
  charging-start and low-battery tones are governed by the
  charging-case-sounds toggle; pairing and Find My tones are **not**
  (Find My explicitly exempt). The bud stores the host-facing setting
  (`caseTone`/`caseVol` NVRAM pair), the case owns the sounds it
  gates (SPEC-bud-case-pair §4, STRONG linkage).
- **TB today (evidence, checked this run):** the iOS surface half is
  already done — MagicPairing-Rust (`decomp/src/rust/magicpairing.rs`,
  model `emulator/magicpairing.ts`, `emulator/aacpCaseSounds.ts`)
  persists `caseToneEnabled`/`caseToneVolume`, services AACP
  0x31/0x40 push/echo, and is in v7. What does **not** exist is the
  audible half: exactly one case-sound flag exists bud-side, YFY
  setting id 23 `CASE_CHIME` (`src/lib/yfy.ts:67,784–785,1463`;
  toggle in `src/controls/yfy.tsx:705`), a single bool in front of
  every case-associated prompt — case-analysis.md §4 D1/D2: lid-open
  wake plays the connect prompt, and the one switch silences pairing
  + charging together. The per-event VP-trigger gating is
  design-only, blocked on one disassembly step (case-analysis.md
  §7.4).
- **Sketch (Rust-first):** extend the MagicPairing-Rust module — do
  not build a parallel one. New logic in Rust under idiom standard
  v2: a per-class gate table over the trigger classes the TB bud
  itself can produce (pairing-enter, connect, charging-confirm,
  low-battery, Find My sound), where charging-class classes consult
  the existing 0x31 state, pairing/Find My classes do not, and YFY 23
  remains the separate vendor master (aliasing them re-creates D2 —
  case-analysis.md §7.1). Thin C-facing surface = the VP trigger
  site(s) around `start_air_pair`, which must first be located by
  the disassembly case-analysis.md §7.4 names; until that lands this
  candidate is design + emulator model only (the aacpCaseSounds
  model already encodes the retail gate rules and its tests pass).
  No gain is introduced: case-tone volume stays the existing 0x40
  value, clamped by the existing MagicPairing path.
- **Feasibility:** code-level (bud CM4). The case-side playback
  itself is non-transferable (§4); this candidate covers only
  sounds the bud plays and the bud-side gate.
- **Gain/risk:** medium-high gain (fixes the D1/D2 user-visible
  behaviour class on the bud side) / medium risk — touches the VP
  trigger path; gate = emulator harness scenarios incl. the D1/D2
  regression shapes already in `aacpCaseSounds.test.ts`, plus the
  standing .CUSTOM gates before any build inclusion.
- **Studio configurability:** satisfied by incumbents — the 0x31/0x40
  surface MagicPairing already exposes plus the existing YFY
  Case Chime toggle. No new editor. (Incumbent check, this run:
  `src/lib/dspControls.ts` is ANC-only and unrelated; no per-class
  tone UI exists.)
- **Queue:** future .CUSTOM build, MagicPairing line; feeds the
  case-sounds workstream case-analysis.md §§5–7 already scopes
  (its B1/B2/B3, audible half).

### PF-3 — FOTA readiness preflight in Studio: version-compare + charge gate + coded deny [host-side]

- **Apple does (evidence):** a case update offer is never applied on
  arrival. The case compares offer vs current **and pending**
  versions (`offer:%d.%d.%d curr:%d.%d.%d`, extended form with
  `pend:`, STFW — SPEC-bud-case-pair §2 hop 3), readiness is a
  function of charging state and lid state (`fwup %sready, chrg:%d
  lid:%d`), denial is a first-class logged outcome (`Deny %s(%u)
  offer`), and interruption by lid/charge events leaves the pending
  bank unselected (SPEC-bud-case-pair §2 hops 3–4). Update readiness
  is a three-party gated condition (§5.3 of that SPEC).
- **TB today (evidence, checked this run):** Studio's flash path has
  routing refusals, not readiness gates. `src/lib/flashGates.ts`
  refuses on route/transport/version-eligibility grounds
  (`ble-ios`, `pair-needs-partner`, `tester-other-version`, …) and
  `src/lib/fotaInterrupted.ts`/`fotaResume.ts` handle an interrupted
  write after the fact; grep this run found **no** battery/charge
  readiness check and no offer-vs-current-vs-pending comparison in
  `flashGates.ts` — the only version logic is the tester
  `startVersions` eligibility refusal. The firmware-side dual-bank
  half of Apple's pattern has no TB evidence and is **not** claimed
  here (see §4).
- **Sketch:** host-side only, in the Studio's existing TypeScript
  (the Rust-first rule governs new firmware code; this is Studio
  tooling extending an incumbent). Extend `flashGates.ts`'s plan
  input with: connected buds' reported firmware version vs package
  version vs any resumable pending session (from `fotaResume.ts`),
  both-buds-present, and a charge-state floor read from the existing
  battery surface (`src/lib/battery.ts` `BatterySnapshot`). Each
  failed leg returns a coded refusal in flashGates' existing style
  (a code, not a sentence — the screen owns the wording). No new
  flasher, no new write path: the gate sits in front of the existing
  routes and can only refuse.
- **Feasibility:** host-side.
- **Gain/risk:** medium gain (turns the programme's standing flash
  safety discipline — right package, both buds, known state — into
  code that runs before every write instead of a checklist) / low
  risk — refusal-only, pure-function shape like the incumbent,
  unit-testable without a device.
- **Safety:** this candidate *is* a safety gate; it touches the
  flash path only by refusing earlier. It does not weaken any
  standing gate (per-step maintainer approval, byte-diff audit,
  rollback-in-hand remain exactly as they are).
- **Studio configurability:** it is Studio itself; the charge floor
  and the version-compare strictness are Studio settings, not
  firmware options.
- **Queue:** Studio / flash-safety line.

### PF-4 — Per-client watchdog deadline registry + expiry record [CODE, small, investigation-led]

- **Apple does (evidence):** the watchdog is per-client, not one
  global period: the complete call-site constant set to the
  checker/armer at rkof 0x247f8 is {16,000,000 / 4,000,000 /
  1,000,000} (units **inferred** µs → 16 s / 4 s / 1 s), armed from
  different subsystems; a below-threshold call stores its (p, e)
  pair into a global record at 0x20115118 and the expiry log prints
  exactly that record (`Watchdog is about to expire (p=%lld
  e=%lld)`); the rkof-level consequence is log-only
  (SPEC-bud-openlegs §§a1, c).
- **TB today (evidence, checked this run):** no watchdog surface is
  evidenced in the TB sources on this branch — grep for `watchdog`
  across `decomp/src/` and `src/lib/` returned nothing this run.
  TB's own heartbeat/watchdog arrangement in the stock CM4 is
  unmapped; that mapping is this candidate's first step, and the
  candidate dies there if the stock arrangement already provides
  per-client deadlines with an expiry record.
- **Sketch (Rust-first):** if the mapping shows a gap: a small Rust
  registry — clients register (id, period) as data; one checker
  compares now vs each client's deadline; on a missed deadline it
  writes a structured record (client id, period, elapsed — the
  p/e shape) to the same diagnostic surface PA-2/PA-15 use. Log /
  record only: **no reset, panic or reboot action is proposed** —
  Apple's kernel-level consequence is itself unproven (§5), and a
  custom reset path is out of scope for a diagnostics candidate.
  Thin C-facing surface = the registration call sites the mapping
  finds.
- **Feasibility:** code-level, small, conditional on the mapping
  step.
- **Gain/risk:** low-medium gain (a hung subsystem becomes
  attributable instead of a silent stall) / low risk (record-only;
  the checker itself must be cheaper than the cheapest client
  period it watches, verified in the emulator).
- **Studio configurability:** none needed — diagnostics, not a user
  feature. Stated per the rule.
- **Queue:** future .CUSTOM build, bundled with PA-2 + PA-15 (the
  diagnostics tranche PA already recommended).

## 3. PA-1…PA-18 disposition moves

PF analysed the **same 9B47 build** PA did (RESULTS-PF-P0 §0.4:
both new archives are that build; every segment byte-identical).
No PA disposition moves on build-delta grounds; the moves below are
evidence-depth grounds only.

- **PA-1 — NO CHANGE (stays retired).** Addressed explicitly, as
  required: PD retired PA-1 because the Studio incumbent
  `src/lib/dspControls.ts` already ships the capability (stock
  NVKEY 0xE1E0, RACE 0x0E06/0x0F, ANC −6…+3 / PassThru −6…+6 dB,
  dual-bud write with read-back — RESULTS-PD §§1–4). The PF material
  does not change that comparison: it is the same 9B47 build PA
  analysed, the FTAB segments are byte-identical between the two
  assets (P0 §4), and the only difference, `srvn` + re-signing
  (SPEC-im4m §6), is packaging, with no ANC tuning content in it.
  The dspControls comparison stands exactly as PD left it.
- **PA-2 — STRENGTHENED.** PF adds two converging witnesses for
  structured teardown/deadline records: the watchdog's global
  (p, e) record logged verbatim at expiry (SPEC-bud-openlegs §a1),
  and STFW's shadow status words `S0:`/`S1:` logging the pair's
  state vector (pairing, role, coupling, connection counts) as a
  matter of course (SPEC-bud-case-pair §5.2). No scope change.
- **PA-3 — NO CHANGE.** The superseded volume premise is not
  resurrected: programme memory already corrects it (MagicPairing
  fixed the macOS volume bug; the missing piece was iCloud Connect).
  PF adds nothing on volume — sbd thresholds remain blocked
  (SPEC-bud-openlegs §b) and no PF SPEC touches a gain authority.
- **PA-4 — STRENGTHENED (small).** PF proves the pairing-record
  relation is checked and persisted on *both* sides of a pair: bud
  `caseCoup` NVRAM with 4 literal-pool xrefs, case-side `coup_st`
  in STFW's status word, and a dedicated B2P coupling-check
  exchange (SPEC-bud-case-pair §§1.2, 3). The case temp slot PA
  specced is a real, coupled entity, not a formality. No scope
  change.
- **PA-5 — NO CHANGE.** No PF evidence touches ANC mode-change
  arbitration.
- **PA-6 — STRENGTHENED, with one correction to its evidence.**
  Strengthened: PF proves the peer channel pattern at full size —
  B2P is session-gated, queued and fail-closed (`B2P session not
  enabled`, `B2P TX queue is full`, …), and the peer can originate
  state-changing requests (`CaseReq{UNDOCK,DOCK,DOCK_D,SHUTDOWN}`)
  that are handled as coded exchanges, not adopted blindly
  (SPEC-bud-case-pair §§1.1–1.3) — the same discipline PA-6 wants
  around handover. Correction: the ULLA timeout's logged
  `isPrimary` is a *computed* boolean from two records, not a raw
  field — a logged 0 does not prove the role flag itself was 0
  (SPEC-bud-openlegs §a2). PA-6's gate design must treat the log
  vector accordingly. The post-timeout dispatch is narrowed to
  rkof 0x32710+ (§5), which is where PA-6's remaining decoding
  should aim.
- **PA-7 — NO CHANGE.** PF shows `CASE_LID_OPEN` is consumed by bud
  code (literal-pool xref 0x2318d0, SPEC-bud-case-pair §1.3), but
  that is the case-lid path, not the wear/insertion path PA-7's
  hypothesis is about; the hypothesis stands or falls on the
  insertion capture, unchanged.
- **PA-8 — NO CHANGE.** CTAB's packing is a storage encoding, not a
  runtime staging discipline; nothing in PF bears on atomic tuning
  replacement.
- **PA-9 — NO CHANGE in rank; blocker sharpened.** PF re-proved the
  block (float scan non-diagnostic, SPEC-bud-openlegs §b) and named
  the missing step precisely: a decoder for the sbd/CTAB-family
  encoding. That decoder is now PF-1; PA-9's DSP-observable
  verification leg is still owed after it.
- **PA-10 — NO CHANGE.** No PF evidence touches caps/identity
  advertisement.
- **PA-11 — NO CHANGE.** No PF evidence touches the heart-rate path.
- **PA-12 — NO CHANGE.** Still blocked on a DSP VAD observable; PF-1
  is now the named prerequisite path to the sbd side of that
  question, nothing more.
- **PA-13 — NO CHANGE (stays retired with PA-1).** PD retired the
  seal/occlusion byte with PA-1 (zero callers; RESULTS-PD §2). PF
  found no new occlusion-model evidence in the same-build material;
  nothing revives it.
- **PA-14 — STRENGTHENED.** SPEC-im4m §4 is PA-14's pattern at full
  strength, signed: every component pinned by a SHA-384 DGST inside
  the signed manifest, verified against the payload this run
  (8/10 match; the 2 non-matches structural and identical across
  bundles). The .CUSTOM manifest (`src/lib/custom-manifest.json`)
  has no per-segment digest set — checked this run — so the gap
  PA-14 named is real and now has a worked reference shape.
- **PA-15 — STRENGTHENED (small).** PF decoded the watchdog record
  PA-15's bundle would sit beside: per-client periods are data
  (SPEC-bud-openlegs §c, matching the "periods are data" pattern),
  and the expiry record is a single global (p, e) struct — the
  concrete shape PF-4 proposes to add to PA-15's wake-cause +
  sleep/wake log bundle. Units caution carries over (µs
  **inferred**).
- **PA-16 — NO CHANGE.** No TB DSP loudness-EQ node is evidenced;
  PF adds nothing.
- **PA-17 — NO CHANGE.** No eardrum-SPL observable; PF adds nothing.
- **PA-18 — RETIRE (premise invalid).** PA-18 rested on "Apple's
  TMAP bplists map events→tones declaratively". That premise is
  wrong: TMAP files are telemetry event maps, not tone maps
  (case-analysis.md, premise corrections). PF confirms where the
  tone mapping actually lives: a code-resident enum in case
  firmware (STFW tone enum, SPEC-bud-case-pair §4) with no TB case
  substrate (§4). The transferable residue — per-class tone
  *gating* on the bud — is PF-2, a different mechanism. Recommend
  the coordinator close PA-18 rather than carry it.

### 3b. PE candidates (A1–A4 / B1–B5) — PF evidence, no bounds re-derived

- **PE A1 (crashlog container) — bound refined, not moved.** PE's
  FourCC NO-MATCH was a search over bud FTAB segments. PF adds:
  `CLHE`/`Cstr`/`Cver`/`Cmbx`/`CrgA`/`Crg8` are also absent from
  CTAB/BAPP/STFW *as plain strings*, but CTAB's packing could hide
  a FourCC in a token region — absence is proven only for CTAB's
  literal regions (SPEC-case-system §2.2). A1 stays "unconfirmed,
  reference value only"; PF-1 is the leg that could settle the
  CTAB half.
- **PE A2 (endpoint model) — NO CHANGE.** PF confirms the boundary
  PE drew: B2P is a separate, older-style UART protocol, not RTKit
  endpoints; the two fabrics must not be conflated
  (SPEC-bud-case-pair §5.4).
- **PE A3 (power-state vocabulary) — narrowed.** A3's bound said
  APMU is "a different core with an unidentified format". PF
  supersedes the format half: APMU is a plain Cortex-M RAM image
  (VA = 0x20000000+offset, CRT + SysTick decoded —
  SPEC-bud-openlegs §d). A3 still does not decode APMU internals;
  the blocker is now the rkof↔APMU mailbox protocol (§5).
- **PE A4 (syslog ring) — NO CHANGE.** No bud syslog artefact was
  obtained; PF adds none.
- **PE B1 (persistent structured teardown record) — STRENGTHENED.**
  PF shows the pattern in production on the pair: case
  crashlog/telemetry maps (CMAP/TMAP, keyed A3122) ship inside the
  bud asset and are designed to flow out through the bud, the only
  host path the case has (SPEC-bud-case-pair §5.4). A persistent
  record that exits via the bud is Apple's own shape, not just
  Linux RTKit's.
- **PE B2 (ack-verified state adoption) — STRENGTHENED.** The case
  update flow is B2's pattern end-to-end: offer → compare against
  current *and pending* → accept or deny with a logged reason →
  apply only from the validated pending bank (SPEC-bud-case-pair
  §2). PF-3 takes the host-side half of this into Studio.
- **PE B3, B4, B5 — NO CHANGE.** PF evidence does not touch the
  log-ACK discipline, endpoint lifecycle hygiene, or the Rust API
  patterns.

## 4. Refreshed non-transfer list

PA's list, re-checked against PF material — every item stands —
plus the case-side items PF proves non-transferable. Reason in one
line each. The root fact for the case items: **the TB case is a
charger, not a computer** — no case firmware image exists in any TB
package, Studio's FOTA writer targets buds only, and the TB bud CM4
contains no case-management code at all (case-analysis.md §1,
PROVEN; case-analysis-tb-part.md Q1). Each item below names where
the Apple behaviour lives and why no TB home exists.

From PA, re-checked, all stand:

- **LEAP loadable DSP graph engine** — TB has no such loader;
  building one is a platform project, not a candidate.
- **Hearing health / hearing aid** — audiogram pipeline + ATT
  side-channel; no TB evidence, no calibration path.
- **Find My network / UWB precision finding (bud-side)** — needs
  Apple's network keys and a UWB radio AB1571AM does not have.
- **ULLA wholesale** — Apple's link layer; only its patterns
  transfer (PA-2/PA-6).
- **Apple DSP internals (sbd1/sbd2 content)** — different silicon,
  encoded, and Apple's tuning data is outside the transfer
  boundary regardless; PF-1 may make it *readable*, never
  transferable.
- **Per-unit factory calibration values** — the versioning shape
  transfers, the values do not (no rig; Apple's data).
- **Dynamic caps negotiation as a whole** — TB hosts expect the
  static packet shape; only the discipline transfers (PA-10).

New, case-side (PF evidence):

- **Case-resident pairing FSM** (STFW pairing SM, button/gesture
  triggers, `UNDO PAIRING`, timeout→HW-reset — SPEC-case-system
  §2.4) — lives in case firmware; the TB case has no firmware and
  no pairing button path to the buds.
- **Case Find My identity and case-only advertising** (case holds
  its own iCloud ID and serial, advertises alone via
  `case_only_adv_s`, nRF-supervised — SPEC-case-system §2.4,
  SPEC-bud-case-pair §3) — needs a BLE radio and identity store in
  the case; the TB case has neither in evidence.
- **B2P bud↔case protocol itself** (UART peer channel, `CaseReq`,
  LED_STATE, coupling check — SPEC-bud-case-pair §1) — there is no
  TB bud↔case data channel to run it on: TB buds detect docking
  purely electrically via their charger/PMU block
  (case-analysis.md §1, PROVEN).
- **Case LED animation queue + LED-state sync to buds**
  (SPEC-case-system §2.7; case-analysis.md §2) — no LED code exists
  in TB bud firmware and no channel exists to drive a case LED;
  TB LED behaviour is case-hardware-fixed (case-analysis.md §5 B5).
- **Per-source charge detection + puck identification** (cable /
  Qi / watch puck / China puck, puck-ID machinery —
  SPEC-case-system §2.3, SPEC-bud-case-pair §4) — case-resident
  sensing on a processor the TB case does not have.
- **Boost-rail negotiation to the buds + per-bud charge
  management** (`CurrentBoost/TargetBoost`, `ILOAD`, per-bud
  charged state — SPEC-bud-case-pair §4) — TB bud charging is the
  buds' own charger block against a fixed case supply; no
  negotiation channel exists.
- **Case battery gauge split (ggSoC vs uiSoC) in the case**
  (SPEC-bud-case-pair §4) — the measurement lives in the case's
  gauge algorithms; TB's case reports level + charging bit only
  (case-analysis.md §1), and there is no case code to split it in.
- **Dual-bank case update machinery** (BAPP bank selection,
  pending-bank generation/sequence handshake, bootloop
  invalidation, in-case redistribution to STFW/nRF/Rose —
  SPEC-case-system §2.5, SPEC-bud-case-pair §2) — there is no TB
  case firmware to bank, validate or roll back. (The *pattern*
  transfers host-side as PF-3; the machinery does not.)
- **Bud-as-UARP-controller onward offer to a case** (SPEC-bud-case-
  pair §2 hop 2–3) — the TB bud has no case peer to offer to; the
  Studio→bud hop is the whole TB update path.
- **Case speaker playback in the case** (AU** blobs in case flash,
  sound metered against the case battery — SPEC-bud-case-pair §4)
  — every TB sound file lives in the bud's ROFS and can only be
  played by a bud (case-analysis.md §1, PROVEN). Bud-side gating of
  bud-played sounds is PF-2; case playback itself has no home.
- **Lid state machine / hall sensing** (ST interrupt → LidFSM →
  B2P → bud `CASE_LID_OPEN` — SPEC-bud-case-pair §4) — no `lid` /
  `hall` concept exists in TB bud firmware (case-analysis.md §1,
  PROVEN); a lid FSM has nothing to sense and nowhere to run.
- **STFW shadow world-model of the buds** (`S0:`/`S1:` status
  words tracking bud pairing/role/connection state —
  SPEC-bud-case-pair §5.2) — a case-resident monitor; the TB case
  cannot hold a model of anything. (Its logging *shape* is cited
  as a witness for PA-2; the monitor itself does not transfer.)
- **Case swap policy machinery** — detection is a B2P
  coupling-check exchange (§4, B2P item); with no channel and no
  case identity on the TB side there is nothing to check against.
  (Swap *policy* is UNKNOWN even for Apple — §5.)

## 5. Open items carried forward

Each with its named unblocker. Nothing below is filled in by
inference.

1. **CTAB token-blob format.** Blocks: full CTAB unpack, CTAB table
   entries inside blob regions, B2P numeric ids in CTAB, any FourCC
   hidden in a token region (PE A1). Unblocked by: PF-1 — anchor
   alignment against known plain segments (ls** WAVs, string
   clusters) to infer the token format, DGST-verified on expansion.
2. **sbd decoder (sbd1/sbd2 thresholds).** Same encoding family as
   item 1 (SPEC-bud-openlegs §b). Unblocked by: the same PF-1
   decoder, then a constants pass on the unpacked image. Until
   then no ANC/CA threshold number may be quoted.
3. **ULLA post-timeout target state.** Narrowed to the dispatch
   function at rkof 0x32710–0x328a8+ (pool at 0x32898–0x328b0).
   Unblocked by: decoding that one function's jump table with the
   window-scan Capstone method that worked for the log site
   (SPEC-bud-openlegs §a2).
4. **Kernel watchdog consequence.** rkof consequence is log-only
   (closed); rkos's own wrapper at 0x5f98 has no direct BL or
   pointer anywhere in rkos (exhaustive scan). Unblocked by:
   tracing the function-pointer table(s) that reach 0x5f98, or a
   formed-state emulator run that arms the kernel watchdog.
5. **APMU mailbox protocol.** APMU's format is resolved (Cortex-M
   RAM image); its internal states/thresholds sit in unlabelled
   high-entropy tables. Unblocked by: decoding the rkof↔APMU
   mailbox/register-window protocol first (SPEC-bud-openlegs §d) —
   the segment alone cannot name its states.
6. **B2P numeric command ids (Pro 3).** Names exist only in the
   Gen 3 readable image; Pro 3's table is inside CTAB's packed
   region. Unblocked by: item 1 (CTAB unpack), or a disassembly
   pass over the bud's B2P handler table in rkof (handlers not yet
   enumerated — SPEC-bud-case-pair §6).
7. **Ghidra decompile pass (PA open leg 1).** Retried ×3 in PF:
   aborts at `Script not found: Decompile` with JAVA_HOME set to
   the on-disk JDK 21. Unblocked by: a working decompile script
   path in the 11.4.2 install, or a scripted single-function
   decompile via the existing `rkofproj` project
   (SPEC-bud-openlegs §5). No PF claim depends on it.
8. **Cross-build update-offer policy.** The case's deny path is
   proven; whether a different build train is always denied is
   UNKNOWN (SPEC-bud-case-pair §2). Unblocked by: decoding the
   offer-comparison branch in STFW, or a second-build case asset
   to diff against — neither is on disk.
9. **Case-swap / bud-swap policy.** Detection proven both sides;
   the consequence (re-pair, host prompt, refusal) is UNKNOWN
   (SPEC-bud-case-pair §3). Unblocked by: STFW pairing-SM branch
   decoding around the coupling-check result.
10. **CTAB `uuid` entry + header field 2 (0x3558/0x352B).**
    Semantics unknown (SPEC-case-system §§1.3–1.4). Unblocked by:
    item 1 for the entry; field 2 has no named unblocker beyond a
    second model's CTAB to compare (Pro 2 value already differs —
    role still unknown).

## 6. Ranking

Ordered by gain-per-risk. PA items appear only where §3 moved
their evidence (PA-14, PA-2/PA-15 bundle); PA-1 and PA-13 stay
retired and are not ranked; PA-18 is recommended closed.

| # | Item | Gain | Risk | First step |
|---|---|---|---|---|
| 1 | **PF-1** — dedup decoder (tooling) | High: unblocks sbd thresholds, CTAB unpack, B2P ids, PE A1 retest | Low: offline, self-verifying via DGST | Anchor alignment on ls00/string cluster |
| 2 | **PF-3** — Studio FOTA readiness preflight | Medium: flash-safety discipline becomes code | Low: refusal-only, pure, unit-tested | Extend `flashGates.ts` plan input |
| 3 | **PA-14** (strengthened) — per-segment digest manifest for .CUSTOM | Medium: drift/provenance detection, now with a signed reference shape (SPEC-im4m §4) | Low: build tooling only | Add segment SHA set to the custom manifest writer |
| 4 | **PF-2** — per-class case-tone gating (bud) | Medium-high: fixes D1/D2 audible class | Medium: VP trigger path | The `start_air_pair` VP-trigger disassembly (case-analysis.md §7.4) |
| 5 | **PA-2 + PA-15 + PF-4** — diagnostics bundle | Medium: every future hardware observation attributable | Low-medium: log/record only | TB watchdog mapping (PF-4 step 1), then the joint tranche PA already scoped |

**Recommended first tranche: PF-1 + PF-3.** Both are checked
against the two standing rules:

- *Incumbent rule (AGENTS.md):* PF-1 has no incumbent (no decoder
  exists in programme tooling — §2, PF-1). PF-3 extends the
  incumbent (`flashGates.ts`) rather than building beside it, and
  its gap was verified by grep, not assumed.
- *Automatic-inclusion rule:* neither item is firmware, so neither
  enters a .CUSTOM build; their validation is their own —
  PF-1: byte-exact expansion validated by IM4M DGST match on every
  unpacked segment (a decoder that fails this is discarded, not
  shipped); PF-3: unit tests in the `flashGates.test.ts` style
  covering each new refusal code, plus the existing flashGates
  suite green. PF-2 and PF-4, when their turns come, enter a build
  only after emulator validation under the standing gates, per
  the rule — PF-2 additionally needs its disassembly step first,
  PF-4 its TB watchdog mapping (and dies if the mapping shows no
  gap).

Skipped, deliberately: any candidate built on the case as a
computer (§4 — no TB substrate), any sbd-threshold candidate
(blocked, §5.2), and a standalone `srvn`-style signing-nonce
candidate — the .CUSTOM manifest already records build provenance
and PA-14 (rank 3) covers the digest half; a nonce alone buys
nothing the manifest does not.
