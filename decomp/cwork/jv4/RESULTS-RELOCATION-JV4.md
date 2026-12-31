# RESULTS-RELOCATION-JV4 — Task JV4 Phase 3c: relocation leg for the 66 guard-refused records + artefact A final joint segment

Branch jv4, worktree ~/workspace/airreps/jv4-wt. Guard logic
untouched; recipes.json and ledger.json untouched; no package
built; nothing flashed. Daemon: composed ae2run md5
44506103fee29d3fa5b60304ab0f8e9c (verified this run); sanity
control fn_diff 0x0834615c IDENTICAL [a:35 b:62] fresh
(reloc/control-0834615c.json).

## 0. Verdict

- Of the 66: **20 cleared** the relocated gate (comparable ==
  Phase 3a in-span comparable, 0 failures, LZ IDENTICAL,
  joint_fail 0). Of those, **19 placed** in the joint segment:
  9 relocated at caves + 10 in-span at standing (route split,
  §3). **1 cleared record (0x0828be94) is refused at the joint
  build** (C-twin duplication, §3). **46 refused**: 42 no cave
  fits, 4 relocated-gate blob overflows with no larger fragment.
- Artefact A final placed population: **in-span 116 + relocated
  53 = 169** (rescue 53 = original 44 + 9 new). Reconciliation:
  chartered 216 = 172 + 44; shortfall 47 = 66 − 19 placed of the
  guard-refused set (42 + 4 + 1 named in §2/§3).
- Joint segment sha256
  8b69f550505895d3e2f502573c426e2dcf7e893b3803e767d2c431efe986c925;
  confinement PASS (22,228 B inside / 0 outside, 239 regions);
  recipe-vs-standing diff 815 ranges / 15,283 B, 0 unclassified;
  thunk confinement 53/53; reference audit (rescue scope) 0
  bare-interior violations. Boot 24,002,696 insns (+101 vs
  stock), fully attributed (§4). This profile supersedes
  Phase 3b's for Phase 4's pin.

## 1. Cave assignment

OA census imported from origin/oa (decomp/cwork/oa/oa-caves.json,
198 candidate caves / 10,827 B). Excluded: rescue-44 allocations
(4,012 B; the big runs are densely packed — largest run 764 B
holds 8 records / 684 B). Free pool after exclusion: 6,815 B in
181 fragments, **largest fragment 118 B**. Even-address placement,
largest-blob-first greedy best-fit (reloc/assign.py,
reloc/assignment.json). Thunk-footprint check ([entry, entry+4)
contains no other census entry): **0 exclusions**. Assigned 24
(14 at recipe size, 10 at standing size); 42 fit neither size.

## 2. Per-record table (all 66)

| record | cave | gate recipe | comparable | failures | blocks | LZ (oa_fn_diff) | verdict |
|---|---|---|---|---|---|---|---|
| 0x081cb184 | 0x83267e8 | o3 | 28 (in-span 28) | 0 | 3/3 | IDENTICAL (jf 0) | in-span @ standing (pin) |
| 0x081cc874 | — | — | — | — | — | — | REFUSED-NO-CAVE: recipe 274 B / standing 108 B fit no free fragment (max 118 B at assignment, pool fragmented by rescue-44 packing) |
| 0x081cc9d4 | — | — | — | — | — | — | REFUSED-NO-CAVE: recipe 150 B / standing 108 B fit no free fragment (max 118 B at assignment, pool fragmented by rescue-44 packing) |
| 0x081cef2c | — | — | — | — | — | — | REFUSED-NO-CAVE: recipe 376 B / standing 104 B fit no free fragment (max 118 B at assignment, pool fragmented by rescue-44 packing) |
| 0x081cf064 | 0x8325b4e | standing | 35 (in-span 35) | 0 | 1/1 | IDENTICAL (jf 0) | RELOCATED @ standing (pin) |
| 0x081dbc1c | — | — | — | — | — | — | REFUSED-NO-CAVE: recipe 90 B / standing 84 B fit no free fragment (max 118 B at assignment, pool fragmented by rescue-44 packing) |
| 0x081dbf6c | — | — | — | — | — | — | REFUSED-NO-CAVE: recipe 150 B / standing 162 B fit no free fragment (max 118 B at assignment, pool fragmented by rescue-44 packing) |
| 0x081e4da8 | — | — | — | — | — | — | REFUSED-NO-CAVE: recipe 90 B / standing 92 B fit no free fragment (max 118 B at assignment, pool fragmented by rescue-44 packing) |
| 0x081e4fa0 | 0x832686c | json | 104 (in-span 104) | 0 | 3/3 | IDENTICAL (jf 0) | RELOCATED @ recipe |
| 0x081e61a8 | — | — | — | — | — | — | REFUSED-NO-CAVE: recipe 88 B / standing 90 B fit no free fragment (max 118 B at assignment, pool fragmented by rescue-44 packing) |
| 0x081f41bc | — | — | — | — | — | — | REFUSED-NO-CAVE: recipe 92 B / standing 110 B fit no free fragment (max 118 B at assignment, pool fragmented by rescue-44 packing) |
| 0x081f4838 | — | — | — | — | — | — | REFUSED-NO-CAVE: recipe 84 B / standing 86 B fit no free fragment (max 118 B at assignment, pool fragmented by rescue-44 packing) |
| 0x081fc234 | 0x8327930 | standing | 103 (in-span 103) | 0 | 6/6 | not run (gate failed first) | REFUSED-GATE: blob 86 B > cave_len 60 B; no free fragment ≥ blob (max free 64 B) |
| 0x08206cd0 | 0x8366d54 | standing | 103 (in-span 103) | 0 | 6/6 | IDENTICAL (jf 0) | in-span @ standing (pin) |
| 0x082097c8 | 0x832661a | standing | 79 (in-span 79) | 0 | 6/6 | IDENTICAL (jf 0) | in-span @ standing (pin) |
| 0x0820f2dc | — | — | — | — | — | — | REFUSED-NO-CAVE: recipe 142 B / standing 108 B fit no free fragment (max 118 B at assignment, pool fragmented by rescue-44 packing) |
| 0x0820fc80 | — | — | — | — | — | — | REFUSED-NO-CAVE: recipe 92 B / standing 100 B fit no free fragment (max 118 B at assignment, pool fragmented by rescue-44 packing) |
| 0x082110e0 | — | — | — | — | — | — | REFUSED-NO-CAVE: recipe 468 B / standing 202 B fit no free fragment (max 118 B at assignment, pool fragmented by rescue-44 packing) |
| 0x082131d4 | — | — | — | — | — | — | REFUSED-NO-CAVE: recipe 102 B / standing 78 B fit no free fragment (max 118 B at assignment, pool fragmented by rescue-44 packing) |
| 0x08217578 | 0x8322cdc | standing | 103 (in-span 103) | 0 | 8/8 | IDENTICAL (jf 0) | in-span @ standing (pin) |
| 0x08222f38 | — | — | — | — | — | — | REFUSED-NO-CAVE: recipe 148 B / standing 98 B fit no free fragment (max 118 B at assignment, pool fragmented by rescue-44 packing) |
| 0x0823abf4 | 0x83265d8 | standing | 103 (in-span 103) | 0 | 9/9 | IDENTICAL (jf 0) | in-span @ standing (pin) |
| 0x0823d668 | — | — | — | — | — | — | REFUSED-NO-CAVE: recipe 128 B / standing 82 B fit no free fragment (max 118 B at assignment, pool fragmented by rescue-44 packing) |
| 0x082476bc | — | — | — | — | — | — | REFUSED-NO-CAVE: recipe 186 B / standing 96 B fit no free fragment (max 118 B at assignment, pool fragmented by rescue-44 packing) |
| 0x08254a7c | — | — | — | — | — | — | REFUSED-NO-CAVE: recipe 88 B / standing 102 B fit no free fragment (max 118 B at assignment, pool fragmented by rescue-44 packing) |
| 0x08256e44 | 0x8310430 | standing | 28 (in-span 28) | 0 | 1/1 | not run (gate failed first) | REFUSED-GATE: blob 70 B > cave_len 44 B; no free fragment ≥ blob (max free 64 B) |
| 0x0825b18a | 0x832669e | json | 35 (in-span 35) | 0 | 6/6 | IDENTICAL (jf 0) | RELOCATED @ recipe |
| 0x0825e02c | 0x83267a6 | json | 103 (in-span 103) | 0 | 1/1 | IDENTICAL (jf 0) | RELOCATED @ recipe |
| 0x0825e0ec | — | — | — | — | — | — | REFUSED-NO-CAVE: recipe 428 B / standing 148 B fit no free fragment (max 118 B at assignment, pool fragmented by rescue-44 packing) |
| 0x0825e8fc | — | — | — | — | — | — | REFUSED-NO-CAVE: recipe 94 B / standing 112 B fit no free fragment (max 118 B at assignment, pool fragmented by rescue-44 packing) |
| 0x08267e78 | — | — | — | — | — | — | REFUSED-NO-CAVE: recipe 72 B / standing 74 B fit no free fragment (max 118 B at assignment, pool fragmented by rescue-44 packing) |
| 0x082864c4 | 0x8327d92 | standing | 21 (in-span 21) | 0 | 1/1 | not run (gate failed first) | REFUSED-GATE: blob 68 B > cave_len 56 B; no free fragment ≥ blob (max free 64 B) |
| 0x08288f1c | — | — | — | — | — | — | REFUSED-NO-CAVE: recipe 92 B / standing 88 B fit no free fragment (max 118 B at assignment, pool fragmented by rescue-44 packing) |
| 0x0828b0ec | — | — | — | — | — | — | REFUSED-NO-CAVE: recipe 72 B / standing 74 B fit no free fragment (max 118 B at assignment, pool fragmented by rescue-44 packing) |
| 0x0828b2fc | 0x832681c | json | 79 (in-span 79) | 0 | 2/2 | IDENTICAL (jf 0) | in-span @ standing (pin) |
| 0x0828be94 | 0x8340ab2 | json | 103 (in-span 103) | 0 | 3/3 | IDENTICAL (jf 0) | REFUSED-JOINTBUILD (twin duplication) |
| 0x0828ca60 | 0x832685e | json | 55 (in-span 55) | 0 | 2/2 | IDENTICAL (jf 0) | in-span @ standing (pin) |
| 0x08294d14 | 0x832689e | json | 79 (in-span 79) | 0 | 2/2 | IDENTICAL (jf 0) | in-span @ standing (pin) |
| 0x0829afd0 | — | — | — | — | — | — | REFUSED-NO-CAVE: recipe 618 B / standing 352 B fit no free fragment (max 118 B at assignment, pool fragmented by rescue-44 packing) |
| 0x0829d42c | — | — | — | — | — | — | REFUSED-NO-CAVE: recipe 128 B / standing 142 B fit no free fragment (max 118 B at assignment, pool fragmented by rescue-44 packing) |
| 0x082abf16 | 0x83266e0 | json | 35 (in-span 35) | 0 | 3/3 | IDENTICAL (jf 0) | in-span @ standing (pin) |
| 0x082ac034 | 0x83268ae | json | 4 (in-span 4) | 0 | 1/1 | IDENTICAL (jf 0) | RELOCATED @ recipe |
| 0x082afe70 | 0x83264a6 | standing | 7 (in-span 7) | 0 | 6/6 | not run (gate failed first) | REFUSED-GATE: blob 136 B > cave_len 86 B; no free fragment ≥ blob (max free 64 B) |
| 0x082b08f8 | — | — | — | — | — | — | REFUSED-NO-CAVE: recipe 72 B / standing 74 B fit no free fragment (max 118 B at assignment, pool fragmented by rescue-44 packing) |
| 0x082b09b8 | 0x8326764 | json | 28 (in-span 28) | 0 | 1/1 | IDENTICAL (jf 0) | RELOCATED @ recipe |
| 0x082b109c | — | — | — | — | — | — | REFUSED-NO-CAVE: recipe 108 B / standing 96 B fit no free fragment (max 118 B at assignment, pool fragmented by rescue-44 packing) |
| 0x082b2c50 | 0x8326380 | standing | 28 (in-span 28) | 0 | 7/7 | IDENTICAL (jf 0) | in-span @ standing (pin) |
| 0x082b30e2 | — | — | — | — | — | — | REFUSED-NO-CAVE: recipe 96 B / standing 86 B fit no free fragment (max 118 B at assignment, pool fragmented by rescue-44 packing) |
| 0x082b54c4 | — | — | — | — | — | — | REFUSED-NO-CAVE: recipe 86 B / standing 76 B fit no free fragment (max 118 B at assignment, pool fragmented by rescue-44 packing) |
| 0x082b99c8 | — | — | — | — | — | — | REFUSED-NO-CAVE: recipe 202 B / standing 208 B fit no free fragment (max 118 B at assignment, pool fragmented by rescue-44 packing) |
| 0x082bb9d0 | — | — | — | — | — | — | REFUSED-NO-CAVE: recipe 106 B / standing 122 B fit no free fragment (max 118 B at assignment, pool fragmented by rescue-44 packing) |
| 0x082bd16c | — | — | — | — | — | — | REFUSED-NO-CAVE: recipe 158 B / standing 180 B fit no free fragment (max 118 B at assignment, pool fragmented by rescue-44 packing) |
| 0x082c0948 | — | — | — | — | — | — | REFUSED-NO-CAVE: recipe 212 B / standing 216 B fit no free fragment (max 118 B at assignment, pool fragmented by rescue-44 packing) |
| 0x082c2154 | — | — | — | — | — | — | REFUSED-NO-CAVE: recipe 264 B / standing 204 B fit no free fragment (max 118 B at assignment, pool fragmented by rescue-44 packing) |
| 0x082cab84 | 0x832682a | json | 29 (in-span 29) | 0 | 1/1 | IDENTICAL (jf 0) | RELOCATED @ recipe |
| 0x082cacec | — | — | — | — | — | — | REFUSED-NO-CAVE: recipe 110 B / standing 104 B fit no free fragment (max 118 B at assignment, pool fragmented by rescue-44 packing) |
| 0x082d4e24 | 0x8326722 | json | 32 (in-span 32) | 0 | 2/8 | IDENTICAL (jf 0) | RELOCATED @ recipe |
| 0x082dd6a0 | — | — | — | — | — | — | REFUSED-NO-CAVE: recipe 514 B / standing 226 B fit no free fragment (max 118 B at assignment, pool fragmented by rescue-44 packing) |
| 0x082eb60e | — | — | — | — | — | — | REFUSED-NO-CAVE: recipe 124 B / standing 118 B fit no free fragment (max 118 B at assignment, pool fragmented by rescue-44 packing) |
| 0x082ec204 | — | — | — | — | — | — | REFUSED-NO-CAVE: recipe 176 B / standing 190 B fit no free fragment (max 118 B at assignment, pool fragmented by rescue-44 packing) |
| 0x082f3108 | — | — | — | — | — | — | REFUSED-NO-CAVE: recipe 394 B / standing 406 B fit no free fragment (max 118 B at assignment, pool fragmented by rescue-44 packing) |
| 0x08308ad0 | — | — | — | — | — | — | REFUSED-NO-CAVE: recipe 142 B / standing 116 B fit no free fragment (max 118 B at assignment, pool fragmented by rescue-44 packing) |
| 0x0833fa28 | — | — | — | — | — | — | REFUSED-NO-CAVE: recipe 72 B / standing 74 B fit no free fragment (max 118 B at assignment, pool fragmented by rescue-44 packing) |
| 0x08357fac | — | — | — | — | — | — | REFUSED-NO-CAVE: recipe 138 B / standing 150 B fit no free fragment (max 118 B at assignment, pool fragmented by rescue-44 packing) |
| 0x0835be7c | 0x832665c | json | 35 (in-span 35) | 0 | 1/1 | IDENTICAL (jf 0) | RELOCATED @ recipe |
| 0x08361df4 | — | — | — | — | — | — | REFUSED-NO-CAVE: recipe 70 B / standing 84 B fit no free fragment (max 118 B at assignment, pool fragmented by rescue-44 packing) |

## 3. Route split at the joint build (mechanism)

First joint attempt failed at link: records that place in-span
at standing produced duplicate symbols / span overlaps when
also rescue-listed. Of the 20 cleared, 10 are placed by the
Phase 3b standing control in-span (their guard refusal was
recipe-only): they ship **in-span at standing** via
recipes-final.json pins (11 pins total: those 10 + 0x081cf064,
which is guard-refused at standing too and ships relocated at
standing; recipes-final diff vs recipes-3b == exactly those 11,
diff-verified). The remaining 9 cleared ship relocated at their
recipes-3b recipes. 0x0828be94 (cleared relocated at json,
cave 0x8340ab2) cannot joint-place: its C twin
hfp_channel_clear__0828be94 in app_cluster_08288000_S.o is not
stripped for OA entries (twin strip keys on in-span entries),
so the link sees the symbol twice; in-span it is guard-refused
at both recipes. Refused, named; fixing it needs a
build_segment change outside this leg's boundaries.

## 4. Joint segment gates

- In-span placed **116** (Phase 3b: 106; +10 = the §3 pins,
  mechanism stated). Rescue **53 placed / 0 refused**.
- Confinement PASS: 22,228 B diff, all inside the declared
  change set (239 regions), 0 outside.
- Standing control (same flags, standing recipes, same
  combined rescue file): sha
  26f14bb1b8d4d2a8d4d6c7cc6546d0cafc1014d6087378750ecbb3f15018073f,
  confinement PASS 23,515 B; in-span 131, rescue 45 placed / 8
  refused (the recipe-relocated records' standing layouts
  exceed their caves — expected; the joint build at recipes
  places all 53).
- Recipe-vs-standing diff classification redone:
  815 ranges / 15,283 B, **0 unclassified** (reloc/audit.json).
- Thunk confinement: for all 53 rescue records, span bytes
  beyond the 4 thunk bytes == stock, thunk decodes B.W to the
  assigned cave, cave tail beyond cave_span == stock: PASS.
- Reference audit on the joint segment (reference_site_index;
  rescue scope): **0** targets strictly inside a rescue cave
  blob with a site outside that blob.
- Boot (jv4_boot.py): joint 24,002,696 insns / 50,000,000
  cycles / PC 0x4000920 / one fault (cycle 6,938,003, exc 5,
  read 0x1c20b608 — stock's own). Attribution
  (reloc/attribution.json): revert-all placed → stock exactly
  (delta 0); revert-new-19 → +91 at PC 0x4000922, i.e. exactly
  the Phase 3b profile, so the ring-buffer trio keeps its +91
  and the 19 new-route records contribute **+10**; 91 + 10 =
  101, no unexplained delta. **Phase 4 pin: 24,002,696
  instructions.**

## 5. Artefacts

- decomp/tools/jv4/oa-rescue-jv4.json (53 rows = 44 + 9),
  oa-rescue-jv4-ext.json (54 = 53 + Tier-2 row 0x082a13e4 @
  0x8367000/132).
- decomp/cwork/jv4/recipes-final.json (recipes-3b + 11 pins).
- decomp/cwork/jv4/reloc/: assign.py, assignment.json,
  reloc_gate.py, gate-progress.json, lz-*.json,
  control-0834615c.json, audit.py, audit.json, attribute.py,
  attribution.json, segment-joint.bin, report-joint.json,
  segment-standing2.bin, report-standing2.json,
  boot-joint/boot.json, build logs.
