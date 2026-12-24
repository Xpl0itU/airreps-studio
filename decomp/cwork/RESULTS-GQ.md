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

## §2 Item 2 — instance pooling with CoW snapshots

(pending)

## §3 Item 3 — hook audit

(pending)

## §4 Item 4 — mem_map_ptr backing buffers

(pending)

## §5 Item 5 — build configuration

(pending)

## §6 Item 6 — allocators

(pending)

## §7 Item 7 — IPC reality check

(pending)

## §8 Final table

(pending)
