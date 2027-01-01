# RESULTS-PY — ae2run optimisation round 2: memory + CPU, kernel-inspired (Task PY)

Charter: the maintainer's order 2027-01-01 21:37 CET — "Keep optimizing
even further, push every lever" / "Both memory and cpu usage btw" /
"Look at the linux kernel source code for inspiration/ideas".
Branch `py-opt` off px-mem tip 860f3ea5b. Shards: P0-W1-KERNEL.md,
P0-W2-CPUPROFILE.md, P1-W3-RESULTS.md, P1-W4-RESULTS.md,
P2-W5-RESULTS.md (all in decomp/cwork/py/). Nothing flashed, nothing
published, no ledger changes. Production binary never overwritten;
the production switch remains the maintainer's call on these numbers.

Final binary: md5 `50897a933dba8910075f87d5e991efa4` (deterministic
across two build.sh --v2 builds), pinned non-canonically at
`~/workspace/airreps/py-scratch/ae2run-v2-py-final`, **ADMITTED** fresh
(parity 8/8, fail probe 36/0).

## The headline

Round 1 (PX) bought memory with CPU and nobody had measured the price.
Round 2 measured it, attributed it to one cap, and replaced the static
trade with the kernel's own answer — a shrinker: the cache sizes to
its working set when the host has memory, and releases when it doesn't.

- PX's session CPU tax is **100% the wincache byte cap** (A/B: wincache
  uncapped alone → 8.83 s of PX's 44.0 s daemon CPU; ORIG_CACHE
  uncapped alone → 44.0 s; its cap costs 0.0 s).
- No eviction policy beats a too-small cache: the session working set
  is 43–48 fill sets ≈ 576 MiB, and a cyclic sweep over a working set
  larger than the cache misses ~100% at every cap from 96–384 MiB.
  Sizing is the fix; policy is not.
- Final config (pressure-adaptive): session40 daemon CPU **9.68 s** at
  the high end (≈ production 7.85–8.83 s) with a 635 MB ceiling, or
  **43.48 s** at the low end with a 135 MB ceiling (≈ PX's 150 MB) —
  chosen live by host pressure, both ends reproduced under forced modes.
- Warm daemon, re-measured against the retuned caps, now wins:
  **0.40 s daemon CPU per repeat control vs 1.95 s fresh (−79%)**.
- Concurrency cap re-derived for the new worst case: **N=2**
  (2 × (652 + 115) = 1,534 MB ≤ 2,000 MB budget, guaranteed without
  relying on the shrinker reacting; N=3 = 2,301 MB ✗). Landed as the
  client default with its proof.

## Kernel idea inventory (W1; Linux 7.4.0, sparse tree
~/workspace/tools/src/linux, read-only; mechanisms adapted, no GPL
code copied — full inventory in P0-W1-KERNEL.md)

14 mechanisms verified in source, 7 promising. What was actually used:

| Kernel mechanism | ae2run problem | Outcome |
|---|---|---|
| Shrinker registry (mm/shrinker.c — moved out of vmscan.c in 7.4) | caches sized for one regime, host pressure varies | **USED**: pressure-adaptive wincache cap (§Config) |
| Workingset refault model (mm/workingset.c) | cap sized below the working set thrashes | **USED as the sizing law**: 576 MiB = measured working set |
| SLUB per-CPU sheaves (mm/slub.c, slub_percpu_sheaves) | thread-local Unicorn pools + unbounded TB cache | Partially: TB flush bound (below); pool restructure not attempted |
| malloc_trim / MADV_FREE page return (mm/madvise.c contracts) | allocator holds the high-water mark after eviction | **USED**: malloc_trim(0) at job boundaries, −12.4 MB peak-then-idle |
| PSI (kernel/sched/psi.c) as a pressure signal | caps blind to host state | Adapted: the shrinker reads /proc/meminfo MemAvailable directly (no second poller; the supervisor's PSI remains the outer control) |
| Fork / copy-on-write (mm/memory.c, kernel/fork.c) | per-instance startup + image copies | **REJECTED on measurement**: startup is 8 ms = 0.25% of the control job; the image is 2.59 MiB — nothing material to share |
| KSM dedup (mm/ksm.c) | identical pages across instances | Not used: PSS ≈ RSS in PX's profile — instances share ~nothing, so there is nothing to dedup |
| THP (mm/huge_memory.c) | big read-only regions | Not used: the image is 2.59 MiB; no region justifies 2 MiB pages |
| memcg limits | hard per-group memory bound | Not applicable: this cell delegates no memory controller (host-controls record) |
| Page cache / readahead (mm/filemap.c, mm/readahead.c) | file data handling | Exonerated by PX's profile: 99.3% of peak was private anonymous, file-backed 1.8 MB |

## CPU profile ranking (W2; medians, ≥3 reps, serial under batch-run;
no perf binary and perf_event_paranoid=4 — rusage + /proc + daemon
elapsed_ms + protocol timing, all black-box)

1. **Daemon job execution in long sessions** — dominated by memo
   eviction recompute at PX caps (see attribution above). Single-record
   workloads show no PX-vs-production gap.
2. **Re-translation / first-touch tax**: identical job cold 38–58 ms
   daemon vs 1.4 ms warm repeat — ≈35–55 ms per job shape, ~10.8 ms
   per distinct in-session case. Captured by the warm daemon (§Levers).
3. **Driver fixed cost** ≈0.95 s wall / 1.12–1.23 s CPU per
   fn_diff_test.py invocation (imports only 0.12 s; rest is derivation
   + candidate compile + serialisation). Compile cache cut it 14%.
4. **Daemon startup**: 8 ms, 0.25% of the control job — a non-problem;
   it killed the fork and pre-spawn levers before they were built.
5. Execution loop proper: ≤4% headroom — not attacked.

Named long workloads: slowest record 0x081ca518 full corpora (PX
6.11 s / prod 7.08 s) and the 40-record single-daemon session
(session40, 2,350 jobs) — the session is where every big number lives.

## Levers, each with its numbers (Phase 1 + 2)

KEPT:
- **Pressure-adaptive wincache cap** (cover.rs, no new unsafe/deps):
  nominal 576 MiB; effective 48 MiB when MemAvailable < 2 GiB;
  re-read ≤ once per 1,024 inserts or 5 s; AE2RUN_WINCACHE_MODE=
  high|low|auto (default auto); unreadable /proc/meminfo → fail HIGH
  + log once. Forced-mode session40 reproduces both static ends
  (high 9.68 s / 635,308 kB; low 43.48 s / 134,600 kB). An auto run
  under real pressure (MemAvailable 1.15–1.48 GiB) spent the whole
  session in LOW on a single log line; later auto daemons logged
  576 MiB when pressure lifted — both branches exercised live.
- **ORIG_CACHE 128** (PX's change, kept): its cap costs 0.0 s CPU;
  512 was rejected from variant B's numbers.
- **TB flush every 64 pooled runs** (both pool run loops): the
  vendored unicorn-engine 2.1.5 bindings expose ctl_flush_tb only —
  no ctl_set_tb_cache exists to call. Session40 peak at PX caps
  148,288 → 136,464 kB, CPU unchanged.
- **malloc_trim(0) at job boundaries** (glibc FFI already in-tree,
  SAFETY-commented, no new deps): returns 12.4 MB the allocator
  otherwise holds after a peak; no-op when nothing was evicted.
  MADV_FREE not applicable — the wincache arena is a heap Vec.
- **Compile cache, default now ON** (client; content-hash disk cache
  over both compile legs, 512-entry bound, atomic rename;
  AE2RUN_CCACHE=0 opts out): raw compile 0.101 s → 0.000 s on a hit,
  identical output sha; driver CPU 1.29/1.26 s → 1.07/1.11 s median
  (−0.18 s, −14%) on the control; re-proven byte-identical on the
  final binary before the flip (commit 4d0b5c3), opt-out verified
  byte-identical after it.
- **Warm daemon** (client --warm-server, AE2RUN_WARM=1, one flock
  slot, 60 s idle timeout, loud fallback to private spawn): isolation
  proven in Phase 1 (40-job warm log byte-identical to fresh,
  interleave clean, kill −9 recovery clean). At PX caps it saved ≈0
  (evictions re-paid the tax); at the retuned caps it saves **1.55 s
  daemon CPU per repeat invocation (−79%)**, RSS flat at 483,952 kB,
  no creep. Idle exposure: 630,944 kB held after a 40-list session,
  flat while idle, fully released at timeout. **Recommendation: flip
  the warm default ON as a follow-up** — not flipped here: it changes
  the chain's process shape (a resident daemon between invocations)
  and rides with the production-switch decision, not under it.

REJECTED:
- **Static wincache caps as the operating point** (any fixed value):
  48 MiB costs 35.2 s/session of CPU; 576 MiB costs ~500 MB of
  ceiling. The adaptive cap dominates both.
- **Fork/CoW pre-initialised parent** (lever d): 8 ms startup,
  2.59 MiB image — measured, not argued.
- **ORIG_CACHE 512**: rejected from variant B (no CPU to buy back;
  the memory is real).

PARKED:
- **Cross-process shared/persistent TB cache** (lever h): no
  vendored-Unicorn support story, no verdict proof passed, and the
  warm daemon already captures the in-session translation reuse.
  Revisit only if the warm default is rejected.
- **Pool restructure** (sheaf-style shared pools): the TB flush
  bounds the growth that was measured; restructuring thread-local
  pools is a larger change than the residual justifies.

## Final configuration + arithmetic

Daemon: adaptive wincache (576/48 MiB by pressure) + ORIG_CACHE 128
+ TB flush /64 runs + malloc_trim at job boundaries.
Client: compile cache ON by default; warm daemon available opt-in
(flip recommended); concurrency cap **N=2** (client default changed
3→2, commit d0ba56b, with the proof below).

Cap arithmetic (worst case = high mode, no reliance on shrinker
latency): 2 × (652 MB daemon ceiling + 115 MB driver) = **1,534 MB
≤ 2,000 MB** ✓. N=3 = 2,301 MB ✗ — it would stand only if the
shrinker always reacted before the third daemon peaked; its re-read
interval (≤1,024 inserts / 5 s) is exactly why it is not relied on.
Cap proof (final binary, production client path): 4 concurrent
drivers → max live daemons **2**, max summed RSS **1,317,104 kB**,
kill −9 of a slot holder → the queued driver proceeded unaided, all
survivors IDENTICAL. Measured reality (1,317 MB) sits below the
arithmetic worst case (1,534 MB), as it did for PX.

## Three-column before/after (same /proc method; reused cells cite
their shard; walls on this box are contention-shaped — CPU and RSS
are the decision numbers)

Control job (0x0834615c, corpora a, fresh daemon per invocation):

| | Production | PX | PY final |
|---|---|---|---|
| Peak RSS | 487,716 kB | 103,884 kB | 485,704 kB (high mode) |
| PSS at peak | ≈ RSS (PX P0) | ≈ RSS | 484,074 kB |
| Daemon CPU | ~1.9–2.0 s class (W2/W5 fresh range) | same class | 1.95 s |
| Verdict | IDENTICAL [a:35] | IDENTICAL | IDENTICAL |

The control is a single-record job: the wincache working set never
fills, so PY-high ≈ production on RSS and CPU, PY-low ≈ PX. The
columns diverge where sessions lengthen:

Session40 (40 records, 2,350 jobs, one daemon):

| | Production | PX | PY final (high / low) |
|---|---|---|---|
| Daemon CPU (job-time /proc) | 7.85 s (W2) | 44.0 s (W3) | 9.68 s / 43.48 s (W5) |
| Wall | 19.47 s (W2) | 42.46 s (W2) | contention-shaped; see P2-W5 |
| Peak RSS | ~699 MB (W2) | ~148–150 MB | 635,308 kB / 134,600 kB |
| PSS at peak | — | — | 636,011 kB (high) |

Burst (10 sequential control invocations): production 25.56 s wall,
PX 29.60 s (W2). PY's lever here is compositional: compile cache
−14% driver CPU per invocation, and the warm daemon (opt-in) cuts
daemon CPU per repeat control to **0.40 s from 1.95 s**.

Reading the table honestly: PY does not beat production on both axes
at once in a single static regime — no configuration measured does.
It matches production's CPU when memory is plentiful and PX's
memory when it is not, switches between them on a live signal, and
adds the driver-side and warm-daemon CPU wins on top. That is the
combined-footprint minimum the measurements support.

## Proof (fail-closed legs, all green — P2-W5)

- Control fresh on the final binary: IDENTICAL [a:35].
- 40-job full log diff vs the production log: **EMPTY on three
  routes** (fresh spawn, warm daemon, compile cache), exit code 1
  both, including the pre-existing 0x081cae68 DIVERGENT reproduced
  exactly. The log diff is the CPU-side control: verdict-relevant
  outputs byte-identical.
- Fresh admission: **ADMITTED** — parity 8/8, fail probe 36/0. (The
  first attempt was rejected on sample size because py-wt's
  untracked corpora were incomplete; provisioned the standing way
  from fork-rewrite, no threshold touched, re-run admitted.)
- Cap proof: above.
- Any verdict delta would have stopped the landing; there was none.

## Residuals, named

- USE_TICK map grows ~32 B per distinct case — unbounded by name,
  negligible slope, no cap.
- Thread-local Unicorn pools scale with thread count, not session
  length; bounded by the TB flush only in the TB dimension.
- Session creep at the final config is bounded fill to the ~652 MB
  arithmetic ceiling in high mode (636,308 kB measured) — the cap
  bounds concurrency; in low mode the ceiling is ~150 MB.
- Probe daemon (ae2run_probe.py) remains outside the cap and the
  warm shape; bare idle-after-init RSS 5,368 kB; its job peak was
  not measured.
- Warm daemon idle holding cost: up to ~631 MB for ≤60 s after a
  heavy session (the price of the −79% repeat CPU); bounded by the
  idle timeout, released in full at expiry.
- Shrinker latency: the pressure re-read is throttled (≤1,024
  inserts / 5 s); a pressure spike inside that window is absorbed
  by the N=2 sizing, not by the shrinker.
- Driver still pays git-subprocess recovery costs (0.906 s cumulative
  in W4's profile, not cut — a safe cache key needs all-refs state;
  named, small).
- Session40 daemon CPU spread across reps: 9.68–15.14 s (host
  contention + PSS sampling) — the forced-mode ends, not the spread,
  are the load-bearing numbers.

## Landing

On branch py-opt: daemon changes (cover.rs adaptive cap; runner.rs
TB flush + trim — PX's caps inherited), client changes (compile
cache default ON, warm server available, cap default 2), the
admitted pin at ~/workspace/airreps/py-scratch/ae2run-v2-py-final.
Switching the production path to this binary, and flipping the warm
default, are the maintainer's calls on these numbers. The campaign
(PR/PU/PW) stays paused.

Token-savers (task totals, worker reports + coordinator):
rtk 92 calls, ctx 2 calls.

## Addendum (coordinator, at push)

The branch's first push was rejected by GitHub's 100 MB file limit:
W2 had committed three captured-corpus artefacts (two at 295.52 MB,
one at 18 MB) under decomp/cwork/py/p0w2/. The unpushed branch
history was rewritten to drop exactly those three paths; a copy of
the captured corpus is retained on disk at
~/workspace/airreps/py-scratch/p0w2-artefacts/jobs.jsonl and the
corpus is regenerable via the committed p0w2/capture.py. No source,
report, or measurement file was touched by the rewrite.
