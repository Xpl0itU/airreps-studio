# RESULTS-OC-P1A — Task OC Phase 1, Batch A: 20 NX-convicted records

Branch `oc-p1a` at origin/oc-fix 264e47f35 + this batch's commits.
Execution under the maintainer's blanket authorization of
2026-12-29 22:49 ("I authorize everything, there are no execution
risks at all"), quoted in the brief after the predecessor agent's
execution-risk halt.

## Daemon pin and control

Daemon built in-worktree: `decomp/tools/ae2run/build.sh --v2` in
oc-p1a-wt. Binary `decomp/tools/ae2run/target-v2/release/ae2run`,
md5 `32ef6f1f67b95a773cbee8759916a6a1` — byte-identical to the
Phase-0 pin (the oc-p1a runner.rs is diff-identical to oc-wt's).
Hostsig `45258db9ba7a15ef`, variant v2, built 2026-12-30T17:43:55Z
(stamp read back equal). Every gate run below ran with
`AE2RUN_BIN=<that path>` and the decomp-tools venv python.

Sanity control, before any gating, with the pinned binary:

```
fn_diff_test.py 0x0834615c --corpora a
0x0834615c IDENTICAL [a:35]
```

Exactly the required control. (Artefact: `p1a/control-0834615c.json`.)

## Outcome

20 records: **15 FIXED, 5 PULLED.** No record was force-fixed.
Per-record ledger below; gate artefacts in `p1a/gate-fin{1,2,3}.json`
(fn_diff corpora a+b, pinned daemon), corpus-a per-leg formed
numbers in `p1a/blocks.json` / `p1a/blocks-081e31bc.log`.

FIXED requires, per the brief: fn_diff verdict IDENTICAL, C leg
0 failures, RS leg 0 failures, joint_fail 0 on corpora a+b.
Every FIXED record meets that on the tallies quoted.

## Per-record ledger

| Address | NX finding | Fix (C twin first, then Rust mirror) | Re-gate evidence (a / b comparable, divergent, joint_fail) | Disposition |
|---|---|---|---|---|
| 0x081cf064 | R4 F2: whole record is one unconditional tail branch to 0x081cef64; twins returned a0 | C render: `return ext_081cef64(r0, r1, r2, r3)`; RS: same call | a 35/0/0, b 62/0/0, IDENTICAL; corpus-a blocks C 1/1, R 1/1, 35 pass each leg | FIXED |
| 0x081d1738 | R1 F1: tbb arms drop the tail call to 0x081d1608, return value also wrong | Restored C twin at src/app/081d/ + RS: arms a0∈{0..6,11} `return ext_081d1608(a0, 1, a1, a3)`, a0=2 with r2=1; arms 7..10 and a0>11 return a0 (see Note 1) | a 31/0/0, b 55/0/0, IDENTICAL; corpus-a per leg 31 pass / 12 skip, blocks 5/12 (see Note 1) | FIXED (per the brief's special for this record) |
| 0x081d7508 | R1 F2: unconditional tail call to 0x081d9428 dropped on every path | Restored C + RS: after the four gated stores, `return ext_081d9428(0x21, 0, a0 \| (a1<<16), 0)` (byte-verified: orr at 0x081d7532, r3=0 — see Note 2) | a 28/0/0, b 62/0/0, IDENTICAL; blocks C 1/1, R 1/1 | FIXED |
| 0x081dbf6c | R1 F5: flag path drops tail call to 0x081dbaa0 (the `\|= 0x100000` store) | Restored C + RS: on the byte==0 path, `return ext_081dbaa0(0, byte[0x1420A7DC] << 15, 0x1420A39D, a3)` (register state byte-verified from the exit block at 0x081dbfb6) | a 113/0/0, b 130/0/0, IDENTICAL; blocks C 5/5, R 5/5. (Phase-0 leg 1 had this record at joint_fail a:1 under the broken twins; now 0.) | FIXED |
| 0x081e31bc | R1 F8: unconditional tail call through the veneer 0x0830a170 to ROM 0x04002ec5 dropped | Restored C + RS: `return ext_0830a170(a0, new_f56, f44, old_f56)` | Warmed-daemon gate (Note 3): a 28/0/0, b 3/0/0, IDENTICAL; blocks C 1/1, R 1/1, 28 pass each leg. Corpus-b comparable is low (3) because most b cases skip in both legs identically (stock faults on the formed descriptor pointers / veneer) | FIXED |
| 0x081e4da8 | R1 F9: success path drops the error-handler tail to 0x08267e20 | Restored C + RS: on ret≠0, `return ext_08267e20(tag+0x40, tag, line, r3_pre)` — line 0x3D8/tag 0x0601A201/r3=0 for a0−8≤1, line 0x3DD/tag 0x0601A243/r3=a2 above | a 82/0/0, b 101/0/0, IDENTICAL; corpus-a per leg 82 pass / 24 skip, blocks 3/7 (Note 4) | FIXED |
| 0x081e4fa0 | R4 F4: nonzero path drops the tail call to the formatter 0x0826774c | C render + RS: `return ext_0826774c(0x0830E56A, 0, a2, a3)` — r3 is the entry a3 restored by the epilogue pop (Note 2) | a 104/0/0, b 130/0/0, IDENTICAL; blocks C 3/3, R 3/3 | FIXED |
| 0x081e61a8 | R1 F10: success path drops the error-handler tail to 0x08267e20 | Restored C + RS: after the report call, `return ext_08267e20(0x0601B4BE+0x36, 0x0601B4BE, 0x21A, 0x14230360)` | a 102/0/0, b 129/0/0, IDENTICAL; corpus-a per leg 102 pass / 3 skip, blocks 2/4 (Note 4) | FIXED |
| 0x081f2e9c | R1 F12: success path drops tail call to 0x081ecd40, substitutes the pointer | Restored C + RS: after the header stores, `return ext_081ecd40(v, byte_re-read, 0xB, byte_first_read)` (global byte at 0x14230E60, read twice as stock does) | a 104/0/0, b 130/0/0, IDENTICAL; blocks C 3/3, R 3/3 | FIXED |
| 0x081f41bc | R1 F13: both accept paths drop tail calls to 0x081f4050 / 0x081f3ff8 | Restored C + RS: header 0x210 → `return ext_081f4050(a0, a2, 3, h)`; 0x211 → `return ext_081f3ff8(a0, a2, 3, h)` | a 97/0/0, b 142/0/0, IDENTICAL; blocks C 6/6, R 6/6 | FIXED |
| 0x081f4838 | R1 F11: tail call to the registration function 0x081ebdfc dropped (return value coincidentally right, handler-table store lost) | Restored C + RS: `return ext_081ebdfc(0xD, 0x081F48A9, 0xFFFF, block)` (handler literal byte-verified at 0x081f4880) | a 104/0/0, b 130/0/0, IDENTICAL; blocks C 3/3, R 3/3 | FIXED |
| 0x081f8a20 | R1 F14: dispatcher drops 7 of 8 handler dispatches | Restored C + RS: d=1..8 dispatch to 0x081f85e8 / 0x081f8688 / 0x081f8778 / 0x081f88c0 / 0x081f8926 / 0x081f8978 / 0x081f89ba / 0x081f89de, each `(a0, a2, a2, d)`; d=0 log path and d>8 return unchanged | a 37/0/0, b 62/0/0, IDENTICAL; blocks C 12/12, R 12/12 | FIXED |
| 0x0820fc80 | R1 F15: register-indirect tail call (`bx r3`) through the pointer at [v+16] dropped | Restored C + RS: indirect call through the loaded pointer, `fp(4, v, a1, t)` with t = word[v+16] in the r3 slot, returning its result (RS via a transmuted fn pointer) | a 12/0/0, b 31/0/0, IDENTICAL; corpus-a per leg 12 pass / 91 skip, blocks 5/5 (Note 5) | FIXED |
| 0x082131d4 | R1 F16: match path drops the tail call that clears the matched entry (via 0x0820e48e → 0x082665c0) | Restored C + RS: on match, `return ext_0820e48e(entry, 0, 0x18, entry+0x18)` | a 113/0/0, b 130/0/0, IDENTICAL; blocks C 6/6, R 6/6 | FIXED |
| 0x08222f38 | R1 F23: claim path drops the register-indirect tail call (`bx ip`) through [node+0x24] | Restored C + RS: indirect call through the loaded pointer, `fp(sign_extended_type_byte, 1, 0x81, 0)`, returning its result | a 35/0/0, b 57/0/0, IDENTICAL; blocks C 6/6, R 6/6 | FIXED |
| 0x081cc2ac | R4 F1: classes 1,2,3,5,6,7,8 and the >8 path drop eight tail calls | Fix was written (per-class tail calls with byte-verified register state), then reverted | Gate: UNTESTABLE — comparable 0 on both corpora (a 206 cases, b 130 cases, all skip). Both legs skip identically on every case: the stock leg faults in the tail callees under the formed entry state (UC_ERR_WRITE_UNMAPPED; the >8 path reaches 0x08267e20's crash path, Note 4). Deterministic: a second in-process adjudication also skips 206/206 (`p1a/diag2-081cc2ac.log`). No comparable case exists to verify any fix against | PULLED — gate-blocker (evidence named); fix is register-faithful per disasm but unverifiable under the fixed runner |
| 0x081d014c | R4 F3: unconditional tail call to the log function 0x08267e20 dropped | Fix was written (`return ext_08267e20(0x060032DC+0x38, 0x060032DC, 0x52, 0x14209798)`), then reverted | Gate: UNTESTABLE — comparable 0 (a 70, b 62, all skip, both legs identical, second adjudication also 70/70 skip; `p1a/diag-081d014c.log`, `p1a/diag2-081d014c.log`). Every case reaches the handler, whose check (0x81e4f7a: veneer 0x8309770 must return exactly 4) fails under formed state, taking the crash path whose deliberate write to 0xFFFFFFF1 faults the stock leg | PULLED — gate-blocker (evidence named), same class as above |
| 0x081df6e0 | R1 F7: both exits drop tail calls (in-range → 0x081df604; out-of-range → 0x08267e20) | Fix was written (both tails restored), then reverted | Gate: UNTESTABLE — comparable 0 (a 206, b 130, all skip, both legs identical, second adjudication also 206/206; `p1a/diag2-081df6e0.log`) | PULLED — gate-blocker (evidence named), same class as above |
| 0x081dec34 | R1 F6: a0∈{0,1,2} drops the tail branch to the mid-function block 0x081de118 (global bit-set + continuation into 0x081de0a4) | Fix was written (`return ext_081de118(w0, sel, dst, selection_base)`), then reverted | Gate with the fix: IDENTICAL headline but joint_fail a:1, b:4 — every a0∈{0,1,2} case fails in both legs in agreement, detail "r0 differs" only (memory agrees; `p1a/diag-081dec34.log`). The block itself overwrites r0/r1/r3 and continues into the whole 0x081de0a4 function (retry loop over 0x830a0c0/0x8308e80/0x8309e10); its return value is that function's, which a candidate `bl` cannot reproduce — the gate's call model for 0x081de118 returns the input r0. Reproducing the continuation would mean transplanting 0x081de0a4's body into this record: not a minimal, faithful tail-call restoration | PULLED — mid-function continuation not faithfully expressible (brief's pull rule) |
| 0x081d9e5c | R1 F3+F4: the "record" is a 12-byte internal block; its 16 B placed span overwrites the live neighbouring block at 0x081d9e68 in shipped v5 bytes | No source edit made (per the brief: placement defect, not a source defect) | No gate run: disposition is at placement level | PULLED from any future placement; pool source untouched, recorded here |

## Notes

1. **0x081d1738 (the brief's special).** The recorded totals
   (C 38 / RS 114) are not re-measurable as sums under the fixed
   runner — exactly as Phase 0 found. The evidence here is
   per-case: corpus a, 31 comparable cases per leg, every one
   pass, 0 divergent, 0 joint_fail; the 12 skip cases per leg
   are identical in both legs and are the tail-arm cases whose
   stock leg faults inside 0x081d1608 under the formed entry
   state (the Phase-0 §2b mechanism). Blocks 5/12: the 7
   uncovered blocks are the tail arms and the shared tail
   block, reachable only by the skipping cases. Two byte-level
   corrections to the NX prose, from the fresh disassembly the
   brief required: (i) the tbb table at 0x081d1742 decodes to
   arms {0..6, 11} for the tail — entry[10] = 32 lands on the
   `bx lr` arm, so a0=10 returns a0 (NX grouped 10 with 11);
   (ii) there is no register shuffle at 0x081d1752 — the arms
   arrive at the `b.w` with r0=a0, r1=1, r2 = 1 for a0=2 else
   the entry a1 (saved by the entry `mov r2, r1`). The fix
   follows the bytes.
2. **Byte-checks that corrected the dossiers.** 0x081d7508:
   the exit block is `movs r3,#0; orr.w r2, r0, r1, lsl #16;
   mov r1, r3; movs r0,#0x21` — r3 at the tail is 0, not w
   (NX F2's `mov r3, r2` does not match the bytes at
   0x081d7530). 0x081e4fa0: the epilogue `pop {r3, lr}` at
   0x081e4fae restores the entry r3 before the tail branch,
   so the formatter's r3 is the entry a3, not 0x14206EA8
   (NX F4's "left in place" does not match the pop).
3. **0x081e31bc warm-up artefact.** In a fresh daemon process,
   the first adjudication of this record reports 7 corpus-a
   cases as stock-leg skips (UC_ERR_INSN_INVALID /
   UC_ERR_EXCEPTION — the first tail-executions into the ROM
   region past the 0x0830a170 veneer); a second adjudication
   of the same record in the same process passes all 28, and
   the RS adjudication (always second in fn_diff) passes all
   28 even in the cold run — the cold fn_diff verdict was
   DIVERGENT on exactly those 7 (C skip / R pass) pairs.
   Evidence: `p1a/diag-081e31bc-c2.log` (trial 1 vs trial 2).
   The quoted gate (`p1a/gate-081e31bc-warmed.json`) ran one
   discarded warm-up adjudication first, then
   `test_record` corpora a+b in the same process: IDENTICAL,
   a 28/0/0, b 3/0/0. This is a daemon first-touch artefact
   on an unmapped ROM page, not candidate behaviour; both
   legs execute the same veneer into the same region under
   identical conditions once the page is touched.
4. **The 0x08267e20 crash path (skip accounting).** The error
   handler checks via 0x81e4f7a (veneer 0x8309770 must return
   exactly 4); under formed entry state it does not, so the
   handler takes its crash path: `cpsid i`, crash-record
   stores, then a deliberate store to 0xFFFFFFF1
   (`str r2, [r3]` at 0x08267e62 with r3 = `mvn #0xe`) and a
   spin. Any stock case reaching the handler therefore faults
   (UC_ERR_WRITE_UNMAPPED) and skips. Where a FIXED record's
   restored tail reaches the handler (0x081e4da8 success path,
   0x081e61a8 report path), those cases skip **identically in
   both legs** (per-leg status counters are equal in
   `p1a/blocks.json`) — the brief's acceptable skip class,
   named here. No candidate-leg nonreturn or fault occurred
   on any FIXED record.
5. **0x0820fc80 skip accounting.** Corpus a: 12 pass / 91 skip
   per leg, identical counters in both legs; the skips are
   stock-leg faults on formed cases whose descriptor pointer
   (entry a0) does not name a formed descriptor — the same
   sparsity NX recorded for this record (81 comparable of 250
   fuzz cases). Blocks 5/5 on the comparable population,
   joint_fail 0, divergent 0.

## Landing

C twins: for records whose C source of record survived only in
git history (the LZ cache route), the fixed twin is restored
at its standing path `src/app/<bank>/app_fn_<addr>.c`
(`recover_c_source` prefers the in-tree path, so the gate reads
the fixed source); the three in-tree twins (0x081cf064,
0x081d014c — pulled, 0x081e4fa0, 0x081cc2ac — pulled) were
edited in place. Rust mirrors are in the registry sources.
PULLED records carry no source change (edits reverted;
0x081d9e5c never edited). `decomp/ledger.json`, the NY recipe
files and JV3's branch were not touched.
