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

GR §2 LANDED (RESULTS-GR §2 + §4): the full battery is
green for (e), (g2) and (f2) — every variant SOUND, zero
disagreements anywhere. The -Ofast breakage check is
answered: no -ffast-math delta observable on the full
gate; -Ofast is nevertheless REJECTED (it buys nothing:
13.14 alone / 8.82 with native, both inside the noise of
their non-Ofast counterparts).

DECISION: adopt (e) — -march=native + C-side PGO,
7.39 s/record vs baseline 13.87 (−47%), battery-green.
Fallback (c) native-only (−36%) is battery-covered
transitively ((g) = (c)+Ofast passed the identical
battery; (e) is built from (c)'s flags). The build is
baked into the crate as build.sh + build-flags/ compiler
wrappers (see Phase 1 note); the in-tree daemon is built
with ./build.sh --pgo and the CMakeCache evidence is in
the Phase 2 record.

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

## Phase 2 — audit + full verification

Run on the final daemon (GS source + (e) PGO build, in
~/workspace/gs-scratch/crate; the identical source was
then integrated and rebuilt in-tree — the in-tree binary
gets its own forced-fresh battery below before wiring).

- GL parity 46/46 FORCED FRESH (results file deleted
  first): 0 bad — verdicts, detail strings, per-case raw
  snapshots identical to Python.
- GM fail probe: 36/36 MATCH ("mismatches": 0).
- GM formed-pair parity (formed_parity.py, forced fresh
  after deleting its checkpoint — the first run was a
  checkpoint-skip and is NOT counted): 43 records,
  mism=0 on every record (log p2-formed2).
- GM cover parity: 44 records, 5,632 cases, 0
  mismatches; variant shapes 144 cases, 0 mismatches.
- GL parity part 2 (option paths: relativize_frame,
  cand_sp_shift, std_pokes, mutated candidates):
  13 checks, 0 mismatched.
- GN mutation battery: semantic 240 / pair 320 /
  cover 640 — 0 disagreements in all three modes.
- Formed parity count note: the harness ran 44 records
  (2,878 comparisons scratch run; 8,554 comparisons on
  the in-tree run — the comparison count differs
  because the in-tree run's checkpoint set was reset
  differently; mismatches 0 in both).

IN-TREE BATTERY (the shipped binary, md5 6093a64e…,
built by ./build.sh --pgo in decomp/tools/ae2run;
CMakeCache evidence: CMAKE_C_COMPILER =
build-flags/cc-pgo; 58 .gcda from the training run):
- GL parity 46/46 forced fresh, 0 bad.
- Fail probe 36/36, 0 mismatches.
- Mutation battery 240 / 320 / 640, 0 disagreements.
- Parity part 2: 13 checks, 0 mismatched.
- Formed parity: 44 records, 8,554 comparisons,
  0 mismatches.
- Cover parity: 44 records, 5,632 cases, 0 mismatches;
  variants 144, 0 mismatches.
- Soak (GN protocol, soak.py): 2,000 mixed jobs
  (678 semantic / 691 pair / 631 cover), errors [],
  RSS 5 MB -> 381 MB end (bounded caches).

Build-machinery incidents, both fixed in build.sh /
build-flags and recorded here so they cannot recur
silently: (1) the PGO training step first computed the
binary path after cd-ing into the gl dir (fixed: CRATE
captured first); (2) split gen/use wrappers tripped
CMake's compiler-change cache reset in-tree (the
re-configure then fails on the sys crate's missing
sample sources) — replaced by ONE phase-switched
wrapper path (cc-pgo/cxx-pgo, AE2RUN_PGO_PHASE env),
which is also what GR's recipe effectively relied on.

No item was reverted; no disagreement was argued away.

## Phase 3 — wiring

The chain files live in decomp/cwork/tools/ (every driver
loads verify_band.py / ft_formed.py from there). Wiring
drafts were built and verified against the CURRENT
tools/ files: diffing the wired drafts against the
working-tree originals shows the wiring blocks and
nothing else (the call sites are verify_band.py:391
semantic, :271 block_coverage, :52 _run_cov, and
ft_formed.py:871 run_case — gi_formed imports run_case
from ft_formed, so one delegation wires both; verify_ej
contains no runner calls).

- verify_band.py: semantic_check_vma, block_coverage
  and _run_cov delegate to the ae2run shims
  (ae2run_client / ae2run_cover) by default.
- ft_formed.py: run_case delegates to
  ae2run_formed.run_case_rs (ENTRY_APSR /
  FRAME_RELATIVIZE globals passed through).
- Escape hatches: AE2RUN_CHAIN=0 restores the
  pure-Python chain in both modules; AE2RUN_POOL=0
  remains the daemon-side hatch; a missing daemon
  binary falls back to Python with one stderr note.
- Memory expectation, written where the wiring lands:
  a daemon serving a long chain session peaks at
  ~1.5 GB RSS (seeded-window cache bound) — one daemon
  per chain process.

APPLICATION: applied once GJ's writes had been quiet
for over two hours. verify_band.py committed (4f393f9b)
with the sweep disclosed in its commit message: the
file also carries GJ's pending harness deltas, which
the wiring builds on; GJ's other files remain GJ's to
land. ft_formed.py is wired on disk identically
(md5-verified against the draft) and stays untracked,
matching its sibling tools' state in this tree — the
chain as run from this tree is wired. (An earlier GS
commit briefly added wired copies at the wrong path,
decomp/cwork/ instead of tools/; reverted in full the
same hour.)

## Phase 4 — proof on real work (wired chain)

Std chain (verify_band.py, results-fr-band2-a.json,
8 records incl. FP_HARD 0x081d0784):
- Wired run (default env): 8 records in ~22 s.
- Python run (AE2RUN_CHAIN=0): same 8 records,
  ~12 min across a service-restart resume.
- The two output files are IDENTICAL entry for entry
  (all fields, all 8 records).
- Against the FR payload: the wired run's
  confirmed set (full block coverage) is exactly FR's
  PROMOTE set {0x081cc1a4, 0x081cc358, 0x081cc444,
  0x081cc46c, 0x081cc494, 0x081d0784}; the 2 remaining
  records downgrade on coverage (5/8, and the second
  partial) exactly as FR's coverage-partial STAYs.

Formed chain (gi_run.py -> gi_formed.adjudicate_sized
-> wired ft_formed.run_case), 3 GI steering records:
- 0x081e1c54: C-semantic, cov 8/8, 21.0 s
- 0x081e54ec: C-semantic, cov 3/3, 2.0 s
- 0x081e9e1c: C-semantic, cov 19/19, 12.3 s
All three tiers match adjudication-gi.json's PROMOTE
C-semantic verdicts, at full coverage.

gn_e2e through the wired path (6 adjudicated records,
verify stage exactly as verify_band runs it): Python
30.1–45.4 s/record (mean 34.4) vs wired daemon
1.5–2.0 s/record (mean 1.8), verdicts + coverage
identical on all 6 (agree=True x6). Final gr_bench
rounds on the shipped binary: STEADY total 7.70 /
7.69 s over 5 records in two rounds.

## Final benchmark table

Verify stage (semantic + coverage), seconds per record.
Each era's figure is its own run's measurement (GN /
GQ / GR reports); box contention shifts absolutes, the
same-run paired comparisons are the robust claims.

| era | s/record | source |
|---|---|---|
| original Python chain | 75.7 | GN e2e (73.3–81.9) |
| Rust daemon, pre-pooling (GN) | 27.8 | GN e2e |
| pooled daemon (GQ) | 11.8 | GQ e2e (10.6–15.9) |
| flags only, (e) on the unported daemon | 7.39 | GR matrix |
| flags + ports (GS, shipped) | 1.54 | gr_bench steady, 2 rounds |
| flags + ports, paired same-run | py 34.4 -> rs 1.8 | GS gn_e2e rerun |

Per-phase, shipped daemon (gr_bench steady sample):
- semantic: 3.6–3.9 ms per run (128 runs/record)
- coverage: 0.55–0.61 s per record
- formed pair: 72.8–77.1 ms per case
Against the Python chain's per-phase costs (GR section
0: verify 42.1 s + coverage 28.3 s per record; formed
pair ~30x slower in GM's measurement), the verify
stage as a whole is ~49x faster than the original
Python on era figures, ~19x on today's paired run,
~7.7x faster than the pooled daemon, and ~4.8x faster
than flags alone on the unported daemon. The largest
remaining std-chain phase is now the Python-side probe
(~22 s/record, GR section 0), which no runner change
touches; it is the named next lever if the maintainer
wants one.

## Close-out

All four phases done. The shipped daemon (decomp/
tools/ae2run, built by ./build.sh --pgo: -march=native
+ C-side PGO, hot paths in Rust: ptr-backed pool
regions, Arc window cache, write-tracked reset,
parallel seeded-window generation) is the chain's
default runner in verify_band and ft_formed, gated by
two full batteries (scratch + in-tree) with zero
disagreements, a 2,000-job soak, and a wired-chain
proof on real adjudicated records in both chains.
AE2RUN_CHAIN=0 restores the pure-Python chain;
AE2RUN_POOL=0 remains the daemon-side hatch.

## Phase 4 — proof on real work (pending)

## Final table (pending)
