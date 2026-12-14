# RESULTS-DM — directed CX stays + <128 B asm re-adjudication (2026-12-15)

Rules for this tranche (maintainer, 2026-12-14): no assembly in the
final tree unless strictly necessary (each survivor justified in
its ledger record), and the acceptance gate is behavioural
equivalence on the emulator (the relaxed standard), not
byte-matching. Tools: `tools/verify_dm_directed.py`,
`tools/verify_dm_batch.py`, `tools/stage_dm.py`. Records:
`adjudication-dm-directed.json`, `adjudication-dm-batch.json`,
`staged-dm.json`.

## Part 1 — the 3 directed-closable CX stays: 3/3 promoted

All to C-semantic. Each: 128-case VMA differential PASS, directed
differential PASS, block coverage 3/3.

| Addr | Directed cases | Previously uncovered block | Directed construction |
|---|---|---|---|
| 0x082817f4 | 35 PASS | 0x082817fe | a0 set equal / not-equal to the seeded word at 0x1424167c (seed computed from ae2._seeded_page), plus zero-RAM variants |
| 0x0828b2e4 | 34 PASS | 0x0828b2f2 | a0 set equal / not-equal to the seeded byte at 0x142418f4, plus zero-RAM variants |
| 0x082d2604 | 23 PASS | 0x082d2610 | valid object in VMA_SCRATCH: u16 offset ∈ {8,16,32,255}, byte 0x0e at a0+off−8, payload/a1 swept, plus non-0x0e controls |

## Part 2 — asm records < 128 B: 36 records, 9 more promoted

Population counted from the ledger first: **36 asm records under
128 B** (sizes 4–122 B), including the 3 above. Re-adjudicated
smallest first with the programme ladder (128-case VMA
differential + block coverage), hand candidates from the listing
where the existing candidate was wrong, a byte-probe matrix for
the FP-register functions, and directed valid-object corpora
where the seeded families are inapplicable by construction.

Promoted in Part 2 (9): **2 C-byte + 7 C-semantic.**

- **0x083046e8 — C-byte.** The vsqrt.f32 fragment. Batch
  candidate modelled s0 as a0 (wrong). DM candidate with an
  FP-register-aware signature (`float fn(float)`, hard ABI):
  byte-identical under llvm-et @ -Os/-O2/-O1, float-abi=hard.
- **0x08303ab0 — C-byte.** The vmov/bic/vmov s0 fragment (the
  CV-refused VFP artefact class). DM candidate: hardfp float
  signature with the sign-bit clear on the bit representation,
  forcing the listing's GPR round-trip: byte-identical under
  gcc13/gcc15 @ -Os/-O1, float-abi=hard. Byte equality is not a
  runner artefact; the refusal class is closed for this record.
- **0x081cc354 — C-semantic.** Batch-1 candidate was flat wrong
  (returned the loaded field; the listing loads into scratch r3
  and returns a0 unchanged — the CV lesson, registry summary over
  listing). DM hand candidate (volatile load preserved, return
  a0): PASS 128/128, coverage 1/1.
- **0x082a35e4 — C-semantic.** AE2 FAIL was a signature artefact:
  the Ghidra candidate was void-typed and hid that the listing
  bumps r0 by 3 at entry and never restores it. DM hand
  candidate returning a0+3 with the listing's copy loop:
  PASS 128/128, coverage 4/4.
- **0x08291a60 — C-semantic.** AE2 FAIL was `r1 differs` under
  the pipeline model (r1 is caller-saved scratch, not
  AAPCS-observable). Under the VMA differential: PASS 128/128,
  coverage 3/3. The AE2 candidate stands as written.
- **0x08287cb0 — C-semantic.** DM batch run first reported the
  candidate non-returning: the batch entry's leaf flag was wrong
  (the candidate tail-calls ext_08287c8c), so the section build
  left the branch unresolved. Rebuilt as a VMA build binding the
  callee: PASS 128/128, coverage 4/4.
- **0x082331d8 — C-semantic.** Batch-2 candidate modelled the
  [sp] load as 0 (it is the AAPCS fifth argument, a pointer).
  DM hand candidate with a pointer-typed fifth argument:
  PASS 128/128 + 3/3 directed stack-poke cases, coverage 1/1.
- **0x082d2f80, 0x082d32a0 — C-semantic.** Linked-list walks;
  the std seeded families are inapplicable (the original faults
  on garbage pointers in 127/128 resp. 126/128 cases, 1–2
  comparable). Directed valid-object corpus in VMA_SCRATCH
  (match-first, match-second, no-match, zero-key, empty list):
  5/5 PASS each, block coverage 6/6 each including the directed
  runs. Promoted on that corpus under the relaxed standard.

## Stays asm: 24, each with a one-line ledger justification

- **Caller-frame fragments (10)** — bare epilogue / push-pop
  fragments whose semantics are the caller's frame, not a
  standalone function: 0x081f99ae (DM fresh run reproduces
  INCONCLUSIVE, 0 comparable), 0x08217088, 0x082c076a,
  0x082c0baa, 0x08362888, 0x082336dc, 0x08258f30, 0x08347d26,
  and the two push/pop fragments whose standalone candidates
  the differential convicts (0x08318dcc r4, 0x08334fea r6).
  Re-adjudicated by listing classification; the CX/AE2
  differential records stand.
- **Non-returning by construction (3)** — 0x08342928 (stores to
  0xFFFFFFF1, spins on `b .`), 0x08267dd4, 0x08267e20
  (deliberate fatal hangs; the differential requires a return,
  so no comparable case exists for any candidate).
- **FP register protocol (1)** — 0x08305330: d0-in /
  r0,r1+d0-out custom protocol no C ABI signature expresses;
  byteprobe matrix (4 compilers × 4 opts × softfp/hard) found
  no byte-identical build, and a hardfp candidate leaves
  r0/r1 untouched where the original echoes d0's words there.
- **Coverage / steering-bound (7)** — differential agrees on
  every comparable case; a named block or input class remains
  unexercised: 0x08281ef2 (PASS 30 comparable, block 0x08281f06;
  next step is a valid-object directed case for that block),
  0x08275c98 (PASS 128/128; steered CP/CQ coverage 7/8, block
  0x08275cee), 0x0827cd28 (steered agreement on 38 cases, block
  0x0827cd66; unsteered DM run INCONCLUSIVE at case 58),
  0x0829598c (PASS 78 comparable, block 0x082959de),
  0x0827a380 (callee-filled out-slot the stub model leaves
  null), 0x08279c4c (unbounded list walk), 0x0827a318 and
  0x0826e178 (garbage-bound loops). The last six stand on the
  AR/CP/CQ records: the DM batch re-run of the hang-class
  entries was started but not completed (every run hits the
  instruction cap on garbage-state walks); no new comparable
  case class exists for them.
- **Memory-poll loop (1)** — 0x0834328e: exit needs the watched
  word at [r0,#0x18] to change asynchronously; under the
  runner it never changes (DM fresh: 0 comparable, block
  0x08343296 also unexercised).
- **Not attempted (1)** — 0x082779e0 (122 B): gen_band produced
  no candidate (dynamic `sub.w sp, sp, r3` alloca-style frame).
  Hand translation is the next tranche's first item here.

## Programme totals

| Tier | Before | DM delta | After |
|---|---|---|---|
| C-byte | 284 | +2 | **286** |
| C-semantic | 355 | +10 | **365** |
| asm | 278 | −12 | **266** |
| unattempted | 82 | 0 | **82** |
| **sum** | 999 | | **999** |

All 36 <128 B asm records now carry a Task DM record (12
promotions + 24 justified stays); the asm population at <128 B
is 24. All 12 staged sources pass
`arm-none-eabi-gcc -fsyntax-only` (Cortex-M4/Thumb).

## Next tranche

1. 0x082779e0 hand translation (alloca-style frame), then the
   128–255 B asm band under the same relaxed ladder.
2. Directed valid-object case for 0x08281ef2's block 0x08281f06
   (the only <128 B coverage gap with a concrete construction).
3. The coverage-bound cluster (0x08275c98 / 0x0827cd28 /
   0x0829598c) only if a new steering idea appears; CP/CQ
   already exhausted the combination search there.
