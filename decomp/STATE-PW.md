# STATE-PW — Task PW (Kuna trial) coordinator state

Updated: 2027-01-02 ~00:15 CET — **COMPLETE. Verdict: NOT
ADOPT-WORTHY** under the rules fixed in advance. Deliverable:
`decomp/RESULTS-PW.md`; Phase 1 shard
`decomp/cwork/pw/SHARD-PW-P1.md`; data in `decomp/cwork/pw/`
(results.jsonl, results.csv, kuna/, cand/). Nothing landed in
the ledger; the standing pipeline is untouched.

## Outcome in one paragraph

40/40 records gated on the round-2 production daemon (md5
04d1e0385d22b83848f9284b2d49307e; freshly admitted on both
hosts the trial straddled, no threshold touched). Rule (a):
10/10 controls gated worse with Kuna candidates than with
the standing candidates re-gated same-session (7 named
structural reasons, 3 semantic mis-decodes with no reason
found) — not cleanly met. Rule (b): 1 of 30 frontier records
gate-passing (0x082c0b84, no-candidate, PASS 13/15) against a
≥3 threshold — not met. Speed: Kuna 1,006.8 s wall total for
40 records vs a 16 s Ghidra headless batch for the same 40
(no per-record Ghidra figure exists; the tool reports none).
Step 0 consistency: the 2 pre-pause records re-gated on the
new binary with NO verdict change.

## Phase history

- Phase 0 — COMPLETE: raw Thumb-2 CLI route proven, pinned
  release 1.1025, no telemetry. Shard `decomp/SHARD-PW-P0.md`.
- Pause 2027-01-01 20:41 → resume 22:56 (maintainer's
  orders); checkpoints `f6f7b6097` (coordinator),
  `5a7bc263a` + `b469816cb` (Phase 1 worker).
- Phase 1 — COMPLETE 2027-01-02: batches checkpointed per
  ~10 records (b2e3484, a702b38, 1622b3e, 3f8df0d, 3824250,
  dcff161); worker state in `decomp/cwork/pw/STATE-PW-P1.md`.

## Standing facts for any future re-look

- Kuna takes raw ARM Thumb-2 blobs via CLI; target
  `ARM:LE:32:v4t:default` silently mis-decodes Thumb-2 —
  banned; use `ARM:LE:32:v8:default` with `--isa thumb`.
- Kuna 1.1025's emitted C on this corpus is regularly not
  compilable as emitted (undefined `struct_0`, bare-address
  subscripts, pseudo-symbols CARRY4 / UnsignedDoesSaturate),
  drops return values, and invents arguments. A re-look needs
  a materially newer release AND a fresh sample; do not
  re-run this one.
- The one genuine yield, 0x082c0b84's candidate, lives in
  `decomp/cwork/pw/cand/` for the conversion line to take up
  under its own discipline if it ever wants it.
