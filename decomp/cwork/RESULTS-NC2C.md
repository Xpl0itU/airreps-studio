# RESULTS — Task NC2-C (Programme NC Stage 2, batch C: 34 AUDIO records)

Branch `nc2c` (worktree `~/workspace/airreps/nc2c-wt`, from
`origin/main` at a962be675). Not pushed; the coordinator
integrates. `decomp/ledger.json` untouched.

## Counts (sum = 34)

- Population: 34
- Gated (variant leg ran): 26
- **Keeps: 25**
- **Discards: 1** (0x082f87ec)
- **Baseline exclusions: 8** (0x0828f146, 0x0828f14e,
  0x082d5550, 0x082fdc7c, 0x08355bf4, 0x0835df20,
  0x083637c4, 0x083637f8)

Gate: exact hold, IR discipline — keep only if variant
comparable == baseline comparable, 0 failures, blocks
covered ≥ baseline with blocks_total equal, tier equal.
Recipe `gcc13@-Os`, form C-semantic for all 34. A record
whose fresh C baseline leg does not reproduce its recorded
standing is a baseline exclusion (named, not attempted
further), per the task rule and IR precedent.

## Cross-validation (before any porting gate)

The gate was cross-validated on landed IR9 port
0x08258c5c (`decomp/cwork/nc2c/xval-sel.json` →
`xval-table.json`): baseline C-semantic 104 comparable /
0 failures / blocks 3/3 / C .text 68 B → Rust variant
104 / 0 / 3/3 / 80 B, decision keep — exactly the figures
recorded for that record in RESULTS-IR9. All NC2-C gates
below ran through the same pinned daemon (see Incidents).

## Per-record table

C .text / Rust .text are candidate .text bytes from the
gate legs. LZ = `fn_diff_test.py` verdict (corpora a+b;
corpus c untestable throughout — no harvest file supplied).

| address | decision | C .text | Rust .text | comparable (base→var) | blocks | understanding | unsafe blocks | LZ |
|---|---|---|---|---|---|---|---|---|
| 0x0828e3dc | keep | 120 | 106 | 79→79 | 1/1 | partial | 3 | IDENTICAL |
| 0x0828e428 | keep | 92 | 84 | 103→103 | 1/1 | partial | 3 | IDENTICAL |
| 0x0828e460 | keep | 152 | 138 | 109→109 | 12/12 | partial | 3 | IDENTICAL |
| 0x0828e4c8 | keep | 88 | 56 | 104→104 | 7/7 | partial | 3 | IDENTICAL |
| 0x0828e4fc | keep | 264 | 250 | 80→80 | 10/10 | partial | 7 | IDENTICAL |
| 0x0828f146 | baseline exclusion | 8 | — | baseline C-byte 28/0, byte-identical | 1/1 | — | — | — |
| 0x0828f14e | baseline exclusion | 6 | — | baseline C-byte 28/0, byte-identical | 1/1 | — | — | — |
| 0x0828f154 | keep | 60 | 28 | 35→35 | 1/1 | partial | 1 | IDENTICAL |
| 0x0828f16c | keep | 44 | 16 | 35→35 | 1/1 | partial | 0 | IDENTICAL |
| 0x0828f1a8 | keep | 152 | 120 | 4→4 | 6/6 | partial | 4 | UNTESTABLE (see below) |
| 0x0828f208 | keep | 128 | 100 | 94→94 | 7/7 | partial | 2 | IDENTICAL |
| 0x0828f258 | keep | 88 | 66 | 79→79 | 1/1 | partial | 2 | IDENTICAL |
| 0x0828f28c | keep | 120 | 84 | 104→104 | 4/4 | partial | 3 | IDENTICAL |
| 0x0828f2d0 | keep | 104 | 58 | 80→80 | 4/4 | partial | 1 | IDENTICAL |
| 0x0828f584 | keep | 72 | 42 | 28→28 | 1/1 | partial | 2 | IDENTICAL |
| 0x0828f5a4 | keep | 52 | 22 | 28→28 | 1/1 | partial | 0 | IDENTICAL |
| 0x0828f5bc | keep | 196 | 162 | 95→95 | 12/12 | partial | 4 | IDENTICAL |
| 0x0828f63c | keep | 74 | 42 | 28→28 | 1/1 | partial | 2 | IDENTICAL |
| 0x0828f65c | keep | 72 | 40 | 28→28 | 1/1 | partial | 2 | IDENTICAL |
| 0x082adf1c | keep | 172 | 148 | 113→113 | 3/3 | partial | 5 | IDENTICAL |
| 0x082d1942 | keep | 156 | 112 | 29→29 | 5/5 | partial | 5 | IDENTICAL |
| 0x082d5528 | keep | 76 | 48 | 103→103 | 1/1 | full | 2 | IDENTICAL |
| 0x082d5550 | baseline exclusion | 76 | — | baseline FAIL 0 comparable / 103 failures | 0/1 | — | — | — |
| 0x082f7db4 | keep | 156 | 142 | 36→36 | 8/8 | partial | 4 | IDENTICAL |
| 0x082f87ec | discard | 284 | 202 | 104→81, variant 22 failures | 6/6→5/6 | — | — | — |
| 0x082fbd28 | keep | 204 | 136 | 29→29 | 7/7 | partial | 3 | IDENTICAL |
| 0x082fdc7c | baseline exclusion | 7164 | — | baseline coverage-partial 179/0 | 55/374 | — | — | — |
| 0x08309870 | keep | 34 | 6 | 35→35 | 1/1 | partial | 0 | IDENTICAL |
| 0x08355bf4 | baseline exclusion | 276 | — | baseline coverage-partial 115/0 | 5/7 | — | — | — |
| 0x0835df20 | baseline exclusion | 368 | — | baseline coverage-partial 123/0 | 8/10 | — | — | — |
| 0x083637c4 | baseline exclusion | 80 | — | baseline coverage-partial 30/0 | 3/4 | — | — | — |
| 0x083637f8 | baseline exclusion | 84 | — | baseline coverage-partial 30/0 | 3/4 | — | — | — |
| 0x083638dc | keep | 248 | 232 | 28→28 | 1/1 | partial | 0 | IDENTICAL |
| 0x083639ac | keep | 464 | 392 | 83→83 | 3/3 | partial | 10 | IDENTICAL |

LZ detail: 24 of 25 keeps IDENTICAL on corpora a+b.
0x0828f1a8 is UNTESTABLE with the tester's named reason
"no C counterpart in the tree or in git history" — its
C source of record is the FV candidate at
`cwork/fv/cand/sim/fn_0828f1a8__0828f1a8.c`, outside the
tester's resolution; per the task rule this is recorded
and does not block. Full LZ output:
`decomp/cwork/nc2c/lz-report.json`.

Discard detail: 0x082f87ec — variant leg 81 comparable /
22 failures / blocks 5/6 against baseline 104 / 0 / 6/6.
The port file was deleted; the numbers stand here and in
`decomp/cwork/nc/table-nc2c.json`.

Baseline-exclusion detail: for 0x0828f146 / 0x0828f14e
the fresh baseline leg forms at C-byte (28/0, candidate
byte-identical to stock) instead of the recorded
C-semantic standing; for 0x082fdc7c, 0x08355bf4,
0x0835df20, 0x083637c4 and 0x083637f8 it forms only
coverage-partial; for 0x082d5550 it FAILs outright
(0/103). In each case the baseline leg does not reproduce
the recorded standing, so no variant leg was run and no
port is landed for these records.

## Artefacts

- Port sources: `decomp/src/rust/` (25 files, per
  `decomp/cwork/nc/port-meta-nc2c.json`).
- Payload: `decomp/cwork/adjudication-nc2c.json`
  (25 PROMOTE restatements, form unchanged, source
  repointed at `src/rust/<symbol>.rs`).
- Merged gate table (all 34 rows):
  `decomp/cwork/nc/table-nc2c.json`; per-chunk tables,
  selections, gate driver, payload builder and the
  0x082fdc7c translator under `decomp/cwork/nc2c/`.
- Port-meta: `decomp/cwork/nc/port-meta-nc2c.json`.

## Incidents

1. **Daemon / GV admission.** The ae2run daemon was
   built in-worktree (`decomp/tools/ae2run/build.sh`).
   The managed GV admission path failed environmentally
   twice (host OOM kills / timeouts under contention
   with sibling tranches; the V2 binary's parity samples
   passed before the daemon died mid-job). Per the
   MF/MU-B remedy in RESULTS-MF §2, all gates ran with a
   private pin of the worktree-built V2 daemon
   (`AE2RUN_BIN=<worktree>/decomp/tools/ae2run/target-v2/release/ae2run`,
   `AE2RUN_HOST_OFF=1`), after the cross-validation above
   reproduced the IR9 figures exactly.
2. **Host OOM during gate runs.** The chunk-1 and
   chunk-3 wrapper processes and the chunk-4 parent were
   OOM-killed / terminated by the host; per-pair part
   tables persist on disk, and chunk 4 was completed by
   running its remaining pairs individually and merging
   (the merged table notes this). No verdict rests on a
   killed run: every row's figures come from a completed
   part table.
3. **0x082d5550 source anomaly.** Its source of record
   (`..._082d5528_alt.c`) has a body identical to
   0x082d5528's and declares the same C entry symbol; the
   record is baseline-excluded on its own baseline leg
   (FAIL 0/103), independent of the anomaly.
4. **0x082fdc7c translator.** The 3,818-line register
   render was ported by a mechanical translator
   (`decomp/cwork/nc2c/translate_fdc7c.py`); the port
   compiled clean under the tree's rustc route, but the
   record's baseline leg formed coverage-partial, so the
   record is a baseline exclusion and the port file was
   deleted per the exclusion rule. The translator is
   kept as evidence of the attempt.

## Build check

`make rust` (RUSTC=$HOME/.cargo/bin/rustc) over the whole
tree, run after all discards and exclusions were deleted:
**"rust: all ports compile"** (exit 0).
