# RESULTS-NC3OPT — Programme NC Stage 3 (final step): optimisation pass on the five positive-delta audio records

Date: 2026-12-29. Base: origin/main 10f92c2ef (worktree
nc3opt-wt, fresh at origin/main; NC itself closed on
b3e4f0c0b, MU-MW landed on top since). Approval: the
maintainer's fresh plain go-ahead for this exact step,
2026-12-29 21:56 ("Yes, go ahead and run it") — covering
git, builds and the measurement/gate chain inside the
fork checkout and the nc3opt-wt worktree, given after the
first NC3-OPT attempt was stopped by an execution-risk
flag on its fetch result (RESULTS-NC3 §4). Emulator-only;
nothing flashed, no package built, no placement work, no
ledger standings changed.

Artefacts: counting runner
`decomp/cwork/tools/nc3opt_run.py` (nc3a_run machinery,
rows redirected), raw rows
`decomp/cwork/nc3opt/nc3opt-rows.jsonl` (5 baseline rows,
all status `done`, 0 validation failures).

## §1 Population and pre-registered keep rule

Population (RESULTS-NC3 §4, from RESULTS-NC3A §5): the
only five ported audio records where Rust executes more
instructions than C — 0x0828d724, 0x0828dbe8, 0x0828be3c,
0x082115cc, 0x082111b0.

Keep rule, pre-registered in RESULTS-NC3 §4 and NOT
adjusted post-hoc: a change lands only if

1. the Rust instruction count drops ≥ 10% vs the
   NC3-A CSV figure, AND
2. the exact hold is unchanged (same comparable count,
   0 failures, full coverage, LZ differential tester
   IDENTICAL), AND
3. the change is .rs-source-only.

Anything else is measured-and-left, reported with its
numbers.

**Placed-set check (before any edit was contemplated):**
the v5 manifest's placed set (`public/firmware/custom/
manifest.json` and `src/lib/custom-manifest.json`, 150
entries each, control record 0x08210a60 present in both)
contains **none** of the five addresses — intersection
empty, verified programmatically. v5's placed sources
and manifest were not touched by this pass.

## §2 Method and daemon validation

MZ basis exactly, via nc3a_run's machinery (iu_driver.py,
IU_COUNT=1, mj_run.analyse over the C/RS case-key
intersection). Daemon: built in-worktree,
`tools/ae2run/build.sh --v2` (x86-64-v2 stamp per the MW
finding; the iv4-wt pinned binary was not used). The
build is bit-identical to the daemon NC3-A used:

```
md5:     51ad2e046334ba7131a94dbae42a9a86  (NC3-A: same)
hostsig: ce3fd0536697590d                  (NC3-A: same)
```

Cross-validation before any row was trusted —
0x081d1738 through nc3a_run --xval on this daemon:
C 38 / RS 114, ratio 3.0, 38 cases, validation [] —
digit-exact against its mj-rows.jsonl row and against
NC3-A's own cross-validation.

Fresh baselines, measured this run on the unmodified
tree (the five .rs files are untouched since before
43bac2b90, verified by git log), reproduce the NC3-A
CSV figures **digit-exact** on both legs:

| address | C (CSV = fresh) | RS (CSV = fresh) | ratio | cases |
|---|---|---|---|---|
| 0x082111b0 | 1,442 | 1,957 | 1.3571 | 103 |
| 0x082115cc | 24,679 | 25,269 | 1.0239 | 116 |
| 0x0828be3c | 3,091 | 3,813 | 1.2336 | 103 |
| 0x0828d724 | 2,571 | 3,497 | 1.3602 | 103 |
| 0x0828dbe8 | 1,891 | 2,644 | 1.3982 | 94 |

## §3 Where the excess lives — cause decomposition

The per-case deltas are a near-constant per-call
overhead, identical on every case of a record (from
nc3a-rows.jsonl per-case data, confirmed by this run's
rows): +5 ×103 (0x082111b0), +9/+8 ×103 (0x0828d724),
+7/+8 ×103 (0x0828be3c), +8 dominant (0x0828dbe8),
+5 dominant (0x082115cc). Both legs' compiled objects
were produced with the chain's exact invocations
(gcc13 -Os flags from cprobe.py + fw_opt_driver extras;
rustc flags from fw_opt_driver_rs.py: opt-level=s,
target-cpu cortex-m4) and disassembled; hand-counted
executed paths reproduce the measured per-case deltas
exactly for 0x0828d724 (25 vs 34), 0x082111b0 (14 vs
19) and 0x0828be3c, and to ±1 on the dominant paths of
0x0828dbe8 and 0x082115cc. The excess decomposes into
three components, all properties of the fixed chain
recipe — **none of the five ports has a source staging
defect** of the class earlier optimisation passes
removed elsewhere (no stack staging arrays, no indexed
staging loops, no redundant reloads; all five sources
are already minimal semantic shape):

**(A) Frame-pointer complex (+2..+3 per case).** Every
Rust leg emits `add r7, sp, #imm` (frame pointer in r7)
that no C leg emits, plus a separate save/restore of
the high register the reservation displaces: r8 via
`str.w`/`ldr.w` in 0x0828d724, fp via `str.w`/`ldr.w`
in 0x0828be3c and 0x082111b0 (in the last two, fp is
saved and restored but never used in the body), an
extra `stmdb`/`ldmia` pair in 0x0828dbe8 and
0x082115cc.

**(B) Constant synthesis (+1..+3 per case).** LLVM
materialises each 32-bit constant as a movw/movt pair
(2 instructions), eagerly at first use on the path;
GCC loads the same constants from the literal pool
(1 ldr), at the point of use. Examples: 0x082111b0
pays 4 vs 2 for its two log constants; 0x0828dbe8's
error path (92 of 94 cases) pays 6 vs 3; 0x082115cc's
entry path interleaves the 0x08339484 pair into its
range check where C pool-loads it later.

**(C) Allocation knock-ons (0..+4 per case).**
Constants and long-lived values parked in high
registers force extra movs into argument registers
(0x0828d724: +4 movs — its C leg pool-loads directly
into argument registers); compare/select form
differences account for ±1 (0x0828dbe8's hoisted
sentinel compare on the acting path, 0x0828be3c's
clz-based bool select vs the C leg's IT block). Loop
bodies cost identically in both legs wherever they
exist (0x082115cc's frame-zero loop and arm-25 scan
loop verified instruction-for-instruction in form).

(A) and (B) are set by the chain's rustc invocation
(fw_opt_driver_rs.py — opt level from the record's
build field, target-cpu, codegen flags), not by
anything the .rs source expresses; there is no
source-level form that makes this rustc/LLVM emit a
literal-pool load or drop the frame pointer. (C) is a
downstream consequence of (A)+(B) register pressure.
A recipe change is outside the pre-registered rule
(.rs-only) and outside this task.

## §4 Per-record verdicts — all five measured-and-left

Keep threshold = RS ≤ floor(0.9 × CSV RS figure):

| address | RS now | keep needs RS ≤ | total excess over C | verdict |
|---|---|---|---|---|
| 0x082111b0 | 1,957 | 1,761 (−196) | +515 = +5/case, all (A)+(B) | measured-and-left |
| 0x0828d724 | 3,497 | 3,147 (−350) | +926 = +9/case, all (A)+(B)+(C) | measured-and-left |
| 0x0828dbe8 | 2,644 | 2,379 (−265) | +753, all (A)+(B)+(C) | measured-and-left |
| 0x0828be3c | 3,813 | 3,431 (−382) | +722 = +7/case, all (A)+(B)+(C) | measured-and-left |
| 0x082115cc | 25,269 | 22,742 (−2,527) | +590 (2.34% of RS) | measured-and-left — arithmetically unreachable: even a zero-overhead port (RS = C = 24,679) drops only 2.34% < 10% |

No .rs file was modified (the decomposition attributes
100% of every record's excess to §3's recipe-level
components; there is no unaccounted residue for a
source reshape to recover, so no speculative edit was
made). With no source change, keep-rule leg 2 is
untouched by construction: gate standings, comparable
counts and LZ results stand exactly as the NC2 gates
left them, and the ledger was not modified.

Labelled suspicions from NC3-B §3, disposition
unchanged by this pass: 0x082115cc's uncapped delimiter
scan (arm 25) has the identical shape in the C source
of record — a shared stock quirk, behaviour preserved;
0x082111b0's item was C-source symbol hygiene only, not
a port defect. Neither is an optimisation candidate.

## §5 Programme NC — final state (this was the last open step)

With NC3-OPT complete, every step of Programme NC is
closed. NC's own accounting stands as landed in
RESULTS-NC3 §5: audio census 135 records (CONTROL 100,
DSP-IPC 17, MIC-IN 7, CODEC 7, OUTPUT 3, ANC-MIC 1);
in-C audio 101 → **108** (Stage 1); **86 of 108**
ported (Stage 2's 81 keeps + 4 pre-existing + the
0x082d5550 repair), port pool **562**; Stage 3 bug hunt
closed with the programme-wide divergence list EMPTY
and zero behaviour-changing fixes; benchmarks 85/85
measured (RESULTS-NC3A); optimisation pass: 5 measured,
0 kept, 5 measured-and-left (§4). NC's headline at its
close was 7,338 in C of 11,228 (Stage 3 moved no
headline figure); the tree headline has since moved to
7,441 under Programme MU-MW, which is not NC work.

Named residue (unchanged from RESULTS-NC3 §5): 27 asm
audio records; 22 in-C audio records unported; the
UNCLASSIFIED follow-ups; the 0x082f85f8 harness
successor item (chain-side: entry callee-saved state);
the labelled suspicions above. The five records of
this pass join the residue as measured-and-left under
the pre-registered rule — reopening them needs a
recipe change (frame-pointer / constant-synthesis
behaviour of the Rust leg), which is a separate
decision, not an NC item.
