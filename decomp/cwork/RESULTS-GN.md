# RESULTS-GN — ae2run hardening + further optimisation

Task GN (2026-12-23/24). Direction: reliability and negative
testing first, speed second; and (maintainer, 2026-12-23)
bring the numbers as close to 0 as possible while keeping
feature parity, no weird tricks — case counts, compare
rules, seed streams and verdict semantics are never reduced
or approximated; every lever must prove itself through the
same parity + mutation battery.

Contention caveat (all numbers): ~1.5 shared cores, Task GJ
(band 5) running on the Python chain throughout; timings
are medians of ≥3 repeats unless stated.

## §1 Item 1 — run_vma pre-mapped (the GM §1 latent shape, closed)

Change (`decomp/tools/ae2run/src/runner.rs`): `run_vma`'s
environment is now `_run_vma`'s own shape — image window
(16 MB) mapped and filled with the stock image + code
overlay, the three RAM windows mapped and pre-filled with
the seeded (or zero) window bytes served by the cover job's
file cache, then stack / scratch / sentinel as before. The
MEM_INVALID hook survives only for out-of-window accesses
(the Python model's own exposure). The snapshot reads the
RAM windows back whole and reports pages differing from
the fill, as `_snap` does; the demand ledger now carries
only out-of-window data pages (the GM poke-fallback upsert
is retained — its pages are pre-mapped now, so the
whole-window readback covers them by construction).

Why: GL's demand-fill shape is observably unsafe in
Unicorn 2.1.4 — a MEM_INVALID write-fault retry mid-run
leaves state in which a later code-hook callee redirect is
not honoured for the target's first instruction (convicted
on the coverage runner, 0x082a099c cases 11/35,
RESULTS-GM §1). In-window faults can no longer occur in
run_vma, so the shape is closed there, not merely unhit.

Cost, measured honestly: a run now pays the environment
build the Python runner pays. The first GN build served
the fills from GM's 3.2 GB on-disk window cache — on this
box, with GJ and the parity harness churning memory, those
reads cost ~400 ms per window set (measured: 20 read sets
in 8.0 s), making a 128-case check take 26–121 s, SLOWER
than Python. That sub-shape was reverted within the task:
fills are generated in-daemon (lever 3, §3) and cached in
memory. Warm numbers on the final build (same daemon,
repeat jobs): 128-case semantic check ≈ 22 s vs Python's
46.6 s (GL) — the pre-mapped shape's floor on this box is
the ~28 MB of environment writes + 12 MB snapshot readback
per run, and §3 records what remains on the table.

Regression battery after the change: §2 (GL parity fresh
re-run + GM fail probe + cover/formed spot re-runs) and
the §2 mutation battery, all on the final binary.

## §2 Item 2 — negative-testing battery (all on the final binary)

Tool: `decomp/tools/gl/mutation_battery.py` (modes
semantic / pair / cover, checkpointed, resumable; results
in `mutation-results.json`, `mutation-pair-results.json`,
`mutation-cover-results.json` beside it). Mutants are made
only in EXECUTED candidate code (hit sets from the cover
job over the semantic case set): bit flips in an
instruction's first/last byte, condition-code flips,
NOP-outs, 32-bit halfword swaps, immediate bumps. Python
is the ground truth; the assertion is exact agreement
(verdict + detail string — the semantic detail names the
first failing case — plus the full per-case outcome trace
for the semantic job).

- **Semantic job: 240 mutants over 24 records, 0
  disagreements, 0 errors.** Python convicted 171
  (89 FAIL + 82 INCONCLUSIVE — the candidate faulting or
  not returning where the original completes); 69 mutants
  still PASSed in Python (mutations in code whose effect
  the case set cannot observe) and the Rust job PASSed
  exactly the same 69, with identical details and traces.
  Operators: bitflip_first 73, bitflip_last 72, imm_bump
  44, nop_out 36, swap_hw 14, cond_flip 1 (few bare Bcc
  sit at the sampled executed offsets; the operator ran
  where the shape exists).
- **Pair job: 320 case-rows (8 records × 5 mutants × 8
  cases), 0 disagreements.** Python: 169 fail + 73
  nonreturn convicted, 78 pass controls — (status, detail)
  identical on every row. This set includes the
  poke-page write class by construction of the sample
  (GM's defect shape): GM's own fail probe re-run on the
  final binary, 36/36 exact (`tools/gm/formed_failprobe.py`).
- **Cover job: 640 case-rows (8 records × 5 mutants × 16
  cases), 0 disagreements** — completed flags (562/640 on
  both sides) and full PC hit sets identical per case.
- **Item 1 regression battery, complete:** GL parity
  re-run forced fresh (results file deleted first; the
  harness is resumable and a skipped run looks like a
  pass): **46/46 records, 5,888 per-case outcomes, 0
  mismatches** on the pre-mapped build; parity spot
  re-run on the FINAL binary (after the fill-source swap
  and memoisation landed): **19 records, 2,432 cases, 0
  mismatches** (`parity-results-gn-spot.json`). Cover
  spot: the battery's cover mode above runs the final
  binary against live Python `_run_cov` per case.

### Adversarial robustness (`tools/gl/robust_probes.py`)

- Malformed JSON line → `{"error": ...}` reply, daemon
  alive and correct on the next job.
- Pair job with a >64 KB scratch (the 0x081cd1a4 shape):
  the daemon returns Python's own error text,
  `Invalid memory write (UC_ERR_WRITE_UNMAPPED)`, as a job
  error instead of running on a truncated scratch; the
  formed shim raises it, as `run_case` raises the UcError.
  Next job answers correctly.
- Oversized code (1 MB orig/cand): bounded reply
  (INCONCLUSIVE, 0.5 s), daemon alive.
- Thrash mutants (12 random multi-bit mutants of one
  record, 32 cases, both runners): every verdict and
  detail agreed; worst absolute Rust time 1.0 s vs
  Python 0.3 s. The probe's ratio criterion (>2× = fail)
  tripped at 3.4× — recorded as a probe FAIL with the
  numbers, and the substance stated plainly: at these
  magnitudes the gap is the pre-mapped environment's
  fixed per-run cost on runs Python exits in ~5 ms, not
  a stall. Every daemon run is bounded by the same
  instruction cap Python uses; GL's 524 s pathology was
  a 128-case demand-paging workload and does not
  reproduce on the pre-mapped shape (bounded, agreeing).
- Stale-cache corruption: GN deleted the disk cache from
  the data path (§3 lever 3), so the GM-era 3.2 GB file
  in `target/` is dead weight. Corrupting it in place
  (three offset flips) changed nothing: a cover job
  afterwards matched Python ground truth exactly. There
  is no cache-corruption surface left to defend. (The
  probe's first version loaded the file into memory and
  got itself OOM-killed; fixed to corrupt by offset, and
  the kill is recorded here rather than hidden.)

## §3 Item 3 — speed: lever-by-lever, measured

| lever | baseline → with lever | verdict |
|---|---|---|
| 1. Original-side memoisation | repeat semantic job (128 cases, same daemon): 41.2→28.9 s, 37.5→30.6 s, 37.2→24.0 s | KEPT — full-key-material cache in the daemon (image tag, code, regs, full scratch, every RunOpts field); candidates never cached; only Ok results cached; bounded (clears past 2,048 entries). Steering re-runs a record against many candidates, so the orig side is paid once per (record, case, options) per daemon lifetime. |
| 2. Resident image + dirty-page reset | resident image: already the daemon's shape (init once, all jobs). Dirty-page instance reuse: sized, NOT taken | The remaining per-run cost is environment writes (~28 MB) + snapshot readback (12 MB). Reusing instances with write-tracked reset is the one lever that could approach GL-era run times, but its failure mode is stale state leaking between runs — precisely the defect class this programme keeps convicting — and it changes every job's core. It needs its own parity campaign; recorded as the named follow-up, not smuggled in. |
| 3. In-daemon seed generation | disk cache read ~400 ms/window-set (measured, contended) → generation ~106 ms/set contended (~35 ms light, GM) + bounded in-memory fill cache; warm semantic check 45.5→21.8 s across the change | KEPT — the disk cache is out of the data path entirely; fills are CPython-exact MT output generated in-daemon and shared by a differential's two sides (generated once per case, not per run). |
| 4. First-fail exit | verified in the Python source: `semantic_check_vma` returns at the first FAIL and at the first candidate error; `compare.rs` already returns identically. `block_coverage` runs all cases on BOTH sides (the union is the semantics); pair is per-case | ALREADY SATISFIED — no change, no semantics touched. |
| 5. TB/JIT cache persistence | unicorn-engine 2.1.5 exposes `ctl_request_cache` / `ctl_flush_tb` per instance only; there is no cross-instance TB serialisation in Unicorn 2.1 | DROPPED — not available in the binding; TBs already stay warm within an instance's run. Cross-instance warmth is lever 2's territory. |
| 6. Honest sharding | not shipped | The daemon is one job at a time per process and the shims spawn one daemon per driver process; the chains already shard records across processes (GJ ran 3). On this 1.5-core box under GJ contention a second worker competes for the same cores; the honest measurement is post-GJ. Not claimed. |

`fault_check_vma` port: NOT justified by measurement of
its share — it serves exactly 3 declared records
(verify_dz.FAULT_EQ: the fault stub + two fatal handlers),
one 128-case check each, once per record across the whole
programme. Three one-off checks are not a phase; the
Python path stands.

### End-to-end, measured (not phase-summed)

`tools/gl/gn_e2e.py`: the std chain's verify stage exactly
as `verify_band.main` runs it per record —
`semantic_check_vma(cases=128)` + `block_coverage` — on
the real primitives vs the shims substituted, 6 records,
same candidates. **Verdicts, details and coverage
identical on all 6.** Wall per record: Python 73.3–81.9 s
→ Rust 26.3–42.3 s (first record carries the shared
daemon's cold start; steady state ≈ 26–28 s).

### The three columns (verify stage per record: 128-case
semantic check + coverage)

| | Python | post-GL+GM | post-GN |
|---|---|---|---|
| semantic check | 46.6 s (GL) | 1.38 s | (combined below) |
| coverage | 10.2 s bench / 21–23 s GT (GM) | 2.5 s | (combined below) |
| **verify stage, measured e2e** | **73.3–81.9 s** | **≈3.9 s phase-sum, on the retired demand-fill shape** | **26.3–42.3 s** |

Read the middle column with its caveat: GL+GM's speed
rested on the demand-fill runner that GM §1 convicted
and GN §1 retired on correctness grounds. GN's ports are
~2.7× faster than Python at the verify stage with the
sound environment; the distance back to GL-era numbers
is the pre-mapped environment's fixed cost, and lever 2
(instance reuse) is the named, separately-provable path
to closing it. Full std chain context (GL profile):
Python 74–93 s/record end-to-end, of which the verify
stage above is the ported share; the probe stage's
compiler ladder was not shimmed in the e2e run.

## §4 Item 4 — soak

`tools/gl/soak.py`: one daemon session, **2,000 mixed
jobs** (678 semantic / 691 pair / 631 cover, including
mutated candidates), 900 s wall under GJ contention.
**Zero errors, zero panics, zero hangs; daemon alive at
the end.** RSS: 5 MB at start → 238 MB after 200 jobs
(fill cache + orig cache warming) → 314 MB at job 2,000
(+76 MB over the last 1,800 jobs — the bounded caches
doing exactly what their bounds say).

## §5 Gates (Ship-It list)

(a) parity is the gate — §1/§2, exact everywhere;
(b) counts re-derived from the battery/probe results
files, not harness summaries; (c) `cargo build --release`
clean (one pre-existing `unused_mut` warning in main.rs,
not GN's); (d) name-scrub — 0 matches across all GN
files; (e) segment confinement build — not applicable
(tools only, no `decomp/src` input; the parent's
post-integration rebuild remains the real check).

Skipped, named: instance reuse (lever 2, follow-up with
its own campaign); 2-worker sharding measurement
(post-GJ); the fault_check_vma port (3-record share).
