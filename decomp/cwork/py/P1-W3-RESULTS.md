# P1-W3 — memo-cap A/B + retune, TB-cache bound, page return, session creep (Task PY Phase 1)

Answer first: PX's 3.6× session40 CPU tax is **100% the wincache
48 MiB cap, 0% the ORIG_CACHE cap**. The session40 wincache
working set is ~48 sets × 12.02 MiB ≈ 577 MiB; every byte cap
below that thrashes at full cost (LRU on a cyclic sweep: the
refault distance exceeds the cache, so the coldest set is
always the next one needed — the kernel workingset lesson,
measured). Final config: **wincache 576 MiB, ORIG_CACHE 128
(unchanged), TB flush every 64 pooled runs, malloc_trim every
64 jobs**. Session40 daemon CPU 44.0 s → **8.69 s**, median job
~13 ms → **2.95 ms**, at peak RSS 148 MB → **636 MB**. Verdicts
identical (control + full 40-job log diff empty).

Method note: the box was heavily contended during this run
(load spikes >7; W4 and other work in parallel). Wall/job
round-trip sums vary ±2× between reps; **daemon CPU
(/proc utime+stime, polled 5 ms) is stable to ±0.3 s** and is
the headline CPU metric. RSS = /proc peak, W2/PX method.
Harness: `p1w3/sess.py` (capture.py subprocess + /proc poll),
`p1w3/trimtest.py`. Experimental binary md5 `ba69e30d…`
(env-tunable caps, one build for all A/B configs); final
binary md5 `37e35d8043c3134a331bc155adea5d37`, pin
`~/workspace/airreps/py-scratch/ae2run-v2-py` (non-canonical).

## 1. A/B separation (session40, 2,350 jobs, one daemon)

| config | daemon CPU s | job median ms | peak RSS kB |
|---|---|---|---|
| PX (win 48, orig 128) | 44.37 / 43.67 | 13.56 / 12.11 | 148,288 |
| A: win uncapped (2048 MiB), orig 128 | 8.83 / 8.83 | 3.57 / 3.09 | 652,092 |
| B: win 48, orig 2048 | 44.07 / 43.90 | 13.41 / 11.62 | 189,640 |

Attribution: wincache cap = 44.0 − 8.8 = **35.2 s of the
35.2 s gap (100%)**. ORIG_CACHE 128→2048 = **0.0 s**
(44.07/43.90 vs 44.37/43.67, inside ±0.3 s noise) and costs
**+41 MB RSS** — in session40 ~290 orig entries are ever
live, so 128-entry clear-at-bound almost never fires on a
reused entry. (Variant A emulates production wincache
behaviour — 144-set LRU — by a byte cap that never binds in
this workload: distinct sets ≈48 < 144, same thing.)

## 2. Retune sweep (wincache byte cap, orig 128)

| cap MiB | daemon CPU s | peak RSS kB | note |
|---|---|---|---|
| 48 (PX) | 44.0 | 148,288 | full thrash |
| 96 | 44.5 | 197,376 | full thrash |
| 192 | 44.9 / 44.5 | 298,784 | full thrash |
| 384 | 41.6 | 482,316 | full thrash |
| 448 | 15.1 | 553,576 | partial (tail sets fit) |
| 512 | 14.6 | 617,332 | partial |
| **576** | **9.29** | **652,128** | **working set fits** |
| 640 | 9.17 | 651,976 | = uncapped |
| 2048 | 8.83 | 652,092 | = uncapped |

No smooth trade exists: caps ≤384 MiB are strictly bad
(full CPU tax, most of the RSS anyway at 384). The cliff is
512→576 MiB, i.e. the working set is 43–48 sets.

Combined-footprint arithmetic (peak RSS × daemon CPU,
MB·s, lower better): 48 MiB → 6,512; 384 → 20,051;
448 → 8,310; 512 → 9,008; **576 → 6,064**; uncapped → 5,738
but with a 1.69 GiB worst case (144 sets × 12.02 MiB — the
production exposure PX was chartered to kill). 576 MiB is
the smallest cap that fits the measured working set and
keeps a hard bound: worst case = 576 MiB of fills, by
construction, vs 1,730 MiB production.

**Pick: wincache 576 MiB, ORIG_CACHE 128.** ORIG 512 was
not built as a separate candidate: B proved the 128→2048
step is worth 0.0 s, so any intermediate bound is worth
≤0.0 s and +RSS; rejected on B's numbers, not on taste.

Phase 2 cap derivation input: per-daemon ceiling is now
**652 MB measured / ~660 MB arithmetic** (576 fills + ≤19 MB
orig (128 × ~146 KiB) + ~35 MB pools/TB + 22 MB idle ≈
652 MB ✓). Under PX's 2,000 MB total budget with the 115 MB
driver: N=3 → 3 × (652+115) = **2,301 MB > 2,000 ✗**;
N=2 → **1,534 MB ≤ 2,000 ✓**. Either Phase 2 re-derives
N=2 for this config, or keeps the 48 MiB config at N=3
(3 × 265 = 795 MB, CPU tax 35 s/session40). That is the
real remaining trade, stated with both ends measured;
this worker lands the 576 config as the daemon default.

Control-workload cost of the pick, stated plainly: control
peak RSS 483,928 kB on the final binary (PX 103,884;
production 487,716) — the control's own working set is
~40 sets, so a working-set-sized cache spends ~production
RSS there too. Single-record workloads show no CPU gap
either way (W2).

## 3. TB-cache lever (charter (a)) — KEPT, as flush

Bindings check first: vendored unicorn-engine 2.1.5 exposes
**no TB-cache size ctl** (`ctl_set_tb_cache` does not exist
in the bindings or the sys crate). Available: `ctl_flush_tb`
and `ctl_remove_cache` (already used per-range). So the
only bound is a periodic flush. Implemented at the two pool
build sites' run loops (`runner.rs` VmaPool::run,
`cover.rs` CovPool::run — the audit's two sites), every N
pooled runs, env `AE2RUN_TB_FLUSH_EVERY`, default 64.

Session40, PX caps held constant to isolate the pool layer:

| flush | daemon CPU s | peak RSS kB |
|---|---|---|
| off (PX) | 44.0 | 148,288 |
| every 512 | 47.8 | 140,764 |
| **every 64** | **43.9** | **136,464** |

−11.8 MB peak at every-64, CPU inside noise (±4 s on wall
sums, daemon CPU 43.9 vs 44.0). The feared re-translation
tax (W2: 35–55 ms cold per job shape) does not appear at
session scale: flushes land at run boundaries and the
records' TBs are small; the tax is buried under the
wincache term in this workload. Kept at 64 with the final
config re-measured in §6 (daemon CPU 8.69 s — no regression
vs 9.29 s for 576 alone, inside noise).

## 4. Page return (charter (c)) — KEPT, malloc_trim

No allocator swap (no new deps): glibc `malloc_trim(0)` via
a 3-line FFI declaration in `main.rs` (SAFETY comment at the
call: no pointer args, allocator-owned pages only), called
at job boundaries, env `AE2RUN_TRIM_EVERY`, default 64 jobs.
Wincache arena is heap `Vec<u8>`, not mmap-backed, so
MADV_FREE does not apply to it.

Peak-then-idle test (`trimtest.py`: 140 captured control
jobs over the raw protocol, RSS sampled after jobs / +2 s
idle / after 1 trigger job / +2 s idle), wincache 48 MiB
(evictions active):

| | after jobs kB | after trigger+idle kB |
|---|---|---|
| trim off | 105,952 | 105,952 |
| trim every 1 | 93,576 | 93,580 |

**−12.4 MB returned** that the allocator otherwise holds at
the high-water mark indefinitely. At wincache 576 nothing
is evicted during the control replay, so there is nothing
to return (487,584 kB flat, both arms — trim is a no-op
when no free top-of-heap exists, as expected). CPU cost:
none measurable (final session40 daemon CPU in §6 includes
trim at 64). Kept.

## 5. Session creep (charter (b)), final config

Session40 on the final binary: peak **636,308 kB**, and
every component of it is now a named bound:

- wincache fills ≤ 576 MiB (byte cap, §2)
- ORIG_CACHE ≤ 128 entries ≈ ≤19 MB
- TB caches: flushed every 64 pooled runs per pool (§3)
- pools themselves: ~35 MB residual (PoolBufs + Unicorn
  host floor), per-thread

Growth is bounded fill, not creep: RSS rises to the
working-set ceiling (~652 MB arithmetic, 636 MB measured)
and stops. PX-config creep for comparison was
148 MB at 40 jobs and still rising ~1–2 MB/distinct job
from the TB layer; that term is the one §3 flushes.

Still unbounded, by name: (i) `USE_TICK` HashMap in
wincache — one u64 per distinct case index, unbounded in
count, ~32 B/entry, negligible but not capped; (ii) pool
instances are thread-local — total pool memory scales with
driver thread count (`jobs_par`), not with session length;
(iii) nothing else found: zero_window cache holds ≤3
entries (one per distinct window size, 3 exist).

## 6. Verdict safety (final binary, md5 37e35d80…)

- Control `0x0834615c --corpora a`: **IDENTICAL [a:35]**,
  peak 483,928 kB, wall 2.45 s.
- Session40 (final, all levers at defaults): daemon CPU
  **8.69 s**, job-sum 8.99 s, median job **2.95 ms**, wall
  24.68 s, peak RSS **636,308 kB**. (PX: 44.0 s / ~13 ms /
  148 MB. Production, W2: job-sum 7.85 s / 699 MB.)
- 40-job list full log on the final binary vs the
  production log recorded by PX
  (`~/workspace/airreps/px-scratch-w1/growth.log`): **diff
  empty**, exit code 1 both, including the pre-existing
  `0x081cae68 DIVERGENT`.

## Source changes (commit 531078f22, branch py-opt)

- `cover.rs`: wincache byte cap 48 → 576 MiB + env override
  `AE2RUN_WINCACHE_MIB`; CovPool TB flush hook.
- `runner.rs`: ORIG_CACHE bound env override
  `AE2RUN_ORIG_CACHE` (default 128 unchanged); `tb_flush_every`
  (default 64); VmaPool TB flush hook.
- `main.rs`: `malloc_trim` FFI + `maybe_trim` at job
  boundaries (default every 64 jobs, `AE2RUN_TRIM_EVERY`).
- `p1w3/sess.py`, `p1w3/trimtest.py`: harnesses. Raw
  per-config outputs in `p1w3/out-*/sess.json` (untracked).

Skipped / not checked: ORIG_CACHE 512 as a standalone build
(rejected from B's numbers, §2); smarter wincache eviction
(no policy beats a cyclic sweep larger than the cache —
the fix is sizing, §2); MADV_FREE (arena is not mmap-backed,
§4); per-thread pool sharing (named residual, §5, not in
this charter's levers). Fresh admission + concurrency-cap
re-derivation are Phase 2.

Token-savers: rtk 11 calls, ctx 0 calls
