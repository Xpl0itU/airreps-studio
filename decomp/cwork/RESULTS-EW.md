# RESULTS-EW — S865: the 57 unattempted fragments + EV's cheapest closures (Task EW, 2026-12-18)

Queue: (1) the 57 unattempted records — the DO fragment
census rows that still had no `c_conversion` entry;
(2) Task EV §4's cheapest closures in its order:
0x0821da10 (unc 1), 0x082016fc (unc 2), 0x081e1200
(unc 3), 0x082eea78 (unc 4), 0x082ec3b8 (unc 5, gated
on the candidate-source fix).

All figures are full-chain `verify_ej.py` runs from
this tranche (std + generic 148+96 + bespoke), zero
failures everywhere except where a section says
otherwise. Payload: `adjudication-ew.json` (66 entries:
57 fragments + 5 closures + 4 unit-evidence entries).
The ledger is untouched; the parent merges.

## 0. Headline

- **6 promotions to C-semantic:** 0x082016fc (85/85,
  §2), and five fragment rows that are complete small
  functions in their own right — 0x082954b4, 0x0829597c,
  0x08296218, 0x08296228, 0x082194d8, each 1/1 at its
  own entry and span (§1.1).
- **On merge: S865 = 759 in C / 240 asm / 0
  unattempted** of 999. The unattempted count hits
  zero: every one of the 57 now carries an adjudication
  (6 promoted with the closure, 52 stay with named
  ceilings — §1.2–§1.5).
- **Coverage-partial class best-known uncovered sum:
  3,590 (EV) → 3,587** — 0x082016fc leaves the class
  (−2 best-known), 0x082ec3b8's marginal CQ block is
  recovered (−1).
- No candidate defect was convicted anywhere in EW.
  Every divergence resolved to a harness/extent/data
  class, as in EQ/ES/EV.

## 1. Queue 1 — the 57 unattempted fragments

The 57 are exactly the `fragments-do.json` rows with
no `c_conversion` at tranche start. All 57 are tier
`byte-identical-recompiled` rows inside byte-identical
assembly clusters (cluster_*.S below 0x08300000,
`src/bt/lc/lc_083x.S` above it). Method per the brief:
span-check first; adjudicate the enclosing unit on the
full chain where an honest unit exists (DQ's scanned
spans registered as SPAN overrides in verify_ej.py);
adjudicate at the row's own entry where the row is
itself a complete function; fresh boundary/row decodes
everywhere else.

### 1.1 Promoted — complete functions shredded into other rows (5)

Task DO's enclosing-row method assigned these rows to
preceding veneer/boundary rows; decoded fresh, each is
a complete function at its own address, and each
adjudicates clean at its own entry and ledger span
(std PASS 128/128, generic 148+96 zero failures, 1/1):

| record | shape |
|---|---|
| 0x082954b4 | push {r0, r1, r2, r4, r5, lr} … pop {r4, r5, pc} (26 B) |
| 0x0829597c | push {r0, r1, r2, lr} … ldr pc, [sp], #4 (16 B) |
| 0x08296218 | tail-branch wrapper: literal handle, r2 = 0x40, r1 = 0, b.w 0x0828380c (10 B) |
| 0x08296228 | same wrapper shape, second literal (10 B) |
| 0x082194d8 | 6-byte setter: ldr r3, [pc, #4]; strb r0, [r3, #6]; bx lr, behind a b.w veneer row |

Sources staged at `src/unassigned/func_<addr>__<addr>.c`
with EW proof headers; all pass
`arm-none-eabi-gcc -fsyntax-only` (Cortex-M4/Thumb).

### 1.2 Unit adjudications (4 units, 4 fragments stay)

DQ's named units re-run on the current chain at DQ's
spans (payload carries a unit-evidence entry for each):

- **0x08252600** (for tail fragment 0x0825262c): std
  PASS 128/128, generic 148+96, bespoke 144, zero
  failures, **58/158** — the historical CP/CQ figure
  reproduced exactly. The word-table computed jump
  that made DQ's sim backend refuse the unit is
  rendered since Task DR. Stays coverage-partial
  (state-matrix dispatch bodies); promotion is
  per-unit, so the tail fragment stays with it.
- **0x082504f4** (for 0x082505ac): std INCONCLUSIVE
  (candidate did not return at case 0; 127 completed),
  generic zero failures, 12/18. DQ's mechanism
  reproduces.
- **0x08261abc** (for 0x08261b1c): std INCONCLUSIVE
  with **zero comparable cases** (the original
  completes 0/128 seeded cases at this extent). The
  printed 4/4 block figure is vacuous. DQ reproduces.
- **0x0831841a** (for 0x08318558): std INCONCLUSIVE —
  candidate fault (invalid instruction) at case 0;
  generic case 0 the same. DQ reproduces exactly.

### 1.3 Mid-body unit that FAILs (2 fragments)

0x082184f8 run at its own span (14 B, covering sibling
row 0x08218500 at +8) reproduces DQ exactly: std FAIL
and generic case 0 FAIL, both on r7 (live caller
state; a second push follows at +8). The bytes are
mid-body code inside cluster_08218000.S, not an ABI
entry; both rows stay.

### 1.4 Descent-dead units (8 fragments)

Fresh EW runs of the scanned units die in gen_band
descent with `Unsupported: undecodable at …` at the
**identical addresses** DQ recorded — the unit spans
contain data bytes, so no coherent extent exists:

| fragment | unit | undecodable at |
|---|---|---|
| 0x08315c2e | 0x08315b08 (308) | 0x08315b32 |
| 0x08319d32 | 0x08319af2 (580) | 0x08319afc |
| 0x0831a2be | 0x0831a282 (70) | 0x0831a2a0 |
| 0x0831f040 | 0x0831ee86 (450) | 0x0831ee98 |
| 0x0832121a | 0x083210ea (492) | 0x0832118c |
| 0x08333834 | 0x083326d4 (4452) | 0x08332836 |
| 0x083411fe | 0x083411d0 (52) | 0x083411ea |
| 0x0831c2c4 | (start 0x0831bc3e, interior of DQ's 0x0831bbaa unit) | +4 from the start, fresh decode |

### 1.5 Data fields and mid-body tails (38 fragments)

Fresh EW decodes of every record's preceding boundary
and own bytes (scripted capstone pass, all 38
re-verified this tranche; per-record specifics are in
the payload verdicts):

- **Staggered suffix rows in data fields (14):** the
  0x0830c488 field (0x0830c498, 0x0830c4a0, 0x0830c4ae —
  common end 0x0830c4b6, incoherent register flow), the
  0x08341dfc halfword field (0x08341e0e..0x08341e16 —
  `subs r7, #0x3f` ×11; common end 0x08341e2c),
  0x0830ad1a, 0x083101f6, 0x08322304, 0x08322306,
  0x0832c318, 0x08341b74 (NEON-decode signatures in
  three of the regions). Thirteen of the 57 had no
  Task DQ entry (DP-deferred); all thirteen land in
  this class on fresh decode.
- **Data-pattern boundaries (19):** the preceding
  ledger boundary decodes as data (cmp/asrs/lsls
  r0, r0 patterns, a NEON vrhadd) or the enclosing row
  has no prologue: 0x0830ac14, 0x0830acfa, 0x0830e48c,
  0x0830e848, 0x0830e856, 0x0830f6f0, 0x0830f7a4,
  0x083117ec, 0x083175be, 0x083179e6, 0x083241f8,
  0x0832925a, 0x0832cf10, 0x0832e538, 0x08330a98,
  0x08340384, 0x08340850, 0x083421e4, 0x083421fc.
  Several rows open with a push that the following
  data-pattern insn exposes as a false positive.
- **Mid-body / veneer boundaries (5):** 0x081cad0c
  (flag-consuming tail: `it eq; bxeq lr`, governing
  cmp in the preceding body), 0x08306678 and
  0x08306788 (register-rotation tails; enclosing row
  prologue-free / preceding boundary a b.w veneer),
  0x08320bae (boundary starts `adr`), 0x0832f6c0
  (boundary starts `strb`).

For all 38 the honest statement is the same: the row
is not a function entry — it is table data or a
mid-body tail inside a byte-identical assembly
cluster — so no C-convertible extent exists and the
byte-identical source stands. That is a property of
the census shredding, not unconverted code.

## 2. Queue 2 — EV §4's cheapest closures

- **0x0821da10 (unc 1): stays, 47/52 fresh** (CQ
  best-known 51/52 stands). The shortfall is now
  concretely identified: the CQ replay returns the
  ext_082186b8 allocator handle 0x3000cd50, which sits
  **outside** the specs' seeded scratch arena (the
  1,616 B poke at 0x3000c000 ends at 0x3000c650), so
  its fields read as demand-seeded zeros. An EW HAND
  attempt forming the [H+0x18] chain with the gate
  halfword bit 1 set/clear compared clean (bespoke 12)
  but did not reach the cluster — the governing gate
  is upstream of the allocator result, in the
  valid-object seed fields the CQ translation does
  not replay. Ceiling named in the payload.
- **0x082016fc (unc 2): PROMOTED, 85/85.** EV's
  all-nonzero ext_0820c214 attempt failed because the
  gates are a return-value choreography across three
  sites, not one callee: single-0 sweeps of the probe
  sequence **with trailing ones** (the CQ by_key
  sequences end in a repeating 0, which leaves the
  found-chain — the trailing ones are the difference)
  cover 0x08201cbe (probe at 0x08201cb8 returns 0) and
  0x08201cf4 (nonzero there, 0 at 0x08201ce8); the
  table-loop block 0x08201850 additionally needs the
  loop bound formed — ext_081ff2dc := 1 makes
  r5 = 1 ≠ r4 = 0, so the loop body and its own probe
  call execute. Bespoke 117 compared (32 CQ + 85 HAND
  variants across the two sweeps), zero failures.
  Beats the band-era CQ figure (83/85). HAND builder
  in verify_ej.py (EW section); source staged.
- **0x081e1200 (unc 3): stays, 23/29 fresh** (CQ
  26/29 stands). The uncovered cluster is a
  peripheral-init path that polls bare hardware
  status words in tight loops (`ldr r1, [r3]; cmp
  r1, #0x101; bne` self-loop at 0x081e143c, another
  at 0x081e169a). No callee call exists inside the
  loops to hang a completion model on; the current
  chain has no model that mutates a literal-addressed
  status word mid-loop. Ceiling named.
- **0x082eea78 (unc 4): stays, 37/41 fresh.** The 4
  blocks are count-residue arms of an unrolled clear
  routine; the counts are computed from fields of the
  entry object, not raw registers. A `--mine`
  seed-mining sweep this tranche added 0 cases,
  re-confirming EV's seeded-memory-gate ceiling.
- **0x082ec3b8 (unc 5): stays, 15/19 fresh** — the
  marginal CQ block (0x082ec540) is recovered and the
  figure now equals the band-era CQ figure. The
  unlock was the source fix (§3) plus wiring the
  dumped corpus into `cq-cases/` with the record
  FP-declared. Remaining 4 blocks are the CQ solver's
  own unsteerable-provenance class (non-constant
  addresses / reg-reg compares), per
  adjudication-cq-band4.

## 3. The 0x082ec3b8 candidate-source fix (work tree)

The band-era candidate
`work/decomp/cwork/band4/band-sim/func_082ec3b8__082ec3b8.c`
declared its four shift helpers `static inline`;
GCC emitted `sh_asr` as a clone in orphan section
`.text.sh_asr` (at 0x082ec89c, outside the extracted
blob), tripping the DZ tripwire in cp_recovery's
candidate build. Fix, minimal and in the DZ
discipline: the four helpers (sh_lsl, sh_lsr, sh_asr,
sh_ror) are now
`static inline __attribute__((always_inline))`.
Re-running cp_recovery at the recorded CQ caps
(6/30/200/1400) then reproduces the CQ record
exactly (contributing 1, diff 21 compared, no fail)
and `--dump-cases` emits the corpus now wired into
the fork tree.

## 4. Tooling (verify_ej.py, in place, no new runner)

EW section added: SPAN overrides for the eight DQ
scanned units (§1.2/§1.4); `FP_RECORDS.add(
"0x082ec3b8")` (its dumped spec carries a
stack-window poke at SP0−0x5c); two HAND builders —
`_cases_082016fc` (the two choreography sweeps) and
`_cases_0821da10` (the allocator-chain formation
attempt, kept as the record of the ceiling).
`cq-cases/0x082ec3b8.json` is the one new corpus file.

## 5. Incidents

- One verify batch was killed by a runtime restart
  (SIGTERM) during the 0x082eea78 run and /tmp was
  wiped; the record was re-run standalone (37/41,
  zero failures) and the batch's other eight entries
  were verified present in the payload file before
  composition. No verdict rests on a killed run.
- A staged source for 0x08252600 was written early in
  the tranche from a misread in-flight result and
  **removed before delivery** when the unit's actual
  completed run landed (58/158, §1.2); nothing in
  the payload or the staged set rests on it.

## 6. What remains of the 999

759 C (286 C-byte + 473 C-semantic) / 240 asm /
0 unattempted, plus the 4 labelled out-of-census
C-semantic records. The asm remainder is: the
coverage-partial steering class (best-known
uncovered sum 3,587, its cheapest named closures now
0x0821da10 at best-known 1 — gated on replaying
valid-object seed fields, a harness question, not
steering — then 0x081e1200 at 3, gated on a
bare-poll environment model), the justified stays
(caller-frame fragments, fatal paths, FP-protocol),
the 52 fragment stays of §1 (no C-convertible extent
exists for them — that population is closed, not
pending), and the boot-region remainder tracked
outside this tranche's queue.
