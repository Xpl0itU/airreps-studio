# RESULTS-IB — fw-opt: the phase-4 iteration harness for the CM4 conversions

HZ ranked plan item 2, serving loop spec §4's iteration
protocol for the 7,238 S865 C conversions. fw-opt is a Rust
driver (`decomp/tools/fw-opt/`, std-only, no native code)
around the existing machinery — it reimplements nothing:

- **Build**: `build_segment.py --model 865 --baseline custom`
  (stock-confinement verdict + built sha256), run on the
  shipped tree for the baseline and again with the variant
  swapped in for exactly one function's source file.
- **Behaviour**: `fw_opt_driver.py` configures the formed
  chain exactly as `hm_run.py` does (the standing GU/HB + HM
  configuration: HA_EXT + per-record ha_produce analysis,
  HM frame-shift calibration, JOINT_STEERING/GI_EXT, M1 off)
  and adjudicates one record through
  `gi_formed.adjudicate_sized`. All execution runs on the
  ae2run daemon through the chain's own wiring; the GV guard
  refuses Python adjudication, so a daemon/admission failure
  is a loud abort here, never a substitute verdict.
- **Size**: the compiled candidate's `.text` bytes from the
  chain's own compile (cprobe section build of the source
  under test, with the chain's FP_HARD auto-detection).
  Byte identity (the C-byte tier) is claimed only when that
  compile has no undefined symbols and its bytes equal the
  original span.
- **Instruction counts**: recorded as null. The chain's
  entry points (`gi_formed.adjudicate_sized`, the daemon
  client) do not expose executed-instruction counts; the
  table says so rather than inventing a metric.

## §1 The iteration rule (§4 applied)

Verdict tiers: FAIL < no-comparable < coverage-partial <
C-semantic < C-byte. A variant is **discarded** if its tier
drops, its failure count rises, its covered blocks fall, or
its `.text` size grows. It is **kept** only when behaviour
holds (tier, failures, coverage) and size shrinks (or the
tier improves with no size growth). Identical rows are
**no-change**. One variant per record per run; the shipped
source is restored after every variant and byte-verified,
and a final segment build must reproduce the baseline
fingerprint (`tree_restored`) or the run aborts.

Fail-closed evidence (all exercised, not just coded):
- A run whose driver cannot start (wrong interpreter, no
  capstone) aborted with exit 1 and a table marked
  `"complete": false` naming the failure — this happened
  for real during development (relative `--repo` path
  broke the venv resolution; the loader now canonicalises
  the repo path) and is the designed behaviour.
- A deliberate bad build config (`gcc99@-Os`) aborts the
  same way: exit 1, `complete: false`, error recorded.
- Restore is byte-verified per record; a mismatch aborts
  with the tree state named in the error.

## §2 Zero-delta self-check — PASS

Gate set `decomp/cwork/fw-opt-selfcheck.json`, one record
per class, each run through the full swap/build/adjudicate
path with the identity variant (run: 2 min 04 s wall on this
box, incl. 6 segment builds at ~18 s each):

| address | class | standing | baseline | identity variant | Δbytes | decision |
|---|---|---|---|---|---|---|
| 0x082ba8f8 | C-byte | C-byte | C-byte, 22 cmp, 1/1, 64 B | identical | 0 | no-change |
| 0x081ca518 | folded unit | C-semantic | C-semantic, 46 cmp, 15/15, 684 B | identical | 0 | no-change |
| 0x081d0784 | FP_HARD | C-semantic | C-semantic, 21 cmp, 13/13, 192 B | identical | 0 | no-change |
| 0x0823ae2a | plain C-semantic | C-semantic | C-semantic, 28 cmp, 7/7, 388 B | identical | 0 | no-change |

Every row: verdict identical to the ledger standing, all
deltas (size, comparable, failures, blocks) zero, identity
segment builds reproduce the baseline sha256, final build
reproduces it again (`tree_restored: true`). Tables:
`fw-opt-selfcheck-table.json` / `.md`.

Per-record build configs are part of the record's proof,
not a harness default: 0x082ba8f8's byte identity holds at
gcc15@-Os (its FR proof header) — at gcc13@-Os the same
source compiles to a different register allocation (first
byte differs) and the row honestly reads C-semantic, not
C-byte. The gate set records each record's config in the
job file; fw-opt's default is gcc13@-Os, overridable per
record. (This is the HG config-sensitivity class, surfaced
in the open: fw-opt reports the verdict under the config
it was told to use.)

## §3 Demonstration iteration — one real variant, end to end

Job `decomp/cwork/fw-opt-demo.json`: compiler-flag variant
of the mid-size C-semantic function **0x0823ae2a** (354-byte
stock span), source unchanged, gcc13@-Os → gcc13@-O2
(run: 34 s wall):

| | verdict | comparable | failures | blocks | .text bytes |
|---|---|---|---|---|---|
| baseline (gcc13@-Os) | C-semantic | 28 | 0 | 7/7 | 388 |
| variant (gcc13@-O2) | C-semantic | 28 | 0 | 7/7 | 420 |
| delta | — | 0 | 0 | 0 | **+32** |

**Decision: discard.** Behaviour holds exactly, but size
regresses by 32 bytes and nothing improves — §4 keeps only
when no metric regresses and at least one improves. The
outcome is what the numbers say; -O2 is not a free win on
this function. Table: `fw-opt-demo-table.json` / `.md`.
0x0823ae2a is not in the segment build's placed set
(modules.json covers the byte-PASS placed subset), so the
segment build is unchanged by the swap — recorded per row
as `placed_in_segment_build: false`; the confinement gate
still ran on both builds and passed.

## §4 Usage

```
decomp/tools/fw-opt/build.sh          # cargo build --release
decomp/tools/fw-opt/target/release/fw-opt \
  --repo <fork-rewrite> --job <job.json> \
  [--self-check] --out <table.json> [--md <table.md>]
```

Job records: `address`, optional `build` (default
gcc13@-Os), optional `variant_source` and/or
`variant_build`. Exit codes: 0 complete (self-check
passed, if requested), 1 aborted (table written, marked
partial), 2 self-check gate failed. The chain interpreter
is `$FWOPT_PYTHON`, else the decomp-tools venv beside the
repo, else `python3` (which fails loudly at import if the
chain's dependencies are absent — by design).

## §5 Gates checklist (Ship-It pattern)

- (a) Figures from raw outputs: §2/§3 tables are the
  harness's own emitted JSON/MD, reproduced in this run.
- (b) Counts re-derived: 4/4 gate records reproduce their
  ledger standings; the folded record's 46 comparable /
  15 blocks match the HT/HW/HY control figures exactly.
- (c) Sources build as a set: `cargo build --release`
  clean (one dead-code warning); driver is the chain's
  own modules, imported unchanged.
- (d) Name scrub: 0 matches for the maintainer's personal
  name across all new files.
- (e) Confinement: every segment build in every run above
  reported `confinement_pass: true`, including the final
  post-restore build of the self-check.

## §6 Scope limits (named, not hidden)

- Records whose shipped source names its entry with a
  descriptive symbol (not `fn_<addr>`/`func_<addr>`) are
  refused by the formed chain's own symbol derivation;
  fw-opt aborts loudly on such a record. The gate/demo
  records are all fn-named, as are most gen_band sources.
- The segment build places only its byte-PASS manifest
  subset (~1,000 functions); for other records the swap
  cannot move the segment build, and the row says so.
  Their size evidence is the candidate compile, which is
  the artefact the conversion proofs themselves used.
- One chain configuration (hm_run's standing one) is the
  harness's adjudication recipe. Records promoted under
  materially different configurations may not reproduce
  their standings under it (the HG 117-record class);
  fw-opt reports what its recipe measures and never
  rewrites a standing.
