# RESULTS-ME — snapshot 2's named regressions chased; IU's F1 settled

**Every instruction count in this report is an EMULATOR
number**: executed-instruction counts under Unicorn (the
ae2run daemon), measured on LB's counting route
(RESULTS-LB §2: iu_driver capture wrapper, counting
daemon pinned via AE2RUN_BIN, ratios over the case-key
intersection of the C and RS legs). Instruction counts
are not hardware cycles (RESULTS-LB §7 applies verbatim).

## §0 Method and the pre-registered keep rule

Baselines: each record's standing port was re-run
through the counting route in this tree before any fix
was attempted. Three of the four Part 1 records
reproduce LB's stored figures to the digit (verdict
aggregate and per-case totals). The fourth
(0x0823abf4) does not, for a named reason (§2.3); its
comparisons are made on case keys common to ME's own
C leg, the standing port and the fix, with LB's ratio
for the standing port reproduced exactly as the
cross-check.

Keep rule, stated before any fix ran: a fix is kept
only if (a) the exact-hold gate passes — driver verdict
C-semantic (the standing tier), comparable EQUAL to the
standing port's baseline, 0 failures, blocks_covered
≥ baseline — and (b) the recounted RS instruction total
over the intersection drops by ≥10% relative to the
standing port's. Discards restore the standing port
byte-identical. One record needed the rule read against
a moving corpus; that is stated in full in §2.3, not
smoothed over.

## §1 Part 1 results (emulator numbers)

| record | ratio before | ratio after | RS insns before → after | Δ | .text before → after | verdict |
|---|---|---|---|---|---|---|
| 0x082476bc | 3.135 | **0.8982** | 2,834 → 812 | −71.3% | 158 → 96 B | keep |
| 0x0821480c | 2.3882 | **1.5932** | 4,626 → 3,086 | −33.3% | 70 → 80 B | keep |
| 0x0823abf4 | 1.8571 | **0.8574** | 3,264,296 → 1,507,125 (95 common keys) | −53.8% | 98 → 62 B | keep |
| 0x082075e8 | 1.9997 | **1.2208** | 6,341 → 3,871 | −38.9% | 140 → 132 B | keep |

All four fixes hold their standings exactly (gate
figures in §2 per record) and are installed in
`decomp/src/rust/`. The snapshot's new max (3.135) is
gone; three of the four ports now execute at or below
1.6x their C legs, two below 1.0x. Payload:
`adjudication-me.json` (4 PROMOTE restatements).

## §2 Part 1 per record

### §2.1 0x082476bc (gather_copy_records) — 3.135 → 0.8982

Cause (disassembly of the standing port vs the C leg):
28 of 30 cases early-return (RS 7 insns, C 9 — the port
is faster there). The whole regression is the 2 cases
that run the 24-step copy loop: RS 1,319 insns/case vs
C 326. Per iteration the C executes ~14 insns (one
unaligned word load/store pair, one halfword pair,
sdiv+mls remainder). The IX form's read side already
lowers to a single word load, but its `to_le_bytes`
byte-loop stores lower to a stack temporary plus two
per-byte store loops (mov/ldrb/adds/cmp/strb/bne per
byte): ~55 insns/iteration.

Fix, in two measured steps:
1. `write_unaligned` word/halfword stores — the C
   performs genuine unaligned stores to the destination
   record, the shape idiom standard v2 §1 keeps
   `write_unaligned` for. Lowers to single str/strh.
   Gate: C-semantic, 30 comparable, 0 failures, 6/6
   blocks; RS 2,834 → 1,094, ratio 1.2102, .text 90 B.
2. The remainder stepped incrementally: the dividend
   (seed + 0x17 − k) is non-negative throughout and
   drops by one per step, so the remainder is the first
   step's remainder stepped down with wraparound at
   zero — the same values, no per-iteration magic
   multiply. Gate: C-semantic, 30 comparable, 0
   failures, 6/6; RS 812, ratio **0.8982**, .text 96 B.
Kept: step 2 (which includes step 1).

### §2.2 0x0821480c (find_free_slot) — 2.3882 → 1.5932

Cause: 126 of 131 cases take the miss path (all three
flag bytes nonzero → the report call). There the IX
loop form costs 36 insns vs the C's 15: the loop
re-derives the stride multiply and loop bookkeeping
per probe (~13 insns for the three probes vs the C's
unrolled ldrb+cbz pairs, ~6), on top of a 7-insn
prologue (r7 frame setup + argument saves) against the
C's 2.

Fix: the three probes unrolled to the C's
sequential-probe shape — same volatile reads, same
order, the third byte carried to the miss path exactly
as the loop carried it. Gate: C-semantic, 131
comparable, 0 failures, 8/8 blocks; RS 4,626 → 3,086
(−33.3%), ratio **1.5932**; .text 70 → 80 B (unrolling
buys instructions with bytes; the series' metric is
instructions). The residual gap to the C leg is
recipe-level, not source-level: movw/movt constant
materialisation where GCC uses the literal pool (the
class D style) and the r7 frame prologue (the F1
class, §3).

### §2.3 0x0823abf4 (find_entry_by_key) — 1.8571 → 0.8574

Cause: per walk step the standing port executes 13
insns vs the C's 7 — and 13/7 = 1.857, the measured
ratio to three decimals. The stride Iterator recomputes
base + 0x12*index per step (add + scaled load), and
its `done` flag lowers through a sub/clz/lsrs sequence
with the Option/find discrimination on top; the C
walks a cursor (ldrb/cmp/uxtb/beq/cmp/add/bne).

Corpus caveat, stated plainly: this record's formed
corpus is not stable across the chain's own history.
LB measured 103 comparable at its as-of tree; the
standing port re-run in ME's tree gives 95 comparable
(LB's C-leg capture no longer intersects cleanly: the
Task KZ ft_formed branch-join reconciliation, landed
after LB's as-of commit, moved the formed walks for
both legs — ME's own C leg forms 103 cases whose walks
run ~10x LB's, and on the resulting intersection the
standing port's ratio reproduces LB's 1.8571 exactly).
So for this record the comparisons are: gate read
against the standing port in the same tree (verdict
C-semantic, 0 failures, 9/9 blocks throughout), and
ratios computed on the 95 case keys common to ME's
C leg, the standing port, and each fix.

Fixes attempted:
- Variant A (v2-conformant: the stride Iterator kept,
  but carrying a walking cursor instead of an index):
  gate C-semantic, 0 failures, 9/9 (101 comparable on
  its own formed corpus), .text 86 B; on the 95 common
  keys RS 3,264,296 → 2,762,463, ratio 1.5716 (−15.4%).
  The cursor removes the multiply; the done-flag and
  find machinery remain.
- Variant B (plain walking-cursor loop, the C's own
  shape; match test ahead of the terminator test, so a
  search for 0xFF still returns the terminator entry):
  gate C-semantic, 0 failures, 9/9 (103 comparable),
  .text 62 B; on the 95 common keys RS → 1,507,125,
  ratio **0.8574** (−53.8%).
Kept: variant B. It retires the stride-iterator form
on the very record that was that idiom's Tier-A demo —
a deliberate, measured deviation from the v2 catalogue
row, taken under the maintainer's optimisation remit:
the iterator abstraction itself is the cost on long
terminator walks (~13 vs ~7 insns/step), and the
v2-conformant variant A recovers only a third of it.
The catalogue row should be annotated with this
record's per-step costings; that annotation is the
IX line's to make, flagged here.

### §2.4 0x082075e8 (process_table_entry) — 1.9997 → 1.2208

Cause: 76 of 79 cases take the gated path (RS 81
insns vs C 41). The IV3 form builds its 8-byte local
buffer on EVERY call, before the branch, through an
8-step volatile byte loop (~33 insns: strb/adds/cmp/
bne per byte) plus two byte writes. The C builds the
buffer only inside the branch, with three wide stores
(word 0, halfword 0, halfword value>>16).

Fix: build the buffer only on the gated branch, in
the C's store shape — one volatile word store and two
volatile halfword stores over the MaybeUninit frame
(every byte written before the address is used; the
frame stays MaybeUninit, no zero-init literal). Gate:
C-semantic, 79 comparable, 0 failures, 5/5 blocks;
RS 6,341 → 3,871 (−38.9%), ratio **1.2208**, .text
140 → 132 B. Shape note, flagged like §2.3's: v2 §1's
zeroing row prescribes an element loop; the wide-store
form is the C's own store shape over a function-owned
frame and the chain accepts it (no refused symbols,
volatile semantics kept), with Tier-A evidence on this
record. A catalogue annotation is recommended.

## §3 Part 2 — F1 (`-C force-frame-pointers=no`): REJECT

IU §6 proposed the flag for the class-C trivial-leaf
tax (the pair 0x0828ca60 / 0x08294d14 at exactly 2.5:
the C candidate is a 2-insn constant return; the port
executes 5 — push {r7, lr} + mov r7, sp + movw + movt
+ pop).

Sample (stated): the class-C pair plus six leaf-shaped
ports (no ext callees) spanning the ratio range, all
carrying the r7 frame prologue under the standing
recipe — 0x081d9e5c (1.5024), 0x081cc090 (1.1622),
0x081d7228 (1.1071), 0x082d4e24 (1.4118), 0x082ee9f8
(2.0147), 0x08361c0c (1.5556).

Evidence:
- The class-C pair was run end-to-end through the gate
  with the flag patched into the recipe (iu_driver_f1.py,
  a wrapper that adds the flag to both rustc invocations;
  the standing driver was not modified): verdicts,
  comparable (55 / 79), failures (0), blocks (2/2),
  .text (14 B) and counts (275 / 395 insns, ratio 2.5)
  are IDENTICAL to the standing-recipe runs.
- All eight sample records' objects compiled with and
  without the flag under the standing recipe are
  byte-identical (md5) — so their gates and counts are
  necessarily identical too. A synthetic probe function
  confirms the flag is inert in both directions
  (yes/no/absent all produce the same object).
- Root cause: the emitted LLVM IR carries the function
  attribute `frame-pointer="all"`, which comes from the
  thumbv7em-none-eabi target specification in the
  pinned rustc (1.100.1). `-C force-frame-pointers` is
  a one-way switch — it forces frame pointers ON where
  a target would omit them; `=no` restores the target
  default, which for this target is Always.
  `-C llvm-args=-frame-pointer=none` is likewise inert
  against the attribute.

Verdict: **REJECT F1 as specified.** The class-C tax
is real (2 of the leaf's 5 instructions) but the
proposed mechanism cannot remove it on this toolchain:
it is a target-spec property, joining class B as
recipe-inherent. The only route that could remove it —
a custom target JSON with a leaf/never frame-pointer
setting — is a different and larger recipe change than
F1 proposed, untested here and out of F1's scope; it is
noted for JV2 / the recipe owner as the sole remaining
lever, with the caveat that it changes codegen for
every port and would need a population re-gate.
Recommendation: close F1 as rejected; do not carry it
into JV2's recipe.

## §gates (Ship-It)

(a) Baselines reproduced before fixing: 0x082476bc,
    0x0821480c, 0x082075e8 to the digit against LB's
    stored rows (aggregate + per-case totals);
    0x0823abf4's ratio reproduced exactly (1.8571) on
    ME's re-formed corpus, the corpus movement itself
    root-caused to the Task KZ ft_formed change (§2.3).
    Every kept fix was re-gated on its final delivered
    bytes (after header edits): figures in §2 are from
    those runs.
(b) Counts re-derived from the raw captures with
    LB's own intersection arithmetic (me_run.py /
    me_ratio.py replicate lb_run.analyse): cross-leg
    original-count mismatches 0 and per-case status
    mismatches 0 on every recounted record.
(c) Sources: `make rust` over the whole tree with the
    four fixes installed — "rust: all ports compile".
    Per-object symbol audit on the four fixed ports:
    exactly one defined T entry symbol each; undefined
    symbols are only the records' own ext_ callee
    bindings (identical surface to the standing ports);
    zero references to __aeabi_memcpy/memset/memclr*,
    panic_bounds_check, unwrap_failed, copy_from_slice
    or sort machinery.
(d) Name scrub: 0 hits across the four installed
    sources, adjudication-me.json, this report and the
    ME tooling (pattern read from the scrub file, never
    printed).
(e) Confinement: `build_segment.py --model 865
    --baseline custom` — "confinement_pass": true,
    built sha 3996c307f25244d30b1203a457f44abb0a5c29f3b6
    bf5d3087e59e3e681a2148, the standing segment sha,
    unmoved (the fixes touch no placed C; the ports'
    own placement is JV2's rebuild).

Artefacts: decomp/cwork/me/ — me_run.py (one-record
counting-route runner), me_ratio.py (intersection
recount from two captures), iu_driver_f1.py (the F1
recipe-variant wrapper; the standing driver is
untouched), cap/ (per-leg captures for every run:
base/fix/final per record, plus ME's own C leg for
0x0823abf4), variants/ (working sources: for
0x082476bc the kept file is the installed one and the
.bak is the step-1 intermediate; for 0x0823abf4 the
plain variants file is variant A, _b.rs is variant B
before cleanup, _final.rs is the installed source).
The ledger was not touched; integration of
adjudication-me.json is the parent's.
