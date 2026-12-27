# RESULTS-HH — HF chain-speed wired into the live tree

HF's changes (branch `hf-chain` 82e0ed99 in the hf-scratch
clone, base ae8b7dad) ported semantically onto the live
tree at HG's integration (11f19c6b), rebuilt, admitted and
gated. Live daemon: native (PGO) md5
`f6f0b9fe7bd34d25811816c6ac137eef`, v2 md5
`4066b9563117ed69be0962a789e97de6` — both GV-ADMITTED and
recorded in admitted.json (mini-parity 8/8, fail probe
36/36, each variant).

## Bench confirmation (hf_bench std, 12-record sample, paired medians, s/record)

| config | build | semantic | cover | verify+build total |
|---|---|---|---|---|
| live PGO, serial (pre-HF, RESULTS-HF §4, contended) | 0.25 | 1.09 | 0.83 | **2.28** |
| HF branch PGO, parallel (§4, contended) | 0.16 | 0.79 | 0.62 | **1.64** |
| HH live PGO, parallel (default, this session) | 0.07 | 0.49 | 0.43 | **1.03** |
| HH live PGO, AE2RUN_JOBS_PAR=1 (this session) | 0.07 | 0.67 | 0.52 | **1.26** |

Contention: HH's session was quieter than HF's (no
concurrent tranche), so cross-session absolutes flatter
the live tree; the robust claims are the within-session
pair (serial 1.26 → parallel 1.03, −18% under the
~1.5-core quota — the gain is quota-capped, as HF said)
and that the live parallel total sits at or better than
HF's contended figure in the same direction as its
projections. First bench record carries a daemon warm-up
outlier in both configs equally (sem ~2.8 s on
0x0828e88e); medians are over the 12 records as HF's
tool reports them.

## Merge record — how each file was ported

- `ae2run/src/mt.rs`, `compare.rs`, `cover.rs`: zero
  drift between HF's base and the live tree (verified per
  file) — HF's versions taken as-is (run_indexed /
  jobs_par / GEN_SERIAL, the indexed-outcome semantic
  replay, the wincache LRU).
- `ae2run/src/main.rs`: HF's version taken (cover
  parse-up-front + indexed execution, `pair_opts`
  extraction, `run_pair_batch_job`, the `pair_batch`
  dispatch arm), then HE's `callees` / `entry_regs_addr`
  parsing restored **verbatim** (code + comments) into
  `pair_opts`' base RunOpts — HF's extraction had been
  made from the pre-HE file and hardcoded both fields
  empty/None. Diff vs the live pre-HH main.rs confirmed:
  the parsing text is byte-identical, only relocated;
  `run_pair_job` and `run_pair_batch_job` now share it.
- `tools/gl/ae2run_formed.py`: HF's `run_cases_rs`
  appended additively, extended with `callees` /
  `entry_regs_addr` parameters forwarded into the
  pair_batch job exactly as HE's `run_case_rs` forwards
  them into the pair job.
- `cwork/tools/ft_formed.py`: HF's `_RUN_CASE_IMPL` +
  `_run_cases` inserted at HF's anchor (before
  `_link_extract`) and the `adjudicate.run_all` call site
  switched to it, with one HH extension: `_run_cases`
  computes the callees declaration and the entry-LR page
  address once per list, **exactly as run_case computes
  them per case** (`_callees_for(orig, addr)`;
  `ENTRY_LR_RECORDS` → `gen_band.ENTRY_REGS` +
  `ENTRY_REGS_ADDR`), and passes both to `run_cases_rs`.
  Without this the batch would silently drop HE's model —
  HF's base predates it. The guard semantics are HF's,
  unchanged: the batch engages only while the module
  global `run_case` is still the pristine function and
  AE2RUN_CHAIN is on; a harness that rebinds run_case
  (the formed-parity pattern) gets the serial loop.
  HE's rodata materialisation in `_link_extract` and the
  callees/entry-LR block inside `run_case` are untouched.
- `ae2run/src/runner.rs`: **not touched**. HG's two
  correctness fixes (overlay pages merged into the pool
  restore set; BASEPRI/BASEPRI_MAX/PRIMASK/FAULTMASK/
  CONTROL in RESET_REGS) are in the tree the daemon was
  rebuilt from, intact.
- Bench/profile tools `tools/gl/hf_{bench,bench_ft,
  profile}.py` landed with the port (used below).

## Gates (all on the live tree, HF config default = parallel on)

- Rebuild: `build.sh --pgo` and `build.sh --v2` clean;
  GV admission both variants (above), recorded.
- GL parity (tools/gl/parity.py, forced-fresh, native
  binary): **46/46 records, 0 mismatched, 0 errored**
  (4 byte / 14 sem / 14 partial / 14 nocomp).
- Formed parity (tools/gm/formed_parity.py,
  forced-fresh): **44/44 records, 8,554 comparisons, 0
  mismatches**; status mix identical to HF's run
  (2,124 pass / 6,212 nonreturn / 218 skip); the single
  Python-side ground-truth error on 0x081cd1a4 is the
  harness's known specimen, counted separately, not a
  daemon disagreement. (The run was SIGTERM'd once by
  system pressure at ~165 s and resumed from the
  harness's progress file: 3 records from the first
  segment, 41 from the resume, every completed record
  exact — the same interruption shape HF recorded.)
- AE2RUN_JOBS_PAR=1 spot-check: hf_bench std under the
  serial configuration reproduces the parallel run's
  verdicts on all 12 sample records (and the parallel
  configuration is itself exact vs the Python reference
  via GL parity, so serial ≡ parallel ≡ reference on
  the sample).
- Regression spot-run, already-green records end to end
  through adjudicate (GX-origin configuration, daemon):
  - 0x08342dd8 → C-semantic, 36 comparable, 5/5 — exact
    vs HG's recorded figures;
  - 0x08342ea8 → C-semantic, 36 comparable, 5/5 — exact;
  - 0x081d719c → C-semantic, 83 comparable, 7/7 — exact
    (HG's callees promotion, through the batch path);
  - 0x081ca76c → consistent with HE's recorded class-(d)
    stay: the GX failing case stays cleared under the
    declaration, the named second case (arg3=0x0)
    diverges as recorded.
  The two entry-LR records are the sharp probe: their
  cases pass only with the entry page seeded and the
  callees declared, and they now flow through pair_batch
  — both reproduce ledger-identical figures.

### Spot-run false alarm, disclosed

The first spot-run attempt adjudicated 0x08342dd8 /
0x08342ea8 from the GX population's priors and got FAIL
(35 comparable, 4/5, a joint-steering case) — on the
daemon, on the Python ground truth, with the batch
disabled, with JOBS_PAR=1, and with the pre-HH
ft_formed: every backend and configuration agreed. Root
cause was the spot-run's input, not the chain: those
records' standing verdicts rest on HE's **regenerated**
candidates (`cwork/he-gen/sim/fn_08342dd8__08342dd8.c`,
he-gen-manifest.json), not the GX-era population prior.
Re-run in prior mode with the he-gen candidates, both
records reproduce 36 / 5/5 exactly (above). Worth
recording for the next tranche: a spot-run over
ENTRY_LR_RECORDS must use the he-gen priors.

## AE2RUN_JOBS_PAR semantics, as wired

Unset or 0 = case-parallel daemon jobs (up to 4 scoped
workers; case inputs generated sequentially in the
original order, the original decision loop replays over
indexed outcomes in case order — verdicts, detail
strings and early returns are the serial loop's). 1 =
the exact serial configuration (parity configuration).
Window generation inside parallel workers runs
single-threaded (GEN_SERIAL); traced cover jobs stay
fully serial. `pair_batch` is served only by the new
daemon; an old daemon answers it by falling through to
the semantic job shape, which errors loudly (no silent
wrong verdict), and old clients never send it.

## Skipped / not re-run

Cover parity and gn_e2e were not re-run: not in this
task's gate list, and the cover path's changes ride the
same daemon gated by GL parity (which exercises cover
indirectly through the sample's coverage figures),
admission mini-parity and the fail probe. Name scrub
over the ported diff: 0 hits.
