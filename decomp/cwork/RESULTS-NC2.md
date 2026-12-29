# RESULTS-NC2 — Programme NC Stage 2: Rust ports of the AUDIO set

Date: 2026-12-29. Base: origin/main a962be675 (post-Stage-1). Population:
the 104 in-C AUDIO records not already ported (108 in C after Stage 1;
4 already among the 480 IR ports: 0x08228ea0, 0x082f7d78, 0x082fcbe4,
0x0836382c). Three batches — NC2-A (35, branch nc2a tip f1d3783e0),
NC2-B (35, branch nc2b tip fda804786), NC2-C (34, branch nc2c tip
0a5c221e9) — integrated by the coordinator (payloads
`adjudication-nc2a/b/c.json`).

## Counts (104 attempted)

| outcome | A | B | C | total |
|---|---|---|---|---|
| keeps (exact hold + LZ) | 29 | 27 | 25 | **81** |
| discards (variant leg FAIL) | 0 | 3 | 1 | **4** |
| baseline exclusions | 6 | 5 | 8 | **19** |
| **total** | 35 | 35 | 34 | **104** |

Every keep: variant comparable == fresh C baseline, 0 failures, blocks
covered ≥ baseline with blocks_total equal, tier equal (all
C-semantic). LZ differential tester: 80 of 81 keeps IDENTICAL; the one
exception is UNTESTABLE with a named reason (0x0828f1a8 — its C source
of record is the FV candidate under `cwork/fv/cand/sim/`, outside the
tester's resolution). Zero DIVERGENT verdicts among keeps. Corpus (c)
(harvested entry states) was untestable for every record — no harvest
file supplied; stated in each LZ raw output.

**Port pool: 480 → 561.** Audio set ported: 85 of 108 in-C records
(81 new + 4 pre-existing). The 27 asm audio records have no C source
and are out of Stage 2's scope by definition.

## Gate discipline (all batches)

IR route (`fw_opt_driver_rs.py`, gcc13@-Os; rustc 1.100.1,
thumbv7em-none-eabi, opt-level=s, cortex-m4). Each batch cross-validated
on a landed IR9 port before gating (A/C: 0x08258c5c reproduced at
104/0, 3/3, 68→80 B; B: 0x0825ef5c at 113/0, 4/4, 48→52 B — digit-exact
against RESULTS-IR9). The host migrated mid-stage to a machine without
AVX-512 and the service restarted repeatedly: first-generation pinned
daemons SIGILLed/died, each batch rebuilt its daemon in-worktree on
the new host, re-pinned it privately (MF remedy; md5s in the batch
RESULTS), and re-ran cross-validation exactly before continuing. No
verdict rests on a killed run (C's chunk 4 was completed pair-by-pair
after OOM kills; A's first worker died on a runtime restart and the
batch was finished by a continuation that inventoried its checkpoints
— see RESULTS-NC2A §5/§6).

## Discards (4) — ports written, variant leg FAIL, files deleted

0x08288c94 (94 comp / 1 failure, blocks 13/14 vs baseline 95/0, 14/14);
0x0828c0f8 (82/1, 16/18 vs 84/0, 18/18); 0x0828db40 (5/74, 4/12 vs
110/0, 12/12 — wholesale frame-struct divergence); 0x082f87ec (81/22,
5/6 vs 104/0, 6/6). Numbers in the batch tables; no port landed.

## Baseline exclusions (19) — the fresh C baseline leg does not
## reproduce the recorded standing; no variant leg run (IR precedent)

Two sub-classes:
- **Coverage-partial fresh baselines** vs recorded C-semantic
  standings (15): 0x081da06c (141/180), 0x082327bc (36/145),
  0x08232fb0 (18/19), 0x08237188 (8/10), 0x082512ac (16/42),
  0x082647b4 (6/9), 0x08289610 (11/90), 0x0828b074 (2/3), 0x0828d77c
  (3/7), 0x0828d87c (3/4), 0x082fdc7c (55/374), 0x08355bf4 (5/7),
  0x0835df20 (8/10), 0x083637c4 (3/4), 0x083637f8 (3/4). These are
  the KQ-class standings whose proofs rested on routes that measure
  weaker on the formed chain — a census-evidence matter for the
  re-certification line, not port defects.
- **Tier anomalies** (4): 0x0828bc24 (standing C-byte; fresh baseline
  measures C-semantic 103, 4/4 — the byte tier does not reproduce on
  the formed route), 0x0828f146 + 0x0828f14e (fresh baselines form
  C-byte, 28/0 byte-identical, against C-semantic standings), and
  0x082d5550 (fresh baseline FAILs outright, 0 comparable / 103
  failures; its source of record — the `_alt` sibling — has a body
  identical to 0x082d5528's with the same C entry symbol; flagged as
  a census/source anomaly in RESULTS-NC2C and carried into Stage 3's
  bug hunt as a named lead).

## In-batch port defect, convicted and fixed

0x0820e544 (MIC-IN): LZ convicted the first port DIVERGENT on corpus-b
case `b-arg0-0` — the port had dropped the C source's null-buffer
guard (`if (r0 == 0)` early return: no log call, no writes). The port
was fixed in-batch, re-gated (keep, 79/0, 3/3, 112→88 B), and LZ
re-run: IDENTICAL (208 comparable, 0 divergent). A port defect, not a
stock divergence; the pre-fix LZ run is preserved as evidence
(`nc2a/lz/lz-0820e544-first-run.json`).

## Integration verification (coordinator)

- Sample check ≥10%: 9 keep rows (3 per batch) — ledger proof figures
  re-read against the batches' consolidated tables; all match.
- Record-diff: exactly the 81 payload rows changed, `c_conversion`
  only, forms unchanged (all restatements); no dissolved row touched;
  0 of the 81 rows had drifted on origin/main since the Stage 1 base.
- `make rust` over the integrated tree: **"rust: all ports compile"**
  (562 .rs files: 561 ports + shared module), exit 0.
- Confinement: `build_segment.py --model 865 --baseline custom` →
  `"confinement_pass": true`, 0 diff ranges outside the change set.
- Headline unchanged (restatements): **7,338 in C of 11,228**.
- Name scrub: 0 over payloads, RESULTS files, port sources, and the
  ledger diff.

## Residue

23 in-C audio records remain unported (4 discards + 19 exclusions),
each with a named mechanism above. The discards are port-side work for
a later pass; the exclusions wait on the re-certification line (their
C standings themselves are the open question). Stage 3 benchmarks the
85 ported audio records and takes the 0x082d5550 anomaly and the
0x082f85f8 r4-model asymmetry (Stage 1) as bug-hunt leads.
