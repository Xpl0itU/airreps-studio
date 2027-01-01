# RESULTS-PV — repo-side cleanup execution (Task PV)

Charter: execute the repo-side steps of the maintainer-approved cleanup
(plan presented and approved 2027-01-01, approvals 14:09 and 16:19 CET;
plan step 1 precondition — daemon revert with proofs — completed by
Task PQ, RESULTS-PQ.md). The forget executor had already completed the
memory, local-install and scratch steps; this task is the remainder.
Removed material is referred to descriptively throughout.

## 1. Removal commit

- Commit `31f9fbd53c05cfba78546ba4963415579963816b` on origin/main
  (normal push, fast-forward `8ab23b485..31f9fbd53`, no force-push).
- Contents (20 files, +22/−5,361):
  - the retired daemon port's durable source home deleted (6 tracked
    files, incl. its build script and sources);
  - the trial/graduation report home `decomp/cwork/nz/` deleted
    (12 files; the OD reports lived inside it — no separate
    `cwork/od/` existed);
  - the retired flavour route stripped from
    `decomp/tools/gl/ae2run_host.py` and
    `decomp/tools/gl/ae2run_client.py` (see §2).
- Verified by content after push: `git ls-tree` on origin/main returns
  0 entries under both deleted paths; both gl files on origin/main
  contain 0 occurrences of the retired identifiers.

## 2. Resolver — before / after

Before (post-PQ state): the resolver defaulted to the Rust daemon, but
the retired daemon remained selectable through an env-var flavour
switch, with its own resolver path, build helper and binary constants.

After (landed): the flavour mechanism is removed, not merely
defaulted away. Deleted from `ae2run_host.py`: the flavour function,
the retired-daemon resolver, its rebuild helper, and its binary/crate
constants; the docstring's switch documentation is replaced by a Task
PV note. `ensure_binary()` now serves only the Rust candidates; the
host-off path returns the native Rust binary unconditionally.
`ae2run_client.py`'s docstring is updated to match (its canonical
binary was already the Rust v2 path). Every other resolver behaviour
is unchanged: same candidate order (native → v2), same admission gate
and caching, same on-host rebuild ladder, same fail-loud semantics.

## 3. Post-cleanup proof (landed tree, integration worktree @ 31f9fbd53)

The host signature had rotated since PQ's proofs, so the cached
admission had lapsed and fresh admission was re-run on the landed
tree (the resolver edit removed a route from the resolution path, so
re-proving admission was the conservative course in any case):

- Fresh admission of the production binary: **ADMITTED** — parity
  sample 8/8 ok, fail probe 36 comparisons / 0 mismatches.
- Fresh ensure (no env vars): serves
  `decomp/tools/ae2run/target-v2/release/ae2run` in 0.094 s,
  md5 `32ef6f1f67b95a773cbee8759916a6a1` — the PQ-proven production
  binary, byte-identical.
- Standing control: `fn_diff_test.py 0x0834615c --corpora a` →
  **IDENTICAL [a:35]**, matching PQ's control exactly.

Contention record, plainly: five admission attempts were needed.
Every failed attempt died of host memory pressure (daemon killed
mid-job, "candidate errored") — zero parity mismatches in any attempt.
Two early resolver-driven attempts exercised the self-heal ladder and
rebuilt the v2 binary on-host (a different md5, same sources) before
dying; the PQ-proven binary was then restored byte-identical from the
PQ worktree, re-stamped for the current host signature, and admitted
directly. The final state above is that proven binary.

## 4. Local branch deletions (local only — remotes untouched, by design)

| Branch | Tip | Merged into main | Disposition |
|---|---|---|---|
| oh-switch | 2e444ad9a | yes | deleted |
| the candaddr patch branch | e75667d3c | no (superseded; its substance that survived landed via the PQ repair) | deleted |
| ok-adopt | c3fe243df | no (inert pin change, superseded by the PQ revert) | deleted |
| ok-report | 9d96307d6 | yes | deleted |
| os-work | f17cbfc17 | yes | deleted |

## 5. Worktree removals

Each tree was checked before removal: **0 tracked changes** in every
one; untracked content was only the regenerable gate corpora
(fp-band1 / fv candidate trees, identically provisioned in many
trees). No unlanded work was found in any tree, so no stop applied.

- oh-wt — removed
- oj-wt — removed
- ok-wt — removed
- os-wt — removed
- os-old-wt — removed (the tracked modification a watchdog run once
  flagged here was no longer present; tracked status clean)
- fg-wt — removed as this task's final step (it carried this report
  to main first)

No other worktree was touched.

## 6. Verification sweep

- `~/workspace/tools/`: zero subject-named paths.
- Named scratch directories under `~/workspace/airreps/`: absent
  (removed by the forget executor).
- Landed tree (origin/main): zero entries under both deleted paths;
  zero Python references to the retired path anywhere in the tree;
  zero retired identifiers in the two resolver files.
- Residuals, named honestly:
  - Stale checkouts of pre-removal commits in other tasks' worktrees
    still contain the retired source-home directory on disk (30+
    trees, incl. several live tasks' trees this task was forbidden
    to touch). They are checkouts of old commits, not origin/main;
    each disappears when its tree is updated or removed.
  - Historical record files on main still mention the retired path
    in prose — the OH/OK/OS result files and the os/ and pc/ shard
    records. Inside those records sit one stored binary artefact of
    the retired daemon (an OS-era aside file) and one dead run
    script that pins a binary path inside a now-removed worktree.
    These are the programme's written history, not live references;
    rewriting them was not in the approved plan's scope.

## 7. What remains, by design

- Git history: the removal is a normal commit; prior commits still
  contain the removed material. No history rewrite was in the plan.
- Remote side branches: untouched (local deletions only).
- The upstream PR in the third-party repository: unchanged;
  closing it needs separate approval.
- The Rust daemon, its sources (incl. the landed tail-arrival
  repair), the ledger and all packages: untouched.

Token-savers: rtk 7 calls, ctx 0 calls
