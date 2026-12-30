# RESULTS-OC-P1C — Task OC phase 1, batch C: 20 NX-convicted records

Branch `oc-p1c` from `origin/oc-fix` (Phase-0 fixed runner). Per
record: C twin fixed first, Rust port mirrored, both re-gated
under the pinned patched daemon. **18 FIXED, 1 BLOCKER
(0x082d4b00), 1 PULLED (0x082d901c).**

## Setup / pin / control

- Worktree `oc-p1c-wt`, branch `oc-p1c` from `origin/oc-fix`.
- Daemon built in-worktree: `decomp/tools/ae2run/build.sh --v2`;
  binary `decomp/tools/ae2run/target-v2/release/ae2run`, md5
  `32ef6f1f67b95a773cbee8759916a6a1`, hostsig `ce3fd0536697590d`
  — byte-identical to Phase 0's pinned binary. Every gate run
  below ran with `AE2RUN_BIN` set to that path and the
  decomp-tools venv python.
- Sanity control before any gating:
  `fn_diff_test.py 0x0834615c --corpora a` →
  `0x0834615c IDENTICAL [a:35]`. Pass.
- Baseline conviction spot-check (pre-fix 0x082b08f8, corpora
  a+b): comparable 28/61, **joint_fail 28/61** — the fixed
  runner convicts the unfixed twins, as Phase 0 established.
- Gate artefacts: `decomp/cwork/oc/p1c/gate-<addr>.json/.log`
  (fn_diff corpora a+b per record), plus the special-run logs
  named in the ledger rows.
- C twins whose source of record survives only in git history
  were restored, with the fix, to the canonical in-tree path
  `src/app/<bank>/app_fn_<addr>.c` (the path
  `fn_diff_test.recover_c_source` checks first); the three
  records with in-tree twins (0x0828d7dc, 0x0828f5a4,
  0x082b8f64) were edited in place. No ledger, recipe or
  NY/JV3 files touched.

## Reading the numbers

fn_diff's headline is an RS-vs-C divergence verdict; the
fix evidence is per-corpus `divergent` + `joint_fail` (both
must be 0) and the comparable counts. Non-comparable cases
are stock-leg skips: with divergent = 0 they are always
(skip, skip) pairs — identical for both legs. The three
records with heavy corpus-(a) skip counts are evidenced
per-leg in `p1c/corpus-a-status.log` (see rows below).

## Ledger

| Record | NX finding | Fix (C twin, then RS mirror) | Re-gate evidence (a: cases/comp/div/jf · b: cases/comp/div/jf · corpus-a blocks) | Verdict |
|---|---|---|---|---|
| 0x0828d7dc | R4 F9: dropped tail call to 0x0828298C(7, a0, 0x0832DDF0, 0x5F) on the nonzero-node path; port returned 7 | Nonzero path now `return ext_0828298c(7, a0, 0x0832DDF0, 0x5F)` | a 103/103/0/0 · b 130/129/0/0 · blocks 3/3 | FIXED |
| 0x0828f5a4 | R4 F10: dropped tail branch to 0x0828F420(a0, 1, 0, a3) after the four field stores; port returned a0 | Final block now returns `ext_0828f420(r0, 1, 0, r3)` (r3 = entry a3, untouched in stock) | a 28/28/0/0 · b 62/62/0/0 · blocks 1/1 | FIXED |
| 0x0829d42c | R2 F10: dropped tail call to 0x082D11A0(p, 0, …); callee writes two zero bytes and returns 1, port returned p | Success exit now `return ext_082d11a0(p, 0, 0, 0)` (r2/r3 are dead in the callee: it derives r3 from r1 and overwrites r2 before any use) | a 45/45/0/0 · b 62/62/0/0 · blocks 7/7 (pre-fix under this runner, Phase-0 leg 1: joint_fail 35/62) | FIXED |
| 0x082ac034 | R2 F11: dropped tail call to 0x082BBA60(block, a2); port returned block | Now `return ext_082bba60(a1, a2, 6, end)` (callee reads r0/r1; r2/r3 overwritten from block data before use; values shown are the candidate-leg post-call state) | a 28/4/0/0 · b 62/50/0/0 · blocks 1/1. Corpus-a skips named: 24 of 28 cases skip in BOTH legs with identical fault text (`p1c/corpus-a-status.log`: C {skip 24, pass 4}, R {skip 24, pass 4}) — stock's tail chain 0x082BBA60 → 0x082ABC2C → RAM thunks faults under the formed entry state; a stock-leg property, candidate-independent | FIXED (skips named) |
| 0x082b08f8 | R2 F12: dropped submit tail call 0x082D11A0(buf, 2) | `return ext_082d11a0(a1, 2, 4, 0x54)` (submit pattern; r2/r3 dead in callee) | a 28/28/0/0 · b 62/61/0/0 · blocks 1/1 (pre-fix baseline: joint_fail 28/61) | FIXED |
| 0x082b09b8 | R2 F13: dropped submit tail call 0x082D11A0(block, 2) | `return ext_082d11a0(a1, 2, 0x10, h)` | a 28/28/0/0 · b 62/61/0/0 · blocks 1/1 | FIXED |
| 0x082b54c4 | R2 F14: dropped submit tail call 0x082D11A0(buffer, 2) | `return ext_082d11a0(a1, 2, hw8, dst)` — hw8 = last copied halfword (stock r2), dst = stock r3 | a 28/28/0/0 · b 62/61/0/0 · blocks 1/1 | FIXED |
| 0x082b8f64 | R2 F15: dropped submit tail call 0x082D11A0(a2, 2) | `return ext_082d11a0(a2, 2, last, end)` — last = halfword from a0+188 (stock r2), end = stock r3 | a 21/21/0/0 · b 62/61/0/0 · blocks 1/1 | FIXED |
| 0x082b99c8 | R2 F16: dropped submit tail call 0x082D11A0(record, 2) | `return ext_082d11a0(a0, 2, 0xA, avg)` — 0xA = stock r2 (the sdiv divisor), avg = stock r3 (the sdiv quotient) | a 36/36/0/0 · b 74/73/0/0 · blocks 4/4 | FIXED |
| 0x082bb9d0 | R2 F17: two dropped tail calls (0x082BB986 path A, 0x082BB96C path B) that clear the gating byte and jump to 0x082BB900(1, obj); port returned obj, byte left set | Path A now returns `ext_082bb986(a0, a0, a2, b5)`, path B `ext_082bb96c(a0, a0, a2, b5)` (both targets read only r0; verified by disassembly) | a 37/37/0/0 · b 80/80/0/0 · blocks: ledger proof states none; NX CFG counts 10 (pre-fix under this runner, Phase-0 leg 1: joint_fail 1/1 on the steered cases) | FIXED |
| 0x082bd16c | R2 F18: three dropped tail paths — success → 0x082ABC2C(buf); alloc-fail → 0x081FD344(0, 0x0605AFCD, 0, 0x10); gate-fail → 0x081FD344(0, 0x0605AF6D, 0, r3) | Success: `return ext_082abc2c(buf, 0x14242F14, 6, ~0x7E)` (callee reads only r0; args shown are stock's register state). Alloc-fail: `return ext_081fd344(0, 0x0605AFCD, 0, m)`. Gate-fail: `return ext_081fd344(0, 0x0605AF6D, 0, m)` — fresh disassembly shows the 4th register is the masked gate value m (0x10 on the cbnz arm), not a3 as the R2 text states; m is what both arms hold | a 38/36/0/0 · b 68/68/0/0 · blocks 7/7 (2 corpus-a cases skip in both legs, divergent 0) | FIXED |
| 0x082c0948 | R2 F19: branch-sense inversion on both signed tests (exactly complementary to stock) | Both conditions flipped in C + RS: clear iff base byte ≥ 0 OR input byte ≥ 0 (was: iff either < 0) | a 21/21/0/0 · b 74/73/0/0 · blocks 25/25. Directed proof (`p1c/directed_082c0948.py`, output `p1c/directed-082c0948-fixed.log`): 8 cases (per signed test: both-negative, both-positive, both opposite-sign pairings; output bytes pre-set to 0xFF so a clear is observable) — post-fix 8/8 pass both legs; the identical run against the pre-fix twins joint-fails 6/8 (both same-sign cases of test 1, and 4 of test 2's cases, which also exercise test 1 at both-positive defaults) and passes only the opposite-sign cases — exactly NX's stated blind spot | FIXED |
| 0x082cab84 | R3 F1: dropped tail call 0x082D11A0(buf, 1, e1, e2); port returned buf | `return ext_082d11a0(a2, 1, e1, e2)` | a 29/29/0/0 · b 63/62/0/0 · blocks 1/1 | FIXED |
| 0x082cacec | R3 F2: 5th stack argument (= 1) never passed to 0x082D31C8, which reads it ([sp,#0x20] past its 32-byte push) and stores it into the built object | `ext_082d31c8` redeclared with 5 parameters in C + RS; state-1 call now passes 1 as the stack argument (AAPCS stack slot, the established 5-arg ext_ pattern in this tree) | a 79/79/0/0 · b 136/135/0/0 · blocks 9/9 (ledger accounting; NX CFG 12). Note: the callee is call-abstracted in both legs, so the forwarded byte's downstream store is not gate-observable; the fix is dossier-faithful and the gate shows no regression on 214 comparable cases | FIXED |
| 0x082d4914 | R3 F3: dropped tail call 0x082D11A0(a1, 6, 0x17, inner_halfword) | `return ext_082d11a0(a1, 6, 0x17, inner)` — inner = the double-pointer halfword the body already loads for its last store | a 22/22/0/0 · b 63/62/0/0 · blocks 1/1 | FIXED |
| 0x082d4994 | R3 F4: dropped tail call 0x082D11A0(a1, 6, \<r2 leftover\>, inner_halfword) | `return ext_082d11a0(a1, 6, 3, inner)` — r2: the preceding 0x081FD344 call is call-abstracted identically in both legs, so its register state at the tail is the pre-call value 3 in both; that is what is passed | a 22/22/0/0 · b 63/62/0/0 · blocks 1/1 | FIXED |
| 0x082d4b00 | R3 F5: success path dropped tail call 0x082ABC2C(p, \<r1 leftover\>, hw, p+12); port returned p | `return ext_082abc2c(p, 3, hw, q)` (callee reads only r0; r1 = 3 is the abstracted-call leftover, identical in both legs) | a 58/0/0/0 · b 63/31/0/0 · blocks 3/3. Corpus (a) is 100% stock-leg skip: all 58 per-leg cases skip in BOTH legs with byte-identical fault text (`p1c/corpus-a-status.log`: C {skip 58}, R {skip 58}) — stock's tail chain (0x082ABC2C → 0x8309150 / 0x82D13DC) faults under every formed entry state before any candidate difference is observable; candidate-independent (two different candidates, identical faults). Corpus (b) adjudicates 31 comparable cases, 0 failures both legs | **BLOCKER** — fix faithful and verified on every adjudicable case (b: 31/31), but corpus-(a) comparable = 0 meets the brief's "comparable 0 = not fixed" bar literally; kept as its own commit for the parent to accept or revert |
| 0x082d4e24 | R3 F21: every in-range path dropped tail call to thunk 0x08309900 → RAM 0x040052A5(code, code, …); port returned the code | In-range paths now compute the code and `return ext_08309900(code, code, r2, a3)` with r2 = (a1 >> 16) on the d=3 path (stock's `lsrs r2, r1, #0x10`) and entry a2 otherwise; out-of-range passthrough unchanged | a 39/32/0/0 · b 62/57/0/0 · blocks 8/8 (non-comparable cases are (skip, skip) pairs, divergent 0) | FIXED |
| 0x082d901c | R3 F6: dropped tail call to thunk 0x08309650 → RAM 0x0401C401 with r0 = 0x081FD344's return; port returned that result directly | Fix applied (`return ext_08309650(v, 0x060CDA66, 3, w & 0xFFFF)`, C + RS) and re-gated: corpus (b) 63/63 both legs; corpus (a) C leg 27 pass / 0 fail, R leg 29 pass — but the C leg's all-one and all-zero cases **skip** (stock's tail execution into the RAM thunk faults under the C leg's steered formed state) while the R leg's differently steered instances pass, so fn_diff headlines DIVERGENT (2 cases, `p1c/gate-0x082d901c.json`). The skip is pre-existing and candidate-independent: with the **pre-fix** C twin restored, the same two cases skip with identical fault text while the other 27 fail "r0 differs" (`p1c/corpus-a-901c-prefix.log`) — the fix converts 27 fails to passes and faults nothing. But the brief's skip rule accepts stock-leg skips only when identical for both legs; these are not, so the record cannot be claimed FIXED | **PULLED** — C + RS edits reverted (in-tree C restoration removed, RS restored to HEAD). The verified fix is recorded here in full for a future runner/steering fix |
| 0x082de19c | R4 F12: arg mis-track at the ext_08308BD0 call — stock r1 = fill loop's leftover byte[0xB0010190+3], port (and IJ4 C twin) passed byte[+4] for both args | C + RS now pass byte[blk2+3] as arg1 and byte[blk2+4] as arg2: `ext_08308bd0(byte(u), b3, b4, b1)` | a 38/38/0/0 · b 62/61/0/0 · blocks 3/3 | FIXED |

## Commits

1. The 18 FIXED records (C twins + Rust ports).
2. 0x082d4b00 alone (BLOCKER above) — revert this commit to
   pull it.
3. This report + gate artefacts under `decomp/cwork/oc/p1c/`.

## Notes

- The five submit records (0x082b08f8, 0x082b09b8, 0x082b54c4,
  0x082b8f64, 0x082b99c8) share the one pattern: the body is
  unchanged and the final `return <buf>` becomes
  `return ext_082d11a0(<buf>, 2, <stock r2>, <stock r3>)`.
  0x082D11A0 reads only r0/r1 (r3 is derived from r1 at entry,
  r2 is overwritten before use), so the r2/r3 values are
  register-state fidelity, not observable behaviour; each
  record was still verified individually.
- Several C candidates compile the restored tail call to a
  sibling `pop {…}; b.w target` — byte-for-byte stock's own
  exit shape; under the Phase-0 runner that arrival is a tail
  execution, which is precisely the semantics being restored.
- 0x082bd16c: the R2 dossier's gate-fail argument list
  "(0, 0x0605AF6D, 0, a3)" does not match the bytes: at the
  tail branch r3 holds the masked gate value on both arms
  (m itself on the bne arm, 0x10 = m on the cbnz arm). The
  fix passes m; the gate passes on 104 comparable cases.
