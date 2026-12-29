# RESULTS-MS2 — Programme MS Phase 2: the 27 displacement size refusals

Task: shrink each of JU's 27 displacement/audit refusals to
≤ its neighbour gap at the record's standing build config
(gcc13@-Os, opt-level=s; no recipe changes), honest
restatements only, every changed port re-gated exactly.
Tree state measured: **origin/main 1593f8904** (the
Phase 1 contained-entry guard had not landed when this
ran; every verdict below is the guard A/B displacement
stage, which Phase 1 does not touch). The ledger and the
census files were not edited; restatements for the 12
changed ports are in `adjudication-ms2.json` for the
coordinator to integrate.

## Outcome

Of the 27: **1 now places** (0x08214188), **2 audit
refusals are cleared** and now refuse only on
displacement (0x08271cdc, 0x08306348), **12 ports were
shrunk and re-gated on exact holds** (the 1 + 2 above
plus 9 more below), and **15 records are at a measured
floor above their gap** with the attempts recorded.
No record was waived or excluded; no behaviour-changing
fix was found or installed (the divergence list is
empty).

Daemon: built in-worktree via `tools/ae2run/build.sh`
(native, sha256 631b702d…; the GV recovery also produced
the v2 build, 39cea41c…, after the worktree's missing
`cwork/fp-band1/` harness data — copied from the main
tree — first starved the admission parity sample; the
iv4-wt binary was never used). Cross-validation before
gating: the standing port of 0x08296b54 re-ran to the
ledger's recorded figures to the digit (C-semantic, 103
comparable, 0 failures, 7/7 blocks, 114 B), and every
gate baseline's cand_text matched the standalone
chain-recipe compile of the same source.

## §1 Per record

Gate figures are baseline → variant (comparable /
failures / blocks, cand_text bytes), from
`cwork/ms2/gates/`. "Floor" = smallest audited size
achieved by any honest restatement tried.

| record | start | gap | technique | final | gate (base → variant) | verdict |
|---|---|---|---|---|---|---|
| 0x08214188 | 130 | 120 | two probe blocks as one short-circuit expression over an inline probe helper | **114** | 104/0 8/8 → 104/0 8/8 | **PLACED** (ON build §3) |
| 0x08202fd0 | 84 | 52 | JU §2c word-zeroing re-derived: byte loop → two word stores (buffer init kept — it is the callee's handoff) | 62 | 103/0 4/4 → 103/0 4/4 | refused, floor 62 |
| 0x08296b54 | 114 | 104 | mode==1 byte pairs as halfwords (0x0101 at +16); key halfword + zero halfword at +4 as one word store (key & 0xFFFF) | 110 | 103/0 7/7 → 103/0 7/7 | refused, floor 110 |
| 0x082abfb8 | 50 | 44 | header bytes 0x08/0x04 at +12/+13 as one halfword 0x0408 | 48 | 35/0 3/3 → 35/0 3/3 | refused, floor 48 |
| 0x083652c8 | 198 | 184 | twelve header bytes (+18..+29, two FF FF FF FF 00 00 groups) as word+halfword pairs | 186 | 35/0 5/5 → 35/0 5/5 | refused, floor 186 |
| 0x08245a30 | 138 | 116 | byte pair +162/+163 as one halfword; equal halfwords +10/+12 as one word 0x01010101 | 132 | 54/0 4/4 → 54/0 4/4 | refused, floor 132 |
| 0x08306348 | 98 (+.bss) | 64 | JU §1a frame fix re-derived: FRAME static → stack-local MaybeUninit frame | 86, audit-clean | 35/0 1/1 → 35/0 1/1 | audit cleared; refused on displacement, floor 86 |
| 0x08271cdc | 172 (+.rodata) | 80 | TAIL_BYTES table computed arithmetically (JU §1c); tail zero bytes as one unaligned word store + one byte store | 138, audit-clean | 103/0 1/1 → 103/0 1/1 | audit cleared; refused on displacement, floor 138 |
| 0x0826c8e8 | 190 | 116 | dead-work removal: word stores to block +8/+12 fully overwritten before the block escapes; zeroing observable only at +15..+19; tail word via write_unaligned | 178 | 97/0 6/6 → 97/0 6/6 | refused, floor 178 |
| 0x08355554 | 188 | 120 | register byte at +1297 + zero byte at +1296 as one halfword (byte << 8) | 178 | 35/0 1/1 → 35/0 1/1 | refused, floor 178 |
| 0x08275d20 | 174 | 96 | dead-work removal: first store to frame +1012 (word3) overwritten by the next store before any read or callee | 172 | 103/0 9/9 → 103/0 9/9 | refused, floor 172 |
| 0x082cd3b8 | 438 | 288 | three symmetric handle drains (+116/+92/+96) as one loop body over a match-selected offset | 420 | 134/0 26/26 → 134/0 26/26 | refused, floor 420 |
| 0x081faf6c | 88 | 48 | word-form zero loop measured 92 (worse); byte loop stands | 88 | — (unchanged) | refused, floor 88 |
| 0x081fb3b6 | 96 | 50 | no restatement applies: body is the 1024-byte frame zeroing, the frame prologue/epilogue for a 2048 B frame, and two calls | 96 | — | refused, floor 96 |
| 0x081fea6c | 342 | 224 | 13 callees, deep conditional tree; call histogram shows no repeated structure to restate; the frame zero loop's word form measured worse on 0x081faf6c | 342 | — | refused, floor 342 |
| 0x082006a4 | 694 | 472 | 21 callees, script body, no repeated structure | 694 | — | refused, floor 694 |
| 0x0820c2ec | 134 | 108 | report-tag base+delta restatement measured identical (134; LLVM rematerialises the three tag constants) | 134 | — | refused, floor 134 |
| 0x0821abdc | 102 | 68 | bit-test restatement of the shifted-word sign test measured identical (102) | 102 | — | refused, floor 102 |
| 0x08220810 | 330 | 228 | merged word store at buf +28 and walking-cursor byte scatter both measured identical (330) | 330 | — | refused, floor 330 |
| 0x0823ed18 | 290 | 256 | report-tag base+delta restatement measured identical (290) | 290 | — | refused, floor 290 |
| 0x082cac18 | 292 | 212 | dead first top-nibble mask in the state-1 address computation removed — measured identical (292; LLVM already eliminates it) | 292 | — | refused, floor 292 |
| 0x0828bf00 | 168 | 120 | u16-arithmetic formulation measured worse (182) | 168 | — | refused, floor 168 |
| 0x0828f67c | 180 | 136 | frame port; the shared-tag delta form is the class measured identical on 0x0820c2ec / 0x0823ed18; body is frame zeroing + record build + 4 calls | 180 | — | refused, floor 180 |
| 0x082d2da8 | 140 | 100 | two symmetric flush halves differ in callee, field widths and argument order; no honest shared form (JU §2c method: structure checked) | 140 | — | refused, floor 140 |
| 0x083610fc | 310 | 220 | division + descriptor field assembly; the C's deliberate pointer re-reads are kept; no repeated structure | 310 | — | refused, floor 310 |
| 0x083616c0 | 186 | 124 | word-form buffer zeroing measured worse (188) | 186 | — | refused, floor 186 |
| 0x08365380 | 100 | 92 | signed-byte test restated as top-bit test — measured identical (100) | 100 | — | refused, floor 100 |

Why the floors are floors: the remaining bytes are the
frame-pointer prologue/epilogue and 2048 B frame
arithmetic (the class-C tax ME §3 proved recipe-inherent
on this toolchain), movw/movt materialisation of the
records' own call constants (class D; the delta
restatements above show LLVM rematerialising them), and
the call sequences themselves. JU reached the same
floors for the §2c fifteen by the same analysis; MS2
moved four of them (0x08202fd0 84→62 via JU's own
restatement re-derived, 0x08296b54 114→110, 0x082abfb8
50→48, plus the two audit fixes) and none reaches its
gap except 0x08214188.

## §2 A gate conviction (kept, reverted)

0x08245a30's first variant also merged the stores at
+158..+161 and +950..+953 into word stores. The gate
convicted it (0 comparable, 35 failures): bytes +161
and +953 are **not** written by the C — a word store
zeroes them, a behaviour change, exactly the
never-drop-initialisation line. The merges were
reverted; only the two merges whose every byte is the
C's to write stand (§1). This is also why the wider
merges were not attempted on other records' partial
runs.

## §3 Verification ON build

`build_segment.py --model 865 --baseline custom
--rust-ports` on the installed tree: **confinement
PASS**, and in the report's `rust_ports`:
0x08214188 is **placed**; the other 26 records refuse
with the same victims as JU's prototype (0x08271cdc
now reaches the displacement guard — victim
0x8271d2c, gap 80 — instead of the object audit;
0x08306348 likewise, victim 0x8306388). OFF build
reproduces the standing segment sha256
`3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148`,
confinement PASS.

Two pre-existing ON-build breakages at current main,
both outside this set, had to be scaffolded around
**locally and uncommitted** (the committed
`build_segment.py` is untouched; the scaffolds were
reverted after the run):

1. `realise_in_span_sites` stops the build:
   0x0825f67c became a Rust-sourced promoted entry in
   the MB integration (post-JV), and the MagicPairing
   site at 0x0825f6f0 falls inside its span — the
   hooked-variant mechanism refuses a non-.S host.
2. The segment link rejects the tree's one float
   port, 0x081e31bc `advance_wrapping_cursor`
   (hard-float object vs the link's soft ABI) — also
   a post-JV (IR8/MB) arrival.

The scaffold run's segment sha (660766d4…) is a
scaffold artefact, not a deliverable. Both breakages
are the coordinator's / Phase 3's to fix; the v5 build
will hit them regardless of MS2. Neither scaffolded
record is an MS2 record or an MS2 record's victim, so
no §1 verdict depends on them.

## §gates

- (a) Gate figures generated mechanically from the raw
  driver JSONs (`ms2/make_payload.py` asserts the
  relaxed keep rule per record — verdict tier equal,
  comparable ≥ baseline, 0 failures, blocks_covered ≥
  baseline — before writing each row; all 12 rows are
  exact holds in fact).
- (b) Counts re-derived from raw artefacts: the 27's
  accounting (1 placed / 2 audit-cleared / 12 changed /
  15 floors, overlaps as tabled) recomputed from the
  standalone compiles, the gate JSONs and the ON-build
  report.
- (c) Sources: `make rust` over the whole tree with the
  12 edited ports installed — "rust: all ports
  compile"; installed files cmp-verified byte-identical
  to the gated variants. Per-object audit on the two
  audit fixes: no allocated section besides
  `.text.<entry>` (0x08306348's .bss and 0x08271cdc's
  .rodata are gone); exactly one defined text symbol
  each (the build audit in §3 confirms).
- (d) Name scrub: 0 hits on the MS2 artefacts and the
  installed sources (pattern read from
  `~/workspace/.scrub-name`, never printed).
- (e) Confinement: OFF build reproduces the standing
  sha with the edited ports installed (the ports' own
  placement is the ON build, §3).
- Rust skills: `avoiding-unsafe-rust` read before the
  Rust edits, `unsafe-rust-review` applied to the
  touched unsafe surfaces — no new unsafe surface was
  introduced; the edits reuse the ports' existing
  scoped volatile helpers and one `write_unaligned`
  (0x0826c8e8's tail word and 0x08271cdc's tail run,
  both genuine unaligned stores in the C's own shape,
  ME §2.1 form). Where a skill prescription conflicted
  with a chain-proven rule, the local rule won.

Artefacts: decomp/cwork/ms2/ — compile.sh (chain-recipe
compile/size helper), ms2_gate.py, gate_batch.sh,
gates/ (base + variant JSONs and logs for the 12
changed records), variants/ (the gated variant sources;
the installed files in src/rust/ are byte-identical
copies), make_payload.py, obj/ (disassemblies).
Payload: decomp/cwork/adjudication-ms2.json (12 rows).
