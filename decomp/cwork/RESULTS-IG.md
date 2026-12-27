# RESULTS-IG — the func_/fn_ self-call defect class (found by Task IF)

Census, fix and re-adjudication of the implicit-declaration
class IF flagged on 0x08359f4c: a shipped source calling its
own entry (or another callee) by an undeclared name. Under
gcc13 the call compiles with a warning, the symbol stays
undefined, and the chain models the call as external; under
gcc15 the same source is a hard error, so the record is
locked to gcc13 by a defect, not by a property of the code.

**Outcome: the class has exactly 2 self-call records, both
fixed and both re-earned at their standing tier under both
compilers; 1 further shipped-source hit (an undeclared
non-self callee) fixed and restated with the attribution in
§1; 9 census hits sit in the reference tree and are out of
class (§2). One §4 config keep: 0x08359f4c moves to
gcc15@-Os, −4 B.** Payload: `adjudication-ig.json`
(3 entries, all PROMOTE restatements of records already in
C; census unchanged at 7,238 in C of 11,228 active).

## §1 The one non-certification, reported first: 0x082197b8

Per the brief, the record whose fresh figures fall below
its standing is reported here, at the top, with its
attribution — not buried.

0x082197b8 (Ghidra-adapted source, Task FV) called
`thunk_FUN_08309de0(...)` at 3 sites with no declaration
anywhere — the FV adapter's `FUN_ -> ext_` rename missed
the `thunk_` prefix. Fixed: the calls now use the declared
`ext_08309de0` (the chain's binding name for that address),
with argument casts only where the Ghidra int/pointer
mixing required them for a prototyped declaration.

Figures and attribution:

- **The correction is candidate-neutral, proven at the
  object level.** Under gcc13@-Os the corrected candidate's
  `.text.fn_082197b8` is **byte-identical** to the shipped
  candidate's (116 B); the only object-level difference is
  the undefined symbol's name (`thunk_FUN_08309de0` ->
  `ext_08309de0`). No executed byte changes, so no verdict
  change anywhere can be an effect of the fix's semantics.
- **fw-opt cannot certify this record, before or after.**
  The harness's entry finder refuses its Ghidra-style
  `void` entry (both runs abort: "no entry definition
  found"), the IB §6 non-standard-entry class. Run
  directly, the fw-opt driver **link-refuses the shipped
  source**: `undefined symbol thunk_FUN_08309de0 is not an
  ext_<addr> binding or the record's own func_ self-call`.
  So under the current formed chain the defective source
  could not be adjudicated at all; its standing rests on
  FV's std-chain proof.
- **The corrected source formed-measures FAIL** (driver
  run directly, variant at `cwork/ig-variants/`):
  6 comparable, 1 failure (`case arg2=0x0: r0 differs`),
  blocks 9/12, 116 B — **identical under gcc13@-Os and
  gcc15@-Os**. This is a formed-recipe property of a
  void-entry Ghidra candidate (the candidate writes no
  return value; the formed compare reads r0), measured by
  a recipe that never produced this record's standing and
  cannot run its baseline. Per the programme's settled
  rule for recipe-relative measurements (IE §3, IF §2,
  the HG config-sensitivity class), it does not rewrite
  the standing.
- **Payload treatment:** the standing (C-semantic; FV
  std-chain semantic PASS + 128-case extended PASS,
  blocks 12/12) is restated unchanged, with the fix and
  this attribution in the verdict text. The record remains
  std-chain-proven; a formed-chain verdict for it awaits
  a chain that adjudicates void-entry Ghidra candidates.
- Adjacent one-line fix inside this record, flagged
  separately: its pre-existing declaration
  `uint32_t ext_08267e20();` is unprototyped — under
  gcc15's default dialect `()` means `(void)` and the
  file does not compile at all. The variant gives it the
  3-argument prototype its call site uses. Without that
  line the mandated gcc15 leg for this record could not
  run; with it, the corrected file is error-clean under
  both compilers (§5c). This is a different class from
  the implicit declarations — declared, but unprototyped —
  and the census shows it in at least two more
  Ghidra-adapted app sources (0x08285538, 0x082b2a48;
  §2). Not fixed there: out of this tranche's class.

## §2 Census — method and counts

Method (`tools/ig_census.py`, raw: `ig-census.json`):
every `.c` file under `decomp/src` — **11,268 files**,
including the reference tree — passed to both ARM GCC
front ends in batches of 100 with `-fsyntax-only` and
`-Werror=implicit-function-declaration` (chain CPU flags,
`-mfloat-abi=soft`). GCC reports the first implicit use
per (translation unit, callee); hits are de-duplicated by
(file, callee) and every textual call site of the callee
is then enumerated from the source. A hit is in the
self-call class when swapping the `func_`/`fn_` prefix
yields a function defined in the same source.

Counts, identical under both compilers (12 = 12, same
sets; union = intersection = 12):

| class | hits | files | disposition |
|---|---|---|---|
| self-call `func_`/`fn_` (shipped candidates) | 2 | 2 | fixed, re-adjudicated (§3) |
| undeclared non-self callee (shipped candidate) | 1 | 1 | fixed, restated (§1) |
| reference tree (`src/reference/decompiled/**`) | 9 | 2 | out of class, not fixed |

- The reference-tree hits (081d6d98.c ×2 callees,
  08283a08.c ×7 callees, all `func_0x…` Ghidra placeholder
  names) sit in raw decompiler reference output: not
  ledger candidates, not compiled by any chain, no entry
  defined in-file to rename to. Renaming there would
  falsify reference material. Left as found.
- Other-error diagnostics (81 under gcc13, 88 under
  gcc15, samples in `ig-census.json`) sit overwhelmingly
  in the reference tree (unknown Ghidra types). In the
  shipped tree they are: the unprototyped-declaration
  class of §1 (gcc15 only; at least 0x082197b8,
  0x08285538, 0x082b2a48), two `return`-mismatch files
  (fn_08300890 + its S605 twin, pre-existing), and one
  GCC-unparseable file, `bt/lc/leaf_vsqrt.f32_bx__083046e8.c`,
  whose entry symbol literally contains a dot — an
  llvm-et-proven C-byte leaf whose only call is to the
  declared `sqrtf`; it contains no implicit declaration
  (verified by reading; the compiler scan cannot parse
  it under either GCC).
- Because the two compilers' hit sets are identical, no
  hit rests on one compiler's parse alone.

## §3 The self-call class — fixes and re-adjudication

Fix per record: rename the CALL sites to the true entry
symbol; the entry itself never moves (entries are
ledger/record-bound). Re-adjudication via fw-opt with the
corrected source as the variant against the shipped
(defective) source as baseline, under gcc13@-Os and
gcc15@-Os (raw tables `fw-opt-ig-*-table.json`, all
`complete: true`, `tree_restored: true`; the staged
sources are byte-identical to the measured variants, §5c).

| record | sites | gcc13@-Os corrected | gcc15@-Os corrected | outcome |
|---|---|---|---|---|
| 0x08359f4c | 4 (lines 231, 820, 1242, 1553) | C-semantic, 36 cmp, 0 f, 6/6, 3,760 B | C-semantic, 36 cmp, 0 f, 6/6, 3,756 B | standing re-earned under both; config keep (§4) |
| 0x081dd6e8 | 1 (line 213) | C-semantic, 118 cmp, 0 f, 18/18, 456 B | C-semantic, 118 cmp, 0 f, 18/18, 456 B | standing re-earned under both; no config change |

Both baselines reproduced their standings exactly before
the variant ran (36 cmp 6/6 HM; 118 cmp 18/18 GU), so the
comparisons are against live standings, not stale headers.
For both records the corrected source's figures are
**identical to the defective source's** under gcc13@-Os:
making the recursion internal (0x08359f4c) and the
self-call declared (both) moved no comparable case. No
record's verdict drops under its corrected source in this
class.

## §4 0x08359f4c config sweep (IE playbook)

With the fix in, gcc15 is applicable to the record for
the first time. Full sweep of the corrected source
against the gcc13@-Os baseline (3,760 B):

| config | bytes | figures | decision |
|---|---|---|---|
| gcc13@-Os (baseline config) | 3,760 | 36 cmp, 0 f, 6/6 | — |
| gcc15@-Os | 3,756 | held exactly | **KEEP −4 B** |
| gcc13@-O2 | 3,888 | held exactly | discard (grew) |
| gcc15@-O2 | 3,812 | held exactly | discard (grew) |

The keep is recorded in the payload
(`probe_semantic_build: gcc15@-Os`). llvm-et@-Os not run:
IE §1 closed that class under the standing recipe (the
GCC-only chain flag), not repeated per row. Note the
contrast with IF §4: on the *defective* source gcc13@-O2
also measured 3,888 B — the O2 growth is a property of
the config, not of the defect.

## §5 Gates (Ship-It)

All gates re-derived by `tools/ig_gates.py` (run after
staging; output quoted here):

- (a) Figures vs raw output: every figure in §1/§3/§4
  re-derived from the fw-opt table JSONs and
  `ig-979b8-driver.json` — PASS, including the baselines'
  standing reproductions and both 0x082197b8 driver runs.
- (b) Counts re-derived: census 12/12 hits, 5 files,
  2 self-call-class per compiler, identical sets;
  payload = exactly the 3 shipped-source records — PASS.
- (c) Staged sources syntax-checked as a set under
  gcc13 and gcc15 with
  `-Werror=implicit-function-declaration`: clean, and
  each staged file byte-identical (cmp) to the variant
  fw-opt / the driver measured — PASS.
- (d) Name scrub: 0 matches for the maintainer's
  personal name across the IG artefacts and the three
  staged sources — PASS.
- (e) Confinement with the corrected sources staged:
  `build_segment.py --model 865 --baseline custom`
  reports `confinement_pass: true`; built sha256 equals
  the standing build of record (3996c307…) — none of
  the three records is segment-placed, so the segment
  build is unmoved, as expected.

Skipped, per ponytail: any fix to the reference-tree
hits (not candidates; renaming falsifies reference
material), a census or fix pass over the
unprototyped-declaration class (§1/§2 — a different
defect family, named here for a future tranche), and an
llvm-et sweep (class closed by IE §1). Risk the reader
must know: 0x082197b8's standing remains a std-chain
proof that the current formed chain cannot re-measure
(§1); if the programme ever re-bases standings onto the
formed recipe wholesale, this record — like IF's
0x082f6a50 and IE's 0x081cee50 — will need its verdict
re-earned under whatever recipe then holds, and its
formed figures on file here (FAIL, 6 cmp, 9/12) are the
starting evidence, not a concealed drop.
