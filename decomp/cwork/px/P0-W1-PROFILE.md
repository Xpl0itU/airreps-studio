# Task PX Phase 0 — W1: live memory profile of the ae2run daemon

Measured only. No code changes. Date: 2027-01-01 (Europe/Madrid), worker W1.
Daemon binary profiled (spawned via `AE2RUN_BIN`, the client's supported
override; px-wt carries no built binary of its own):
`/home/hatch/workspace/airreps/fork-rewrite/decomp/tools/ae2run/target-v2/release/ae2run`,
md5 `32ef6f1f67b95a773cbee8759916a6a1` (matches the task's production md5).
Architecture fact that shapes everything below: the daemon is a per-driver
child process (pipe stdin/stdout, `ae2run_client._spawn`), not a shared
socket server — one driver process = one daemon, living exactly as long as
the driver. Per-process `/proc` accounting is exact regardless of other
tenants' instances.

## Exact commands run

All long jobs under `~/workspace/tools/supervisor/batch-run`. Sampler:
`~/workspace/airreps/px-scratch-w1/orch.py` — spawns the driver, polls every
~0.2 s for the daemon pid (cmdline match on the binary path above), records
`/proc/<pid>/status` VmRSS + driver VmRSS + completed-record count (verdict
lines in driver stdout), and snapshots full `/proc/<pid>/smaps` +
`smaps_rollup` + `status` whenever RSS exceeds the previous peak.

1. Reference gate (from `~/workspace/airreps/px-wt/decomp`):
   `~/workspace/airreps/decomp-tools/venv/bin/python cwork/tools/fn_diff_test.py 0x0834615c --corpora a`
   Result: `0x0834615c IDENTICAL [a:35]` — the standing control verdict, reproduced.
2. Growth run (one driver session, one daemon, 40 jobs):
   `fn_diff_test.py --list ~/workspace/airreps/px-scratch-w1/growth-list.txt --corpora a`
   List = control `0x0834615c` ×5 interleaved with 35 distinct ledger records.
   Exit 1 because one sampled record returned DIVERGENT (a pre-existing gate
   result on an arbitrary ledger record; no code was changed by this task).
3. Foreign instances: read-only `/proc/<pid>/smaps_rollup` + `status` on the
   two live oz-wt daemons (see last section).

## Reference workload — peak snapshot (single control record, corpus a)

Peak occurred mid-job (t = 12.9 s after driver start, before the verdict
line printed). Daemon idle RSS just after spawn: 22,000 kB.

| Metric | kB | MiB |
|---|---|---|
| VmRSS (peak) | 487,560 | 476.1 |
| VmHWM | 487,560 | 476.1 |
| PSS (smaps_rollup) | 485,936 | 474.6 |
| PSS_Anon / Private_Dirty / Anonymous | 484,108 | 472.8 |
| PSS_File | 1,828 | 1.8 |
| Shared_Clean | 1,824 | 1.8 |
| VmSize / VmPeak | 3,014,956 / 3,080,336 | 2,944 / 3,008 |
| AnonHugePages | 4,096 | 4.0 |

Split verdict: 99.3% of peak RSS is private dirty anonymous memory.
File-backed mappings (binary + libraries) are 1.8 MB PSS — irrelevant.
PSS ≈ RSS (difference 1,624 kB): the memory is private, not shared;
every concurrent instance pays the full amount.

### Top-10 mappings at peak (full smaps snapshot, by RSS)

| # | Range | Perms | Label | VMA size (kB) | RSS (kB) |
|---|---|---|---|---|---|
| 1 | 756aec3e0000-756af8000000 | rw-p | [anon] | 192,640 | 192,640 |
| 2 | 756adcfe3000-756ae8021000 | rw-p | [anon] | 180,472 | 180,344 |
| 3 | 756b7c35c000-756b7e361000 | rw-p | [anon] | 32,788 | 32,788 |
| 4 | 756b7e562000-756b80021000 | rw-p | [anon] | 27,388 | 27,252 |
| 5 | 756b8d564000-756b8f400000 | rw-p | [anon] | 31,344 | 17,604 |
| 6 | 756b9052c000-756b90d2d000 | rw-p | [anon] | 8,196 | 8,196 |
| 7 | 6004d7c86000-6004d8468000 | rw-p | [heap] | 8,072 | 7,760 |
| 8 | 756b8f60e000-756b8fd28000 | rw-p | [anon] | 7,272 | 7,272 |
| 9 | 756b90d8f000-756b9102a000 | rw-p | [anon] | 2,668 | 2,664 |
| 10 | 756b8c200000-756b8d200000 | rw-p | [anon] | 16,384 | 2,652 |

Top 10 = 479,172 kB of 487,560 kB total (98.3%), across 70 mappings.
Mappings 1+2 alone = 372,984 kB = 76.5% of peak, both fully resident
anonymous rw-p regions (guest-memory / image-copy class, not heap: the
brk heap is mapping 7 at only 7,760 kB). Also present but RSS-trivial:
2 × rwxp anonymous VMAs of 1,048,572 kB VMA size at 2,048 kB RSS each
(JIT reservation class — they inflate VmSize, not RSS).

## Growth curve — one daemon, 40 jobs, one driver session

Bucket maxima of daemon RSS (kB) by completed-job count:

| Jobs done | 0–1 (first job) | 5 | 10 | 14 | 15 | 20 | 25 | 30 | 35 | 40 |
|---|---|---|---|---|---|---|---|---|---|---|
| Daemon RSS kB | 487,548 | 487,548 | 487,596 | 487,596 | 632,144 | 645,332* | 667,852 | 685,184 | 687,276 | 700,048 |

*bucket 21 value; bucket 20 was not sampled at its exact boundary (nearest
buckets 19 = 645,332 and 21 = 650,416 are shown in the raw samples file).

Shape, stated plainly:
- Flat at 487,548 kB through job 14 — repeated jobs on already-seen state
  cost nothing extra.
- One step of +144,548 kB while job 16 ran (`0x081ca518`, IDENTICAL [a:46]):
  new per-record state is allocated and kept.
- Then a steady creep of roughly +2,600 to +5,100 kB per additional job
  (jobs 18→40: 645,328 → 700,048 kB), never released.
- Total: +212,500 kB (+43.6%) over 40 jobs, monotonic non-decreasing in
  every bucket maximum. **No plateau within 40 jobs.** RSS grows with
  distinct jobs served; it does not return to the single-job level.
- Growth-run peak snapshot: Rss 700,048 kB, Pss 698,402 kB, Pss_Anon
  696,584 kB, Pss_File 1,818 kB (smaps_rollup captured; the full smaps
  copy raced the daemon's exit at the final sample and is empty — the
  reference run's full smaps above is the mapping-level evidence).

## Formed-state comparison

Corpus (a) of `fn_diff_test.py` **is** the formed-state gate: per its own
docstring it is "the record's existing gate corpus (the chain's own formed
+ steered adjudication, run per leg)" through `ft_formed.run_case`, whose
daemon twin is `ae2run_formed.run_case_rs` (kind="pair" jobs, 64 KB formed
scratch image on the wire). So the numbers above are already formed-gate
numbers; there is no separate lighter formed path to compare against.
A standalone `ft_formed.py` population run was **not** run: its `main()`
iterates the whole band-4 formed population and writes
`adjudication-ft-raw.json` into the worktree — not a single-job profile,
and it would mutate a standing raw file. Named blocker, not faked.

## Python driver footprint

`fn_diff_test.py` driver VmRSS, max over all samples:
reference run 114,140 kB (111.5 MiB); growth run 117,756 kB (115.0 MiB).
The driver is ~19% of the daemon's single-job peak — material, but the
daemon is the problem.

## Foreign live instances (oz-wt, read-only, opportunistic)

Snapshot taken during this session; processes started 19:44/19:45,
binaries under `oz-wt` (not the binary profiled above). Labelled
foreign/aged-daemon evidence — they show where a long-lived daemon ends up:

| PID | VmRSS kB | VmHWM kB | PSS kB | PSS_Anon kB | VmSize kB |
|---|---|---|---|---|---|
| 99113 | 1,609,224 | 1,609,224 | 1,606,620 | 1,605,608 | 4,045,104 |
| 100670 | 488,164 | 488,164 | 485,607 | 484,492 | 2,947,700 |

PID 100670 sits almost exactly at the single-job peak measured here
(487,560 kB); PID 99113 at 1.57 GiB is consistent with the growth curve
above extrapolated over many more jobs. Same signature: ~99.8% anonymous.

## Ranked convicted memory consumers (evidence, not guesses)

1. **Two per-job anonymous rw-p regions, 192,640 + 180,344 kB = 76.5% of
   single-job peak.** Absent at idle (daemon spawns at 22,000 kB), fully
   resident at job peak. Guest-memory/image-copy class allocations made
   per job inside the daemon. This is the ≤300 MB target's main obstacle:
   these two regions alone exceed it.
2. **Retained per-record state across jobs: +212,500 kB over 40 jobs, no
   plateau.** Step +144,548 kB on first sight of a new record (job 16),
   then ~+2,600–5,100 kB/job creep. Whatever is allocated per distinct
   record is not freed when the job ends. Extrapolation matches the
   foreign aged daemon at 1,609,224 kB RSS.
3. **Mid-size anonymous regions ≈ 93 MB combined** (32,788 + 27,252 +
   17,604 + 8,196 + 7,272 kB at peak): per-case buffers/scratch in the
   same anon class; second-order next to #1 but larger than the whole
   300 MB target's remaining headroom after #1.
4. **Not the binary, libraries, or page cache:** PSS_File 1,828 kB of
   485,936 kB PSS. Not shared memory either: PSS ≈ RSS.
5. **Not the Rust brk heap:** [heap] is 7,760 kB RSS. The consumers are
   mmap-class anonymous regions, so allocator tuning alone cannot fix #1/#2.
6. **VSZ-only noise:** 2 × 1 GiB rwxp reservations at 2,048 kB RSS each
   explain VmSize ~3.0 GB but cost no RSS; do not chase them for the
   300 MB RSS target.

Floor statement: idle daemon 22 MB; a single formed gate job already
peaks at 476 MiB. The optimisation target is per-job allocation and
per-record retention inside the daemon, not daemon startup cost.

Raw evidence: `~/workspace/airreps/px-scratch-w1/` (`orch.py`,
`ref.samples.jsonl`, `ref.peak/{smaps,smaps_rollup,status}`,
`growth.samples.jsonl`, `growth.peak/{smaps_rollup,status}`, driver logs).
