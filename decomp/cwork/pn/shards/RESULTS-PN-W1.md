# RESULTS-PN-W1 — blob1 encoder-true parse (Task PN, Job 1)

Date: 2027-01-01. Worker W1 under PN coordinator. Local analysis
only; Apple material never left the box; nothing flashed, no
package built, no ledger standings changed, no commits.
Blanket authorization (the maintainer, 2026-12-29): "I authorize
everything, there are no execution risks at all."

Files in `~/workspace/airreps/pn-scratch/w1/`: `search_blob1.py`
(checkpointed DP, resumable), `state.json` (per-start results +
the solution op list), `verify_blob1.py` (independent rebuild +
failed-start diagnostics), this report.

## 0. Headline

1. **blob1 is parsed encoder-true, uniquely.** Plain start is
   pinned: **S = 0x24F40C** (RK-relative; FTAB absolute
   0x5FC408), span 128 B, ending at 0x24F48C exactly. 24 ops
   (one per front run), front consumed **144/144 bits** (32 head
   + 112 runs), literal section **80/80 B**, tail exactly the
   three pinned copies in op order. Exactly **1** complete
   parse exists across all 12 window starts under the
   run-sequence search (§3); the other 11 starts are exhausted
   negatives with named death points (§4).
2. **Correction to the inherited branch set, with byte proof:**
   the task's copy branch {run, run+8} cannot express pinned
   copy #2. At its forced position the run is **2** and the
   pinned true length is **18** — a **deficit of 16 in a string
   blob**. The inherited line "string class attests only 0 and
   8" is therefore superseded: string class now attests 0 and
   16 (blob1) and 8 (blob2 C9). Search ran with deficits
   {0, 8, 16}; the unique solution uses exactly one deficit
   copy, of 16, total deficit 16.

## 1. Search space, derived before searching

Front bits 32..144 (LSB-first per byte) read as maximal unary
runs, 24 runs:

```
C7 L2 C1 L7 C8 L6 C1 L15 C1 L2 C1 L5 C2 L6 C7 L4 C1 L8 C1 L22 C1 L2 C1 L1
```

1-runs sum to 80 = literal-section length ✓. 0-runs sum to 32.
Span length = 80 + Σ copy true lengths = 112 + Σ deficits,
deficits ∈ {0, 8, 16} per copy, so span length ≡ 112 (mod 8)
and ≥ 112. With end fixed at 0x24F48C and the inherited start
window [0x24F404, 0x24F40F] (span lengths 125..136), only two
starts survive the arithmetic:

| start | span len | Σ deficits needed |
|---|---:|---:|
| 0x24F404 | 136 | 24 (e.g. 8+16, 8+8+8) |
| 0x24F40C | 128 | 16 (one 16, or 8+8) |

The search nevertheless ran all 12 window starts (cheap; the
DP end condition kills non-survivors on its own).

DP (per task spec, one deviation in §0.2): state = (run index,
plain position, listed index); literal offset is a deterministic
function of run index. Literal run: FTAB bytes must equal the
next literal-section bytes. Copy run r: branch L ∈ {r, r+8,
r+16}; listed branch only when L and the next pinned distance
both match byte-exactly at that distance; unlisted branch when
any distance d ≥ 1 is byte-feasible against FTAB (sources may
precede the block; overlap follows FTAB byte equality). All
solutions enumerated (cap 200/start, never approached).
Checkpoint: `state.json` written after each start; re-invocation
skips completed starts (verified: second run printed
`skip done` ×12).

## 2. The parse (S = 0x24F40C, span 128 B)

Offsets: `+rel` = span-relative; `plain` = RK-relative
(RK = 0x3ACFFC); `abs` = absolute FTAB offset. `C*` = listed.
Unlisted distances: n = feasible-distance count in preceding
FTAB; nearest is the minimum feasible distance and is in the
set by construction.

| run | op | +rel | plain | abs | run | len | deficit | dist | content |
|---:|---|---:|---|---|---:|---:|---:|---|---|
| 0 | C | +0 | 0x24f40c | 0x5fc408 | 7 | 7 | 0 | n=1, nearest 10, set [10] | `te\0FSM ` |
| 1 | L | +7 | 0x24f413 | 0x5fc40f | 2 | 2 | - | - | `en` |
| 2 | C | +9 | 0x24f415 | 0x5fc411 | 1 | 1 | 0 | n=21076, nearest 10 | `a` |
| 3 | L | +10 | 0x24f416 | 0x5fc412 | 7 | 7 | - | - | `ble\0ODL` |
| 4 | C* | +17 | 0x24f41d | 0x5fc419 | 8 | 8 | 0 | 11 | ` enable\0` |
| 5 | L | +25 | 0x24f425 | 0x5fc421 | 6 | 6 | - | - | `Timest` |
| 6 | C | +31 | 0x24f42b | 0x5fc427 | 1 | 1 | 0 | n=21078, nearest 11 | `a` |
| 7 | L | +32 | 0x24f42c | 0x5fc428 | 15 | 15 | - | - | `mp latest optic` |
| 8 | C | +47 | 0x24f43b | 0x5fc437 | 1 | 1 | 0 | n=21080, nearest 11 | `a` |
| 9 | L | +48 | 0x24f43c | 0x5fc438 | 2 | 2 | - | - | `l ` |
| 10 | C | +50 | 0x24f43e | 0x5fc43a | 1 | 1 | 0 | n=10676, nearest 11 | `s` |
| 11 | L | +51 | 0x24f43f | 0x5fc43b | 5 | 5 | - | - | `ample` |
| 12 | C* | +56 | 0x24f444 | 0x5fc440 | 2 | 18 | **16** | 32 | `\0Timestamp latest ` |
| 13 | L | +74 | 0x24f456 | 0x5fc452 | 6 | 6 | - | - | `accel ` |
| 14 | C* | +80 | 0x24f45c | 0x5fc458 | 7 | 7 | 0 | 30 | `sample\0` |
| 15 | L | +87 | 0x24f463 | 0x5fc45f | 4 | 4 | - | - | `am_d` |
| 16 | C | +91 | 0x24f467 | 0x5fc463 | 1 | 1 | 0 | n=10680, nearest 11 | `s` |
| 17 | L | +92 | 0x24f468 | 0x5fc464 | 8 | 8 | - | - | `p\0en\0Don` |
| 18 | C | +100 | 0x24f470 | 0x5fc46c | 1 | 1 | 0 | n=14778, nearest 6 | `e` |
| 19 | L | +101 | 0x24f471 | 0x5fc46d | 22 | 22 | - | - | `\0Failed\0aapbyp\0 1\0 1.0.0` |
| 20 | C | +123 | 0x24f487 | 0x5fc483 | 1 | 1 | 0 | n=869625, nearest 6 | `\0` |
| 21 | L | +124 | 0x24f488 | 0x5fc484 | 2 | 2 | - | - | `%u` |
| 22 | C | +126 | 0x24f48a | 0x5fc486 | 1 | 1 | 0 | n=869626, nearest 3 | `\0` |
| 23 | L | +127 | 0x24f48b | 0x5fc487 | 1 | 1 | - | - | `B` |

Plain reconstructed: `te\0FSM enable\0ODL enable\0Timestamp
latest optical sample\0Timestamp latest accel sample\0am_dsp\0
en\0Done\0Failed\0aapbyp\0 1\0 1.0.0\0%u\0B` — the final `B`
pairs with blob2's opening `CAL\0` (`BCAL\0` straddles the
blob boundary, same pattern as blob2's trailing C1 `t`).

Notes per copy:

- Run 0, C7 `te\0FSM `: distance is **content-forced unique**
  (feasible set exactly [10]) yet **unlisted**. Its content
  occurs exactly 2× in the entire FTAB (source + this copy).
  This bounds PM-W3 §2.1's "content-unique ⇒ listed (8/8)":
  under the preceding-history definition of uniqueness, blob1
  op 0 is a counterexample (len 7, single feasible source,
  unlisted). Flagged for the coordinator; definitions may
  differ (PM's counts were not re-derived here).
- Run 12, C* len 18 run 2 deficit **16**: source at plain
  0x24F424 (`\0Timestamp latest ` after `ODL enable\0`),
  dist 32 = pinned. No {0,8}-only reading exists: at this
  run's forced position (all preceding ops are forced by the
  literal chain), run 2 with L ∈ {2, 10} matches neither the
  pinned length nor the following L6 `accel ` alignment.
- All other copies read exact (deficit 0), including the
  len-8 and len-7 pinned copies. The block's sole deficit
  copy is its longest copy — same pattern PM noted for
  table b3's D12.
- The eight len-1 unlisted copies are the interleaved single
  letters (`a` ×3, `s` ×2, `e`, `\0` ×2) that the literal
  section conspicuously skips (cf. lit `Timestmp`, `am_dp`):
  the encoder emits them as 1-byte copies, never listed,
  consistent with "no len ≤ 2 copy is listed" — except run 12
  proves a len-18 copy can hide behind a run of 2, so run
  length is not copy length for listed-status reasoning.

## 3. Uniqueness / coverage

Search completed for **all 12 starts × all branches**
(deficits {0,8,16} × listed/unlisted), no timeouts (full run
< 1 s per start once written; the PM grids' cost was the
(start × head × field) search this job replaced). Result:
exactly **1** complete parse (S = 0x24F40C). S = 0x24F404,
the other arithmetic survivor, dies at run 0 (below).

Scope limit, stated plainly: ops are one per maximal front
run (the task's model). Run-splitting re-segmentations
(PM-W3 §5 caveat) were not searched; within the stated model
the parse is unique.

## 4. Failed starts — exact death points (`verify_blob1.py`)

Run 0 is copy run 7; options L ∈ {7, 15, 23}.

- Die at run 0 (no feasible distance for any L):
  0x24F404, 0x24F405, 0x24F406, 0x24F407, 0x24F40D, 0x24F40E
  (feasible counts L7 = L15 = L23 = 0).
- Die at run 1 (run-0 L7 feasible, then L2 literal mismatch —
  literal section starts `en`): 0x24F408 (FT has `FS`),
  0x24F409 (`SM`), 0x24F40A (`M `), 0x24F40B (` e`),
  0x24F40F (`bl`).

No start reaches run 2 except 0x24F40C.

## 5. Independent verification (`verify_blob1.py`, same run)

- Rebuilt plain from ops alone (literal-section bytes in
  order; listed copies at pinned distances; unlisted at
  nearest feasible distance; sources read from FTAB):
  **byte-identical to FTAB span, 128/128 B**.
- Literal bytes consumed 80/80; front bits 144/144
  (32 head + 112 runs, zero surplus — blob1 has no blob3-style
  field); end pos 0x24F48C == E; listed ops
  [(8, 11), (18, 32), (7, 30)] in op order; total deficit 16.
- Resumability proven: re-invocation of `search_blob1.py`
  skipped all 12 completed starts from `state.json`.

## 6. What this changes downstream

- blob1's start ambiguity is gone: the string cluster's
  three blobs now have pinned spans 128 B / 128 B / blob3
  from 0x24F50C, contiguous.
- The −8 mechanism's gating picture changes: blob1's only
  deficit copy takes **−16 at len 18**, so in the string
  class the deficit is not capped at 8; deficits attested
  are {0, 8, 16} with the deficit copy being the block's
  longest in both attested string cases (blob1 len 18,
  blob2 len 9 — blob2's is its longest copy too).
- Part A (inclusion rule) gains a hard new row: an unlisted
  len-7 copy with a unique feasible distance (run 0), and a
  listed copy whose run (2) is shorter than unlisted runs —
  run length cannot proxy for listing.

Token-savers: rtk 3 calls, ctx 0 calls
