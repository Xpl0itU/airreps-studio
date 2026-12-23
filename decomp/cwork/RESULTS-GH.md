# RESULTS-GH — Task GH: the candidate-nontermination class, convicted

Scope: the 54 records Task GE left as candidate-nontermination
stays (38 population A census rows, 16 population B Ghidra-only
entries), re-adjudicated under the fixed machinery. Payload:
`adjudication-gh.json`. Ledgers untouched.

**Outcome: 39 promotions (33 pop A + 6 pop B), 15 stays, every
stay individually or per-subshape diagnosed. No record leaves
as bare "nontermination".**

## §1 Conviction — one shape, measured

The class is a single candidate-BUILD shape, and it is Task
FW's shape 3 (unlinked section extraction drops relocations)
living in the standard/probe chain, where FW never fixed it:

- Every candidate in the class was built by
  `cprobe.section_bytes` (unlinked extraction from the compiled
  object). That build carries **no relocations**: each
  `ext_<addr>` call keeps the assembler's placeholder value,
  which decodes as **a branch to the call's own address**.
  The first time any case reaches such a call, the candidate
  loops there forever; the original completes.
- Measured on all 54 (tools/gh_classify.py →
  gh-classify.json): **54/54** section candidates return
  INCONCLUSIVE-nonreturn on the seeded differential; **54/54**
  carry ≥1 self-branch placeholder and ≥1 undefined `ext_`
  symbol in their winning object.
- Minimised on the smallest record, 0x08222580 (8-byte
  push/bl/pop wrapper): the candidate trace parks at the `bl`
  at 0x0822259e; the section candidate is INCONCLUSIVE, the
  same object linked at the real VMA PASSes.
- The linked build (ft_formed._link_extract binding rules) at
  probe strength: **43/54 PASS** outright at 32 cases. The
  residue was never the placeholder: 4 frame-delta records
  (FY family — the formed chain's DY relativization was never
  applied on the std path), 3 walk records (DW family —
  candidates complete only above the standard cap), 1
  FP_HARD record whose GE source was a soft-float render
  (unbindable `__aeabi_fdiv`/`__aeabi_ui2f`), 1 extent
  truncation (0x082f81a0: GE span 78, true reachable span
  92 — the original "completed" only because the
  out-of-span fall-through was abstracted as a return),
  1 in-span cluster (0x082355bc, EB shape), 1 individual
  (0x082ffde8).

So GE's "unconvicted single-shape suspect class" is convicted
as: **the placeholder shape is the nontermination; the
sub-shapes above are what the placeholder was hiding.**

## §2 The fix

New in `cprobe.py`: `linked_bytes(cfg, obj, symbol, addr,
tag)` — links the candidate object at its real VMA (binding
`ext_<addr8>` symbols and the function's own symbol, raising
on any other undefined symbol, so a genuinely unbindable
candidate fails loudly instead of silently) — and
`undefined_symbols(cfg, obj)`.

Applied at the three leaf-candidate build sites of the std
chain, with the same rule at each: *when the winning object
carries undefined symbols, the VMA-runner runs use the linked
build; the section bytes are not evidence for such a
candidate.* Candidates with no undefined symbols are
byte-identical to before; the pipeline model keeps its own
input.

- `ae2_probe.probe_fn`: all VMA-runner runs in the semantic
  ladder use the linked build (the pipeline-model run is
  unchanged). Records decided this way carry
  `"linked_build": true` and an annotated detail.
- `verify_band.py`: the 128-case semantic run uses the
  linked build under the same precondition.
- `fq_steer.py`: same swap. (Its first GH pass predated this
  fix and returned INCONCLUSIVE for all 16 partials — the
  placeholder again, in the steering driver itself. The
  steer stage was re-run after the fix; §3 numbers are the
  re-run's.)

Minimal test (tools/gh_test_fix.py): 0x08222580 re-probes to
C-semantic through the linked build; two already-promoted
control records (one with, one without `ext_` calls) return
exactly their recorded tiers.

## §3 Re-adjudication (tools/gh_readjudicate.py, stages P/V/S/F/X)

- **P (probe, fixed machinery):** 44 C-semantic / 10 asm of
  54; all 54 decided on linked builds. 0x0833fa94 was
  regenerated under the FP_HARD declaration first (its GE
  source was the soft-float render); 0x082f81a0 was probed
  at the corrected 92-byte span.
- **V (verify_band, 128 cases + coverage):** 43 PASS / 1
  INCONCLUSIVE of the 44; 27 confirmed outright, 16
  coverage-partials. The INCONCLUSIVE record (0x0828913c)
  is explained by the formed chain (below).
- **S (FQ steering, fixed):** 4 of the 16 partials confirmed
  (7/7, 10/10, 8/8 class closures); the rest stayed partial
  with named blocks.
- **F (formed chain, FW/FY/FZ configuration):** 22 records;
  7 promotions — the 4 frame-delta records' family (3 at
  full coverage; 0x081f6b00 at 8/9 stays partial), the
  verify-INCONCLUSIVE 0x0828913c (21 comparable, 7/7 — the
  std verify INCONCLUSIVE was a case-family artefact), and
  3 verify partials the steering grid could not close
  (0x08203df0 14/14, 0x082576bc 9/9, 0x0833a11c 9/9).
  0 comparable-case failures anywhere in the formed stage
  except 0x082ffde8 (below).
- **X (declared-model / raised-cap driver verdicts, same
  bar):** 0x081d9b34 **promoted** — DW walk class,
  diagnosed per case (tools/gh_walk.py: blocking case 29
  completes at 1,000,000 instructions; original inside
  300,000), full 128-case PASS at cap 3,000,000, blocks
  4/4. 0x081f6eb4 PASS at cap 3,000,000 but blocks 15/40 —
  coverage-partial stay. 0x08284584 PASS at cap 300,000,
  blocks 15/23 — coverage-partial stay. 0x082355bc PASS
  (109 comparable) under the declared model (EB callees
  {0x08235620, 0x082357f0} + DY relativization), blocks
  16/20 — coverage-partial stay; all 4 uncovered blocks
  are statically reachable from the entry
  (tools/gh_walk.py reach), so they are genuine coverage
  gaps, not sibling-unit territory.

Promotions by deciding stage: verify_band 27, FQ steering
4, formed chain 7, raised-cap driver 1 = **39** (33 census
rows + 6 pop-B entries). Promoted sources are staged per
the FG2 layout with GH proof headers naming the mechanism.

### The 15 stays

- **13 coverage-partials** — semantic PASS under the fixed
  machinery, reachable blocks no case family or steering
  grid exercised; every entry names its uncovered blocks:
  0x081f6b00 (8/9), 0x081f6eb4 (15/40, cap 3,000,000),
  0x0822c060 (13/16), 0x082355bc (16/20, declared model),
  0x082841b4 (7/9), 0x08284584 (15/23, cap 300,000),
  0x08288e48 (10/12), 0x08294178 (8/12), 0x082f81a0
  (13/17 at the corrected 92-byte span — extent correction
  recorded in the payload as `size_correction`),
  0x082f88c0 (15/24), 0x082fbdf4 (11/15), 0x0833b2a8
  (8/11), 0x0835973c (13/21). These join the programme's
  coverage-partial successor population.
- **0x082ffde8 — individual candidate divergence**
  (pop B, 3,958-byte span): confirmed on two independent
  case families (std zero-RAM family; formed all-zero
  case): the candidate writes 0x01 bytes into the
  0x14000000 window from offset 0x247374 where the
  original leaves the seeded zeros, and the exit state
  differs. Not a nontermination and not a compare
  artefact; stays asm.
- **0x0833fa94 — FP render limit**: the placeholder shape
  is cured (linked build completes all cases, matches on
  r0 + memory), but the original's exit value lives in
  the FP register s0 (`vldr s0, [r4]` at 0x0833fab6) while
  the sim render models s0 as a dead integer local in a
  uint32_t-returning function — case 0: orig s0
  0x4A578756 vs cand 0. Promotion needs an FP-return
  render variant the generator does not have; stays asm.

## §4 Regression sweep (tools/gh_sweep.py → gh-sweep.json)

30 already-promoted records sharing the shape's
preconditions (leaf candidates whose sources declare `ext_`
calls; GE pop-A/B probe winners + FQ grand winners)
re-probed under the fixed machinery: **29 return identical
tiers. 1 changed: 0x08233f44** (recorded C-semantic; re-run
asm — semantic FAIL case 0, memory writes differ).

The change is **not** a fix effect, proven by control: with
the pristine pre-GH `probe_fn` restored from git HEAD, the
record produces the identical FAIL. Its probe verdict is
environment-sensitive; its promotion of record rests on
GE's verify proof (128 cases, full coverage 3/3, recorded
in adjudication-ge.json), which this sweep does not
re-judge. No promoted record's verdict is silently changed
by the fix; this disclosure is the report the brief asks
for.

## §gates

Ship-It gates (tools/gh_gates.py, re-derived from the raw
chain files, 2026-12-23) — **all PASS**:

- **(a) headers vs raw — ALL 39 promotions** (the brief's
  bar for a new mechanism): every staged header's coverage
  figures match its deciding raw stage entry; every
  payload stage block equals the raw entry. 0 problems.
- **(b) counts re-derived:** an independent implementation
  of the GH precedence rules over the raw probe + verify +
  steer + formed + driver files reproduces the payload row
  by row: 54/54 rows, 39 promotions (33 pop A + 6 pop B),
  0 mismatches.
- **(c) sources syntax-clean as a set:** all 39 staged
  sources pass `arm-none-eabi-gcc -fsyntax-only`
  (Cortex-M4, hard-float flags where the record is
  FP-declared). 0 failures.
- **(d) name-scrub:** 55 GH product files scanned
  (payload, this report, staged sources, gh-* data,
  gh_* tools); the maintainer's personal name occurs in
  none.
- **(e) segment confinement:** `build_segment.py --model
  865 --baseline custom` with the GH sources staged:
  rc 0, `confinement_pass: true`, diff_bytes_total 8012.
  Pre-integration caveat (standing): the payload is not
  integrated into the ledger, so the staged sources are
  inert for the build until the parent integrates
  adjudication-gh.json; the post-integration confinement
  rebuild is the parent's check.
