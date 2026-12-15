# Task DO results — C-conversion tranche 3 (2026-12-15)

No-assembly rule in force: the refactored C tree carries no assembly
unless strictly necessary, justified per record in the ledger.
Acceptance = behavioural equivalence on the emulator differential
runner (the DM/DN ladder: gcc-13 -Os candidate vs the stock bytes,
128-case seeded differential + directed corpora + full block
coverage at the CO-extended span).

**Totals after DO (programme accounting, census tier
`byte-identical-recompiled`, 999 records): 286 C-byte + 379
C-semantic + 252 asm + 82 unattempted = 999.** Delta vs DN:
+2 C-semantic (0x082115cc, 0x082dabdc), -2 asm. The raw
whole-ledger form count now agrees exactly (see item 0): raw
C-semantic = 379, with 4 further records explicitly labelled
`C-semantic (out-of-census)` outside the census tier.

## 0. The +4 counting delta — reconciled

Cause: exactly 4 records OUTSIDE the census tier carry a
`c_conversion` written by earlier out-of-programme work (Task AE2),
so a whole-ledger raw count of form `C-semantic` read 381 while the
census-tier count read 377 (286 C-byte and 254 asm agreed both
ways). The 4 records:

| address | tier | source |
|---|---|---|
| 0x081e64c0 | semantically-verified-only | src/nvdm/nvdm_cksum.c |
| 0x0824fe24 | identified/bounded | src/ultra/865/stock/volume_swipe_prompts__0824fe24.c |
| 0x0825cdb4 | identified/bounded | src/ultra/865/stock/popup_is_enabled__0825cdb4.c |
| 0x08263b0c | identified/bounded | src/ultra/865/stock/apple_mode_gate__08263b0c.c |

Nothing consumes these records' `c_conversion.form`
programmatically (build_segment.py reads modules.json and byte
compares; the stage scripts only touch census records). Fix: the 4
records' form is renamed to `C-semantic (out-of-census)` in both
ledgers (source/proof untouched). Both counting methods now read
identically: census = raw = 286 / 379 / 252 / 82 after this
tranche (377 C-semantic at tranche start). No promotions in this
item.

## 1. 0x082115cc — candidate-correctness pass: PROMOTED

The generated full-extent candidate was wrong (DN: the original
completes through the case-10 body at 0x08211c6e; the candidate
diverged into its own literal data). Replaced, not patched: a hand
translation of the 27-case TBH dispatch from the listing
(`hf_event_dispatch`, CO span 2368 bytes, 152 blocks; ledger extent
160 bytes truncates the dispatcher). Event index =
(a0 - 0x30000000) - 2; TBH table at 0x08211604, 28 entries, 22
distinct bodies; indices 11-14, 21, 26 fall straight to the
return-0 epilogue. One real bug was caught by the differential
during the pass and fixed (case 4: the ext_081fcd20 call sits on
the r0 == 0 path; cbnz skips it).

Fresh proof (cwork/tools/verify_do.py, re-run against the staged
source src/unassigned/hf_event_dispatch__082115cc.c): standard
128-case seeded differential PASS (registers, memory writes AND
frame-private stack bytes identical); directed corpus 136 cases
(per-case steering x4 variants, out-of-range event ids, deep-block
object variants) compared with zero failures; block coverage
152/152. **Promoted to C-semantic.**

## 2. The 256-511 B band (28 asm records)

Span check first (DN's CO rule): candidate-header spans were
recomputed for all 28; 4 records are extended beyond their ledger
extents and were adjudicated at the true spans — 0x082186b8
312 -> 458, 0x08293718 278 -> 290, 0x082ca914 360 -> 364,
0x082db0b4 320 -> 1106. All 8 TBH/TBB-containing records in the
band were adjudicated at their CO spans.

Every candidate PASSES the standard 128-case differential. Every
candidate also passes a generic directed corpus (148 compared
cases: dispatch-index sweeps on a0, patterned / zeroed /
byte-stream objects on a1/a2, callee-return variants) and a second
wave (wave-2 object families; 244 compared cases on the five
records re-run) — with two exceptions noted below. Promotion
under the ladder requires FULL block coverage; only one record
reached it:

| address | span (ledger -> CO) | std | directed compared | blocks | outcome |
|---|---|---|---|---|---|
| 0x0827a8a0 | 258 | PASS | 106 | 14/31 | stay asm |
| 0x082914c8 | 268 | PASS | 148 | 10/25 | stay asm |
| 0x08272a9c | 270 | PASS | 148 | 16/25 | stay asm |
| 0x08293718 | 278 -> 290 | PASS | 244 | 13/16 | stay asm |
| 0x081fdd20 | 282 | PASS | 148 | 7/29 | stay asm |
| 0x08296038 | 294 | PASS | 148 | 13/30 | stay asm |
| 0x08272764 | 298 | PASS | 148 | 17/20 | stay asm |
| 0x082186b8 | 312 -> 458 | PASS | 244 | 61/64 | stay asm |
| 0x08295c10 | 312 | PASS | 148 | 16/23 | stay asm |
| 0x082db0b4 | 320 -> 1106 | PASS | 148 | 32/61 | stay asm |
| 0x08213910 | 328 | PASS | 148 | 4/30 | stay asm |
| 0x0827e8c8 | 330 | PASS | 148 | 16/31 | stay asm |
| 0x081fde74 | 342 | PASS | 148 | 9/35 | stay asm |
| 0x082ca914 | 360 -> 364 | PASS | 148 | 15/29 | stay asm |
| 0x081fe89c | 362 | PASS | 244 | 16/21 | stay asm |
| 0x0827a5f0 | 376 | PASS | 244 | 22/23 | stay asm |
| 0x081ff8f0 | 378 | PASS | 244 | 21/26 | stay asm |
| 0x082ca248 | 382 | PASS | 148 | 21/32 | stay asm |
| 0x08273894 | 384 | PASS | 148 | 17/35 | stay asm |
| 0x082dabdc | 386 | PASS | 148 | 39/39 | PROMOTE C-semantic |
| 0x0821d7c8 | 392 | PASS | 148 | 13/25 | stay asm |
| 0x08274a30 | 392 | PASS | 148 | 11/26 | stay asm |
| 0x08201284 | 410 | PASS | 148 | 11/32 | stay asm |
| 0x082822e4 | 414 | PASS | 148 | 19/28 | stay asm |
| 0x082743c4 | 420 | PASS | 148 | 18/38 | stay asm |
| 0x08295798 | 444 | PASS | 148 | 9/36 | stay asm |
| 0x0827928c | 448 | PASS | 19 | 23/25 | stay asm |
| 0x082745ac | 456 | PASS | 148 | 3/43 | stay asm |

**0x082dabdc PROMOTED to C-semantic** (39/39 blocks; the callee
whose contract three DN promotions modelled — its own conversion
now lands). Re-verified fresh against the staged source
(src/unassigned/func_082dabdc__082dabdc.c): std PASS.

The other 27 stay asm, each with its one-line justification in the
ledger (differentials PASS everywhere compared; named uncovered
blocks + the steering class they need). Two records carry a
stronger note: **0x0827928c** (case 19) and **0x0827a8a0**
(case 108) — the candidate does not return on the cyclic-object
walk cases where the original completes; loop-walk correctness
unproven, recorded in their justifications. Named next steps:
per-record bespoke steering matrices for the 25 coverage stays
(callee-filled table contracts, per-case TBH table contents,
multi-object session state), and a loop-translation root-cause
pass for the 2 non-return stays.

## 3. The 82 unattempted fragments — census only (no promotions)

Method: enclosing function = the non-fragment ledger record whose
span fully contains the fragment (degenerate oversized rows
excluded); shape from the fragment's own instruction stream
(first-instruction epilogue test; unconditional return without
prologue = shared tail; no return in extent = fall-through
mid-body; otherwise other). Full 82-row table:
cwork/fragments-do.json (also reproduced below).

| shape | count | with enclosing record | enclosing state |
|---|---|---|---|
| fall-through mid-body | 68 | 27 | all unattempted |
| shared tail | 6 | 3 | all unattempted |
| other (complete mini-function / overlapping entry) | 8 | 2 | all unattempted |
| epilogue fragment | 0 | - | - |
| **total** | **82** | **32** | 50 have no containing ledger record |

Findings: no fragment's enclosing function is converted yet — all
32 enclosing records are themselves unattempted, so no fragment
can ride on an existing conversion. Clusters exist (e.g. five
consecutive fragments inside 0x08341dfc; four inside 0x082953a8;
three inside 0x08281b94), i.e. whole unattempted bodies the ledger
shredded. 50 fragments have no containing record at all
(standalone gap fragments between ledger rows).

Method recommendation per class:
- **Fall-through mid-body (68): convert together with the
  enclosing/continuing body.** Re-extent each cluster to its full
  body (CO closure over the fall-through chain, including the
  following ledger rows where the body continues) and adjudicate
  the body once; the fragment records close as part of that
  adjudication. Where no enclosing record exists, the
  continuation is the next ledger row(s) — same treatment.
- **Shared tail (6): convert together with the enclosing
  function** (a tail has no standalone meaning); if a tail is
  shared by several callers, hand-translate it once as a static
  helper when the first caller converts.
- **Other (8): hand translation.** These are complete tiny
  functions (4-30 bytes, own push/pop frame) excluded only by
  overlap with a neighbouring extent; resolve the overlap
  (shrink the neighbour's extent or mark the entry) and
  hand-translate — each is a few instructions.
- **Epilogue fragment (0): none found in this population** (the
  bare-epilogue shapes DM met live in the asm population, not
  here).

## Changed files

- decomp/ledger.json — 4 records relabelled (item 0, both trees);
  2 promotions + 27 stay justifications (this tranche).
- decomp/src/unassigned/hf_event_dispatch__082115cc.c — new.
- decomp/src/unassigned/func_082dabdc__082dabdc.c — new.
- decomp/cwork/RESULTS-DO.md — this file.
- decomp/cwork/fragments-do.json — the 82-row census table.
- Work tree only: decomp/cwork/tools/verify_do.py,
  decomp/cwork/tools/stage_do.py, decomp/cwork/spans-do.json,
  decomp/cwork/adjudication-do.json, decomp/cwork/do/ (hand
  translation working copy).

## Fragment census table (82 rows)

| fragment | size | name | enclosing | enclosing state | shape |
|---|---|---|---|---|---|
| 0x081ca190 | 12 | scatter_zero | none | - | fall-through mid-body |
| 0x081ca424 | 10 | - | none | - | fall-through mid-body |
| 0x081ca444 | 10 | - | none | - | fall-through mid-body |
| 0x081ca468 | 30 | - | none | - | fall-through mid-body |
| 0x081cad0c | 8 | - | none | - | fall-through mid-body |
| 0x082184f8 | 14 | - | none | - | fall-through mid-body |
| 0x08218500 | 6 | - | none | - | fall-through mid-body |
| 0x082194d8 | 6 | - | none | - | shared tail |
| 0x08219a4c | 22 | - | none | - | other |
| 0x08221b84 | 6 | - | none | - | shared tail |
| 0x082505ac | 8 | - | none | - | fall-through mid-body |
| 0x0825262c | 10 | - | 0x08252600 | unattempted | shared tail |
| 0x08261b1c | 14 | - | none | - | fall-through mid-body |
| 0x082652f0 | 10 | - | none | - | other |
| 0x08270a10 | 24 | - | none | - | fall-through mid-body |
| 0x08275274 | 28 | - | none | - | fall-through mid-body |
| 0x082752bc | 14 | - | none | - | fall-through mid-body |
| 0x082752d4 | 26 | - | none | - | other |
| 0x0827601c | 26 | - | none | - | fall-through mid-body |
| 0x0827607c | 30 | - | none | - | other |
| 0x08281984 | 30 | - | none | - | other |
| 0x08282898 | 14 | - | 0x08281b94 | unattempted | shared tail |
| 0x08282c98 | 18 | - | 0x08281b94 | unattempted | other |
| 0x0828331c | 4 | - | 0x08281b94 | unattempted | fall-through mid-body |
| 0x0828a434 | 10 | - | 0x0828a3dc | unattempted | shared tail |
| 0x0829179c | 6 | - | none | - | shared tail |
| 0x082954b4 | 26 | - | 0x082953a8 | unattempted | other |
| 0x0829597c | 16 | - | 0x082953a8 | unattempted | fall-through mid-body |
| 0x08296218 | 10 | - | 0x082953a8 | unattempted | fall-through mid-body |
| 0x08296228 | 10 | - | 0x082953a8 | unattempted | fall-through mid-body |
| 0x082d4834 | 12 | - | 0x082d447c | unattempted | fall-through mid-body |
| 0x082d4838 | 8 | - | 0x082d447c | unattempted | fall-through mid-body |
| 0x082d483c | 4 | - | 0x082d447c | unattempted | fall-through mid-body |
| 0x082d5528 | 26 | - | none | - | other |
| 0x082d5550 | 26 | - | none | - | fall-through mid-body |
| 0x08306678 | 14 | - | 0x08305484 | unattempted | fall-through mid-body |
| 0x08306788 | 14 | - | none | - | fall-through mid-body |
| 0x0830ac14 | 16 | - | none | - | fall-through mid-body |
| 0x0830acfa | 6 | - | none | - | fall-through mid-body |
| 0x0830ad1a | 24 | - | 0x0830ad10 | unattempted | fall-through mid-body |
| 0x0830c498 | 30 | - | 0x0830c488 | unattempted | fall-through mid-body |
| 0x0830c4a0 | 22 | - | 0x0830c488 | unattempted | fall-through mid-body |
| 0x0830c4ae | 8 | - | 0x0830c488 | unattempted | fall-through mid-body |
| 0x0830e48c | 16 | - | none | - | fall-through mid-body |
| 0x0830e848 | 4 | - | none | - | fall-through mid-body |
| 0x0830e856 | 6 | - | none | - | fall-through mid-body |
| 0x0830f6f0 | 4 | - | none | - | fall-through mid-body |
| 0x0830f7a4 | 4 | - | none | - | fall-through mid-body |
| 0x083101f6 | 8 | - | 0x0830ff98 | unattempted | fall-through mid-body |
| 0x083117ec | 24 | - | none | - | fall-through mid-body |
| 0x08315c2e | 14 | - | none | - | fall-through mid-body |
| 0x083175be | 10 | - | none | - | fall-through mid-body |
| 0x083179e6 | 26 | - | none | - | fall-through mid-body |
| 0x08318558 | 4 | - | 0x0831841a | unattempted | fall-through mid-body |
| 0x08319d32 | 4 | - | none | - | fall-through mid-body |
| 0x0831a2be | 10 | - | none | - | fall-through mid-body |
| 0x0831bc3e | 4 | - | none | - | fall-through mid-body |
| 0x0831c2c4 | 30 | - | none | - | fall-through mid-body |
| 0x0831f040 | 8 | - | none | - | fall-through mid-body |
| 0x08320bae | 6 | - | none | - | fall-through mid-body |
| 0x0832121a | 6 | - | 0x083210ea | unattempted | fall-through mid-body |
| 0x08322304 | 6 | - | 0x083222fe | unattempted | fall-through mid-body |
| 0x08322306 | 4 | - | 0x083222fe | unattempted | fall-through mid-body |
| 0x083241f8 | 14 | - | none | - | fall-through mid-body |
| 0x0832925a | 14 | - | none | - | fall-through mid-body |
| 0x0832c318 | 30 | - | 0x0832c258 | unattempted | fall-through mid-body |
| 0x0832cf10 | 4 | - | 0x0832c388 | unattempted | fall-through mid-body |
| 0x0832e538 | 16 | - | 0x0832de2c | unattempted | fall-through mid-body |
| 0x0832f6c0 | 4 | - | none | - | fall-through mid-body |
| 0x08330a98 | 6 | - | none | - | fall-through mid-body |
| 0x08333834 | 4 | - | none | - | fall-through mid-body |
| 0x08340384 | 8 | - | 0x083402ce | unattempted | fall-through mid-body |
| 0x08340850 | 4 | - | none | - | fall-through mid-body |
| 0x083411fe | 6 | - | none | - | fall-through mid-body |
| 0x08341b74 | 14 | - | 0x08341b50 | unattempted | fall-through mid-body |
| 0x08341e0e | 30 | - | 0x08341dfc | unattempted | fall-through mid-body |
| 0x08341e10 | 28 | - | 0x08341dfc | unattempted | fall-through mid-body |
| 0x08341e12 | 26 | - | 0x08341dfc | unattempted | fall-through mid-body |
| 0x08341e14 | 24 | - | 0x08341dfc | unattempted | fall-through mid-body |
| 0x08341e16 | 22 | - | 0x08341dfc | unattempted | fall-through mid-body |
| 0x083421e4 | 4 | - | none | - | fall-through mid-body |
| 0x083421fc | 8 | - | none | - | fall-through mid-body |
