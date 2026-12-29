# RESULTS-MT1 — Programme MT Stage 1, step 1 (Task MT-A): opt-level=z plumbing, neutrality, z-size sweep

Date: 2026-12-29. Tree: worktree mt-wt, detached HEAD at
origin/main 56f202fa3. Scope: two one-line map additions, no
default changes, no record's config changed; environment setup;
one smoke gate; a compile-only sweep of every size-refused
record at opt-level=z. No record was re-gated for placement in
this task, nothing was placed, no ledger row was touched.

## 1. Plumbing

Two one-line additions, nothing else:

- `decomp/tools/fw-opt/fw_opt_driver_rs.py:107` — OPT_MAP
  gains `"-Oz": "z"`.
- `decomp/tools/build_segment.py:615` — RUST_OPT_MAP gains
  `"-Oz": "z"`.

Verified in the driver before relying on it: in
`fw_opt_driver_rs.py` main(), the build arg `gcc13@-Oz` splits
to (cname, opt); for .rs candidates opt reaches only
rust_compile's OPT_MAP lookup (rs_compile_candidate /
rust_compile); the baseline leg is the stock image bytes, so
an "-Oz" token never reaches GCC for .rs candidates.

## 2. Neutrality — and a base-state correction

- test_lw.py: **ALL PASS** (28 PASS lines).
- OFF build (`build_segment.py --model 865 --baseline
  custom`): segment sha256
  3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148
  reproduced exactly, confinement PASS.
- ON build (`--rust-ports`): 480 candidates, **123 placed
  (17 truncated), 357 refused**, segment sha256
  8e981268f2bd14d6787d3ea7c97539eb51fc3bcd5a87092293bac60d85b44251,
  confinement PASS. Report saved as
  `decomp/cwork/mt/on-build-base.json`.

This is NOT the MS-G closing state the brief carried (122
placed / 358 refused / sha e4d6d1bdcdfd…). The delta is
exactly one record, 0x081f4838, and it is not the plumbing:

- A/B proof: with the two plumbing lines stashed, the ON
  build reproduces 8e981268… / 123 / 357 byte-for-byte. The
  plumbing changes no build output on the current tip.
- Cause: MS-G's verification build ran on its own branch
  (882407cbb), which did not contain MS-E's 0x081f4838 source
  restatement (687412605, the unrolled 98→68 B port). That
  commit IS on origin/main. MS-E's own on-main recheck
  (e96749a12) recorded 117 placed with 0x081f4838 placed;
  117 + MS-G's six recoveries = 123. Refusal classes reconcile
  exactly: contained 279 (MS-G's 280 minus 0x081f4838), guard-A
  displacement 63, audit 15; total 357.
- The base for MT Stage 1 on origin/main is therefore
  123/357, sha 8e981268…. The brief's 122/358/e4d6d1bdcdfd…
  was the pre-integration branch state.

## 3. Environment (standing MS practice)

- Copied `decomp/cwork/fp-band1/` and `decomp/cwork/fv/` from
  msc-wt into mt-wt (untracked, never committed; the MS5 §1
  diagnosis: fresh worktrees lack them and gv_admit's parity
  sample collapses).
- Daemon built in mt-wt via `decomp/tools/ae2run/build.sh`:
  native md5 f62b722dba3ab5d5d9d03ad54ac30843, hostsig
  999f08362a63de18 — bit-identical to the MS-A/MS-C/MS-E
  binary.
- gv_admit run by hand: **ADMITTED** — parity 8/8 records ok
  (0x0828e88e, 0x082ba8f8, 0x081cb500, 0x081cba16, 0x081cb512,
  0x081cbca4, 0x081cb26c, 0x081cb2d4), fail probe 36
  comparisons, 0 mismatches.
- Cross-validation before any gating: the standing port of
  0x083439e0 at gcc13@-Os through fw_opt_driver_rs.py
  reproduced RESULTS-LX digit-exact — **C-semantic, 18
  comparable, 0 failures, blocks 6/6, cand_text 144 B**
  (artefact `cwork/mt/gates/0x083439e0-xcheck.json`).
- Hard bans held: the iv4-wt daemon binary was never pinned
  or run; AE2RUN_HOST_OFF was never set to adjudicate (only
  gv_admit's own internal ground-truth mode, as designed); no
  Python adjudication.

## 4. Smoke test — the z path end to end

0x082dec90 (src/rust/copy_halfwords_to_indexed_slot__082dec90.rs,
census span 46) gated through the chain driver at both configs
(artefacts `cwork/mt/gates/0x082dec90-smoke-{s,z}.json`):

| config | verdict | comparable | failures | blocks | cand_text |
|---|---|---|---|---|---|
| gcc13@-Os | C-semantic | 29 | 0 | 1/1 | 38 B |
| gcc13@-Oz | C-semantic | 29 | 0 | 1/1 | 36 B |

Both adjudicate cleanly; comparable/failures identical; z
cand_text 36 B ≤ the s figure 38 B. The z path works end to
end through the real chain (driver OPT_MAP → rustc
opt-level=z → daemon adjudication).

## 5. Sweep — every size-refused record compiled at z

Method (`decomp/cwork/mt/sweep.py`, output
`decomp/cwork/mt/sweep.json`): for every refused record in
the base ON report whose class is contained-entry (279) or
guard-A displacement (63), the port was recompiled at
opt-level=s and opt-level=z with the exact build_segment
recipe (thumbv7em-none-eabi, or -eabihf iff the source matches
\bf32\b|\bf64\b; --edition 2021 --crate-type lib --emit obj,
codegen-units=1, panic=abort, overflow-checks=off, debuginfo=0,
target-cpu=cortex-m4) and audited exactly as
rust_port_entries audits (strip .ARM.exidx/.ARM.extab; exactly
one defined text symbol; entry-section alignment forced to 2;
audited span = .text.<entry> size; extra nonzero allocated
sections recorded as the build treats them). For contained
records, G' = (first census entry of any form strictly inside
the s-span, the landed guard's own victim definition —
contained_entry_violations: any-form census entries, Rust
candidates excluded) − entry; victims are all such entries
inside the s-span. fits_z = (S_z ≤ G') under the build's own
audit.

Skipped, enumerated: the 15 audit-class refusals (allocated
sections besides the entry .text — a non-size class):
0x081ccf70, 0x081dece0, 0x081f0b4c, 0x081f8d70, 0x0821ab20,
0x0823cb08, 0x08240b68, 0x08240c60, 0x0824511c, 0x08265d38,
0x0827acc0, 0x082969e8, 0x082a13e4, 0x082aeb40, 0x082fd580
(full reasons in sweep.json `skipped_records`). No other
refusal classes exist in the base report (279 + 63 + 15 =
357).

### 5.1 Cross-check against MS-A (RESULTS-MS1 §5)

- S_s reproduced MS1's S for all 205 contained records the
  two tables share: **0 mismatches**.
- Z sizes: MS-A's opt-z figures were entry-section sizes.
  Where the z object passes the build audit, S_z equals
  MS-A's figure; where it fails (see 5.2), the entry-section
  size (recorded in sweep.json as the diagnostic field
  z_entry_text_bytes_diag, deciding nothing) also equals
  MS-A's figure. All 205: **0 mismatches** (incl. 0x81d7460
  diag 48 = MS1 48; 0x836382c diag 168 = MS1 168).
- 0x82c2154: measured S_s 224, G' 204, S_z 204, victim
  0x082c2220 — G' 204 agrees with both printed tables
  (RESULTS-MS1 §5: 204; RESULTS-MS5 §3: 204); the flagged
  MS1-vs-MS5 G difference does not appear in either printed
  table. Fits at z exactly (204 ≤ 204).

### 5.2 The z audit finding: the machine outliner

32 of 342 swept records (28 contained, 4 guard-A) produce
**no audited span at z**: LLVM's machine outliner emits an
`OUTLINED_FUNCTION_0` (up to _6) as an extra defined text
symbol, and the build's audit refuses any object with ≠ 1
defined text symbol. Under the build as it stands these
records cannot be placed at z whatever their entry-section
size. sweep.json records S_z = null and the audit reason for
them; no looser measure was substituted (the entry-section
diagnostic is reported separately, per 5.1). Two of MS-A's 21
known z-fits are in this set (0x836382c; and 0x81d7460, which
additionally no longer fits under the current victim set —
5.3).

### 5.3 Fit list — contained records with S_z ≤ G', overshoot order

21 records fit by size at z. 20 are clean candidates for the
Stage 1 re-gate; the 21st (0x8339684) is size-fitting but
carries a standing placement refusal on its ledger row, which
blocks every recovery route (Task MS-F) — it is listed for
completeness and is NOT a re-gate candidate until that
standing refusal is itself revisited.

| addr | S_s | S_z | G' | overshoot (S_s − G') | victims |
|---|---|---|---|---|---|
| 0x81d7228 | 46 | 44 | 44 | 2 | 0x081d7254 |
| 0x81e61a8 | 74 | 68 | 72 | 2 | 0x081e61f0 |
| 0x81f2210 | 78 | 76 | 76 | 2 | 0x081f225c |
| 0x82596a4 | 94 | 88 | 92 | 2 | 0x08259700 |
| 0x82a32d0 | 86 | 84 | 84 | 2 | 0x082a3324 |
| 0x82b17f0 | 50 | 48 | 48 | 2 | 0x082b1820 |
| 0x82cacec | 94 | 88 | 92 | 2 | 0x082cad48 |
| 0x82d591c | 70 | 68 | 68 | 2 | 0x082d5960 |
| 0x833fa28 | 58 | 52 | 56 | 2 | 0x0833fa60 |
| 0x835ead4 | 74 | 68 | 72 | 2 | 0x0835eb1c |
| 0x820fc80 | 84 | 80 | 80 | 4 | 0x0820fcd0 |
| 0x82b109c | 104 | 96 | 100 | 4 | 0x082b1100 |
| 0x8248088 | 86 | 80 | 80 | 6 | 0x082480d8 |
| 0x8294ecc | 62 | 56 | 56 | 6 | 0x08294f04 |
| 0x81cf78c | 92 | 84 | 84 | 8 | 0x081cf7e0 |
| 0x8210a60 | 98 | 88 | 88 | 10 | 0x08210ab8 |
| 0x823cce8 | 168 | 152 | 156 | 12 | 0x0823cd84 |
| 0x82d17e0 | 150 | 132 | 136 | 14 | 0x082d1868, 0x082d1874 |
| 0x83484c0 | 134 | 116 | 116 | 18 | 0x08348534, 0x08348542 |
| 0x82c2154 | 224 | 204 | 204 | 20 | 0x082c2220 |
| 0x8339684 | 370 | 244 | 280 | 90 | 0x0833979c — standing placement refusal, blocked (see above) |

Reconciliation with MS-A's 21 known z-fits: 19 of the 21
appear above with identical S/G/z figures. The two that do
not:

- 0x81d7460 — MS-A fit it against G 56 (old converted-only
  victim set, first victim 0x81d7498). Under the landed
  guard's any-form victim set the first victim is 0x081d7462,
  G' = 2; no z size fits, and its z object also fails the
  audit (outliner, 5.2; entry-section diag 48 B = MS-A's
  figure).
- 0x836382c — G' 176 unchanged, entry-section diag at z is
  168 B (MS-A's figure), but the z object fails the build
  audit (2 defined text symbols, outliner), so it has no
  audited span and does not fit under the build's own rules.

Two fits are new relative to MS-A's list, both explained:
0x8294ecc (refused only since MS-F's extended victim set;
MS-G §6 restated it at G' 56 with an s floor of 62; z
measures 56 ≤ 56) and 0x8339684 (above; MS-A measured it
under the RESIDUE class at its old span, and its size fit is
moot while the standing refusal stands).

### 5.4 Guard-A displacement records at z

63 swept: **43 shrink at z** (S_z < S_s), 9 unchanged, 7 grow,
4 fail the z audit (outliner: 0x82006a4, 0x8254a44,
0x8299468, 0x82edba0 — S_z null). No G' is computed for this
class (the task's fit criterion is contained-only); per-record
S_s/S_z are in sweep.json. Note a z shrink does not by itself
clear guard A: displacement is measured against the promoted
set at placement time, which is the re-gate's business, not
this sweep's.

Contained class totals: 279 swept; 193 shrink at z, 28 fail
the z audit, 21 fit by size (5.3).

## §gates

- (a) All counts re-derived from this run's own artefacts:
  on-build-base.json (this tree's ON build), sweep.json
  (684 recipe-exact compiles), gates/*.json (chain-driver
  gates), build logs.
- (b) Plumbing neutrality proven three ways: test_lw ALL
  PASS (28/28); OFF segment sha256 3996c307… reproduced
  byte-for-byte; ON build with the plumbing stashed is
  byte-identical to the ON build with it applied
  (8e981268…, 123/357/17 both ways). The one delta against
  the brief's stated base is diagnosed to a pre-existing
  branch/integration divergence (0x081f4838, §2), not to
  this change.
- (c) Daemon admission before gating: gv_admit ADMITTED on
  the in-worktree build (md5 f62b722d…, parity 8/8, fail
  probe 36/0); cross-validation gate on 0x083439e0
  reproduced RESULTS-LX digit-exact (C-semantic, 18/0,
  blocks 6/6, 144 B) before any other gate ran.
- (d) Smoke test: 0x082dec90 adjudicated cleanly at both
  gcc13@-Os (29/0, 1/1, 38 B) and gcc13@-Oz (29/0, 1/1,
  36 B) through the chain driver.
- (e) Sweep audit fidelity: S_s matches MS1's S on all 205
  shared contained records and z figures (audited span, or
  entry-section diagnostic where the audit refuses the
  object) match MS-A's opt-z numbers on all 205 — 0
  mismatches either way.
- (f) Name scrub: RESULTS-MT1.md, sweep.json, on-build-base
  artefacts and the gate JSONs grepped against the pattern
  in ~/workspace/.scrub-name: 0 hits.
- (g) No record re-gated for placement, no ledger row
  edited, no config changed, nothing published as a
  package, nothing flashed. The 20 clean z-fits are
  candidates for the Stage 1 re-gate (step 2), not
  placements.
