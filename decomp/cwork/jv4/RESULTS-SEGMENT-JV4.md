# RESULTS-SEGMENT-JV4 — Task JV4 Phase 3b: artefact-A segment build, placed-set / confinement / boot gates

Builds run 2026-12-31 in `~/workspace/airreps/jv4-wt` (branch jv4,
tip 0b55ceb9d). Segment level only; no package built; nothing
flashed; `recipes.json` and `ledger.json` untouched.

## 0. Verdict

- Gate 1 (placed-set exactness): **FAIL — finding, §1.** The recipe
  build places **106 of the 172** allowlist records; **66 are
  refused by build guards** (62 contained-entry, 4 displacement).
  The standing-recipe control places **131 of 172** (41 guard
  refusals), so 41 refusals are a property of this tree's guard
  set, not of the recipes; recipes add 32 more and cure 7
  (net +25). No route change was improvised; the smaller placed
  set is reported, not accepted as the Phase-4 population.
- Gate 2 (rescue): **PASS after the one authorized fallback.**
  With `recipes.json` as-is: 40 placed / 4 refused (recipe blobs
  outgrew their NXOI caves). With the Phase-3b override
  `decomp/cwork/jv4/recipes-3b.json` (differs from recipes.json
  only in those 4 records, rs pinned to standing): **44 placed /
  0 refused** at the NXOI caves.
- Gate 3 (confinement): **PASS** on the shipped recipe build
  (21,393 B inside / 0 outside, 213 declared regions). Recipe vs
  standing segment diff: 815 ranges / 15,394 B, **0 unclassified**
  (every range inside a placed span, rescue cave or rescue thunk
  of one of the two builds).
- Gate 4 (boot): recipe segment boots the stock profile shape
  (budget end, stock's own single fault) with **+91 instructions
  vs stock, fully attributed** to three placed ring-buffer
  records at their json recipes (§4). Flag-off-with-fix boot is
  deep-equal to stock.

## 1. Gate 1 — placed-set exactness (FINDING)

Attempted set: both builds attempted exactly the 172-record
allowlist (`populations.json` s_in == `inspan-allowlist.json`,
verified list-equal). Every non-allowlist pool record (493) is
refused by name with the JV4 allowlist reason in both reports —
that leg passes exactly.

Row-by-row vs JV3's `on-report-2.json` (copy in
`segment/jv3-on-report-2.json`): JV3 accounted the 172 as 172
placed rows = 169 real placements + the 3 contained alternates
(0x0828bc80, 0x0828be94, 0x08294ecc) carried as placed rows with
`not_placed` markers. JV4 accounting:

| build | placed rows (allow) | real | not_placed alternates | guard-refused (allow) |
|---|---|---|---|---|
| JV3 on-report-2 | 172 | 169 | 3 | 0 |
| JV4 standing control | 131 | 129 | 2 (0x0828bc80, 0x08294ecc) | 41 |
| JV4 recipe (recipes-3b) | 106 | 106 | 0 (0x0828bc80 + 0x08294ecc place for real; 0x0828be94 guard-refused) | 66 |

Mechanism: this tree's builder carries the post-JV3 MS-F
generalised contained-entry guard (victim set = ALL census
entries of any form, plus TRUNCATE recovery and the standing-
refusal recovery block) inherited from main; JV3's tree guarded
only converted victims. On this tree the guard refuses
containers whose audited (compiled) span reaches a census entry
referenced from outside the span, and the displacement guard
refuses spans reaching a promoted entry. Recipe codegen changes
audited spans in both directions (32 records refuse only at
their recipe, 7 refuse only at standing). Phase 1's gate was
flag-off only, so this is the first ON-build measurement on the
assembled tree.

Per-record table (recipe build; sizes = audited span at the
named recipe / at standing, census = stock span, all bytes;
full reasons in `segment/report-recipe.json`, this table in
`segment/guard-refused-recipe.json`):

| record | guard | recipe B | standing B | census B | also refused standing |
|---|---|---|---|---|---|
| 0x81cb184 | contained-entry | 52 | 24 | 16 | no |
| 0x81cc874 | contained-entry | 274 | 108 | 88 | no |
| 0x81cc9d4 | contained-entry | 150 | 108 | 98 | no |
| 0x81cef2c | displacement | 376 | 104 | 38 | no |
| 0x81cf064 | contained-entry | 304 | 40 | 4 | yes |
| 0x81dbc1c | contained-entry | 90 | 84 | 74 | no |
| 0x81dbf6c | contained-entry | 150 | 162 | 86 | yes |
| 0x81e4da8 | displacement | 90 | 92 | 74 | yes |
| 0x81e4fa0 | contained-entry | 50 | 52 | 26 | yes |
| 0x81e61a8 | contained-entry | 88 | 90 | 54 | yes |
| 0x81f41bc | contained-entry | 92 | 110 | 80 | yes |
| 0x81f4838 | contained-entry | 84 | 86 | 56 | yes |
| 0x81fc234 | contained-entry | 78 | 60 | 50 | no |
| 0x8206cd0 | contained-entry | 112 | 76 | 58 | no |
| 0x82097c8 | contained-entry | 122 | 62 | 48 | no |
| 0x820f2dc | contained-entry | 142 | 108 | 78 | no |
| 0x820fc80 | contained-entry | 92 | 100 | 66 | yes |
| 0x82110e0 | displacement | 468 | 202 | 114 | no |
| 0x82131d4 | contained-entry | 102 | 78 | 62 | yes |
| 0x8217578 | contained-entry | 156 | 70 | 62 | no |
| 0x8222f38 | contained-entry | 148 | 98 | 84 | no |
| 0x823abf4 | contained-entry | 126 | 62 | 64 | no |
| 0x823d668 | contained-entry | 128 | 82 | 66 | no |
| 0x82476bc | contained-entry | 186 | 96 | 74 | no |
| 0x8254a7c | contained-entry | 88 | 102 | 72 | yes |
| 0x8256e44 | contained-entry | 68 | 44 | 40 | no |
| 0x825b18a | contained-entry | 60 | 74 | 44 | yes |
| 0x825e02c | contained-entry | 54 | 56 | 36 | yes |
| 0x825e0ec | contained-entry | 428 | 148 | 90 | no |
| 0x825e8fc | contained-entry | 94 | 112 | 64 | yes |
| 0x8267e78 | contained-entry | 72 | 74 | 60 | yes |
| 0x82864c4 | contained-entry | 66 | 56 | 54 | no |
| 0x8288f1c | contained-entry | 92 | 88 | 70 | no |
| 0x828b0ec | contained-entry | 72 | 74 | 58 | yes |
| 0x828b2fc | contained-entry | 10 | 4 | 5912 | no |
| 0x828be94 | contained-entry | 70 | 72 | 48 | yes |
| 0x828ca60 | contained-entry | 10 | 4 | 3120 | no |
| 0x8294d14 | contained-entry | 10 | 4 | 976 | no |
| 0x829afd0 | contained-entry | 618 | 352 | 338 | no |
| 0x829d42c | contained-entry | 128 | 142 | 108 | yes |
| 0x82abf16 | contained-entry | 60 | 54 | 54 | no |
| 0x82ac034 | contained-entry | 48 | 58 | 42 | yes |
| 0x82afe70 | contained-entry | 130 | 86 | 86 | no |
| 0x82b08f8 | contained-entry | 72 | 74 | 60 | yes |
| 0x82b09b8 | contained-entry | 56 | 58 | 44 | yes |
| 0x82b109c | contained-entry | 108 | 96 | 86 | no |
| 0x82b2c50 | contained-entry | 530 | 112 | 102 | no |
| 0x82b30e2 | contained-entry | 96 | 86 | 84 | no |
| 0x82b54c4 | contained-entry | 86 | 76 | 78 | no |
| 0x82b99c8 | contained-entry | 202 | 208 | 178 | yes |
| 0x82bb9d0 | displacement | 106 | 122 | 72 | yes |
| 0x82bd16c | contained-entry | 158 | 180 | 124 | yes |
| 0x82c0948 | contained-entry | 212 | 216 | 184 | yes |
| 0x82c2154 | contained-entry | 264 | 204 | 188 | no |
| 0x82cab84 | contained-entry | 52 | 62 | 42 | yes |
| 0x82cacec | contained-entry | 110 | 104 | 78 | yes |
| 0x82d4e24 | contained-entry | 60 | 68 | 56 | yes |
| 0x82dd6a0 | contained-entry | 514 | 226 | 288 | no |
| 0x82eb60e | contained-entry | 124 | 118 | 82 | yes |
| 0x82ec204 | contained-entry | 176 | 190 | 138 | yes |
| 0x82f3108 | contained-entry | 394 | 406 | 384 | yes |
| 0x8308ad0 | contained-entry | 142 | 116 | 116 | no |
| 0x833fa28 | contained-entry | 72 | 74 | 44 | yes |
| 0x8357fac | contained-entry | 138 | 150 | 122 | yes |
| 0x835be7c | contained-entry | 62 | 64 | 44 | yes |
| 0x8361df4 | contained-entry | 70 | 84 | 52 | yes |
Displacement-guard victims (recipe build): 0x081cef2c →
0x81cf064; 0x081e4da8 → 0x81e4e00; 0x082110e0 → 0x82111b0;
0x082bb9d0 → 0x82bba18. Standing-only displacement refusals:
0x082d4914 → 0x82d4994 and 0x082d4994 (110 B) → 0x82d49f8
(both place at their recipes). Truncated placements: recipe 5,
standing 21 (subsets of the placed rows, JV3 semantics);
short sections: recipe 36, standing 27.

Consequence: artefact A's placed set as built is 106 in-span +
44 rescue = 150, not the chartered 216. Phase 4 must not pin
this as the v7 population without a coordinator decision on the
guard-refused 66 (e.g. a guard-semantics review vs JV3, or a
population restatement). This report makes no such decision.

## 2. Gate 2 — rescue 44

First recipe build (recipes.json itself, segment sha256
a67c2818e021b421c828bf171754cf6eaa47772a1e0489c6687fd7244f873acc,
confinement PASS 21,103 B / 205 regions): oa_rescue 40 placed /
4 refused, all four cave overflows at rs recipe `o3`:

| record | recipe layout | cave_len | standing layout (NXOI placement) |
|---|---|---|---|
| 0x0821a27a | 164 B | 58 B (cave 0x8327b84) | 52 B |
| 0x082431ae | 104 B | 74 B (cave 0x8326208) | 74 B |
| 0x081fcb3c | 576 B | 76 B (cave 0x83262e8) | 76 B |
| 0x08244bec | 104 B | 84 B (cave 0x8366f3c) | 84 B |

Authorized fallback applied: `decomp/cwork/jv4/recipes-3b.json`
is a copy of recipes.json differing only in these 4 records
(rs: o3 → standing, each carrying an `rs_3b_fallback` reason
string); recipes.json itself untouched (verified: record-diff
== exactly those 4). Final recipe build with recipes-3b:
**oa_rescue 44 placed / 0 refused**. The standing control also
reads 44 / 0.

## 3. Gate 3 — confinement + diff classification

| build | segment sha256 | confinement | diff B inside | declared regions |
|---|---|---|---|---|
| recipe (recipes-3b) | 8ba85548022dd3f342676f3004743b0cbb0e3c03188b01006f807bcec042b001 | PASS | 21,393 / 21,393 | 213 |
| standing control | 2477edf4f3746cbba7eef225f183c301708cc4908c66a9519b6dff9f821ffd0e | PASS | 23,475 / 23,475 | 236 |
| flag-off (no rust flags) | f920b27bdd8e0cc145253fe722cff72fb917abe042ad99e55c62de328bcdf1af | PASS (report-flagoff.json) | — | — |

Flag-off reproduces the Phase-2 baseline f920b27b… exactly
(not the pre-NR-fix 3996c307…). Standing control reproduced
byte-identically on a second run (report deep-equal).

Recipe-vs-standing byte diff (`segment/classify_diff.py`,
`segment/diff-recipe-vs-standing.json`): 815 ranges, 15,394 B,
every range classified inside a placed span, rescue cave or
rescue thunk of one of the two builds; **0 unclassified**.

## 4. Gate 4 — boot (jv4_boot.py, JV3 rig pattern)

| image | instructions | cycles | end PC | fault events |
|---|---|---|---|---|
| stock | 24,002,595 | 50,000,001 | 0x4000920 | 1: cycle 6,938,006, exc 5, read 0x1c20b608 (stock's own) |
| flag-off-with-fix | 24,002,595 | 50,000,001 | 0x4000920 | identical — boot.json deep-equal to stock |
| standing candidate | 24,002,671 (+76) | 50,000,001 | 0x4000922 | 1: cycle 6,938,000, same fault |
| recipe candidate | 24,002,686 (+91) | 50,000,002 | 0x4000922 | 1: cycle 6,937,998, same fault |

Attribution (revert boots on the recipe segment, stock bytes
restored over census spans / caves+thunks):

- Revert ALL placed units (106 in-span + 44 rescue): boot
  deep-profile = stock exactly (24,002,595, PC 0x4000920, fault
  cycle 6,938,006). The entire delta is placed-set.
- Revert JV3's 23-record audio class (14 of them placed here):
  no change (+91). The audio class does NOT explain this delta.
- Quarter/eighth revert sweep over the placed set: all
  contribution in units ≥ 0x82d4914; single-unit reverts
  (`segment/attribution-singles.json`): 0x083439e0 contributes
  +102, 0x083445d8 −15, 0x0834460e +5, every other single 0
  (sum +92, interaction −1).
- Joint revert of exactly those three: delta = 0 exactly.

The three are the ring-buffer cluster — 0x083439e0
(fn_083439e0), 0x083445d8 (ring_buffer_push_word), 0x0834460e
(ring_buffer_advance_count) — all at rs recipe `json`
(audited 138 / 42 / 44 B vs standing 144 / 46 / 52 B, census
140 / 54 / 58 B), executed on the boot path; their recipe
codegen changes the executed-instruction count of a boot-path
loop. Cross-check: recipe segment with only the trio's spans
copied from the standing segment boots at +69 (standing
segment itself +76; the −7 is the same non-additive loop
interaction seen in the singles sum). No unexplained delta
remains: **the recipe boot profile for Phase 4 to pin is
24,002,686 instructions / 50,000,002 cycles / PC 0x4000922 /
one fault (cycle 6,937,998, exc 5, read 0x1c20b608)** — with
the §1 caveat that the placed set behind it is 150, not 216.

(One discarded experiment, for the record: reverting the trio
in the STANDING segment crashes at 1,824,332 instructions —
0x083439e0's standing audited span (144 B) exceeds its census
span (140 B), so a census-span revert leaves 4 Rust bytes
behind a stock head. The standing segment as built boots
cleanly per the table above; the artefact was of the revert,
not of the segment.)

## 5. Artefacts (decomp/cwork/jv4/segment/)

- `report-recipe.json` / `segment-recipe.bin` (recipes-3b build),
  `report-standing.json` / `segment-standing.bin`,
  `report-flagoff.json` / `segment-flagoff.bin`,
  `segment-stock.bin` (sha cc95be57057c00970c665756c29eb94c9d071a2f4734bdf1f289ededecb10f20).
- `boot-{stock,flagoff,standing,recipe}/boot.json` plus
  attribution boot dirs (boot-recipe-revall, boot-recipe-revaudio,
  boot-recipe-triostanding, boot-standing-revaudio); pkg/raw
  binaries removed, boot.json kept (re-runnable via
  `../nr/jv4_boot.py`).
- `sizes-recipe3b.json`, `sizes-standing.json` (per-record
  audited/census spans for all 172 attempted),
  `guard-refused-recipe.json`, `diff-recipe-vs-standing.json`,
  `attribution-{quarters,eighths,singles}.json`,
  `jv3-on-report-2.json` (comparison copy from origin/jv3),
  build logs, and the analysis scripts
  (capture_sizes.py, classify_diff.py, attribute*.py,
  bisect_boot.py).
- `decomp/cwork/jv4/recipes-3b.json` (§2 override).

Boundaries kept: recipes.json untouched, ledger.json untouched,
no package built, nothing flashed, builder boot-profile pin
left to Phase 4.
