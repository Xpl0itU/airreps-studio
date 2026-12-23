# RESULTS-GM — performance iteration track (Rust ports of the chain's hot phases)

Method per iteration: profile first (baseline before any change),
port with the GL technique (ae2run daemon job type, CPython-exact
seed streams, Python shim with identical signature in
`decomp/tools/gl/`, default-off — the Python path is never
modified), exact parity on ≥40 already-adjudicated records, then
benchmark before/after on the same sample and re-profile the
chain. A phase that cannot reach exact parity does not ship.

Contention caveat (applies to every number below): the box has
~1.5 shared cores and the band-5 tranche GJ was running
throughout. All figures are medians of ≥3 repeats unless stated;
paired Python-vs-Rust benches ran back-to-back in one process so
the contention is at least shared.

Starting point (GL, RESULTS-GL.md): std chain ≈ 74–93 s/record —
gen_band <0.1 s, probe 14–22 s, verify 27–41 s, coverage
23–30 s. GL ported the differential (`semantic_check_vma`) to
the ae2run daemon (36× on the 128-case check, parity 46/46
exact), projecting the chain to ~35–40 s/record with the
coverage phase (23–30 s of it) still Python.

## §1 Iteration 1 — the coverage runner (`cover` job)

### Baseline (measured before the port)

`verify_band.block_coverage` = 128 `_run_cov` runs per record.

- Paired bench sample (6 adjudicated records, 3 repeats each,
  median): **Python 10.1–10.5 s/record** (~80 ms per run).
- Ground-truth pass (44 records, single run, heavier
  contention): 1,002 s total, **21–23 s/record median**
  (~175 ms per run). GL's profile scale said 23–30 s.
- The phase is per-case setup, not emulation (same shape as
  GL's differential finding): a fresh Unicorn instance, ~28 MB
  of maps and ~20 MB of seeded writes per run.

### The port

`decomp/tools/ae2run/src/cover.rs` (`run_cov`), daemon job
`"kind":"cover"` (a whole record's 128 cases in one job), shim
`decomp/tools/gl/ae2run_cover.py` with `run_cov_rs` (an
`_run_cov` twin) and `block_coverage_rs`. Cases carry either
the literal scratch bytes or `"scratch_seed"` (the
`Random(idx*7919 + addr)` scratch is seed-derived in the
daemon, byte-exact).

**The environment is `_run_cov`'s exact map set, pre-mapped
and pre-filled like Python** — image window + image + code,
RAM windows with their seeded/zero fills, stack, scratch,
sentinel — and the code hook is `_run_cov`'s plain hook
(in-span hit / sentinel ignore / call-model + PC := LR), one
`emu_start(addr|1, VMA_SENTINEL, count=40000)`, errors
swallowed, completed = PC == VMA_SENTINEL. This fidelity is
forced, not stylistic; see the conviction below.

Seeded-window generation is the port's own hot spot (native MT
is ~35 ms per 12 MB uncontended), and a window depends only on
(wbase, case) — the same case indices recur for every record —
so the daemon materialises cases 0..256 once into a file
(`target/windows-cache-v1.bin`, 3.2 GB, gitignored with the
rest of target/) and serves runs with pread. One-time build:
126 s under contention. Seeds ≥256 (fq_steer's 10000+ grid, the
formed chains' 1000+ indices) generate directly; the bytes are
identical either way, and parity below ran with the cache live.

### The demand-fill leak (convicted during this iteration)

The first build used GL's demand-fill shape (windows filled by
the MEM_INVALID hook on first touch). Parity failed on exactly
one record: **0x082a099c, cases 11 and 35** — Python completes,
Rust does not; per-case hit sets identical (37 hits). Root
cause, by trace + bisection:

- The run abstracts a call to 0x82abc2c. The code hook fires
  and writes PC := LR (readback inside the hook confirms the
  written value), yet the callee's first instruction
  (`push {r3,r4,r5,lr}`) still executes, dropping SP by 16.
  The second redirect (at 0x82abc2e) works; the function's
  `pop.w {…, pc}` epilogue then pops from the wrong SP and the
  run never completes.
- Bisection by NOP-ing span stretches convicted a single
  instruction as the trigger: `strbne.w r3, [r4, #0x265]` at
  0x082a09de (32-bit conditional store, second arm of an
  `itt ne` block) — the run's first non-stack store, a write
  into a demand-filled RAM page (targets 0x2f6 etc., the
  0x00000000 window — not self-modifying code).
- A **Python demand-fill variant of `_run_cov` reproduces the
  leak exactly** (same extra stop, same SP drop). The trigger
  is Unicorn 2.1.4's MEM_INVALID fault-retry path, not the
  Rust binding: a write-fault retry during the run leaves
  state in which a later code-hook redirect is not honoured
  for the target's first instruction. (ae2_probe's header
  already records that this Unicorn's retry does not honour
  read faults; this is the write-side counterpart.)
- `emu_stop` inside the hook does not save it (the stop lands
  after the leaked instruction); neither does
  `ctl_flush_tb`, nor pre-mapping the callee's page.
- With the windows pre-mapped (Python's shape) no in-window
  faults exist at all, and parity is exact (below).

**Flag for the parent:** `runner::run_vma` — GL's semantic
runner, and GM's formed pair (§2), which rides on it — still
demand-fills. The same latent shape may live there; in
semantic runs both sides run in the same environment, which
can mask it, and GL's 46/46 parity sample evidently did not
hit the shape. Changing GL's runner is the parent's call (it
would need GL's parity re-run).

### Parity

Sample: 44 already-adjudicated records (16 recorded-full + 16
recorded-downgrade coverage outcomes from the band-2/band-3
payloads with ≥3 blocks, + 12 ledger in-C records across the
size range), ground truth = the real Python `_run_cov` per case
plus `block_coverage` (the per-case union asserted to reproduce
the aggregate exactly). Ground-truth file
`decomp/tools/gm/cover-groundtruth.json`, SHA-256
`2ba7daff56bca9c383ce7b6c1eb0efeee9b2ebe3a43613498bd650763f011070`
(regenerable via `decomp/tools/gm/cover_groundtruth.py`).

- **5,632 cases: 0 mismatches** — per-case (completed, hit set)
  and per-record aggregates (completed count, covered set,
  uncovered set) all exact. Verified twice: before and after
  the window cache landed.
- **Variant parity: 144/144 exact** — the `lo`, `pokes` and
  `call_model` shapes (fq_steer / formed-chain callers) on
  3 records × 16 cases × 3 variants against direct Python
  `_run_cov` calls.
- Harness: `decomp/tools/gm/cover_parity.py`.

### Benchmark (same paired sample, medians of 3)

| record | Python | Rust (cached) | ratio |
|---|---|---|---|
| 0x081f93a8 | 10.2 s | 2.42 s | 4.2× |
| 0x081fa448 | 10.1 s | 2.41 s | 4.2× |
| 0x081fb402 | 10.1 s | 2.54 s | 4.0× |
| 0x081fd6ec | 10.4 s | 2.59 s | 4.0× |
| 0x081fe89c | 10.5 s | 3.38 s | 3.1× |

Per run: ~80 ms → **19–20 ms**. (Uncached Rust was 47 ms/run —
generation-bound; the cache is what makes the port land.)
Projected per 500-record tranche, coverage phase alone:
**85 min → ~21 min** (bench scale); on the ground-truth scale
(22 s/record) the saving is ~2.7 h → ~21 min.

### Chain-level before/after (std chain, seconds per record)

| stage | before GM | after §1 |
|---|---|---|
| full chain, all Python (GL profile) | 74–93 | — |
| with GL's Rust differential (GL projection) | 35–40 | 35–40 |
| with GM's Rust coverage | — | **~12–17** |

(GL-scale coverage 23–30 s replaced by 2.5–6 s; the bench scale
gives the same ordering. Formed chain unchanged in this
iteration — §2 targets it.)

### Gates (Ship-It list, this iteration)

(a) parity is the gate — exact, above; (b) counts re-derived
from the ground-truth file, not the harness's own summary;
(c) staged sources build as a set — `cargo build --release`
clean (one pre-existing warning in compare.rs:113, not GM's,
left untouched); (d) name-scrub — 0 matches across the new
files; (e) segment confinement build — not applicable: this
iteration changes tools only, no `decomp/src` input; the
parent's post-integration rebuild remains the real check.

## §2 Iteration 2 — the formed chain's run contract (`pair` job)

Implementation landed with the §1 checkpoint
(`decomp/tools/ae2run/src/formed.rs`, shim
`decomp/tools/gl/ae2run_formed.py`): the daemon runs orig and
cand through `runner::run_vma` and performs Python's compare
regs/SP + strict non-stack memory, `FRAME_RELATIVIZE` and
`ENTRY_APSR` as job flags — only (status, detail) crosses the
wire, never a snapshot. Smoke test 4/4 exact (pass case,
mutated-candidate nonreturn with byte-identical detail string,
both relativize settings). Full parity + benchmark follow in
this section.
