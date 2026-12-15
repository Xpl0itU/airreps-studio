# RESULTS — Task DR (C-conversion tranche 6, 2026-12-15)

Sim word-table-jump support landed and verified against a
known-good dispatcher; both named word-table units
adjudicated (one promotes whole, 26 records); the named
fragment remainders closed (0x082d447c unit, 4 records; the
three 0x08281b94 fragments at their true entries); the
divider cluster's shared body verified from its main entry
with one provably unreachable block (stays, by the
0x08273894 precedent); six coverage-partial band singles
promoted at full coverage after bespoke steering.
New totals: **286 C-byte + 423 C-semantic + 230 asm + 60
unattempted = 999** (+4 out-of-census = 1,003 accounted).
Ledger record-diff for this tranche: exactly 62 records
changed, all confined to `c_conversion` (39 promotions,
23 stay-reason replacements).

Baseline note: RESULTS-DQ's headline read 412 C-semantic +
65 unattempted; the tier-filtered count over both current
ledgers (work and fork, identical) reads 410 + 67 before
this tranche. DR reports against the measured baseline.

## Item 1 — sim word-table jumps + the two units

`tools/gen_band.py` changes (the fork diff is exactly
these):

- **Word-table jumps (wtab):** `ldr pc, [rb, ri, lsl #2]`
  over an absolute-address table. The table base is
  materialised by a backward `const_of` scan (adr /
  add rd,pc,#imm / ldr-literal / movw [+movt] / mov); the
  entry count comes from the guarding cmp/bhi pair on the
  index register (same convention as the TBH tables);
  entries are 32-bit words, target = entry & ~1, validated
  in-span and outside the table range. `_split_blocks`
  adds the targets as leaders, `successors` returns them,
  and the sim renders a switch over the index register.
  The semantics are architectural (published ARM
  behaviour). Three sites exist in the corpus, all the
  same compiler idiom (`cmp idx,#N; bhi default; adr rB,#4;
  ldr.w pc,[rB,idx,lsl#2]`): 0x0828a458, 0x082526b0,
  0x08252b58.
- **Predicated-pop descent fix** (found via the divider
  cluster): a predicated `pop {…, pc}` is a conditional
  return whose taken arm leaves the function, so its sp
  change never propagates to the fall-through path;
  `_compute_deltas` now treats exactly that form as
  delta-neutral (any other predicated sp-changer still
  raises). IT-arm tracking inside each linear sweep lets
  predicated `bx` / pop-with-pc fall through instead of
  ending the sweep, and `successors()` returns the
  fall-through for predicated return-form endings.
- **IT flag suppression:** inside an IT block a 16-bit
  data-processing instruction does not update flags
  (cmp/cmn/tst/teq exempt); a 32-bit encoding carries an
  explicit S bit. The sim now suppresses flag emission
  for 16-bit forms under an effective IT condition.
  Root-caused on the divider body (16-bit `rsb` at
  0x081ca1e0 vs 32-bit `lsrs.w` at 0x081ca2be).
- **RRX:** `rrx`/`rrxs` rendered via a carry-in rotate
  helper.

Regression gate, re-run after every change above: the
promoted TBH dispatcher 0x082db53c (span 968) renders
**byte-identical** under the pre-change and post-change
sim, and its full Task DQ ladder passes unchanged
(standard PASS; generic corpora 148 + 96 compared, zero
failures).

**0x0828a3dc unit — PROMOTED (26 records).** Span 2256,
131 blocks, **full coverage 131/131, zero failures**
(standard 128, generic 148 + 96, bespoke 94 compared).
Head TBH on (a1−1), 12 cases; case 2 flows into the wtab
jump (34 entries); three deeper TBHs. Steering: callee
sequence models, a callee write model for the frame
halfword the bit-test bodies read, and object field
pokes. The unit start and all 25 in-span rows convert;
one of them (0x0828a434) is census-tier.

**0x08252600 unit — stays asm (58/158).** Span 2668;
standard PASS, generic 244 compared zero failures; two
bespoke rounds (the ext_081f424a object lookup modelled
to 0 and to a scratch object; the second word table's
25-entry index sweep) raise coverage from 32/158 to
58/158, zero failures throughout. The remaining 100
blocks are the deep per-message case bodies, each gated
on its own found-object field state; they need per-body
steering rounds beyond this tranche.

## Item 2 — named fragment remainders

**0x082d447c unit — PROMOTED (4 records).** Span 1018,
**44/44 blocks, zero failures** (standard 128, generic
148 + 96, bespoke 38). Self-relative message dispatch;
the two hardest blocks sit behind a persistent-global
gate byte at 0x14242dcc+0x81, which the harness's seeded
RAM presents as 1 for the bespoke case seeds used (found
by seed search, constrained to keep the message-object
dereference inside the mapped image window).

**0x08281b94's fragments — all three PROMOTED at their
true entries.** The recorded enclosure was wrong; each
fragment is its own entry: 0x08282898 (span 20, 1/1),
0x08282c98 (span 28, 3/3), 0x0828331c (span 4, 1/1 —
a lone `b.w` thunk). All: standard PASS, generic
148 + 96 compared, zero failures. (0x08281b94 itself was
not re-adjudicated; its DQ state stands.)

**Divider cluster — stays, with the body verified.**
The shared body is the soft-float double core at
0x081ca2e4; the main entry 0x081ca1ac (span 632)
adjudicated: standard PASS, generic 244 compared zero
failures, bespoke 30 zero failures, **40/41 blocks**.
The one uncovered block, **0x081ca3b2, is provably
unreachable**: its only predecessor is 0x081ca3a6 with
the teq unequal; 0x081ca3a6's only predecessor is
0x081ca39a with its beq not taken; entry to 0x081ca39a
is only via the Z=1 arm of the beq at 0x081ca1d2. Z=1
there arises only when (A1) the exponent fields are
equal and r0==r2 — then the teq at 0x081ca3a6 is equal
and routes to 0x081ca3be; (A2) fields equal with the
teqeq Z=0 — then the itttt path sets Z=1 only in the
B-special case, and 0x081ca39a's it-ne re-test of r5
routes to 0x081ca3fa; or (B) fields differ — again the
itttt path, Z=1 only in the B-special case, routing to
0x081ca3fa either way. Every entry path routes to
0x081ca3fa or 0x081ca3be. Per the 0x08273894 precedent
(full block coverage or stay) the unit stays asm.
The wrappers/fragments 0x081ca424, 0x081ca42e,
0x081ca444, 0x081ca44e, 0x081ca468 stay: they
tail-branch **backward** into the shared body, which a
single-entry forward-span candidate cannot express
(descent from a wrapper yields only its own block; the
branch target renders as a return). The shared body
itself is differentially verified from the main entry.
Named machinery step for a future tranche: multi-entry
candidates. These five rows keep `c_conversion` null;
their disposition is recorded here and in
adjudication-dr.json (the DQ fragment precedent).

## Item 3 — coverage-partial population, smallest first

Target list: 41 coverage-class asm records in ledger-size
order (44 B – 604 B). Promoted at full coverage after
bespoke steering (all: standard PASS, generic 148 + 96
compared zero failures unless noted):

| record | span | blocks | bespoke | steering essence |
|---|---|---|---|---|
| 0x08275c98 | 106 | 8/8 | 5 | get-or-create callee models + a write model setting the checked halfword |
| 0x08205ce8 | 558 | 36/36 | 5 | head memcmp modelled 0; compare sequence 17-nonzero-then-0 for the second scan |
| 0x082c68cc | 562 | 24/24 | 8 | TBH byte sweep; gate byte poked; per-case callee models |
| 0x08305498 | 520 | 45/45 | 10 | calendar: state pointer poked via its pool global; hi/lo bound split; negative-hour rollover via the seconds field |
| 0x0828cd14 | 676* | 52/52 | 11 | *ledger extent 584 truncates the TBH; true span per the programme extent rule. Per-case callee models/sequences |
| 0x08206fc4 | 558 | 28/28 | — | walk-shaped: generic corpora complete only at raised caps (gen 75 @ 3M, gen2 89 @ 10M, zero failures); the 300k failures were cap artefacts (DP's standing note) |

Stays with fresh evidence:

- **0x0829598c** — 13/13 blocks, generic 244 + bespoke
  8 zero failures at a raised 3M cap, but the standard
  corpus's fixed 40k harness cap returns INCONCLUSIVE
  (84/128 compared). Does not promote on an
  INCONCLUSIVE standard verdict (DQ precedent). The
  unblocking step is a cap-raised standard run in the
  harness itself.
- **0x0827a380** — bespoke 5/5, 6/6 blocks, zero
  failures; the standard/generic corpora are
  environmentally infeasible (the unmodelled table
  walk runs over demand-mapped memory to the insn cap
  on nearly every case; a 900 s bounded full-ladder
  run did not finish). A harness-throughput stay, not
  a divergence.
- **0x081ce0e0** — 25/27 after 43 seed-mined bespoke
  cases; the last two blocks need compound seeded-state
  conditions the mining did not reach.
- **0x0822b20c** — standard INCONCLUSIVE (51 compared),
  generic 183 zero failures, 47/59 blocks.

Base ladder only (standard PASS, generic 244 compared,
zero failures; bespoke steering not attempted this
tranche — their ledger justifications now carry the
coverage figure): 0x081fde74 9/35, 0x08274a30 11/26,
0x08201284 11/32, 0x08295798 9/36, 0x082745ac 3/43,
0x081dce68 26/51, 0x082e61a4 12/44, 0x08295158 8/44,
0x082c5dec 24/43, 0x0824d5d4 8/35, 0x082934ac 29/43,
0x08350ed4 25/52, 0x082f94c0 5/34, 0x082388a0 9/59,
0x08348098 8/50, 0x082c744c 20/39, 0x082d1b4c 26/40,
0x08200e04 27/36.

Not adjudicated this tranche (ledger untouched, stated
plainly): 0x082914c8, 0x08296038, 0x0827e8c8 (an early
batch snapshot exists but its process was later
SIGTERM-killed and a direct re-run contradicted its
figures for a sibling record, so the snapshot is not
evidence) and the ten smallest-first targets beyond
index 29 (0x08202668, 0x08348554, 0x0826c668,
0x08263328, 0x0820a0f4, 0x081d8f20, 0x082a3b30,
0x08274788, 0x0829a12c, 0x082d9840). Environment note:
batch verification in this tranche was unreliable
(long processes reaped, output files lost); every
promoted record above was verified by an individual
run in this session.

## Totals

Before DR (measured, both ledgers): 286 C-byte + 410
C-semantic + 236 asm + 67 unattempted = 999 (+4
out-of-census).
After DR: **286 C-byte + 423 C-semantic + 230 asm + 60
unattempted = 999 (+4 out-of-census = 1,003
accounted).** Both counting ways agree (census-tier
filter and raw form count over the same records:
raw C-semantic 451 + 4 out-of-census).
Promotions: 39 records (26 + 4 unit rows, 3 fragments,
6 singles); of these, 13 are census-tier (6 asm→
C-semantic, 7 unattempted→C-semantic).

Tooling landed with this tranche: `tools/gen_band.py`
(wtab + predicated-descent + IT fixes above),
`tools/verify_dr.py`, `tools/verify_dr_batch.py`,
`tools/stage_dr.py`, `tools/dr_blocks.py`,
`tools/dr_dump.py`, `adjudication-dr.json`.

## Next tranche (DS) — scoped

Remaining asm: 230 records; remaining unattempted: 60.

- **Coverage-partial steering continues to be the whole
  game:** ~180 records, now including the 18
  base-ladder records above (coverage figures recorded,
  bespoke steering is the per-record next step), the
  13 un-adjudicated smallest-first targets, and
  0x08252600's 100 deep case bodies (per-body rounds).
- **Cap-raised standard harness:** a cap variant of the
  standard corpus runner unblocks the 0x0829598c class
  (full coverage already proven at raised caps) and
  re-verdicts 0x0822b20c.
- **Multi-entry candidates** for tail-branch wrapper
  clusters (the divider cluster's five rows are the
  named first case).
- **Smaller generator gaps** (operand kind, udf, mov
  into sp, ldmdb, smlawb — 1–6 records each, from DQ's
  census).
- **Unchanged separate workstreams:** S705/S605
  promotion tranches, the boot-region remainder (97 asm
  of 150), the 7 hook-containing functions, the 9 held
  Task U functions, the three Xtensa MagicPairing C
  modules.
- **Justified stays not to retry:** the non-returning
  records, DM's caller-frame fragments and FP-protocol
  records, 0x08273894 and now 0x081ca1ac (provably
  unreachable blocks — promotion would need the same
  programme-level decision for both).
