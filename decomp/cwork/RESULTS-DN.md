# RESULTS — Task DN: C-conversion tranche 2 (no-assembly rule)

Runner: `cwork/tools/verify_dn.py` (extends the DM ladder with
pokes and callee-effect models: a modelled callee may write through
its entry register values, for callee-filled caller arrays/out-slots).
Raw runs: `cwork/adjudication-dn.json`. All verification below is
from fresh runs in this session.

## Promotions — 12, all C-semantic

### The two DM-directed leftovers
- **0x082779e0** (122 B) — hand translation from the listing (no
  candidate existed): packed frame struct + C99 VLA of exactly
  (3·count+8) & ~7, the listing's own bound. 128-case differential:
  every comparable case identical except r0 = the function's own
  alloca frame address, offset by a constant frame delta (+4) in
  all 109 coverage cases — the frame-address caveat class.
  Coverage 4/4.
- **0x08281ef2** (32 B) — DM's fresh PASS left block 0x08281f06
  uncovered; the directed circular-list corpus (callee-modelled
  predicate: all-zero walk to wrap, NULL-terminated, self-loop,
  match at head / second node, empty list) closes it: 7/7 PASS,
  coverage 6/6.

### The 128–255 B band — 10 of 11 records
Counted from the ledger: 11 asm records. Promoted:
0x081fa67c (12/12 blocks, directed 5/5), 0x08216b64 (21/21, 9/9),
0x08219828 (5/5, 3/3), 0x08272404 (19/19, 8/8), 0x0827801c (15/15,
4/4), 0x08296290 (14/14, 4/4), 0x082966b8 aws_mce_role_scan
(11/11, 4/4), and the three TBH dispatchers below. Every one also
passes the standard 128-case differential (0x08296290 excepted —
see its note).

- **0x08296290**: the seeded families yield 0 comparable cases by
  construction (the entry callee must fill the caller's entry
  array before any path can return). Promoted on the directed
  corpus under that documented callee contract (counts 0/1/2/3
  with entry-array writes, incl. the −0x23 sentinel entry), 4/4
  PASS, coverage 14/14. CP's earlier steered FAIL does not
  reproduce: it traced to CP's demand-page pointer seed; DN's
  deterministic window contents agree on both sides.
- **TBH span finding (affects 3 records)**: the ledger extent
  truncates TBH dispatchers whose case bodies live past it. The
  programme's own CO rule (gen_band extent extension, bounded by
  the next ledger function) gives the true conversion spans, and
  the band candidates were already generated at them. Converted
  at those spans, all three pass the 128-case differential
  (earlier FAILs at ledger extents were span artefacts — the
  original's case bodies were being abstracted as callee exits):
  - **0x082db53c**: span 968 B (ledger 184 B). Directed matrix
    22/22 (state byte 0–4 + out-of-range, object-field profiles,
    callee-return variants incl. both fatal-stub log paths).
    Coverage 41/41.
  - **0x082512ac**: span 432 B (ledger 228 B). Directed matrix
    242/242 (all 15 case indices × sub-dispatch values, object
    fields, literal compares, callee-return models). Coverage
    42/42.
  - **0x08291f68**: span 666 B (ledger 134 B). Directed matrix
    174/174 (message types 0–9, the chained byte dispatch
    0x00/0x30/0x31/0x7c/other, the [arg1+4]==4 error path).
    Coverage 45/45.

## Stay — 1

- **0x082115cc** (hf_event_dispatch, 160 B ledger extent): STAYS
  asm, justification in the ledger record. The full-extent
  candidate generated this tranche at the CO-extended span
  (2368 B, 152 blocks) FAILS the directed differential: on event
  index 10 it executes into its own literal data (invalid
  instruction at its span tail) where the original completes
  through the 0x08211c6e case body; the 28-event sweep exercises
  only 58/152 blocks. The 160 B candidate remains a knowingly
  partial TBH rendering (AE2). This is a candidate-correctness
  problem, not a steering problem.

## New totals

Programme accounting (DM baseline + this tranche): 286 C-byte +
**377 C-semantic** + **254 asm** + 82 unattempted = 999.
(DM close was 286 + 365 + 266 + 82.) Raw form counts in the
landed fork ledger read 286 / 381 / 254: the +4 C-semantic over
the census accounting pre-dates DN (369 raw vs 365 census at DM
close) and is untouched by this tranche.

## Named next tranche

1. **0x082115cc candidate-correctness pass** (single record): hand
   translation of the event dispatch (27 case bodies at the
   2368 B span), or a gen_band sim fix for the case-10 control
   flow it mistranslates. Small, well-bounded, unblocks the
   largest sub-256 record.
2. **The 256–511 B band: 28 asm records** (0x827a8a0 258 B …
   0x82745ac 456 B), same ladder. Note 0x82dabdc (386 B) is the
   callee modelled in three DN promotions — converting it
   retires a standing model assumption. TBH records in this band
   should be span-checked first (CO rule) before any differential
   is trusted.
3. The 82 unattempted fall-through/overlapping fragments remain
   as scoped at DM: they need hand work or a fragment-aware
   method (candidates do not exist and the block ladder cannot
   adjudicate a fragment in isolation). Recommendation: after
   (1)–(2), run a fragment census that pairs each fragment with
   its enclosing function's conversion state — fragments whose
   enclosing body is already C may be absorbable by re-extent;
   the rest stay as the programme's tail.
