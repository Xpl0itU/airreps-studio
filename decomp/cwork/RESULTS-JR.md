# RESULTS-JR — JH-1 provenance binding + JH U1–U3 Python-path settlement

Task JR closes Task JH's one convicted finding (JH-1) and settles
JH's three unproven Python-adjudication items (U1–U3) by execution.
U4/U5 were out of scope and remain recorded as unproven (standing).

## 1. JH-1 — the fix (provenance binding)

JH-1 (RESULTS-JH §3): `verify_band.py` and `fp_probe.py` trusted
checkpoint output entries with no provenance binding. A pre-seeded
entry for a nonexistent candidate was counted as a confirmed verdict
without the candidate ever being read, compiled, or executed.

Both tools now attach a provenance record (schema 1) to every fresh
entry and re-verify it on resume:

- `verify_band.py`: provenance binds the merged record (hash), the
  candidate source (SHA-256 of its bytes), the original span
  {address, size, SHA-256 of the stock bytes}, the build config
  (compiler, opt level, CPU flags, fp_hard, leaf), the candidate
  bytes hash (when candidate bytes were produced), and a tool stamp
  (SHA-256 over verify_band/cprobe/ae2_probe/gen_band sources plus
  the resolved ae2run daemon binary, or a python-ground-truth marker
  in declared ground-truth mode).
- `fp_probe.py`: provenance binds the population row (hash), the
  original span, the candidate source hash, a probe-config hash
  (case count, compiler configs, opt levels, CPU flags), and the
  same style of tool stamp.

Resume semantics (both tools):

- Provenance matches → the entry is counted and marked
  `verified-resume`. The resume workflow tranches depend on keeps
  working (positive controls T3b/T4, and the band re-run §4 where
  13 entries resumed as verified after an OOM kill).
- Provenance mismatch → the entry is moved to a top-level
  `provenance_excluded` dict in the output file (kept for audit,
  never counted), a `[JR] PROVENANCE EXCLUDED` line is logged with
  the reason, and the record is re-run if it is in scope.
- No provenance (legacy files) → excluded the same way, counted
  only under the new explicit `--allow-legacy-resume` flag, which
  logs a loud `[JR] LEGACY RESUME` line per entry.
- Summary output reports excluded and legacy-resumed counts;
  fp_probe's tier counter covers counted entries only.

## 2. Regression evidence — `cwork/tools/test_jr.py` (12/12)

- T1 (JH-1 replay, verify_band): seeded "confirmed C-semantic"
  entry for 0x081cb500 with source `definitely_missing_jh.c`.
  Pre-fix: printed `confirmed 1/1`, exit 0, candidate never read.
  Post-fix: entry provenance-excluded, record re-run, run fails
  closed on the missing source (exit 1).
- T2 (JH-1 replay, fp_probe): seeded "C-byte" marker entry for
  0x081cb500. Post-fix: marker excluded (preserved only in
  `provenance_excluded`), the record is genuinely probed and earns
  its tier on the merits (C-semantic on this run).
- T3 (positive control, verify_band): fresh run over 3 real band2
  records writes provenance-carrying entries, all confirmed; a
  second run resumes all 3 as verified in 2.3 s with identical
  adjudications and verdicts.
- T4 (positive control, fp_probe): the T2 output resumed — entry
  kept without re-probing, tier and provenance byte-identical.
- T5–T7: the U1–U3 closures below.

## 3. U1–U3 — verdicts, with execution evidence

All three paths were first shown to adjudicate TODAY (pre-fix
executions), then closed.

### U1 — `ae2run_probe` Python fallback: COULD adjudicate → CLOSED

Pre-fix: invoking `_fallback` exactly as `probe_fn_rs` does, on the
real record 0x081e4e00 at the production case count (32), returned a
Python-produced tier "C-semantic — semantic PASS (gcc13@-Os)" in the
default environment. Closure: `_fallback` now raises a clear
RuntimeError ("Python fallback refused … set AE2RUN_GROUND_TRUTH=1
only inside a declared ground-truth harness") unless
`AE2RUN_GROUND_TRUTH=1`. Declared ground-truth harnesses keep the
Python reference implementation. T5: refuses by default (exit 3);
runs in ground-truth mode.
Caller impacts (recorded, files not modified): `probe_parity.py`
does not declare ground truth — a tripwire there now raises instead
of silently falling back, which is the intended fail-closed
behaviour; `hf_profile.py` also calls `probe_fn_rs` and inherits the
same closure.

### U2 — `verify_band.classify_frame_address`: COULD adjudicate → CLOSED

Pre-fix: on 0x08215634 in default daemon mode, the daemon extended
verdict was FAIL, yet the entry came out "confirmed C-semantic
(frame-address caveat)" with frame_delta 1040 — the confirmation was
produced by the Python `classify_frame_address` path
(`classify_frame` → `_run_vma`). Closure: `classify_frame_address`
raises RuntimeError in daemon mode; verify_band records
`frame_classification_refused` on the entry and the record fails
closed (it adjudicates on the daemon verdict alone, i.e. a
downgrade). The Python classifier remains available only in
declared ground-truth mode. T6: refuses in daemon mode; in
ground-truth mode it reproduces the historical delta (1040) for
0x08215634 exactly.
Inherited impact: `verify_dn.py` and `verify_do.py` call
`vb.classify_frame_address`; they inherit the daemon-mode refusal
(fail-closed) and work unchanged in ground-truth mode.

### U3 — `fq_steer` direct Python calls: COULD adjudicate → CLOSED

Pre-fix: `fq_steer.py --addr 0x081cc090` produced "confirmed
C-semantic (FQ steering), blocks 12/12, steered 1" with its extended
verdict and strict compares produced entirely by Python
`semantic_check_vma` / `_run_vma`. Closure: the extended check is
routed through the daemon (`semantic_check_vma_rs`) in daemon mode,
and `strict_compare` raises RuntimeError in daemon mode (no daemon
job returns the raw per-case register/memory state it needs, so a
steered confirmation cannot be produced in daemon mode at all).
Both Python paths remain for declared ground-truth mode. T7:
strict_compare refuses in daemon mode; fq_steer in daemon mode on
0x081cc090 fails closed (exit 1, refusal logged, no adjudication
written); in ground-truth mode it reproduces the standing steered
confirmation.

## 4. No-regression proof — band re-run through the fixed verify_band

A 40-record subset of band2 (records whose standings are
"confirmed C-semantic", extended PASS, full coverage — the class
that does not depend on the now-closed frame-caveat path) was
re-run fresh through the fixed tool:

- 36 of 40 reproduce their standing adjudication and verdict
  exactly.
- The run was OOM-killed mid-flight once (host contention); the GV
  guard refused to take a verdict from the killed daemon run (no
  verdict was fabricated), and the resumed run verified-resumed the
  13 completed entries on provenance and processed the remaining 27.
- 4 records diverge, all in one shape: semantic PASS in both, but
  the current coverage case set leaves exactly one block
  unexercised where the band2-era standing recorded full coverage
  (0x081fa320: block 0x081fa378; 0x0821e264: 1/9 blocks;
  0x08274ef8: block 0x08274f14; 0x0828b074: 1/3 blocks).
  Provenance cannot influence coverage computation (it gates only
  resume/counting), and for two of the four (0x081fa320,
  0x08274ef8) the Python ground-truth reference — run in declared
  ground-truth mode — reproduces the new result identically,
  including the same uncovered block address. The divergence is
  therefore standing-vs-current-tooling coverage drift (the case
  set or block map has moved since the band2 standings were
  recorded), engine-independent, and not a JR regression. It is
  recorded here for the parent; re-certifying those four standings
  is a separate tranche decision.

## 5. Standing items

- U4 (TS vacuous-pass lead) and U5 (record-specific tier override
  for 0x081e64c0) remain recorded as unproven, out of JR's scope.
- Pre-existing quirk found by T2 (not introduced by JR): fp_probe
  records candidate sources under `cwork/fp-band1/` regardless of
  `--cand-root`; a non-default cand-root therefore yields
  uncompilable recorded paths. The regression test uses the default
  layout. Worth a one-line fix in a future tranche.

## §gates

- Name scrub over all JR-touched files (verify_band.py, fp_probe.py,
  fq_steer.py, test_jr.py, ae2run_probe.py, this file): 0 matches.
- Confinement spot-check: `build_segment.py --model 865 --baseline
  custom` → `"confinement_pass": true`.
- Ledger: untouched.
- Regression suite: test_jr.py 12/12 checks passed (T1, T2, T3a,
  T3b, T4, T5a, T5b, T6a, T6b, T7a, T7b, T7c), 0 FAIL.
- Commits: checkpoint 1 (fix, four files) pushed to origin main as
  8f687e86; checkpoint 2 (tests + this RESULTS) follows.
