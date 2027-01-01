# RESULTS-PU-P1-W3 — Unicorn engine hygiene audit (Item 2)

Answer-first: **no verdict moves; no harness code changed.** (a) Both chain
paths run native Unicorn **2.1.4**. (b) The TB-staleness trap **reproduces on
this engine** under instance-reuse, but the standing gate harness does not
have the exposure pattern: Python runners use a fresh `Uc` per run with all
code writes before the first `emu_start`, and the in-tree Rust runner's
pooled path already `ctl_remove_cache`s host-written image pages and the
per-run code overlay. (c) The exec-page store tax is **not measurable** on
this engine/arch (ratios 0.94–1.08×, i.e. noise) — clean negative, no
marking change.

Consumers exercised: the Python function-gate harness
(`decomp/cwork/tools/ae2_probe.py` `_run_vma`, `decomp/tools/pipeline.py`
`semantic_check`/`_run_one`, and `ft_formed.py`, which delegates to
`ae2._run_vma`) on the decomp-tools venv binding, plus source-level audit of
the Rust ae2run runner (`decomp/tools/ae2run/src/runner.rs`). The ae2run
production pin/resolver and daemon sources were not touched (Task PQ lane);
no Blood daemon binary was run.

Experiments: `decomp/cwork/pu/hygiene_exp.py` (committed aab73ac), run with
`~/workspace/airreps/decomp-tools/venv/bin/python hygiene_exp.py`.

## (a) Version pin — native 2.1.4 everywhere

| Path | Claim | Verified runtime fact | How verified |
|---|---|---|---|
| Python gate harness | venv package `unicorn 2.1.4` (pip metadata) | `unicorn.uc_version()` → `(2, 1, 33621247)`; binding `__version__` = `2.1.4`; bundled native lib `unicorn/lib/libunicorn.so.2` from the same wheel | live call in the venv interpreter, this run |
| Rust ae2run | `Cargo.toml`: `unicorn-engine = "2.1"` (a range, not a pin) | `Cargo.lock` resolves crate **2.1.5** (checksum `c16b5d51…`); the bundled `unicorn-engine-sys-2.1.5` source tree's own ChangeLog tops at **[Version 2.1.4]: September 9th, 2025** — the crate vendors native Unicorn 2.1.4 | Cargo.lock + vendored sys-crate source in `~/.cargo/registry` |

Pin state: Python side pinned by the venv wheel (2.1.4, exact). Rust side:
manifest is a semver range `"2.1"`, effective pin is Cargo.lock's 2.1.5
crate = native 2.1.4. No path runs ≤2.0.x, so P0B §2's snapshot/ctl surface
exists on both. Nothing changed.

## (b) TB-cache invalidation — reproduces on engine, pattern absent in harness

Experiment (hygiene_exp.py `exp_b`, Thumb `movs r0,#N; bx lr` at a fixed
address, sentinel return):

```
fresh_r0: 1
reuse_first_r0: 1
reuse_second_r0_after_host_write: 1        <- stale: host wrote movs r0,#2, old code ran
stale_reproduced: True
reuse_second_r0_after_remove_cache: 2      <- ctl_remove_cache(CODE, CODE+4) restores correctness
```

So the upstream trap is real on native 2.1.4. Exposure check — the harness's
run lifecycle, read before designing:

- `ae2_probe._run_vma`: `uc = Uc(...)` constructed **inside** the function,
  per run (line 177). Every code write (image at line 181, candidate overlay
  at 182, sentinel stub at 191) precedes the single `emu_start`. No TB can
  exist at write time; the instance is discarded after the run.
- `pipeline._run_one`: same shape — fresh `Uc`, write, one `emu_start`.
- `bootregion_probe.py`: fresh instance per probe function; stub writes
  precede its `emu_start`.
- Mid-run host writes that DO exist in `_run_vma` are data-only by
  construction: `call_model` `writes`/`abs_writes` (environment model,
  applied identically to both legs) and the `env_advance` counter word.
  Neither writes candidate code, and the instance is discarded afterwards,
  so no later run can execute stale bytes. Residual theoretical case — a
  call-model spec deliberately writing into the executed span mid-run — is
  not present in any standing spec read this run and would be a spec bug,
  not a harness-pattern exposure.
- Rust `runner.rs` pooled path (the one reuse pattern in the tree): the
  pool design comment and `Ctx::host_img` already implement exactly this
  discipline — host-written image pages are restored and
  `ctl_remove_cache`d at cleanup, and "the code overlay is rewritten per
  run and its range ctl_remove_cache'd before running". Guest writes are
  SMC-handled by Unicorn itself. Already mitigated in source; the
  production daemon pin that ships this is PQ's lane and was not touched.

**Outcome: case (2)-equivalent for standing verdicts.** The trap reproduces
on the engine but not under any standing harness usage pattern, so no fix
is applied and no control-sample re-run is owed (no code changed; nothing
can have moved). Exposure-scope statement, negative form: no standing
verdict class (Python fn_diff / ft_formed / pipeline semantic gates, or the
Rust runner's gates) ran under the affected pattern — Python gates by
fresh-instance construction, Rust pooled gates by the in-source
remove-cache discipline above. Standing rule for future code, recorded
here: any future instance-reuse in a Python harness must
`ctl_remove_cache` every host-written code range before the next
`emu_start` (one call, proven above).

## (c) Exec-page store tax — clean negative on ARM/Thumb

Region inventory (all regions in both harnesses are EXEC today):

- Python `_run_vma` / `_run_one`: every `mem_map` uses the binding default
  `UC_PROT_ALL` — image window (executes: correct), RAM windows, stack,
  scratch, sentinel (executes its `bx lr` stub: correct), demand pages.
- Rust runner/cover/probe: every map is `Prot::ALL`, same shape (daemon
  source — PQ lane, not changed here).

Measurement (hygiene_exp.py, interleaved A/B, 7 reps each, medians and
mins; final run at load average ~1.0 — earlier contended runs gave
inconsistent 0.7–1.9× ratios in both directions, the signature of host
contention, and were discarded):

```
C1 same-address store loop, 5,000,000 stores:
  ALL (UC_PROT_ALL):        median 0.1160s  min 0.1105s
  RW  (READ|WRITE, no EXEC): median 0.1232s  min 0.1065s
  ratio ALL/RW: median 0.94x  min 1.04x
C2 walking store loop, 2,000,000 stores over an 8 MB data region:
  ALL: median 0.1053s  min 0.0828s
  RW:  median 0.0977s  min 0.0835s
  ratio ALL/RW: median 1.08x  min 0.99x
```

The reporter's ~15× was an x86 loop (P0B §2, speakeasy issue). On this
ARM/Thumb softmmu the effect is inside ±10% noise in both loop shapes.
The long Unicorn runs in this programme are gate batches, not the TS CM4
boot leg, and per-run cost there is dominated by fresh-instance setup
(16 MB image write per `_run_vma` call), not guest stores. **No marking
change applied**: the measured gain is ~0, and demoting regions is not
free of verdict risk (demand-mapped data pages and the RAM windows are
reachable by wild/pointer-chased fetches in the gate models; a non-EXEC
demotion would turn executed-seeded-bytes behaviour into fetch faults).
Revisit only if a future engine upgrade shows a real delta on this arch.

## Boundaries kept

No daemon/pin/resolver changes, no ledger changes, no gating-population
changes, nothing flashed. Only additions on this branch: the experiment
script and this report.

Token-savers: rtk 11 calls, ctx 0 calls
