# RESULTS-NC1A — Programme NC Stage 1 batch A: coverage-partial asm AUDIO records re-adjudicated on the fixed chain

Date: 2026-12-29. Base: origin/main 8e3cd0234 (Task NC0 census).
Worktree: nc1a-wt, branch nc1a. Population: the 21 NC0-verified AUDIO
records named in the brief, all standing asm coverage-partial with an
existing candidate. 20 were adjudicated standalone; 0x0828e124 is a
unit alternate entry inside 0x0828de10 and follows the unit head's
outcome under its standing rule. Payload: `adjudication-nc1a.json`
(21 rows). Raw checkpoints: `nc/nc1a-formed-raw.json` (19 records),
`nc/nc1a-dispatcher-raw.json` (the +EAUDIO dispatcher, run solo),
`nc/nc1a-smoke-raw.json` (cross-validation controls).

## §1 Configuration and daemon cross-validation

Uniform LN §2 config via `tools/gu_run.py` driving
`gi_formed.adjudicate_sized`: FW build fixes
(`-fno-isolate-erroneous-paths-dereference`,
`-fno-delete-null-pointer-checks`), `PREFIX_MOD4_2`, `VMA_LINK`,
`FRAME_RELATIVIZE=True`, `ENTRY_APSR=0`, `JOINT_STEERING=True`,
`JOINT_MAX_DEPTH=12`, `JOINT_BUDGET=48`, GI_EXT on. Daemon adjudication
only; no Python adjudication anywhere in the run.

The ae2run daemon was built in this worktree
(`decomp/tools/ae2run/build.sh`, native). The GV admission path then
failed environmentally: admission triggered a full PGO rebuild cycle
and, under box load 25-30 with several sibling tranches building and
admitting concurrently, did not complete in ~55 minutes (the sibling
NC1-B run recorded the same gate failing with "parity sample too
small (2)"). Per the Task MU-B precedent, the run therefore pinned a
private copy of this worktree's own built daemon
(`nc/ae2run-nc1a`, md5 b6b4e55f876b5f64803dff9eeb1bec2e) via
`AE2RUN_BIN` with `AE2RUN_HOST_OFF=1`. No other worktree's daemon was
used; the iv4-wt binary was never touched.

Cross-validation on that daemon, before any batch record was gated,
reproduced the LN smoke controls exactly (`nc/nc1a-smoke-raw.json`):

| control | expected (LN §2) | measured |
|---|---|---|
| 0x0827f430 | coverage-partial, 93 comparable, blocks 11/12, joint 5 | coverage-partial, 93 comparable, blocks 11/12, joint 5 |
| 0x08346a0c | C-semantic, 56 comparable, blocks 7/7, joint 3 | C-semantic, 56 comparable, blocks 7/7, joint 3 |

Candidate `.c` files are untracked working files in this repo; the 22
needed files (20 batch + 2 smoke) were copied from the main checkout
into this worktree at their standing `probe_source` paths before the
run. Standing candidates were resolved from each ledger row's cited
tranche payload (GU/HB/HM/LN), never re-derived from scratch.

## §2 Final counts (21 records)

| class | count |
|---|---|
| converted (PROMOTE C-semantic) | **3** |
| improved (more blocks covered, still partial) | 1 |
| unchanged, figures refreshed | 15 |
| coverage-worse (corrected figure below standing) | 1 |
| comparable-worse (same coverage, fewer comparable) | 1 |
| FAIL | 0 |
| ERROR | 0 |
| **total** | **21** |

The 3 conversions pass the full gate: comparable at or above the
standing baseline, zero failures, all blocks covered, tier unchanged
(identified/bounded in all three):

- 0x081d895c (CONTROL, the brief's control record): 105 comparable,
  16/29 → **113 comparable, 29/29, joint 10**.
- 0x0828e460 (CONTROL): 5/12 → **109 comparable, 12/12, joint 6**
  (standing comparable 103 at Task GU).
- 0x0828f5bc (CONTROL): 9/12 → **95 comparable, 12/12, joint 2**
  (standing comparable 93 at Task GU).

Improved: 0x0822600c (CONTROL) 117 comparable, 51/81 → 124 comparable,
62/81, joint 21. Still partial; the remaining 19 blocks are all
"gate value provenance not steerable (no-operand)".

Coverage-worse, reported plainly: 0x082fbfb0 (ANC-MIC) stands at 34/37
in the ledger (Task HB figure) and measures **32/37** on this chain,
35 comparable, joint 0. The 32/37 figure agrees with Task GU's own
earlier measurement of the same candidate; the HB 34/37 was not
reproduced. STAY asm restatement, nothing forced.

Comparable-worse: 0x08289b0c (CONTROL) keeps coverage 18/60 but
comparable falls 78 → 61 on this chain. STAY asm restatement.

## §3 Per-record table

| record | class (NC0) | standing | NC1-A | verdict |
|---|---|---|---|---|
| 0x081d895c | CONTROL | 105 comp, 16/29 | 113 comp, 29/29 | **PROMOTE C-semantic** |
| 0x08210424 | MIC-IN | 8 comp, 19/27 | 8 comp, 19/27 | STAY refreshed |
| 0x0822600c | CONTROL | 117 comp, 51/81 | 124 comp, 62/81 | STAY improved |
| 0x0823710c | CONTROL | 121 comp, 6/10 | 121 comp, 6/10 | STAY refreshed |
| 0x08238024 | MIC-IN | 5/9 | 94 comp, 5/9 | STAY refreshed |
| 0x08239884 | CODEC | 18/21 | 118 comp, 18/21 | STAY refreshed |
| 0x08260c08 | MIC-IN | 13/17 | 122 comp, 13/17 | STAY refreshed |
| 0x08289596 | CONTROL | 7 comp, 12/17 | 7 comp, 12/17 | STAY refreshed |
| 0x08289b0c | CONTROL | 78 comp, 18/60 | 61 comp, 18/60 | STAY comparable-worse |
| 0x0828dce0 | CONTROL | 4/9 | 91 comp, 4/9 | STAY refreshed |
| 0x0828dd64 | CONTROL | 3/8 | 91 comp, 3/8 | STAY refreshed |
| 0x0828de10 | CONTROL | 84 comp, 13/57 | 84 comp, 13/57 | STAY refreshed (unit head) |
| 0x0828e124 | CONTROL | unit alternate | follows head | STAY (unit) |
| 0x0828e460 | CONTROL | 5/12 | 109 comp, 12/12 | **PROMOTE C-semantic** |
| 0x0828f5bc | CONTROL | 9/12 | 95 comp, 12/12 | **PROMOTE C-semantic** |
| 0x082fbf0c | DSP-IPC | 36 comp, 5/11 | 36 comp, 5/11 | STAY refreshed |
| 0x082fbfb0 | ANC-MIC | 34/37 | 35 comp, 32/37 | STAY coverage-worse |
| 0x082fc6d0 | CONTROL | 56 comp, 5/41 | 56 comp, 5/41 | STAY refreshed |
| 0x082fc8c0 | CONTROL | 104 comp, 5/11 | 104 comp, 5/11 | STAY refreshed |
| 0x08355af0 | CONTROL | 125 comp, 9/13 | 125 comp, 9/13 | STAY refreshed |
| 0x0822f0e0 | CONTROL | 71 comp, 77/388 | 71 comp, 77/388 | STAY refreshed (dispatcher, solo run, 66.4 s) |

## §4 Directed seeds and dead-arm disposition

Per the brief's order, joint steering ran in-chain for every record
(step 1). For the still-partial records the uncovered blocks sit in
the same diagnosed classes prior tranches recorded on these exact
candidates: gates on values whose provenance the steering vocabulary
cannot express (callee returns, fixed-address memory, seeded-object
fields). Worked example, traced this run (`nc/nc1a-trace-0823710c.log`
reproduces the figures and diag): 0x0823710c's four uncovered blocks
are the registry-match path; reaching them needs the seeded byte at
the fixed registry base 0x14235584 to equal the entry id argument
while the entry's +0x20 flag byte is nonzero, a joint predicate on
seeded memory, not on entry registers, so a `DIRECTED_REGS` case
(step 2) cannot express it, and joint steering reports exactly that
("joint predicates on one location have no common value in the
candidate set"). No entry-state invariant proves any uncovered arm
unreachable (step 3): the arms are reachable in-span (the FX static
reachability finding for the sibling records stands unrefuted), so
no UNREACHABLE ARM variant was claimed for any record. Nothing was
forced; every short record stays asm with refreshed figures.

## §5 Gates and incidents

- **Name scrub: 0.** The maintainer's personal name (pattern read
  from the scrub file, never printed) occurs 0 times across
  `adjudication-nc1a.json`, this file, `population-nc1a.json`,
  `population-nc1a-smoke.json` and all raw checkpoint files.
- **Ledger untouched.** No NC1-A commit modifies `decomp/ledger.json`.
- **Zero ERRORs** in the final tally; zero FAILs. No transient ERROR
  verdicts occurred on the pinned-daemon runs.
- **Incidents.** (1) The first daemon build was killed mid-compile
  when its launching shell session was torn down; relaunched detached
  and completed. (2) The GV admission cycle described in §1 cost
  ~55 minutes and was bypassed by the MU-B pinning precedent, after
  which the smoke controls passed exactly. (3) A service restart
  killed the main run at 10/19 records; it resumed from the
  per-record checkpoints with no record adjudicated twice into the
  tally. Checkpoints were committed at 10/20 and at completion.
