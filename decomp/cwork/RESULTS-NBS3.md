# RESULTS-NBS3 — Programme NB Stage 3: class-D family

**Every instruction count in this report is an EMULATOR
number**: executed-instruction counts under Unicorn (the
ae2run daemon), measured on the MJ counting route
(iu_driver capture wrapper, counting daemon pinned via
AE2RUN_BIN, ratios over the case-key intersection of
the C and RS legs). Instruction counts are not
hardware cycles (RESULTS-MJ §7 applies verbatim).

## §0 Method and the pre-registered keep rule

Stated before any fix was attempted, per the brief:

A fix lands only if (a) the RS instruction count on
the record's proof corpus drops ≥10% vs the
fresh-reproduced baseline, AND (b) the exact-hold
gate passes unchanged (comparable ≥ baseline,
0 failures, full block coverage, tier ≥ baseline),
AND (c) the fix is a source change to that record's
.rs only (no recipe/driver/chain edits — a
recipe-only fix is recorded as a finding for the
recipe owner and the record is left alone).
Class-inherent residuals are left alone with the
evidence stated, per ME/MO precedent. The gate, the
driver and every harness are unmodified.

Daemon: built in this worktree via
`decomp/tools/ae2run/build.sh` (native mode), copied
to the non-canonical scratch pin
`~/workspace/airreps/nb-s3-scratch/ae2run-nbs3`,
sha256
`36e7ce37d9f9c241cf9814cd50636a9a5e297422b61dcd0bea6721d4440a9564`,
md5 `b60b61ae9db3ddc3597253cd809880b7`, hostsig
`c9b9d56074ffdc1d`. The iv4-wt pin was never used.
Cross-validation before gating, verbatim:

```
0x0834615c IDENTICAL [a:35]
```

(fn_diff_test.py, corpus (a), AE2RUN_BIN = the pin
above.) No SIGILL occurred; no rebuild was needed.

Counting runs used a path-patched copy of
`mj_run.py` (daemon pin + output directory only;
adjudication code untouched), since `mj_run.py`
hardcodes the target-iu daemon path. The copy was
deleted after the runs; no committed tool differs
from origin/main.

## §1 Results (emulator numbers)

| record | C insns | RS before | RS after | Δ RS | ratio before → after | gate after | verdict |
|---|---|---|---|---|---|---|---|
| 0x0820f2dc | 2,665 | 5,906 | 3,167 | −46.4% | 2.2161 → 1.1884 | C-semantic, 83 comparable, 0 failures, 5/5 blocks | **keep** |
| 0x081f4838 | 2,082 | 2,394 | — | — | 1.1499 (fresh basis) | baseline: C-semantic, 104 comparable, 0 failures, 3/3 blocks | left alone (§3.2) |
| 0x08210a60 | 2,607 | 5,273 | 2,944 | −44.2% | 2.0226 → 1.1293 | C-semantic, 113 comparable, 0 failures, 6/6 blocks | **keep** |
| 0x082e28c4 | 713 | 1,405 | 879 | −37.4% | 1.9705 → 1.2328 | C-semantic, 28 comparable, 0 failures, 7/7 blocks | **keep** |

Baselines reproduced fresh on this daemon before
any fix: 0x0820f2dc, 0x08210a60 and 0x082e28c4 match
MJ's stored snapshot-3 figures to the digit
(2,665/5,906; 2,607/5,273; 713/1,405). 0x081f4838
does not: on the current tree it measures
2,082/2,394 (ratio 1.1499, RS .text 68 B), i.e. the
JV2 placed-config figure of RESULTS-MZ §5, not the
snapshot-3 -Os figure 4,890 — the standing port's
recipe/config on this tree already yields the
improved number (the run's table-check note is the
known post-IR text-size drift class, 68 B vs the IR
variant's 98 B; verdict, comparable, failures and
blocks all match).

LZ differential tester (fn_diff_test.py, corpus
(a), same pin), on every changed record, verbatim:

```
0x0820f2dc IDENTICAL [a:83]
0x08210a60 IDENTICAL [a:113]
0x082e28c4 IDENTICAL [a:28]
```

## §2 0x0820f2dc — cause class on current evidence

Per-case on the main path: C 32 insns, RS 71 insns
(MJ per-case rows; reproduced in aggregate above).
The +39/case delta decomposes from the disassembly
of both legs (gcc13 -Os C object; rustc opt-level=s
port object, the driver's own recipes):

1. **Volatile out-pointer re-reads: NOT a delta.**
   The hypothesis that GCC keeps the object pointer
   in a register while the port re-reads the cell is
   refuted by the C object: GCC reloads `*a0` before
   every store (`ldr r3, [r4, #0]` ×5, at
   0x32/0x38/0x3e/0x44/0x4c/0x54 in the C leg), exactly
   as the port does (`ldr r3, [r4, #0]` per loop
   iteration). Both legs pay one load per field
   write. The re-reads are faithful and cost-equal.
2. **Method constants: NOT the delta.** C loads one
   literal-pool word (0x08210425) and derives the
   other four constants by single arithmetic deltas
   (subs/sub.w/add.w/subw — 3 insns per store total:
   reload, delta, store). The port materialises
   each constant once with movw/movt while staging
   (comparable cost, paid once, not per store).
3. **The delta is the staged array + indexed loop**
   (the port's own source shape, not the recipe):
   the `[u32; 5]` methods array is built on the
   stack before the loop (≈11 insns: three
   movw/movt pairs, two derived adds, strd/str
   stores, plus a 24-byte frame), and the loop body
   executes 7 insns per entry (reload obj, load
   staged value, add offset, increment, compare,
   store, branch) ×5 = 35, against the C's
   3 insns ×5 = 15 unrolled stores. Loop+staging
   ≈ +31; wider frame-pointer prologue/epilogue
   and the r8 save for the array frame ≈ +5;
   assert-call argument materialisation ≈ +3.
   Total ≈ +39. ✓

**Class verdict:** IU's class-D attribution is
**refuted for the current source** in its
fixed-address-rematerialisation part: no fixed
address is re-derived inside any loop (LLVM keeps
the out-pointer in r4; the table constants are
materialised once). What remains of IU's class D
is its second named component — "stage record
fields through extra mov/str steps" — which IU
classed (a) rustc codegen style. On this record
that staging is not a rustc inevitability: it is
the port source's array+loop shape, and writing
the stores in the C's sequential shape removes it.
Cause class, restated: **source-shape staging
(port defect class, ME/MO-fixable), not class D
rematerialisation and not a recipe defect.**

Fix (source only, behaviour-preserving): the five
table stores written as sequential statements in
the C's order, each preceded by its own volatile
re-read of the out-pointer cell — the re-reads are
kept, they are the C's semantics. RS 5,906 → 3,167
(−46.4%), ratio 1.1884, gate exact (table above),
LZ IDENTICAL [a:83]. **Keep.** Residual 1.1884 is
the frame-pointer prologue plus movw/movt-per-
constant vs the C's pool-load-plus-delta chain:
class-inherent, left alone.

## §3 Secondary records

### §3.1 0x08210a60 — unrolled probes (keep)

Disassembly: GCC unrolls the C's fixed-trip scan
into four sequential load/compare probes
(~2–3 insns per probe). The port's loop was
already strength-reduced by LLVM to a running
pointer (r6 += 0xAC), so class-D rematerialisation
is likewise absent here; the cost is the loop
form itself: per probe the counter arithmetic
(`mvn`/`cmn` pair encoding the 4-trip bound),
pointer bump, compare and branch ≈ 7 insns, plus
a prologue materialising both assert constants
and the table base as three movw/movt pairs
(6 insns) vs the C's two pool loads. Fix: the
four probes unrolled to the C's sequential shape
(the MO 0x082131d4 repair, same class), offsets
as compile-time constants. RS 5,273 → 2,944
(−44.2%), ratio 1.1293, gate exact, LZ IDENTICAL
[a:113]. **Keep.** (.text grows 98 → 182 B: the
unrolled match blocks; the keep rule gates on
instruction count and exact hold, both pass.)

### §3.2 0x081f4838 — left alone (class D refuted
on current source; residual inherent)

Fresh basis (§1): ratio 1.1499 already, RS 2,394
vs C 2,082 = +3.0 insns/case. Disassembly shows
why, and why no source fix exists: LLVM already
performs the F2 hoist — the default block address
0x142312A4 sits in r4 for the whole body and the
cell is accessed as `[r4, #12]`. The +3/case is
(1) three movw/movt pairs materialising the two
assert constants and the block base (5–6 insns,
once) vs the C's four literal-pool loads, and
(2) the frame-pointer prologue (`push {r4,r6,r7,
lr}` + `add r7, sp`) vs the C's `push {r3, lr}`.
Both are the class-C materialisation/frame taxes,
not a loop and not a re-derivation: the body has
no loop. A ≥10% cut would need −2.3 insns/case
from a 23-insn body whose every access is already
register-based. No fix attempted; record left
byte-identical, per the pre-registered rule (c)
analogue — the only remaining levers are recipe
levers (literal-pool materialisation, frame
pointers), which are the recipe owner's, recorded
here as that finding.

### §3.3 0x082e28c4 — unrolled slots (keep)

Disassembly: the C is straight-line — three
in-line slot blocks, each load/cbz/call/store with
the base held in r4. The port's loop recomputes
the slot address per iteration (`ldr r0, [r4,
r5]` with r5 stepping 0/4/8), pays adds/branch per
slot, a per-iteration fourth-argument select, and
a wide prologue (`stmdb sp!, {r8, r9, sl}` to hold
the loop state) — ≈50 insns/case vs the C's ≈25.
No fixed address appears in this record at all;
its IU class-D membership does not survive the
current disassembly either — the cause is the
loop form over a fixed trip count of three. Fix:
unrolled to the C's straight-line shape, slot
order, arguments and clear-after-call order
unchanged. RS 1,405 → 879 (−37.4%), ratio
1.2328, gate exact, LZ IDENTICAL [a:28]. **Keep.**

## §4 Bug hunt and divergence list

The four ports were read against their C
counterparts and immediate callees.

**Deliberate-divergence list: EMPTY.** No
behaviour-changing fix is proposed for any of the
four records; nothing is held out, because nothing
met the demonstrated-bug bar.

Findings that are quirks, not proven bugs (both
legs share them; the ports are faithful):

- 0x0820f2dc: a null out-pointer runs the
  assert-style callee and then still stores through
  address 0, and a failed allocation still writes
  the byte/table fields through the re-read null
  pointer. The C text does exactly the same
  (unconditional volatile store after the assert
  call; field writes unconditional), and the gate
  corpus's null-out-pointer case (case 20000)
  passes identically on both legs. Whether the
  stock assert callee returns in that state is a
  stock-behaviour question, not a port/C divergence;
  no input shows either candidate wrong against
  stock (LZ corpus (a) is IDENTICAL on all three
  legs' comparable cases for the unchanged record
  set, and this record's fix does not touch the
  path).
- 0x081f4838: the cell is re-read after the clear
  callee because the callee may replace it — C and
  port agree; intentional.
- 0x08210a60 / 0x082e28c4: argument, order and
  clear-timing details checked line by line against
  the C (match-path `off + 4` argument and
  flag-before/key-after clear order; third-slot
  return rule and zero fourth argument for slots
  2–3). All agree.

## §5 Payload

Three modified ports, all keeps under §0's rule:

- `decomp/src/rust/alloc_and_init_object__0820f2dc.rs`
- `decomp/src/rust/find_table_entry__08210a60.rs`
- `decomp/src/rust/drain_callbacks__082e28c4.rs`

`init_record_ffff_fields__081f4838.rs` is
byte-identical to origin/main. No recipe, driver,
harness or gate file is modified. Emulator-only;
nothing flashed, no packages, no placement work.

## §6 Addendum (2026-12-29, Task NK): the 0x08210a60 keep is unshipped

`find_table_entry__08210a60` is a PLACED record in .CUSTOM v5
(manifest `rustPorts`, 88 B span). The §1 keep changed its shipped
source after the v5 build, which broke the CI rebuild witness: the
tree no longer reproduced the committed package (NJ pre-flight
finding). Task NK reverted the source to its JV2-era (shipped)
content, so the tree again builds the committed v5 byte-exact.

The measurement stands and is NOT deleted: RS 5,273 → 2,944,
ratio 2.0226 → 1.1293 (−44.2%), exact-hold, LZ IDENTICAL — a
measured-but-unshipped optimisation. It rides the next package
build (JV3) instead, together with a republish decision. The other
two §1 keeps (0x0820f2dc, 0x082e28c4) are not placed records; their
sources are untouched by this reconciliation.
