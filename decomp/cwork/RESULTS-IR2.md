# Task IR2 — Rust port batch 2: RESULTS

Date: 2026-12-28. Pipeline: Task IR's `fw_opt_driver_rs.py` +
`decomp/cwork/tools/ir_run.py`, unchanged. Gate: exact hold vs the
live baseline (comparable equal, 0 failures, coverage at least
baseline) or the port is discarded and the C stays.

## 1. Population and draw

Pool: Task IJ/IJ2/IJ3/IJ4 readability keeps not already ported by
Task IR, span >= 40 B: 485 keeps - 30 IR-ported - 3 without a
shipped source/symbol = 452 eligible (all gcc13@-Os, all
C-semantic). Stratified draw, seed 20270102 (buckets S <128 B:
376, M 128-255 B: 60, L >=256 B: 16; draw 78 records), first 60
in draw order attempted. FP_HARD scan (_f32/_u32f tokens) over
pool and draw: 0 records — the FP Rust build class stays
probe-verified but unexercised, as in the pilot.

## 2. Outcome

- Attempts: 60 records (61 runs; 0x08220810 ran twice, see below).
- Keeps: 59/60 on exact holds. Discards: 1. Baseline exclusions: 0
  (every live baseline reproduced its C-semantic standing exactly).
- Refusal: 0x08220810 in batch 1 — rustc E0308 in the staged port
  (a u32 passed to `ptr::add`); the source was fixed the same run
  and the record re-adjudicated in batch 2: exact hold, keep.
- Discard: 0x082155ec — variant FAIL, 0/103 comparable
  (fail_detail: "case all-zero: r0 differs"); C source stands.
- Size (keeps): C candidate .text 7,774 B -> Rust 8,188 B
  (+414 B, +5.3%, information only; pilot was +8.7%).
- Naming: 16 of 59 keeps carry an evidence-supported
  `descriptive__<addr>` entry name; 43 keep `fn_<addr>`.
  Named: pack_byte_fields__082e8370, build_and_send_record__08271cdc, clear_table_bytes__082ade88, build_record__082cf578, first_set_bit__08364062, copy_table_to_record__081ed7f0, init_register_block__08303694, lookup_and_fill_record__08296b54, init_fixed_struct__0835be7c, clamp_value__082d591c, find_table_index__0823d668, test_and_set_bit__082bba18, register_four_handlers__0823ca1c, build_and_send_record__0827b290, find_set_bit__08290f52, copy_record__082dc472.
- Throughput: 1,560 chain-seconds over 61 runs = 25.6 s/run
  (baseline + variant, shared box under IJ5/IJ6/IS contention).
- Cumulative Rust state: 30 (IR) + 59 = 89 of the 485-record
  rewritten population (18.4%). Census unchanged: ports restate
  C-semantic standings; S865 stays 7,238 in C of 11,228 active.

## 3. Per-record figures (from the raw batch tables)

| address | entry symbol | comparable | blocks | C .text | Rust .text | delta | decision |
|---|---|---|---|---|---|---|---|
| 0x081fb48a | fn_081fb48a | 22 | 6/6 | 398 | 452 | +54 | keep |
| 0x08294d14 | fn_08294d14 | 79 | 2/2 | 8 | 14 | +6 | keep |
| 0x082dd6a0 | fn_082dd6a0 | 72 | 15/15 | 200 | 222 | +22 | keep |
| 0x083652c8 | fn_083652c8 | 35 | 5/5 | 216 | 198 | -18 | keep |
| 0x081fea6c | fn_081fea6c | 108 | 14/14 | 336 | 342 | +6 | keep |
| 0x082d1e44 | fn_082d1e44 | 31 | 3/3 | 192 | 152 | -40 | keep |
| 0x08257b20 | fn_08257b20 | 83 | 8/8 | 260 | 280 | +20 | keep |
| 0x08220810 | fn_08220810 | 105 | 10/10 | 308 | - | - | refused |
| 0x082e8370 | pack_byte_fields__082e8370 | 50 | 18/18 | 182 | 196 | +14 | keep |
| 0x0827de70 | fn_0827de70 | 79 | 7/7 | 180 | 206 | +26 | keep |
| 0x0833a06c | fn_0833a06c | 35 | 15/15 | 248 | 248 | +0 | keep |
| 0x0823ed18 | fn_0823ed18 | 114 | 10/10 | 296 | 290 | -6 | keep |
| 0x082b0c40 | fn_082b0c40 | 36 | 12/12 | 224 | 226 | +2 | keep |
| 0x08271cdc | build_and_send_record__08271cdc | 103 | 1/1 | 132 | 150 | +18 | keep |
| 0x082ade88 | clear_table_bytes__082ade88 | 35 | 1/1 | 136 | 104 | -32 | keep |
| 0x08220810 | fn_08220810 | 105 | 10/10 | 308 | 330 | +22 | keep |
| 0x08294ecc | fn_08294ecc | 104 | 4/4 | 52 | 62 | +10 | keep |
| 0x0822ba44 | fn_0822ba44 | 113 | 9/9 | 108 | 120 | +12 | keep |
| 0x0825fa00 | fn_0825fa00 | 128 | 10/10 | 144 | 154 | +10 | keep |
| 0x082cf578 | build_record__082cf578 | 35 | 3/3 | 74 | 88 | +14 | keep |
| 0x08364062 | first_set_bit__08364062 | 35 | 9/9 | 56 | 62 | +6 | keep |
| 0x082d890c | fn_082d890c | 28 | 8/8 | 110 | 118 | +8 | keep |
| 0x0833f324 | fn_0833f324 | 67 | 10/10 | 168 | 144 | -24 | keep |
| 0x0834ae68 | fn_0834ae68 | 36 | 3/3 | 88 | 98 | +10 | keep |
| 0x082431ae | fn_082431ae | 35 | 3/3 | 74 | 84 | +10 | keep |
| 0x081ed7f0 | copy_table_to_record__081ed7f0 | 104 | 4/4 | 156 | 172 | +16 | keep |
| 0x082110e0 | fn_082110e0 | 103 | 5/5 | 184 | 202 | +18 | keep |
| 0x082bb9d0 | fn_082bb9d0 | 37 | 6/6 | 70 | 74 | +4 | keep |
| 0x081ed070 | fn_081ed070 | 103 | 6/6 | 44 | 60 | +16 | keep |
| 0x082a6a00 | fn_082a6a00 | 36 | 4/4 | 76 | 86 | +10 | keep |
| 0x0834b6d0 | fn_0834b6d0 | 35 | 1/1 | 54 | 62 | +8 | keep |
| 0x0821e90c | fn_0821e90c | 103 | 3/3 | 148 | 166 | +18 | keep |
| 0x082b3e56 | fn_082b3e56 | 21 | 1/1 | 58 | 68 | +10 | keep |
| 0x08357fac | fn_08357fac | 22 | 7/7 | 112 | 116 | +4 | keep |
| 0x081ce5f4 | fn_081ce5f4 | 104 | 4/4 | 104 | 116 | +12 | keep |
| 0x08303694 | init_register_block__08303694 | 35 | 1/1 | 96 | 62 | -34 | keep |
| 0x08296b54 | lookup_and_fill_record__08296b54 | 103 | 7/7 | 96 | 114 | +18 | keep |
| 0x0833cab0 | fn_0833cab0 | 35 | 7/7 | 104 | 124 | +20 | keep |
| 0x0835be7c | init_fixed_struct__0835be7c | 35 | 1/1 | 64 | 46 | -18 | keep |
| 0x08270758 | fn_08270758 | 59 | 6/6 | 284 | 330 | +46 | keep |
| 0x082a9d28 | fn_082a9d28 | 36 | 4/4 | 92 | 100 | +8 | keep |
| 0x082d591c | clamp_value__082d591c | 35 | 3/3 | 60 | 70 | +10 | keep |
| 0x0823ee18 | fn_0823ee18 | 37 | 5/5 | 108 | 126 | +18 | keep |
| 0x0823d668 | find_table_index__0823d668 | 103 | 5/5 | 76 | 82 | +6 | keep |
| 0x082c84b0 | fn_082c84b0 | 79 | 5/5 | 100 | 104 | +4 | keep |
| 0x0836248c | fn_0836248c | 28 | 1/1 | 44 | 46 | +2 | keep |
| 0x082bba18 | test_and_set_bit__082bba18 | 28 | 1/1 | 44 | 46 | +2 | keep |
| 0x0823ca1c | register_four_handlers__0823ca1c | 104 | 3/3 | 96 | 100 | +4 | keep |
| 0x0827b290 | build_and_send_record__0827b290 | 35 | 3/3 | 96 | 104 | +8 | keep |
| 0x081fb3b6 | fn_081fb3b6 | 35 | 1/1 | 82 | 96 | +14 | keep |
| 0x08290f52 | find_set_bit__08290f52 | 34 | 11/11 | 54 | 88 | +34 | keep |
| 0x082d52e8 | fn_082d52e8 | 35 | 1/1 | 76 | 78 | +2 | keep |
| 0x081cb26c | fn_081cb26c | 103 | 6/6 | 164 | 164 | +0 | keep |
| 0x082afc58 | fn_082afc58 | 103 | 1/1 | 196 | 182 | -14 | keep |
| 0x082dc472 | copy_record__082dc472 | 21 | 1/1 | 142 | 136 | -6 | keep |
| 0x082e6840 | fn_082e6840 | 30 | 4/4 | 62 | 78 | +16 | keep |
| 0x082eb4f2 | fn_082eb4f2 | 28 | 4/4 | 46 | 52 | +6 | keep |
| 0x081e95cc | fn_081e95cc | 45 | 8/8 | 172 | 154 | -18 | keep |
| 0x08362708 | fn_08362708 | 29 | 1/1 | 128 | 132 | +4 | keep |
| 0x082f7d78 | fn_082f7d78 | 35 | 3/3 | 96 | 112 | +16 | keep |
| 0x082155ec | fn_082155ec | 0 | 0/3 | 80 | 42 | -38 | discard |

## 4. Portability additions over the pilot

- Static (function-local `static` in C) frames ported as
  `static mut` arrays (0x08270758, 0x0825e0ec).
- Register-LSL shift semantics reproduced with an explicit
  >=32 guard where the C masks the shift with 0xFF
  (0x08290f52); a masked Rust shift would diverge there.
- Signed-division and sign-extension forms transcribed in
  their signed Rust types (0x082e6840, 0x08222f38).
- u32 division by variable and by constant both compiled
  without `__aeabi` FP symbols in any kept object (see the
  symbol audit below).
- No new refusal classes. The one refusal was a source type
  error in our own port, fixed and re-gated.

## 5. Gates (Ship-It a-e)

(a) Figures vs raw tables: payload generated by script from
    table-b1..b4 with per-keep assertions (comparable equal,
    0 failures, coverage >= baseline); 8/8 random spot-checks
    of proof strings against the tables pass.
(b) Counts re-derived from the tables: 61 rows = 59 keeps +
    1 discard + 1 refusal; payload rows = 59.
(c) `make rust` clean over all 89 sources in src/rust
    ("all ports compile"); per-object nm audit of all 89
    objects: the only defined text symbol is the entry symbol,
    no `__aeabi_(f|d)` undefined symbols — 0 violations.
(d) Name scrub over src/rust, cwork/ir2 and the payload: 0 hits.
(e) Segment confinement with all keeps staged:
    `build_segment.py --model 865 --baseline custom` ->
    "confinement_pass": true.

Artefacts: decomp/cwork/ir2/{pool,draw,sel-b1..b4,table-b1..b4}.json,
decomp/cwork/adjudication-ir2.json (59 PROMOTE restatements).
Ledger integration is the parent's step.
