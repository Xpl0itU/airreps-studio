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

### Baseline (measured before the port)

`ft_formed.run_case` = two Python `_run_vma` runs + the
compare. On the parity sample below (both flag configurations,
base + @300k sets): **median 80.8 s of run_case per record**
(run 1, lighter contention: sum 2,451 s over 43 records;
run 2: 5,556 s — the paired per-record ratios are the stable
figure). GL measured `gi_formed.adjudicate_sized` at 52–64 s
per record on two coverage-partial records, of which the
run_case calls are the bulk. The snapshot is the poison:
`_snap` reads ~20 MB per run and the seeded fills ~12 MB —
GL's contract note said full snapshots over the wire would
eat the win, so the pair job returns only (status, detail).

### The port

`decomp/tools/ae2run/src/formed.rs` (`run_pair`), daemon job
`"kind":"pair"`, shim `decomp/tools/gl/ae2run_formed.py`
(`run_case_rs`, mirroring `run_case` with the two module
globals as kwargs). Both runs execute in the daemon through
GL's `runner::run_vma`; the compare (CMP_REGS + SP, strict
non-stack memory, `frame_delta_explains` under
FRAME_RELATIVIZE, ENTRY_APSR on both sides) runs in Rust
using compare.rs's helpers. The scratch image crosses as hex
(≤64 KB); no snapshot ever crosses.

### The poke-page snapshot defect (convicted by the fail probe)

The 44-record sample produced only pass/nonreturn/skip
outcomes, so a stub-candidate probe
(`decomp/tools/gm/formed_failprobe.py`) was built to exercise
the fail branches. It caught a real defect — in GL's runner,
not in the pair compare: on 0x081e54ec stub C, Python's
detail was `memory writes differ (['scratch',
'win_04000000'])`, Rust's was `(['scratch'])`. Root cause:
the case pokes land at 0x0402464c/0x04024650 (a formed
structure field); the orig stores 0x01 over the first. In
`runner::run_vma` a poke whose target page is unmapped is
applied by a fallback that maps and fills the page — but
never entered it in the demand ledger, so the snapshot never
read the page back and every function write to it was lost.
Python pre-maps the windows and snapshots them whole, so it
sees the write. **Fix (in `run_vma`'s poke fallback):**
upsert the page as K_CONTENT (RAM window) or K_DATA
(outside) after the fallback write. Consequences, stated
plainly: the same defect sat in GL's semantic job — a
candidate differing only by a write to a poke-fallback page
would have passed the Rust differential. GL's 46-record
sample contains no such case (its corpora's pokes do not
hit the shape); GL parity re-run after the fix (fresh
results file, the harness is resumable and the first
invocation silently skipped — the re-run was forced and
verified record by record): **46/46 exact** (45 PASS +
1 INCONCLUSIVE, 5,888 per-case outcomes, verdicts and
detail strings identical). 27 of GM's 44 formed-sample records
carry RAM-window pokes, so the formed parity was re-run in
full after the fix (below).

### Parity

Sample: 44 already-adjudicated records (GI 11 PROMOTE +
11 STAY, FX 11 PROMOTE + 11 STAY, incl. population-B unit
heads whose spans come from the GC/GE records). Cases built
by the chains' own construction (derive + build_case over
PROFILES + null-first-ptr + string + scalar sweeps;
candidates compiled by compile_candidate from each record's
probe_source/probe_semantic_build), every case under both
flag configurations (A: defaults; B: FRAME_RELATIVIZE on,
ENTRY_APSR=0), base set at cap 40000 plus the chains' @300k
retry set where the base set yields no comparable case and
no fail. Harness `decomp/tools/gm/formed_parity.py`
(checkpointed per record; two runtime restarts during the
runs lost nothing).

- **43 records, 8,554 comparisons, 0 mismatches** —
  (status, detail) exact on every comparison. Statuses:
  2,124 pass / 6,212 nonreturn / 218 skip. Identical totals
  on the pre-fix and post-fix runs.
- **1 record is a Python-side error, not a mismatch:**
  0x081cd1a4 — `build_case` emits a >64 KB case image and
  Python's own `_run_vma` raises `UcError` on its unguarded
  scratch `mem_write` before any comparison (the chains'
  drivers record such records as errors the same way). The
  daemon was never reached; excluded from the totals.
- **Fail-path probe: 36/36 exact** after the runner fix
  (6 records × 3 stubs × 2 configurations), exercising all
  three fail branches with byte-identical details:
  `r0 differs` ×12, `sp differs` ×12, `memory writes
  differ` ×12. (Pre-fix: 34/36 — the 2 misses were the
  poke-page defect above.)

### Benchmark (paired, medians of 3, config B, base set)

| record | cases | Python | Rust | ratio |
|---|---|---|---|---|
| 0x081cfc1c | 79 | 28.28 s | 0.62 s | 45.7× |
| 0x081d47cc | 103 | 37.10 s | 0.98 s | 37.8× |

(The bench's remaining 4 records were cut off by the
measurement timeout under peak contention; the parity run's
paired per-record sums over all 43 records give the same
picture: 2,451 s → 73 s ≈ 34× in run 1's lighter contention,
5,556 s → 187 s ≈ 30× in run 2's heavier.) Per comparison:
~0.3–0.6 s → ~10 ms. Projected per 500-record tranche,
formed run_case work: ~35–55 h → ~1.2 h.

### Chain-level before/after (formed chain, seconds per record)

| stage | before GM | after §2 |
|---|---|---|
| adjudicate_sized (GL measurement) | 52–64 | — |
| of which run_case (Python) | ~40–55 | — |
| run_case via pair job | — | ~1–3 |
| coverage via §1 cover job | — | ~2.5 |
| residual (compile, derive, build_case, solver) | ~2–5 | ~2–5 |
| **formed chain total (phase-sum estimate)** | **52–64** | **~5–8** |

The total is a phase-sum estimate from the measurements
above, not a wired end-to-end run: wiring the shims into
ft_formed/gi_formed is the parent's integration step (the
Python modules are GJ-adjacent chain code; GM's brief was
default-off ports + shims).

### Gates (Ship-It list, this iteration)

(a) parity is the gate — exact, above, plus the fail probe
and GL's re-run; (b) counts re-derived from
`decomp/tools/gm/formed-parity.json`, not the harness's
summary prints; (c) `cargo build --release` clean (same one
pre-existing compare.rs warning); (d) name-scrub — 0 matches
across the new files; (e) segment confinement build — not
applicable (tools only, no `decomp/src` input).

## §3 Iteration 3 — re-profile and stop verdict

Re-profile of the whole formed adjudication
(`gi_formed.adjudicate_sized` under cProfile, 2
coverage-partial records, 88 s of profiled wall): the top of
the profile is entirely the two ported phases' Python
internals — seeded-window generation (`Random.seed` /
`getrandbits` / `randbytes`, 633k calls), Unicorn
`mem_write`/`mem_read`, and `_snap` (206 calls, 10.3 s
cumulative). Everything else in the adjudication —
compile_candidate, derive, build_case, gen_band.Func, the
joint steering solver — sits below the differential's
shadow on these records (no single residual phase reaches
even 5% of the adjudication's wall; the std chain's
re-profile is GL's table with §1's coverage line replaced,
RESULTS-GM §1).

**Verdict: targets exhausted.** (a) cover ported (4.0×),
(b) pair ported (~30–45×), (c) the re-profile convicts no
further phase at the 20% bar — the residual is a tail of
sub-5% phases whose ports would be solver-semantics
rewrites at high parity risk for single-digit-percent
returns. The series stops here per the brief's rule, with
one flag carried forward: `runner::run_vma` still
demand-fills, so the §1 fault-retry leak shape remains
latent there (the pair job inherits it; the 8,554-comparison
parity did not hit it, and in pair runs both sides share the
environment, which can mask it). Making run_vma pre-mapped
like cover would close it, at the cost of the seeded-fill
time GL measured (~35 ms per 12 MB native, before the §1
file cache — the cache would serve run_vma too). That is a
parent decision: it changes GL's runner and needs GL's
parity re-run, which GM's fail probe + parity suite now
makes cheap to check.
