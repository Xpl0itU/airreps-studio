# STATE-PW — Task PW (Kuna trial) coordinator state

Updated: 2027-01-01 ~20:41 CET — **PAUSED by maintainer's order** (host memory: AirReps ~4.0 GB of 8.0 GB; ae2run footprint/concurrency being fixed first by a separate workstream). No gate runs, no new ae2run launches until the maintainer lifts the pause. Worker was interrupted and ordered to checkpoint + stand down; its own checkpoint (sample progress) lands in its shard/state on this branch.

## Phase 0 — COMPLETE
Shard: `decomp/SHARD-PW-P0.md`, commit `a9514d205`, branch `pw-kuna`, worktree `~/workspace/airreps/pw-wt`.
- Key question POSITIVE: Kuna takes raw ARM Thumb-2 blobs via CLI, no ELF, no Ghidra project.
- Proven invocation: `kuna decompile <bin> <addr> --raw-image --target ARM:LE:32:v8:default --base <base> --isa thumb` (also v8-m / Cortex OK).
- TRAP: target `ARM:LE:32:v4t:default` silently mis-decodes Thumb-2 (exit 0, wrong C). Banned.
- Clone: `~/workspace/tools/src/kuna`, HEAD `3a2995d4ef927ca46228d7d38acb3abbf55561a3`, version 1.1026-dev (latest tag v1.1025), Apache-2.0.
- Binary used for ALL runtime evidence: pinned release v1.1025 linux-x86_64; tarball sha256 `675a08ef7685e11a64b2765858fca5949915c0b686660afc63e8f109e0b3dde0`; binary sha256 `56fd648de4e9035419a4ce5885e9fe94f554c0e8a1776af7ee7314a50dc0c516`; `kuna 1.1025`. Source `make` did NOT complete on this box (restart + OOM kills under load); `slacomp` built from source. A calm-window source-build retry resumes from cargo's incremental cache — if Phase 1 ever runs on a source build, re-pin raw-route behaviour first.
- Telemetry: NONE (no network crates in the 107-package Cargo.lock; decompile path offline).
- Ghidra-backend route (`kuna_ghidra` drop-in) exists in docs, untested; release extension targets Ghidra 12.1.2, ours is 11.4.2. CLI route suffices.
- No firmware corpus contact in Phase 0.

## Phase 1 — IN FLIGHT WHEN PAUSED (worker checkpoint pending at pause time)
Sample fixed in advance, from `decomp/ledger.json` on origin/main: 40 records = 10 controls (C-semantic, standing IDENTICAL, healthy comparable) + 15 coverage-partial + 10 no-candidate/asm-only fn_diff-testable + 5 fragment-of-unit/unit-head-asm. Per record: Kuna candidate (pinned binary, segment image + true base from pipeline tooling) → minimal mechanical adaptation only → fn_diff gate on production Rust daemon (admission verified first) → comparable/verdict/seconds; controls also gate the standing Ghidra candidate same-session; Ghidra timing from repo records or a fresh headless run, never fabricated.
Verdict rules fixed in advance: ADOPT-WORTHY iff (a) no control regresses without a named candidate-quality reason AND (b) ≥3 of 30 frontier records yield gate-passing Kuna candidates (IDENTICAL, or coverage strictly greater than standing partial with 0 divergent). Nothing lands in the ledger regardless.

## Exact next step on resume
1. Read the Phase 1 worker's checkpoint (its shard/state on `pw-kuna`) for sample + completed tallies.
2. If the sample is not yet fully gated, re-dispatch a Phase 1 worker with the same brief (in the coordinator's transcript) to finish the remaining records only.
3. Synthesise RESULTS-PW.md (branch `pw-kuna`, `decomp/` alongside the shards): pinned facts, 40-row table, verdict under the fixed rules, integration recommendation if adopt-worthy, plain summary.

## Standing constraints
- Host controls v5: batch-run/fg-run wrappers mandatory for long jobs; 2–3 concurrent top-level batch drivers; ~3 GB batch budget; frozen = paused, never respawn duplicates; no unlabelled heavy drivers while the Cat Gallery Gradle build runs.
- Token-savers: rtk for heavy shell, ctx for bulk output; reports end with real `Token-savers: rtk N calls, ctx M calls`.
- Name rule; retired daemon port referred to descriptively only.
