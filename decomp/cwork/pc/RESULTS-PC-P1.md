# RESULTS-PC-P1 — land the fix sources on main + repair the fn_diff source-resolution defect

Task PC Phase 1 worker shard, 2026-12-31. Branch `pc-landing`,
base origin/main f17cbfc17. Source of truth: RESULTS-OY
(§1, §2, §3, §6.1) + RESULTS-OY-A/B + Shard B raw artefacts
(oy-scratch/b/raw/) + branches oc-p1a/b/c/d, oi-fix, oc-fix,
oy-emulator. Every landed file sha256-verified byte-identical
to its gated artefact before commit. One commit per
record-group; provenance also in each commit message.

Commits (in order): c907ca27f (0x081d014c), 0601a461e
(0x082aeb40), ae695fc15 (P1B trio), ca3d5be25 (0x082d901c),
0c99689b5 (P1D quartet), d86ac8a9e (0x08294340), 0050c88fc
(v7-placed quartet), b3a951602 (OY tooling), 15428977d +
d0f6b0dc8 (Phase 4 addendum quartet), a23a35c4f (Job 2
repair). Hash lists: `before-hashes.txt` / `after-hashes.txt`
in this directory (gate JSONs alongside).

## Job 1 — landed records

sha256 before = main at f17cbfc17; after = landed (pc-landing).

| Record | Landed path | sha256 before → after | Provenance / gate |
|---|---|---|---|
| 0x081d014c (a) | src/app/081d/app_fn_081d014c.c | 238298fc… → e3d5d581aafd0c13f0be1c63992dc961cf0a1bf5d94e668dd10808ec379a85bb | OC-P1A transcription re-applied by OY-A in scratch wt-p1afix; validated formed-model IDENTICAL 97/97, joint_fail 0 |
| 0x081d014c (a) | src/rust/fn_081d014c.rs | 73a2e804… → bdb6e4e682841d005da1ec1c7b190ec3131a0787f967720245ed0a8bd74c70c3 | same |
| 0x082aeb40 (b) | src/app/082a/index_code_table_write.c | a8e1bda8… → e4b2ef17f214d3a95ff52e66afb32d1c9f127ac7c94d7d87c93d4daf08292e71 | branch oi-fix blob (= nxoi-validation); OY-A validated fixed pair IDENTICAL 210/210. Gated C ran as the lz-cache copy wt-nxfix/app_fn_082aeb40.c (4674995c…) = this text with header/symbol renamed only (diff verified) |
| 0x082aeb40 (b) | src/rust/index_code_table_write.rs | 436923b9… → 0f29273b64d6c2ed69a6f1a5eb3caa1b0a6372018f651b9238a1a6e4e0427ac1 | branch oi-fix blob |
| 0x0823ca1c (c) | src/app/0823/app_fn_0823ca1c.c | ABSENT → c229d4892bb54ae6f181967152daae33f95c55ba629d9dbbd61f607e88be9585 | oy-scratch/b/raw/fixed-src/ (OY-B gated file). **Gate-invisibility: validated on standing sources; the OC fix passes identically — the gate cannot distinguish fix from standing on these corpora (log callee's observable result equals the twin's constant). Landed anyway per §6.1** |
| 0x0823ca1c (c) | src/rust/register_four_handlers__0823ca1c.rs | 23938675… → ef18c497688589dd5f265bf5c8b4496f9b1d6b783fa0b53a4e7400cf173c120f | raw/fix-p1b-tracked.patch (0fcc71b2…), see patch note below. Same gate-invisibility |
| 0x0825d514 (c) | src/app/0825/app_fn_0825d514.c | f47d0571… → 15e89ef618c35f7036c49d27ab8bd221fc9a2f311d3c94365e59b394f4897089 | fix-p1b-tracked.patch. **Gate-invisibility: same note as 0x0823ca1c** |
| 0x0825d514 (c) | src/rust/fn_0825d514.rs | 67457d4c… → 462f137fd76243ef0cf6a9868ab47888cfe82c8610fc714efa685989d63dd617 | fix-p1b-tracked.patch. Same gate-invisibility |
| 0x082827a8 (c) | src/app/0828/app_fn_082827a8.c | ABSENT → ae3c476639da1a405e9a8762d8d89ace156568f542cf7bcf0aab49f9c1497b80 | raw/fixed-src/. Validated-with-residue: fix exact on the comparable set (0/0 where standing twins joint-fail 18/20); residue = seeded data word feeding memcpy length, not RAM code |
| 0x082827a8 (c) | src/rust/checked_end_pointer__082827a8.rs | 09345f54… → 3ebe9e78555405a6e2a38b9763a77dd0bd39bd493ae4d4678ea185135316811b | fix-p1b-tracked.patch |
| 0x082d901c (c) | src/app/082d/app_fn_082d901c.c | ABSENT → e12181a30ded91ef6641296784b7d8f347083e0f55dcd4dc55fe99e60454720c | raw/fixed-src/. Validated (fixed) 92/92 under RAM model; standing twins convicted |
| 0x082d901c (c) | src/rust/fn_082d901c.rs | a68addb6… → e6214461cafc3857305093271db5f3e8b7c65ba47d98be10022b4caeb5ea4882 | raw/fix-p1c-tracked.patch (7a4f382f…) |
| 0x082deafc (c) | src/app/082d/app_fn_082deafc.c | ABSENT → f606e4b89fb33677882a3767619b60aceb423d3ee766dc95c3192d339aae36fb | raw/fixed-src/. Validated (fixed); standing convicted |
| 0x082deafc (c) | src/rust/fn_082deafc.rs | cdc50fa1… → fa67c642a6a580a70db33b55635a87686c69a0b983d371ba4a505d355a94f5bd | raw/fix-p1d-tracked.patch (75a011d9…) |
| 0x082dec90 (c) | src/app/082d/app_fn_082dec90.c | ABSENT → adfbd37b1ca4867414eb3305badfd4bd09431a9761874929cee4b0c2f037b548 | raw/fixed-src/. Validated (fixed); standing convicted |
| 0x082dec90 (c) | src/rust/copy_halfwords_to_indexed_slot__082dec90.rs | f79f3b4d… → 8dc218e2ffed0ca3db257e41719216c8410ea0d5ca821097ad3a31abb7167f71 | fix-p1d-tracked.patch |
| 0x0833b188 (c) | src/app/0833/app_fn_0833b188.c | fc91c448… → 7d255a4a6d5d042ab776c1e8b11f59668fc81fddc2d9d0e028a579b8382e2188 | fix-p1d-tracked.patch. Validated (fixed) — arg5 forwarding + RAM tail both gate |
| 0x0833b188 (c) | src/rust/fn_0833b188.rs | 6da37c82… → e0b7d2ad98c66ef4fc3e2a5b7819b849b4540d1793eaa8b5add5e6157d62d28e | fix-p1d-tracked.patch |
| 0x08309870 (c) | src/app/0830/app_fn_08309870.c | 9da658bd… → 5d52e5e8c1fbb6ca68279bdc1559e63007d7de8c12af192ee970ca839803a0d2 | fix-p1d-tracked.patch. **Faithful form is NEW, written by OY-B** (not in raw/fixed-src/, which holds only the five lz C twins): C + Rust transfer all args to ext_14201e24 (ccni_send) and return its result. Validated (fixed) 97/97 |
| 0x08309870 (c) | src/rust/fn_08309870.rs | bca4fcfe… → a0852b77e905c3ae5f688581d3b96d7f1e4e8c90a2dfab130cd94168d4d03b0f | fix-p1d-tracked.patch |
| 0x08294340 (c) | src/app/0829/app_fn_08294340.c | ABSENT → 82d2e18bb35ddbaa9f185caffa779a93d24731ef3ec8ff7ed27b70699628857d | branch oi-fix (= nxoi-validation). **"Already landed" check FAILED: main carried neither this C twin (absent) nor the OI Rust (below), so both were landed.** Validated on committed OI sources under RAM model, comparable 8 → 205, 0/0 |
| 0x08294340 (c) | src/rust/fn_08294340.rs | 840641ce… → f723bd8ddcf2ec3b2c68e8aa6a901a08300fa32087b8e90edf8576b8eb306073 | branch oi-fix |
| 0x0821283c (d) | src/app/0821/app_fn_0821283c.c | ABSENT → ef4d575ffd62b2c6ac086d3ba9bd497885f7553c3eb5d4e669e6dc307bc3313d | branch oi-fix (= nxoi-validation). NX-OI validated; JV4 shipped. Standing main Rust convicted by OY-C (divergent 59/233) |
| 0x0821283c (d) | src/rust/fn_0821283c.rs | 6efaa292… → 0ff3cb5609a636c76ca3ed4d0756b8ae9982c726bf7b68756128a6776d5d7e19 | branch oi-fix |
| 0x0825644c (d) | src/app/0825/app_fn_0825644c.c | ABSENT → b5c7cc5362be3c7d8a81b0a716b4a1783820240703c1d39b439b89103fe45319 | branch oi-fix. Standing Rust divergent 232/232 (OY-C) |
| 0x0825644c (d) | src/rust/fn_0825644c.rs | 1bd8bb6f… → fc936a598eadc6a7b4e3caef3b340066cfcad09f66d9fe0774a5a72d1dd07528 | branch oi-fix |
| 0x082b3e56 (d) | src/app/082b/app_fn_082b3e56.c | ABSENT → 39f393a12b3a32c3edc8d5a5dd6c2b88f0aaa0dd1c09ce6a10cd795ae63b2865 | branch oi-fix. Standing Rust divergent 82/82 (OY-C) |
| 0x082b3e56 (d) | src/rust/fn_082b3e56.rs | 7ec35441… → 13a6f9ba6fe5b5ff6611b767cc03c9957672ff8ace28977ea390ae7d4c877bbb | branch oi-fix |
| 0x082d49f8 (d) | src/app/082d/app_fn_082d49f8.c | ABSENT → 96154829cf416fa0c6099f7b38ddd6a3a62b13e6c959c80c43a1312d613e483f | branch oi-fix. Standing Rust divergent 82/82 (OY-C) |
| 0x082d49f8 (d) | src/rust/write_record_tail_fields__082d49f8.rs | 40ccd702… → d2532b2570c89b1059e1da2072b0fc27972bae98a5076a2325e436f24803f976 | branch oi-fix |
| 0x0825e02c (P4) | src/app/0825/app_fn_0825e02c.c | b6ef3dbb… → 549ba4997f060feb32d1df69d9c4c9968116176424adae2c3006678091e56961 | branch oc-p1b, commit 0408de318. NX-2 VALIDATED (a 103 / b 130 IDENTICAL; fuzz 200/200). Phase 4 convicted standing twins joint_fail 233/233 |
| 0x0825e02c (P4) | src/rust/fn_0825e02c.rs | ab323a83… → 71159da75856d26477e5481f146c472f061b1ef5c63e5757895fabbd500eebe6 | oc-p1b 0408de318 |
| 0x0828be94 (P4) | src/app/0828/hfp_channel_clear__0828be94.c | fa1bea14… → f7115da3a6527ad30dc59d5ae271098a7aaba6f96e6fee0cbd3b8361558e1187 | oc-p1b 0408de318. **VALIDATED-WITH-NAMED-RESIDUE**: mid-body call 0x0828380c r3 question outside the fixed tail (twin passes entry a3; stock's last record-placed r3 is a0; byte-exact value indeterminate, unobserved by gate and fuzz). Landed as-is; residue is a report item. Phase 4 standing joint_fail 230/232 |
| 0x0828be94 (P4) | src/rust/hfp_channel_clear__0828be94.rs | 148c3eea… → 28b50d4a4970441b96ead65db11d426337cf68463994022d8017605cd0eb8fcd | oc-p1b 0408de318 |
| 0x0828d7dc (P4) | src/app/0828/bt_a2dp_remove_a2dp_node__0828d7dc.c | 376a7f35… → 2f92263673734475919ca47f5de0e8a2015de7ebaa436f9395acaa596544ff58 | branch oc-p1c, commit 016c32f38. NX-2 VALIDATED (a 103 / b 129; fuzz 198 comparable, 0 div). Phase 4 standing joint_fail 230/232 |
| 0x0828d7dc (P4) | src/rust/bt_a2dp_remove_a2dp_node__0828d7dc.rs | 535208cc… → 42720867417ae2b2aaeb17fed8a5959d3430df7849a75d9a3b3e5dbcc27f0768 | oc-p1c 016c32f38 |
| 0x0828f5a4 (P4) | src/app/0828/app_fn_0828f5a4.c | aca73811… → ef3ed91782fa5c91a4466a4624f8ca2e18e89490071ce7db89aba5343afb3fa7 | oc-p1c 016c32f38. NX-2 VALIDATED (a 28 / b 62; fuzz 200/200). Phase 4 standing joint_fail 90/90 |
| 0x0828f5a4 (P4) | src/rust/fn_0828f5a4.rs | d9f5b244… → afa10fe21f9efa1c1e24b5de5fc250c58dc27db7853692a62f7928fedd3a4504 | oc-p1c 016c32f38 |

Phase-4-sourced fact (not re-proven here): the packaged
v7 A bytes carry the pre-fix port form for all four P4
records — in-span for 0x0828d7dc / 0x0828f5a4, relocated
caves 0x083267a6 (0x0825e02c) / 0x08340ab2 (0x0828be94).
The landing fixes the tree sources; it does not change
the shipped v7 bytes.

Patch note (P1B/C/D tracked files): the raw
fix-p1{b,c,d}-tracked.patch artefacts are RTK-formatted
diffs, not standard unified diffs. They were converted
mechanically (file headers restored, RTK trailer lines
dropped) and applied with `git apply`, which validates
every hunk's context and line counts against the main
pre-images — all three passed `--check` before applying.
A scan of every branch in the repo confirms no branch
carries these fixed tracked forms (the pc-landing hashes
are unique), so the patches + fixed-src are the only
authoritative artefacts, exactly as OY-B recorded
(wt-fix-* scratch trees were removed after extraction).

Tooling (e), from branch oy-emulator, byte-identical
(blob hashes equal the oy-wt working tree):
- decomp/cwork/oy/oy_fndiff.py aafaaf25099ede98463460d6748128f89cfae4ac2501ca5ccffd50baa839095f
- decomp/cwork/oy/handler_probe.py 67891fd83a43d69771012c5081f59a7a6e8fef08573546a0b4b26bcb51cb6bbc
- decomp/cwork/oy/ram_model.py af996b8a241dec2e964d61140d243dbd53b8daf745071f1097a43927eb0f17c1
- decomp/cwork/oy/ram_gate.py 63ca772393426bc398a9507877497f251d8dc051e1c6a0ffecf24b3296e00bca

## Not landed — gaps, exactly

- **0x0823cce8 (c): NO authoritative fix exists.** OC
  PULLED it and made no edits (RESULTS-OC-P1B: "No edits
  made"); OY-B gated it "never edited", validated on
  standing sources. Its three F21 flash-tail
  transcriptions remain gate-invisible named residue.
  There is no OC fix text to land; nothing landed.
- **0x0828f5bc (Phase 4): NOT landed.** REAL DEFECT,
  Rust port only, DIVERGENT 237 comparable, C twin clean.
  No unmerged fix exists anywhere Phase 4 could find.
  A finding, not a landing.
- **0x0822f0e0 (Phase 4): NOT landed.** No C twin or
  Rust port exists in tree or git history; nothing to land.

## Job 2 — fn_diff source-resolution repair

Mechanism (decomp/cwork/tools/fn_diff_test.py,
`recover_c_source`, called from `resolve_record`): the
old order was (1) in-tree `src/app/<bank>/app_fn_<addr>.c`,
(2) the lz cache `cwork/lz/csrc/app_fn_<addr>.c` if it
existed, (3) git history. Two defects: named-clean C
files (registry `clean_name`, e.g.
src/app/082a/index_code_table_write.c for 0x082aeb40)
were never looked for at all, and the cache — a
write-through of git history — outranked history, so a
stale cache file (the unfixed IJ4 text) won over the
fixed in-tree source (OY-A §4).

Repair (commit a23a35c4f, smallest correct change):
resolution order is now (1) in-tree canonical path,
(2) in-tree named-clean path from the registry entry
(`resolve_record` now passes the entry to
`recover_c_source`), (3) git history for either path,
written through to the cache, (4) the cache only as a
fallback when history yields nothing. Stated rule: the
cache is never an authority; it is a write-through of
history and a last resort.

Proof (i) — 0x082aeb40 through the repaired path
(production Blood daemon, AE2RUN_BIN = OS-adopted pin):
fn_diff's own record line resolves
`c_src = src/app/082a/index_code_table_write.c`,
sha256 e4b2ef17f214d3a95ff52e66afb32d1c9f127ac7c94d7d87c93d4daf08292e71
(the landed fixed source). Plain fn_diff: IDENTICAL
(a: 81 cases / 5 comparable / 0 divergent / 0 joint_fail;
b: 130 / 6 / 0 / 0 — the standing vacuous-comparable
profile). Under the landed oy_fndiff formed model:
**IDENTICAL, comparable 210/210 (a 80/80, b 130/130),
divergent 0, joint_fail 0** — OY-A's gated tally
reproduced exactly on the landed sources
(`082aeb40-proto.json` in this directory).

Proof (ii) — control set, sources never moved, all
resolving via the in-tree canonical path (unchanged by
the repair). Full tallies (cases / comparable /
divergent / joint_fail), baseline (pre-repair code) →
repaired code; corpus c untestable in both (no harvest
file supplied):

| Record | Corpus a baseline → repaired | Corpus b baseline → repaired | Verdict |
|---|---|---|---|
| 0x081cd7ec | 35/35/0/35 → 35/35/0/35 | 62/62/0/62 → 62/62/0/62 | IDENTICAL → IDENTICAL |
| 0x081ce3d0 | 35/35/0/0 → 35/35/0/0 | 62/62/0/0 → 62/62/0/0 | IDENTICAL → IDENTICAL |
| 0x081cf064 | 35/35/0/35 → 35/35/0/35 | 62/62/0/62 → 62/62/0/62 | IDENTICAL → IDENTICAL |
| 0x081cc21c | 28/28/0/0 → 28/28/0/0 | 62/62/0/0 → 62/62/0/0 | IDENTICAL → IDENTICAL |
| 0x081cd36a | 35/35/0/35 → 35/35/0/35 | 62/62/0/62 → 62/62/0/62 | IDENTICAL → IDENTICAL |
| 0x0822a578 | 35/35/0/0 → 35/35/0/0 | 62/62/0/0 → 62/62/0/0 | IDENTICAL → IDENTICAL |

All 6 control verdicts and tallies UNCHANGED
(`controls-baseline.json`, `controls-repaired.json` in
this directory; machine comparison: ALL MATCH). No
control verdict changed, so the repair landed.

Note: the first repaired-controls run was interrupted
by a runtime restart with no output file; it was re-run
in full and completed (tallies above are from the
completed re-run).

## Job 3 — push verification

Pushed fast-forward (never force): `git push origin
pc-landing:main`, f17cbfc17..522143f77. origin/main ==
pc-landing HEAD == 522143f77db807f016f65d7c80b3d1b03c499da6.
Verified BY CONTENT after the push: `git show
origin/main:<path>` sha256 compared against the landed
hashes for a 28-path sample covering every record-group
((a), (b), (c) P1B/P1C/P1D, 0x08294340, (d), Phase 4
addendum), the OY tooling, the fn_diff repair and this
report — **28/28 EQUAL** ("SAMPLE ALL EQUAL").

Token-savers: rtk 4 calls, ctx 0 calls
