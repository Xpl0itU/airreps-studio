# RESULTS-IV3 — Rust idiom-standard-v2 adoption, batch 1 (2026-12-28)

Audit data: `decomp/cwork/iv3-audit.json` (also
`decomp/cwork/iv3/iv3-audit.json`); rust-skills axis:
`decomp/cwork/iv3/iv3-axis2.json`; raw adjudication tables:
`decomp/cwork/iv3/tables/table-c1..c4.json`; payload:
`decomp/cwork/adjudication-iv3.json`. The ledger was not
touched; the parent merges the payload.

## 1. V2 audit

Population: every ledger row whose `c_conversion.source` is a
Rust file at audit time — **269 ports** (the parent integrated
IR5's 60 during the audit; the audit ran against the 269).
Excluded per the brief: IX's 10 demonstration records and IV2's
active batch of 60 (union of `decomp/cwork/iv2/sel-*.json`,
re-verified disjoint from this batch: overlap 0).

Audited: **199**. v2-fail: **183** (body-fail **173**;
naming-only 10). Violation classes (mechanical indicators —
brace-matched unsafe spans, register-name regex, literal-offset
counts; rewrite decisions were made by reading each port):

| class | count |
|---|---|
| function_wide_unsafe | 122 |
| register_style_names | 118 |
| entry_unnamed | 109 |
| offset_arithmetic_no_struct | 82 |
| c_shaped_index_loop | 15 |
| zero_init_literal | 14 |
| refused_idiom | 0 |

No port in the population uses a REFUSED idiom. The
zero-init-literal class includes one deliberate retention:
0x082883bc's frame is the C's function-local **static**, whose
`[0; 512]` initialiser is BSS zero-fill, not a local buffer
shortcut (see §3).

## 2. Rust-skills axis (Task JM, adopted 2026-12-28)

JM landed mid-task (`decomp/cwork/RESULTS-JM.md`); the axis was
graded with `decomp/cwork/iv3/audit_axis2.py` against the
adopted `unsafe-rust-review` standard as it applies to ports:
(a) every unsafe block's justification (helper name, scoped
shape, or why-comment per v2 §5.6) must survive the
claim-vs-code check; (b) header claims classify in the
review vocabulary. Precedence held throughout: idiom standard
v2 + the IX table outrank the adopted skills on any conflict;
no conflict arose in this batch.

Graded on the final tree (all 50 keeps staged):

- **440 unsafe blocks** across the 199 audited ports;
  **25 unjustified blocks in 4 ports**, all raw-era `fn_*`
  ports outside this batch: 0x08209fbc (21 of 23 blocks),
  0x08299468 (2 of 5), 0x08294a64 (1 of 1), 0x0835833c (1 of 1).
  They fold into the remaining population (§5) — JM's rule is
  that justification fixes ride a port's gated restatement,
  never a standalone comment retrofit.
- Header claims: 153 ports state LOCAL FACT + INVARIANT
  claims, 46 LOCAL FACT only, **0 unclassified, 0 AXIOM**
  (no port header needs an axiom; the volatile discipline is
  a project invariant, and every header's behavioural claim
  is a traced-from-the-body local fact).
- All 50 batch rewrites were written to both standards: every
  surviving unsafe site is a documented `#[inline(always)]`
  helper carrying one raw operation, an FFI call in its own
  scoped block, or the one scoped frame-zeroing block; the
  axis grader finds **0 unjustified blocks in the batch**.

## 3. Rewrite batch — 50 attempted, 50 keeps

Selection: the first 50 body-failures, fully-understood first
(70 full / 103 partial among the 173), then size ascending
(stock sizes 40–86 B). Four chunks of 13/13/13/11. Every
baseline was measured fresh against the standing port; a keep
required the exact hold (variant tier ≥ baseline tier, equal
comparable, 0 failures, blocks covered ≥ baseline).

**Outcome: 50 keeps, 0 discards, 0 driver refusals, 0 aborts
retained** (one daemon-layer stall after the runtime restart
was resumed from the on-disk tables; the three affected legs
re-ran and are recorded in table-c3 like the rest). Every
baseline reproduced its ledger form (C-semantic, 0 failures).

Per-keep figures are in the payload verdicts and
`decomp/cwork/iv3/keep-stats.json`. Aggregates:

- Candidate text bytes: 4,400 → 4,452 (**+52 B, +1.2%**).
  Six records moved: 0x081faf6c −10, 0x08206cd0 −2,
  0x08210a60 −2, 0x082075e8 +10, 0x08271cdc +22,
  0x082ee9f8 +34; the other 44 are byte-size-identical.
- Unsafe blocks: 151 → 253 (splitting function-wide blocks
  into per-operation scoped blocks raises the count, as in
  Task IV); **unsafe lines: 626 → 331 (−47%)**.
- Access order of volatile reads/writes and FFI calls is
  preserved verbatim in every rewrite; the gate compares
  behaviour and order is part of it.

Idioms applied, by IX table row / v2 section:

- Scoped single-operation unsafe via `#[inline(always)]`
  volatile helpers; control flow in safe code (§5.1/§5.2) —
  all 50.
- Iterator adapters where the extent is proven: `find` /
  `find_map` over fixed tables (0x0823d668, 0x08206cd0) and
  fixed-offset iteration (0x082e28c4, 0x08303694's zero words,
  0x08271cdc's tail bytes) — table row: slice iterators /
  iterator forms, COMPATIBLE.
- `let-else` early return on the iterator result
  (0x08206cd0) — COMPATIBLE.
- `MaybeUninit` + volatile init loop as the chain-honest
  frame/buffer initialisation (§2) — every frame port; the
  plain zeroing loop and zero-init literals were never used.
- Function-owned buffers become safe byte views after
  initialisation (§5, owned-memory rule): 0x08244bec,
  0x082075e8 — the read-modify-write is plain safe code.
- Named mechanical offset constants for sparse layouts
  (§3 fallback) — the majority. **No `repr(C)` struct was
  introduced**: none of the 50 has a proven dense layout;
  all are sparse structs, register blocks, or the chain's
  frame model, where §3 keeps offsets as constants.
- No REFUSED idiom anywhere (incl. `get_unchecked` by policy
  and `unwrap`); unaligned stores stay
  `write_unaligned` inside helpers (0x0829cbf8).
- No entry renames: v2 changes bodies, not identities
  (§4); IT owns the clean-name migration.

Instruction-count deltas: **deferred**. `RESULTS-IU.md` has
not landed; per the brief these 50 join IU snapshot 2's queue
alongside IX's demonstration set, marked there, never
invented here. (All figures labelled here are candidate text
bytes and adjudication counts, not timings.)

## 4. Notes on individual records

- 0x082883bc (`build_descriptor`): the flagged zero-init
  literal is the C's static frame (BSS fill); retained
  deliberately — changing the storage class would change
  cross-call semantics. The rewrite scopes the rest.
- 0x081cf78c (`init_struct_fields`): IT-migrated clean name
  (no address suffix); the variant keeps the symbol and file
  stem exactly.
- 0x08271cdc / 0x082ee9f8 size growth (+22/+34 B) is the
  helper-call form of the descriptor writes; both are exact
  holds and the growth is recorded, not hidden.

## 5. Remaining v2 population

Of the audited 199: **123 body-failures remain** (173 − 50)
plus **10 naming-only failures** — 133 ports for IV4 and
later batches, including the 4 axis-2 ports of §2 (their
justification fixes ride those restatements). The audited
snapshot is `iv3-audit.json`; the live tree has since moved
(IV2's 60 restatements integrated, IR6 ports landed), so a
future batch re-audits before selecting, as this one did.

## §gates

- (a) **Figures vs raw tables:** all 50 payload verdicts'
  figures were re-parsed and compared against
  `tables/table-c1..c4.json` programmatically — 50/50 match
  (exceeds the ≥10% sample rule). Audit counts re-derived
  from `iv3-audit.json`.
- (b) **Counts re-derived:** keeps/discards recounted from
  the tables' `decision` fields (50 keep / 0 other); unsafe
  before counts from the audit, after counts recomputed on
  the staged sources with the audit's own span counter.
- (c) **`make rust` clean** for the whole port set with the
  keeps staged (RUSTC passed explicitly, per the standing
  environment note): "rust: all ports compile". Per-object
  symbol audit on the 50 touched ports: each object defines
  exactly one `T` symbol (its entry) and references **zero**
  refused symbols (`__aeabi_memcpy/memset/memclr*`,
  `panic_bounds_check`, `unwrap_failed`, `copy_from_slice`,
  sort) — 50/50 clean. The same scan was run on the variant
  objects before adjudication (also clean).
- (d) **Name scrub:** 0 matches across the 50 staged sources,
  the audit/axis data, the payload, and this file (pattern
  read from the scrub file, never printed).
- (e) **Confinement:** `python3 decomp/tools/build_segment.py
  --model 865 --baseline custom` with all keeps staged —
  `"confinement_pass": true`, built segment sha
  `3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148`,
  unchanged as expected (ports are not segment-placed;
  reported as measured).
