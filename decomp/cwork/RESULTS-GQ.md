# RESULTS-GQ — research-driven ae2run optimisation pass

Task GQ (2026-12-24). Input: the prioritised 16-row table in
`~/workspace/research_notes/rust-unicorn-daemon-performance-20261224-1125/report.md`,
applied to the ae2run daemon in the brief's order (items 1–7
below). Method per item: isolated measurement on the standard
adjudicated sample (gn_e2e's 6 records: parity.build_sample(14)[:6],
verify stage = semantic_check_vma cases=128 + block_coverage),
medians of ≥3 repeats, kept only if the gain measures real;
anything touching semantics is gated on the parity campaign
(GL parity + GM fail probe + GN mutation battery).

Contention caveat (every number): ~1.5 shared cores, other
tranches in flight on the box throughout; load average ~2.7–2.9
at session start. Absolute times move with contention; A/B
deltas are taken back-to-back on the same sample.

Inherited state (RESULTS-GN): three job types (semantic /
pair / cover), parity-exact and mutation-battery-green;
run_vma pre-mapped (demand-fill retired on correctness
grounds); orig-side memoisation + in-daemon seeded fills
kept. GN e2e verify stage: Python 73.3–81.9 s/record →
Rust 26.3–42.3 s/record. GN deliberately deferred instance
reuse pending its own parity campaign — item 2 is that
campaign.

## Baseline (pre-GQ, this session)

gn_e2e.py (GN's method: verify stage per record, Python vs
daemon, same 6 records, all outputs agree=True):

| record | Python | ae2run (GN build) |
|---|---|---|
| 0x0828e88e | 78.6 s | 43.1 s (daemon cold start) |
| 0x082ba8f8 | 75.4 s | 28.4 s |
| 0x082d9650 | 73.3 s | 27.5 s |
| 0x082eb4c8 | 74.0 s | 29.1 s |
| 0x081cb500 | 77.2 s | 26.4 s |
| 0x081cba16 | 76.5 s | 27.8 s |

Python 73.3–78.6 s/record (GN: 73.3–81.9 — reproduced).
Daemon steady state 26.4–29.1 s/record, median 27.8
(GN: 26.3–42.3 — reproduced). Measurement note for every
A/B below: repeated identical jobs in one daemon process
hit GN's orig-side memoisation (reps 2+ of the same record
run at ~17–19 s), so item A/Bs use single passes in fresh
daemon processes (gn_e2e's shape), steady-state records
2–6, unless stated otherwise.

## §1 Item 1 — mapping layout + TB discipline

### Audit (code reading, before any change)

Map order as inherited — runner::run_vma_filled:
IMG_WINDOW 16 MB → RAM 0x0/16 KB → RAM 0x0400_0000/8 MB →
RAM 0x1400_0000/4 MB → stack 64 KB → scratch 64 KB →
sentinel 4 KB → (entry-regs page 4 KB) → demand pages 4 KB
mapped mid-run by the MEM_INVALID hook / poke fallback.
cover::run_cov_traced: IMG_WINDOW → RAM windows in the same
16 KB → 8 MB → 4 MB order → stack → scratch → sentinel →
poke-fallback pages.

**Finding: the layout violates the issue-#2523 workaround.**
The 8 MB and 4 MB regions are mapped *after* the 16 KB
region — exactly the "larger region mapped after a smaller
one" shape that can make two regions share a ram_addr range,
after which guest stores to the data region invalidate the
code region's TBs (reporter: 549,198 invalidations/100 s,
zero with largest-first mapping). Our code TBs live in the
16 MB image window (mapped first — safe), but the RAM
windows hold data the functions read/write heavily, and
the collision direction depends on which pair of regions
shares an offset; with fresh instances per run the exposure
is per-run retranslation cost, and under item 2's pooling
(persistent TBs) it becomes a standing correctness-adjacent
hazard. Fix is free: map strictly descending by size
everywhere, identical layout for every job.

TB discipline audit:
- No `ctl_flush_tb` call exists anywhere in the crate
  (grep: zero hits) — nothing flushes the TB cache per job;
  today instances are per-run fresh, so TBs die with the
  instance (the cold-translate cost item 2 attacks).
- Host-side code rewrites in a live instance: today, none
  can go stale — image + code overlay are written before
  the first emu_start of a fresh instance, i.e. before any
  translation exists. The one mid-run host-write class is
  the call model's writes/abs_writes (applied inside the
  code hook) — identical writes at identical points in the
  Python runner on the same Unicorn, so any TB staleness
  there is Python's own behaviour, mirrored exactly.
  Under pooling (item 2), the per-run code-overlay rewrite
  DOES land in a live, TB-warm instance: ctl_remove_cache
  over the overlay range (+ any image-window page a host
  API write touched) becomes mandatory there and is part of
  the item-2 design.

### Change

Both runners now map the identical region set strictly
largest-first: image window 16 MB → RAM 8 MB → RAM 4 MB →
stack 64 KB → scratch 64 KB → RAM 16 KB → sentinel 4 KB;
per-run extras (entry-regs page, demand pages, poke-fallback
pages — all 4 KB) still map last, mid-run. The regions do
not overlap, so map order is not guest-visible; fills,
snapshot and hook logic are untouched.

### Measurement

Single-pass rs-only (gq_e2e_rs.py, fresh daemon per run,
steady-state records 2–6 medians): GN layout 27.8 s/record
(baseline above); new layout, two runs: 31.3 and 29.1
s/record. **No measurable delta** — the runs overlap the
baseline inside the contention noise band (±~10% on this
box); if the ram_addr collision occurs in our layout at
all, its cost is below this sample's noise floor, and
Unicorn exposes no TB-invalidation counter through the
safe API to count it directly (ctl_request_cache is a
per-address lookup, not a counter).

**Verdict: KEPT** — not as a measured speedup (none is
claimed) but as zero-cost correctness insurance: it is the
documented workaround for an open upstream bug in our
exact Unicorn version, and it becomes load-bearing under
item 2, where TBs persist across jobs in a pooled instance
and a shared ram_addr range would let routine data stores
evict code TBs for the pool's whole lifetime.

## §2 Item 2 — instance pooling (GN's deferred lever)

### Research design, and what the box said

The research's design: pool instances, map once; per job
restore via `uc_ctl_context_mode(UC_CTL_CONTEXT_MEMORY)`
CoW context_save/restore with pre-allocated contexts;
plain context_restore alone is registers-only, memory
must ride the CoW mode. unicorn-engine 2.1.5 exposes
everything needed (ctl_set_context_mode, context_alloc/
save/restore, ctl_remove_cache, reg_read/write_batch,
mem_map_ptr), and its own test suite demonstrates the
CoW pattern. That design was implemented first for both
runners (baseline context after setup + a per-case
context saved after the seeded fills for run_vma, so a
differential's second side skips the 12 MB fill rewrite).

**It segfaults.** The daemon died with SIGSEGV inside a
pooled cover job, deterministically within ~5 cases of a
128-case job, at varying points in the next case's setup.
Bisection (each step on the real daemon + the real
0x0828e88e cover job):

- hooks off entirely -> the job survives;
- CODE hook only (no MEM_INVALID) -> survives;
- MEM_INVALID hook only -> segfaults;
- end-of-case unmaps of hook-mapped pages disabled ->
  still segfaults (one case earlier);
- overlay ctl_remove_cache disabled -> still segfaults;
- a standalone micro-test cycling CoW save/restore over
  the same region sizes with host fill writes + a trivial
  guest snippet and NO hooks -> 40 cycles clean.

So the toxic combination on Unicorn 2.1.4 is: **CoW
context_restore + executions whose MEM_INVALID hook maps
pages mid-run.** The snapshot's region bookkeeping does
not survive regions appearing after the save. (This is
the same Unicorn region-bookkeeping family as item 1's
issue #2523.) The CoW design was abandoned on this
evidence; RESULTS-GQ records it as a negative result with
the reproduction path (the cover job above) so a future
Unicorn bump can re-test it cheaply.

### Shipped design: pooled instances, manual reset

No uc_context anywhere. One pooled instance per hook
shape (run_vma plain / run_vma env-advance / cover),
created once with the item-1 layout, image loaded, hooks
installed once. Per run, the fresh-instance state is
re-established explicitly (checklist in the pool code
comments in runner.rs/cover.rs):

- registers: the reset set captured at pool build
  (RESET_REGS: R0–R12, SP, LR, PC, S0–S31, FPSCR, FPEXC,
  CPSR, APSR) is written back, then the run's entry writes
  land exactly as on a fresh instance;
- RAM windows rewritten with the case's fills (zero_ram
  included — the previous run's dirt is overwritten
  wholesale); stack re-zeroed; scratch rewritten + zero
  tail;
- image window: pages the guest wrote (new MEM_WRITE hook
  ranged over the image window — the only hook the item
  adds, and it dispatches only on image-window writes) or
  a host-side write touched (pokes, call-model writes,
  env-advance write; tracked via note_host_write at each
  host-write site) are restored to pristine bytes and
  ctl_remove_cache'd;
- the code overlay is rewritten per run + its range
  ctl_remove_cache'd before running (item 1's rule);
- pages mapped during the run (demand ledger +
  poke-fallback / entry-regs pages) are unmapped again;
  the sentinel page is rewritten with the return stub;
- recycle after a Fault-classified run (run_vma), after
  an emu_start error (cover), after any pool-internal
  failure, and every 8192 runs; a pool-internal failure
  before the verdict falls back to the fresh path for
  that run instead of inventing a verdict.
  AE2RUN_POOL=0 disables pooling (the campaign below was
  also A/B'd against it during development).

Refactor note: the fresh path and the pools share the
hook installation, the poke application and the snapshot
code (factored out of run_vma_filled / run_cov_traced,
which are otherwise byte-for-byte the pre-GQ logic); the
refactor alone was gated on gn_e2e (6/6 agree) before any
pool code ran.

### Parity campaign (the gate)

First pooled campaign caught a real stale-state bug
before any numbers counted: the code overlay was written
over the previous run's longer code, so bytes past the
current code's end held the previous side's bytes where a
fresh instance holds pristine image bytes — and functions
read those bytes as literal pools (`ldr [pc, ...]`).
Convicted on 0x081cf1f4 case 21 (orig r0 0x63 = its entry
value, via a bl path taken only with the corrupted
literal; Python: both sides 0x0) plus raw-o_regs drift
from case 1 on 0x081cba16 / 0x081cee80. Fix (both pools):
restore the pristine image pages over the whole overlay
span before writing the code, and ctl_remove_cache the
whole touched pages. The entry-regs page write is now
also host-write-tracked for the case where its page is
already mapped inside the image window.

Full campaign on the fixed build:

- **GL parity (46 records, forced fresh): 46/46, zero
  mismatches** — verdicts, details, and per-case raw
  snapshots (o_regs and every compared field) identical
  to Python. The campaign daemon was OOM-killed twice
  mid-run on this crowded box (see §6: the daemon's
  ~1.5 GB working set is GN's wincache bound, not the
  pools) and the run was completed by resuming; every
  record's comparison is self-contained.
- **GM fail probe: 36/36 MATCH** (every injected
  register/SP/memory divergence convicted identically by
  Python and the pooled daemon).
- **GN mutation battery: semantic 240 mutants
  (171 Python-convicted), pair 320 case-rows, cover 640
  case-rows — 0 disagreements** in all three modes, on
  verdicts, details and full per-case traces.

### Measurement

Single-pass rs-only (gq_e2e_rs.py, fresh daemon per pass,
3 passes; steady-state records 2–6, per-record medians):
13.1/14.4/14.1, 10.7/12.5/11.3, 11.8/12.4/11.2,
14.2/14.6/14.4, 6.9/11.2/10.6 s → steady-state median
**≈11.8 s/record, vs 27.8 post-GN (≈2.4×) and ≈75.7
Python (≈6.4×)**. The daemon-bench micro number moves
less (50 same-case run_vma: 148 ms fresh vs 128–146 ms
pooled) because the bench's per-run cost is dominated by
the snapshot's 12 MB window readback/compare, which
pooling does not touch — the e2e win comes from instance
setup, image reload and TB retranslation across 256 runs
per record, which the bench's single-function loop
understates.

**Verdict: KEPT.** Pooling ships as the default
(AE2RUN_POOL=0 reverts to per-run fresh instances,
byte-identical semantics either way per the campaign).

## §3 Item 3 — hook audit

Audit (code reading): both runners install a per-instruction
CODE hook, and both are load-bearing, not incidental:

- run_vma's CODE hook IS the execution model: callee
  abstraction (PC:=LR at every out-of-span address), the IT
  guard, and arrival tracking for the FAULT_EQ registry.
  Removing it changes the semantics the whole programme's
  parity rests on.
- cover's CODE hook produces the compared output itself
  (the per-instruction hit set; the GN mutation battery
  compares full hit sets). A BLOCK hook would report block
  entries, not instruction hits — a different result, not
  a conversion.
- Both emu_start calls pass `count = cap` (40000, or the
  record's raised cap). Micro-bench (examples/hookbench.rs,
  ~600-instruction hot loop, 40 runs each): no hook +
  count=0: 0.9 µs/run (1.42 ns/insn); count=40000 alone:
  3.2 µs/run (5.30 ns/insn); empty CODE hook: 3.2 µs/run;
  span-shaped hook: 3.2 µs/run. **Passing a count costs
  exactly what a CODE hook costs** (the research FAQ's
  claim, confirmed on the pinned version: the count path
  IS the per-instruction path), the hook body itself is
  free at this scale, and the count cannot be dropped —
  DidNotReturn verdicts are defined by it, and Python
  passes the same count.
- The remaining hooks are event-driven (MEM_INVALID on
  faults only, MEM_READ only in the env-advance shape) or
  ranged (the MEM_WRITE hook item 2 added dispatches only
  on image-window writes).

Ceiling arithmetic: at ~3.9 ns/insn of dispatch tax and a
40000-instruction cap, the hook costs at most ~0.16 ms of
a ~10 ms median pooled run (~46 ms mean on the e2e
sample). **Verdict: nothing to convert; the hooks are the
model. Closed as audited, with the tax quantified.**

## §4 Item 4 — mem_map_ptr backing buffers

Where FFI copies remain per pooled run: the 12 MB window
fills (mem_write in) and the snapshot's 12 MB window
readback (mem_read + compare). Isolated copy costs
(examples/copybench.rs): mem_write 12 MB ≈ 3.0–3.3 ms,
mem_read 12 MB ≈ 3.6–3.7 ms. But the in-situ phase split
of a pooled run (256 runs of 0x081cf1f4, temporary
instrumentation, since removed) says the copies are not
where the time is:

- setup (reset regs + fills write + overlay + stack/
  scratch + pokes + entry regs): **median 0.99 ms**
  (mean 3.14 ms — early-case wincache generation);
- emu + snapshot: median 9.0 ms;
- cleanup (image restore + unmaps + stub): median
  0.01 ms — the item-2 reset bookkeeping is nearly free.

So the fill write costs ~0.5 ms in situ (the copybench
number is a cold-region worst case), and the only real
mem_map_ptr target is the snapshot readback (~2–4 ms of
the ~9 ms emu+snapshot block). Capturing it means
ptr-backed pool windows plus a pool-specific snapshot
(the campaign-proven take_snapshot reads via the engine)
and a second parity campaign to re-prove it — for a
~5–10% e2e effect at best. **Verdict: DROPPED as not
large** (the brief's own threshold), with the numbers
recorded. The bigger snapshot lever, if a future pass
wants one, is a write-tracked snapshot (read back only
guest-dirtied window pages instead of all 12 MB); it
changes compared-data provenance and needs its own
campaign, so it is named here, not smuggled in.

## §5 Item 5 — build configuration

**(a) unicorn-engine features: already optimal.**
Cargo.toml already carries
`default-features = false, features = ["arch_arm"]` with
opt-level 3, fat LTO, codegen-units 1, panic = "abort".
Verified, no change.

**(b) target-cpu: no measurable delta.** Three builds of
the identical source — generic (shipped), x86-64-v3,
native — A/B'd on the standard sample (single passes,
fresh daemons, verdicts and coverage checked identical
in every run). Steady-state per-record times overlap
completely (generic passes: 10.6–15.9 s; v3: 11.2–14.3;
native controlled re-run: 10.7–16.1). As the research
predicted, rustflags do not cross into the statically
linked Unicorn C archive, and the Rust fraction is too
small to move the e2e number. **Verdict: keep generic**
(portable, and the research's SIGILL warning about
native on other hardware stands).

Measurement-integrity note: three isolated passes (the
first native run, the PGO training run, the first
PGO-use run) showed records 3–6 collapsing to ~4.1–4.7 s
each (~57–60 s per set vs the usual ~83–101 s), with
verdicts and coverage still exact. The collapse did not
reproduce for the same binaries under back-to-back
control (native re-run: normal band; PGO-use phase-split
re-run: sem 10.9–14.7 s/record, normal band), and a
same-binary A/B is the only comparison this box's
contention leaves standing. The readings are recorded
here as an unexplained box-state artefact, NOT credited
to any build variant.

**(c) PGO: the documented workaround works; no gain
measured.** GL's attempt died in the unicorn-engine-sys
build script. With the research's W1 recipe — `--target
x86_64-unknown-linux-gnu` (so RUSTFLAGS stay out of the
host build scripts), absolute profile directory,
separate target dir — the instrumented build completed
(3m09s), a training pass over the standard sample
produced profiles, rustc's own llvm-profdata merged
them, and the profile-use build completed (3m14s). Its
controlled measurement sits in the same band as generic
(above). Expected gain was only 5–15% of the Rust
fraction; on this box that is inside the noise.
**Verdict: not adopted** (no profile data or flags are
committed; the recipe is recorded here for a future,
quieter benchmarking pass). W3 (pre-built libunicorn)
was not needed — W1 sufficed — and is not attempted.

**(d) BOLT: skipped as a researched verdict.** The
research puts BOLT's expected gain at ≈0 for
JIT-dominated workloads (the hot code is Unicorn's
generated TBs, not the daemon's own text). Recorded as
a deliberate skip, not an omission.

**Item 5 net: the shipped build configuration is
unchanged.**

## §6 Item 6 — allocators (LD_PRELOAD): no winner, stock glibc kept

mimalloc 2.1.7 and the snmalloc shim were built from
source (neither is packaged on this box) and preloaded
into the daemon — the only route that reaches Unicorn's
C allocations, since the Rust `#[global_allocator]`
does not cover them (research).

Daemon bench (50 pooled run_vma + window generation;
3 runs each, medians):

| allocator | wall | peak RSS |
|---|---|---|
| stock glibc | 6.89 s | 509 MB |
| mimalloc 2.1.7 | 7.90 s | 508 MB |
| snmalloc shim | 7.30 s | 511 MB |

Standard-sample e2e passes (one each, daemon peak RSS
polled via VmHWM): stock 63.2 s / 1,545 MB; mimalloc
56.4 s / 1,579 MB; snmalloc 50.3 s / 1,569 MB. All three
e2e passes landed in the fast box-state band described
in §5, so their absolute times are not comparable to
the §8 table or cleanly to each other; the bench —
interleaved, same conditions — is the allocator
evidence of record, and on it both alternatives are
SLOWER than glibc with identical RSS (the daemon's
footprint is page mappings and the wincache, not malloc
churn). On the e2e passes RSS is +2% for both
alternatives, the wrong direction on a memory-bound
box.

**Verdict: keep stock glibc.** Neither allocator is
adopted; no preload wrapper ships.

## §7 Item 7 — IPC reality check: measured, closed, no change

Method: a proxy on the real client→daemon pipes during
live chain calls, comparing each job's round-trip wall
against the daemon's self-reported `elapsed_ms` (the
difference is serialisation + IPC + client parse):

| job kind | request | wall | daemon | overhead | share |
|---|---|---|---|---|---|
| semantic (128 cases) | ~0.4 KB | 11,540.8 ms | 11,540.5 ms | 0.20 ms | 0.00% |
| cover (128 seeds) | ~18.9 KB | 803.8 ms | 803.2 ms | 0.65 ms | 0.08% |
| pair (1 case) | ~131.6 KB | 102.6 ms | 102.3 ms | 0.35 ms | 0.34% |

The pair job is the one bytes-in-JSON case the research
warns about — the 64 KB formed scratch travels as
~131 KB of hex per case — and even it costs 0.35 ms of
a 102 ms job. The research arithmetic holds at these
job sizes: JSON IPC is noise. The ordered fixes
(ids/seeds, diffs, batching) would chase under 0.4% and
are NOT applied; batching pair jobs remains the named
lever if per-case job times ever fall toward the
millisecond floor. **Item closed on measurement.**

## §8 Final table

Closing run, gn_e2e method (verify stage exactly as the
chain runs it, 6 adjudicated records, both sides in one
process run, all agree=True):

| record | Python | Rust (post-GQ) |
|---|---|---|
| 0x0828e88e | 55.2 s | 27.3 s (cold) |
| 0x082ba8f8 | 62.6 s | 11.7 s |
| 0x082d9650 | 56.3 s | 4.3 s |
| 0x082eb4c8 | 54.4 s | 4.2 s |
| 0x081cb500 | 56.6 s | 4.4 s |
| 0x081cba16 | 58.2 s | 4.5 s |

Era table (steady-state per-record medians, standard
sample):

| build | s/record | vs Python |
|---|---|---|
| Python chain (original) | 73.3–78.6 (~75.7) | 1× |
| Rust post-GN (fresh instances) | 26.3–42.3 (~27.8) | ~2.7× |
| Rust post-GQ (pooled), normal band | 10.6–15.9 (~11.8) | ~6.4× |
| Rust post-GQ, fast band (closing run) | 4.2–11.7 | ~13× within-run |

The fast band is the §5 box-state artefact, now seen
often enough to report as a band rather than an
anomaly: it is daemon-specific (the Python side of the
same closing run improved only ~1.3× over its morning
baseline, the daemon side ~2.7× over its normal band),
it never changes a verdict, and its mechanism was not
isolated on this contended box. The conservative claim
of record is the normal band: **pooling takes the
verify stage from ~27.8 to ~11.8 s/record (~2.4× over
post-GN, ~6.4× over Python)**, with the fast band as
observed upside under lower contention.

## Summary of verdicts

| item | verdict |
|---|---|
| 1 mapping layout + TB discipline | kept (correctness; largest-first order, no per-job flush; no delta claimed) |
| 2 instance pooling | KEPT — manual reset discipline (CoW contexts abandoned on the 2.1.4 MEM_INVALID segfault evidence); full parity campaign green; ~2.4× |
| 3 hook audit | nothing convertible — CODE hooks are the execution model; count costs exactly a hook (5.3 ns/insn), body free |
| 4 mem_map_ptr | dropped on measurement (setup is ~0.5 ms of a ~10 ms run; readback fork not worth a second campaign) |
| 5 build config | unchanged — features already minimal; target-cpu indistinguishable; PGO W1 works, no gain, not adopted; BOLT skipped as researched |
| 6 allocators | none adopted — mimalloc/snmalloc slower on the bench, RSS +2% e2e |
| 7 IPC | closed on measurement — overhead ≤0.34% on every job kind |
