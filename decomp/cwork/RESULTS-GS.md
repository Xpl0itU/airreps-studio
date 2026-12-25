# RESULTS-GS — optimisation programme end to end (maintainer directive 2026-12-25)

Directive: port the hot paths to Rust after deciding the best
flag combination, benchmark, deliver numbers; the finished
job DONE, AUDITED, VERIFIED, TESTED, WIRED, PROVEN. No new
decomp tranche until this completes. GJ's files untouched
throughout.

Discipline: isolated measurement per item, parity gate per
item, full battery on the final daemon, wiring last, proof
on real adjudicated records through the wired chain.

## Phase 0 — flags decision

GR's matrix (RESULTS-GR §1): (e) -march=native + C-side PGO
7.39 s/record vs (a) baseline 13.87 (−47%); (c) native-only
8.85 (−36%); -Ofast variants measure nothing beyond their
non-Ofast counterparts ((f) −5% noise, (g) == (c)).

GR battery state at GS start (2026-12-25 ~00:47):
- (e) COMPLETE + GREEN: GL parity 46/46 (0 bad of 46,
  detail_equal all), GM fail probe 36/36, GN mutation
  battery semantic 240 / pair 320 / cover 640 — every row
  mismatches=[] (verified from gr-scratch/results-e/*.json
  directly, not from a summary).
- (g2) parity in flight under GR's own agent (gr_gate.py
  running since 23:40); (f2) battery not started.
- §2 of RESULTS-GR not yet written.

(pending GR §2 landing; if GR's agent dies with the battery
unfinished, GS finishes it with gr-scratch/run-battery.sh.)

## Phase 1 — hot-path ports

Worked in ~/workspace/gs-scratch/crate (copy of the GQ
crate) until GR's report lands; integration after.

Item 1 — seeded_window generation (mt.rs). Scalar pass
(in-place page generation, no per-page Vec — the old path
allocated 3,072 Vecs per 12 MB set; modulo-free twist):
bit-exact (mtbench accumulator identical) but ~0 speed
delta alone (59.9–69.5 vs 60.3–68.9 ms/set, interleaved).
The cost is the per-page CPython reseed itself
(init_by_array ≈ 1,871 iterations per 1,024 output
words). Pages are independent, so large windows now
generate in parallel page-range chunks on scoped threads
(std-only, ≤4 threads): 53.2–54.0 ms/set under load
(~11% with the box contended; bit-exact, same
accumulator). KEPT — real but modest; generation is a
once-per-(window,case) daemon cost behind the wincache.

Items 2+3+4 — one combined pool change (they share the
same mechanism; isolating them would mean three builds
of the same edit):
- wincache hands out Arc<Vec<u8>> handles instead of
  cloning up to 12 MB per hit (item 2, per-call overhead).
- VmaPool/CovPool map the RAM windows, stack and scratch
  with uc_mem_map_ptr over pool-owned page-aligned
  buffers (item 3): guest reads/writes land in host
  memory; fills and stack/scratch setup are plain Rust
  memcpy/memset — the flatview read (18.9%) and write
  (10.9%) leaf shares are bypassed for these regions.
  The image window, sentinel, demand pages and the whole
  fresh-instance path stay on the API — fallback intact.
- take_snapshot reads the buffers directly (item 4):
  no 12 MB uc_mem_read; only differing pages are copied
  out (the sparse diff, as before). The VMA pool then
  restores exactly those diffed pages from the fill
  (write-tracked reset): a repeat (case, zero_ram) run
  pays NO fill rewrite at all; a case change pays one
  memcpy per window. CovPool restores by content compare
  at cleanup (coverage has no snapshot diff). A run with
  no snapshot (fault/non-return) drops the pool's fill
  key — the next run reloads wholesale, never guesses.

Isolated measurement (gr_bench, 3 interleaved rounds,
steady records 2–6, totals; box shared with GR's battery
+ GJ's tail, so absolutes are contention-inflated,
A/B interleaving is the evidence):

| build | sem (s) | cov (s) | total (s) | s/record |
|---|---|---|---|---|
| shipped GQ daemon | 42.74 (17.85–44.54) | 2.84 | 45.52 | 9.10 |
| GS items 1–4 | 4.53 (4.12–4.99) | 3.02 | 7.74 | 1.55 |

Semantic per-run: 33.4 ms → 3.5 ms median. Coverage is
unchanged (it was already bound elsewhere at this
sample size). Item gate so far: GL parity 36/46 recorded
clean before a service restart cut the run (0 bad; the
run is resumable and Phase 2 re-runs it forced-fresh
regardless); gr_bench verdicts on the sample agree.
Full battery = Phase 2, on the final flags build.

Phase 0 build tooling (in the scratch crate, integrates
with it): build.sh + compiler wrappers in build/
(cc/cxx-native append `-O3 -march=native`; cc/cxx-pgo-gen
and -use add the two-pass PGO with profile data in
target/pgo-data, GR's proven recipe: same target dir
both passes, -lgcov only on pass 1, missing-profile
demotions on pass 2). build.sh verifies the wrapper
reached the sys build via CMakeCache and prints the
binary hash — the silent flag-drop trap cannot recur
unnoticed. Plain `cargo build` still yields the
baseline-flags daemon.

Correction to the Phase 0 note above: GR's agent had NOT
died — it relaunched its battery as run-battery2.sh at
00:02 (a duplicate started by GS at 00:02:17 was killed
on discovery; GR's run owns the results files). §2
completion stays with GR.

## Phase 3 wiring surface (surveyed)

- verify_band.py is the std-chain hub: its adjudicate
  path calls ae2.semantic_check_vma (one call site) and
  block_coverage; drivers (fq_steer et al.) load it as a
  module and call vb.block_coverage / vb._run_cov
  directly. Wiring inside verify_band (semantic call
  site, block_coverage, _run_cov) covers the std chain.
- verify_ej.py (9,480 lines) contains NO runner calls —
  declarations/models only; nothing to wire there.
- ft_formed.run_case is the formed hub; gi_formed
  imports run_case from ft_formed, so one delegation
  inside run_case (to ae2run_formed.run_case_rs, same
  signature + the ENTRY_APSR/FRAME_RELATIVIZE globals as
  kwargs) wires both.
- Switch: env AE2RUN_CHAIN=0 restores the pure-Python
  chain; default is daemon-on. AE2RUN_POOL=0 remains the
  daemon-side escape hatch.

## Phase 2 — audit + full verification (pending)

## Phase 3 — wiring (pending)

## Phase 4 — proof on real work (pending)

## Final table (pending)
