# RESULTS-NC2A — Programme NC Stage 2 batch A: Rust ports of 35 C-semantic AUDIO records

Task NC2-A ported the 35-record NC Stage 2 batch A population from the
shipped C sources of record to Rust (`decomp/src/rust/`), under idiom
standard v2 + the IX idiom table (chain-REFUSED idioms stay refused).
Every record was gated with the exact-hold IR discipline (`ir_run.py`
via `gate_pairs.py`): keep iff the Rust variant's comparable count
equals the fresh C baseline's, failures are 0, blocks covered are at
least baseline with blocks_total equal, and the verdict tier equals
the baseline's (C-semantic). A record whose fresh baseline leg does
not reproduce its recorded C-semantic standing (coverage-partial) is a
baseline exclusion: no port is attempted or kept for it, the standing
IR exclusion class. All execution ran on the ae2run daemon; no Python
adjudication anywhere.

This batch was finished by a continuation run after the original
worker was lost to a runtime restart (infrastructure, not a task
failure); its checkpoint commits up to `ac977c1c9` and the chunk
tables under `cwork/nc2a/` were the state of record and were
reconciled record by record (see §5).

## §1 Counts (35 records)

| outcome | count |
|---|---|
| attempted (ported + gated) | 29 |
| keeps | **29** |
| discards (final) | 0 |
| baseline exclusions | 6 |
| **total** | **35** |

Two records (0x081d003c, 0x081d00fc) discarded at their first gate
(chunk c1: 1 failure each, joint-steering r0 mismatch at arg0=0xe0)
were fixed and re-gated as keeps (chunk fix1); they count once, as
keeps. One record (0x0820e544) carries an in-flight port fix completed
by the continuation run (see §4); it counts once, as a keep.

Payload: `decomp/cwork/adjudication-nc2a.json` (29 PROMOTE
restatements, IR9 shape, keeps only). Consolidated chunk table:
`decomp/cwork/nc/table-nc2a.json`; port-meta:
`decomp/cwork/nc/port-meta-nc2a.json`. Chunk tables of record:
`cwork/nc2a/table-{base,c1,c2,c3,c4,c5,fix1,fix2}.json` (the
consolidated table names the table of record per record; fix1
supersedes the c1 rows for 0x081d003c/0x081d00fc, fix2 supersedes the
c2 row for 0x0820e544). LZ raw outputs: `cwork/nc2a/lz/`.

## §2 Per-record table

C .text / Rust .text are the gate legs' candidate .text bytes.
Comparable and blocks are the variant leg's (= the baseline leg's,
exact-hold) for keeps, and the fresh baseline leg's for exclusions.
Unsafe count is `unsafe {` blocks in the port file. LZ is the
`fn_diff_test.py` verdict with its comparable total; corpus (c) was
untestable for every record here (no harvest file supplied), stated
in each raw LZ output, never silent.

| address | disposition | C .text | Rust .text | comparable | blocks | understanding | unsafe | LZ |
|---|---|---|---|---|---|---|---|---|
| 0x081cffcc | keep | 108 | 82 | 103 | 3/3 | partial | 2 | IDENTICAL (233) |
| 0x081d0004 | keep | 96 | 62 | 36 | 4/4 | partial | 2 | IDENTICAL (98) |
| 0x081d003c | keep | 96 | 62 | 36 | 4/4 | partial | 2 | IDENTICAL (98) |
| 0x081d00fc | keep | 100 | 68 | 36 | 4/4 | partial | 2 | IDENTICAL (98) |
| 0x081d0134 | keep | 68 | 40 | 35 | 1/1 | full | 2 | IDENTICAL (97) |
| 0x081d014c | keep | 52 | 26 | 35 | 1/1 | partial | 0 | IDENTICAL (97) |
| 0x081d053c | keep | 88 | 64 | 35 | 3/3 | partial | 0 | IDENTICAL (97) |
| 0x081d895c | keep | 392 | 366 | 113 | 29/29 | partial | 15 | IDENTICAL (243) |
| 0x081da06c | baseline exclusion | 2164 | — | 217 (baseline, coverage-partial) | 141/180 (baseline) | — | — | — |
| 0x081e4fa0 | keep | 72 | 34 | 104 | 3/3 | partial | 1 | IDENTICAL (234) |
| 0x0820e544 | keep | 112 | 88 | 79 | 3/3 | full | 1 | IDENTICAL (208) |
| 0x082111b0 | keep | 44 | 56 | 103 | 1/1 | full | 2 | IDENTICAL (233) |
| 0x082115cc | keep | 3116 | 3488 | 116 | 9/9 | full | 159 | IDENTICAL (246) |
| 0x082221b4 | keep | 184 | 138 | 103 | 7/7 | partial | 3 | IDENTICAL (233) |
| 0x08225fa0 | keep | 164 | 114 | 122 | 17/17 | partial | 2 | IDENTICAL (252) |
| 0x08226340 | keep | 104 | 74 | 103 | 1/1 | partial | 4 | IDENTICAL (233) |
| 0x08228f20 | keep | 56 | 24 | 35 | 1/1 | full | 0 | IDENTICAL (97) |
| 0x08228f34 | keep | 60 | 30 | 45 | 3/3 | full | 0 | IDENTICAL (107) |
| 0x0822a578 | keep | 44 | 16 | 35 | 1/1 | full | 0 | IDENTICAL (97) |
| 0x082327bc | baseline exclusion | 2756 | — | 137 (baseline, coverage-partial) | 36/145 (baseline) | — | — | — |
| 0x08232fb0 | baseline exclusion | 472 | — | 90 (baseline, coverage-partial) | 18/19 (baseline) | — | — | — |
| 0x082350c4 | keep | 108 | 72 | 35 | 3/3 | partial | 3 | IDENTICAL (97) |
| 0x08236f38 | keep | 300 | 232 | 123 | 11/11 | partial | 8 | IDENTICAL (253) |
| 0x08236fe4 | keep | 480 | 376 | 117 | 23/23 | partial | 10 | IDENTICAL (264) |
| 0x08237188 | baseline exclusion | 288 | — | 121 (baseline, coverage-partial) | 8/10 (baseline) | — | — | — |
| 0x08237e78 | keep | 88 | 50 | 21 | 5/5 | full | 0 | IDENTICAL (81) |
| 0x08237ea0 | keep | 300 | 262 | 135 | 12/12 | partial | 8 | IDENTICAL (265) |
| 0x08239030 | keep | 176 | 114 | 143 | 10/10 | partial | 2 | IDENTICAL (273) |
| 0x082512ac | baseline exclusion | 632 | — | 27 (baseline, coverage-partial) | 16/42 (baseline) | — | — | — |
| 0x0825d514 | keep | 52 | 26 | 103 | 1/1 | partial | 0 | IDENTICAL (233) |
| 0x0825dc38 | keep | 68 | 44 | 35 | 1/1 | partial | 1 | IDENTICAL (97) |
| 0x0825e02c | keep | 88 | 44 | 103 | 1/1 | partial | 2 | IDENTICAL (233) |
| 0x082647b4 | baseline exclusion | 284 | — | 80 (baseline, coverage-partial) | 6/9 (baseline) | — | — | — |
| 0x08265370 | keep | 44 | 16 | 35 | 1/1 | full | 0 | IDENTICAL (97) |
| 0x0826537c | keep | 40 | 16 | 35 | 1/1 | full | 0 | IDENTICAL (97) |

## §3 Baseline exclusions (6)

Fresh C baselines formed coverage-partial against the records'
recorded C-semantic standings, so no port was attempted (or, where a
draft existed, it was removed by the original worker):

- 0x081da06c — 217 comparable, blocks 141/180 (table-base)
- 0x082327bc — 137 comparable, blocks 36/145 (table-base)
- 0x08232fb0 — 90 comparable, blocks 18/19 (table-c3)
- 0x08237188 — 121 comparable, blocks 8/10 (table-c3)
- 0x082512ac — 27 comparable, blocks 16/42 (table-c4)
- 0x082647b4 — 80 comparable, blocks 6/9 (table-c4)

## §4 The 0x0820e544 fix

The original worker's LZ run convicted the first port of
0x0820e544: corpus-b case `b-arg0-0` diverged (C passes, Rust r0
differs). The C source of record returns r0 = 0 immediately when the
buffer argument is null (`if (r0 == 0) goto L0820e57a;` — no log call,
no writes); the port had no null guard and called the log callee and
wrote through the null buffer. The worker fixed the port (early
`return 0` on `a0 == 0`, header updated) and re-gated it under the IR
discipline (table-fix2: keep, 79 comparable, 0 failures, blocks 3/3,
112 B → 88 B), but the runtime restart hit before it re-ran LZ: the
file left at `cwork/nc2a/lz/lz-0820e544.json` was byte-identical to
the pre-fix run (`lz-0820e544-first-run.json`, DIVERGENT).

Disposition by the continuation run: the fix is correct against the C
source (verified line by line), the fix2 gate stands, and LZ was
re-run on the fixed port: **IDENTICAL**, 208 comparable, 0 divergent
(corpus a 79/79, corpus b 129 comparable of 130 cases with 0
divergent, corpus c untestable: no harvest file supplied). The
post-fix output replaces `lz-0820e544.json`; the pre-fix DIVERGENT
run is preserved as `lz-0820e544-first-run.json`. This is a port
defect found and fixed inside the batch, not a divergence from stock:
the fixed port matches the C source of record exactly.

## §5 Host migration and the v2 daemon

Mid-run the host migrated and lost AVX-512; the native ae2run daemon
hit the SIGILL class documented in earlier tranches. The original
worker built a v2 daemon in-worktree (`cwork/nc2a/ae2run-nc2a-v2`,
md5 `51ad2e046334ba7131a94dbae42a9a86`, host signature in
`cwork/nc2a/ae2run-v2.hostsig.json`), pinned it via `AE2RUN_BIN`, and
cross-validated it before gating on it: the cross-validation record
0x08258c5c (an IR9 keep, not a population member) reproduced exactly
at 104 comparable / 0 failures / blocks 3/3 / 68 B → 80 B
(`table-xval-v2.json`, matching the pre-migration `table-xval.json`).

The continuation run did not rebuild or re-pin anything. It first
re-ran the cross-validation on the pinned v2 daemon
(`table-xval-recheck.json`): 0x08258c5c keep, 104 comparable /
0 failures / blocks 3/3 / 68 B → 80 B — exact. Only then did it gate
or test anything else on that daemon.

## §6 Continuation-run verification

- Sample re-verification: 4 of the 29 keeps were re-gated solo on the
  pinned v2 daemon (`sel-recheck.json` → `table-recheck.json`), one
  per chunk family plus the fixed record. All four reproduced their
  table-of-record figures exactly: 0x081cffcc 103/0, 3/3, 108→82 B;
  0x0820e544 79/0, 3/3, 112→88 B (also confirming the uncommitted
  on-disk port is the file fix2 gated); 0x082115cc 116/0, 9/9,
  3116→3488 B; 0x0826537c 35/0, 1/1, 40→16 B.
- LZ: all 29 keeps carry an IDENTICAL verdict (28 from the original
  worker, 0x0820e544 re-run post-fix by the continuation run, §4).
- `make rust` over the whole tree (`RUSTC=$HOME/.cargo/bin/rustc`):
  PASS, 509 files compiled, 0 errors, "all ports compile".
- The six baseline-excluded records have no port file in
  `src/rust/` (verified); the only uncommitted port change the
  errored worker left was the 0x0820e544 fix, disposed of in §4.
- `decomp/ledger.json` untouched; nothing pushed. The coordinator
  integrates.
