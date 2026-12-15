# RESULTS-DQ — C-conversion tranche 5 (Task DQ, 2026-12-15)

Acceptance standard (unchanged): behavioural equivalence on the
emulator differential runner under the no-assembly rule; promotion
only at full block coverage with zero differential failures. All
directed runs at the raised 300,000-instruction cap (DP carry-over:
a non-return is a cap suspect first).

**Outcome: 22 promotions to C-semantic, 1 stay with a replaced
justification, 53 fragment dispositions recorded. New totals:
286 C-byte + 412 C-semantic + 236 asm + 65 unattempted = 999
census functions, plus 4 labelled out-of-census C-semantic
records = 1,003 accounted. Both counting ways agree.**

## Item 1 — the five DP coverage stays: all five promoted

Bespoke corpora in `tools/verify_dq.py`; every record also re-ran
the standard 128-case differential and both generic directed
corpora (244 compared, zero failures) at its adjudication span.

| record | span | bespoke | coverage |
|---|---|---|---|
| 0x08272764 | 298 | 1 case: a0==0 path, hw[a2+4]==hw[a3+5], both pool flag words nonzero | 20/20 |
| 0x08295c10 | 312 | 3 cases: state mode byte 0x40, sub-states 2/1, a1 zero/nonzero | 23/23 |
| 0x08272a9c | 270 | 5 cases: pool-constant gate both shift classes, list-pop, empty-list dispatches, sentinel | 25/25 |
| 0x081fe89c | 362 | 2 cases: callee-return steering incl. the per-call-site ext_081fdff0 sequence and the six-step 0x30-bit scan | 21/21 |
| 0x081ff8f0 | 378 | 3 cases: ext_0822002c 1 vs 2, ext_081fed7c (0,0) and (0, object) with the mask fields all-ones | 26/26 |

## Item 2 — per-case TBH/TBB dispatch records: 6 of 7 promoted

| record | span | bespoke | coverage |
|---|---|---|---|
| 0x082822e4 | 414 | 5 cases: allocator slow path incl. the [fp]==4 split blocks and the blo/not-blo pair | 28/28 |
| 0x082743c4 | 420 | 13 cases over both pool constants and the sentinel | 38/38 |
| 0x08213910 | 328 | 30 cases: all 24 TBB indices swept + gate/body variants | 30/30 |
| 0x082ca248 | 382 | 11 cases: per-case state/callee steering (the case-4 value byte sits at ptr+hw+1; with hw=0x10 it is poked at ptr+0x11, not ptr+1) | 32/32 |
| 0x082ca914 | 364 | 6 cases: per-case state-field steering | 29/29 |
| 0x082db0b4 | 1106 | 11 cases: per-state steering of the 61-block state machine; the 0xB0010000 register block is pre-mapped as a seeded window for these runs (identical setup both sides); the byte compared at 0x082db4ac is steered at its source — the value the 0x082db436 block stores into the pool global at 0x082db520 earlier in the same run | 61/61 |

**Stay: 0x08273894 at 33/35.** The bespoke corpus covers every
reachable block (259 compared across all corpora, zero failures).
The two remaining blocks, 0x0827394a and 0x08273950, are provably
unreachable: they sit behind the a1 == 0x200a equality gate at
0x08273946, but the entry TBB range gate (index = 0xF3FFDFFA + a1
<= 4) admits only a1 in {0x0C002006..0x0C00200A}. No input reaches
them in the original; the record stays asm with this mechanism as
its ledger justification, per the full-coverage promotion rule.

## Item 3 — fragments, prologue-scan re-extent: 11 records promoted, 53 stay

Method: `tools/dq_scan.py` scans back from each of the 62 deferred
fragments to the preceding function boundary and tests for a
prologue; `tools/adjudicate_dq.py` generates the unit candidate
(`tools/gen_dp.py`) and adjudicates the whole unit (standard
128-case ladder + generic corpora + coverage). Full dispositions
for all 62 are in `cwork/fragments-dq.json`; the scan table is in
`cwork/dq/scan.json`.

Promoted (9 fragments + 2 enclosing starts):

| unit start | span | records | coverage |
|---|---|---|---|
| 0x081ca180 | 28 | frag 0x081ca190 | 1/1 |
| 0x08275298 | 50 | start 0x08275298 + frag 0x082752bc | 5/5 |
| 0x08221b50 | 58 | frag 0x08221b84 | 1/1 |
| 0x08275ff8 | 62 | frag 0x0827601c | 1/1 |
| 0x08291764 | 62 | frag 0x0829179c | 1/1 |
| 0x082d5528 | 66 | frag 0x082d5550 | 1/1 |
| 0x082709d4 | 84 | start 0x082709d4 + frag 0x08270a10 | 6/6 |
| 0x0827522c | 100 | frag 0x08275274 | 4/4 |
| 0x0831bbaa | 152 | frag 0x0831bc3e | 1/1 |

Stay classes (53 fragments; per-fragment mechanisms in
fragments-dq.json):

- **No function start at the scanned boundary (24):** the preceding
  boundary decodes as data (cmp/asrs/lsrs r0,r0 patterns, a NEON
  vrhadd) or as mid-body code, or is a b.w veneer. Concentrated in
  the 0x0830xxxx–0x0834xxxx table region, as DP warned. No honest
  extent exists; nothing was forced.
- **Descent hits undecodable bytes (9 units):** a push at the
  boundary is a data-pattern false positive (e.g. 0x0830f6f0 at +4)
  or the region is table space.
- **Sim-backend limits (4):** the word-table computed jump
  `ldr.w pc, [r1, r2, lsl #2]` (0x0828a3dc's true extent was
  established by manual span extension — 2256 bytes, 100 blocks,
  descent closes — and 0x08252600's unit), a predicated
  sp-changing insn (0x081ca1ac unit), each named per record.
- **Wrong recorded enclosure (7):** 0x082953a8 is a b.w veneer, not
  a function (4 fragments); descent from 0x08281b94 reaches only
  9 blocks, none of them its 3 fragments, and its candidate FAILs
  the generic corpus (case 41) — the fragments' true entries are
  elsewhere.
- **Tail-branch wrappers into the shared divider body (3):**
  0x081ca42e / 0x081ca44e / 0x081ca468 — span-local candidates
  diverge on callee-saved registers because the shared body at
  0x081ca2e4 performs the restore in its own epilogue.
- **Partial coverage (3):** the 0x082d447c unit is std PASS with
  zero generic failures and its fragments' blocks covered, but
  unit coverage is 14/44; promotion is per-unit.
- **INCONCLUSIVE / incoherent extents (3):** 0x082504f4 unit
  (candidate non-return), 0x08261abc unit (original completes
  0/128 std cases), 0x082184f8 unit (std FAIL on r7; bytes at the
  boundary are not a coherent standalone body).

Tooling change landed with this tranche: `tools/gen_band.py` now
renders `adr` (PC-relative address materialisation as a
compile-time constant), which the 0x0828a3dc extent required; the
fork diff for gen_band.py is exactly that one case.

## Totals

Before DQ: 286 C-byte + 390 C-semantic + 247 asm + 76
unattempted = 999 (+4 out-of-census).
After DQ: **286 C-byte + 412 C-semantic + 236 asm + 65
unattempted = 999 (+4 out-of-census = 1,003 accounted).**
Ledger record-diff for this tranche: exactly 23 records changed,
all confined to `c_conversion`, 22 of them promotions by Task DQ
and one the 0x08273894 stay-reason replacement.

## Next tranche (DR) — the endgame, scoped honestly

Remaining asm: 236 records. Remaining unattempted: 65 (53 are
the DQ-dispositioned fragments above; most of those are
data-region rows that will likely never convert honestly).

- **Coverage-partial band records: 189 of the 236 asm.** This is
  now the whole game. 203 asm records have ledger size >= 512
  (the CQ band). Each needs what DQ's items 1–2 did per record:
  read the listing, name the missing state, build the bespoke
  corpus, promote at full coverage. The DQ rate was ~17 records
  per tranche at this depth of steering; the >=512 band records
  are larger (more blocks per record), so DR should take the
  smallest-extent coverage-partial records first and expect a
  slower per-record rate.
- **Generator limits (~15 asm stays + 2 fragment units):** sim
  support for word-table computed jumps (`ldr pc` form) unblocks
  0x0828a3dc (2256 B / 100 blocks) and the 0x08252600 unit;
  smaller gaps (operand kind, udf, mov into sp, ldmdb, smlawb)
  each unblock 1–6 records.
- **Named single units:** the 0x082d447c unit (30 uncovered
  blocks named in adjudication-dq-frag.json); the 0x08281b94
  fragments (3) need their true entry points identified from
  callers/tables, not the recorded enclosing row; the divider
  cluster (0x081ca1ac + wrappers) needs a combined-unit treatment
  of the shared body.
- **Justified stays that should not be retried:** non-returning
  records (5), caller-frame fragments and FP-protocol records
  from DM's adjudication, and the provably-dead-block record
  0x08273894 (would need a programme-level decision to promote
  on reachable-coverage, not more steering).
- Beyond the census: S705/S605 promotion tranches, the
  boot-region remainder (97 asm of 150), the 7 hook-containing
  functions and the 9 held Task U functions remain separate
  workstreams, unchanged by DQ.
