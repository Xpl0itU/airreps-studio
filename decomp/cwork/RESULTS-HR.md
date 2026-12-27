# RESULTS-HR — boot-region tranche 7 (Task HR/HR2, 2026-12-27)

Two items: the parser 0x08006BA8's analytic input shapes,
encoded and gate-run; and 0x080068E0's analytic Knuth-D
constructions for its named uncovered arms. Boot ledger only;
the main census ledger is untouched.

**Outcome: 1 promotion (0x080068E0, C-semantic, assembled
proof), 1 stay with a raised gate baseline (0x08006BA8,
159/401). Track: 9 C-byte + 107 C-semantic = 116 in C of
154; 38 asm.**

Coverage figures are labelled throughout as GATE (the
`semantic_check_nonleaf` run of record) or EXPLORATION
(orig-only campaign unions, not gate evidence).

## Item 1 — 0x08006BA8 (boot service dispatcher, 6412 B, 401 blocks)

### What was encoded

`decomp/tools/bootregion_probe.py` gains:

- `ENTRY_POKES[0x08006BA8]`: HP's sysram zero state (flag byte
  at 0x0401664C, pages 0x04015000 / 0x04016000 zeroed).
- `DIRECTED_CASES[0x08006BA8]`: 88 entries = the HR campaign's
  44 winning shapes × 2 seeded register variants, transcribed
  programmatically from `decomp/cwork/boot-hr/` (shapes.py,
  camp9–camp12, the session plants) by
  `boot-hr/gen_encoding.py` — no hand transcription.

### Gate run (the promotion decision comes from this run)

`semantic_check_nonleaf` over the CN candidate
(`boot-cn/sim/boot_08006ba8__08006ba8.c`, gcc13 -Os):
**INCONCLUSIVE — differential agrees on 188 cases
(104 seeded + 84 directed), 0 divergences, block coverage
159/401.** 4 directed cases were skipped on original
non-completion (the registry spin and the session retry arm;
their partial-run hits still count). The gate's own steering
rounds contributed no further blocks. HP's gate-form baseline
was 91/401 (identity phase alone still measures 91/401; the
directed shapes add 68).

The record **stays asm**: agreement is perfect but coverage
is far from full, and no assembled-proof disposition exists
for the remainder (below).

### Exploration union (orig-only, NOT gate evidence)

The same shapes at 8 seeded cases each reached **275/401**
(`boot-hr/union6.json`; 126 blocks uncovered). The 116-block
gap to the gate figure is seed variance: the directed-case
mechanism runs one fixed seed (12345) per entry, and per-shape
coverage was identical across register variants — the
dispatch variance lives in the seeded memory, not the
registers. Blocks reached only in exploration are not
claimed as covered anywhere in the ledger.

Solved in exploration (recorded in the ledger reason):
the F100 header-shape fix ([sp+0x72] is a word load), both
FOTA header modes, the callback arm (Thumb-bit function
pointer 0x08010001), the apply-phase segment table at
0x04015730 (0xC-byte records, count/base/span/mode words),
the registry spin 0x0800737E (DUMM/YEND record planted at
index 0 makes [r6+4] == 0 select the spin), 0x08006E12
([0x04015446] != 0 behind a 0x0800B84C→0 steer), 0x08006EBA
(same steer), the count-overflow arm 0x08007B66/68/6C
(mode-2 table, record length 0x801000, span 0x900000, no
5DC6 steering), validation-loop completion 0x08007DE8
(all-zero record lengths with 5DC6→0), and most of the
session name/stream cluster (name table at 0x04005F8A,
length byte at −1, record length ≤ 3 for the halfword
compare stage; stream at 0x040070F4).

### Remainder, classed

- Session magic-byte chain (0x8007136–0x8007152 and the
  blocks behind it to 0x80071EE, plus 0x80070F4): the
  != 5 arm tests sysram bytes [r4+0x19F..0x1A1] that the
  match path itself overwrites from the seeded header
  buffer (sp+0x90 region) during the run, so control must
  come through that buffer, not through direct pokes.
  Not solved.
- Apply-phase misc arms (~15 blocks): seed-bound variants
  of the solved shapes.
- Apply body tail (the [0x800801E, 113] cluster and
  neighbours, ~85 blocks): multi-iteration carried state.
  Diagnosed one level deeper than HP: the apply body
  memsets halfword 0x0400 over the sysram callback struct
  at 0x040093B0 (from PC 0x08008072) before the `blx r3`
  at 0x08007DC8, so a planted function pointer there is
  overwritten with a data pointer mid-run and both sides
  fault identically (hits kept, cases skipped). Reaching
  the deep body needs segment-table contents driving
  successive phases — the same wall HP classed, now with
  the overwrite mechanism named.
- TLV stream shapes (item (b) of the brief): the camp2
  campaign was run; it adds no coverage beyond the union
  (the stream blocks are already reached by the seeded
  families and the session shapes).

## Item 2 — 0x080068E0 (64-bit division, 712 B, 72 blocks)

HP left it agreement-proven at 63/72 with 9 uncovered blocks.
HR2's analysis (simulator `boot-hr/knuth.py`, then verified
against the original):

- **0x8006AFA (two-limb subtract-2) — covered by
  construction.** The digit-step correction idiom reads the
  carry of `adds T, v, T`: the q−1 exit is taken iff T + v
  overflows; the subtract-2 arm needs P > T, no carry, and
  P > T + v. With normalised V_hi = 0x8000FFFF
  (v_top 0x8000, v_low 0xFFFF), estimate 0xFFFE, T = 0:
  P = 0xFFFC0002 > T + V_hi, no carry. Mapped back:
  divisor (0x1, 0x1FFFE) (clz 31 normalisation gives
  V_hi), dividend (0xFFFE0000, 0). Verified on the
  original: arm covered, quotient 0xFFFC0009 equals
  bignum (hi:lo) // divisor.
- **0x8006B90 (clz0 shortcut) — covered by a directed
  case**: divisor hi == dividend hi == 0x80000000,
  divisor lo > dividend lo.
- **0x8006B62 (r5 == 0 tail) — covered by a supplementary
  run**: the gate's ENTRY_POKES force a non-null remainder
  pointer, so this arm is uncoverable inside the gate; a
  separate differential with both pointer slots zeroed
  (3 cases, D > N) covers it with 0 divergences
  (`boot-hr/supp-080068e0-r5zero.json`).
- **Stage-A chain 0x8006A68/72/78 + exit 0x8006B8C —
  proven unreachable.** The chain fires only if
  q̂·v_low > T. v_low != 0 forces s = clz(d) < 16, which
  bounds the first numerator below 2^s ≤ v_top, so
  q̂ = 0 and the product is 0; q̂ ≥ 1 forces s ≥ 16,
  hence v_low = 0 and the product is 0.
- **Stage-B subtract-2 0x8006AA0 — proven unreachable.**
  It needs q̂2·v_low > T2 + v ≥ 2^31. For s ≥ 16,
  v_low = 0. For s < 16 the first estimate is 0 (above),
  so the second numerator is < 2^(s+16) and the product
  is < 2^(s+17); only s = 15 survives, where
  v_low ∈ {0, 2^15} and q̂2 ≤ 2^16 − 1 bound the product
  by 2^31 − 2^15 < v. A 400k-case random search over the
  same space (knuth.py) also found no instance.
- **0x8006988 (udf #0xFF) — uncoverable by construction**:
  division by zero faults on the original; the gate skips
  faulting cases by design.

### Gate run and promotion

Full gate with the two new directed cases: **212 cases
compared (104 seeded + 108 directed), 0 divergences,
coverage 65/72** — every uncovered block is one of the
disposed set above. The shipped source
(`decomp/src/boot/boot_080068e0.c`, the probe-compiled
candidate with only the header comment replaced) was
re-probed and reproduces the figures exactly.

**Promoted to C-semantic on the track's agreement standard
(assembled proof, the HO 0x08006424 pattern)**: all
reachable arms cover and agree; the rest are proven
unreachable from this entry or fault by construction.

## §gates

- (a) Promotion evidence re-derived from raw runs: the
  68e0 gate figures are the probe's own output
  (`boot-hr/gate-080068e0.json`), re-run from the shipped
  source file with identical results; the path-C
  construction was verified against the original and
  against bignum division before it entered
  DIRECTED_CASES; the supplementary r5=0 run is a raw
  `_run_stubbed` differential, output saved
  (`boot-hr/supp-080068e0-r5zero.json`).
- (b) Counts re-derived: track totals below are recomputed
  from the ledger after the merge (154 rows: 9 C-byte +
  107 C-semantic + 38 asm).
- (c) Staged sources syntax-checked as a set: the promoted
  source is the exact candidate the probe compiled and ran
  (gcc13 -Os), header comment aside.
- (d) Name-scrub: no personal name anywhere in the
  tranche's files (grep-verified).
- (e) `bootregion_build.py --verify` PASS after
  integration; emulator bootregion tests 3/3.

## Track totals after HR

154 functions: 9 C-byte + 107 C-semantic = 116 in C,
38 asm. (HR: +1 C-semantic — 0x080068E0; 1 row's baseline
raised and remainder re-classed — 0x08006BA8.)

## Out of scope, as left

The parser remainder above (session magic chain via
header-buffer control; apply body tail behind carried
state), the MMIO poll 0x0800BB28 and GPT poll 0x0800C008
models, the sysram jump-table dispatch 0x080045E0, the
5 data extents, the magic-gated 0x0800B16C pieces, the
abs_writes steering gap, and the 2 unpromotable-in-pure-C
rows — all as classed in their ledger records.
