# RESULTS-NX-CV — count-validity corroboration on the extreme-ratio placed records

Task NX-CV, 2026-12-30 (added leg of Task NX, at the
maintainer's emphasis of 2026-12-30 11:34: check
too-good-to-be-true numbers against the raw assembly,
the C port and the Rust port). AUDIT ONLY — nothing was
fixed. Worktree `nx-cv-wt` at origin/main `ad6b6806a`,
branch `nx-cv`.

## Verdicts first

| record | snapshot-5 ratio | verdict |
|---|---|---|
| 0x08364062 | 0.1561 (C 7,848 → RS 1,225) | **RECONCILES** |
| 0x0828ca60 | 2.5 (C 110 → RS 275) | **RECONCILES** |
| 0x08294d14 | 2.5 (C 158 → RS 395) | **RECONCILES** |
| 0x081d1738 | 3.0 (C 38 → RS 114) | **FINDING — not validated** |
| 0x082131d4 | 2.5056 (C 1,697 → RS 4,252) | **FINDING — not validated** |

The two FINDINGs are not arithmetic errors. Every
snapshot-5 total below was recomputed from its basis
artefacts and matches digit-exact, and every per-case
count was walked instruction by instruction through a
fresh three-way disassembly. The FINDINGs are payload
findings: on those two records the counted bodies do
less real work than stock (a dropped tail call each,
already convicted semantically by NX-R1 as F1 and F16),
so the ratio does not compare equivalent work. A record
whose count story rests on a truncated body is not
validated, in those words.

The headline-grabbing 0.1561 (an apparent 84% saving)
is real. It is a CLZ-versus-bit-loop shape difference,
and the C side is not inflated: on the dominant corpus
class stock itself executes 377 instructions per case,
the C port 276, the Rust port 41, for identical memory
reads and identical results.

## Method

Counts on the MZ basis are **executed** in-span
instruction totals over each record's proof corpus
(ae2run counting route), not static sizes. Basis per
record: 0x081d1738 = NU fresh count (`nu/nu-rows.jsonl`,
the snapshot-5 control row); 0x082131d4 and 0x08364062
= JV2 fresh (`jv2/jv2-rows.jsonl`, `measured_by:
jv2-fresh`); 0x0828ca60 and 0x08294d14 = MJ rows reused
by JV2 (`mj/cap/*_{c,rs}.json`). `cv_account.py`
recomputes every total from those artefacts and asserts
equality with `nb-benchmarks-snapshot5.csv`: all five
match digit-exact (case counts 38 / 113 / 55 / 79 / 35).

Three-way disassembly (`cv_build.py`, excerpts beside
this file as `<addr>-{stock,c,rs}.txt`):

1. Stock: fresh Capstone 5.0.7 disassembly of the
   verified plaintext image
   (`unpacked_V310.1.865.10_fota.bin.raw`, base
   0x08122000, the cprobe route) over the ledger record
   size.
2. C: the counting route's own sources
   (`cwork/mj/csrc/*.c`) compiled with the chain recipe
   — gcc 13.2.1 `arm-none-eabi-gcc`, cprobe `CPU_FLAGS`,
   fw-opt `BUILD_EXTRA_FLAGS`, `-Os` (the recorded
   `gcc13@-Os` gate config); `.text.<symbol>` extracted
   with objcopy.
3. Rust: HEAD sources under `src/rust/` compiled with
   the `fw_opt_driver_rs.py` recipe — rustc 1.100.1,
   `--target thumbv7em-none-eabi`, `opt-level=s`,
   `target-cpu=cortex-m4`, codegen-units=1, panic=abort,
   overflow-checks=off. The HEAD Rust source SHA-256s
   equal the JV2 rows' recorded `rs_sha256` for all
   records JV2 measured, so the disassembled objects are
   the counted generation.

Per-case executed counts were then matched against
path walks through the three static disassemblies.
Every class total below multiplies out to the snapshot
row exactly.

## 0x08364062 — RECONCILES (ratio 0.1561)

Payload, all three sides: scan up to 5 bytes at the
pointer argument; return (lowest set bit index +
8 × byte index) & 0xFF, or 0xFF if no bit is set.

Corpus classes (JV2 per-case): 28 cases scan five zero
bytes and return 0xFF; 7 cases find a set bit in byte 0.

All-zero class, per case — stock 377, C 276, RS 41:

- RS 41 = prologue 4 (`push {r7,lr}`, `mov r7,sp`,
  `movs i,#0`, alignment `nop`) + 5 bytes × 7
  (`ldrb`, `cbnz`, `adds`, `uxtb`, `cmp`, `add.w`,
  `bne`) + sentinel 2 (`movs r0,#0xff`, `pop {r7,pc}`).
- C 276 = prologue 3 + 5 bytes × 54 + sentinel 3. Per
  byte: fetch/test 4 (`ldrb`, `uxtb`, `ands #1`,
  `bne`), then a per-bit scan of bits 1–7 at 45
  (7 × (`adds`, `cmp`, `bne`, `lsr`, `lsls`, `bpl`)
  + final `adds`/`cmp`/`bne`-not-taken 3), then
  advance 5.
- Stock 377: stock's own inner loop branches back to
  its `ldrb` at 0x0836406e, so stock re-loads the byte
  on every bit test. The C port is therefore **not**
  inflated by a render artefact — it is already
  cheaper than stock on identical work (276 < 377).

Found-in-byte-0 class, per case — RS 11 = prologue 4 +
`ldrb` + `cbnz` taken + 5 (`rbit`, `clz`, `orr.w`
tz + (i<<3), `uxtb`, `pop`). `rbit`+`clz` computes
`trailing_zeros`, exactly the lowest-set-bit index the
C per-bit loop finds (C 12 when bit 0 is set, 16 at
bit 1, 28 for the later byte-0 positions in the
corpus). Memory behaviour is identical in C and RS:
one volatile `ldrb` per byte, same order, same early
exit (stock re-reads per bit — the ports' single-read
shape is the C baseline's, and the JV2 gate verdict on
this basis was IDENTICAL, 35/35 comparable).

Delta C→RS = 7,848 − 1,225 = 6,623, fully accounted:
on the dominant class, 235 of the 276 C instructions
per case are the per-bit inner scan that `cbnz` +
`rbit`/`clz` replaces with 7-per-byte advance + a
5-instruction found path. No payload skipped, no loop
bound shrunk (both scan all 5 bytes), no dead-code
elimination of live work. **The 84% saving is a real
algorithm-shape win, corroborated.**

## 0x0828ca60 — RECONCILES (ratio 2.5)

The ledger span is 3,120 bytes of neighbouring code
and data, but the entry itself is a tail jump: stock
`b.w 0x828d68c`, and the block there is
`ldr r0,[pc,#0]` (literal 0x0832DD9A) + `bx lr` — a
pure constant loader (fresh disassembly in
`0x0828ca60-stock-tail.txt`; NX-R2 reached the same
conclusion and recorded it clean). Stock executes
3 per case (jump + load + return), all 55 cases.

- C = 2 per case: `ldr r0,[pc]` literal + `bx lr`
  (the section's trailing 4 bytes are the literal
  pool, noted in the excerpt).
- RS = 5 per case: `push {r7,lr}`, `mov r7,sp`,
  `movw`+`movt` (constant 0x0832DD9A), `pop {r7,pc}`.
- Delta +3 per case = frame-pointer tax +2 (the
  3-instruction frame sequence vs `bx lr`) + constant
  synthesis +1 (movw/movt pair vs one literal load).
  55 × (2, 5) = (110, 275). Same payload both sides:
  return the same constant; no memory access, no call.

## 0x08294d14 — RECONCILES (ratio 2.5)

Identical shape: stock `b.w 0x82950e0` →
`ldr r0,[pc,#0]` (literal 0x0832E2A6) + `bx lr` = 3
per case × 79. C = 2, RS = 5, delta +3 with the same
split (frame tax +2, constant synthesis +1).
79 × (2, 5) = (158, 395). Same payload both sides
(NX-R2 clean).

## 0x081d1738 — FINDING, not validated (ratio 3.0)

The arithmetic is exact and trivially explained: the
C body compiles to a single `bx lr` (1 executed per
case × 38 = 38); the Rust body is
`push {r7,lr}`, `mov r7,sp`, `pop {r7,pc}` (3 × 38 =
114). The +2 is pure frame-pointer tax on a 1-instruction
body.

But the counted story is wrong as a comparison of
work. Stock is a `tbb` switch on a0 (fresh disassembly
in `0x081d1738-stock.txt`): for a0 ∈ {0..6, 10, 11}
each arm loads r0 = arm index, r1 = 1 and joins the
shuffle at 0x081d1752 ending in `b.w 0x081d1608` — a
tail call to a real function whose result stock
returns. Both ports `return a0` on every path (NX-R1
F1). Stock's own in-span count is already 7–9 on those
arms (185 total over the corpus vs C 38 / RS 114), and
the callee's work sits outside the record span, so it
is counted in **no** leg. 8 of the 38 corpus cases
carry an a0 in the tail-call set ({0,1,2,3,4,5,6,11}
as they occur in the corpus).

Interaction, stated explicitly: the ports do **less**
real work than stock, while the ratio presents the
Rust port as doing 3× the C port's work. Both numbers
are true counts of two truncated bodies; neither
measures the stock payload. **This record's count does
not reconcile as a payload comparison and the record
is NOT validated by this leg.**

## 0x082131d4 — FINDING, not validated (ratio 2.5056)

Arithmetic: fully reconciled. Corpus = 111 no-match
cases + 2 match-at-entry-0 cases.

No-match, per case — stock 40, C 15, RS 38:

- C 15 = `ldr` literal 1 + `push {r4,lr}` 1 + four
  unrolled probes × 3 (`ldr`, `cmp`, branch) + `pop` 1.
  GCC -Os unrolled the fixed 4-entry scan; there is
  no loop bookkeeping at all.
- RS 38 = prologue 6 (`push {r4,r6,r7,lr}`,
  `add r7,sp,#8`, `movw`+`movt` table base, `movs`
  i-init, `nop`) + 4 iterations × 7 (probe
  `ldr`/`cmp`/`beq` 3 + bookkeeping
  `adds`/`cmp`/`add.w`/`bne` 4) + exit 4
  (`mov r4,r0`, `b`, `mov r0,r4`, `pop`).
- Delta RS−C = +23, exactly: loop bookkeeping +16,
  prologue +4 (frame `add` +1, movw/movt vs literal
  load +1, index init +1, alignment nop +1), exit
  shuffle +3. Probe cost is identical (12 each).
  Stock's own loop costs 40 on this path — the Rust
  loop shape is stock-shaped; it is the C unrolling
  that is unusually cheap. No inflation, no skip, on
  this path.
- Totals: 111 × (15, 38) + 2 × (16, 17) = (1,697,
  4,252). Digit-exact.

Match path, per case — stock 22, C 16, RS 17: stock's
22 includes, as its final instruction, `b.w
0x0820e48e`, the tail call into the clear routine at
0x082665c0 that zeroes the matched 0x18-byte entry
(NX-R1 F16). Both ports make the log call
(`bl ext_08309260`) and return the entry address
**without** the clear.

Interaction, stated explicitly: this record does
**more** counted work in Rust overall (the loop
bookkeeping above) and **less** real work than stock
on the match path, simultaneously. The ratio 2.5056
is an honest count of the two port bodies, but the
bodies are not payload-equivalent to stock, so the
count does not corroborate an equivalent-work
comparison. **This record is NOT validated by this
leg** (the semantic defect itself is NX-R1 F16's;
this leg's contribution is that the count neither
hides it nor excuses it — and that the no-match delta
is pure shape).

## Artefacts

- `accounting.csv` — per-record, per-class accounting
  (the table form of the walks above).
- `<addr>-stock.txt`, `<addr>-c.txt`, `<addr>-rs.txt`
  — the three fresh disassemblies per record;
  `0x0828ca60-stock-tail.txt` and
  `0x08294d14-stock-tail.txt` — the stock tail blocks
  those entries jump to.
- `cv_build.py` — the three-way build/disassembly
  script (chain recipes, as cited in Method);
  `cv_account.py` — the digit-exact recomputation of
  the snapshot totals from the basis artefacts;
  `static-counts.json` — static section sizes/insn
  counts from the same builds. Objects under `build/`
  are scratch and not committed.

Skipped, per ponytail: no re-run of the ae2run counting
route — the basis rows' per-case data plus digit-exact
recomputation and static path walks pin every counted
number without it. Risk the reader must know: executed
counts are emulator numbers on the MZ basis (NU §1
applies verbatim); nothing here is a hardware cycle
claim.
