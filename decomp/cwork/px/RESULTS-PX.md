# RESULTS-PX — ae2run memory optimization (Task PX)

Charter: the maintainer's order 2027-01-01 20:41 CET — pause everything,
fix the tooling's memory first, ae2run first. Shards: P0-W1-PROFILE.md
(measured profile), P0-W2-CODEAUDIT.md (source audit), P1-W3-RESULTS.md
(caps + regression + measurements), P2-W4-RESULTS.md (admission + cap).
Branch px-mem. Nothing flashed, nothing published, no ledger changes.
Production daemon binary never overwritten.

## What the memory was (measured, Phase 0)

Reference workload: the chain's own formed gate,
`fn_diff_test.py 0x0834615c --corpora a` → IDENTICAL [a:35].
One driver process spawns one daemon (pipe child); per-process /proc
accounting is exact. Production daemon (md5 32ef6f1f…):

- Idle after spawn (in-driver): 22 MB. Single-job peak: **487,560 kB RSS**,
  99.3% private anonymous, PSS ≈ RSS (nothing shared — every concurrent
  instance pays in full), file-backed 1.8 MB. The firmware image file is
  2.59 MiB; page-cache/mmap theories exonerated by the numbers.
- Growth: **+212,500 kB over 40 jobs, no plateau** (step +144,548 kB on
  first sight of a new record class, then ~2.6–5.1 MB/job). An aged
  foreign daemon measured read-only at **1,609,224 kB RSS**.
- Python driver alongside: ~115 MB RSS each.

Convicted, ranked (source audit, file:line in P0-W2):

1. **wincache seeded fills** (cover.rs) — process-global memo of
   deterministic RAM fills, bounded only at 144 case-sets × 12.02 MiB
   = **1.69 GiB worst case**. Alone explains the observed band.
2. **ORIG_CACHE** (runner.rs) — up to 2,048 retained orig-run snapshots
   × ≥146 KiB ≈ **292 MiB worst**, cliff-clear only.
3. Thread-local Unicorn pools (~49.4 MiB host floor/thread × ≤4 threads)
   + a TB cache no ctl call ever bounds — the residual layer.

## What changed (Phase 1 + 2)

Daemon (commit eac28b7a2, 2 files +30/−18, no new deps, no new unsafe):

- `cover.rs`: wincache set-count bound → **byte cap 48 MiB**, whole-LRU-set
  eviction on insert. Zero-window sharing untouched.
- `runner.rs`: ORIG_CACHE clear-at-bound **2,048 → 128 entries**.

Both are pure memoisation caps: fills are a pure function of
(window, case) (mt.rs:183-194) and ORIG_CACHE misses recompute via the
same `run_vma_filled` — eviction forces deterministic recomputation,
never different bytes. Argument + code citations in P1-W3 §1.

Client (commit fe7a89afd, `decomp/tools/gl/ae2run_client.py` +72/−3):

- **Concurrency cap**: flock slot semaphore in `_spawn`,
  `~/.cache/ae2run-slots`, **N=3** default (`AE2RUN_MAX_DAEMONS`
  override, defensively parsed). Excess drivers queue with a loud
  stderr notice; the flock dies with the driver — no PID files, no
  stale cleanup. Respawn releases the old slot exactly once.

New binary: `build.sh --v2` (x86-64-v2 stamp), md5
`8a6e785d4e6c602df627bb85d322375e`, pinned non-canonically at
`~/workspace/airreps/px-scratch/ae2run-v2-px`.

## Before / after (same /proc method, same reference test)

| Per-instance RSS | Production | Optimised | Delta |
|---|---|---|---|
| Control job peak | 487,716 kB | **103,884 kB** | −78.7% |
| 40-job ceiling | 700,048 kB | **147,396 kB** | −78.9% |
| Idle | 22 MB (in-driver) | unchanged | ~0 |

Target ≤ ~300 MB peak per instance: **met, ~196 MB to spare.**
The Unicorn TB-cache ctl variant was not attempted — the chartered
decision rule triggers it only if the capped peak stayed > ~300 MB.

## Proof the verdicts did not move (fail-closed legs, all green)

- Control, fresh on both binaries: `IDENTICAL [a:35]` both.
- 40-job list (control ×5 + 35 distinct) on the new binary: full log
  `diff` vs the production binary's recorded log = **empty**, including
  the one pre-existing `0x081cae68 DIVERGENT` and exit code 1.
- **Fresh admission: ADMITTED** — parity 8/8 ok, fail probe 36
  comparisons / 0 mismatches. (First attempt rejected on a tree-state
  sample-size condition — px-wt lacked the untracked fp-band1/ + fv/
  corpora; provisioned from the main tree at identical paths, untracked,
  no gate or threshold touched; then admitted.)
- Cap proof, 6 concurrent control drivers: max live daemons **3**,
  max summed RSS (daemons + drivers) **650,612 kB = 635 MB** at every
  sample, all 6 `IDENTICAL [a:35]`, completion in two waves.
  Kill −9 of a slot-holding driver: the queued 4th driver proceeded
  with zero manual cleanup and finished IDENTICAL.

## Concurrency arithmetic (the cap's sizing)

```
3 x (daemon allowance 400 MB + driver 115 MB) = 1,545 MB <= 2,000 MB
```

The 400 MB allowance covers the measured 147 MB 40-job ceiling plus
~250 MB of creep headroom. Measured reality under the cap test was
635 MB total for 6 queued drivers — a third of the budget.

## Residuals, named with numbers

- **Per-session creep**: ~1–2 MB per distinct job remains (pools/TB
  layer) — 147 MB at 40 jobs. The cap bounds concurrency, not session
  length: a single very long session can still pass its 400 MB
  allowance. If that ever matters, the next lever is the TB-cache ctl
  at the two pool builds (unattempted, per the decision rule).
- **Probe daemon**: `ae2run_probe.py` spawns a second, separate daemon
  per driver process, outside the cap's slots.
- **Driver footprint**: ~115 MB RSS per Python driver, unchanged;
  inside the cap arithmetic (3 × 115 MB counted).
- **Landing**: the caps + cap live on branch px-mem; the admitted pin
  is at px-scratch. Switching the production path to the new binary is
  the parent's/maintainer's call on these numbers (rebuild via
  `build.sh --v2` + standing admission on the landed tree).

Token-savers (task totals, from worker reports + coordinator):
rtk 65 calls, ctx 2 calls.
