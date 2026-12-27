# RESULTS-IC — size-ledger: per-function size accounting for the S865 conversions

HZ ranked plan item 3. For every converted function: stock
span vs the bytes our C build actually produces, taken from
build artefacts, with totals reconciled to the byte against
the segment build. Tool: `decomp/tools/size-ledger/` (Rust
driver, std-only, portable by construction like fw-opt) +
`size_compile.py` batch helper. Output table:
`decomp/cwork/size-ledger-s865.json` (7,238 rows). Run: one
fresh segment build (~10 s) + 6,398 candidate compiles at 3
workers (~5.5 min wall on this box, ~1.5 shared cores).

## §1 Method — two evidence kinds, never conflated

Per RESULTS-IB §6, rows carry one of two evidence kinds:

- **segment-placed** (840 of the table's rows): the function
  is placed by `build_segment.py --model 865 --baseline
  custom`; its build bytes are the placed section's size in
  that build's own link map (`build/segment/865-custom/
  link-map.txt`, fresh build, sha256 3996c307…,
  confinement_pass: true). The segment build places only
  its byte-PASS manifest subset (modules.json ∩ the
  ledger's AE-era `byte_compare: PASS` field).
- **candidate-compile** (6,398 rows): the shipped source
  compiled by the chain's own cprobe section build —
  `size_compile.py` replicates fw_opt_driver.py's
  standalone compile exactly (cprobe.compile_obj +
  section_bytes, the ghidra_types.h include, the standing
  BUILD_EXTRA_FLAGS, `ft_formed._fp_hard_flags` FP_HARD
  auto-detection). The entry symbol follows gi_formed's
  derivation (a `fn_<addr>`/`func_<addr>` definition in the
  source wins, else `fn_<addr>`).

Build config per candidate-compile row — the record's own
where it carries one (IB's job-file lesson), resolved in
this order, and recorded per row (`build_config` +
`build_config_source` in the JSON):

1. fw-opt job files (fw-opt-selfcheck.json / -demo.json): 4 rows.
2. The promoting tranche's adjudication payload
   (`probe_semantic_build` on a PROMOTE entry): 6,188 rows.
3. Any payload's PROMOTE entry (single distinct build):
   defined as the next fallback; fired 0 times in this
   run — every compiled row carrying a payload build
   carries it in its promoting tranche's payload.
4. A single distinct `compiler@opt` token in the source
   header: 6 rows.
5. Chain default gcc13@-Os, flagged `default`: 200 rows.

Resolved configs: gcc13@-Os 6,394; gcc15@-Os 2;
gcc15@-O2 1; llvm-et@-Os 1. Stock span is the ledger
`size` (adjudicated span; the 166 rows carrying a
`size_correction` also expose the census span in the JSON).

## §2 Reconciliation — the gate, PASS to the byte

Scope, stated exactly: the segment build places (a) census
functions from its byte-PASS manifest subset that survive
its containment audit and are not superseded by the
MagicPairing module slot, (b) the four ULTRA native-form
sections, (c) the MagicPairing carve sections (module,
hook, pointer, BT-name data). Everything else in the
segment is residue. The link map was parsed for every
placed output section and matched to the manifest by
(symbol, address); the sums reproduce the build report's
own provenance accounting (`build/segment/865-custom/
report.json`) exactly:

| class | link-map Σ | report provenance |
|---|---|---|
| census source (986 sections) | 305,442 | 305,442 |
| native forms (4 sections) | 300 | 300 |
| source-hook (7) | 28 | 28 |
| source-pointer (3) | 12 | 12 |
| source-data (1) | 12 | 12 |
| module-c-source (1) | 8,064 | 8,064 |
| residue (681) | 1,377,790 | 1,377,790 |
| **partition total** | **1,691,648** | **segment_len 1,691,648** |

Non-residue Σ 313,858 = report `promoted_source_bytes`;
986 + 4 + 12 = 1,002 = report `promoted_functions`. The
tool aborts (table marked `"complete": false`) if any of
these checks fails; all passed on the delivered run.

The remainder, named: of the 986 placed census functions,
**840 are in today's converted table**; the other **146**
are placed by the build on the AE-era `byte_compare: PASS`
field while their current `c_conversion` standing is an
asm stay from a later tranche (the fragment/extent
classes — e.g. 0x081cad0c, EW: "no C-convertible extent
exists"). They are in the reconciliation sum (the build
does place them) but are not converted rows, so they are
not in the table. Conversely, 6 converted rows sit in the
manifest but are not placed — 0x08230b68 / 0x08230d84
(superseded by the module slot), 0x082d4838 / 0x082d483c /
0x0834312a (contained alternates), 0x081e64c0 (skipped:
semantically-verified-only) — and carry candidate-compile
evidence or a not-produced entry (§5) instead.

## §3 Totals and distribution (measured rows)

7,238 converted rows (7,233 census + 5 out-of-census);
7,198 measured; 40 not produced (§5; their stock spans
sum to 4,980 B and are excluded from every total below).

| set | rows | stock B | build B | Δ B |
|---|---|---|---|---|
| all measured | 7,198 | 774,538 | 919,526 | **+144,988 (+18.7%)** |
| C-byte | 362 | 2,546 | 2,576 | +30 |
| C-semantic | 6,836 | 771,992 | 916,950 | +144,958 |
| segment-placed | 840 | 174,430 | 193,848 | +19,418 |
| candidate-compile | 6,358 | 600,108 | 725,678 | +125,570 |

Distribution: **grow 6,651 / match 513 / shrink 34**.
Candidate-compile median Δ is +44 B per function: the
gen_band renders are correctness-first register-machine
renders, and C-semantic acceptance never gated on size —
the growth is the render style, measured now for the
first time. fw-opt (Task IB) is the tool that can iterate
on it, one function at a time, under §4's keep/discard rule.

Two artefact classes inside these numbers, stated so the
totals are not misread:

- **Placed sections are section-granular.** A placed
  section covers the module-era function extent, which is
  ≥ the row's current adjudicated span by construction of
  the build's containment audit (never smaller: 0 of 840
  placed rows have a negative delta; median placed Δ = 0;
  405 rows have section > span). The +19,418 placed delta
  is extent-definition difference between the module era
  and the census era, not code growth.
- **The shrink rows are census-span artefacts.** The
  largest "shrinkers" are rows whose census span covers a
  whole unit (or a bogus extent) while the row's own body
  is a small head: 0x082de47c (span 179,262 → build 236),
  0x0828d720 (15,748 → 40; the bogus extent GY recorded),
  0x0828b2fc (5,912 → 40), 0x082953ac (5,100 → 40),
  0x083068f8 (4,694 → 40), 0x0828ca60 (3,120 → 40). No
  optimisation happened there; the span was never the
  function's own body.

## §4 Outliers — largest growers

| address | stock | build | Δ | evidence |
|---|---|---|---|---|
| 0x08359f4c | 154 | 3,760 | +3,606 | candidate-compile |
| 0x082115cc | 160 | 2,428 | +2,268 | segment-placed |
| 0x082f6a50 | 3,474 | 5,076 | +1,602 | candidate-compile |
| 0x08256620 | 76 | 1,512 | +1,436 | candidate-compile |
| 0x082512ac | 228 | 1,164 | +936 | segment-placed |
| 0x0826bfb0 | 660 | 1,584 | +924 | segment-placed |
| 0x082db0b4 | 320 | 1,160 | +840 | segment-placed |
| 0x082db53c | 184 | 992 | +808 | segment-placed |
| 0x0825cb80 | 70 | 856 | +786 | candidate-compile |
| 0x082ca248 | 382 | 1,016 | +634 | segment-placed |

0x08359f4c, 0x08256620 and 0x0825cb80 are HM-era
promotions whose shipped renders are full-descent bodies
(1,731 / 712 / 510 source lines) against adjudicated
spans of 154 / 76 / 70 B — the render covers far more
than the span of record (their proofs report full block
coverage of the span: 6/6, 5/5, 8/8 respectively). Named
here as the first candidates
an fw-opt size pass would look at; nothing about their
behaviour standings is affected. The segment-placed
growers are the §3 section-granularity artefact at its
widest (module-era section vs tightened census span).

**C-byte exactness:** every candidate-compile C-byte row
is size-exact (77/77, Δ = 0), and 282/285 placed C-byte
rows are exact. The only C-byte Δ ≠ 0 rows are three
placed rows — 0x08274398 (38 → 44), 0x0828bc24 (34 → 44),
0x0829548c (26 → 40) — the §3 section-granularity
artefact (their byte-PASS held over the module-era span).
Byte identity remains per-compiler (IB §2): these figures
are under each record's resolved config (§1).

## §5 Not produced — 40 rows, named

No substitute numbers: `build_bytes` is null and the
error is in the JSON row.

- **39 descriptive-symbol sources** — IB §6's refusal
  class: the shipped source's entry is not derivable by
  the chain's `fn_<addr>`/`func_<addr>` rule, so the
  section build has no section to measure. Composition:
  25 rows sharing `src/app/0828/app_fn_0828a3dc.c` (its
  entry is `app_fn_`-named) + 3 sharing
  `src/app/082d/app_fn_082d447c.c`; the ULTRA stock-form
  rows 0x0825cdb4 and 0x08263b0c (their bytes ARE in the
  segment build — as the native-form sections of §2 —
  but their ledger sources are the descriptive stock
  forms); 0x08230b68 (`ret_const_neg1__08230b68`, also
  module-superseded), 0x08230d84, 0x081e64c0
  (`nvdm_cksum_section`, descriptive by design),
  0x081fcec4, 0x08265624, 0x082709d4, 0x08275298,
  0x08342fe0, 0x0834312a.
- **1 compiler rejection** — 0x0824fe24: its own config
  (header) is llvm-et@-Os, and clang refuses the
  GCC-only BUILD_EXTRA_FLAGS spellings
  (`-fno-isolate-erroneous-paths-dereference`) in the
  standing recipe. fw_opt_driver.py's compile fails
  identically; the row is reported, not repaired around.
  (Its bytes do exist in the segment build as one of the
  four native-form sections of §2, 92 B — but as a
  candidate-compile row it produces nothing under the
  chain's recipe, and the table says so.)

## §6 Consistency spot-check vs RESULTS-IB — 4/4

fw-opt's gate records under their recorded configs
(selfcheck job file, resolved at step 1 of §1's order):

| address | size-ledger | RESULTS-IB | |
|---|---|---|---|
| 0x082ba8f8 (gcc15@-Os) | 64 | 64 | ✓ |
| 0x081ca518 (gcc13@-Os) | 684 | 684 | ✓ |
| 0x081d0784 (gcc13@-Os) | 192 | 192 | ✓ |
| 0x0823ae2a (gcc13@-Os) | 388 | 388 | ✓ |

## §7 Gates checklist (Ship-It pattern)

- (a) Figures from raw outputs: every number above is
  re-derived from `size-ledger-s865.json`, the fresh
  segment report and the link map; the §6 figures were
  additionally reproduced by an independent prototype
  compile before the tool was built (4/4).
- (b) Counts re-derived: row counts by form and evidence
  kind sum to 7,238 / 7,198 / 40; evidence sums reproduce
  the §3 totals (174,430 + 600,108 = 774,538;
  193,848 + 725,678 = 919,526).
- (c) Sources build as a set: `cargo build --release`
  clean (one dead-code warning, as fw-opt); the helper is
  the chain's own cprobe/ft_formed modules, imported
  unchanged.
- (d) Name scrub: 0 matches for the maintainer's personal
  name across all new files.
- (e) Confinement: the segment build inside the run
  reported `confinement_pass: true` (the tool refuses to
  proceed otherwise); built sha256 3996c307… matches the
  standing build of record.

## §8 Scope limits (named, not hidden)

- Totals cover measured rows only; the 40 not-produced
  rows' stock spans (4,980 B) are outside them.
- Segment-placed evidence is the placed section's size —
  the artefact the build emits — not a recompilation of
  the row's shipped per-function source; the two evidence
  kinds answer the same question from different artefacts
  and are flagged per row precisely so they are never
  averaged together unknowingly.
- The segment build compiles its module sources with the
  pipeline toolchain (gcc13) and pipeline CPU_FLAGS as
  invoked by build_segment.py (no explicit -O on that
  command line); candidate-compile rows use each record's
  resolved config. Byte identity is per-compiler (IB §2)
  and this table inherits that limit.
- One chain configuration (fw_opt_driver.py's standing
  size compile) is the candidate-compile recipe; records
  proven under materially different configurations (the
  HG 117-record class) are measured under their resolved
  config where the record carries one, and under the
  standing recipe otherwise — the table reports what it
  measures and never rewrites a standing.
