# RESULTS-PR-P0A — PH builder guard fix: verification + port onto main

NON-GATING work only. No daemon gate runs, no fn_diff, no verdicts
were performed in this task. Nothing pushed, nothing flashed.

## 1. Verdict per tree (from the code, not the reports)

### (a) origin/main @ 193fe2378 — NOT FIXED

`decomp/tools/build_segment.py` blob `27c6f834b` (identical in
`fork-rewrite`, `ph-wt`, and the new `pr-guard-wt` base).

- Header comment, L744: "Other Rust candidates stay excluded —
  guard A covers them."
- `contained_entry_violations` (L820–855): builds
  `rust_cands = {a for a, row in by_addr.items() if ((row.get(
  "c_conversion") or {}).get("source") or "").endswith(".rs")}`
  (L833–836) and skips every such victim: `if v in rust_cands:
  continue` (L847–848).
- TRUNCATE recovery `all_victims` (L1316–1321) likewise filters
  out `.rs`-sourced census entries.
- Guard A (L1226–1273) covers only promoted entries plus the
  Rust entries attempted in this build (`rentries`). A Rust
  candidate not attempted in the build is therefore in neither
  guard's victim set — exactly the PH gap (v7 victims
  0x0828f5bc, 0x08263814, 0x082aeb40).

### (b) branch oz-v8 @ 737290b66 — FIXED

Same file, JV4-machinery port, blob for the guard function as
landed by OZ commit `05f1ef5c3`.

- Header comment, L849–858 (Task OZ-P30 / PH Item 2): "Rust
  candidates are victims too. Guard A covers only Rust entries
  ATTEMPTED in this build (rentries)… the two guards' victim
  sets now union to every census entry."
- `contained_entry_violations` (L934–968): no `rust_cands` set,
  no skip — every census address strictly inside the audited
  span becomes a victim pair (L947–956).
- TRUNCATE `all_victims` (L1692–1694): plain census sweep, no
  `.rs` filter, with the OZ-P30 comment at L1689–1691.
- Guard A itself is unchanged (L1598–1645, same code as main):
  attempted entries via guard A + all other census entries via
  the contained-entry guard = union over every census entry.

## 2. audit_entries.py — exists, runs, results

Script: `~/workspace/airreps/ph-scratch/i2/audit_entries.py`
(PH original; its `main()` is hard-wired to the JV4 v7
artefacts A/B under `ph-scratch/i2/jv4-clone/`).

- As-is run (copy in `~/workspace/airreps/pr-scratch/`): works.
  Artefact A (sha 815cd3b5…): 170 placed, 11,480 non-placed
  census entries checked, AFFECTED 17 — including the 3 Class-1
  victims 0x0828f5bc (owner 0x0828f5a4), 0x08263814 (owner
  0x0826378c), 0x082aeb40 (owner 0x082aeae2). The audit
  demonstrably catches the shipped-bad v7 build.
- (i) Standing flag-off segment build (this task's build in
  `pr-guard-wt`, §3): audit applied via PH's `audit()` with an
  empty placed set + the build's own `report.json`
  (`pr-scratch/run_audit_flagoff.py`, output
  `pr-scratch/ph-audit-flagoff-guardfix.json`): segment sha
  3996c307…, 11,650 census entries checked, **Class-1 = 0**
  (raw formula: 0 rows). AFFECTED total 9, all the known
  MagicPairing module-superseded entries inside the
  `module-c-source` region at 0x0822f300 (pkg bytes `ffffffff`),
  the same 9 PH attributes on v7 — not Class-1.
- (ii) OZ v8 packaged segment
  `oz-wt/decomp/cwork/oz/p3b2/segment-v8-ext.bin` (sha
  0c9f34064df2aa7f955ceb35a04fe046973000a1b32eae19299ff21ab619c499):
  re-ran PH's `audit()` (runner `pr-scratch/run_audit_v8.py`,
  output `pr-scratch/ph-audit-v8-ext-rerun.json`) — byte-for-byte
  same result as OZ's saved `p3b2/ph-audit-v8-ext.json`: 401
  placed (124 in-span + 277 relocated), 11,249 checked,
  AFFECTED 15. **Class-1 = 0 in PH's sense** (non-placed
  Rust-candidate victims: none). The raw row formula flags 2
  rows, both for the single record 0x081cb2d4; that record's
  ledger row is form `"asm"` (verified in oz-wt
  `decomp/ledger.json`: `"form": "asm"`, Task GE STAY), i.e. a
  named contained alternate, not a Rust candidate — consistent
  with OZ P3-B2 §"Class-1 = 0 under PH's leg-1 accounting".
  Remaining 13 AFFECTED rows: 4 `source-oa-thunk` +2 entries
  and 9 MagicPairing module entries, all attributed classes.

## 3. Port onto main — prepared, NOT pushed

- Worktree `~/workspace/airreps/pr-guard-wt`, branch
  `pr-guardfix`, base `193fe2378` (= origin/main, verified by
  `git ls-remote`).
- Port = OZ commit `05f1ef5c3`'s `build_segment.py` diff alone
  (3 hunks, 20 insertions / 13 deletions, one file). Main's base
  blob `27c6f834b` is identical to that commit's parent blob, so
  the patch applied cleanly with no adaptation; the resulting
  file hashes to `3543eb2c91bf1002cf136efa7d25f591b19e325b`,
  byte-identical to `05f1ef5c3:decomp/tools/build_segment.py`.
- Local commit: **`9473a938e`** on `pr-guardfix`
  ("PR-P0-A: port PH contained-entry guard union fix onto
  main"). Not pushed (`git ls-remote origin pr-guardfix` =
  empty). Landing is the coordinator's decision.
- Proof on the ported tree (flag-off build, allowed as a build,
  not a gate): `python3 decomp/tools/build_segment.py --model
  865 --baseline custom` (no `--rust-ports`) →
  `built_sha256` **3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148**,
  `stock_confinement.confinement_pass` **true** — unchanged
  from pre-fix (OZ p30 prefix/postfix logs both record the same
  sha + confinement true). PH audit on this build: Class-1 = 0
  (§2(i)).

## 4. Branch publication state (git ls-remote origin, this run)

- `main` = 193fe2378e772d0ba8d3c02fda6ca3a7d84af831
- `oz-v8` = 737290b666a9139df147c2b6878bb11549cb5ff4 — **pushed**;
  equals the local oz-v8 HEAD in oz-wt.
- `oz-expansion` = 2602b75e3e770e3dc5adf6b4a4e84d2a288a9f1a —
  **pushed**; local oz-v8 is ahead 7 of it.
- `pr-guardfix` — not on origin (local only, by design above).

So the campaign build line does not live only in one worktree:
both oz branches are on origin. The guard fix itself, however,
exists on origin only as part of oz-v8/oz-expansion, not on
main — hence the prepared `pr-guardfix` port.

Skipped: no live-refusal build with Rust ports attempted (that
would be gating-adjacent and is frozen under Task PQ); OZ's
P3-0 live refusal of 0x082aeae2 stands as that leg's evidence.
Risk: the port is byte-identical to OZ's proven file version,
but on main it has only the flag-off inertness proof, not a
Rust-ports build proof — that run belongs after PQ lands.

Token-savers: rtk 7 calls, ctx 0 calls
