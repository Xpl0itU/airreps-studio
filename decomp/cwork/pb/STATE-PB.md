# STATE-PB — Task PB tranche 1 (PA-1+PA-13, PA-2+PA-15, PA-10)

Branch: pb-tranche1 (off origin/main f17cbfc17). Worktree: ~/workspace/airreps/pb-wt.
Dossier: branch pa-apple (e5b6d0f45), decomp/cwork/pa/RESULTS-PA.md + SPEC-anc.md +
SPEC-connection-pairing.md + SPEC-power.md. Full local copies (plain git show —
rtk truncates long output, do NOT extract dossier text via rtk):
~/workspace/airreps/pb-scratch/pa/

## Scope
- PA-1+PA-13: versioned ANC-delta NVKEY records beside PEQ slots; Rust
  parse/validate/clamp module; clamps at write (Studio/tooling) and at apply;
  caps ANC trim -6..+3 dB, PassThru -6..+6 dB, 0.01 dB steps. PA-13: one
  versioned seal/occlusion model byte beside the PA-1 records, via PA-1 editor.
  Apply path: existing CCNI ANC-gain msgid 0x0D33. Studio: existing NVKEY lab +
  named editor view for the delta records.
- PA-2+PA-15: Rust disconnect-reason taxonomy (15 role-qualified codes,
  SPEC-connection-pairing section 1c) + formatter; thin C call at each teardown
  site in converted connection code; emit over existing RACE/UART log; log-only.
  PA-15: Rust logging shim at sleep/wake registration points (wake cause +
  SLEEP transition registration log, SPEC-power sections 2/4 items 2+6).
- PA-10: caps discipline — Rust AACP flag-evaluation module: advertised set
  derived from serviced set; flags are .CUSTOM options in Studio; default
  preserves stock advertised behaviour; any trim is opt-in and goes on the
  maintainer flag list.

## Rules
- Rust-first for all new logic (idiom standard v2 + IX table; chain-REFUSED
  idioms refused). Thin C-facing surfaces separate and named.
- No Apple code/bytes/coefficients. Specifications only.
- Additive only: no change to existing stock behaviour on any concrete input.
  Anything that would change stock behaviour = named divergence candidate in
  RESULTS-PB.md flag list, NOT implemented as a default.
- Gates on production daemon (OJ Blood pin via standing resolver, no fallback).
  New modules: harness proofs per MagicPairing precedent.
- No package built, nothing into any package, no ledger changes (payload
  proposals only, in RESULTS-PB.md).

## Phases
- A: integration recon -> decomp/cwork/pb/INTEGRATION-MAP.md (worker PB-A)
  — DONE (2026-12-31). Key results: NVKEY discrepancy resolved for the
  target (see below); ownership tables + serial order for shared files
  in INTEGRATION-MAP.md §8; five named gaps in §9 (anc_control sender
  unconverted, no TB sleep/wake registry, caps blob replay unconverted,
  NVKEY free-space grade = source absence, 0x004D honoured = unknown).
- B: implementation, three workers, disjoint file ownership per map
  — RUNNING (2026-12-31): branches pb-b1 / pb-b2 / pb-b3 in worktrees
  pb-b1-wt / pb-b2-wt / pb-b3-wt, all off a0f8d9983. NVKEY allocation:
  PA-1 slots 0xFC23..0xFC26, PA-15 wake-cause 0xFC27 (B1 verifies
  against the NVDM registry dump before any id lands in code).
  Coordinator merges B1 -> B2 -> B3 into pb-tranche1 and reviews the
  combined build_segment.py diff.
- C: gate/review + RESULTS-PB.md (coordinator) — DONE (2026-12-31).
  All three areas merged (B1 -> B3 -> B2; build_segment.py conflict
  resolved keeping both builders, combined diff reviewed). Merged-tree
  verification: default segment sha = standing 3996c307… (tranche is
  default-off inert), all switch builds confinement_pass, harness
  re-runs 64/72/49 green, Studio 47/47, name-scrub 0. RESULTS-PB.md
  carries the per-candidate account + the maintainer flag list (§5)
  + package-inclusion remainder (§6).

## Known wrinkle — RESOLVED by Phase A (sources win)
Both numbers are real, for different chip families. Target S865 =
AB1571AM (AB157x): PEQ custom slots are 0xE42C..0xE42F (preset base
0xE410 + 28, 4 slots) — RESULTS-PA correct (src/lib/peq.ts:333-363).
0xF27C.. is the AB1562 legacy family (peq.ts:346-356); SPEC-anc T1
used the wrong family and "10 slots" (10 = bands/record, 4 slots per
family). decomp/src/include/nvkey.h:28-31 carries the same stale
0xF27C/10 defines — flagged in INTEGRATION-MAP.md §0, correction
assigned to Phase B worker B1 (shared-file serial order §8).
