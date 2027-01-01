# Task PX Phase 1 — W3: verdict-neutral cache caps in ae2run

Date: 2027-01-01 (Europe/Madrid), worker W3. Branch `px-mem`,
code commit `eac28b7a2`. Blanket execution authorization (the
maintainer, 2026-12-29, renewed 2027-01-01) covered all local
build/test steps.

## Headline

Caps landed, verdicts **identical** on both regression runs, and
the control-job peak fell from 487,716 kB to **103,884 kB**
(second run; first run snapshot 110,000 kB) — the new binary
**meets the ≤ ~300 MB control-peak target with ~196 MB to
spare**. The 40-job ceiling fell from 700,048 kB to
**147,396 kB**. The Unicorn TB-cache ctl variant was **not**
attempted: the decision rule triggers it only if the capped
control peak stays > ~300 MB, and it does not.

## 1. Code diff (smallest diff, no new dependencies, no new unsafe)

| File | Change |
|---|---|
| `decomp/tools/ae2run/src/cover.rs` | wincache: `MAX_SETS = 144` set-count bound replaced by byte cap `MAX_BYTES = 48 * 1024 * 1024` (48 MiB, ~4 sets of 12.02 MiB). On insert, whole least-recently-used sets (existing per-case tick LRU, never the inserting case) are evicted in a loop until `total_cached_bytes + new_fill <= MAX_BYTES`. Zero-window sharing untouched. Doc comments updated. |
| `decomp/tools/ae2run/src/runner.rs` | ORIG_CACHE: clear-at-bound threshold `map.len() > 2048` → `map.len() >= 128` (clear-at-bound chosen over LRU: one-line diff, the cache already had the cliff-clear shape). |

Total: 2 files, 30 insertions, 18 deletions (`git diff --stat`
at commit time). No other behaviour changes.

### Determinism argument (verdict-neutral by construction)

- **wincache**: a fill is `seeded_window(wbase, wsize, case)`
  (`mt.rs:190-194`), a pure function of its arguments: each page
  is `seeded_page(page_addr, case)` with
  `seed = page_addr * 2654435761 + case * 97 + 0xAE2`
  (`mt.rs:183-188`), generated into a fresh buffer by
  `seeded_window_into` (`mt.rs:260+`). It reads no cache state,
  no globals other than the `GEN_SERIAL` scheduling flag, which
  the code itself documents as byte-identical either way
  (`mt.rs:196-202`). The cache (`cover.rs` `wincache::window`)
  only memoises the returned `Arc<Vec<u8>>`; a miss — including
  a post-eviction miss — regenerates the identical bytes.
- **ORIG_CACHE**: keyed by `orig_key(code, addr, regs_in,
  scratch_in, case, zero_ram, opts)` FNV bucket with full-key
  compare on hit (`runner.rs:1779-1787` pre-change numbering).
  On a miss or after a clear, the entry is recomputed by the
  same `run_vma_filled(...)` call (`runner.rs:1789-1790`).
  Eviction changes only whether the Snap is recomputed, never
  its contents. The candidate side was never cached and is
  untouched.

## 2. Build

- `decomp/tools/ae2run/build.sh --v2` under
  `~/workspace/tools/supervisor/batch-run`, exit 0
  (2 pre-existing `unused_mut` warnings in `compare.rs:113` /
  `formed.rs:50`, unrelated to this change).
- Built binary: `decomp/tools/ae2run/target-v2/release/ae2run`,
  md5 `8a6e785d4e6c602df627bb85d322375e`, stamp
  `ae2run.hostsig.json` written by build.sh
  (`variant: v2`, hostsig `ce3fd0536697590d`).
- Non-canonical pin (production binary **not** overwritten):
  `~/workspace/airreps/px-scratch/ae2run-v2-px`, md5
  `8a6e785d4e6c602df627bb85d322375e`, with
  `~/workspace/airreps/px-scratch/ae2run-v2-px.hostsig.json`
  beside it. Production binary re-verified after all runs:
  md5 `32ef6f1f67b95a773cbee8759916a6a1` (unchanged).

## 3. Regression (fail-closed, AE2RUN_BIN-selected daemon)

Driver: chain venv python, `cwork/tools/fn_diff_test.py` from
`px-wt/decomp`, sampled with W1's `orch.py` method
(`~/workspace/airreps/px-scratch-w3/orch.py`, W1 sampler with
parameterised binary + an argv[0] match fix so the sampler no
longer matches its own wrapper shell). Raw evidence in
`~/workspace/airreps/px-scratch-w3/`.

| Run | Production (32ef6f1f…) | New pin (8a6e785d…) | Match |
|---|---|---|---|
| Control `0x0834615c --corpora a` | `0x0834615c IDENTICAL [a:35]` (re-run fresh this session) | `0x0834615c IDENTICAL [a:35]` (two runs) | exact |
| 40-job growth list `--list growth-list.txt --corpora a` | W1's recorded verdicts reused (`~/workspace/airreps/px-scratch-w1/growth.log`, cited per brief; not re-run) | full 40-line log `diff`ed against W1's log: **empty diff** | exact |

The growth-list match includes the one pre-existing DIVERGENT,
with identity: `0x081cae68 DIVERGENT [a:35] — 34 divergent
case(s)`, and the growth driver exit code 1 on both. No verdict
delta anywhere; the build ships (as a scratch pin — admission
below is the remaining gate for any canonical use).

## 4. Fresh admission

Via the host layer, exactly as the standing flow:
`ae2run_host.admit(Path("~/workspace/airreps/px-scratch/ae2run-v2-px"))`
returned, verbatim:

```
ADMIT_OK False
gv_admit: REJECTED /home/hatch/workspace/airreps/px-scratch/ae2run-v2-px: parity sample too small (2)
```

Not worked around (per brief: the production binary was not
touched). Note on the cause, read from `gv_admit.py:69-71`:
the gate builds its parity sample from the current tree
(`P.build_sample(2)`) and fails if it yields < 4 records; the
sample size is a property of the px-wt tree state, not of the
binary under test. Admission of this md5 into the canonical
chain remains outstanding until a tree state yields a full
sample; the regression above is the verdict evidence for the
binary itself.

## 5. Measurements (same /proc sampling method as W1)

| Metric | Production (W1 / this session) | New pin | Delta |
|---|---|---|---|
| Idle RSS, daemon after init (direct spawn, 1 s settle, this session) | 5,460 kB (W1's in-driver figure: 22,000 kB) | 5,492 kB | ~0 |
| Control job peak RSS | 487,560 kB (W1); 487,716 kB (fresh re-run) | **103,884 kB** (run 2; run 1 snapshot 110,000 kB) | −383,832 kB (−78.7%) |
| Control peak PSS_Anon | 484,108 kB (W1) | 100,500 kB | −383,608 kB |
| Growth curve, cumulative max RSS @ job 1 | 487,548 kB | 106,068 kB | −381,480 kB |
| @ job 5 | 487,548 kB | 106,068 kB | −381,480 kB |
| @ job 10 | 487,596 kB | 106,084 kB | −381,512 kB |
| @ job 20 | 645,332 kB | 128,636 kB | −516,696 kB |
| @ job 40 (ceiling) | 700,048 kB | **147,396 kB** | −552,652 kB (−78.9%) |
| Growth peak PSS_Anon | 696,584 kB (W1) | 143,760 kB | −552,824 kB |

Growth shape, new binary: ~106 MB through job 10, then a slow
creep (~+1–2 MB per distinct job class) to 147,396 kB at job
40 — the two convicted caches no longer drive growth; the
remaining creep is the per-record retained state W2 ranked
below the caches (pools/TB), out of this phase's scope.

## 6. TB-cache ctl variant

Not attempted, per the decision rule: capped control peak is
103,884 kB ≤ ~300 MB. (The crate-binding check was therefore
not needed either.)

## 7. Decision statement

- Control peak ≤ ~300 MB: **YES** — 103,884 kB (~101 MiB).
- 40-job ceiling now: **147,396 kB** (~144 MiB), down from
  700,048 kB, and still creeping slowly — a longer session's
  ceiling is set by the remaining per-record retention, not by
  these two caches.
- Verdicts: unchanged, proven on control (fresh, both
  binaries) and on the full 40-job list (exact log diff).
- Remaining gate: fresh admission rejected on a tree-state
  sample-size condition (verbatim in §4), not on the binary.

Skipped / not checked: production 40-job baseline re-used from
W1's shard (per brief allowance) instead of re-run; formed-state
standalone population not run (same named blocker as W1).
Risk: none known for verdicts — both caps only force
deterministic recomputation, and the empirical regression
confirms it.
