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
- B: implementation, three workers, disjoint file ownership per map
- C: gate/review + RESULTS-PB.md (coordinator)

## Known wrinkle
RESULTS-PA.md says PEQ NVKEY at 0xE42C..; SPEC-anc T1 says PEQ slots
0xF27C+slot. Phase A resolves from repo sources; sources win.
