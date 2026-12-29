# RESULTS-MW2 — Task MW Spike 2: coverage-guided harness fuzzing
(Fuzzware / afl-unicorn pattern). Continuation run, 2026-12-29.
Worktree: `~/workspace/airreps/mw2-wt`, branch `mw2-work`.

## Inherited vs redone

Inherited from the predecessor agent (killed mid-run by a runtime
restart; all of it on disk, nothing re-derived):

- `mw2_fuzz.py` (the coverage-guided loop) and `mw2_replay.py`
  (the daemon replay scorer), complete.
- `mw-spike12-sample.json` (the 20-record sample, copied from
  `decomp/cwork/mw-spike12-sample.json`), `xval-population.json`,
  `RESULTS-MW-phase1.md`.
- Fuzz loop results for the first 5 sample records
  (`fuzz-results.json` + `fuzz-run.log` lines 1–5) and the 5
  winning seeds they produced (`seeds/`).
- The `fp-band1/` and `fv/` corpora provisioned in the worktree
  (untracked; used by the chain tooling, not committed here).
- A daemon build (`mw2-daemon-build.log` at `decomp/cwork/`)
  killed mid-compile — no binary existed.

Redone / completed in this run:

- Fuzz loop for the remaining 15 records (the script resumes:
  it skips records already in `fuzz-results.json`). Loop totals
  below are the merged 20.
- The ae2run daemon build in-worktree (native build completed
  and stamped, md5 `28db555cf5830b5206031c602b34e7a5`; see the
  daemon saga below) and the x86-64-v2 build that was finally
  admitted and used (md5 `51ad2e046334ba7131a94dbae42a9a86`).
- Daemon cross-validation (gv_admit) and the daemon replay of
  all 15 winning seeds.

## The pre-registered rule (RESULTS-MW.md, SPIKE 2, verbatim)

> ### SPIKE 2 — coverage-guided harness fuzzing (Fuzzware/afl-unicorn pattern). RULE, pre-registered:
> Same 20 records, same budget class (≤ 20 CPU-min per record,
> ≤ 7 CPU-hours total). Mutations constrained to entry-state fields
> the function actually reads (access-trace-derived where available;
> otherwise the formed profile's field structure), coverage objective
> = the record's uncovered blocks. Same scoring as Spike 1 (daemon
> replay green). **ADOPT if ≥ 10 of 20 records score within budget.**

Scoring (Spike 1 definition, incorporated by reference): a record
scores if ≥1 of its named uncovered blocks is exercised by a
produced entry-state seed that replays GREEN through the daemon
gate (`ft_formed.run_case`: candidate-vs-stock comparable, no
failure) AND the daemon coverage runner confirms the original
enters the target block under the same case. The fuzz loop
generates seeds only; it adjudicates nothing (Python-adjudication
ban untouched).

## Method as run

Per record: block map + ladder baseline coverage re-derived with
the chain's own derivation (`gen_band.Func` + `ft_formed.derive` /
PROFILES ladder); entry state = the record's formed profile case;
read set derived from an access trace of the baseline runs
(Fuzzware input-space reduction — every one of the 20 records
resolved to `access-trace`, the formed-profile fallback was not
needed); AFL-style coverage-guided mutation constrained to the
read set plus entry argument registers, on a persistent Unicorn
harness snapshotted at function entry (decomp-tools venv,
unicorn 2.1.4, capstone 5.0.9, stock bytes). Loop wall budget
420 s/record (the predecessor's default), iteration cap 100,000.
Winning seeds were written in the chain's case format
(`seeds/seed_<record>_<block>.json`) and replayed through
`mw2_replay.py` against the candidate compiled from the record's
HM probe source in the HM chain configuration.

## Daemon build and cross-validation (the long pole)

The box presented three different CPU-flag sets across reboots
(hostsig values `45258db9…`, `c9b9d560…`, `ce3fd053…` observed),
which invalidates `-march=native` daemon stamps at each flip
(the chain's GV fail-closed design working as intended), and
host memory pressure from concurrent work repeatedly OOM-killed
the daemon mid-job during gv_admit (each death surfaces as
`ae2run daemon died mid-job and recovery failed:
EOFError('ae2run daemon closed the job channel')` — the actual
printed rejection line, preserved in `gv-admit.log`,
`gv-admit-v2.log`, `gv-admit-v2b.log`, `gv-admit-v2c.log`).
The native in-worktree build DID pass gv_admit in full once
(`gv-admit3.log`: 8/8 parity, fail probe 36/36) before its stamp
was invalidated by a hostsig flip and a recovery `cargo clean`.
The binary finally used is the in-worktree x86-64-v2 build
(build.sh `--v2` recipe; CMakeCache evidence in
`daemon-build-v2.log` shows the `cc-v2` wrapper reached the
sys build; the build was resumed after a reboot without the
script's clean step, using the script's exact env, and stamped
with `ae2run_host.py stamp … v2`; md5/CMakeCache/stamp/admission
evidence in `daemon-v2-evidence.txt`). Its required-flag set
(pni/ssse3/sse4_1/sse4_2/popcnt) is covered under every observed
hostsig presentation, so it survives the flips. Admission was
recorded with the chain's own `ae2run_host._record_admission`
after the manual gv_admit pass below (the same call `admit()`
makes on success); `ensure_binary()` then resolves to it.

Final gv_admit run on the v2 daemon, as printed
(`gv-admit-v2d.log`, complete):

```
parity 0x0828e88e ok
parity 0x082ba8f8 ok
parity 0x081cb500 ok
parity 0x081cba16 ok
parity 0x081cb512 ok
parity 0x081cbca4 ok
parity 0x081cb26c ok
parity 0x081cb2d4 ok
fail probe ok: 36 comparisons, 0 mismatches
gv_admit: ADMITTED /home/hatch/workspace/airreps/mw2-wt/decomp/tools/ae2run/target-v2/release/ae2run
```

## Fuzz loop output, as printed (`fuzz-run.log`, complete)

```
0x0822ec34 total=14 ladder_cov=5 iters=54724 new=['0x0822ec68', '0x0822ec6e', '0x0822ec80', '0x0822ec90', '0x0822ecce', '0x0822ece2'] targets_hit=['0x0822ecce', '0x0822ece2'] cpu=2.6m
0x0827f430 total=12 ladder_cov=7 iters=150 new=['0x0827f49e', '0x0827f4e0'] targets_hit=['0x0827f49e'] cpu=0.02m
0x0821c144 total=6 ladder_cov=4 iters=25205 new=['0x0821c198'] targets_hit=['0x0821c198'] cpu=0.83m
0x082eb220 total=4 ladder_cov=2 iters=8 new=['0x082eb22c', '0x082eb234'] targets_hit=['0x082eb234'] cpu=0.0m
0x0821c55c total=7 ladder_cov=5 iters=8239 new=['0x0821c58c'] targets_hit=[] cpu=0.48m
0x081fce0c total=7 ladder_cov=7 iters=6769 new=[] targets_hit=[] cpu=0.51m
0x081dea30 total=13 ladder_cov=9 iters=5090 new=['0x081dea72', '0x081dea90', '0x081deaa8'] targets_hit=['0x081deaa8'] cpu=0.22m
0x08347db0 total=7 ladder_cov=6 iters=29 new=['0x08347e00'] targets_hit=['0x08347e00'] cpu=0.01m
0x082fd7cc total=14 ladder_cov=13 iters=26352 new=['0x082fd85c'] targets_hit=['0x082fd85c'] cpu=0.94m
0x08214604 total=8 ladder_cov=7 iters=4871 new=[] targets_hit=[] cpu=0.65m
0x081e39c4 total=7 ladder_cov=6 iters=258 new=['0x081e39f4'] targets_hit=['0x081e39f4'] cpu=0.03m
0x081ea4a8 total=10 ladder_cov=10 iters=2860 new=[] targets_hit=[] cpu=0.45m
0x08282bac total=5 ladder_cov=4 iters=32 new=['0x08282bd4'] targets_hit=['0x08282bd4'] cpu=0.01m
0x082e1c4c total=21 ladder_cov=10 iters=740 new=['0x082e1e38', '0x082e1f90', '0x082e2042', '0x082e20bc', '0x082e213e', '0x082e21ee', '0x082e222c', '0x082e22e0'] targets_hit=['0x082e22e0'] cpu=0.55m
0x0827b7fc total=7 ladder_cov=7 iters=3875 new=[] targets_hit=[] cpu=0.5m
0x081edfc0 total=6 ladder_cov=3 iters=22760 new=[] targets_hit=[] cpu=0.37m
0x08348960 total=15 ladder_cov=8 iters=21902 new=['0x0834896e', '0x08348974', '0x08348976', '0x0834898e', '0x083489da', '0x083489de'] targets_hit=[] cpu=0.51m
0x083531d0 total=5 ladder_cov=4 iters=22264 new=['0x083531e0'] targets_hit=['0x083531e0'] cpu=0.36m
0x0829bd40 total=4 ladder_cov=2 iters=3 new=['0x0829bd62', '0x0829bd6c'] targets_hit=['0x0829bd62', '0x0829bd6c'] cpu=0.0m
0x08229fe0 total=17 ladder_cov=16 iters=17 new=['0x0822a05a'] targets_hit=['0x0822a05a'] cpu=0.01m
done 20 records
```

Loop totals: 206,148 iterations; 37 previously-uncovered blocks
exercised in the loop, of which 15 are named target blocks, hit
on 13 of 20 records; 15 winning seeds persisted. Loop CPU
9.05 min total (predecessor 3.93, this run 5.12).

## Daemon replay output, as printed (`replay-run.log`, complete)

```
0x081dea30:0x081deaa8 pass block_hit SCORED
0x081e39c4:0x081e39f4 pass no-hit not-scored
0x0821c144:0x0821c198 pass block_hit SCORED
0x08229fe0:0x0822a05a pass block_hit SCORED
0x0822ec34:0x0822ecce pass block_hit SCORED
0x0822ec34:0x0822ece2 pass block_hit SCORED
0x0827f430:0x0827f49e pass block_hit SCORED
0x08282bac:0x08282bd4 fail block_hit not-scored
0x0829bd40:0x0829bd62 pass block_hit SCORED
0x0829bd40:0x0829bd6c pass block_hit SCORED
0x082e1c4c:0x082e22e0 nonreturn block_hit not-scored
0x082eb220:0x082eb234 pass no-hit not-scored
0x082fd7cc:0x082fd85c pass block_hit SCORED
0x08347db0:0x08347e00 pass block_hit SCORED
0x083531d0:0x083531e0 pass block_hit SCORED
replayed 15 seeds, 11 scored
```

Non-scoring seeds, with the daemon's own detail
(`replay-results.json`): 0x081e39c4 and 0x082eb220 replay `pass`
(candidate comparable) but the daemon coverage runner does not
confirm the target block under the seed case (the loop's
Unicorn hit does not reproduce under the daemon coverage
harness); 0x08282bac hits the block but the case FAILs
(`r0 differs` — the mutated entry state reaches the block with
a candidate-divergent result, so the seed is not a valid
coverage case); 0x082e1c4c hits the block but the case is
`nonreturn` ("did not return (instruction cap or wild
branch)").

## Per-record table

Uncovered = the record's HM standing uncovered blocks (the
named targets). CPU-min = loop CPU + replay CPU for the record
(daemon build/admission is arm infrastructure, accounted
separately below). All 20 records are inside the ≤20 CPU-min
per-record cap (max 2.60).

| Record | Uncovered blocks | Loop iters | New blocks hit in loop (targets) | Daemon replay | CPU-min |
|---|---|---|---|---|---|
| 0x081dea30 | 0x081deaa8 | 5,090 | 3 (0x081deaa8) | pass + hit — SCORED | 0.23 |
| 0x081e39c4 | 0x081e39f4 | 258 | 1 (0x081e39f4) | pass, no-hit — not scored | 0.03 |
| 0x081ea4a8 | 0x081ea4d6 | 2,860 | 0 | no seed | 0.45 |
| 0x081edfc0 | 0x081edfd6 | 22,760 | 0 | no seed | 0.37 |
| 0x081fce0c | 0x081fce58, 0x081fce66 | 6,769 | 0 | no seed | 0.51 |
| 0x08214604 | 0x0821463c | 4,871 | 0 | no seed | 0.65 |
| 0x0821c144 | 0x0821c198, 0x0821c1bc | 25,205 | 1 (0x0821c198) | pass + hit — SCORED | 0.83 |
| 0x0821c55c | 0x0821c5ce | 8,239 | 1 (none target) | no seed | 0.48 |
| 0x08229fe0 | 0x0822a05a | 17 | 1 (0x0822a05a) | pass + hit — SCORED | 0.01 |
| 0x0822ec34 | 0x0822ecce, 0x0822ece2 | 54,724 | 6 (both) | pass + hit ×2 — SCORED | 2.60 |
| 0x0827b7fc | 0x0827b81a | 3,875 | 0 | no seed | 0.50 |
| 0x0827f430 | 0x0827f49e | 150 | 2 (0x0827f49e) | pass + hit — SCORED | 0.02 |
| 0x08282bac | 0x08282bd4 | 32 | 1 (0x08282bd4) | fail (r0 differs) — not scored | 0.01 |
| 0x0829bd40 | 0x0829bd62, 0x0829bd6c | 3 | 2 (both) | pass + hit ×2 — SCORED | 0.00 |
| 0x082e1c4c | 0x082e20fe, 0x082e22e0 | 740 | 8 (0x082e22e0) | nonreturn — not scored | 0.57 |
| 0x082eb220 | 0x082eb234 | 8 | 2 (0x082eb234) | pass, no-hit — not scored | 0.00 |
| 0x082fd7cc | 0x082fd858, 0x082fd85c | 26,352 | 1 (0x082fd85c) | pass + hit — SCORED | 0.94 |
| 0x08347db0 | 0x08347e00 | 29 | 1 (0x08347e00) | pass + hit — SCORED | 0.01 |
| 0x08348960 | 0x083489c0 | 21,902 | 6 (none target) | no seed | 0.51 |
| 0x083531d0 | 0x083531e0, 0x08353248 | 22,264 | 1 (0x083531e0) | pass + hit — SCORED | 0.36 |

## Arm totals and verdict

- **Records scored: 9 of 20** (0x081dea30, 0x0821c144,
  0x08229fe0, 0x0822ec34, 0x0827f430, 0x0829bd40, 0x082fd7cc,
  0x08347db0, 0x083531d0).
- **Newly-exercised blocks scored through the daemon: 11**
  (the 15 loop target-hits minus 2 pass-but-no-hit,
  1 fail, 1 nonreturn).
- Measured CPU: fuzz loop 9.05 min + replay 0.03 min =
  **9.08 CPU-min** for the arm's per-record work.
- Daemon build + admission CPU (arm infrastructure, estimated
  from build/admission logs and process times): ≈75 CPU-min
  across two completed builds (native ~20, v2 ~15), ~40
  CPU-min of killed partial builds/recovery attempts, and
  seven gv_admit attempts (~11 CPU-min total). Predecessor's
  spend inside these figures: 3.93 CPU-min of loop time plus
  an estimated ~10 CPU-min (sample/artefact preparation and
  the killed first daemon build).
- **Arm total ≈ 85 CPU-min estimated, inside the ≤7 CPU-hour
  (420 CPU-min) cap; every record inside the ≤20 CPU-min cap.**
- **Verdict: 9/20 < 10/20 — Spike 2 does NOT meet its
  pre-registered ADOPT bar.** Coverage-guided fuzzing is
  cheap per record (median 0.37 CPU-min) and found seeds for
  13/20 records in the loop, but 4 of those records' seeds did
  not survive daemon replay (2 coverage-confirmation misses,
  1 comparable-fail, 1 nonreturn), leaving 9. Per the
  pre-registered head-to-head rule, the arm's rate is
  11 scored blocks / 9.08 measured CPU-min of loop+replay
  work (≈73 blocks per CPU-hour on that basis; ≈7.8 blocks
  per CPU-hour counting all arm infrastructure CPU).
