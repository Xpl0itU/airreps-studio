# RESULTS-MT2 — Programme MT Stage 1, step 1.5 (Task MT-C): the z recipe and the LLVM machine outliner

Date: 2026-12-29. Tree: worktree mt-wt, detached HEAD at
origin/main 15f82306c (MT-A). Scope: settle by measurement
whether the per-record "gcc13@-Oz" recipe should also disable
LLVM's machine outliner, in both compile paths. No record was
re-gated for placement, no ledger row touched.

## Verdict: A — lever works and is inert; implemented

The uniform z recipe now disables the machine outliner in both
compile paths, only when the mapped opt-level is "z":

- `decomp/tools/fw-opt/fw_opt_driver_rs.py` — named constant
  `Z_NO_OUTLINER`, added to the rust_compile command iff
  `OPT_MAP[opt] == "z"`.
- `decomp/tools/build_segment.py` — named constant
  `RUST_Z_NO_OUTLINER`, added to the --rust-ports rustc
  invocation iff `opt == "z"`.

Both constants carry a one-line comment citing this file's
byte-identity evidence. Nothing else changed.

## 1. The lever

Pinned rustc 1.100.1 (20ddd0171 2026-11-25). Tested on
0x836382c (a known outliner record; plain z gives 2 defined
text symbols):

| candidate llvm-arg | result |
|---|---|
| `-enable-machine-outliner=never` | **accepted and effective**: exactly 1 defined text symbol, no OUTLINED_FUNCTION_* |
| `-enable-machine-outliner=0` | rejected: "Cannot find option named '0'" |
| `-enable-machine-outliner=false` | rejected: "Cannot find option named 'false'" |
| `-machine-outliner=never` | rejected: unknown (suggests --ir-outliner) |

Spelling used: `-C llvm-args=-enable-machine-outliner=never`.

## 2. The 32 outliner records at z+lever (sweep2)

Method (`decomp/cwork/mt/sweep2.py`, output
`decomp/cwork/mt/sweep2.json` — a new additive file; MT-A's
sweep.json is untouched): each record recompiled at
opt-level=z + lever with the exact build_segment recipe and
audited exactly as sweep.py / rust_port_entries audits (strip
.ARM.exidx/.ARM.extab, exactly one defined text symbol,
entry-section alignment forced to 2, audited span =
.text.<entry> size, extra allocated sections recorded).

All 32 objects now audit clean: exactly 1 defined text
symbol, no OUTLINED_FUNCTION_*, no extra allocated sections.
S_z2 is the audited span with the lever; "diag" is MT-A's
non-deciding entry-section size at plain z. Note S_z2 > diag
in every case: with outlining off, the formerly outlined
bodies are inlined back into the entry, so the audited span
is the honest full cost.

Contained-entry (28) — fit verdict is S_z2 ≤ G' (G' from
sweep.json):

| addr | diag | S_z2 | G' | fits_z2 |
|---|---|---|---|---|
| 0x81d8d58 | 112 | 124 | 128 | **yes** |
| 0x836382c | 168 | 180 | 176 | no |
| 0x825d288 | 80 | 92 | 80 | no |
| 0x8264bd4 | 90 | 102 | 64 | no |
| 0x8214188 | 100 | 112 | 76 | no |
| 0x82a0d20 | 184 | 200 | 156 | no |
| 0x81d7460 | 48 | 60 | 2 | no |
| 0x82a5498 | 204 | 216 | 164 | no |
| 0x835e2b0 | 96 | 112 | 56 | no |
| 0x81e4fc8 | 240 | 252 | 216 | no |
| 0x82d2250 | 132 | 148 | 88 | no |
| 0x81d4440 | 180 | 192 | 148 | no |
| 0x8204fc4 | 236 | 252 | 196 | no |
| 0x821e90c | 152 | 160 | 100 | no |
| 0x82b0c40 | 196 | 204 | 144 | no |
| 0x82156e4 | 260 | 272 | 188 | no |
| 0x825c210 | 352 | 364 | 280 | no |
| 0x8262d04 | 188 | 200 | 152 | no |
| 0x8294a64 | 232 | 244 | 180 | no |
| 0x8209fbc | 280 | 308 | 212 | no |
| 0x81fb48a | 428 | 444 | 338 | no |
| 0x81f3aa4 | 344 | 356 | 272 | no |
| 0x81d26bc | 568 | 596 | 516 | no |
| 0x81dd85c | 252 | 288 | 172 | no |
| 0x81fdbc8 | 260 | 272 | 144 | no |
| 0x81d6a90 | 234 | 286 | 120 | no |
| 0x827d4c0 | 512 | 524 | 364 | no |
| 0x822d1fc | 764 | 824 | 496 | no |

Exactly one new contained size-fit at z+lever: **0x81d8d58**
(124 ≤ 128). It is a candidate for the Stage 1 re-gate, not a
placement; this task re-gated nothing. 0x836382c, one of
MS-A's two lost z-fits, does not recover (180 > 176).

Guard-A displacement (4) — no G' exists for this class;
S_z2 recorded only:

| addr | diag | S_z2 |
|---|---|---|
| 0x82006a4 | 628 | 644 |
| 0x8254a44 | 76 | 88 |
| 0x8299468 | 336 | 436 |
| 0x82edba0 | 256 | 312 |

## 3. Inertness — byte identity where nothing was outlined

Same sweep2 run, plain z vs z+lever, entry-section bytes
compared after the standard strip + alignment-2
normalisation, plus audited span:

- The 20 clean contained fits of RESULTS-MT1 §5:
  **20/20 identical** bytes and span (per-record rows in
  sweep2.json `fits20_byte_identity`).
- 5 contained non-fits with an audited plain-z span (first
  five by address: 0x81ce5f4, 0x81ceac8, 0x81d1138,
  0x81d11ec, 0x81d4768): **5/5 identical** bytes and span
  (sweep2.json `nonfits5_byte_identity`).

The lever changes codegen only where the outliner actually
fired. It is inert for non-outlining records, so folding it
into the uniform z recipe is safe.

## 4. Neutrality after implementation

No record carries an Oz config yet, so the flag logic must
leave both builds untouched. Fresh runs on this tree with the
implementation applied:

- test_lw.py: **ALL PASS**.
- OFF build (`build_segment.py --model 865 --baseline
  custom`): segment sha256
  3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148
  reproduced exactly, confinement PASS.
- ON build (`--rust-ports`): 123 placed / 357 refused,
  segment sha256
  8e981268f2bd14d6787d3ea7c97539eb51fc3bcd5a87092293bac60d85b44251,
  confinement PASS; the full report JSON equals MT-A's
  on-build-base.json (saved as `cwork/mt/on-build-mtc.json`).
- Smoke: 0x082dec90 re-gated at gcc13@-Oz through the chain
  driver (mt_gate.py, artefact
  `cwork/mt/gates/0x082dec90-smoke-z-mtc.json`): C-semantic,
  comparable 29, failures 0, blocks 1/1, cand_text 36 B —
  digit-exact vs MT-A's smoke.

## §gates

- (a) Lever effectiveness measured, not assumed: 4 spellings
  tried on the pinned rustc; the accepted one proven on a
  known outliner record (2 defined text symbols → 1), then
  on all 32 (32/32 single-symbol, 0 extra sections).
- (b) Fit verdicts use the build's own audit and MT-A's G'
  values from sweep.json; sweep.json itself was not modified
  (all new data in sweep2.json / sweep2.py).
- (c) Inertness: 25/25 byte-identical entry sections
  (20 fits + 5 non-fits) between plain z and z+lever.
- (d) Neutrality: test_lw ALL PASS; OFF sha 3996c307…
  reproduced; ON report identical to MT-A's base (123/357,
  sha 8e981268…); Oz smoke gate digit-exact vs MT-A.
- (e) Name scrub: RESULTS-MT2.md, sweep2.json and the new
  gate/build artefacts grepped against the pattern in
  ~/workspace/.scrub-name: 0 hits.
- (f) No record re-gated for placement, no ledger row
  edited, no config changed, nothing published as a package,
  nothing flashed. 0x81d8d58 is a re-gate candidate for
  step 2, not a placement.
