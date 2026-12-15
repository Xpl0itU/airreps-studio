# RESULTS-DP — C-conversion tranche 4 (Task DP, 2026-12-15)

No-assembly rule in force: acceptance is behavioural equivalence on
the emulator differential runner. All work in the work tree; the
exact adjudicated file set is staged in the fork tree, uncommitted,
for parent integration.

**New totals (both counting ways agree): census population (tier
`byte-identical-recompiled`, 999 records): 286 C-byte + 390
C-semantic + 247 asm + 76 unattempted = 999; raw ledger accounting
adds the 4 explicitly labelled `C-semantic (out-of-census)` records
(0x081e64c0, 0x0824fe24, 0x0825cdb4, 0x08263b0c) for 1,003
accounted records.** Delta vs DO: +11 C-semantic, −5 asm,
−6 unattempted.

## Item 1 — the two loop-walk records: ROOT CAUSE = harness cap, both promoted

DO flagged 0x0827928c (case 19) and 0x0827a8a0 (case 108) as
"candidate does not return on cyclic-object walks where the
original completes". Systematic debugging (instruction-level trace
of both sides, `verify_dp.py trace_run`) shows **no translation
divergence**: the directed runner's 40,000-instruction cap sits
just above the originals' completion counts on those walks
(36,520 and 39,159 instructions), while the sim-backend
candidates — volatile memory operations plus a 2,048-byte frame
array — spend ~1.6× the instructions per walk iteration and
complete the same walks at 57,976 and 59,658 instructions. At a
300,000-instruction cap (`directed_run_cap` in verify_dp.py):

- 0x0827928c: generic corpus 148 compared, zero failures;
  bespoke valid-object corpus 4 cases (type-0x20 record loop
  incl. the no-table-match tail block 0x0827935e; type-0x40
  one- and two-node walks incl. block 0x08279430), zero
  failures; **coverage 25/25 → C-semantic**.
- 0x0827a8a0: generic corpus 145 compared, zero failures;
  bespoke corpus 8 cases (type-4 byte dispatch incl. the
  callee-unlink paths, type-2 bit-1 scan, loop-B callee-compare
  exit 0x0827a98a), zero failures; **coverage 31/31 →
  C-semantic**. Bespoke construction note: the reload-head loops
  terminate only because the real callees unlink the visited
  node; a callee write-model can only write via AAPCS argument
  registers, so the corpus aliases the head struct onto its
  first node (node at head+4), making [head+4] the node's own
  next field and letting an r0-relative write clear exactly the
  pointer the loop reloads.

## Item 2 — bespoke steering for 256–511 B stays: 3 promoted, rest stay

Promoted (std 128 PASS + generic corpora zero failures from DO,
plus the DP bespoke corpus named; coverage now full):

| record | bespoke steering | coverage |
|---|---|---|
| 0x0827a5f0 | ext_081fd9d0 modelled per its contract: stores a table pointer into the caller's slot, returns count 1; entry's key halfword matches a1 → match-found exit 0x0827a728 | 23/23 |
| 0x082186b8 | RAM entry table at 0x14233170 zeroed via pokes (field-zero variant at +0x238/+0x240), 13 dispatch values | 64/64 (CO span 458) |
| 0x08293718 | valid record stream: TBB tag values 1, 2, 12 at byte[record+4], 0x0d-tagged record, ext_0827bd10 returning nonzero → 0x082937bc, 0x082937de, 0x08293836 | 16/16 (CO span 290) |

Also worked, still staying asm (differentials PASS everywhere
compared; coverage is the only gap; DO justifications stand, DP
notes appended in the ledger where the picture changed):

- 0x08272764 — zeroed-object corpus (dir2) now applied (244
  compared, zero failures); coverage unchanged 17/20: the gated
  loop state needs the predecessor iteration's writes, not
  initial-state steering.
- 0x08295c10 — dir2 applied (244 compared, zero failures);
  coverage improved 16/23 → 18/23; remaining 5 blocks need
  callee-shaped object states.
- 0x08272a9c — dir2 applied; coverage unchanged 16/25; needs
  deeper argument-object field combinations.
- 0x081fe89c (16/21), 0x081ff8f0 (21/26) — dir2 re-confirmed;
  linked-node chain / callee-shaped table states still
  unconstructed.
- The remaining DO stays were not re-worked this tranche; their
  steering classes (per-case TBH contents, callee-filled tables)
  are the named next-tranche material (see below).

## Item 3 — fragments: re-extent premise fails for region rows; 6 converted

DO's classification (fragments-do.json, 82 rows) proposed
re-extenting the 32 fragments' enclosing records. DP finding:
**ledger "enclosing" rows are identified/bounded region extents,
not function extents** — combined-unit adjudication on the four
smallest (0x0830ad10 34 B, 0x0830c488 46 B, 0x08341dfc 48 B,
0x0832c258 222 B) shows all four are non-code: repeated-pattern
data decodes (e.g. `subs r7, #0x3f` ×8; `lsls r0, r0, #0x10`
chains), differential FAIL/INCONCLUSIVE on the full standard
ladder (adjudication-dp.json). Two more region rows are
data-headed on inspection (0x083222fe, 0x08341b50 — the census's
own vhadd.u8 misdecodes; 0x0830ff98 likewise). Per-fragment
dispositions are recorded in fragments-dp.json:

- **Converted (6):** the standalone "other" mini-functions are
  genuine complete functions at their ledger extents —
  0x08219a4c (1/1), 0x082652f0 (1/1), 0x082752d4 (3/3),
  0x0827607c (3/3), 0x08281984 (6/6), 0x082d5528 (1/1), all
  standard-ladder PASS with full coverage → C-semantic.
- **Not code (14 fragments):** inside the non-code region rows
  above; no independent function body exists to convert.
- **Deferred (62):** fragments whose enclosing row is a genuine
  large unattempted function, plus the 50 standalone
  fall-through/shared-tail fragments. Method for the next
  tranche: identify the true enclosing function by prologue scan
  from the preceding function boundary (not by ledger region
  rows), re-extent that body, and adjudicate the combined unit.

Also attempted: 0x0828a3dc is a genuine TBH dispatcher whose body
extends past its 98 B ledger extent; generation at ledger and CO
extents both fail (case target out of span) — it needs the same
manual span extension DO used for 0x082115cc; deferred with the
method named.

## Named next tranche (DQ)

1. Per-case TBH corpora for the dispatch stays, ranked by
   uncovered-block count: 0x08272a9c (9), 0x082822e4 (9),
   0x082743c4 (tail region), 0x082db0b4 (CO span 1106),
   0x08213910, 0x08273894, 0x082ca248, 0x082ca914.
2. Callee-shaped state construction for 0x081fe89c (node chain
   at +0x3c/+0x44), 0x081ff8f0, 0x08295c10 (5 remaining),
   0x08272764 (predecessor-iteration state, e.g. two-object
   ping-pong corpora).
3. Fragments: prologue-scan re-extent of the genuine enclosing
   functions (0x08252600, 0x08281b94, 0x082953a8, 0x082d447c,
   0x08305484, 0x0831841a, 0x0832c388, 0x0832de2c clusters
   first), and 0x0828a3dc by manual span extension.
4. Tooling carry-over: every future directed run should use the
   raised instruction cap (300,000) for walk-shaped functions —
   the 40,000 default produced one false "candidate defect"
   flag; treat any future non-return differential as a cap
   suspect first.

## Files

- Promoted sources (work + fork `decomp/src/unassigned/`):
  func_0827928c, func_0827a8a0, func_0827a5f0, func_082186b8,
  func_08293718, func_08219a4c, func_082652f0, func_082752d4,
  func_0827607c, func_08281984, func_082d5528 (11 files).
- `decomp/ledger.json`: 11 c_conversion promotions + DP notes on
  0x08272764 / 0x08295c10 (record-diff vs fork pre-DP ledger =
  exactly these 13 records).
- `decomp/cwork/tools/verify_dp.py` (raised-cap runner, bespoke
  corpora), `gen_dp.py`, `adjudicate_dp.py`, `stage_dp.py`;
  `decomp/cwork/adjudication-dp.json`, `fragments-dp.json`.
