# RESULTS-IR7 — Rust port batch 7

Task IR7: the next batch of 60 attempts from the
IJ–IJ4 readability-keep pool left by IR6, same
discipline: v2-native from the first line, JD's
shared-helper rule, exact-hold gate per record,
per-object symbol audit, checkpoint commits in chunks
of 5. The ledger is untouched; `adjudication-ir7.json`
is the payload for the maintainer's repointing step.

## 1. Outcome

**60 attempts: 59 keeps, 1 discard.** Two baseline
exclusions were recorded (§3); neither consumes an
attempt — the in-draw one was replaced by walking one
record further into the draw, as the brief prescribes.

Per chunk (C candidate .text → Rust candidate .text,
from the merged chunk tables):

| chunk | keeps | C .text | Rust .text | delta |
|---|---|---|---|---|
| b1a | 5 | 532 | 586 | +54 |
| b1b | 5 | 436 | 480 | +44 |
| b1c | 5 | 672 | 708 | +36 |
| b2a | 5 | 476 | 482 | +6 |
| b2b | 3 (+1 discard, +1 baseline exclusion) | 324 | 364 | +40 |
| b2c | 5 | 344 | 382 | +38 |
| b3a | 5 | 788 | 810 | +22 |
| b3b | 5 | 760 | 846 | +86 |
| b3c | 5 | 406 | 488 | +82 |
| b4a | 5 | 416 | 444 | +28 |
| b4b | 5 | 388 | 392 | +4 |
| b4c | 5 | 330 | 358 | +28 |
| b5a (replacement) | 1 | 160 | 180 | +20 |
| **total** | **59** | **6032** | **6520** | **+488** |

Every keep is an exact hold: variant verdict equals
the record's standing (C-semantic throughout), equal
comparable count, 0 failures, blocks covered ≥
baseline. Each keep's C source of record was removed
in its checkpoint commit (13 checkpoints, all pushed
to origin/main and verified there).

## 2. The discard: 0x08223954

The record's three gate bytes are read from frame
+1024/+1028/+1032 — above the C frame's zeroed bound,
in what the IJ3 header calls the harness-poked
stack-argument area, "transcribed verbatim, never
modelled". The Rust port read the same offsets from
its own frame buffer; under the gate's joint steering
case (stackarg+0x4=0x0, stackarg+0x8=0xffffffff) the
two builds' return values differ (variant FAIL 36/1,
blocks 4/5 against the baseline's 37/0, 5/5). The
record's behaviour depends on the C frame's stack
geometry, which a Rust port under the idiom standard
cannot reproduce. Discarded with the shipped C
untouched; the port file was removed. This is a
stack-geometry limit, not an idiom refusal, and no
rewrite was attempted: there is no faithful
transcription to rewrite to.

## 3. Baseline exclusions (2)

- **0x08209d9c** (`mode_set_state_byte`, the draw
  head): re-checked before excluding, as the brief
  requires. The registry still names no
  `build_and_send_record_3` — it appears in neither
  `name-registry.json`'s by_clean_name, nor any
  entry's symbol, nor ambiguous_clean_names — and the
  baseline leg re-run for IR7 fails in
  `ft_formed._link_extract` with the same undefined-
  symbol error IR6 recorded. Task IT2 has not named
  the callee. Standing untouched, C kept; portable
  once the registry names the callee.
- **0x082f7ec0** (chunk b2b): the baseline leg
  returned coverage-partial (22 comparable, 0
  failures, blocks 8/12) instead of the standing
  C-semantic, on two consecutive runs (32 s and 23 s —
  deterministic, not a load flake). The harness cannot
  currently cover the shipped C's own blocks, so no
  port could be gated. C untouched, no port gated;
  replaced by draw record 0x082433ca (chunk b5a,
  keep, +20).

Both are recorded with full reasons in
`cwork/ir7/baseline-exclusions.json`.

## 4. Quality accounting

- Understanding: **18 full / 41 partial** of the 59
  keeps (full = descriptive `name__addr` entry symbol;
  partial keeps its `fn_<addr>` name honestly).
- Unsafe: **183 unsafe blocks** across the 59 ports
  (mechanically counted, `unsafe {` + `unsafe fn`);
  **11 ports have zero unsafe** (pure helper-mediated
  or callee-free bodies, incl. the two return-first-
  argument records at 0 unsafe blocks).
- JD's shared-helper rule was checked before every
  helper: all volatile accesses go through
  `src/rust/shared/mod.rs`. Three private helpers had
  no shared home and are flagged as JD2 shared-home
  candidates: `read_sbyte` (sign-extended byte read;
  two private copies with different return types —
  u32 in fn_0822f010, i32 in fn_08358b58),
  `read_frame_byte` (fn_082433ca; the earlier copy in
  the discarded 0x08223954 port is gone with it), and
  `arm_lsl`/`arm_asr` (fn_082edcaa — value-only ARM
  register-shift semantics per the IR2 precedent; the
  C helpers' carry side channel is written but never
  read in that record, stated in the port's header).
- Two rustc refusals were fixed and re-gated to keeps
  on the same attempt (the IR6 rewrite precedent):
  0x082edcaa (literal `0xF5DB as i16` out of range →
  the C's own signed value −2597) and 0x082b8adc
  (E0308, u32 passed to the u8 `write_byte` → the C's
  truncation cast). The first refusal rows remain in
  the pair tables on disk.
- The FP class remains unexercised: the pool holds no
  fp_hard records.

## 5. Environment incidents (recorded, not hidden)

- Early background gate runs proved unreliable: two
  completed b1b background runs left no table on disk,
  and two OOM-hit background runs produced corrupted
  artefacts (a spurious rustc refusal for 0x082a7b70
  and wrong figures for 0x0820ebcc). Those artefacts
  were discarded; from then on all gating ran in
  foreground pair or single runs, and every table was
  verified on disk in a fresh call before use.
  Verdicts, comparable counts and blocks were stable
  across every clean run; baseline .text sizes wobbled
  by a few bytes between runs (informational only,
  never the gate).
- Caveat on chunk b1a: its table came from a
  background run that persisted and was committed
  before the hazard above was understood. Its verdicts
  stand on the same footing as the stable cross-run
  verdicts, but its .text figures may carry the
  environment sensitivity seen in b1b; its C sources
  are deleted, so it cannot be re-gated.
- The shared checkout carries another tranche's
  paused interactive rebase (not this batch's). It was
  left exactly as found: gates ran there (warm chain),
  all commits were made and pushed from a linked
  worktree on the workspace disk. One checkpoint
  verification initially passed vacuously after a
  `git rm` pathspec failure broke the command chain
  (the commit had never happened); it was caught by
  inspecting the worktree log, redone, and from then
  on every `git rm` path was taken from the selection
  files' source fields and the origin tip's commit
  subject checked. One further checkpoint command was
  interrupted by a service restart; state was verified
  before continuing (the commit had landed).

## 6. Cumulative Rust state

- Before IR7: 329 of 485 IJ–IJ4 keeps (67.8%).
- After IR7: **388 of 485 (80.0%)**.
- `make rust` compiles all 388 ports clean.
- Ports are not segment-placed (no Rust build path
  into a package; JC2's tranche owns that gap).
  Nothing in this batch changes any package.

## 7. Closing census

The pool was built at 154 records (485 keeps − the
329 already ported − Task IT2's 102-address migration
set − 2 source-not-c records, overlaps as recorded in
`cwork/ir7/pool-dropped.json`). Of the 154:

- 1 head record baseline-excluded (0x08209d9c, §3);
- 61 drawn and gated: 59 keeps, 1 discard
  (0x08223954), 1 baseline exclusion replaced in-walk
  (0x082f7ec0);
- 92 pool records unattempted (31 undrawn draw records
  + 61 undrawn pool records) — the batch stopped at
  its briefed 60 attempts, not at pool exhaustion.

Of the 485: 388 ported, 92 pool records remaining,
1 discard and 2 baseline exclusions standing in C,
2 source-not-c records outside the pool.

## §gates

- (a) Figures vs raw tables: every chunk's verdict
  lines were checked against its table JSON on disk
  before the chunk's checkpoint commit; the §1 totals
  were re-derived programmatically from the 13 merged
  chunk tables. The two corrupted background-run
  artefacts (§5) were discarded before any use; the
  disk tables are the sole source.
- (b) Counts re-derived: the payload builder
  (`cwork/ir7/make_payload.py`) asserts duplicate
  keeps are an error and re-checks every keep's
  exact-hold conditions (variant tier = standing,
  comparable equal, 0 failures, blocks covered ≥
  baseline, blocks total equal); output
  `adjudication-ir7.json` = 59 rows.
- (c) Sources compile as a set: `make rust`
  (RUSTC=$HOME/.cargo/bin/rustc) in the delivered
  tree — all 388 ports compile, exit 0.
- (d) Per-object symbol audit: all 59 new ports
  compiled standalone with the chain's exact rustc
  flags (thumbv7em-none-eabi, opt-level=s,
  target-cpu=cortex-m4); 98 distinct undefined
  symbols, every one an `ext_<addr8>` binding;
  **zero** refused-class symbols (no
  __aeabi_memcpy/memset/memclr, no panic symbols, no
  unwrap_failed, no sort machinery).
- (e) Name scrub: the pattern in
  `~/workspace/.scrub-name` (read, never printed)
  matches 0 files across decomp/src/rust/,
  decomp/cwork/ir7/ and adjudication-ir7.json.
  Segment confinement in the delivered tree (all
  keeps' C sources of record removed):
  `build_segment.py --model 865 --baseline custom` →
  `"confinement_pass": true`, with 8012 diff bytes
  inside the change set and no diff ranges outside
  it. Gates (c)–(e) ran in the delivery worktree —
  the tree that ships — because the shared checkout
  carries the paused rebase noted in §5.
