# RESULTS-PT — PH builder guard fix landed on origin/main

Single-purpose landing: the contained-entry guard union fix for
`decomp/tools/build_segment.py`, exactly the diff Task PR prepared
(PR cherry-pick `33799fb2a`, itself OZ commit `05f1ef5c3`'s diff
alone). No other files, no ledger, no packages, nothing flashed.

## Landing

- Fresh branch `pt-landing` off origin/main @ `193fe2378` in
  worktree `~/workspace/airreps/pt-wt`.
- Cherry-pick of `33799fb2a` applied clean (1 file changed,
  20 insertions / 13 deletions) → commit `25f435ba5`.
- Pushed to origin/main via the normal route (fast-forward).

## Verification (all three legs, on the landed tree)

1. **Blob identity**: `origin/main:decomp/tools/build_segment.py`
   blob `3543eb2c91bf1002cf136efa7d25f591b19e325b`, byte-identical
   to oz-v8's fixed file (`05f1ef5c3:decomp/tools/build_segment.py`
   = `33799fb2a:decomp/tools/build_segment.py` = `3543eb2c9…`).
   Note: oz-v8's tip file has since diverged (blob `6105afbb4…`)
   via `c76b8a064` (JV4 machinery port, +508 lines) — outside this
   landing's scope; the landed bytes are the fix commit's file,
   exactly the chartered diff, no more, no less.
   Before: main blob `27c6f834b368637a106fe9ae646b7daafcfb1e89`
   (unfixed: contained-entry guard skipped ledger Rust candidates;
   TRUNCATE victim set filtered `.rs`; guard A covered only
   attempted rentries).
2. **Flag-off standing build** on the landed tree:
   `python3 decomp/tools/build_segment.py --model 865 --baseline
   custom` → `built_sha256`
   `3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148`,
   `stock_confinement.confinement_pass` **true** — the standing
   figures, unchanged from pre-fix.
3. **PH audit** (`~/workspace/airreps/ph-scratch/i2/audit_entries.py`,
   PH's `audit()` with an empty placed set + the build's own
   `report.json`, same runner shape as RESULTS-PR-P0A §2(i)):
   segment sha `3996c307…`, 11,650 census entries checked,
   **Class-1 = 0** (raw rows 0). AFFECTED total 9, all the known
   MagicPairing module-superseded entries inside the
   `module-c-source` region at 0x0822f300 — attributed, not
   Class-1, identical to PR's pre-landing run.

Skipped: no Rust-ports build on main (that leg belongs to the
successor build's acceptance, as in PR-P0A); the flag-off build
is inert with respect to the fix, so legs 2–3 prove non-regression,
and leg 1 proves the fix itself is the proven oz-v8 bytes.
Risk: none beyond that named leg.

Token-savers: rtk 8 calls, ctx 0 calls
