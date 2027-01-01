# SHARD-PW-P1 — Kuna trial Phase 1: 40-record gate sample (COMPLETE)

All 40 records gated on the production Rust daemon binary md5
04d1e0385d22b83848f9284b2d49307e (target-v2/release/ae2run,
hostsig stamp 45258db9ba7a15ef), Kuna pinned release 1.1025.
Data: results.jsonl (driver output), results.csv (same data,
tabular), kuna/ raw outputs, cand/ adapted candidates.

## Step 0 — consistency re-gate on the new binary (FINDING: none)

The 2 records validly completed pre-pause were gated on the
outgoing binary md5 32ef6f1f67b95a773cbee8759916a6a1. Their lines
are preserved verbatim in results-prepause.jsonl. Re-gated on
04d1e038:

| record | old verdict / comparable | new verdict / comparable | change |
|---|---|---|---|
| 0x081d1f6c | UNTESTABLE-no-comparable-cases / 0 | UNTESTABLE-no-comparable-cases / 0 | none (same fail_detail "case all-zero: r0 differs"; Kuna 31.31 s, gate 21.47 s) |
| 0x08274ef8 | DIVERGENT / 34 | DIVERGENT / 34 | none (same fail_detail "case arg0=0x2: r0 differs"; Kuna 25.38 s, gate 15.0 s) |

No verdict changed on the engine switch.

## Host migration mid-trial

After 28/40 records, the VM/host changed: hostsig
45258db9ba7a15ef -> ce3fd0536697590d. The canonical binary was
not admitted for the new hostsig; the resolver's auto-recovery
rebuild was stopped and the canonical binary + stamp re-copied
from the main checkout. First gv_admit attempt rejected:
"parity sample too small (2)" — pw-wt lacked the untracked
fp-band1/fv corpora that the parity sample sources live in;
both corpora were provisioned from the main checkout at
identical paths (untracked, not committed), sample then 8
(= main). Fresh gv_admit on the new host: ADMITTED (parity
passed; fail probe 36 comparisons, 0 mismatches);
ensure_binary() returns md5 04d1e0385d22b83848f9284b2d49307e
under hostsig ce3fd0536697590d. One binary for the whole trial;
admission proven on both hosts. No threshold was touched.

## Full 40-record table

Ghidra timing: one headless batch for all 40 records
(decomp/tools/ghidra_decompile.py --addresses --force, base
0x081CA000, app_segment.bin byte-identical to the trial image
slice, md5 d0b9648ee1a2e0574ffc563becc8f4ee): 40 ok, 0 failed,
batch wall 16 s total. The tool reports no per-record seconds,
so no per-record Ghidra figure exists; the batch total is the
figure. (First attempt failed in 1 s on a JDK-path prompt under
batch-run; second attempt succeeded. Host load at run time:
load average ~1.6-3.7, parallel workstreams under the N=2
daemon cap.) Kuna seconds below are per-record wall under the
same host conditions; Kuna total 1006.8 s, gate total 290.8 s
over the 40 records.

| record | class | Kuna comparable | Kuna blocks | Kuna verdict | Kuna s | gate s | standing (same-session for controls; ledger for frontier) |
|---|---|---|---|---|---|---|---|
| 0x081d20bc | control | 2 | 7/9 | DIVERGENT | 26.58 | 16.28 | 104 / 9/9 / IDENTICAL |
| 0x08202988 | control | 0 | 0/0 | UNTESTABLE-compile-fail | 24.06 | 0.04 | 150 / 40/44 / PASS-coverage-partial-40/44 |
| 0x08216b64 | control | 0 | 0/21 | UNTESTABLE-no-comparable-cases | 17.41 | 7.16 | 80 / 7/21 / PASS-coverage-partial-7/21 |
| 0x082512ac | control | 0 | 0/0 | UNTESTABLE-compile-fail | 40.41 | 0.6 | 24 / 11/17 / PASS-coverage-partial-11/17 |
| 0x0827117c | control | 1 | 8/18 | DIVERGENT | 49.99 | 44.78 | 162 / 16/18 / PASS-coverage-partial-16/18 |
| 0x0827801c | control | 0 | 0/0 | UNTESTABLE-compile-fail | 29.67 | 0.12 | 114 / 14/15 / PASS-coverage-partial-14/15 |
| 0x0829552c | control | 0 | 0/12 | UNTESTABLE-no-comparable-cases | 36.6 | 16.8 | 93 / 12/12 / IDENTICAL |
| 0x082c6f90 | control | 0 | 0/37 | UNTESTABLE-no-comparable-cases | 33.61 | 13.52 | 105 / 33/37 / PASS-coverage-partial-33/37 |
| 0x082df6c8 | control | 0 | 0/44 | UNTESTABLE-no-comparable-cases | 25.82 | 15.77 | 122 / 29/44 / PASS-coverage-partial-29/44 |
| 0x0834615c | control | 8 | 6/6 | DIVERGENT | 46.7 | 4.31 | 35 / 6/6 / IDENTICAL |
| 0x081ca1ac | coverage-partial | 0 | 0/0 | UNTESTABLE-link-bind-fail-undefined-symbol | 44.51 | 3.21 | ledger: comp 35 / blocks 14/41 |
| 0x081d1f6c | coverage-partial | 0 | 0/5 | UNTESTABLE-no-comparable-cases | 31.31 | 21.47 | ledger: comp 113 / blocks 4/5 |
| 0x081eb5fc | coverage-partial | None | - | UNTESTABLE-kuna-no-function-definition | 32.12 | - | ledger: comp 111 / blocks 7/9 |
| 0x081ff7fc | coverage-partial | 0 | 0/6 | UNTESTABLE-no-comparable-cases | 27.47 | 18.01 | ledger: comp 35 / blocks 5/6 |
| 0x0821e264 | coverage-partial | 87 | 8/9 | PASS-coverage-partial-8/9 | 23.0 | 12.89 | ledger: comp 87 / blocks 8/9 |
| 0x082375c4 | coverage-partial | 1 | 6/8 | DIVERGENT | 25.48 | 4.72 | ledger: comp 44 / blocks 6/8 |
| 0x0825fa8c | coverage-partial | 0 | 0/0 | UNTESTABLE-compile-fail | 25.46 | 0.31 | ledger: comp 126 / blocks 5/10 |
| 0x08274ef8 | coverage-partial | 34 | 2/3 | DIVERGENT | 25.38 | 15.0 | ledger: comp 53 / blocks 2/3 |
| 0x0828cc18 | coverage-partial | 2 | 8/16 | DIVERGENT | 25.19 | 10.82 | ledger: comp 89 / blocks 14/16 |
| 0x082ae4fc | coverage-partial | 86 | 8/15 | PASS-coverage-partial-8/15 | 25.32 | 19.99 | ledger: comp 86 / blocks 8/15 |
| 0x082d2f44 | coverage-partial | 58 | 2/3 | PASS-coverage-partial-2/3 | 47.9 | 14.19 | ledger: comp 58 / blocks 2/3 |
| 0x082f91f0 | coverage-partial | 0 | 0/4 | UNTESTABLE-no-comparable-cases | 44.29 | 8.11 | ledger: comp 42 / blocks 2/4 |
| 0x0834ec1c | coverage-partial | 0 | 0/6 | UNTESTABLE-no-comparable-cases | 25.34 | 10.41 | ledger: comp 47 / blocks 3/6 |
| 0x0835b754 | coverage-partial | 71 | 12/15 | DIVERGENT | 16.21 | 7.97 | ledger: comp 72 / blocks 13/15 |
| 0x0836457c | coverage-partial | 0 | 0/0 | UNTESTABLE-compile-fail | 31.6 | 0.49 | ledger: comp 98 / blocks 13/24 |
| 0x081ca000 | no-candidate | 0 | 0/0 | UNTESTABLE-compile-fail | 35.07 | 0.42 | ledger: comp None / blocks - |
| 0x082584ec | no-candidate | 0 | 0/0 | UNTESTABLE-compile-fail | 29.71 | 0.21 | ledger: comp None / blocks - |
| 0x082b4bc0 | no-candidate | 0 | 0/5 | UNTESTABLE-no-comparable-cases | 29.19 | 11.19 | ledger: comp None / blocks - |
| 0x082c0b84 | no-candidate | 81 | 13/15 | PASS-coverage-partial-13/15 | 10.24 | 3.65 | ledger: comp None / blocks - |
| 0x0830f8ae | no-candidate | 0 | 0/1 | UNTESTABLE-no-comparable-cases | 10.0 | 3.3 | ledger: comp None / blocks - |
| 0x08311d3a | no-candidate | 0 | 0/1 | UNTESTABLE-no-comparable-cases | 10.18 | 1.3 | ledger: comp None / blocks - |
| 0x08312904 | no-candidate | 0 | 0/1 | UNTESTABLE-no-comparable-cases | 9.86 | 0.4 | ledger: comp None / blocks - |
| 0x083139d0 | no-candidate | 0 | 0/1 | UNTESTABLE-no-comparable-cases | 10.24 | 0.74 | ledger: comp None / blocks - |
| 0x0832fd1a | no-candidate | 0 | 0/0 | UNTESTABLE-compile-fail | 10.05 | 0.03 | ledger: comp None / blocks - |
| 0x0835b036 | no-candidate | 0 | 0/0 | UNTESTABLE-link-bind-fail-undefined-symbol | 10.09 | 0.06 | ledger: comp None / blocks - |
| 0x081d9ddc | fragment-of-unit | 0 | 0/0 | UNTESTABLE-compile-fail | 9.99 | 0.04 | ledger: comp None / blocks 0/90 |
| 0x082b6b98 | fragment-of-unit | 0 | 0/2 | UNTESTABLE-no-comparable-cases | 18.4 | 2.44 | ledger: comp None / blocks 39/63 |
| 0x08362ad4 | fragment-of-unit | 0 | 0/0 | UNTESTABLE-compile-fail | 10.09 | 0.03 | ledger: comp None / blocks 11/14 |
| 0x081d9d16 | unit-head-asm | 0 | 0/0 | UNTESTABLE-compile-fail | 10.25 | 0.03 | ledger: comp None / blocks 0/90 |
| 0x081ee8ee | unit-head-asm | 0 | 0/0 | UNTESTABLE-compile-fail | 11.97 | 0.03 | ledger: comp None / blocks 9/18 |
## Controls — rule (a): Kuna worse than standing, 10 of 10

Every control's Kuna candidate gates worse than its standing
candidate re-gated in the same session. Named candidate-quality
reasons (from kuna/ raw + cand/ inspection):

| record | Kuna vs standing | named reason |
|---|---|---|
| 0x081d20bc | DIVERGENT/2 vs IDENTICAL/104 | Kuna emits a void signature; the function's return value is dropped (adapter bare-return -> return 0). Base case fails: "case all-zero: r0 differs". |
| 0x08202988 | UNTESTABLE-compile-fail vs PASS 40/44, comp 150 | Kuna emits subscripts on a bare address constant (`0x8202c50[1]`, cand line 98-99: "subscripted value is neither array nor pointer nor vector" — verified with the arm gcc syntax check). Adapter dat_ forms do not cover this shape. |
| 0x08216b64 | UNTESTABLE-no-comparable/0 vs PASS 7/21, comp 80 | no reason found (semantic mis-decode; base case "r0 differs", no single structural defect isolated) |
| 0x082512ac | UNTESTABLE-compile-fail vs PASS 11/17, comp 24 | Kuna emits undefined type `struct_0` (entry params and locals) with no definition in the output; candidate does not compile. |
| 0x0827117c | DIVERGENT/1 vs PASS 16/18, comp 162 | no reason found (semantic mis-decode; base case "r0 differs") |
| 0x0827801c | UNTESTABLE-compile-fail vs PASS 14/15, comp 114 | Kuna emits undefined type `struct_0` with no definition; candidate does not compile. |
| 0x0829552c | UNTESTABLE-no-comparable/0 vs IDENTICAL/93 | no reason found (semantic mis-decode; base case "r0 differs") |
| 0x082c6f90 | UNTESTABLE-no-comparable/0 vs PASS 33/37, comp 105 | Kuna returns an EMPTY body for the 554-byte function: "warn: funcboundflow: fall-through reached the next function entry; truncating flow here" — no code emitted at all. |
| 0x082df6c8 | UNTESTABLE-no-comparable/0 vs PASS 29/44, comp 122 | Candidate does not return at the 300000 cap where the original completes (invalid instruction on the all-zero case) — control flow mis-decode. |
| 0x0834615c | DIVERGENT/8 vs IDENTICAL/35 | Kuna invents a 5th pointer argument (a4) and copies from it; the true function has 4 args and its copy source is a frame slot above its saved area. Kuna also drops the return value (void -> return 0; true function returns the callee result, or a0 on early exit). |

Rule (a) as fixed in advance requires no control regression
WITHOUT a named reason; 7 of 10 regressions carry a named
structural reason, 3 are "no reason found" semantic
mis-decodes. Rule (a) is therefore NOT cleanly met.

## Frontier — rule (b): gate-passing Kuna candidates, 1 of 30

Gate-passing = IDENTICAL, or PASS-coverage-partial with
coverage strictly greater than the standing partial and
0 divergent.

- 0x082c0b84 (no-candidate): PASS-coverage-partial-13/15,
  comparable 81 — standing has no candidate (coverage 0).
  COUNTS.
- 0x0821e264 (coverage-partial): PASS 8/9, comparable 87 —
  standing ledger partial is also 8/9; not strictly greater.
  Does not count.
- 0x082ae4fc (coverage-partial): PASS 8/15, comparable 86 —
  standing 8/15; not strictly greater. Does not count.
- 0x082d2f44 (coverage-partial): PASS 2/3, comparable 58 —
  standing 2/3; not strictly greater. Does not count.
- No IDENTICAL frontier candidate.

Frontier passing count = 1 of 30 (< the fixed >=3 threshold).
Rule (b) NOT met.

## Failure classes, frontier records not counting toward rule (b) (29 = 3 gate-passing at equal standing coverage, listed above, + 26 below)

- DIVERGENT (semantic mis-decode, comparable > 0): 0x08274ef8
  (34), 0x082375c4 (1), 0x0828cc18 (2), 0x0835b754 (71).
- UNTESTABLE-no-comparable-cases (candidate fails the base
  case, or does not return at cap): 0x081d1f6c, 0x081ff7fc,
  0x082b4bc0, 0x082b6b98, 0x082f91f0, 0x0830f8ae, 0x08311d3a,
  0x08312904, 0x083139d0, 0x0834ec1c.
- UNTESTABLE-compile-fail (Kuna output not valid C after
  mechanical adaptation only): 0x081ca000, 0x082584ec,
  0x0825fa8c, 0x0832fd1a, 0x0836457c, 0x081d9ddc, 0x08362ad4,
  0x081d9d16, 0x081ee8ee.
- UNTESTABLE-link-bind-fail-undefined-symbol (Kuna emits
  pseudo-symbols the binder cannot map: CARRY4,
  UnsignedDoesSaturate): 0x081ca1ac, 0x0835b036.
- UNTESTABLE-kuna-no-function-definition: 0x081eb5fc.

## Verdict under the fixed rules

NOT ADOPT-WORTHY: rule (a) not cleanly met (10/10 controls
regress, 3 without a named reason) and rule (b) not met
(1 of 30 frontier gate-passing, threshold >=3). Nothing lands
in the ledger; no conversion recorded; standing pipeline
untouched; Kuna candidates exist only under cwork/pw/cand/.
