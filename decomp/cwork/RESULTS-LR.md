# RESULTS-LR — Task LR: commit the uncommitted tool stratum

The defect (found independently by Tasks JV and LJ): committed code
imports tools that existed only as uncommitted files in the shared
tree's `decomp/cwork/tools/` — concretely
`decomp/tools/fw-opt/fw_opt_driver.py` (committed) imports
`fw_readjudicate`, which was uncommitted, so a pristine checkout of
origin/main could not run the driver (JV's own rows record the
`ModuleNotFoundError`). LR inventories the stratum, classifies it by
committed evidence, commits what the evidence carries, and proves
import closure from a pristine checkout.

## 1. Inventory

`git status` over `decomp/cwork/tools/` in the shared tree: **93
entries** — 90 untracked files + 3 tracked-modified
(`cp_recovery.py`, `ft_formed.py`, `steer_recovery.py`). The 3
tracked files were proven **byte-identical to origin/main** (their
fixes landed via LF/LM; the shared tree's detached HEAD is simply
old), so they are not part of this task's commit set. The 90
untracked files classify as:

| class | count | basis |
|---|---|---|
| (a) imported/referenced by committed code | 10 | §2 |
| (b) named in its tranche's committed RESULTS | 60 | §2 |
| (c) scratch / superseded / output | **0** | §3 |
| not committed — listed for the parent | 19 | §4 |
| not committed — name-scrub blocked | 1 | §5 |
| **total** | **90** | |

Classification method: one `git grep` pass over every committed
`.py`/`.sh`/`.md` on origin/main for each untracked basename
(imports and mentions), a second pass over committed `.json`, the
internal import graph among the untracked files, and a SHA-256
duplicate check of every untracked file against every committed
tools blob and against each other.

## 2. Committed (70 files, 2 commits)

- **d0405ea3** — 64 files.
- **2c46be70** — 6 files (the closure iteration, below).

Class (a) by committed **import** (4): `fw_readjudicate` (35
committed importers, incl. `fw_opt_driver.py`, `gt_formed_run.py`,
`gu_run.py`, `gw_run.py`, `gx_run.py`, the HE/HG/HL/HM trace and
readjudicate tools, `test_kz.py`), `gc_extent` (`gy_assign`,
`gy_parents`, `gy_units`), `gc_formed` (`gy_run`, `gz_run`),
`gi_classify` (`ha_classify`).

Class (a) by committed **reference**, found by the closure
iteration (6): `fw_gates.py` / `fz_gates.py` / `gd_gates.py`
(committed in d0405ea3) enumerate their tranches' full tool rosters
as name-scrub subjects. `fw_gates` reads its list unconditionally,
so FW gate (d) cannot complete from a pristine checkout without
`fw_diag2.py`, `fw_memdiff.py`, `fw_assemble.py`; `fz_run.py`,
`fz_assemble.py` (FZ roster) and `gd_assemble.py` (GD roster) are
the same shape. All 6 were promoted to (a) and committed in
2c46be70 after passing the same gates.

Class (b) (60): every remaining file named in its tranche's
committed RESULTS — the FT/FV/FW/FX/FY/FZ/GC/GD/GE/GH/GI tool
families (`*_assemble`, `*_classify`, `*_gates`, `*_sweep`,
`*_steer_run`, …), each cited as `tools/<name>` in RESULTS-FT/FV/
FW/FX/FY/FZ/GC/GD/GE/GH/GI (plus cross-citations, e.g. `fw_trace`
in RESULTS-GD, `gi_smoke` in RESULTS-KZ). The full per-file
evidence table was derived programmatically from the grep passes
described in §1.

Internal closure was checked both ways: no committed file imports
an uncommitted one (the untracked import graph's edges into the
commit set land only on class-(a) modules), and after the §2
iteration no committed file *names* an uncommitted sibling either
(the one remaining citation, `gh_diag3`, is a docstring mention of
a diagnostic pattern in `gh_walk.py`, not a file dependency).

## 3. Class (c) is empty — verified, not assumed

No untracked file is an output or a log (all 90 are `.py`/`.sh`
sources), and the SHA-256 pass found **no byte-duplicate** of any
committed file or of another untracked file. The two likeliest
supersede candidates, `gj_batch_loop.sh` and `gj_batch_loop2.sh`,
are distinct 8–9-line drivers over different batch sets
(`gj-formed-batch-*` vs `gj-formed-batch2-*`), not versions of one
another. Nothing met the (c) bar, so nothing was discarded as (c).

## 4. Not committed — listed for the parent (19)

No committed file of any kind (code, RESULTS, JSON artefact)
references these, nothing committed imports them, and the brief's
rule is to list rather than guess. They remain in the shared tree,
untouched.

- **FY (4):** `fy_assemble.py` (FY assembler; RESULTS-FY names
  fy_classify/fy_diag2/fy_readjudicate/fy_sweep/fy_gates, not it),
  `fy_probe1.py` (first probe iteration), `fy_trace1.py` /
  `fy_trace2.py` (numbered trace experiments, 162/101 lines;
  RESULTS-FY names no trace tool).
- **GH (5):** `gh_assemble.py`, `gh_trace.py` (RESULTS-GH names
  classify/test_fix/readjudicate/walk/sweep/gates only),
  `gh_diag2.py` / `gh_diag3.py` (numbered diagnostics; gh_diag3's
  *pattern* is cited in `gh_walk.py`'s docstring — a mention, not
  a dependency), `gh_walk_verdict.py` (verdict companion importing
  the committed `gh_walk.py`).
- **GJ (9):** `gj_assemble.py`, `gj_band6.py`, `gj_formed_run.py`
  (GJ's formed-chain runner; imports the now-committed
  `fw_readjudicate`), `gj_probe_each.py`, `gj_singles.py`,
  `gj_singles_loop.sh`, `gj_steer_run.py`, `gj_batch_loop.sh`,
  `gj_batch_loop2.sh` (the two batch drivers of §3).
  RESULTS-GJ names no tools at all; only `gj_extent.py` and
  `gj_gates.py` of the family are cited anywhere committed, and
  those two are in the commit set.
- **LD (1):** `test_ld.py` — Task LD's regression suite for the
  bootregion_probe caveat closure. Flag for the parent:
  RESULTS-LD.md is also absent from origin/main, so LD's delivery
  looks incompletely landed; this test belongs with that landing
  (and with verification that the bootregion_probe fix it tests is
  itself on main), not ahead of it.

Recommendation, if the parent wants the stratum fully committed:
the FY/GH/GJ files are substantive tranche tooling of the same
shape as their committed siblings — they failed only the
committed-reference test, because their tranches' RESULTS cite
tools selectively (GJ's not at all).

## 5. Name-scrub blocked: fy_gates.py (1)

`fy_gates.py` is class (b) by evidence (named in RESULTS-FY) and
passes py_compile and the advisory scan, but its line 34 embeds
the scrub string as a literal constant, so committing it would put
the string the scrub protects into the repo. It is **not**
committed. The fix shape is already in the tree: the sibling gates
files (`fw_gates.py`, `fz_gates.py`, `gd_gates.py`) build the same
needle in two concatenated parts precisely so the scrub cannot
match their own source. fy_gates needs that one-line treatment,
after which it can be committed like the other 70. Until then,
FY's gates script cannot run from a pristine checkout — a named
gap, left for the parent/FY line rather than edited here.

## 6. Acceptance — pristine-checkout closure

Run against a fresh worktree of the post-LR origin/main
(2c46be70), checker = whole-tree AST import scan:

- **282 committed tool files** (`decomp/cwork/tools/`,
  `decomp/tools/fw-opt/`, `decomp/tools/`), **2,052 imports
  classified, 0 missing.** Every imported module resolves to the
  stdlib, the checkout (567 `.py` modules tree-wide), or the two
  third-party packages the chain's venv carries (capstone,
  unicorn).
- The first, narrower pass (tools dirs only) flagged the
  `ae2run_*` client modules and `unpack_tb`; all resolve from
  committed homes — `decomp/tools/gl/ae2run_*.py`,
  `scripts/unpack_tb.py`, `decomp/cleanup/gen_name_registry.py` —
  via the sys.path wiring the tools themselves perform.
- File-location load scan: the only basenames absent from the
  tree are `test_jr.py`'s `t5_driver.py` / `t6_driver.py` /
  `t7_driver.py`, which the test **writes into its own scratch
  dir at runtime** (`scratch / "t5_driver.py"`) — self-generated,
  not repo dependencies. Glob/docstring strings (`gj_*.py`,
  `tools/fv_*.py`, …) are not loads.
- **Real imports, pristine checkout, decomp-tools venv python:**
  `import fw_opt_driver` → OK (this is the exact import JV's rows
  record failing pre-LR); `import gc_extent, gc_formed,
  gi_classify, fw_readjudicate` → OK.

## §gates

- Syntax: py_compile clean on all 70 committed `.py` files;
  `bash -n` clean on the committed `.sh` (fv_chain.sh).
- Name scrub over the committed 70: **0** matching lines
  (pattern read from the scrub file, never printed; the one
  inventory hit is fy_gates.py, §5, excluded).
- KP hand-list advisory scan (20 patterns from the KP spike
  report §6) over the committed 70: **0 hits**.
- Copies staged into the scratch worktree were SHA-256-verified
  byte-identical to the shared-tree originals (70/70); the shared
  tree was only ever read.
- Landing: scratch-worktree loop on the workspace disk, no
  force-push; both commits pushed first-attempt after rebase
  checks and verified by content on origin/main.
- Ledgers: neither `decomp/ledger.json` nor
  `decomp/ledger-bootregion.json` was touched.

## Completion addendum — Task LT (2026-12-28)

LT closed the two open items above (§4's LD flag, §5's fy_gates)
and re-ran §4's reference test over the wider artefact set.
All counts below are from LT's own runs; nothing in either
ledger was touched.

### Part 1 — LD landing audit: the fix was missing; now landed

Audit of Task LD's full deliverable set against origin/main
before LT (by content, not by hash):

| deliverable | on origin/main |
|---|---|
| `decomp/tools/bootregion_probe.py` caveat closure | **ABSENT** — no `BOOTREGION_CAVEAT_RESEARCH` marker, no refusal code; the remote file was the pre-fix version |
| `decomp/cwork/tools/test_ld.py` | ABSENT |
| `decomp/cwork/RESULTS-LD.md` | ABSENT |
| `decomp/cwork/ld/ld_census.py`, `ld-census.json` | ABSENT |

So LD's delivery had landed nowhere: the safety-relevant
closure existed only as an uncommitted modification in the
shared tree. All five files were copied from the shared tree
into a scratch worktree, SHA-256-verified byte-identical to
the shared-tree originals (5/5), and committed. The probe
diff against the old remote file is exactly **+54/−14**,
matching RESULTS-LD's recorded fix size. Name scrub over the
five files: 0. KP hand-list advisory scan: 0 hits.

Regression evidence re-run from the landed tree
(`test_ld.py`, decomp-tools venv python, baseline artefact
copied from the shared tree as LC did): **3/3 PASS** — T1 the
seeded caveat case 0x08004a00 refuses in normal mode (FAIL,
tier asm, `r0 differs (orig r0=0x20007FEC cand
r0=0x20007BD4)` — the daemon's figures), T3 route control
0x08005dc6 adjudicates normally (PASS, C-semantic, 16/16),
T2 research mode reproduces the era diagnosis (delta 1048,
6/6) as INCONCLUSIVE with tier asm and the loud per-case
log, so it can never be written as a standing.

### Part 2 — fy_gates.py: §5's named gap is closed

Line 34's literal needle now uses the sibling gates shape
(fw/fz/gd): the value is built from two concatenated parts,
with the same two-line comment, so the scrub cannot match
the file's own source. Proven both directions: the name
scrub over the fixed file returns **0**; the constructed
value still equals the pattern exactly (checked in-process,
never printed) and the gate's membership test finds a seeded
occurrence in a synthetic file while a clean file does not
match. Diff against the shared-tree original is the one line
(plus its comment continuation); py_compile clean; KP
advisory scan 0 hits. Committed — FY's gates script can now
run from a pristine checkout.

### Part 3 — the 18 remaining files: no reference anywhere

Method: LR's pass covered committed files. LT additionally
searched **all uncommitted cwork artefacts** in both working
trees (the shared tree and the lk-wt checkout) — every
`.md` / `.json` / `.jsonl` / `.txt` / `.csv` under
`decomp/cwork`, excluding the `tools/` directory itself
(tool-internal mentions are not documentary references) and
excluding this file (LR's own listing is the thing under
audit, not evidence). The search was validated with control
probes: `fy_gates`, `fy_classify`, `gj_gates` and `gh_walk`
all hit in the same corpus (RESULTS-FY.md, RESULTS-GJ.md,
RESULTS-GH.md, adjudication-gh.json), so the negative below
is measured, not a broken search.

Result: **0 documentary references for all 18 files**, in
committed files (LR) and in uncommitted artefacts (LT).
None is committed by LT. Listed again, with the negative
evidence stated per file — no committed or uncommitted
results JSON, batch table, payload or RESULTS file names it:

- FY (4): `fy_assemble.py`, `fy_probe1.py`, `fy_trace1.py`,
  `fy_trace2.py` — 0 references.
- GH (5): `gh_assemble.py`, `gh_trace.py`, `gh_diag2.py`,
  `gh_diag3.py`, `gh_walk_verdict.py` — 0 references.
  (`gh_diag3`'s pattern is still mentioned in the committed
  `gh_walk.py` docstring; a tool-internal mention, not a
  documentary reference, exactly as §2/§4 classified it.)
- GJ (9): `gj_assemble.py`, `gj_band6.py`,
  `gj_formed_run.py`, `gj_probe_each.py`, `gj_singles.py`,
  `gj_singles_loop.sh`, `gj_steer_run.py`,
  `gj_batch_loop.sh`, `gj_batch_loop2.sh` — 0 references.

They remain in the shared tree, untouched. LR's
recommendation stands as the route to committing them: a
parent decision to commit the FY/GH/GJ families on shape,
since their tranches' RESULTS cite tools selectively.

### LT totals

- Landed: 5 LD files (1 modified, 4 new) + fy_gates.py
  (fixed, new) + this addendum. Commits: 3 (LD set, fy_gates,
  addendum), pushed via the scratch-worktree rebase loop, no
  force-push, shared tree only ever read.
- §4 list: 19 files — test_ld.py landed with LD's set
  (Part 1); 18 re-listed with negative evidence (Part 3).
- §5: closed (Part 2).
- Name scrub over everything LT committed: 0. KP hand-list
  advisory scan over everything LT committed: 0 hits.
  py_compile clean on every committed `.py`; no `.sh` in
  LT's commit set.

## Closing addendum — Task MA (2026-12-28)

The 18 files §4 listed (FY 4, GH 5, GJ 9) are now committed,
closing the last open item of this RESULTS. Basis, per the
parent decision: they are substantive tranche tooling from
real, completed tranches (FY/GH/GJ) whose RESULTS cite tools
selectively — they failed only the documentary-reference test
(LT measured 0 references across committed and uncommitted
cwork artefacts, with control probes proving the search
works), and §3's SHA-256 pass already proved none is a
byte-duplicate of any committed file or of each other.
Leaving them uncommitted perpetuated the pristine-checkout
gap this task was commissioned to close, so they commit on
family shape, with that basis recorded here.

- FY: `fy_assemble.py`, `fy_probe1.py`, `fy_trace1.py`,
  `fy_trace2.py`.
- GH: `gh_assemble.py`, `gh_trace.py`, `gh_diag2.py`,
  `gh_diag3.py`, `gh_walk_verdict.py`.
- GJ: `gj_assemble.py`, `gj_band6.py`, `gj_formed_run.py`,
  `gj_probe_each.py`, `gj_singles.py`, `gj_singles_loop.sh`,
  `gj_steer_run.py`, `gj_batch_loop.sh`, `gj_batch_loop2.sh`.
- Exclusions: none — all 18 passed every gate.
- §gates for this set: copies SHA-256-verified byte-identical
  to the shared-tree originals (18/18); py_compile clean on
  all 15 `.py`, `bash -n` clean on all 3 `.sh`; name scrub 0;
  KP hand-list advisory scan 0 hits over 2,425 lines.
- Import closure: §6 describes its checker procedurally
  (whole-tree AST import scan) but names and commits no
  script, so it was not re-run here.
- Ledgers: neither ledger was touched.
