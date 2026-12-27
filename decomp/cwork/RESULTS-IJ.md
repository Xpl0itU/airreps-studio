# Task IJ — readability rewrite pilot: RESULTS

Date: 2026-12-27. Tree: fork-rewrite (S865). All figures in this
file were re-derived from the raw chain output files in
`decomp/cwork/ij/` (base-table-{0,1,2}.json, driver-base.json,
var-table-{a,b,c,c2,d,e,f,g,h}.json, driver-var.json) at write
time; no figure is transcribed from an intermediate report.

## 1. Scope and population

Ledger recount at pilot close (decomp/ledger.json): C-semantic
6,870 (+5 out-of-census), **C-byte 363**, asm 3,990, dissolved
422 — **7,238 in C of 11,228 active census rows (64.5%)**.
Of the 6,869 C-semantic rows with a shipped source (measured at
pilot start): 6,704 are gen_band register-machine renders
(locals named r0..r12, flag variables, `_frame[2048]`,
block-label gotos), 161 are other hand/natural renders, 5 are
Ghidra-style (param_N).

**C-byte exclusion and the trade-off.** The 363 C-byte
functions are byte-identical to stock under their recorded
build: that tier needs no trust in the differential's case
coverage at all. A readability rewrite re-proves a function
only to C-semantic (behavioural equivalence on the formed
case corpus), so rewriting a C-byte function spends its byte
identity — the strongest evidence the programme holds — for
readability. The pilot therefore excludes the whole C-byte
population. Whether that trade is ever worth making is the
maintainer's call; the pilot's numbers price the C-semantic
side only.

## 2. Selection method

Ledger C-semantic rows with an existing shipped `.c` source
(not `src/reference/`, not `src/boot/`), ledger span >= 40 B,
entry symbol `fn_<addr>`/`func_<addr>` present in the source.
Stratified random sample (seed 20261227) by source class x
size bucket (S <= 96 B, M 97-256 B, L > 256 B) gave a
75-record pool (69 fw-opt route, 6 driver route). Baselines
were measured for all 75 records through the same routes the
variants would use. The pilot set is the 60 records whose
baseline reproduced the ledger standing exactly (57 fw-opt +
3 driver route; sizes S 30 / M 23 / L 7; classes regsim 57,
ghidra 2, other 1).

Baseline exclusions (12 of 75; no rewrite attempted, standings
untouched):
- fw-opt recipe-sensitivity class (fw-opt's one standing
  recipe measures coverage-partial below the ledger standing;
  IE/IF precedent — no keep can be certified): 0x0828bdfc
  (2 cmp, 3/5), 0x08265948 (107, 13/16), 0x081ca94c (35, 3/8),
  0x082337e4 (115, 17/22), 0x083079e0 (21, 3/8), 0x082e5af8
  (115, 13/16), 0x082e4720 (32, 10/13 — also one of HM's two
  config-drift records, consistent), 0x082e5930 (89, 11/13),
  0x082612e0 (119, 4/12).
- Driver route: 0x082197b8 (baseline FAIL 6 cmp, 1 f, 9/12 —
  the IG void-entry recipe class), 0x0825db34 and 0x0825db68
  (driver errors: undefined symbols `__aeabi_f2iz` /
  `__aeabi_fmul` are not ext bindings under the direct-driver
  route — the FP_HARD class).

## 3. Gate and outcomes

Gate per function (no exceptions): re-adjudicate the rewrite
through fw-opt (or the direct driver for the 3 driver-route
records) in the record's standing build (gcc13@-Os for all 60);
KEEP only on an exact hold — verdict tier, comparable count,
failures == 0 and block coverage all at least the baseline
figures. Size is recorded, never gated.

**Outcome: 58 attempted -> 55 KEEP, 3 DISCARD. 2 SKIPPED
(ambiguous, below).** Keeps' candidate .text: 11,140 -> 8,758 B
(-2,382 B). All 58 attempted incl. discards: 11,844 -> 9,322 B
(-2,522 B). Per-record figures in the table in section 6;
totals re-summed from the raw tables.

Discards (shipped sources untouched; no debug-fitting was
done — a hold that is less than exact ends the item):
- 0x082790e8: variant FAIL — 49 comparable, 1 failure, 9/10
  blocks vs baseline C-semantic 50/0/10/10 (152 -> 108 B).
  fw-opt's table carries no per-case failure detail, so the
  recorded reason is exactly this divergence.
- 0x0835c534: variant FAIL — 0 comparable, 35 failures, 0/4
  blocks vs baseline C-semantic 35/0/4/4 (364 -> 312 B).
- 0x08297400: variant FAIL — 34 comparable, 1 failure, 6/6
  blocks vs baseline C-semantic 35/0/6/6 (188 -> 144 B).

Skipped as ambiguous (not attempted; the standing instruction
is to record the ambiguity, not resolve it in our favour):
- 0x0827ecac: the render loads `*(uint32_t *)(_frame + 1024)`,
  a stack slot beyond its own frame stores (the zeroed region
  ends at +1024 and its entry stores reach +1020) and feeds
  it to a call as a shift amount. What that slot holds in the
  original is caller-frame state the code's own data flow
  does not establish.
- 0x082bac60: same class — `r5 = *(uint32_t *)(_frame + 1024)`
  is dereferenced at +24 and +52..+54 through the function.

## 4. Style metrics (ij_metrics.py over the entry span)

Aggregated over the 58 attempted records, before (shipped)
vs after (variant; discards included — they are rewrite
attempts and the metrics describe the rewriting, not the
gate):

| metric | before | after |
|---|---|---|
| lines | 5,847 | 1,858 |
| goto count | 273 | 0 |
| cast count | 3,432 | 1,295 |
| distinct locals | 2,187 | 744 |
| temp-style locals | 1,643 | 224 |
| mean temp-style % (per function) | 76.8% | 38.9% |
| mean identifier length | 3.51 | 2.32 |

The residual 224 temp-style identifiers after rewriting are,
by direct count over the variant files, exactly the entry
parameters a0-a3 (56 records x 4) whose names the chain's
signature convention fixes; excluding them, temp-style
identifiers go 1,643 -> 0. The remaining casts are the
address/width casts the memory accesses require; the removed
ones were the render's register-model noise. No goto remains
in any variant: every render control flow in the attempted
set had a genuinely equivalent structured form.

## 5. Time and throughput

Measured on this box (~1.5 shared cores, other workstreams
running): baselines for 75 records 21:20-21:46 (~25 min).
Variant gate runs, summed from the run logs: batch A 6m48s
(7 records), B 10m46s (8, under heavy contention), C 3m31s +
C2 ~2m (8), D 2m22s (7), E 3m02s (8), F 2m52s (7), G 3m22s
(8), H 1m49s (2 fw-opt + 3 driver) — about 37 min of gate time
for 58 records (~38 s/record; ~95 records/hour gate-only).
End to end (transcription, gating, staging, gates, this
report): 21:20 -> 22:40, about 80 minutes for 58 attempted
records, ~43 functions/hour. Extrapolated at the pilot rate,
the full C-semantic population (6,870 in-census rows) is on
the order of 160 agent-hours end-to-end, or ~72 hours of pure
gate time; treat these as pilot-rate extrapolations from a
contended box, not commitments.

Incidents worth recording:
- Batch C's first run stopped at 0x0820c358: the variant's
  `= { 0 }` array initialiser compiled to a `memset` libcall,
  which the chain refuses (not an ext binding). The
  initialiser was rewritten as a volatile zero loop — the
  render's own prelude form — in that variant and the three
  not-yet-run variants with the same pattern; the re-run held
  exactly. The 6 completed batch-C rows of the stopped run
  were complete and are used as-is.
- Three transcription errors were caught by re-reading the
  shipped renders before gating, all of them register values
  carried across blocks: 0x08209fbc (the fourth argument of
  one call is the load address 0x1423298A on one arm, not the
  constant on the other), 0x08361ab4 (a call's first argument
  is the a3 slot address, base + 44, not base + 40),
  0x08297400 (every call after the first receives the
  constant 1 in the fourth register, not the gate address).
  The first two then held exactly; the third is discard
  0x08297400 above — its remaining divergence is recorded,
  not chased.

## 6. Per-record results

Columns: comparable/failures/blocks-covered/blocks-total for
baseline and variant; candidate .text bytes before -> after.

| address | route | baseline | variant | .text | result |
|---|---|---|---|---|---|
| 0x0821e0c0 | fw-opt | 103/0/1/1 | 103/0/1/1 | 88 -> 60 | KEEP |
| 0x082790e8 | fw-opt | 50/0/10/10 | 49/1/9/10 | 152 -> 108 | DISCARD |
| 0x082eb60e | fw-opt | 35/0/3/3 | 35/0/3/3 | 116 -> 58 | KEEP |
| 0x082091d8 | fw-opt | 80/0/3/3 | 80/0/3/3 | 92 -> 60 | KEEP |
| 0x083635d8 | fw-opt | 35/0/1/1 | 35/0/1/1 | 100 -> 64 | KEEP |
| 0x082075e8 | fw-opt | 79/0/5/5 | 79/0/5/5 | 152 -> 120 | KEEP |
| 0x082afe70 | fw-opt | 7/0/6/6 | 7/0/6/6 | 126 -> 96 | KEEP |
| 0x082fcedc | fw-opt | 45/0/7/7 | 45/0/7/7 | 128 -> 80 | KEEP |
| 0x081d7460 | fw-opt | 35/0/1/1 | 35/0/1/1 | 88 -> 58 | KEEP |
| 0x0834b6d0 | fw-opt | 35/0/1/1 | 35/0/1/1 | 104 -> 54 | KEEP |
| 0x082a6ea4 | fw-opt | 29/0/4/4 | 29/0/4/4 | 116 -> 84 | KEEP |
| 0x082a2608 | fw-opt | 22/0/4/4 | 22/0/4/4 | 112 -> 80 | KEEP |
| 0x08267e78 | fw-opt | 114/0/5/5 | 114/0/5/5 | 120 -> 68 | KEEP |
| 0x0833e464 | fw-opt | 36/0/5/5 | 36/0/5/5 | 88 -> 48 | KEEP |
| 0x08270490 | fw-opt | 115/0/6/6 | 115/0/6/6 | 112 -> 84 | KEEP |
| 0x08248088 | fw-opt | 103/0/4/4 | 103/0/4/4 | 128 -> 84 | KEEP |
| 0x0823abf4 | fw-opt | 103/0/9/9 | 103/0/9/9 | 100 -> 56 | KEEP |
| 0x08245a30 | fw-opt | 54/0/4/4 | 54/0/4/4 | 192 -> 152 | KEEP |
| 0x0827902c | fw-opt | 56/0/3/3 | 56/0/3/3 | 252 -> 176 | KEEP |
| 0x0825a02c | fw-opt | 79/0/9/9 | 79/0/9/9 | 276 -> 220 | KEEP |
| 0x0835c534 | fw-opt | 35/0/4/4 | 0/35/0/4 | 364 -> 312 | DISCARD |
| 0x0820c358 | fw-opt | 103/0/4/4 | 103/0/4/4 | 164 -> 144 | KEEP |
| 0x08283940 | fw-opt | 58/0/8/8 | 58/0/8/8 | 200 -> 160 | KEEP |
| 0x082201ac | fw-opt | 8/0/8/8 | 8/0/8/8 | 324 -> 220 | KEEP |
| 0x08361ab4 | fw-opt | 15/0/1/1 | 15/0/1/1 | 208 -> 180 | KEEP |
| 0x08365cf4 | fw-opt | 73/0/8/8 | 73/0/8/8 | 208 -> 156 | KEEP |
| 0x08297400 | fw-opt | 35/0/6/6 | 34/1/6/6 | 188 -> 144 | DISCARD |
| 0x083616c0 | fw-opt | 29/0/5/5 | 29/0/5/5 | 178 -> 156 | KEEP |
| 0x08220810 | fw-opt | 105/0/10/10 | 105/0/10/10 | 340 -> 308 | KEEP |
| 0x0827ecac | - | - | - | - | SKIPPED (ambiguous) |
| 0x08209fbc | fw-opt | 114/0/15/15 | 114/0/15/15 | 360 -> 316 | KEEP |
| 0x082e8370 | fw-opt | 50/0/18/18 | 50/0/18/18 | 296 -> 182 | KEEP |
| 0x082c2154 | fw-opt | 98/0/17/17 | 98/0/17/17 | 296 -> 200 | KEEP |
| 0x081e95cc | fw-opt | 45/0/8/8 | 45/0/8/8 | 192 -> 172 | KEEP |
| 0x0826c8e8 | fw-opt | 104/0/6/6 | 104/0/6/6 | 192 -> 180 | KEEP |
| 0x082006a4 | fw-opt | 83/0/20/20 | 83/0/20/20 | 652 -> 628 | KEEP |
| 0x082dd6a0 | fw-opt | 72/0/15/15 | 72/0/15/15 | 412 -> 200 | KEEP |
| 0x0825c210 | fw-opt | 103/0/6/6 | 103/0/6/6 | 368 -> 344 | KEEP |
| 0x082e4570 | fw-opt | 8/0/6/6 | 8/0/6/6 | 464 -> 424 | KEEP |
| 0x082925a4 | fw-opt | 81/0/12/12 | 81/0/12/12 | 492 -> 412 | KEEP |
| 0x082f3108 | fw-opt | 55/0/4/4 | 55/0/4/4 | 728 -> 612 | KEEP |
| 0x081d7d6e | fw-opt | 103/0/1/1 | 103/0/1/1 | 34 -> 2 | KEEP |
| 0x082454dc | fw-opt | 38/0/6/6 | 38/0/6/6 | 192 -> 144 | KEEP |
| 0x082c3820 | fw-opt | 35/0/1/1 | 35/0/1/1 | 112 -> 100 | KEEP |
| 0x082bac60 | - | - | - | - | SKIPPED (ambiguous) |
| 0x082c7ce8 | fw-opt | 79/0/10/10 | 79/0/10/10 | 260 -> 244 | KEEP |
| 0x08357fac | fw-opt | 22/0/7/7 | 22/0/7/7 | 152 -> 112 | KEEP |
| 0x08294340 | fw-opt | 79/0/1/1 | 79/0/1/1 | 88 -> 60 | KEEP |
| 0x082a5d48 | fw-opt | 44/0/10/10 | 44/0/10/10 | 196 -> 132 | KEEP |
| 0x082a13e4 | fw-opt | 30/0/8/8 | 30/0/8/8 | 162 -> 114 | KEEP |
| 0x0827923c | fw-opt | 79/0/5/5 | 79/0/5/5 | 140 -> 108 | KEEP |
| 0x081ceac8 | fw-opt | 91/0/5/5 | 91/0/5/5 | 104 -> 64 | KEEP |
| 0x0824b828 | fw-opt | 103/0/1/1 | 103/0/1/1 | 88 -> 80 | KEEP |
| 0x082ce82c | fw-opt | 79/0/13/13 | 79/0/13/13 | 324 -> 280 | KEEP |
| 0x08238dbc | fw-opt | 21/0/5/5 | 21/0/5/5 | 244 -> 212 | KEEP |
| 0x081ec070 | fw-opt | 30/0/7/7 | 30/0/7/7 | 124 -> 82 | KEEP |
| 0x082e6690 | fw-opt | 29/0/4/4 | 29/0/4/4 | 136 -> 104 | KEEP |
| 0x08285538 | driver | 32/0/7/7 | 32/0/7/7 | 44 -> 44 | KEEP |
| 0x082b2a48 | driver | 45/0/3/3 | 45/0/3/3 | 52 -> 56 | KEEP |
| 0x081e6378 | driver | 103/0/8/8 | 103/0/8/8 | 124 -> 124 | KEEP |

## 7. One complete before/after pair (0x082afe70, KEEP)

Baseline: C-semantic, 7 comparable, 0 failures, 6/6 blocks,
126 B. Variant: C-semantic, 7 comparable, 0 failures, 6/6
blocks, 96 B.

BEFORE (shipped render, entry span, 105 lines):

```c
uint32_t fn_082afe70(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    uint32_t r4 = 0;
    uint32_t r5 = 0;
    uint32_t r6 = 0;
    uint32_t r7 = 0;
    uint32_t r8 = 0;
    uint32_t r9 = 0;
    uint32_t r10 = 0;
    uint32_t r11 = 0;
    uint32_t r12 = 0;
    uint32_t lr_ = 0, _res = 0;
    uintptr_t _ea = 0; (void)_ea;
    int fN = 0, fZ = 0, fC = 0, fV = 0;
    int fpN = 0, fpZ = 0, fpC = 0, fpV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L082afe70;
L082afe70:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = sh_lsr(r1, 0x00000002u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r0;
    r12 = r0 + sh_lsl(r5, 2u);
    r6 = r4;
    lr_ = 0x00000020u - r2;
L082afe82:
    { int64_t _d = (int64_t)(r3) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r12)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082afeb2;
L082afe86:
    r1 = (r1 & 0x00000003u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082afeb0;
L082afe8c:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = sh_lsl(r1, 0x00000003u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r1 = r3 << (r1 & 0xFFu);
    r3 = (uint32_t)((int32_t)(r5 << 16) >> 16);
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + (r3 << 2)));
    { int64_t _d = (int64_t)(0x00000000u) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r1)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r2 = r5 << (r2 & 0xFFu);
    r2 = (r2 & r6);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (r1 & r5);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (r2 | r1);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = (r4 & r6);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (r2 | r4);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + (r3 << 2))) = (uint32_t)r2;
L082afeb0:
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L082afeb2:
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r4 = r7 << (r2 & 0xFFu);
    r4 = (r4 | r6);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r4;
    r3 += 4;
    r4 = r6;
    r6 = r7 >> (lr_ & 0xFFu);
    goto L082afe82;
    return r0;
}
```

AFTER (staged rewrite, entry span):

```c
uint32_t fn_082afe70(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    uint32_t count = a1 >> 2;
    uint32_t end = a0 + (count << 2);
    uint32_t carry = 0;
    uint32_t used = 0;
    uint32_t cur = a0;
    while (cur != end) {
        uint32_t w = *(volatile uint32_t *)(uintptr_t)cur;
        *(volatile uint32_t *)(uintptr_t)cur = (uint32_t)((w << (a2 & 0xFFu)) | carry);
        used = carry;
        carry = w >> ((0x20u - a2) & 0xFFu);
        cur += 4u;
    }
    uint32_t rem = a1 & 3u;
    if (rem != 0) {
        uint32_t m = 1u << ((rem << 3) & 0xFFu);
        int32_t idx = (int32_t)(count << 16) >> 16;
        uint32_t addr = a0 + ((uint32_t)idx << 2);
        uint32_t w = *(volatile uint32_t *)(uintptr_t)addr;
        uint32_t lo = m - 1u;
        *(volatile uint32_t *)(uintptr_t)addr =
            (uint32_t)(((w << (a2 & 0xFFu)) & lo) | ((0u - m) & w)
                       | (used & lo));
    }
    return a0;
}
```

## 8. C-byte population

363 functions (ledger recount, section 1). Excluded from the
pilot per section 1's trade-off statement; no C-byte source
was modified.

## gates

Ship-It gates, all run at pilot close with the 55 keeps staged
in decomp/src/:

(a) Proof headers vs raw output: the adjudication-ij.json
verdict figures were generated from the raw var-table /
driver-var JSON and then re-checked against them — all 55
rows match on comparable, failures, blocks and both .text
figures (0 mismatches). Sampled rows (>= 10%): 0x081ceac8,
0x08209fbc, 0x08248088, 0x08283940, 0x082b2a48, 0x082eb60e,
0x08365cf4.
(b) Counts re-derived from the raw tables alone: 55 keeps,
3 discards (0x082790e8, 0x08297400, 0x0835c534), 2 not run
(0x0827ecac, 0x082bac60), 60 pilot records total. Staged
file == variant file for all 55 keeps (sha-256 compared;
0x081e6378's rewrite is a no-change keep — IE's source was
already in readable form — so its staged file is identical
to the shipped one and produces no tree diff).
(c) Staged sources syntax-clean as a set: all 55 files pass
`arm-none-eabi-gcc -fsyntax-only` under BOTH gcc 13.2.1 and
gcc 15.2.1 (0 errors).
(d) Name scrub: 0 matches for the maintainer's personal name
across the staged sources, the variants and
adjudication-ij.json.
(e) Confinement: `build_segment.py --model 865 --baseline
custom` with the sources staged reports
`"confinement_pass": true`; built segment sha256
3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148,
unchanged from the pre-IJ build (no kept record's segment
placement changes the built image).

Census effect: none. The 55 payload rows in
adjudication-ij.json are PROMOTE-restatements of standings
already in C; the census stays 7,238 in C of 11,228 active
(64.5%), boot track untouched (135 in C of 154).
