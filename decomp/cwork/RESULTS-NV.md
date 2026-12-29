# RESULTS — Task NV (overnight continuation: porting + optimisation)

Maintainer's overnight directive (2026-12-29 22:49): "I
authorize everything, there are no execution risks at
all, keep porting to rust and optimizing". Chain: pinned
x86-64-v2 ae2run daemon built in-worktree
(`decomp/tools/ae2run/build.sh --v2`), md5
`51ad2e046334ba7131a94dbae42a9a86`, cross-validated
digit-exact before any gating (record 0x08258c5c:
`base C-semantic 104/0 3/3 68B -> rs C-semantic 104/0
3/3 80B (+12) keep`; counting C 21,947 / RS 15,396 —
the snapshot-4/MZ figures exactly). The iv4-wt pin was
never used. No placed (v5) record's source was edited;
the nr-fix units and the custom modules (Task NT's)
were not touched; nothing flashed, no package built.

## Phase 1 — porting: 120 attempted, 100 keeps

Population derived from the ledger at base `fdfe7e4f1`:
in C (C-semantic or C-byte), `.c` source standing, not
yet ported, proof/reason free of coverage caveats —
6,654 eligible of 6,876 in-C unported records (ported
baseline re-derived: 565 ledger rows with `.rs`
sources). First 120 in census order, 0x081ca180 →
0x081cf064, in four parallel batches of 30 (branches
nv-a/nv-b/nv-c/nv-d, each with its own daemon copy of
the same md5 and its own digit-exact cross-validation).

| batch | keeps | discards | baseline exclusions |
|---|---|---|---|
| NV-A (0x081ca180–0x081cacc8) | 21 | 1 | 8 |
| NV-B (0x081cb170–0x081cc344) | 27 | 0 | 3 |
| NV-C (0x081cccfc–0x081ce4d0) | 26 | 0 | 4 |
| NV-D (0x081ce4f4–0x081cf064) | 26 | 0 | 4 |
| **total** | **100** | **1** | **19** |

Every keep: ir_run exact hold (comparable ≥ baseline —
in fact EQUAL on all 100 — 0 failures, blocks ≥
baseline, tier ≥ baseline) **and** LZ differential
IDENTICAL (corpora a+b; corpus c untestable on every
keep — "no harvest file supplied", the tester's
documented blind spot). Per-record tables, gate lines
and counts: RESULTS-NVA/NVB/NVC/NVD.md; payloads
`adjudication-nv{a,b,c,d}.json`; evidence under
`decomp/cwork/nv{a,b,c,d}/`.

Aggregate executed instructions over the 100 keeps
(MZ counting route, case-key intersection sums):
C 30,753,685 → RS 16,467,739 (ratio 0.5355). The
figure is dominated by the gen_band sim-render family,
whose C legs zero a 2048-byte frame byte-by-byte; it
is a property of this population slice, not of the
pool as a whole.

The one discard: 0x081ca180 — baseline reproduced
(21/0, 1/1) but the variant leg FAILed 8/13 (the
register-variable startup helper's sim-form port
disagrees with the formed corpora); port deleted.
The 19 baseline exclusions are records whose standing
did not reproduce fresh (coverage-partial fresh
baselines, tier mismatches, one no-comparable 0/0);
each is recorded with its fresh baseline numbers in
its batch RESULTS; no variant verdict was manufactured
for any of them.

Integration (commit `4d6578eff`, fast-forwarded to
origin/main and verified by `git ls-remote`): the
four payloads applied to `decomp/ledger.json` by
`decomp/cwork/tools/nv_merge.py` — round-trip
byte-exact guard, zero drift against the base tree on
all 100 rows, record-diff = exactly the 100 payload
rows, `c_conversion` field only, census files
untouched. `make rust`: all ports compile.
Confinement build: `"confinement_pass": true`, 8,012
diff bytes inside the change set, 0 outside — the
standing figures unmoved. A 12-row sample of payload
proof figures was re-checked against the batch
RESULTS tables (12/12 present).

**New pool total: 665 ledger rows with `.rs` sources
(565 + 100).** The in-C headline is unchanged (7,441
of 11,228): the 100 keeps restate rows already counted
in C.

## Phase 2 — optimisation of the snapshot-4 outliers

Population derived from
`decomp/cwork/nb-benchmarks-snapshot4.csv` (RS/C ≥
1.5), minus the exclusions in the brief (placed 150,
NB-S3's three, NC3-OPT's five, NT-owned, nr-fix):
**12 records**. Every record was fresh-counted on the
pinned daemon before any edit (MZ route, intersection
sums); 11 of 12 reproduced snapshot 4 digit-exact.

| address | C insns | RS before | RS after | verdict |
|---|---|---|---|---|
| 0x0824b828 | 12,566 | 19,570 (stale) | 3,090 fresh | already fixed by Task MO; snapshot-4 row carried the pre-fix mj-snapshot-3 basis. No action. |
| 0x082de19c | 476 | 789 | **510** | **KEEP** — the two byte-fill loops unrolled to the C's own straight-line shape (−35.3%). Exact hold (38/0, blocks 3/3), LZ IDENTICAL. Commit `ede0b1f2e`. |
| 0x08266534 | 828 | 1,421 | **1,181** | **KEEP** — slot address stepped by 3 instead of re-deriving the stride multiply per iteration (−16.9%). Exact hold (116/0, blocks 12/12), LZ IDENTICAL. Commit `a1528bd82`. |
| 0x082c7ce8 | 948 | 1,580 | 1,580 | attempted (wide-store record build, the MO shape): .text 288→240 B, executed count unchanged. Measured-and-left, edit reverted. |
| 0x0821fd24 | 1,386 | 2,079 | 2,079 | attempted (end-pointer walk replacing the redundant counter): object unchanged — LLVM had already merged the two. Measured-and-left, edit reverted. |
| 0x0833e464 | 260 | 476 | 476 | attempted (shared log constants hoisted): count and .text unchanged — rematerialisation is a codegen choice. Measured-and-left, edit reverted. |
| 0x081d7d6e | 103 | 309 | — | measured-and-left: the port body is already the minimal `a0` return; its compiled object is `push {r7,lr}; mov r7,sp; pop {r7,pc}` against the C's single-instruction return — the excess is 100% the recipe's frame-pointer prologue. No .rs-only remedy exists. |
| 0x0821480c | 1,937 | 3,086 | — | measured-and-left: Task ME already unrolled the probes (2.3882→1.5932); the residual decomposes on the objects into the r7 frame (3 insns vs the C's 2) and movw/movt constant synthesis vs the C's literal-pool loads. Recipe-bound. |
| 0x08204fc4 | 1,867 | 2,855 | — | measured-and-left: port shape is the C's statement for statement (a pure call sequence); excess is frame + constant synthesis. |
| 0x081e9ff8 | 1,042 | 1,674 | — | measured-and-left: same class (call sequence, shape identical to the C). |
| 0x081d4768 | 952 | 1,579 | — | measured-and-left: same class (arithmetic + call sequence, shape identical). |
| 0x08233944 | 1,125 | 1,736 | — | measured-and-left: same class (call sequence, shape identical). |

Phase 2 totals over the 12 (fresh counts): C 23,490;
RS 37,154 as snapshot 4 carried them → **20,155**
with MO's already-landed fix measured fresh and the
two NV keeps applied (ratio 0.858 over the set).

Observation (not acted on): the recovered C source of
0x0821480c carries different log-call constants
(0x08339484 / 0x060778c8) than its standing port
(0x08337F68 / 0x0609EFCB), yet the gate baseline and
the LZ differential both pass on the pair and the
counts reproduce snapshot 4 exactly — the chain
evidently treats the log callee's arguments as a sink.
Flagged for the parent; outside this task's remit.

## Stopping point

Phase 1 complete and landed (100 keeps, pool 665).
Phase 2 complete: all 12 derived targets
fresh-measured, 5 edits attempted, 2 keeps landed
(one commit each, `.rs`-only, ledger untouched per
the NB-S3 precedent), 3 attempts reverted on
unchanged counts, 6 measured-and-left with the cause
named per record, 1 found already fixed. RESULTS-NV
(this file) is the last commit of the task.
