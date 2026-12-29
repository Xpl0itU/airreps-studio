# RESULTS-MQ — Task MM payload integration + 0x081fcf2c re-gate

Task MQ, 2026-12-29. Integrates `decomp/cwork/adjudication-mm.json`
(166 rows) into `decomp/ledger.json` under the parent's explicit
demotion override, stages the 41 borrowed promotion candidates,
and re-gates 0x081fcf2c under the relaxed exact-hold keep rule
(adopted 2026-12-29). All work ran in a scratch worktree
(`mq-wt`) on origin/main 6c6ac6f65; the shared tree was only
read (the 41 candidate copies). Commits: 97e2ec9de (parts 1–2),
plus the part-3 commit carrying this file.

## Part 1 — the 41 candidates staged

Each candidate was copied from the shared tree at the path
recorded in `mm/borrowed-candidates.json` and sha256-verified
against that record before staging at the same path under
`decomp/`: **41 of 41 verified, 0 mismatches** — no promotion
needed the payload's exclusion fallback. Syntax check as a set
under the recorded build config (gcc 13.2.1, `-Os -mcpu=cortex-m4
-mthumb -fsyntax-only`): **41 of 41 clean** (the candidates are
self-contained; stdint/stddef/stdbool only). The ledger rows'
`source` for the 41 promotions is the staged path
(`cwork/fv/...`, relative to `decomp/`); the payload rows
themselves carried `source: null`, the path living in
`borrowed-candidates.json`.

## Part 2 — integration

Merge into `decomp/ledger.json` only (pristine census files
untouched). Record-diff vs the pre-merge ledger, asserted
programmatically: **exactly the 166 payload rows, `c_conversion`
only** — 41 PROMOTE (asm → C-semantic, proof = payload verdict,
source = staged path), 6 DEMOTE (C → asm, the parent's
authorised exception, named here exactly: 0x081ca424,
0x081ca444, 0x081ca468, 0x0825c4bc, 0x082197b8, 0x082ba358;
demoted rows take the KQ shape {by, date, form, reason}, so
their ancillary fields — symbol on three, coverage/note/
results/symbol on 0x0825c4bc, probe_semantic_build on
0x082197b8 — are dropped with the standing, as in the KQ
demotions), 119 restatements (113 coverage-partial caveats +
6 recipe-binding annotations; form unchanged, proof refreshed,
all other standing fields preserved — verified: no unexpected
field loss outside the six demotions). Recount, live:
**7,330 in C of 11,228** (7,313 C-semantic + 17 C-byte) —
exactly MM's measured expectation 7,295 + 41 − 6. Confinement
(`build_segment.py --model 865 --baseline custom`):
`"confinement_pass": true`. Verified by content on origin/main
after the push: 7,330 in C, 166 rows attributed to Task MM,
all six demotions asm.

## Part 3 — 0x081fcf2c under the relaxed keep rule: KEEPS

Rule as adopted (recorded in ~/AGENTS.md, 2026-12-29): keep =
comparable ≥ baseline + 0 failures + full block coverage +
tier ≥ baseline + a recorded explanation of any comparable
increase; decreases remain discards.

Daemon: built in-worktree from the committed source via
`tools/ae2run/build.sh` (native), copied to the non-canonical
scratch path `decomp/cwork/mq/ae2run-mq` (md5
f62b722dba3ab5d5d9d03ad54ac30843) and pinned via AE2RUN_BIN +
AE2RUN_HOST_OFF=1 (the MM §2 mechanism; the managed path and
the iv4-wt binary were not used). Cross-validation before any
verdict was trusted: 0x0825c4bc through the C driver measured
FAIL, 34 comparable, 1 failure, blocks 4/5, first failure
"case arg1=0x0: r0 differs" — digit-exact against MF's and
MM's recorded figures for the same record.

Re-gate (runner `decomp/cwork/mq/mq_iv4.py`, MM's mm_iv4.py
with only the daemon pin and output path changed; raw output
`decomp/cwork/mq/rows-iv4.json`), both legs through
fw_opt_driver_rs.py at the ledger span 110, gcc13@-Os:

| leg | verdict | comparable | failures | blocks | .text |
|---|---|---|---|---|---|
| baseline (standing IR4 port) | C-semantic | 89 | 0 | 12/12 | 190 B |
| variant (IV4's preserved v2 file) | C-semantic | 89 | 0 | 12/12 | 190 B |

The variant **keeps**: 89 ≥ 89, 0 failures, full coverage,
tier equal. There is no increase to explain — MM's §4
explanation stands as the record: IV4's discard rested on
its era baseline measurement of 80 comparable; the current
chain measures both legs at 89 (this run reproduces MM's
re-measurement digit-for-digit), so the gap that discarded
the variant was baseline under-measurement, a chain-state
property, not a code property. This is the relaxed rule's
first application (under the old EQUAL rule the pair also
passes on today's chain; the rule change is what licensed
re-gating a discarded variant at all).

Landed: the variant file
(`cwork/iv4/variants/copy_adjust_table__081fcf2c.rs`, sha256
77d36bb3865522ef63feafd3eb49d71aa3110f9c2432c2bf7114bf98ce8de515)
now stands at the ledger source path
`src/rust/copy_adjust_table__081fcf2c.rs` (the pre-existing
file there was byte-identical to IV4's `before/` baseline,
sha256 61d612e2892ed7745f474ea2a65d76e2acaabbf1cc9a0ca8a8c4abbcd2c1ed9f),
and the ledger row is restated as this integration's **167th
row** (by Task MQ; the full proof text is in the row).
Headline unchanged by the restatement: 7,330 in C of 11,228.
Gates for this part: `make rust` over the whole port tree
with the variant landed — all 480 ports compile; confinement
re-run with the variant staged: `"confinement_pass": true`.

## §gates

(a) Payload figures: MM's own gate (a) stands behind the
    payload; this task re-derived every count it acted on
    (166 = 41 + 6 + 119; 7,295 base measured live before the
    merge, 7,330 after).
(b) Counts re-derived: record-diffs asserted programmatically
    at both merges (166 rows, then exactly 1 further row),
    `c_conversion` only in both.
(c) Staged sources syntax-checked as a set: the 41 candidates
    (gcc13@-Os, §Part 1) and the landed variant (driver
    compile + full `make rust`, 480/480).
(d) Name scrub: 0 matches over everything this task committed
    (pattern read from ~/workspace/.scrub-name, never printed).
(e) Confinement: `"confinement_pass": true` after part 2 and
    again after part 3.
(f) Ledger: only `decomp/ledger.json` touched; the six
    demotions are the parent's explicit override, KQ/KV/LF
    precedent, named in Part 2.
