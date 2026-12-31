# RESULTS — OD-P2C: Blood ae2run pair fault root-caused, fixed, shadow completed

## Verdict

**The Blood daemon IS now consistent with the production Rust daemon on
real gate traffic.** The P3A conviction (6 of 26 compared jobs divergent,
all pair/pair_batch, Blood `skip` UC_ERR_READ_UNMAPPED/FETCH_UNMAPPED
where Rust passes) was a port bug — one mistranslated Unicorn enum —
now fixed in the canonical port source. The completed shadow compares
**94/94 real jobs identical** (modulo the documented `elapsed_ms`
exclusion), and P2b's own suites re-verify clean on the fixed build.

## Root cause (mechanism, proven)

`hook_invalid` in `od/p2b/src/ae2run-blood/main.blood` — the MEM_INVALID
demand-paging hook, the Blood counterpart of runner.rs's MEM_INVALID
hook and cover.rs's — dispatched on the wrong `mem_type` values:

| access | Blood checked | Unicorn 2.1 actually delivers |
|---|---|---|
| READ_UNMAPPED | 3 | **19** |
| WRITE_UNMAPPED | 4 | **20** |
| FETCH_UNMAPPED | 5 | **21** |

`uc_mem_type` in the vendored `unicorn.h` (lines 264–275) starts at
`UC_MEM_READ = 16`, so the unmapped variants are 19/20/21. The Rust
daemon compares against the symbolic `MemType::*_UNMAPPED`, which map
to those values. In Blood, every out-of-window access fell through to
`return false`, so Unicorn raised the fault instead of the hook
demand-mapping the page (seeded K_DATA page for reads/writes, stub
page for fetches, image/RAM content page in-window). Both branches of
the hook were wrong: mode 0 (run_vma) and mode 1 (cover).

The divergent records all reach such an access: they chase pointers
through seeded/image memory to arbitrary addresses. Worked example,
the preserved minimal repro (`od/p3a/divergence/job-pair-0x082ba8f8.jsonl`):

- orig at 0x082ba92e: `ldr r3, [r1, #0x58]` with r1 = 59 loads the
  seeded RAM-window-0 word at address 147, value `0xe518d0aa`
  (predicted byte-exact from the case-0 seeded fill, CPython MT19937);
- next instruction `ldr r3, [r3, #0x50]` dereferences
  **0xe518d0fa**, page 0xe518d000 — outside every pre-mapped region
  (image 16 MB, RAM 8 MB / 4 MB / 16 KB, stack, scratch, sentinel).
- Rust demand-maps `seeded_page(0xe518d000, case 0)` (K_DATA) and
  completes → `pass`. Blood returned false → `skip`, READ_UNMAPPED.

Proof experiments:

1. Runtime enum proof (`work/memtype_proof.py`, Python Unicorn 2.1.4):
   a MEM_INVALID hook on `ldr r3, [r3, #0x50]` with r3 = 0xe518d0aa
   receives `(mem_type=19, address=0xe518d0fa)` — the exact predicted
   address, and 19 ∉ {3, 4, 5}.
2. Targeted flip: changing only the three constants (both branches)
   in the port flips the minimal job from Blood `skip`/READ_UNMAPPED
   to `pass`, byte-identical to the Rust reply modulo `elapsed_ms`,
   and flips all 5 divergent records + the pair_batch (shadow below).

Map setup was checked and is NOT implicated: Blood's region set,
sizes, order (largest-first) and fills match the Rust fresh path
exactly (main.blood run_vma_go vs runner.rs run_vma_fresh); the fault
address belongs to no region in either daemon — it is a demand page
in both designs. P2b's other declared substitutions (mem_map_ptr →
uc_mem_read, fresh instances, no MEM_WRITE img-dirty hook /
ctl_remove_cache, serial cases) are all uninvolved: the fault occurs
inside a single fresh run, before any snapshot or pooling question.

Why P2b's differentials missed it: no synthetic job ever made an
out-of-window access. The NZ loop and the mixed batch's MEMLOAD /
MEMSTORE cases run with registers pointing into the mapped scratch;
the synthetic pair jobs have no RAM pointer chase; every fetch stayed
inside the pre-mapped image window. The demand-paging path was
therefore never exercised end-to-end before real formed traffic.

## Fix

One file changed: `od/p2b/src/ae2run-blood/main.blood`, `hook_invalid`
— `mem_type == 5` → `== 21` (fetch), `mem_type == 3 || == 4` →
`== 19 || == 20` (read/write), in both the mode-0 and mode-1
branches, with a comment recording the uc_mem_type values. No other
file, job, comparison or daemon was touched. Rebuilt binary:
`od/p2b/src/ae2run-blood/ae2run`, md5
`49a1eb8e8a109655f680bd8d696bbef8` (was `e1101874390699141ceade566e7084a0`).
This is a port bug, not a Blood 0.0.28 / FFI boundary: the callback
received the correct value all along; the port compared it wrong.

## Re-verification

Daemons: fixed Blood (above) vs Rust v2 reference, md5
`c5e6a0ff64a81e9cc23ff500632632c8`, run with
`AE2RUN_POOL=0 AE2RUN_JOBS_PAR=0` as in P3A. Replies compared as full
JSON modulo `elapsed_ms` (bad-json prefix rule retained; no bad-json
lines occur in this material).

P2b suites, fixed build (`suites/`):

- NZ workload (`p2b/diff/nz5.jsonl`, 474,071,360 guest insns/pass):
  **5/5 replies equal, raw-identical**.
- Mixed batch (`p2b/diff/mixed.jsonl`, 35 jobs + protocol edges):
  **37/37 replies equal, "RESULT: ALL EQUAL"** (raw-identical modulo
  elapsed_ms; bad-json line prefix-compared per the documented rule).

P3A shadow, completed this time (`shadow/`, per-kind streams are
P3A's own `od/p3a/jobs/stream-*.jsonl`; per-job replies in
`shadow/{kind}-{rust,blood}.jsonl`, driven per chunk with fresh
daemon processes and retries under host memory pressure; no
`__FAILED__` entries in any output):

| kind | compared | identical | divergent |
|---|---|---|---|
| pair | 22 | 22 | 0 |
| pair_batch | 22 | 22 | 0 |
| cover | 22 | 22 | 0 |
| default | 22 | 22 | 0 |
| probe | 6 | 6 | 0 |
| **total** | **94** | **94** | **0** |

All 5 P3A-divergent records (0x082ba8f8, 0x081ce440, 0x081cbca4,
0x081cc8e0, 0x081d0bfc) now match Rust exactly, on both the pair and
pair_batch kinds.

Probe notes (environment, not daemon behaviour):

- The first probe pass ran with `llvm-nm` missing from PATH (the jobs
  name it bare for one compiler spec). Both daemons then error on the
  same step with the same tool named; only the message text differs —
  Rust `spawn llvm-nm: No such file or directory (os error 2)`, Blood
  `spawn llvm-nm: io error`. That is a text-only difference in a
  spawn-failure message, the same class as the documented bad-json
  text exclusion; replies are in `shadow/probe-{rust,blood}.jsonl`.
- Re-run with the production toolchain directory on PATH
  (`decomp-tools/llvm-et-arm-19.1.5/bin`, where the named llvm-nm
  lives) and the two daemons driven **sequentially** (probe jobs share
  a build_dir; a first parallel attempt raced the two daemons' compile
  ladders and dropped different gcc13 entries on each side — a driver
  artefact, not a daemon difference): **6/6 identical**
  (`shadow/probe2-{rust,blood}.jsonl`).

## Benchmark (fix touches hook_invalid; re-run per protocol)

NZ job (`p2b/diff/nz1.jsonl`, 94,814,272 guest insns, 7 interleaved
reps, P2b bench.py, every pass re-asserted against the reference
replies — all match):

| | CPU/job (median) | insns/s (CPU) | wall/job (median) |
|---|---|---|---|
| Rust (v2) | 2.07 s | 45.8M | 3.80 s |
| Blood (fixed) | 2.87 s | **33.0M** | 12.19 s |

P2b's figures were Blood 4.25 s CPU / 22.3M insns/s and Rust 2.87 s /
33.0M. Both daemons measure faster this run by a similar factor and
the CPU ratio is in family (1.39× vs P2b's 1.48×): the absolute shift
is host state (this box restarted and was under different contention),
not the fix — `hook_invalid` never fires on the NZ job (no
out-of-window access), so the changed code is not executed by this
workload at all.

## Host note

The box restarted twice during this task and ran at load 15–35 with
foreign ae2run daemons holding 1–2.3 GB; two Blood builds were lost
to a restart/timeout before the third landed, and several Rust daemon
deaths during the shadow (OOM-class, on cover/default jobs) were
recovered by the checkpointed drivers' retries. No reply used in any
comparison came from a died or timed-out attempt.

## Artefacts

- This file + `STATE.md`; drivers in `drivers/` (chunkdrive.py,
  compare_by_id.py, run_shadow.sh, run_probe_seq.sh).
- `work/`: repro replies (original + fixed Blood, Rust),
  `memtype_proof.py` + its output in the log below, divergent-6
  stream and replies.
- `suites/`: nz5 + mixed replies, both daemons.
- `shadow/`: per-kind replies for all 94 jobs, both daemons
  (probe2 = the PATH-corrected sequential probe set).
- `logs/`: build, shadow and bench logs.
- Fix in canonical source: `od/p2b/src/ae2run-blood/main.blood`
  (only file changed); fixed binary at the canonical path
  `od/p2b/src/ae2run-blood/ae2run`, md5 49a1eb8e….

Skipped / not done: the instrumented debug build (dbg_invalid logger)
was overtaken by the Python-Unicorn enum proof, which pins the same
fact at the exact fault address; Context Mode was not used — direct
exec with checkpointed drivers was used throughout, as P3A/P3B did,
because all outputs here are small except the job streams themselves.
