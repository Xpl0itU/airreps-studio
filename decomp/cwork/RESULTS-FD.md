# RESULTS-FD — Task FD: the coverage-partial tail FC left,
closed by per-block hand formation

All work in `verify_ej.py` in place; no new runner. Every
figure below is a fresh full-chain run from this tranche
(std PASS, gen + gen2 generic corpora, bespoke corpus)
with zero failures. No candidate defect was found
anywhere in FD: every chased gate resolved into a formed
state the earlier corpora never produced. Payload:
`adjudication-fd.json` (6 entries, all promotions). The
ledger was not touched.

## 1. Outcome: all six queue records promoted

| record | FC fresh | FD result | bespoke |
|---|---|---|---|
| 0x082cd9a0 | 41/62 | **62/62 PROMOTED** | 20 |
| 0x0824ff04 | 55/124 | **124/124 PROMOTED** | 69 |
| 0x0826d85c | 26/76 | **76/76 PROMOTED** | 25 |
| 0x08289610 | 18/90 | **90/90 PROMOTED** | 25 |
| 0x0823e4c0 | 7/84 | **84/84 PROMOTED** | 43 |
| 0x081e8c34 | 14/99 | **99/99 PROMOTED** | 22 |

## 2. Per-record closures

- **0x082cd9a0** (closed in FD's first segment): the
  0x41 table walk's callee-formed records, via
  per-occurrence models for ext_082d05f8 / ext_082d17e0
  — the unlock FC named.
- **0x0824ff04**: the 17-arm TBH opcode dispatcher
  closed by 23 FD HAND cases (`_cases_0824ff04_fd`) on
  top of FC's builders: per-arm callee-return
  choreography, the opcode-2 halfword code dispatch,
  the opcode-6 key dispatch (pool keys 0xf8122003 / +2 /
  0xf8112000), opcode 7 with entry r2 == pool key
  0xf8210002, and opcode 16's ext_08255704 stack
  out-params.
- **0x0826d85c**: a circular cell-list state-machine
  walk rooted at [[0x142416fc]+0x24]. Globals poked
  (root, flag bytes, counter halfwords, cursor-compare
  pointer); ext_08297288 returns 0; ext_0826b9e4 returns
  the halfword-counter pointer; ext_08281eba modelled
  as the unlink write at its call site; the node
  callback [node+8] formed at 0x0f000001 under a new
  per-record registration
  `vdz.INDIRECT_CALL["0x0826d85c"] = 0x0F000000`
  (mechanism-checked FB model, per-record keyed); the
  wrap-log block formed with node pointer 0xffffffed.
- **0x08289610**: an AT-response parser. The 17-entry
  flash keyword table at 0x0832d580 (index 16 is
  unreachable — the scan stops there on the type-0x14
  unknown arm); separators via the 0x24000001 mask;
  ext_08289596 modelled as a register-relative frame
  write at [sp+0xc] whose return (the field count)
  bounds the +CHLD/+CIND/+BIND walks. Generic corpora
  compared 79+66 — the record's long-standing recorded
  behaviour (since Task ES), not an FD regression. One
  full-chain attempt died in the record's known
  intermittent Unicorn segfault (exit 139, the Task ES
  incident class); the verdict rests on the completed
  re-run only.
- **0x0823e4c0**: a record-apply routine. The
  0x20-byte record at [sp+0xa8] formed with a
  register-relative write on ext_08225ed0 (offset -4
  from its r0) and the count through ext_081e2a78's r2
  out-pointer; the record's fields gate the whole body
  and its type byte dispatches the arms. The [sp+0x7b]
  TBB suffix byte is formed through ext_081e63e0's
  output buffer (r5 is zeroed at 0x0823e5b0, so the
  byte cannot come from the fetch return); the
  second phase (opened by ext_0823dff0 returning 0)
  includes the 0xa4-seeded 14-byte checksum arm and the
  ext_0830a200 commit block.
- **0x081e8c34**: a global-state table builder over
  the struct at 0x14230368. Globals, the ext_081e62b0
  context and the ext_081e6234 allocation chain formed;
  item fields live on the context object ([item+0xc]
  size gate, [item+0x18] fill count, [item+8] field
  count); the per-field classification loop reads the
  record ext_081e8568 writes at [sp+0x24] — called
  twice per field on the joined arms, so its class
  specs are issued in pairs. One correction to the FC
  §3 picture: the second array base is [r5+8] of the
  same struct (the cf6 pool load resolves to the same
  literal), not a second global.

## 3. Regression spot-check (ES sweep discipline)

FD added one new harness registration
(`INDIRECT_CALL["0x0826d85c"]`). Re-ran the full chain
for FC's record 0x0826d180 (the other INDIRECT_CALL
consumer): **94/95, zero failures, only the proven-dead
block 0x0826d5e6 uncovered** — identical to FC's
verdict. The registration is per-record keyed; no other
record's chain was touched.

## 4. Queue item 4: discrepancy check on FC §4's tail

FC §4 lists a "small-figure tail" (0x08364ea8 14,
0x082c648c 11, 0x082f59d4 10, 0x08306904 9). Those
figures are stale: EZ/EZ2 had already promoted all four
before FC ran — 0x08306904 39/39 (adjudication-ez.json),
0x08364ea8 32/32, 0x082c648c 66/66, 0x082f59d4 70/70
(adjudication-ez2.json). FD did not re-adjudicate them.
The only remaining named member of the class is
0x08248a44 (35, the case-39 saved-LR ceiling — not
steering; left in place per the standing instruction).

## 5. Port-closing statement (updated from RESULTS-FC §4)

On parent merge of `adjudication-fd.json`:

- **S865: 822 in C / 177 asm of 999** (was 816 / 183 at
  FC close): FD +6 promotions (0x082cd9a0, 0x0824ff04,
  0x0826d85c, 0x08289610, 0x0823e4c0, 0x081e8c34), all
  at full coverage with zero failures; none needed the
  dead-arm gate.
- The coverage-partial class's best-known uncovered sum
  moves **926 → 35** (−891), itemised: 0x082cd9a0
  21 → 0 (−21), 0x0824ff04 69 → 0 (−69), 0x0826d85c
  50 → 0 (−50), 0x08289610 72 → 0 (−72), 0x0823e4c0
  77 → 0 (−77), 0x081e8c34 85 → 0 (−85) — plus the
  §4 correction: FC §4's tail figures for 0x08364ea8
  (14), 0x082c648c (11), 0x082f59d4 (10) and 0x08306904
  (9) were already 0 since EZ/EZ2 (−44 against the
  FC-stated composition). The class's sole remaining
  member is 0x08248a44 (35, the case-39 saved-LR
  ceiling).
- What remains of the asm population is unchanged in
  kind apart from the above: EW's justified stays, the
  38 closed no-extent fragment rows, and the small held
  populations (boot-region remainder, hook-containing
  and Task U holds). No proven-dead blocks remain in
  the asm population.

## 6. Files

- Model code, in place: `decomp/cwork/tools/verify_ej.py`
  (FD HAND builders `_cases_0824ff04_fd`,
  `_cases_0826d85c`, `_cases_08289610`,
  `_cases_0823e4c0`, `_cases_081e8c34`, the 0x082cd9a0
  builder from FD's first segment, and the
  `vdz.INDIRECT_CALL["0x0826d85c"]` registration). No
  other runner touched; `decomp/ledger.json` untouched.
- Staged sources: `decomp/src/unassigned/
  func_082cd9a0__082cd9a0.c`,
  `func_0824ff04__0824ff04.c`,
  `func_0826d85c__0826d85c.c`,
  `func_08289610__08289610.c`,
  `func_0823e4c0__0823e4c0.c`,
  `func_081e8c34__081e8c34.c` — each with an EJ-style
  proof header and `arm-none-eabi-gcc -fsyntax-only`
  clean.
- Payload: `decomp/cwork/adjudication-fd.json` (6
  entries, composed verdicts, `source` on each).
  Mirrored with this file to
  `~/workspace/airreps/work/decomp/cwork/`.
