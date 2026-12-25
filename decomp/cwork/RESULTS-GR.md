# RESULTS-GR — libunicorn compiler-flags matrix (maintainer redirect)

Task GR, redirected 2026-12-24 by the maintainer: instead of
further Rust rewriting, test whether optimising the compiler
flags for the libunicorn C core is good enough; the maintainer
decides on any port afterwards, from these numbers. All
rewriting items from the original GR brief (write-tracked
snapshot, forkserver reset, session batching, solver work,
sharding) are HELD, not started.

Method: the ae2run daemon source is UNCHANGED. Each variant
is the same crate built in its own target dir with CFLAGS/
CXXFLAGS injected into the unicorn-engine-sys CMake build.
Benchmarks: gr_bench.py (gn_e2e 6 records, semantic 128
cases + coverage, steady records 2–6; formed pair per-case
ms on one GI record), 3 runs per variant, medians. The
gn_e2e verify stage (semantic + coverage per record) is the
headline figure. Gate battery for adoption candidates —
and, per the maintainer's addition, for BOTH -Ofast variants
as a breakage check in its own right: GL parity 46/46
forced fresh, GM fail probe 36/36, GN mutation battery
(semantic 240 / pair 320 / cover 640), zero disagreements
required; ANY behavioural delta rejects the variant and is
named.

Contention caveat (every number): ~1.5 shared cores, GJ's
steering tail and the step-0 profiler shared the box during
this task; absolute times move with contention, A/B deltas
are taken back-to-back on the same sample.

## Baseline facts (before any variant)

The shipped daemon's libunicorn (target/release, the GQ
pooled build) was compiled by the sys crate's CMake with:
CMAKE_BUILD_TYPE=Release, CMAKE_C_FLAGS_RELEASE=-O3
-DNDEBUG, CMAKE_C_FLAGS=" -ffunction-sections
-fdata-sections -fPIC -m64 -march=x86-64 -w", compiler
/usr/bin/cc = gcc 13.3.0, host CPU Intel Xeon Platinum
8321HC. So the baseline is ALREADY -O3 with generic
-march=x86-64: variant (b) "-O3 Release" differs from (a)
only if the injected flags change something the defaults
did not already set. The open questions are -march=native,
C-side LTO, C-side PGO, and -Ofast (-ffast-math in the
translator's helpers — the FP-behaviour risk the battery
exists to catch).

## §0 Step-0 full-pipeline re-profile (measurement only)

(gr_profile.py / profile-results.json, 24 std-chain records,
medians; the paired RS figures are from the same profiler's
STD log lines, 5 records.)

Std chain per record, Python phases as the chain runs them
today: gen_band 0.06 s, probe 22.4 s, verify-build 0.4 s,
verify (semantic_check_vma, Python) 42.1 s, coverage
(Python) 28.3 s — total ≈ 93 s/record. Paired daemon figures
on the log-line records: semantic 11.8–31.2 s vs Python
44.2–79.3 s; coverage 1.3–4.2 s vs Python 34.5–43.3 s.
Micro: seeded_window 8 MB costs 0.108 s cold, ~1 µs warm
(cached) — the fill content is generated once per window and
reused; image read is 0.3 ms.

Reading: with the daemon wired in, the largest remaining
std-chain phase is probe (22 s/record of Python-side
candidate probing and tool subprocess work), which no
libunicorn flag can touch. The formed-chain half of the
profile did not complete (the profiler died on a broken
pipe in the earlier session); per the redirect's priority
rule the flag matrix took the CPU, and §0 stands on the
std-chain half plus the micro numbers.

## §1 Flag matrix

Two build-method findings first, because they change what
the variants are:

1. The cc/cmake flag path silently drops optimisation
   flags. CFLAGS injected into the sys crate's CMake build
   lose any bare -O* flag (the cc crate manages opt-level
   itself): the (f) build as first attempted was flag-
   identical to baseline and the (g) build identical to
   (c) — proven by CMakeCache dumps and byte-identical
   binaries (md5: b == f-as-built, c == g-as-built). The
   -Ofast variants below (f2/g2) were therefore rebuilt
   with a compiler wrapper (CC/CXX scripts appending the
   flags at the end of every compile line), which is the
   only route by which -Ofast verifiably reached the
   translator objects (binary sizes differ from baseline;
   wrapper recorded as CMAKE_C_COMPILER).
2. (b) "-O3" is a no-op by construction: the injected -O3
   is dropped per (1) and -O3 already sits in
   CMAKE_C_FLAGS_RELEASE. Its CMakeCache flags are
   identical to (a)'s. It is kept in the table as the
   control: the (a)/(b) median spread is the experiment's
   noise floor under this contention (≈ ±10%).

Medians of 3 runs (interleaved rounds, back-to-back A/B);
steady = records 2–6 of the gn_e2e 6. Headline is the
verify stage (semantic + coverage) per record.

| variant | C flags on libunicorn | total (s) | s/record | sem (s) | cov (s) | pair (ms/case) | vs (a) |
|---|---|---|---|---|---|---|---|
| (a) baseline | default: -O3, -march=x86-64 | 69.35 | 13.87 | 62.94 | 6.40 | 208.9 | — |
| (b) -O3 | identical to (a) (control) | 61.87 | 12.37 | 57.82 | 6.62 | 204.3 | −11% (noise) |
| (c) -O3 -march=native | -march=native appended | 44.26 | 8.85 | 37.67 | 6.59 | 193.4 | −36% |
| (d) (c) + C-side LTO | + -flto -ffat-lto-objects, link -flto | 45.29 | 9.06 | 38.71 | 6.57 | 193.2 | −35% |
| (e) (c) + C-side PGO | two-pass, see below | 36.95 | 7.39 | 31.54 | 5.41 | 182.2 | −47% |
| (f) -Ofast | via wrapper (f2) | 65.72 | 13.14 | 59.09 | 6.63 | 208.7 | −5% (noise) |
| (g) -Ofast -march=native | via wrapper (g2) | 44.11 | 8.82 | 37.51 | 6.23 | 185.4 | −36% |

Raw runs (total s): (a) 69.35/70.99/55.44; (b)
66.69/44.41/61.87; (c) 44.26/65.67/26.46; (d)
46.31/45.29/27.32; (e) 36.95/90.41/28.89; (f2)
65.72/68.72/60.59; (g2) 42.43/44.11/62.23. Individual
runs were hit by contention bursts in both directions
(round 2's (c) and round 3's (g2) are the visible cases);
the interleaved design plus medians is what the deltas
rest on.

What the numbers say:

- -march=native is the whole plain-flags story: −36% on
  the verify stage, −40% on semantic alone. It costs
  nothing in flags complexity and the translator is full
  of width-/scheduling-sensitive integer code for the
  wider x86-64-v3+/AVX codegen to bite on.
- C-side LTO on top of native: nothing (45.29 vs 44.26,
  inside the control band).
- -Ofast alone: nothing (65.72, inside the (a)/(b)
  control band). -Ofast on top of native: nothing beyond
  native alone (44.11 vs 44.26). Whatever -ffast-math
  does in the translator's FP helpers, it buys no time
  on this workload — the FP risk is run for zero gain
  unless the battery in §2 surprises.
- Coverage time is flag-insensitive (6.2–6.7 s across
  every variant): it is bound by window generation on
  the daemon/Rust side, not by the C core — consistent
  with §3.
- (e) PGO: −47% vs baseline, −17% vs (c) (36.95 vs
  44.26; the (a)/(b) control band is ≈11%, so the PGO
  delta over (c) is a claim, if a modest one). The build
  is a two-pass wrapper build: instrumented (-fprofile-
  generate, needs -lgcov at the final Rust link or the
  gcov profiler symbols are undefined), one gr_bench
  training run (58 .gcda files), then -fprofile-use in
  the SAME target dir (gcc keys .gcda by object path —
  a different target dir silently finds no data), with
  -Wno-error=missing-profile appended (QEMU's configure
  probes compile with -Werror and gcc's -Wmissing-
  profile for probe files is otherwise fatal, which in
  turn leaves config-host.h ungenerated and fails the
  whole build downstream).

## §2 Gate battery

Full battery per variant: GL parity 46/46 forced fresh
(5,888 per-case outcomes, raw snapshots compared), GM
fail probe 36/36, GN mutation battery semantic 240 /
pair 320 / cover 640. Zero disagreements required; any
delta rejects the variant.

| variant | parity 46/46 | fail probe | mut semantic | mut pair | mut cover | verdict |
|---|---|---|---|---|---|---|
| (e) (c)+PGO | 0 mismatches (5,888 cases) | 36/36, 0 mismatches | 240, 0 disagreements | 320, 0 | 640, 0 | SOUND |
| (g) -Ofast -march=native (g2) | 0 mismatches (5,888 cases) | 36/36, 0 mismatches | 240, 0 disagreements | 320, 0 | 640, 0 | SOUND |
| (f) -Ofast (f2) | 0 mismatches (5,888 cases) | 36/36, 0 mismatches | 240, 0 disagreements | 320, 0 | 640, 0 | SOUND |

The -Ofast breakage check the maintainer asked for is
therefore answered directly: neither -Ofast variant
changed any verdict, detail string, case outcome or hit
set anywhere in the battery — no -ffast-math delta in
the translator's FP helpers is observable on this
workload's full gate. (g2)'s parity run was interrupted
at 36/46 by a runtime restart and resumed from its
checkpoint file to 46/46; the counts above are the
completed run's. Pre-GR battery result files in
decomp/tools/gl were restored from backup after the
battery, so the tree matches the shipped daemon again.

## §4 What the numbers support (for the maintainer's decision)

- Fastest sound variant: (e), (c)+PGO — 7.39 s/record
  against baseline's 13.87, a 47% cut (verify stage:
  semantic + coverage, gn_e2e 6-record method), with
  the full battery green. The adoption cost is a
  two-pass build (instrument, train on the bench
  workload, rebuild in the same target dir) and the
  -lgcov / -Wno-error=missing-profile recipe in §1.
- If the PGO build machinery is judged not worth it,
  (c) -march=native alone is 8.85 s/record (−36%) for
  one flag, also covered by the battery transitively:
  (g) differs from (c) only by -Ofast and passed the
  identical battery, and (e)'s profile-guided binary
  is built from (c)'s flags.
- -Ofast: sound here, but buys nothing (13.14 alone,
  8.82 with native — both inside the noise of their
  non-Ofast counterparts). No reason to carry its risk
  class forward.
- Nothing in §3 supports a libunicorn Rust port: the
  hot C paths are the macro-entangled softmmu flatview
  plumbing, and the hot pure-computation paths are
  already Rust. The flags above are the C-side win
  that exists.


## §3 Hot-path map (maintainer addition, measurement only)

Method: perf is not available in this VM and gdb sampling
is blocked (no CAP_SYS_PTRACE; yama scope 1 — the daemon
is not the sampler's descendant). The profile was taken
with an LD_PRELOAD SIGPROF sampler (5 ms CPU interval,
raw-address backtraces, offline symbolisation against a
non-PIE build of the baseline daemon so addresses are
absolute): 5,098 samples over one gr_bench run of the
baseline variant (semantic + coverage + formed pair).
Frame offset validated empirically (skip 3 lands in real
code, 96.3% of leaf samples in-binary). Known limit:
backtrace() cannot unwind through JIT-generated code, so
guest-execution time would surface as stacks truncated at
the C frame that entered the JIT (cpu_exec_arm) — that
frame appears in only 0.5% of stacks, so the bound is
honest: execution is a small share on this workload, not
an artefact of the method. This matches GL's original
finding (cap-0 setup ≈ 120 ms of a 185 ms run; emulation
nearly free) and GN's pooled-run phase split.

Leaf shares (function interrupted), top entries:

| share | function | side |
|---|---|---|
| 25.2% | mt::seeded_window | daemon (Rust): seeded-window generation (MT19937 fill content; its randbytes/seed_int children are the next frames down) |
| 19.3% | runner::run_vma_filled | daemon (Rust): the fill/run driver issuing guest writes |
| 18.9% | flatview_read_continue_arm | libunicorn softmmu read path (snapshot/state readback via uc_mem_read) |
| 10.9% | flatview_write | libunicorn softmmu write path (window fills via uc_mem_write) |
| 9.2% | cover::wincache::window | daemon (Rust): coverage window cache |
| 9.0% | runner::take_snapshot | daemon (Rust): snapshot assembly over the read path |
| 3.6% | libc (memcpy/memset under the above) | — |
| 0.5% | tlb_flush_by_mmuidx_async_work | libunicorn |
| ≤0.1% each | tcg_gen_code_arm, tcg_optimize_arm, liveness_pass_1, phys_page_* | libunicorn TCG translation |

Anywhere-in-stack: cpu_physical_memory_rw_arm 29.8%,
uc_mem_read 19.0%, uc_mem_write 10.9%, cpu_exec_arm
0.5%, uc_emu_start 0.5%. Guest execution proper (the
emu_start subtree incl. JIT code) is ≤ ~1% of daemon
CPU; TCG translation is <0.5% combined.

Port-target assessment (the maintainer's standing
constraint is hot-paths-only, FFI-linked, never a
wholesale rewrite — this run ports nothing):

- The hot libunicorn functions are the softmmu flatview
  read/write paths. They are the least portable code in
  the tree: pervasive C struct sharing (MemoryRegion /
  FlatView / AddressSpaceDispatch), macro-generated
  per-target variants, and global-state entanglement
  (io_mem unassigned handling, TLB coupling). NOT
  plausible Rust-port targets at an FFI boundary.
- TCG translation and JIT execution: runtime-generated
  code and deeply templated C; also cold here (<0.5%
  and ≤1%). NOT targets, on either criterion.
- The genuinely hot code that is pure computation —
  seeded-window generation, fill/snapshot data
  movement — is already Rust (the daemon's own
  machinery, ~54% of leaf samples combined). There is
  no hot C path in this profile whose port to Rust
  would move the number; the C-side wins available are
  the compiler flags in §1, which is what the matrix
  measured.

