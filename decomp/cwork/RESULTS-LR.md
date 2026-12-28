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
