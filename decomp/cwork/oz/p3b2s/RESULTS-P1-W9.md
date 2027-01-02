# RESULTS-P1-W9 — fix the build-source staleness convicted by v9 acceptance, rebuild as v10

Branch `oz-v8`, worktree `~/workspace/airreps/oz-wt`. Drivers and
accounts in `decomp/cwork/oz/p3b2s/p1w9/`. All daemon verdicts on
the production binary, md5 **e906c9c621c55534af184225483eb8ea**
(pin asserted in each runner; control 0x0834615c fn_diff IDENTICAL
97 re-run first in both gate runners).

## HEADLINE

- Mechanism (§1): **one** — branch divergence. oz-v8 branched at
  f17cbfc17, before PC Phase 1 landed the validated fixes on main;
  the build resolves every record's source in-tree from the ledger
  (no cache in the build path), so v9 compiled oz-wt's pre-fix
  in-tree forms while the ledger standings already described the
  fixed forms. Not the gate chain's `recover_c_source` cache class:
  that defect lives in fn_diff source recovery, not in
  `build_segment`, whose two compile routes (`rust_port_entries`,
  `oa_rescue_entries`) both read `DECOMP / ledger.source` directly.
- Population audit (§2): 63/573 placed sources differ oz-wt vs
  origin/main; classified **8 stale** (main-side PC landings oz
  never received) vs **55 oz-ahead** (oz-v8's own gated fix
  landings; gate evidence rests on the oz forms — not divergent).
  The true divergence list is the 8, not the 4 acceptance caught.
- Repair (§3): 16 files (8 records × C twin + Rust port) synced
  from origin/main, every file sha256-verified against the
  RESULTS-PC-P1 landing table. Commit 59627c761.
- Pre-build gate (§4): 8/8 PASS at v9 geometry. Build then
  guard-refused 3 of the tail quartet in-span (fixed forms are
  longer; contained-entry guard) — relocated at fresh caves,
  relocated gates 3/3 PASS (§4b). No OUTs; population stays 573.
- Rebuild (§5): segment built, **573 placed (99 in-span + 474
  relocated)**, confinement **PASS**, PH audit **Class-1 = 0**.
  Segment sha256 **5e09b923bfbec8d0cea0ea75a5fc923b8921377434445db68aea4a467bfe028c**,
  2,030,920 B.
- Byte-account (§6): 9/9 placed fix-population records byte-equal
  to a fresh compile of the repaired source at the packaged
  geometry (build recipe form); W8 leg-2 records 0x0828bc80 +
  0x08294ecc blob-re-gated on the v10 segment: **PASS / PASS**.
- **BLOCKER (§7): the pack leg did not run.** `fota-keys.env`
  (FOTA_KEY_HEX / FOTA_IV_HEX) is not present in oz-wt, the main
  worktree, or any worktree/scratch location searched; values are
  recorded nowhere by design. The v10 package therefore does not
  exist yet. `p1w9/pack_w9.py` is written, self-asserting, and
  ready: one command with the keys in the environment produces
  the package (§7). v10 must not go to acceptance until the pack
  leg lands and its sha is recorded.

## 1. Diagnosis — where v9 got the 4 records' bytes

Build source resolution (read in `decomp/tools/build_segment.py`):
both compile routes resolve a record's source as
`DECOMP / ledger[row].c_conversion.source` and compile that
in-tree file (rust_port_entries ~L1138, oa_rescue_entries ~L1283).
No cache, no history lookup, no alternate tree. So v9's bytes are
exactly oz-wt's in-tree files at build time.

Per record (sha256, oz-wt pre-repair → origin/main fixed; the
oz-wt values are exactly PC-P1's "before" hashes):

| record | file | oz-wt (compiled by v9) | origin/main (fixed) |
|---|---|---|---|
| 0x0825e02c | src/rust/fn_0825e02c.rs | ab323a83772fe8cd… | 71159da75856d264… |
| 0x0825e02c | src/app/0825/app_fn_0825e02c.c | b6ef3dbb8df611a3… | 549ba4997f060feb… |
| 0x0828be94 | src/rust/hfp_channel_clear__0828be94.rs | 148c3eead8d0e6f0… | 28b50d4a4970441b… |
| 0x0828be94 | src/app/0828/hfp_channel_clear__0828be94.c | fa1bea146e57ce63… | f7115da3a6527ad3… |
| 0x0828d7dc | src/rust/bt_a2dp_remove_a2dp_node__0828d7dc.rs | 535208cc314165ed… | 42720867417ae2b2… |
| 0x0828d7dc | src/app/0828/bt_a2dp_remove_a2dp_node__0828d7dc.c | 376a7f35cc41865e… | 2f92263673734475… |
| 0x0828f5a4 | src/rust/fn_0828f5a4.rs | d9f5b244230f27c9… | afa10fe21f9efa1c… |
| 0x0828f5a4 | src/app/0828/app_fn_0828f5a4.c | aca73811f0f76d38… | ef3ed91782fa5c91… |

Why oz-wt held pre-fix forms: `git merge-base HEAD origin/main`
= **f17cbfc17** (OS phase 2). The fix landings are main-side
descendants of that base — 15428977d + d0f6b0dc8 (tail quartet),
0050c88fc (OI quartet) — and oz-v8 never merged them. The oz
ledger rows for the tail quartet already carried the OF-restated
standings describing the fixed sources ("fixed sources live on
that branch, not merged to main" — the ledger text itself states
the split), so gate evidence and tree files diverged silently
until W8 compared packaged bytes against the fixed forms.

## 2. Population-wide source audit (573 placed)

Method (`p1w9/w9_audit.py`, account `p1w9/w9-source-audit.json`):
for every placed record, resolve the ledger source on oz-wt and
on origin/main (ledger + file via `git show`), sha256 both sides.
63 differ. Classification (`p1w9/w9-classify.json`): for each
differing file, the post-branch commits touching it on each side.

- **MAIN-ONLY — 8 records, STALE (the divergence list).** The
  only main-side post-branch source changes in the placed
  population are the three PC Phase 1 commits; oz side untouched:
  tail quartet 0x0825e02c, 0x0828be94, 0x0828d7dc, 0x0828f5a4
  (15428977d, d0f6b0dc8) + OI quartet 0x0821283c, 0x0825644c,
  0x082b3e56, 0x082d49f8 (0050c88fc; their oz forms are the
  standing forms OY-C convicted at 59/233, 232/232, 82/82, 82/82,
  and their C twins were absent in oz-wt entirely). Per-record
  shas for these 8: §1 table (tail) and §3 table (OI).
- **OZ-ONLY — 55 records, NOT divergent.** oz-v8's own fix
  landings after the branch point (OZ P1-G/P1-L/L5/L6/L7 tail and
  sibcall fixes, OZ phase 1-C, P3-INC-B's OC incorporation);
  main never changed these files. Their standing gate evidence
  (W5/W6/W7 campaigns) ran in oz-wt on the oz forms, so the
  build's resolved source byte-matches the gate-evidence source
  by construction. Full list with both-side shas in
  `w9-source-audit.json` (`divergent` rows minus the 8).
- BOTH / NEITHER: 0. Ledger source paths agree on both sides for
  all 573 (no path divergence). The remaining 510 records'
  sources are byte-identical oz-wt vs origin/main.

## 3. Repair — source sync (commit 59627c761)

16 files copied from origin/main (`git show origin/main:<path>`),
each sha256-verified equal to the RESULTS-PC-P1 landing hash
before commit (`p1w9/w9_sync.py`, 16/16 OK). Tail quartet: §1
table (after = the fixed hashes). OI quartet:

| record | file | before (oz) | after (= PC-P1) |
|---|---|---|---|
| 0x0821283c | src/rust/fn_0821283c.rs | 6efaa2926aae… | 0ff3cb5609a636c76ca3ed4d0756b8ae9982c726bf7b68756128a6776d5d7e19 |
| 0x0821283c | src/app/0821/app_fn_0821283c.c | ABSENT | ef4d575ffd62b2c6ac086d3ba9bd497885f7553c3eb5d4e669e6dc307bc3313d |
| 0x0825644c | src/rust/fn_0825644c.rs | 1bd8bb6f1d11… | fc936a598eadc6a7b4e3caef3b340066cfcad09f66d9fe0774a5a72d1dd07528 |
| 0x0825644c | src/app/0825/app_fn_0825644c.c | ABSENT | b5c7cc5362be3c7d8a81b0a716b4a1783820240703c1d39b439b89103fe45319 |
| 0x082b3e56 | src/rust/fn_082b3e56.rs | 7ec354419a8a… | 13a6f9ba6fe5b5ff6611b767cc03c9957672ff8ace28977ea390ae7d4c877bbb |
| 0x082b3e56 | src/app/082b/app_fn_082b3e56.c | ABSENT | 39f393a12b3a32c3edc8d5a5dd6c2b88f0aaa0dd1c09ce6a10cd795ae63b2865 |
| 0x082d49f8 | src/rust/write_record_tail_fields__082d49f8.rs | 40ccd70282ee… | d2532b2570c89b1059e1da2072b0fc27972bae98a5076a2325e436f24803f976 |
| 0x082d49f8 | src/app/082d/app_fn_082d49f8.c | ABSENT | 96154829cf416fa0c6099f7b38ddd6a3a62b13e6c959c80c43a1312d613e483f |

Mechanism closure: the mechanism is branch divergence, not a
resolver defect — the build already resolves named in-tree
sources. The sync removes the divergence for every record the
audit found; §2's classification is the standing check (any
future main-side landing that oz-v8 does not merge reappears as
a MAIN-ONLY row).

## 4. Pre-build gate (production daemon, control IDENTICAL 97 first)

Standard: exact-hold + fn_diff IDENTICAL + joint_fail(a+b) = 0.
Tail quartet gated in-span (blob gate on the in-span gate compile
of the fixed source; baseline substitution named in the driver:
NX-2 corpus-a comparable from the ledger proof, since the oz
ledger proof text carries no parseable gate baseline — W8 used
the same 103 for 0x0828be94). OI quartet gated relocated at
their v9 caves (baseline from the ledger via regate_build_rust).
Accounts `p1w9/w9-pregate.json`:

| record | geometry | gate (comp, fail, blocks) | fn_diff (comp, joint) | verdict |
|---|---|---|---|---|
| 0x0825e02c | in-span | 103, 0, 1/1 | IDENTICAL 233, 0 | PASS |
| 0x0828be94 | in-span | 103, 0, 3/3 | IDENTICAL 232, 0 | PASS |
| 0x0828d7dc | in-span | 103, 0, 3/3 | IDENTICAL 232, 0 | PASS |
| 0x0828f5a4 | in-span | 28, 0, 1/1 | IDENTICAL 90, 0 | PASS |
| 0x0821283c | reloc @0x83240f4 | 103, 0, 5/5 | IDENTICAL 233, 0 | PASS |
| 0x0825644c | reloc @0x8323b5c | 103, 0, 3/3 | IDENTICAL 232, 0 | PASS |
| 0x082b3e56 | reloc @0x8366c84 | 21, 0, 1/1 | IDENTICAL 82, 0 | PASS |
| 0x082d49f8 | reloc @0x8340652 | 21, 0, 1/1 | IDENTICAL 82, 0 | PASS |

8/8 PASS, no OUTs at this step.

### 4b. Build-geometry correction — 3 tail records relocate

First v10 build attempt placed only 570: the contained-entry
guard refused 0x0825e02c, 0x0828be94, 0x0828f5a4 in-span — the
fixed forms' audited spans (54 / 70 / 26 B) contain the next
census entries 0x0825e05c / 0x0828bed0 / 0x0828f5bc, each
referenced from outside the span (guard refusal text in the
attempt-1 report). This is W7 §1b's class and disposition:
relocate + relocated gate. Fresh caves above the highest
rescue end (0x8393d48): 0x0825e02c @ **0x8393d48** (len 64),
0x0828be94 @ **0x8393e48** (len 80), 0x0828f5a4 @ **0x8393f48**
(len 32); EXT 0x52D48 unchanged (highest cave end 0x8393f68 <
segment end). OA relocated gates on the production daemon
(control first), accounts `p1w9/w9-reloc-gate.json`:

| record | cave | gate (comp, fail, blocks) | fn_diff (comp, joint) | verdict |
|---|---|---|---|---|
| 0x0825e02c | 0x8393d48 | 103, 0, 1/1 | IDENTICAL 233, 0 | PASS |
| 0x0828be94 | 0x8393e48 | 103, 0, 3/3 | IDENTICAL 232, 0 | PASS |
| 0x0828f5a4 | 0x8393f48 | 28, 0, 1/1 | IDENTICAL 90, 0 | PASS |

Build inputs adjusted (commit bc216ef8a): rescue-b2s.json
485 → 488 (+ the 3), allowlist-b2s.json 150 → 147 (− the 3).
0x0828d7dc's fixed form (54 B) fits in-span and stayed in-span.
Population: **573** (no OUTs).

## 5. Rebuild as v10 — segment

Invocation identical to W7's (from `decomp/`, batch-run):
`p3b2/ext_build.py 0x52D48 --model 865 --baseline custom
--rust-ports --rust-allowlist p3b2s/allowlist-b2s.json
--jv4-recipes p3b2/recipes-final-v8.json --oa-rescue
p3b2s/rescue-b2s.json`, rc=0 (`p1w9/build-w9.log`).

- Segment: `p3b2s/segment-w9.bin`, sha256
  **5e09b923bfbec8d0cea0ea75a5fc923b8921377434445db68aea4a467bfe028c**,
  **2,030,920 B**. Build report `p3b2s/report-w9.json`.
- Placed as built: **573** (99 in-span + 474 relocated);
  set-compared against the restated population: no member
  unplaced, no non-member placed. Placed list
  `p3b2s/placed-w9.json`.
- Confinement on the built segment: **PASS** — 135,645 diff
  bytes, all inside the change set (1,069 declared regions),
  0 ranges outside.
- PH audit on the built segment (`p1w9/run_ph_audit_w9.py`,
  `p3b2s/ph-audit-w9.json`): **Class-1 = 0**; affected rows all
  `entry-bytes-differ-inside-foreign-region` (MagicPairing
  module region + oa-thunk owners), same class as v9.
- Package: **NOT BUILT — see §7 blocker.**

## 6. Post-build byte-account, generalised

Method: byte-compare — fresh compile of the tree source at the
packaged geometry with the build's own recipe form
(recipes-final-v8: rs json → json-ny form), segment slice ==
blob required. Accounts `p1w9/w9-byteacct.json` (first pass,
snapshot forms) + `p1w9/w9-byteacct-buildform.json` (build
forms, of record).

Fix population (PC Phase 1 landings incl. addendum + OI
quartet, + PH's 0x0828f5bc): 21 records; **9 placed in v10,
9/9 byte-equal**:

| record | geometry | blob | seg_equal |
|---|---|---|---|
| 0x0821283c | reloc @0x83240f4 | 76 | YES |
| 0x0825644c | reloc @0x8323b5c | 102 | YES |
| 0x0825e02c | reloc @0x8393d48 | 54 | YES |
| 0x0828be94 | reloc @0x8393e48 | 70 | YES |
| 0x0828d7dc | in-span | 54 | YES |
| 0x0828f5a4 | reloc @0x8393f48 | 26 | YES |
| 0x0828f5bc | reloc @0x838fc08 | 166 | YES |
| 0x082b3e56 | reloc @0x8366c84 | 80 | YES |
| 0x082d49f8 | reloc @0x8340652 | 66 | YES |

Not placed in v10 (named, outside the 573 population, unchanged
from v9): 0x081d014c, 0x081df6e0, 0x0823ca1c, 0x0825d514,
0x082827a8, 0x08294340, 0x082aeb40, 0x082d901c, 0x082deafc,
0x082dec90, 0x08309870, 0x0833b188.

First-pass anomaly, explained: with snapshot-recipe forms,
0x0821283c compiled 96 B ≠ the build's 76 B; at the build's
recipe form (json) it compiles 76 B and byte-matches. A driver
form error, not a build defect; the of-record pass above uses
build forms throughout.

W8 leg-2 records blob-re-gated on the v10 segment
(`p1w9/w9-byteacct.json` leg2_regate): **0x0828bc80 PASS**
(gate exact-hold + fn_diff IDENTICAL, joint 0), **0x08294ecc
PASS** (104, 0, 4/4; IDENTICAL, joint 0). 0x0828be94 is in both
sets: byte-equal above + relocated gate PASS (§4b). No
unexplained mismatch.

## 7. BLOCKER — pack leg (package identity owed)

The pack requires FOTA_KEY_HEX / FOTA_IV_HEX in the environment
(from the gitignored `fota-keys.env`; values recorded nowhere,
by design). That file is **not present** in oz-wt, the main
worktree (fork-rewrite), any linked worktree, or the scratch
dirs searched this run, and the environment carries no FOTA_*
vars. The pack therefore did not run and **no v10 package
exists yet**; no package sha256 can be recorded.

Ready to run, one command (coordinator, with the keys sourced):
`cd decomp/cwork/oz/p3b2s && python3 p1w9/pack_w9.py` — it
asserts the v5 base package sha (2bf34988…), rebuilds the FC06
sector with the builder's repack method (the v10 tag is 24 B vs
the base tag's 23 B, so pack_w7's same-length byte replace
cannot run; budget 24 + NUL = 25 ≤ 28 per nvdm-defaults),
rewrites the mover table, and asserts round-trip
unpack == raw before writing
`V310.1.865.10_custom_fota_v10.bin` + `pack-leg-w9.json`.
Named deviation from W7's route: the FC06 sector repack, for
the reason stated; everything else is pack_w7 verbatim.

Also owed with the pack: `p3b1/population.json` route counts
(in-span 99 / relocated 474 by route class) — population total
unchanged at 573 placed / 93 out / 666.

## 8. Handover to the acceptance re-run

- Package: `decomp/cwork/oz/p3b2s/V310.1.865.10_custom_fota_v10.bin`
  — **PENDING §7** (sha256 to be recorded in pack-leg-w9.json
  when the pack lands).
- Segment: `decomp/cwork/oz/p3b2s/segment-w9.bin`
  sha256 5e09b923bfbec8d0cea0ea75a5fc923b8921377434445db68aea4a467bfe028c
- Placed list: `p3b2s/placed-w9.json` (99 in-span + 474 relocated)
- Build report: `p3b2s/report-w9.json`; PH audit:
  `p3b2s/ph-audit-w9.json`; byte-account:
  `p1w9/w9-byteacct-buildform.json` + `p1w9/w9-byteacct.json`
- Geometry changes vs v9 for acceptance's span-correct slicing:
  0x0825e02c relocated @0x8393d48 (54 B), 0x0828be94 relocated
  @0x8393e48 (70 B), 0x0828f5a4 relocated @0x8393f48 (26 B);
  0x0828d7dc in-span (54 B). All other placements unchanged.
- Acceptance must not start until the package exists (§7).

Token-savers: rtk 5 calls, ctx 0 calls
