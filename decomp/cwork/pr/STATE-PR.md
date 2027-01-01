# STATE-PR — best-custom-firmware campaign (Task PR)

Cold-restart state. Updated 2027-01-01 (Phase 0). Coordinator generations:
read this file first, then the latest RESULTS-PR-*.md.

## Charter
Maintainer directive 2027-01-01 14:15: build the best custom firmware,
full creative liberty, prove it works, more Rust ports. Standing gates
unchanged; flash remains the maintainer's separate per-step call;
nothing in this campaign flashes anything.

## Trees / branches
- Campaign branch: `pr-campaign` (worktree ~/workspace/airreps/pr-wt),
  off origin/main 193fe2378. Carries: RESULTS-PR-P0A, RESULTS-PR-P0B,
  ws1-tranche1.csv, the PH guard fix (cherry-pick 33799fb2a of
  pr-guardfix 9473a938e).
- Guard-fix port branch: `pr-guardfix` @ 9473a938e (local only) —
  build_segment.py blob byte-identical to oz-v8's fixed file.
- Build line: `oz-v8` @ 737290b66 (pushed) — v8 candidate + B2S state.
- `oz-expansion` @ 2602b75e3 (pushed) — OZ Phase 0–2 + P3-INC state.
- origin/main @ 193fe2378 — guard NOT fixed there (P0-A verified).

## Precondition (PQ daemon revert) — FAILED at PQ W1, gating FROZEN
PQ worker shard (pq-wt decomp/cwork/pq/W1-REVERT-PROOFS.md; RESULTS-PQ.md
not yet landed): fresh Rust ae2run build (x86-64-v2, md5 c5e6a0ff…)
built PASS, then gv_admit REJECTED it: parity mismatch at 0x081cb500 —
repaired Python mirror verdict FAIL (case 1: r0 differs) vs Rust build
PASS. Resolver NOT edited; production still serves the outgoing daemon
(default flavour unchanged). Control + shadow legs not run (stop rule).
=> PR runs NO gate verdicts until PQ lands a Rust daemon that passes
fresh admission and the resolver flip is recorded. All OZ verdicts on
file were produced on the outgoing daemon (pin md5 3244bc5e…) and must
be named as such in any population claim.

## Ground truth (re-derived Phase 0, origin/main ledger @ 193fe2378)
- Ledger rows 11,650; active census 11,228; dissolved 422.
- In C: 7,441 (C-semantic 7,424 + C-byte 17). Asm-only: 3,782.
  Out-of-census C-semantic: 5 (counted outside the 7,441).
- Rust pool: 666 (OX: 665 ledger .rs rows + 0x081e672c). C-only
  frontier: 6,775.
- Snapshot-6 (588 comparable): C 0.55323 → 0.29295 s est; Rust
  0.27543 → 0.08059 s est (executed insns, 208 MHz, CPI 1.0,
  lower-bound). Raw-CSV digit-row sums reproduce the after figures
  exactly (60,933,783 / 16,763,016 insns).

## OZ inheritance (the campaign resumes here, does not redo)
- v7 (JV4): 170 placed, unpublished, superseded (PH 3 entry
  corruptions; PC 4 pre-fix forms + 0x0828f5bc, since fixed on main).
- v8 (OZ B2, branch oz-v8): package V310.1.865.10.CUSTOM.v8,
  sha256 db039284…, 1,639,680 B; segment 0c9f3406…, 1,774,568 B;
  placed 401/666 (124 in-span entries + 277 relocated); confinement
  PASS (53,419 B inside / 0 outside); NR fix carried (702 B divergent,
  sole deliberate divergence); PH audit Class-1 = 0 (P0-A re-verified).
  NOT accepted: B3 acceptance suite never ran.
- B2R corollary: build blobs ≠ gate blobs for the rs=json class
  (gate compile NY sysroot vs build compile JV4 sysroot).
- B2S (INCOMPLETE at quiesce — §§3, 5 unwritten): exhaustive bytecheck
  (relocated w/ account 232: 199 identical / 33 differing; in-span 114:
  103 identical / 11 differing, of which 2 have NO packaged Rust bytes
  — 0x0828bc80, 0x08294ecc, population label corrected in B2S §5 draft);
  build-form re-gate on segment-extracted bytes: 33 relocated PASS
  (corollary closed for them), 9 in-span FAIL → OUT (0x0828b2fc,
  0x0828ca60, 0x08294d14, 0x082abf16, 0x082ddb98, 0x0833d9ee,
  0x083555cc, 0x0835e978, 0x08364062). Named refusals adjudicated OUT:
  0x0833fa28 (VFP link), 0x0827cbd8 (cluster-span thunk). Owed: §3
  190-record recovery (caves from 0x0837B3E8, sizes = gate cand bytes),
  §5 rebuild with the 9 out + population restated (401 − 9 − 2 relabel
  = 390 pre-recovery), then B3 acceptance.
- PB modules (teardown_log, aacp_caps) still unplaced (PB §6 owed).

## WS1
- Tranche 1 worklist landed (P0-B): 52 records (22 audio C-only,
  13,178 B total; + 30 non-audio tail-clean, 50,638 B). CSV:
  decomp/cwork/pr/ws1-tranche1.csv. Porting starts when gating
  unfreezes. 56 C-only records fail size-sanity (ledger span >
  gap-to-next) — ledger-hygiene follow-up, excluded from tranches.

## Next steps (in order)
1. PQ resolves the Rust-daemon admission failure (its task; PR waits).
2. On PQ pass: re-base check — spot re-gate a sample of OZ build-form
   verdicts on the Rust daemon before trusting the v8 population.
3. WS2: finish B2S §3 (190 recovery, build-form candidates from the
   start — gate the JV4-sysroot form, not the NY form) + §5 rebuild;
   unify the gate/build compile form so the corollary cannot recur.
4. WS2: B3 full acceptance on the rebuilt candidate (OV leg list).
5. WS1: port tranche 1 (audio 22 first), triple-source, NX gates.
6. WS2(c): place PB modules (slots + shipped-form hooks + re-proof).
7. WS3: Phase-2 tail-queue campaign (~2,078 records) as capacity allows.

Token-savers (Phase 0, coordinator + workers): rtk 27 calls, ctx 2 calls
