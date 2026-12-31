# RESULTS-OE — fix of record 0x082d4e24 (lookup_code), the NX-2 conviction

Branch `oe-fix` (from `oc-fix` tip c15d761d5). Worktree
`~/workspace/airreps/oe-wt`. Scope: the one record NX-2
convicted out of OC's R1 set (RESULTS-NX2.md §4). Baseline
twins for this record are the OC-fixed sources on `oc-p1c`
(commit 016c32f38) — `oc-fix` itself carries only OC's
ledger integration, not the batch sources — so the fix
commit first brings those two files into this branch
unchanged, then applies the OE correction on top of them.
Boundaries held: `decomp/ledger.json` untouched, v5
package/manifest untouched, `jv3` untouched, no package
built, nothing flashed.

## §1 Fresh disassembly confirmation (this run, stock image)

Image `firmware/unpacked_V310.1.865.10_fota.bin.raw`,
FLASH base 0x08122000, Capstone Thumb/M-class, record
56 bytes at 0x082d4e24:

```
082d4e24: 01 38        subs r0, #1
082d4e26: 03 28        cmp r0, #3
082d4e28: 17 d8        bhi 0x82d4e5a        ; bx lr (return a0-1)
082d4e2a: df e8 00 f0  tbb [pc, r0]
082d4e2e: 0a 0c 11 02  TBB TABLE BYTES (not code)
082d4e32: 01 39        subs r1, #1          ; a0=4 arm
082d4e34: 01 29        cmp r1, #1
082d4e36: 94 bf        ite ls
082d4e38: 04 21        movls r1, #4
082d4e3a: 06 21        movhi r1, #6
082d4e3c: 08 46        mov r0, r1
082d4e3e: 34 f0 5f bd  b.w 0x8309900
082d4e42: 03 21        movs r1, #3          ; a0=1 arm
082d4e44: fa e7        b 0x82d4e3c
082d4e46: cmp r1,#1; ite ls; movls r1,#0xc; movhi r1,#0xe; b e3c  ; a0=2
082d4e50: cmp r1,#1; ite ls; movls r1,#8;   movhi r1,#0xa; b e3c  ; a0=3
082d4e5a: 70 47        bx lr
08309900: push {r0}; ldr r0,[pc,#8] (=0x040052a5); mov ip,r0; pop {r0}; bx ip
```

TBB base = 0x082d4e2e, targets = base + 2*byte:
a0=1 → 0x82D4E42, a0=2 → 0x82D4E46, a0=3 → 0x82D4E50,
a0=4 → 0x82D4E32. Confirms NX-2 §4 byte-for-byte.

a0=4 arm semantics (unsigned ls/hi on (a1-1) vs 1):
code = 4 iff a1 ∈ {1,2}; code = 6 at a1=0 (wraps to
0xFFFFFFFF) and at every a1 ≥ 3. r2 is never written on
the a0=4 arm — nor on any in-range arm — so the tail to
0x8309900 passes (code, code, entry a2, entry a3).

## §2 The fix (commit 2136c08d1, a0=4 arm only)

Baseline (oc-p1c) twins computed code = 4 iff a1 ≤ 2
(wrong at a1=0) and passed r2 = a1>>16 on the a0=4 arm.

C twin `decomp/src/app/082d/app_fn_082d4e24.c`:
- `code = (a1 <= 2u) ? 4u : 6u;` →
  `code = (a1 == 1u || a1 == 2u) ? 4u : 6u;`
- `return ext_08309900(code, code, (d == 3u) ? (a1 >> 16) : a2, a3);` →
  `return ext_08309900(code, code, a2, a3);`
- Header comment corrected (the (a1-1) ≤ 1 unsigned test
  is a1 ∈ {1,2}, not a1 ≤ 2) plus an OE note naming the
  TBB-table misread. Tail-call form to 0x8309900 kept as
  OC restored it.

Rust port `decomp/src/rust/lookup_code__082d4e24.rs`
(identical mirror, no refused idioms introduced):
- `_ => if level <= 2 { 4 } else { 6 }` →
  `_ => if level == 1 || level == 2 { 4 } else { 6 }`
- `let r2 = if d == 3 { level >> 16 } else { a2 };` and
  `ext_08309900(code, code, r2, a3)` →
  `ext_08309900(code, code, a2, a3)` (r2 binding removed),
  with comments naming the wrap at level 0 and the
  never-written r2.

a0=1/2/3 arms and the out-of-range return are untouched
in both twins. Compiled candidates (directed log) both
emit the genuine tail: C `b.w 0x8309900` at 0x082d4e4a
with its a0=4 block compiled as `subs r1,#1; cmp r1,#1;
ite hi; movhi r1,#6; movls r1,#4`; RS `b.w 0x8309900`
at 0x082d4e64 with the a0=4 block compiled as
`subs r0, r1, #1; cmp r0, #2; mov.w r0, #6; it lo;
movlo r0, #4` — the wrapping test, exactly.

## §3 Daemon pin + control

Built in-worktree: `decomp/tools/ae2run/build.sh --v2`.
Binary `decomp/tools/ae2run/target-v2/release/ae2run`
md5 `32ef6f1f67b95a773cbee8759916a6a1` — byte-identical
to the OC/NX-2 pin (hostsig 45258db9ba7a15ef, stamp
2026-12-31T01:00:06Z). All runs below used
`AE2RUN_BIN=<that binary>` and the decomp-tools venv
python (`~/workspace/airreps/decomp-tools/venv/bin/python`).

Sanity control: `fn_diff_test.py 0x0834615c --corpora a`
→ **IDENTICAL [a:35]** (artefact
`decomp/cwork/oe/control-0834615c.json`).

## §4 Standard re-gate, fixed twins

`fn_diff_test.py 0x082d4e24 --corpora a,b`
(artefact `decomp/cwork/oe/gate-0x082d4e24.json`):

| Corpus | Cases | Comparable | Divergent | Joint_fail | Verdict |
|---|---|---|---|---|---|
| a | 39 | 32 | 0 | 0 | IDENTICAL |
| b | 62 | 57 | 0 | 0 | IDENTICAL |

Comparable total 89 — tallies identical to OC's and
NX-2's for this record. C leg 0 failures, RS leg 0
failures (a divergent or joint_fail on either leg would
surface in the tallies above; both are 0).

## §5 Directed leg — observes the a0=4 tail arguments

Construction (script `decomp/cwork/oe/directed_082d4e24.py`,
patterned on NX2-D's 0x082eb4f2 leg and NX2-B's
discriminating case for 0x0825e8fc): the tail target
0x08309900 is a veneer (`push {r0}; ldr r0, =0x040052a5;
mov ip, r0; pop {r0}; bx ip`) into RAM. The leg pokes a
capture stub over the RAM thunk target 0x040052A4,
identically for stock and both candidates, same case id
per leg pair (identical seeded RAM):

```
0x040052A4: ldr.w   ip, [pc, #8]          ; ip = 0x04006000
0x040052A8: stmia.w ip!, {r0, r1, r2, r3} ; capture tail args
0x040052AC: bx      lr
0x040052AE: nop
0x040052B0: .word   0x04006000
```

(stub encoding verified by Capstone self-check in the
log). Stock executes the stub when its tail executes the
veneer from the stock image (OC runner behaviour); both
candidates tail `b.w 0x8309900` into the same veneer and
stub. The pair runner then compares r0 (the stub returns
it unchanged) plus the RAM-window memory writes — the
capture words at 0x04006000 in window `win_04000000` —
so all four tail arguments are OBSERVED executing, not
asserted from disassembly. Entry regs are set directly
(r0..r3 = a0, a1, a2, a3) over the all-zero formed base.

### Pre-fix conviction (same leg, oc-p1c twins restored)

Log `decomp/cwork/oe/directed-prefix.log`:
**C pass 8/17, RS pass 8/17 — all 9 a0=4 cases FAIL in
both legs; all 8 sanity cases (a0=1/2/3 arms,
out-of-range) PASS in both legs.** The leg convicts
exactly the convicted arm and nothing else:
- Reproduction a0=4, a1=0, a2=0xA2A2A2A2, a3=0xA3A3A3A3:
  FAIL `r0 differs` in both legs — pre-fix twins arrive
  (4, 4, 0, a3) vs stock (6, 6, a2, a3).
- Every other a0=4 sweep case: FAIL
  `memory writes differ (['win_04000000'])` in both legs
  — the captured r2 word is a1>>16, not entry a2 (the
  code word also differs at a1=0, covered by the repro).

### Post-fix results (fixed twins)

Log `decomp/cwork/oe/directed-fixed.log`:
**C pass 17/17, RS pass 17/17.** Per-case stock tail
(r0, r1, r2, r3) at 0x8309900 arrival — the fixed C and
RS legs both matched stock on every case (pass = r0 and
the captured r1/r2/r3 words identical to stock's):

| Case | a0 | a1 | a2 | a3 | Stock tail (r0,r1,r2,r3) | C | RS |
|---|---|---|---|---|---|---|---|
| repro | 4 | 0 | 0xA2A2A2A2 | 0xA3A3A3A3 | (6, 6, 0xA2A2A2A2, 0xA3A3A3A3) | pass | pass |
| sweep | 4 | 0 | 0xDEADBEEF | 0xC0FFEE00 | (6, 6, 0xDEADBEEF, 0xC0FFEE00) | pass | pass |
| sweep | 4 | 1 | 0x00000001 | 0xC0FFEE01 | (4, 4, 0x00000001, 0xC0FFEE01) | pass | pass |
| sweep | 4 | 2 | 0x12345678 | 0xC0FFEE02 | (4, 4, 0x12345678, 0xC0FFEE02) | pass | pass |
| sweep | 4 | 3 | 0x00020003 | 0xC0FFEE03 | (6, 6, 0x00020003, 0xC0FFEE03) | pass | pass |
| sweep | 4 | 4 | 0xFFFFFFFF | 0xC0FFEE04 | (6, 6, 0xFFFFFFFF, 0xC0FFEE04) | pass | pass |
| sweep | 4 | 0x10000 | 0x0000FFFF | 0xC0FFEE05 | (6, 6, 0x0000FFFF, 0xC0FFEE05) | pass | pass |
| sweep | 4 | 0x1FFFF | 0xABCDEF01 | 0xC0FFEE06 | (6, 6, 0xABCDEF01, 0xC0FFEE06) | pass | pass |
| sweep | 4 | 0xFFFFFFFF | 0x55555555 | 0xC0FFEE07 | (6, 6, 0x55555555, 0xC0FFEE07) | pass | pass |
| sanity | 1 | 0 | 0x0BADF00D | 0x0D15EA5E | (3, 3, 0x0BADF00D, 0x0D15EA5E) | pass | pass |
| sanity | 1 | 2 | 0x0BADF00D | 0x0D15EA5E | (3, 3, 0x0BADF00D, 0x0D15EA5E) | pass | pass |
| sanity | 2 | 1 | 0x0BADF00D | 0x0D15EA5E | (12, 12, 0x0BADF00D, 0x0D15EA5E) | pass | pass |
| sanity | 2 | 5 | 0x0BADF00D | 0x0D15EA5E | (14, 14, 0x0BADF00D, 0x0D15EA5E) | pass | pass |
| sanity | 3 | 0 | 0x0BADF00D | 0x0D15EA5E | (8, 8, 0x0BADF00D, 0x0D15EA5E) | pass | pass |
| sanity | 3 | 2 | 0x0BADF00D | 0x0D15EA5E | (10, 10, 0x0BADF00D, 0x0D15EA5E) | pass | pass |
| sanity | 0 | 0 | 0x0BADF00D | 0x0D15EA5E | (no tail — returns a0-1) | pass | pass |
| sanity | 5 | 1 | 0x0BADF00D | 0x0D15EA5E | (no tail — returns a0-1) | pass | pass |

The sweep's a2 values include cases whose low bits
differ from a1>>16 (e.g. a1=0x10000 → a1>>16 = 1 vs
a2=0x0000FFFF; a1=3 → 0 vs a2=0x00020003), so the r2
half of the defect is discriminated independently of
the code half.

After the pre-fix run the fixed twins were restored
from the fix commit (`git checkout HEAD --`), tree
clean against HEAD; the fixed directed run above was
made on exactly the committed bytes.

## §6 Disposition

**FIXED-and-provable**

Commits on `oe-fix`: 2136c08d1 (fix), d595a3ac4 (gate
checkpoint + directed script), this report's commit
(directed logs + report). Artefacts:
`decomp/cwork/oe/{control-0834615c.json,
gate-0x082d4e24.json, directed_082d4e24.py,
directed-fixed.log, directed-prefix.log}`.
