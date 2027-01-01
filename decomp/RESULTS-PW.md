# RESULTS-PW — Kuna evaluation trial: NOT ADOPT-WORTHY

Answer first: **Kuna does not earn a place in the conversion
pipeline.** On a fixed 40-record sample judged only by our own
gates, every one of the 10 controls gated worse with a Kuna
candidate than with the standing Ghidra-derived candidate, and
only 1 of 30 frontier records yielded a gate-passing Kuna
candidate (the bar fixed in advance was ≥3). It is also far
slower per record than our headless Ghidra batch on the same
box. Full evidence: `decomp/cwork/pw/SHARD-PW-P1.md`,
`results.jsonl`, `results.csv`, raw outputs in
`decomp/cwork/pw/kuna/`, adapted candidates in
`decomp/cwork/pw/cand/`. Nothing landed in the ledger; the
standing pipeline is untouched.

## What was tested

- Kuna pinned release **1.1025** (linux-x86_64), binary sha256
  `56fd648de4e9035419a4ce5885e9fe94f554c0e8a1776af7ee7314a50dc0c516`,
  tarball sha256 `675a08ef7685e11a64b2765858fca5949915c0b686660afc63e8f109e0b3dde0`;
  source clone `~/workspace/tools/src/kuna` @ `3a2995d4ef92`
  (Apache-2.0). No telemetry; runs fully offline, locally.
- Raw-segment route proven in Phase 0 (`decomp/SHARD-PW-P0.md`):
  `kuna decompile <bin> <addr> --raw-image --target ARM:LE:32:v8:default --base 0x08122000 --isa thumb`
  against the pipeline's own firmware image. Trap recorded:
  target `ARM:LE:32:v4t:default` silently mis-decodes Thumb-2
  (exit 0, wrong C) — banned.
- Candidates were adapted mechanically only (`adapt.py`, rules
  R1–R5, no hand-fixing) and gated with the standing fn_diff
  chain on the production Rust daemon.
- Sample (fixed in advance, from the origin/main ledger):
  10 controls / 15 coverage-partial / 10 no-candidate /
  3 fragment-of-unit / 2 unit-head-asm.

## Engine consistency (step 0) and the mid-trial host move

The trial straddled the production engine switch. The 2
records completed pre-pause on the outgoing binary (md5
32ef6f1f…) were re-gated on the round-2 production binary
(md5 `04d1e0385d22b83848f9284b2d49307e`): **no verdict change**
(0x081d1f6c UNTESTABLE/0 → same; 0x08274ef8 DIVERGENT/34 →
same, identical fail details). All 40 records therefore stand
on one engine. Mid-trial the VM/host changed (hostsig
45258db9… → ce3fd053…); the same binary was freshly admitted
on the new host under the standing procedure (fail probe
36/0, no threshold touched). One binary for the whole trial;
admission proven on both hosts.

## The 40 records

Ghidra timing: one headless batch for all 40
(`ghidra_decompile.py --addresses --force`, base 0x081CA000,
segment verified byte-identical to the trial image slice):
**40 ok, 0 failed, batch wall 16 s total**. The tool reports
no per-record seconds, so no per-record Ghidra figure exists —
the batch total is the figure, labelled as such. Kuna seconds
are per-record wall under the same host conditions (load
~1.6–3.7, parallel workstreams under the N=2 daemon cap);
Kuna total **1006.8 s**, gate total **290.8 s** over 40
records. (The two pre-pause records took 145–154 s each under
the heavier load of that day; on the new host the range was
10–50 s per record. Either way: Kuna per-record wall is one
to two orders of magnitude above the Ghidra batch's average.)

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
| 0x081eb5fc | coverage-partial | — | — | UNTESTABLE-kuna-no-function-definition | 32.12 | — | ledger: comp 111 / blocks 7/9 |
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
| 0x081ca000 | no-candidate | 0 | 0/0 | UNTESTABLE-compile-fail | 35.07 | 0.42 | ledger: no candidate |
| 0x082584ec | no-candidate | 0 | 0/0 | UNTESTABLE-compile-fail | 29.71 | 0.21 | ledger: no candidate |
| 0x082b4bc0 | no-candidate | 0 | 0/5 | UNTESTABLE-no-comparable-cases | 29.19 | 11.19 | ledger: no candidate |
| 0x082c0b84 | no-candidate | 81 | 13/15 | PASS-coverage-partial-13/15 | 10.24 | 3.65 | ledger: no candidate |
| 0x0830f8ae | no-candidate | 0 | 0/1 | UNTESTABLE-no-comparable-cases | 10.0 | 3.3 | ledger: no candidate |
| 0x08311d3a | no-candidate | 0 | 0/1 | UNTESTABLE-no-comparable-cases | 10.18 | 1.3 | ledger: no candidate |
| 0x08312904 | no-candidate | 0 | 0/1 | UNTESTABLE-no-comparable-cases | 9.86 | 0.4 | ledger: no candidate |
| 0x083139d0 | no-candidate | 0 | 0/1 | UNTESTABLE-no-comparable-cases | 10.24 | 0.74 | ledger: no candidate |
| 0x0832fd1a | no-candidate | 0 | 0/0 | UNTESTABLE-compile-fail | 10.05 | 0.03 | ledger: no candidate |
| 0x0835b036 | no-candidate | 0 | 0/0 | UNTESTABLE-link-bind-fail-undefined-symbol | 10.09 | 0.06 | ledger: no candidate |
| 0x081d9ddc | fragment-of-unit | 0 | 0/0 | UNTESTABLE-compile-fail | 9.99 | 0.04 | ledger: no candidate / blocks 0/90 |
| 0x082b6b98 | fragment-of-unit | 0 | 0/2 | UNTESTABLE-no-comparable-cases | 18.4 | 2.44 | ledger: no candidate / blocks 39/63 |
| 0x08362ad4 | fragment-of-unit | 0 | 0/0 | UNTESTABLE-compile-fail | 10.09 | 0.03 | ledger: no candidate / blocks 11/14 |
| 0x081d9d16 | unit-head-asm | 0 | 0/0 | UNTESTABLE-compile-fail | 10.25 | 0.03 | ledger: no candidate / blocks 0/90 |
| 0x081ee8ee | unit-head-asm | 0 | 0/0 | UNTESTABLE-compile-fail | 11.97 | 0.03 | ledger: no candidate / blocks 9/18 |

## Verdict under the rules fixed in advance

**Rule (a) — controls: NOT cleanly met.** All 10 Kuna
candidates gate worse than the standing candidate re-gated in
the same session. Seven regressions carry named structural
reasons (return value dropped on a void-ified signature,
0x081d20bc and 0x0834615c; undefined `struct_0` type emitted
with no definition, 0x082512ac and 0x0827801c; subscripts on a
bare address constant, 0x08202988; an empty body emitted for
a 554-byte function after a fall-through warning, 0x082c6f90;
non-return at the instruction cap, 0x082df6c8; an invented
5th pointer argument, 0x0834615c). Three are semantic
mis-decodes with no single structural defect isolated
(0x08216b64, 0x0827117c, 0x0829552c) — "no reason found".

**Rule (b) — frontier: NOT met.** Gate-passing = IDENTICAL,
or coverage strictly greater than the standing partial with
0 divergent. Exactly **1 of 30** qualifies: 0x082c0b84
(no-candidate; PASS 13/15, comparable 81, where the standing
pipeline has no candidate at all). Three coverage-partial
PASSes (0x0821e264 8/9, 0x082ae4fc 8/15, 0x082d2f44 2/3)
exactly match standing coverage — not strictly greater, so
they do not count. No frontier candidate reached IDENTICAL.
Threshold was ≥3.

**Verdict: NOT ADOPT-WORTHY.** No integration shape is
recommended. The failure classes across the 26 non-counting
frontier records: 4 DIVERGENT (semantic mis-decode), 10
no-comparable (base case failed or non-return), 9
compile-fail (output not valid C after mechanical adaptation
only), 2 link-bind failures on pseudo-symbols Kuna invents
(CARRY4, UnsignedDoesSaturate), 1 no-function-definition.

Scoped remark, not a recommendation to adopt: the single
genuine yield, 0x082c0b84's candidate, sits in
`decomp/cwork/pw/cand/` if the conversion line ever wants to
take it up under its own tranche discipline — this trial
records no conversion and lands nothing. One success in ten
no-candidate attempts, at Kuna's per-record cost, does not
justify a standing second-opinion route.

## Plain summary

We asked whether a second decompiler could crack records our
Ghidra pipeline couldn't, judged by our own gates. On our
bare-metal Thumb-2 segments it could not: its C is regularly
not compilable as emitted, it drops return values and invents
arguments, it mis-decodes semantically on records Ghidra gets
right, and it is much slower than the batch route we already
have (1,006.8 s of Kuna wall for 40 records vs a 16 s Ghidra
batch for the same 40). Its headline benchmark claims are for
hosted binaries; they did not transfer to our workload. The
question is answered with evidence; the trial is closed.

Token-savers: rtk ~20 calls, ctx 0 calls (coordinator
synthesis: small outputs direct, shard read in full; worker
reported rtk ~18, ctx 0).
