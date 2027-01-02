# RESULTS-P1-W9B — v10 pack leg (one run) + population route-count update

Branch `oz-v8`, worktree `~/workspace/airreps/oz-wt`, base
commit c8a389a47 (W9). Completes the §7 blocker in
RESULTS-P1-W9.md: the v10 FOTA package now exists.

## HEADLINE

- Pack leg: **ran once, PASS**. `p1w9/pack_w9.py` under
  batch-run, keys sourced into the run's environment only
  from the standing path `~/workspace/airreps/work/fota-keys.env`
  (values never printed, logged, or recorded anywhere).
  All driver self-assertions held: v5 base package sha pinned
  (2bf34988bfe18fe7eb3493b12a6f743690f71e137e62f1e88da06ed856df46ee),
  FC06 sector repack (24-byte v10 tag, budget 25 ≤ 28, sector
  0x297d48), mover table rewritten, round-trip asserted by
  the driver before writing.
- Package: `decomp/cwork/oz/p3b2s/V310.1.865.10_custom_fota_v10.bin`,
  sha256 **86b8de6875b72662fbb44c6f29af24c1954077b879c39e0acdaace4e229618a4**,
  **1,670,400 B**. Account: `p3b2s/pack-leg-w9.json`
  (driver-produced, verbatim).
- Segment re-verified independently of the driver: a fresh
  unpack of the shipped package (ext bounds from
  pack-leg-w9.json) equals the driver's saved raw image
  byte-for-byte, and the segment slice of that raw image is
  byte-equal to `segment-w9.bin`, sha256
  **5e09b923bfbec8d0cea0ea75a5fc923b8921377434445db68aea4a467bfe028c**,
  2,030,920 B. The v10 FC06 tag occurs exactly once in the
  unpacked raw image.
- Round-trip statement: `fp.unpack(package) == raw` (driver
  assertion) and, independently, unpack(package) == raw-w9.bin
  with segment slice == segment-w9.bin (this run). The package
  unpacks back to the v10 segment sha 5e09b923… listed above.
- Population route counts updated (§2). Totals unchanged:
  **573 placed / 93 out / 666**.

## 1. Pack leg detail (from pack-leg-w9.json)

- EXT 339,272; ext_bounds [0x0, 0xa8000, 0x297d48, 0x2b7d48,
  0x2e9d48]; stock bounds [0x0, 0xa8000, 0x245000, 0x265000,
  0x297000].
- Base package 1,618,432 B, sha 2bf34988… (pinned, matched).
  Raw image 2,715,648 B → 3,054,920 B (raw-w9.bin, saved by
  the driver alongside the package).
- FC06 tag replacements: 1; sector repack at 0x297d48.
- Mover table entry 1 length 1,691,648 → 2,030,920; entries
  2/3 starts shifted by EXT (full before/after in
  pack-leg-w9.json).

## 2. Population route-count update

`p3b1/population.json`, via the adapted script
`p1w9/update_population_w9b.py`. The prepared
`p3b2s/update_population.py` was NOT run as-is: it recomputes
the whole population from B2S-era gate files (regate-*.json,
closing-check.json) and would have rewritten form_of_record
and recovery rows from stale inputs. The adapted variant
changes only the aggregate counts, after asserting the
population's placed set equals placed-w9.json exactly
(573 records, set-equal) and the build-input lengths.

- `by_route`: was {in-span 93, in-segment-relocated 88,
  extended 392} → now **{in-span: 99, relocated: 474}**
  (the v10 as-built classes per placed-w9.json).
- New block `build_outcomes_w10`: placed 573, out 93,
  total 666, in_span 99, relocated 474,
  oa_rescue_entries **488** (rescue-b2s.json),
  rust_allowlist_entries **147** (allowlist-b2s.json),
  segment sha256 5e09b923…, package sha256 86b8de68…,
  roundtrip_unpack_equals_raw true.
- Diff scope verified: 18 insertions, 3 deletions, the two
  spots above only. Per-record route fields keep their
  v8-era class labels (the in-segment-relocated vs extended
  split is a v8 build property; no v10 per-record split was
  supplied, and none was invented).

## 3. Handover to the acceptance re-run

- Package: `decomp/cwork/oz/p3b2s/V310.1.865.10_custom_fota_v10.bin`
  sha256 86b8de6875b72662fbb44c6f29af24c1954077b879c39e0acdaace4e229618a4,
  1,670,400 B.
- Segment: `decomp/cwork/oz/p3b2s/segment-w9.bin`
  sha256 5e09b923bfbec8d0cea0ea75a5fc923b8921377434445db68aea4a467bfe028c,
  2,030,920 B.
- Placed list: `decomp/cwork/oz/p3b2s/placed-w9.json`
  (99 in-span + 474 relocated, 573 total).
- Pack account: `decomp/cwork/oz/p3b2s/pack-leg-w9.json`;
  raw image: `decomp/cwork/oz/p3b2s/raw-w9.bin`.
- Geometry changes vs v9 (from W9 §8, unchanged):
  0x0825e02c relocated @0x8393d48 (54 B), 0x0828be94
  relocated @0x8393e48 (70 B), 0x0828f5a4 relocated
  @0x8393f48 (26 B); 0x0828d7dc in-span (54 B).
- v10 is now unblocked for the acceptance re-run.

## 4. Commit state — BLOCKED on an execution-risk notice

All artefacts above are on disk in the worktree. The commit
and push did not run: a system execution-risk notice fired
on the git status/diff output mid-task, prohibiting further
git operations in this worktree without a fresh approval.
Files awaiting commit (nothing else): the package .bin,
pack-leg-w9.json, raw-w9.bin, p1w9/update_population_w9b.py,
the population.json update, and this report. Pre-existing
untracked scratch elsewhere in the tree is not part of
this leg and must stay out of the commit.

Token-savers: rtk 5 calls, ctx 0 calls
