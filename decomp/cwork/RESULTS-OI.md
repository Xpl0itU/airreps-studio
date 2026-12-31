# RESULTS-OI — the 8 NX-OA-convicted records: tail-call fixes

Task OI, 2026-12-31. Branch `oi-fix`, based on `nxoa-validation`
(`65cf3222b`). Fixes in commit `eaa49492e`; this report and the
gate artefacts under `decomp/cwork/oi/`.

Verdict: **5 FIXED-and-provable, 3 PULLED-with-transcription.**
The 5 FIXED records return to the parent for an NX-standard
re-validation spot check at their caves; nothing here clears a
record for incorporation by itself. `ledger.json` untouched; v5
package/manifest untouched; JV3 branch untouched; the other 40
validated records and OA's artefacts unmodified; nothing built
into any package, nothing flashed.

## Method

Per record, OC's pattern: fix the C twin first so it performs
stock's exit tail(s) faithfully, then mirror the Rust port;
nothing else in either twin touched. The 7 removed C twins are
restored at OC's locations (`decomp/src/app/<bank>/app_fn_<addr>.c`,
recovered text identical to the `lz/csrc` cache apart from the
fix and its comment); 0x082aeb40's twin was already in-tree at
`decomp/src/app/082a/index_code_table_write.c` and is fixed
there. Register state at each restored tail was read off the
stock disassembly in `decomp/cwork/nxoa/ref/disasm-dump.json`
under the chain's abstracted-call convention (a call-abstracted
callee preserves non-return registers identically in both legs).

Re-gate: `oa_gate_driver.py` at the record's OA cave +
`oa_fn_diff.py` (corpora a+b; c untestable, no harvest file, same
as NX-OA), driven by `decomp/cwork/oi/run_oi.py`, exact-hold
judged against the tier1-manifest baseline. Daemon:
`AE2RUN_BIN` pinned to NX-OA's composed audit daemon (this tree's
ae2run source + `origin/oc-fix`'s `runner.rs`, x86-64-v2 build),
md5 `44506103fee29d3fa5b60304ab0f8e9c`, byte-identical to the
charter value. Cross-validation before trusting it: control
0x0834615c fn_diff IDENTICAL [a:35], joint_fail 0
(`decomp/cwork/oi/control-0834615c.json`).

## Per-record ledger

### 0x0821283c — FIXED-and-provable
- Defect as found: stock, after the report call to 0x0820e4b2,
  reloads r1 = 0x08310E46, zero-extends the report result into
  r2, and tail-branches (`pop {r4, lr}; b.w`) to 0x08288c94 with
  r0 = the record's +4 word and r3 = sh2. Both twins discarded
  the report result and returned the +4 word.
- Fix: final return becomes
  `ext_08288c94(w, 0x08310E46, report & 0xFFFF, sh2)` in C and
  Rust alike.
- Re-gate at cave 0x8327930: comparable 103 (baseline 103),
  0 failures (was 24), blocks 5/5, tier C-semantic. Exact-hold.
  fn_diff IDENTICAL, 233 comparable (a 103, b 130), joint_fail 0.

### 0x08298d18 — FIXED-and-provable
- Defect as found: stock loads r0 = 0x040041E5 and tail-branches
  (`b.w`) to 0x081fd13c with r1 = entry a1, r2 = 1, r3 =
  0xB0000000. Both twins returned the constant.
- Fix: final expression becomes
  `ext_081fd13c(0x040041E5, a1, 1, 0xB0000000)`.
- Re-gate at cave 0x8323f4a: comparable 18 (baseline 18),
  0 failures (was 18/18), blocks 3/3, tier C-semantic.
  Exact-hold. fn_diff IDENTICAL, 54 comparable (a 18, b 36),
  joint_fail 0.

### 0x082d49f8 — FIXED-and-provable
- Defect as found: stock's exit is the submit tail
  (`pop {r4, r5, r6, lr}; b.w` to 0x082d11a0) with r0 = the
  record (entry a2), r1 = 6, r2 = 9, r3 = 0. Both twins returned
  the record.
- Fix: final return becomes `ext_082d11a0(a2, 6, 9, 0)`.
- Re-gate at cave 0x8340ab2: comparable 21 (baseline 21),
  0 failures (was 21/21), blocks 1/1, tier C-semantic.
  Exact-hold. fn_diff IDENTICAL, 82 comparable (a 21, b 61),
  joint_fail 0.

### 0x082b3e56 — FIXED-and-provable
- Defect as found: same submit tail to 0x082d11a0 with r0 = the
  buffer (entry a0), r1 = 2, r2 = 5, r3 = the buffer length.
  Both twins returned the buffer.
- Fix: final return becomes `ext_082d11a0(a0, 2, 5, len)`.
- Re-gate at cave 0x8322cdc: comparable 21 (baseline 21),
  0 failures (was 21/21), blocks 1/1, tier C-semantic.
  Exact-hold. fn_diff IDENTICAL, 82 comparable (a 21, b 61),
  joint_fail 0.

### 0x0825644c — FIXED-and-provable
- Defect as found: both exits wrong. Nonzero path: stock calls
  0x08257204 (bl) with (v, a1, v, a3), then tail-branches
  (`pop {r3, lr}; movs r1, #1; b.w`) to 0x08255f08 with r0 = the
  call result, r2 = v, r3 = entry a3; the twins returned the
  call result. Zero path: stock tail-branches
  (`pop {r3, lr}; movs r0, #1; b.w`) to 0x08255d18 with
  (1, 0x060B1F8C, 0, a3); the twins returned 1.
- Fix: nonzero return becomes
  `ext_08255f08(ext_08257204(v, a1, v, a3), 1, v, a3)`; zero
  path returns `ext_08255d18(1, 0x060B1F8C, 0, a3)`.
- Re-gate at cave 0x8366d54: comparable 103 (baseline 103),
  0 failures (was 103/103), blocks 3/3, tier C-semantic.
  Exact-hold. fn_diff IDENTICAL, 232 comparable (a 103, b 129),
  joint_fail 0.

### 0x08294340 — PULLED-with-transcription
- Defect as found: stock calls 0x0826be5c (bl), then
  tail-branches (`pop {r4, lr}; b.w`) to 0x082832ec with r0 =
  the call result, r1 = 0x0602A89D, r2 = 1, r3 = the first
  halfword read. Both twins tail-called 0x0826be5c itself.
- Fix (written, committed): 0x0826be5c becomes a plain call;
  final return `ext_082832ec(v, 0x0602A89D, 1, h)`.
- Evidence: relocated gate comparable 56 of baseline 79,
  0 failures on every comparable case, blocks 1/1, tier
  C-semantic; the 23 missing cases fault on the stock side once
  the tail chain executes. fn_diff: corpus b IDENTICAL over 86
  comparable; corpus a shows 23 divergent cases, every one a
  (C leg skip-fault, Rust leg pass) pair, zero value
  divergences anywhere, joint_fail 0.
- Why not FIXED: the gate does not exact-hold (comparable
  56 < 79) and the fn_diff corpus-a cross-leg skip asymmetry
  is the exact pattern OC's 0x082d901c pull records: where the
  two legs' steered instances disagree on whether the tail
  chain executes at all, no FIXED claim is made. Missing legs:
  a formed state in which the 0x082832ec tail chain executes
  identically for stock and both twins.

### 0x082aeb40 — PULLED-with-transcription (the named hard case)
- Defect as found: only the out-of-range arm tails: stock
  loads r0 = 0x0832E881, r1 = 0x0832F9D8, r2 = 0xED and branches
  (`b.w`) to 0x08267dd4 with r3 = entry a3. Both twins returned
  the constant on that arm; the in-range arms return via
  `bx lr` and are untouched.
- Fix (written, committed): default arm returns
  `ext_08267dd4(0x0832E881, 0x0832F9D8, 0xED, a3)` in both twins.
- Evidence: relocated gate unchanged from NX-OA's audit:
  comparable 5, 0 failures, blocks 8/9, coverage-partial. Once
  the tail executes, the stock side faults/skips into the
  0x08267dd4 handler family, so the tail-arm cases are
  non-comparable. fn_diff IDENTICAL but over only 11 comparable
  cases (a 5/81, b 6/130), joint_fail 0: vacuous on the tail
  arm, exactly the formed-state wall the brief named.
- Missing leg: formed-state/full-image emulation of the
  handler family, the same leg OC's pulls wait on.

### 0x081e6128 — PULLED-with-transcription
- Defect as found: the fall-through exit tail-branches
  (`pop {r3, lr}; b.w`) to 0x08267e20 with r0 = 0x0601B3D0 +
  0x36, r1 = 0x0601B3D0, r2 = 0x204, r3 = 0x1423035C (the log
  call's r3, preserved across it). Both twins returned the
  constant.
- Fix (written, committed): final expression becomes
  `ext_08267e20(0x0601B3D0 + 0x36, 0x0601B3D0, 0x204,
  0x1423035C)`.
- Evidence: fn_diff IDENTICAL, 231 comparable (a 102/105,
  b 129/130), 0 divergent, joint_fail 0. Relocated gate:
  comparable 102 of baseline 104, 0 failures, blocks 2/4,
  coverage-partial. Those gate tallies are identical to
  NX-OA's pre-fix audit re-gate, so the shortfall is
  candidate-independent: the gate harness's formed state
  faults on the tail arm for stock and candidate alike, and
  OA's baseline (104, 4/4, C-semantic) was produced by the
  tail-blind daemon. Under the brief's success bar (gate
  exact-hold) the record is not proven, so no FIXED claim.
- Missing leg: gate-harness formed-state coverage of the
  0x08267e20 handler-family tail. fn_diff already covers the
  record, tail arm included, on 231 comparable cases.

## Cave size honesty

The relocated gate places the candidate blob at the cave
address in the emulated image; confinement was OA's separate
leg and is not re-proven here. Fixed ports grew. Blob bytes
vs OA cave_len: 0x0821283c 84 vs 60 (over), 0x08298d18 84 vs
104 (fits), 0x082d49f8 78 vs 70 (over), 0x082b3e56 90 vs 70
(over), 0x0825644c 116 vs 80 (over), 0x08294340 78 vs 88
(fits), 0x082aeb40 57 vs 48 (over), 0x081e6128 100 vs 118
(fits). Any future placement of an over-cave record needs a
cave at least the blob size or a re-pack; that is a rebuild
programme decision, not a gate-verdict defect.

## Dispositions

| Record | Disposition |
|---|---|
| 0x0821283c | FIXED-and-provable |
| 0x08298d18 | FIXED-and-provable |
| 0x082d49f8 | FIXED-and-provable |
| 0x082b3e56 | FIXED-and-provable |
| 0x0825644c | FIXED-and-provable |
| 0x08294340 | PULLED-with-transcription (gate comparable shortfall + fn_diff cross-leg skip asymmetry) |
| 0x082aeb40 | PULLED-with-transcription (formed-state wall on the stock side, as chartered) |
| 0x081e6128 | PULLED-with-transcription (fn_diff IDENTICAL 231; gate coverage leg missing, shortfall candidate-independent) |
