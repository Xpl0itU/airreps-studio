# RESULTS-FA — Tasks FA + FA2: the 19–95 band, the FA-stay
dead-arm conversions, and the three large remainders

All work in `verify_ej.py` in place; no new runner. Every
promotion below is C-semantic on the full chain (std PASS,
gen + gen2 generic corpora, bespoke corpus) with zero
failures; dead-arm promotions state the gate in their
staged proof headers verbatim from RESULTS-FB. No candidate
defect was found anywhere in FA or FA2: every chased
divergence resolved into a steering gap, a formation error
of ours, or a modelled harness artefact (each named in the
record's payload entry). The programme pattern holds.

## 1. Task FA (integrated at fork 7c6b3a39)

18 records adjudicated in `adjudication-fa.json`:

- 12 promotions, all full coverage: 0x082f1c7c 49/49,
  0x0829034c 45/45, 0x0829109c 49/49, 0x0825d5ec 46/46,
  0x08200390 74/74, 0x082aaf50 53/53, 0x08249fe4 52/52,
  0x0823f31c 54/54, 0x082341a4 64/64, 0x0824e6bc 58/58,
  0x08231a50 88/88, 0x082e0348 56/56.
- 5 stays: 0x082f6574 67/77, 0x0827b32c 60/61,
  0x0826d180 93/95, 0x081dffe0 90/91, 0x081dfb1c 90/91 —
  each with proven-dead blocks named in its FA entry.
- 1 in-progress entry: 0x0829f684 at 58/61, superseded by
  FA2 (§2).

## 2. FA2 queue item 1 + the five FA stays judged

- **0x0829f684 PROMOTED 61/61** — fresh full chain: std
  PASS, gen 148 + gen2 96 zero failures, bespoke 16 zero
  failures. FA's three closing cases complete it.
- Four of the five FA stays had ALL reachable blocks
  covered at their FA figures, with the residual blocks
  already proven dead in FA's entries. Under the
  maintainer's 2026-12-18 dead-arm decision, FA2 re-ran
  each on the fresh full chain (FA's figures reproduced
  exactly, zero failures) and **converted all four**:
  0x082f6574 (67/77 reachable, 10 proven-dead blocks),
  0x0827b32c (60/61, 1), 0x081dffe0 (90/91, 1),
  0x081dfb1c (90/91, 1). Staged sources carry the gate
  text, each dead block's invariant, and an
  `/* UNREACHABLE ARM -- block 0x… */` banner before the
  block's label.
- **0x0826d180 judged NOT eligible** and stays asm at
  FA's 93/95: block 0x0826d5e6 is proven dead, but block
  0x0826d60a is a reachable named ceiling — it needs a
  table callback to return the magic 0x060417ab, and all
  71 table ids were probed; none returns it. FA's entry
  stands; no FA2 entry supersedes it.

## 3. FA2 queue item 2: the rest of the 41–95 band

21 promotions, smallest uncovered first, each on a fresh
full chain with zero failures (bespoke counts in the
payload):

| record | blocks | shape |
|---|---|---|
| 0x08263ec4 | 64/64 | r0 message dispatcher |
| 0x08215a38 | 64/64 | r0-selector dispatcher, FB indirect-call model |
| 0x082388a0 | 59/59 | op/sub dispatch over a formed record table |
| 0x082f4b30 | 88/88 | status-word polling loop, per-occurrence callee writes |
| 0x083453c0 | 61/61 | 0x55aa-magic handler, indirect-call model |
| 0x081f0f90 | 74/74 | command handler, TBB on entry r1 − 1 |
| 0x081fab14 | 69/69 | command handler over the 0x142318b0 RAM context |
| 0x08227df0 | 78/78 | TBH dispatch on entry r2 |
| 0x0820087c | 81/81 | class-byte dispatch, frame-poke model |
| 0x08270ac8 | 90/90 | two-level message dispatch |
| 0x082bdcac | 93/93 | TBH state machine |
| 0x08273e94 | 93/93 | message-id dispatcher |
| 0x081e2134 | 100/100 | sibling of 0x083453c0, indirect-call model |
| 0x0826c95c | 121/121 | multi-format session-message processor |
| 0x082f3af0 | 123/123 | coefficient-block scaler |

Six of the band records promoted under the dead-arm
gate (reachable blocks all covered + zero failures +
each residual block proven unreachable by a recorded
invariant + arms reproduced as unreachable C):

| record | reachable | proven-dead blocks |
|---|---|---|
| 0x08348098 | 48/50 | 0x083482a0, 0x083482a4 |
| 0x0821a874 | 57/58 | 0x0821aa24 |
| 0x081ec670 | 60/61 | 0x081ec8ec |
| 0x082065c0 | 68/69 | 0x08206a0a |
| 0x081da06c | 179/180 | 0x081da49a |
| 0x082446ee | 105/107 | 0x082447d0, 0x082449ea |

(0x081da06c and 0x082446ee close the band at 95.
§2's five records and §4's three large remainders are
counted in their own sections; FA2's total is
5 + 21 + 3 = 29 promotions.)

## 4. FA2 queue item 3: the three large remainders

All three promoted, full coverage, zero failures:

- **0x08272e54 159/159** — message-id dispatcher; lookup
  helpers modelled to formed records, the record-build
  gate byte steered through the frame-poke model (record
  registered in FP_RECORDS).
- **0x08276204 175/175** — message-id dispatcher;
  0x08281a7a modelled per case, lookup helpers modelled
  to formed scratch records, 0x14241518 context cells
  poked per case (68 HAND cases).
- **0x082fdc7c 374/374** — the largest unit in the
  census (span 6320, corrected by ES): a four-mode
  configuration handler (TBH on entry r0 − 1: list walk,
  byte switch, struct update, allocation path). The
  parse callee 0x08306388 is modelled per occurrence
  with register-relative writes forming the frame slots
  its pointer arguments address; lookup / next-node /
  allocation callees modelled per occurrence; context
  cells poked per case (217 HAND cases).

## 5. Port-closing statement (updated from RESULTS-FB §3)

On parent merge of `adjudication-fa.json` +
`adjudication-fa2.json`:

- **S865: 815 in C / 184 asm of 999** (was 774 / 225 at
  FB close): FA +12, FA2 +29 (19 plain, 10 under the
  dead-arm gate). No stays were added by FA2; the only
  band record left behind is 0x0826d180 (§2).
- The coverage-partial class's best-known uncovered sum
  moves **3,460 → 996** (−2,464), itemised:
  - FA promotions at EY §3 best-known: −434
    (19+25+27+29+33+41+41+42+43+43+44+47).
  - FA stay improvements: −183 (0x082f6574 19→10,
    0x0827b32c 22→1, 0x0826d180 24→2, 0x081dffe0 43→1,
    0x081dfb1c 45→1, 0x0829f684 48→3).
  - FA2 conversion of those stays + 0x0829f684 at
    post-FA best-known: −16 (10+1+1+1+3).
  - FA2 band promotions at EY §3 best-known: −1,078
    (49+49+55+56+59+80+95+132+153+350).
  - FA2 deep-tail promotions: −753, at the best-known
    figure a RESULTS table records where one exists
    (0x082bdcac 38, 0x08227df0 56, 0x0820087c 57,
    0x081e2134 27, 0x081da06c 89, 0x082f3af0 60), else
    the ledger's fresh-baseline figure (0x08348098 42,
    0x0821a874 45, 0x081ec670 49, 0x082388a0 50,
    0x082f4b30 58, 0x083453c0 58, 0x081f0f90 59,
    0x081fab14 65).
- What remains of the S865 asm population: the
  coverage-partial tail — now headed by 0x0824ff04 (95),
  0x081e8c34 (85), 0x0823e4c0 (77), 0x08289610 (72),
  0x0826d85c (60), 0x082cd9a0 (53), 0x08248a44 (35, the
  case-39 ceiling, not steering), 0x0826d180 (2, the
  §2 named ceiling), and the small-figure tail
  (0x08364ea8 14, 0x082c648c 11, 0x082f59d4 10,
  0x08306904 9, and below) — plus EW's justified stays
  (caller-frame fragments ×10, three non-returning fatal
  paths, the FP-protocol signature 0x08305330, one async
  poll loop, the throughput stay 0x0827a380), the 38
  closed no-extent data-table fragment rows, and the
  small held populations (boot-region remainder,
  hook-containing and Task U holds). No proven-dead
  blocks remain in the asm population: every
  proven-dead block named by FA/FA2 is converted.
- Per the per-model phase gate, S865
  cleanup/readability starts as the port closes;
  S705/S605 conversion continues in parallel tranches.

## 6. Files

- Model code, in place: `decomp/cwork/tools/verify_ej.py`
  (FA2 HAND builders `_cases_08263ec4`, `_cases_08215a38`,
  `_cases_082bdcac`, `_cases_08348098`, `_cases_0821a874`,
  `_cases_081ec670`, `_cases_082388a0`, `_cases_08270ac8`,
  `_cases_082065c0`, `_cases_08227df0`, `_cases_0820087c`,
  `_cases_082f4b30`, `_cases_083453c0`, `_cases_081f0f90`,
  `_cases_0826c95c`, `_cases_082f3af0`, `_cases_081fab14`,
  `_cases_081e2134`, `_cases_08273e94`, `_cases_081da06c`,
  `_cases_082446ee`, `_cases_08272e54`, `_cases_08276204`,
  `_cases_082fdc7c`; FA2_RECORDS registrations; FP_RECORDS
  additions 0x081ec670 + 0x08272e54; INDIRECT_CALL
  registrations 0x08215a38, 0x083453c0, 0x081e2134).
  No other runner touched; `decomp/ledger.json` untouched.
- Staged sources: 29 files in `decomp/src/unassigned/`,
  one per FA2 promotion, each with its proof header
  (10 under the dead-arm gate, with banners).
- Payloads: `decomp/cwork/adjudication-fa.json` (FA,
  unchanged), `decomp/cwork/adjudication-fa2.json`
  (FA2, 29 entries).
