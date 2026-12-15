# RESULTS — Task DW (C-conversion tranche 7, 2026-12-15)

Scope per RESULTS-DR.md's scoping: (1) cap-raised standard
harness + re-verdicts on the INCONCLUSIVE records; (2) the
coverage-partial steering remainder, smallest-first, ~40
records at DQ/DR depth; (3) multi-entry candidates for the
divider-cluster wrappers; (4) the 13 records Task DR left
unadjudicated. Every verdict below is from an individual
`verify_dw.py run_unit` run (fresh evidence, this tranche);
no promotion rests on a batch figure. Staged uncommitted in
both trees (fork `decomp/` + work `decomp/`) via
`cwork/tools/stage_dw.py`; the parent integrates.

**Baseline (tier-filtered, re-measured at tranche start,
both trees byte-identical ledgers): 286 C-byte + 423
C-semantic + 230 asm + 60 unattempted = 999** (+4
out-of-census labelled records; raw C-semantic 451).

**After DW: 286 C-byte + 432 C-semantic + 223 asm + 58
unattempted = 999** (raw C-semantic 462 + 4 out-of-census).
Yield: **11 promotions** — 7 singles at full coverage + 4
divider wrappers as multi-entry units. Of the wrappers, 2
(0x081ca424, 0x081ca444) are census records; the other 2
(0x081ca42e, 0x081ca44e) are fragment rows in tier
`identified/bounded`, outside the 999 census, which is why
the census C-semantic gain is +9 while the raw gain is +11.
Adjudicated: 39 records (11 promoted, 27 stay-reason updates
in the ledger, 1 stay whose record carries no c_conversion
entry — disposition here + in adjudication-dw.json only,
per the Task DR precedent).

## Item 1 — cap-raised standard harness

The standard corpus's fixed 40,000-insn cap left two
records INCONCLUSIVE in DR (the candidate legitimately
needs more insns than the original on long-walk cases; the
DP precedent already defaults walk-shaped functions to
raised caps on the directed corpora). DW parameterised the
standard harness cap per record (`ae2_probe.semantic_check_vma(cap=)`,
`verify_dw.STD_CAPS = 3,000,000` for the two records) and
re-ran:

- **0x0829598c — PROMOTED.** Standard PASS at the 3M cap
  (128 seeded cases; registers + non-stack memory + stack
  bytes identical), generic 148 + generic-2 96 zero
  failures, bespoke 8 (the DR corpus) zero failures,
  coverage **13/13**. Item 1 closed for this record.
- **0x0822b20c — PROMOTED** (also item 2 below): standard
  PASS at the 3M cap (74 cases compared; 54 skipped where
  the *original itself* does not complete within the cap),
  generic 99, generic-2 84, bespoke 6, coverage **59/59**
  at the ledger span 574.

## Item 2 — coverage-partial steering (DQ/DR depth)

Promotions at full coverage, each individually verified
(std PASS + generic corpora + bespoke, zero failures):

| record | span | bespoke | coverage | steering |
|---|---|---|---|---|
| 0x081ce0e0 | 574 | 26 | 27/27 | 24 DR seed-mined cases + 2 DW poke cases for blocks 0x081ce140 (byte at 0xa2040000 == ubfx of word at 0xa2040200) and 0x081ce282 (counter byte 0x14209490 == 0x13, loop counter zero) |
| 0x082914c8 | 268 | 7 | 25/25 | steered object cases; builder lesson: the halfword write at BUF+K+1 clobbered the K field at BUF+6 for K=4 — K=16 used for all steered cases |
| 0x08202668 | 578 | 0 | 30/30 | none needed — full coverage on the base ladder alone |
| 0x0827e8c8 | 330 | 10 | 31/31 | final block 0x0827e9e0 steered by poking byte[a1+1] = 5 in the type-9 case with object byte +0x74 == 0 (the seeded byte had been ≤ 1, exiting early at 0x0827e9c2) |
| 0x08296038 | 294 | 8 | 30/30 | g8 matrix: the compare at 0x0829612a is against exactly 0x40 (g8=0x41 never reaches 0x0829612e); g8=0x10 → 0x0829611e; g8=0x40 + hw14=0xA000 + finder=1 → 0x0829612e/6136/613c/6142; create→0 → 0x082960dc |
| 0x0822b20c | 574 | 6 | 59/59 | AT-parser string cases + constructed command table: count word[0x142353B0]=1, slot at 0x14235310 = {entry_ptr, fp=1}, entry +8/+0xc = 0 (the ext_0822afba out-params are unwritten by the stub model), entry +4 = callback **0x08309261** (odd/Thumb — the even address faulted the original on the blx at 0x0822b3e8). Every successful '#' parse enters the table loop (r4==0 at 0x0822b33e), so all '#' cases carry the table pokes |

## Item 3 — multi-entry candidates: the divider wrappers

The generator CAN express the cluster honestly, via one
extension: `gen_band.Func` gained a descent floor `lo`
(default = the entry, historical behaviour). The floor
moves only the reachable-range checks (decode descent,
TBB/word-table bounds, Sim branch rendering); the entry
stays the record's own address. Each wrapper candidate is
generated from its own entry with floor 0x081ca1ac and
adjudicated per entry. A second generator fix was required
and landed: **the Sim rendered `bx` as an unconditional
`return r0;`, dropping the IT/cc predicate** — root cause
of 0x081ca424's first failure (the candidate returned its
input on the predicated `bxeq lr` leaf; the original falls
through). `bx` now renders through the same `wrap()` as
every other path. Regression gates for both generator
changes: re-renders of the DR-promoted TBH dispatcher
0x082db53c (span 968) and unit 0x0828a3dc (span 2256) are
byte-identical with/without the `lo` change and after the
bx fix (the only diff vs the stale on-disk candidates is
one `sh_rrx` helper line — pre-existing drift from DR's
rrx support, not DW-caused); DR-promoted 0x08275c98 re-run
reproduces DR exactly (std PASS, gen 148, gen2 96, bespoke
5, 8/8).

Entry invariant (proven for all four promoted wrappers):
the wrapper presets r4 = 0x432 (1074), r5 = 0 or sign,
r1 = 0 and tail-branches to the shared body at 0x081ca2e4;
at the body the teq-eq arm always executes (`addeq r3,
#0x20`), so r3 = clz+21 ∈ [21, 53]; at 0x081ca330
`subs r4, r4, r3` is always ≥ 0. Blocks 0x081ca316,
0x081ca33c, 0x081ca344, 0x081ca348, 0x081ca366, 0x081ca37e
are therefore unreachable from these entries; they are
covered by the main entry 0x081ca1ac's DR proof (40/41).

| wrapper | unit span | std | gen/gen2 | coverage |
|---|---|---|---|---|
| 0x081ca424 | 646 | PASS | 148/96 | 7/13 (own leaf + 6 body blocks) |
| 0x081ca42e | 636 | PASS | 148/96 | 6/12 |
| 0x081ca444 | 614 | PASS | 148/96 | 7/13 (own leaf + 6 body blocks) |
| 0x081ca44e | 604 | PASS | 148/96 | 6/12 |

Coverage denominators are the unit's block count from the
floor; the covered set is exactly each entry's reachable
set, per the invariant above.

**0x081ca468 — STAYS (mechanism).** std FAIL (case 0: orig
r0=0 vs cand r0=0xE0000000; generic case 1 likewise),
coverage 10/15. Proven by direct Unicorn PC trace: **the
emulator evaluates IT arm conditions against the LIVE
flags at each arm, not the latched snapshot** — in the
`itttt ne` block at 0x081ca476, arm 1 (`andsne r3, r2,
#0xff000000`) sets Z=1 for input r0=1, and arms 2–4
(teqne/eor/bx) are then skipped in the original (trace:
476, 478, 486…), while gen_band's `_itf` latch model
executes them (the candidate returns early at the bx). For
a0=0x7F000000 the trace executes all 4 arms (ands result
≠ 0). Named unblock: per-IT-block live-flag arm conditions
in the sim when an earlier arm sets flags — deliberately
NOT done globally this tranche: the latch model is the
programme's standing approximation, hundreds of promotions
rest on it, and in most IT blocks the two readings
coincide; flipping it needs a full re-verification sweep
of staged sources whose renders change. (The other two IT
sites in 0x08263328 were checked and are NOT this bug.)
0x081ca468's ledger record carries no c_conversion entry,
so per the DR precedent its disposition lives here and in
adjudication-dw.json; the ledger is untouched for it.

## Item 4 — the 13 DR-unadjudicated records

All 13 adjudicated individually. Outcome: 4 promoted
(0x082914c8, 0x08202668, 0x0827e8c8, 0x08296038 — item 2
above), 2 mechanism stays (0x08263328, 0x0829a12c —
below), 7 coverage-partial stays (0x08348554 16/49,
0x0826c668 35/57, 0x0820a0f4 6/34, 0x081d8f20 31/57,
0x082a3b30 25/58, 0x08274788 9/36, 0x082d9840 33/50).
Every stay: std PASS, generic corpora 148+96 zero
failures, DW-measured coverage in the ledger reason.
(0x0822b20c, promoted under items 1/2, was a Task DR stay
with its own reason, not one of the 13.)

**0x08263328 — STAYS (mechanism, harness class).** std
FAIL case 0, generic FAIL case 19, same constant delta
**0x428** (orig r0=0x20007F68, cand r0=0x20007B40);
coverage 30/33. The function returns pointers into its
own stack frame (r0/r1/r2 = &[sp+0x50], &[sp+0x80],
&[sp+0xa0] — spacings 0x30/0x20 identical on both sides;
entry sp = 0x20008000). The harness places the candidate's
modelled frame at a different stack depth, so the escaped
frame pointers cannot match under verify_dn.compare()'s
strict r0 check, though all pointed-to contents and
relative offsets agree. Signature for future records: orig
and cand r0 both in 0x20007xxx with a constant delta.
Named unblock: harness frame-base alignment (place the
candidate frame at the original's post-prologue sp) or a
compare() rule relativizing frame-pointer-valued registers.

**0x0829a12c — STAYS (provably-unreachable class).** std
PASS, generic 148+96 zero failures, coverage 3/5. Blocks
0x0829a156 and 0x0829a16e are `b.` hang traps behind
hardware readback checks (write a register field, read it
back, compare) — under the emulator's store-and-return
memory contract the read-back always equals the write, so
both traps are provably unreachable in the model. (The
earlier "pokeable MMIO" gating analysis was wrong: the
compared value is the function's own write read back.)
Joins 0x08273894 and 0x081ca1ac in the class pending a
programme-level reachable-coverage decision.

## Coverage-partial re-runs (DR's 18 base-ladder records)

All 18 re-run individually under verify_dw.py; every one
reproduces DR's figure exactly (std PASS, generic corpora
zero failures, identical coverage) — fresh DW evidence now
carried in each ledger reason: 0x081fde74 9/35, 0x08274a30
11/26, 0x08201284 11/32, 0x08295798 9/36, 0x082745ac 3/43,
0x081dce68 26/51, 0x082e61a4 12/44, 0x08295158 8/44,
0x082c5dec 24/43, 0x0824d5d4 8/35, 0x082934ac 29/43,
0x08350ed4 25/52, 0x082f94c0 5/34, 0x082388a0 9/59,
0x08348098 8/50, 0x082c744c 20/39, 0x082d1b4c 26/40,
0x08200e04 27/36 (std 109 seeded/19 skipped, generic
129+83 — reduced where the original does not complete).

## Tooling landed (both trees)

- `cwork/tools/verify_dw.py` (new): per-record run_unit —
  gen via gen_dp → build via verify_dn.build_cand → std via
  `ae2.semantic_check_vma(cap=STD_CAPS)` → generic corpora
  via `verify_dp.directed_run_cap` → bespoke builders →
  coverage via verify_dn.blocks_of. STD_CAPS/CAPS raise the
  two walk-shaped records to 3,000,000.
- `gen_band.py`: `Func.lo` descent floor (8 floor checks +
  Sim branch rendering switched `fn.addr` → `fn.lo`; the NAT
  backend is untouched — it rejects back-edges anyway) and
  the bx-wrap predicate fix. Regression-gated as above.
- `gen_dp.gen(addr, size, lo=None)` passthrough;
  `ae2_probe` cap/lo parameters on `_run_vma` /
  `semantic_check_vma`; `verify_dp` lo parameters + the
  demand-page poke fix (a poke into an unmapped page now
  maps the page with its seeded content first);
  `verify_band._run_cov` lo parameter; `verify_dn`
  std_coverage_hit passes fn.lo.
- `verify_dn.py` / `verify_do.py` copied into the fork tree
  (verify_dw dependencies the fork lacked); verify_dw loads
  clean against the fork tree.

## Totals

Counting the census tier (`byte-identical-recompiled`,
999 records), measured from the staged ledgers (identical
in both trees; the record diff vs pre-DW is confined to the
c_conversion fields of exactly the 38 ledger-touched
records):

| form | before DW | after DW |
|---|---|---|
| C-byte | 286 | 286 |
| C-semantic | 423 | 432 |
| asm | 230 | 223 |
| unattempted | 60 | 58 |
| **total** | **999** | **999** |

Raw ledger count: C-semantic 451 → 462, plus the 4
explicitly-labelled out-of-census records (unchanged);
asm 230 → 223. The census/raw C-semantic delta (+9/+11)
is the two out-of-census wrapper promotions (0x081ca42e,
0x081ca44e — tier `identified/bounded`).

## Remainder, scoped for the next tranche

- **Coverage-partial steering remainder (~150 records):**
  this tranche refreshed 25 (7 first-adjudicated + 18
  re-run) with exact uncovered-block lists in
  adjudication-dw.json; the deep case is still 0x08252600
  at 58/158 (100 per-message case bodies, per-body
  steering). Continue smallest-first at DQ/DR/DW depth.
- **Programme-level decisions pending (3):**
  (a) reachable-coverage rule for the provably-unreachable
  class — 0x08273894, 0x081ca1ac (40/41), 0x0829a12c;
  (b) IT live-flag arm semantics in the sim — unblocks
  0x081ca468, needs a re-verification sweep of affected
  staged sources; (c) harness frame-base alignment /
  compare() relativization — unblocks the 0x08263328 class.
- **Justified-stay classes (unchanged):** caller-frame
  fragments ×10 (DM), 3 non-returning fatal paths, the FP-
  protocol signature 0x08305330, 1 async poll loop,
  0x0827a380 (harness throughput, bespoke 5/5 at 6/6).
- **Untouched populations:** S705/S605 promotion tranches;
  boot-region remainder (97 asm of 150); the 7
  hook-containing functions; the 9 held Task U functions;
  the three Xtensa MagicPairing C modules.
