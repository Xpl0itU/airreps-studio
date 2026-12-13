# C-conversion programme — Tranche 2 results (Task AR, 2026-12-13)

The 32–127 byte band of the 999 byte-identical promoted functions.
Tooling: `cwork/tools/gen_band.py` (generator), `ae2_probe.py` (ladder,
patched for per-candidate `returns_value`), `verify_band.py`
(adjudication), `stage_band.py` (landing). Machine record:
`cwork/results-band2.json` + `cwork/adjudication-band2.json` +
`cwork/dispositions-band2.json`; staged list `cwork/staged-band2.json`.

## Tranche census

The band holds 170 byte-identical functions. 8 already carried
`c_conversion` records from AE2, leaving **162 targets**. A scoping
correction to AE2's label: this is not a leaf band — only 10 of the
170 are leaves. Of the 162 targets: 151 make calls (546 BLs, ~3.4 per
function), 139 push frames, 111 have back-edges, 22 have IT blocks,
none has a tbb/tbh jump table.

- Candidates generated: 161 (SIM backend 161, NAT backend 25 after
  restrictions). 1 function (dynamic stack frame: `sub.w sp, sp, r3`
  + `mov sp, r7`) is unsupported by construction and stayed asm.
- Ladder outcome: **0 C-byte, 136 C-semantic, 25 asm** (incl. one
  unproven, see 0x0827a380 below).
- Adjudication (128-case re-run + basic-block coverage of the
  original, AE2 discipline): of 153 adjudicated, 94 confirmed
  C-semantic, 12 confirmed with the frame-address caveat, 47
  downgraded to asm on coverage. A full-set coverage recovery pass
  (328 cases) rescued 12 of the 59 initial downgrades.
- One further conversion (0x083062e0) rests on a hookless
  full-system differential (below).
- **Final: 107 C-semantic, 0 C-byte, 55 asm** — 162 ledger records
  (`by: "Task AR"`), 107 source files landed in `decomp/src/`.

Asm breakdown (55): 45 coverage downgrades (semantic PASS, ≥1 basic
block unexercised by a 328-case coverage set; uncovered blocks named
in each record), 2 coverage-unmeasurable (Unicorn segfaults executing
the original under the coverage set: 0x08279fc0, 0x08295ff8 — both
semantic PASS at 128 cases), 6 differential-INCONCLUSIVE (two
deliberate non-returning fatal hangs 0x08267dd4/0x08267e20; three
loops unbounded under seeded inputs 0x0826e178/0x08279c4c/0x0827a318;
one that faults on all synthetic inputs because its argument must be
a valid object, 0x08281ef2), 1 structurally unprovable scan
(0x0827a380), 1 ungenerated dynamic frame.

## Programme totals against the 999

| | AE2 close | after Tranche 2 |
|---|---|---|
| C-byte | 150 | 150 |
| C-semantic | 16 | **123** |
| proven asm | 3 | 58 |
| unattempted | 830 | **668** |

(Counts are ledger `c_conversion` records: 331 total.)

## Per-compiler rates: this band vs the easy tranche

Byte-identical rate in this band: **0/160 for every compiler at every
opt level** (GCC 13.2.1, GCC 15.2.1, system clang, LLVM-ET 19.1.5) —
against 88.2 / 87.6 / 83.4 / 83.4 % in the ≤24 B tranche. The
byte tier collapses exactly where AE2's FEASIBILITY.md predicted:
once a function makes calls and carries control flow, free compilers
do not reproduce the original codegen byte-for-byte on this corpus.
The semantic tier carries the band instead: the winning build was
gcc13@-Os for all 136 ladder winners (the ladder tries it first; the
SIM candidates' structure is compiler-insensitive, so first-pass
wins are expected, not evidence of GCC superiority at this tier).

## Generator extensions (gen_band.py)

AE2's `gen_bulk.py` handled straight-line ≤24 B leaves. Tranche 2
needed a real CFG builder plus two backends:

- **CFG builder**: worklist disassembly following control flow only
  (literal pools inside the span are never decoded as code), block
  splitting, successor computation, IT-state reconstruction.
- **SIM backend** (the workhorse, 161 candidates): register-file
  simulation C — locals for r0–r12/lr and CPSR flags, basic blocks as
  goto labels, frame slots in a local array with compile-time
  sp-delta tracking per block (a delta mismatch at a join is
  Unsupported, not a silent error), calls abstracted exactly as the
  VMA runner abstracts them.
- **NAT backend** (25 candidates): natural-expression C restricted
  to forward-only schemas (linear + calls/stores, conditional
  returns, one if/else diamond). Raises Unsupported on IT blocks,
  back-edges, stack-slot access, register-amount shifts, adc/sbc,
  ldm/stm, writeback addressing.

Pattern families added: loops with back-edges, multi-way branches,
frame-slot locals, post-indexed and scaled-index addressing,
ldrd/strd, bfi/ubfx, mrs/cpsid, IT blocks with flag latching.

## Candidate bugs found, and their dispositions

Three genuine generator bugs, each found by an original-vs-candidate
divergence and fixed in the generator (never in the model):

1. **Dropped index scale** (9 functions): wide-encoding scaled-index
   loads/stores carry the shift in capstone's operand `shift` field,
   not `mem.lshift`; reading only lshift silently dropped the scale.
   Exposed by 0x0827a380's table search.
2. **IT conditions not propagated**: gen_band decodes one
   instruction at a time, so capstone never propagated IT conditions
   and both arms rendered unconditionally (0x082954dc stored the
   wrong byte). Fixed with an IT state machine over the decoded map;
   conditions live in a side table because assigning to a capstone
   Insn's `.cc` does not stick.
3. **IT flag latching**: an S-flag arm must not change whether later
   arms execute; the SIM backend now snapshots flags at the IT
   instruction (0x0821ff1c). NAT refuses IT functions outright.

Two model artifacts, recorded rather than tuned away:

- **0x083062e0**: in the callee-abstraction runner, the original's
  `ldr r3, [sp, #8]` after the abstracted call is dropped, so the
  original appears to store through a stale error-code value while
  the (faithful) candidate stores through the reloaded pointer.
  Hookless execution with real callees executes the ldr on both
  sides and they agree exactly (6/6 cases, all gated state). The
  conversion stands on that proof, documented in its header.
- **Pipeline-check scratch divergences** (0x082339f8, 0x082950f2,
  0x0829572c): the leaf pipeline check compares r1–r3, which the
  AAPCS does not gate. The first two re-verified clean under the VMA
  check with full coverage and converted. 0x0829572c also passes the
  VMA check but covers only 8/16 blocks, so it stayed asm.

## Outlook for the remaining bands

668 unattempted: 367 in the <32 B residue (the 25–31 B slice AE2 did
not reach), 47 at 128–255 B, 37 at 256–511 B, 221 at ≥512 B. The
SIM backend has no size assumption — it is CFG-driven — so the same
pipeline applies; what scales against us is not translation but
proof: path counts grow, and the coverage discipline (not the
ladder) is now the binding constraint, as this tranche's 45 coverage
downgrades show. Named follow-ups, in expected-value order:

1. **Callee-return-steered coverage cases** — most unexercised
  blocks sit behind branches on a callee's return value, which the
  abstraction pins to the call-site r0. Steering it over a small
  value set is the direct route to recovering most of the 45.
2. **A valid-object seed family** for functions like 0x08281ef2,
  whose arguments must point at structured objects.
3. **Coverage-runner robustness** — Unicorn segfaults on two
  originals' wild-pointer paths; until that is understood, those
  functions can be semantically proven but never coverage-proven.
4. The ≥512 B band will additionally need the case budget reviewed:
  328 coverage runs of a long function is the dominant cost of this
  tranche's pipeline (the full adjudication took ~5 machine-hours
  across parallel workers on this VM).

MODULES.md was re-rendered from the current `src/modules.json` as
part of this landing: 1012 mapped functions/views — known 3,
evidence 26, locality 249, unassigned 734 (the Task Q-era counts,
454 mapped, were stale).
