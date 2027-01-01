# RESULTS-OZ-P3B2 — Task OZ Phase 3 build, part 2 (B2)

Branch `oz-v8`, worktree `~/workspace/airreps/oz-wt` (worked in
oz-wt directly). Extended block build + leftover placement
attempts + packaging of the v8 candidate. Nothing published to
main, nothing flashed. Acceptance suite + witness + boot leg
are B3's. Artefacts in `decomp/cwork/oz/p3b2/`.

## 0. Verdict

- **Package: `V310.1.865.10.CUSTOM.v8`** —
  `public/firmware/custom/V310.1.865.10_custom_fota.bin`,
  **sha256 db039284ecb08f9644f03c2e6baab2143c08410274f692bf7531ccfeb627004b,
  1,639,680 bytes**, in the branch manifest's publication form
  (both manifest copies byte-identical; S705 v3 / S605 v2
  entries and packages byte-untouched, shas b63d2eb8… /
  0f19df7b… as JV4 recorded).
- **Final segment: sha256
  0c9f34064df2aa7f955ceb35a04fe046973000a1b32eae19299ff21ab619c499,
  1,774,568 B** (standing 0x19D000 + EXT 82,920), confinement
  PASS (53,419 B inside / 0 outside, 696 regions).
- **Placed: 401 of 666** (124 in-span placement entries +
  277 relocated across in-segment caves, the staged
  extended caves — Tier-2 0x082a13e4 among them — and the
  35 leftover-(b) records at fresh caves; record-level
  population 401 placed + 265 out = 666, zero
  unexplained, `p3b1/population.json` as amended here).
- Δ5 resolved (§1): corrected shard-route figure is **348**,
  not B1's 357 and not the coordinator's 352 — both sides
  miscounted, in opposite directions.
- One B1 claim does not survive this build: the NR fix was
  **not** carried on this tree (§2.3). Ported from JV4 here;
  the packaged segment now carries it (702 B divergent,
  exactly JV4's figure).

## 1. The Δ5 resolution

Coordinator: 371 gated − 9 pulled − 9 testability − 1
incorporation-owed = 352. B1: 357 shard-route (312 direct
shard PASS + 45 L-fix recoveries). Machine reconciliation
(371 assignment files = 358 in B1's records + 13 in B1's out
set; the 358th is 0x0828f5bc, counted by B1 under INC-A):

- **B1 overcounted by 9.** Its L-recovery check
  (`reloc_gate.failures == 0` + fn_diff IDENTICAL) admitted
  the 9 PULLED records, whose verify files carry
  `acceptance: "FAIL"` and `reloc_gate_exact_hold: false`
  (comparable capped far below baseline) and whose sources
  were reverted to pre-fix standing by the L tasks:
  **0x081ce548, 0x081cef04, 0x08202eb8, 0x08204fc4,
  0x082954dc, 0x082de568, 0x081d4768, 0x08279960,
  0x08266534** (P1-L4/L5A/L6/L7 PULLED dispositions).
  They are OUT in the amended population; placing them
  would have shipped the pre-fix tail-dropping sources.
- **The coordinator overcounted by 4.** The "9 testability"
  subtracted are 9 of the 13 shard-assigned records already
  out in B1; the other 4 out records were never subtracted:
  **0x0827eeb0, 0x082fcbe4, 0x0835833c, 0x083616c0**
  (all C-defect class: gate legs pass, fn_diff joint-fails
  against stock, P1-J2/J3).
- The "1 incorporation-owed" (0x0828f5bc) was incorporated
  by P3-INC-A and is placed via the extended route; it is
  the +1 in both accountings and is not part of the delta.
- Net: 357 − 9 = **348** correct shard-route placed;
  352 − 348 = 4 coordinator-side; Δ5 = 9 − 4 = 5. ✓
  Corrected extended total: 348 + 19 INC-B + 1 INC-A +
  1 Tier-2 = **369** staged (B1 said 378).

## 2. Extended block build

Machinery ported from JV4 (named, minimal): the
`ext_build.py` wrapper pattern (in-process `seg_len += EXT`)
in `p3b2/ext_build.py`, with one further named in-process
change — the stock slice past the standing segment end is
defined as erased flash (0xFF) for residue and for the
confinement baseline, because the v8 extension has alignment
gaps (4,266 B in 204 gaps) that JV4's single-record extension
did not; without it the build would have read the next raw
segment's bytes as extension residue. The committed
`build_segment.py` is not edited. `pack_v8.py` generalises
JV4's `pack_ext.py` (§5). PH's `audit_entries.py` is used
verbatim (as B1). Recipes: `p3b2/recipes-final-v8.json`
(B1's recipes-v8 + per-record rs from account/verify
recipe_env for the staged set, Tier-2 pinned to standing per
JV4's artefact-B fallback + snapshot-6 rs for the leftover
records).

Build inputs: `--rust-allowlist` (JV4 in-span set),
`--oa-rescue p3b2/rescue-final.json` (481 records
attempted: B1's in-segment 97 − the 17 layout records
carried in the staged file instead + 367 staged-extended
+ 35 leftover-(b) passers − 0x0828be94, §2 below),
PH-fixed guard in force throughout.

Outcome: **oa_rescue 277 placed / 204 refused; in-span 124
placed.** Every refusal, with mechanism (full per-record
reasons in `p3b2/build-refusals.json` and in the amended
population's `out_with_blocker`):

- **190 × layout > cave** — the staged caves were sized by
  the oa-sizes standing fit, but the gated NY-recipe (json/o3)
  compiled layout is larger (e.g. 0x081cd8ec: layout 3,040 B
  > cave 2,784 B at 0x8367084; 0x081f8d70: 2,456 B > 130 B).
  The shard gates never checked cave fit. Not forced, caves
  not resized (the gate evidence is at the assigned caves;
  re-cave + re-gate is a future tranche, as §3b was for the
  in-segment set).
- **10 × allocated .bss section** (a `…5FRAME`/`…5SHC`
  static has no flash home on the OA route): 0x08240c60,
  0x0823cb08, 0x08265d38, 0x082969e8, 0x081f0b4c,
  0x0827acc0, 0x0821ab20, 0x08240b68, 0x0824511c,
  0x081ccf70.
- **4 × standing placement refusal** (ledger row, Task MS-F):
  0x081e4fc8, 0x081d1138, 0x081d6a90, 0x08339684.
- **0x0833fa28 — segment link refusal**: its object uses
  VFP register arguments (eabihf; the source carries f32)
  against the segment's soft-float link
  (`arm-none-eabi-ld: error: … uses VFP register arguments,
  segment.elf does not`). Removed from the rescue file so
  the build could proceed; named here and in population.
- **0x0827cbd8 — thunk orphaned**: its stock entry lies
  inside the hooked app cluster (0x08278000) span, so the
  linker script places no thunk at the entry and the thunk
  section orphans to the segment end. Removed and named;
  the record is not placed.
- **0x0828be94 — dual-route**: placed in-span on this tree
  and also carried a JV4 rescue entry; dropped from rescue
  per B1 §3's own split precedent for the other 8
  dual-route records. Placed once, in-span.

### 2.3 NR fix — B1 claim corrected

B1 §4 stated the NR fix was carried exactly as JV4 carried
it. Measured on B1's own segment: **0 diff bytes** in the
NR spans (0x081fa540 / 0x081fab14) vs stock. The
oz-expansion lineage never landed JV4's cluster byte-form:
`decomp/src/app/cluster_081f8000.S` on this branch was the
pre-NR FG2 form (JV4's NR form exists only on branch `jv4`,
commit 3a22d4470). Ported here by checking out JV4's file
(all 20 diff hunks are inside the two NR units; the file's
only post-base change on either lineage is the NR commit).
Rebuilt segment: **NR diff 702 B (123 + 579), exactly
JV4's figure**, class `source-nr-divergent` in the
bindiff (§6). MagicPairing is the Rust module, as JV4
(MP_RUST via `--rust-ports`, unchanged).

## 3. Leftover placement attempts

Caves assigned continuing the staged allocation from
0x083798F4, gain order (worklist `insn_gain_rs`), 4-byte
aligned, cave_len = layout measured on this tree via
`oa_rescue_entries` (`p3b2/fit.json`,
`p3b2/leftover-assignment.json`). Gates: production Blood
daemon (pin re-verified: `decomp/tools/ae2run-blood/ae2run`
md5 **3244bc5e4d067de62ddc5fd1552c4347**), exact-hold +
fn_diff IDENTICAL + joint 0, per-leg cap 1,200 s
(`p3b2/run_gates.py`, accounts `p3b2/account-*.json`).

### 3a. The 12 validated-no-cave records — 0 PASS / 12 FAIL

All twelve fail the relocated gate at their fresh caves.
Their P2A/P2B clears were RAM-model / formed-state fn_diff
only; at the OA relocated gate the formed comparable
collapses (the shard campaign's testability shape, here
unrecovered). Signatures (gate comparable/baseline,
failures, fn_diff verdict/joint):

| record | cave | gate | fn_diff |
|---|---|---|---|
| 0x0823ca1c | 0x83798f4 | 1/104, 4 fail | IDENTICAL, joint 7 |
| 0x082827a8 | 0x8379958 | 4/79, 2 fail (residue record) | IDENTICAL, joint 6 |
| 0x0823cce8 | 0x83799c0 | 5/114, 1 fail (residue record) | IDENTICAL, joint 1 |
| 0x0825d514 | 0x8379a54 | 1/103, 4 fail | IDENTICAL, joint 7 |
| 0x0833b188 | 0x8379a6c | 1/35, 0 fail | IDENTICAL, joint 0 |
| 0x082d901c | 0x8379aa8 | 1/29, 0 fail | IDENTICAL, joint 0 |
| 0x082deafc | 0x8379ae4 | 2/29, 0 fail | IDENTICAL, joint 0 |
| 0x082dec90 | 0x8379b1c | both legs hit the 1,200 s cap | — |
| 0x081d014c | 0x8379b5c | 0/35, 0 fail | UNTESTABLE, joint 0 |
| 0x08294340 | 0x8379b74 | 0/79, 3 fail | DIVERGENT, joint 0 |
| 0x08309870 | 0x8379bb0 | 1/35, 0 fail | IDENTICAL, joint 1 |
| 0x082aeb40 | 0x8379bb4 | 5/80, 0 fail | IDENTICAL, joint 0 |

All stay out, named in population with these signatures.

### 3b. The 36 in-segment joint refusals — 35 PASS / 1 FAIL

19 cave-overlap + 17 layout records, each at a fresh
extended cave sized to its measured layout, re-gated at
the new cave (same standard). **35 PASS** — all 19
overlap records except 0x081ce4d0, and all 17 layout
records — and are placed in the final build at their new
caves (full per-record gate numbers in
`p3b2/account-*.json`; every passer: exact-hold true,
fn_diff IDENTICAL, joint 0).

**0x081ce4d0 FAILS** at 0x837aaf4: gate comparable 4/35,
0 failures (its P2A clear was RAM-model at another cave);
fn_diff IDENTICAL, joint 0, comparable 7. Stays out,
named in population. (It was never in B1's segment: the
merged rescue file did not carry it.)

## 4. Population

Amended `p3b1/population.json` (B2 outcomes in
`build_outcomes_b2`): **401 placed + 265 out = 666**,
zero unexplained. Placed by route: in-span 114 records,
in-segment-relocated 89, extended 198 (record-level;
build placement entries are 124 in-span incl. contained
alternates + 277 relocated). Out growth vs B1's 35:
+9 pulled (§1), +204 build refusals (§2), +2 special
(§2), +2 in-span guard refusals carried from B1 §3
(0x082aeae2, 0x083652c8 — re-refused by this build;
moved to out here so placed == segment-placed),
+13 leftover failers (§3), −35 leftover passers moved
in from the routes above. The three verify-FAIL-but-
campaign-FIXED-with-named-residue records (0x081f8d70,
0x082d0d90, 0x082d1942) stay eligible per their P1-L
dispositions (sources not reverted, unlike the §1
pulled nine) — but in this build all three are among
the §2 layout refusals (2,456 B > 130 B; 218 B > 198 B;
116 B > 100 B) and are out on that ground.

## 5. Packaging

Route: JV4's artefact-B pattern generalised (`p3b2/
pack_v8.py`), because the candidate is an extended build
throughout (there is no non-extended v8 base for the
standing builder to audit). Components: this branch's
shipped v5 package (sha 2bf34988…, read-only) supplied
DSP0 / ROFS / NVDM — the builder-audited components,
byte-identical in v8 except the NVDM FC06 tag (v5→v8,
same length; its record checksum recomputed with
`nvdm_assemble.record_checksum`, the builder's function).
CM4 replaced by the final extended segment at the CM4
raw slot; TLV 0x0012 mover table rewritten in the header
copy: CM4 {src 0xa9000, len 0x19D000 → **0x1B43E8**,
dst 0x1ca000}, NVDM src 0x246000 → 0x2593E8, ROFS src
0x266000 → 0x2793E8, dstAddresses unchanged; packed
under extended bounds (0, 0xa8000, 0x2593e8, 0x2793e8,
0x2ab3e8) with tag `V310.1.865.10.CUSTOM.v8`; FOTA
key/IV from the gitignored `fota-keys.env` (values never
recorded). Round-trip unpack == raw asserted in the
pack run and re-verified in §6.

Generation pins: candidate commit
**8dd81799e8a5d2c1ffbfdd4d0e2beac121b4cd49** (carries
this report, the package and the merged manifest on
`oz-v8`); pin commit
**858833d4cdae5a57406aa924ecd3634127e9e253** setting
`GENERATION_TREES["865"]` in
`scripts/build_custom_firmware.py` to the candidate
commit (JV4 precedent). Read-back on origin/oz-v8
verified by content: remote package sha db039284…,
remote segment sha 0c9f3406…, pin value matches,
population 401/265, both manifest copies identical.

## 6. Packaged-byte proofs (build-side legs; B3 re-runs the full suite)

- **Presence: PASS.** Packaged CM4 sha256 =
  0c9f34064df2aa7f955ceb35a04fe046973000a1b32eae19299ff21ab619c499,
  byte-identical to the final gated segment
  (`p3b2/segment-v8-ext.bin`, same sha).
- **Confinement under the extended bounds: PASS.**
  Build report: 53,419 diff bytes vs the extended
  baseline (stock + 0xFF extension), **0 outside** the
  declared change set (696 regions). Independent bindiff
  over the common length: 23,722 B / 1,415 ranges vs
  stock CM4, **0 bytes / 0 ranges outside** the merged
  change set.
- **Round-trip: PASS.** unpack(pkg, extended bounds)
  == raw, exact (asserted in pack_v8.py and re-run in
  the bindiff leg).
- **PH audit on the packaged segment** (packaged CM4 is
  byte-identical to the audited segment, above):
  AFFECTED **15 rows**, all attributed — 9 MagicPairing
  module-superseded entries inside the module region
  0x822f300; 4 thunk-contained alternates (0x81cf04e,
  0x81d7462, 0x820e35a, 0x825ef5e — census entries at
  thunk+2, by design); the 0x081cb2d4 pair (below).
  The 3 P3-0 victims are clean: 0x0828f5bc is placed
  (INC-A), 0x08263814 untouched (owner span 120 B),
  0x082aeb40 untouched (owner guard-refused, §4).
  **Class-1 = 0 under PH's leg-1 accounting.**
  B1's caveat, resolved explicitly: under the raw
  row-counting formula in P3-0's `audit_postfix.py`
  (`owner_class == "source-rust"` OR class in
  {inside-in-span-written-span, inside-cave-write,
  thunk-mismatch}) the count is **2**, and the 2 rows
  are exactly the 0x081cb2d4 pair: (1)
  `{record 0x81cb2d4, class inside-in-span-written-span,
  owner 0x81cb26c, owner_audited_span 536,
  owner_census_span 82}`; (2) `{record 0x81cb2d4, class
  entry-bytes-differ-inside-foreign-region, owner
  0x81cb26c, owner_class source-rust, owner_span 536,
  pkg_entry4 85f8f363, stock_entry4 38b50c4c}` — both
  printed verbatim in `p3b2/ph-audit-v8-ext.json`.
  They are **not** Class-1 victims, proven from the
  audit's own terms: the Class-1 class is *non-placed
  Rust-candidate entries overwritten by a guard-blind
  owner*, and 0x081cb2d4's ledger row is form **"asm"
  (STAY asm, Task GE)** — it has no Rust port and is
  not a Rust candidate; it is the named contained
  alternate entry inside its own owner's audited span,
  the same reading PH's leg-1 gave the identical pair
  on shipped v7 (RESULTS-OZ-P30: "the 1 named contained
  alternate 0x081cb2d4 (×2 rows)", listed separately
  from the 3 victims).
- **Bindiff vs stock .10** (JV4 method, extended
  bounds; `p3b2/bindiff.json`): **0 unattributed
  bytes.** Header [0, 0x1000): 147 B / 7 ranges —
  JV4-A's 138 B / 4 ranges (header SHA-256 32 B @0x0,
  payload-length 1 B @0x10b, version TLV 9 B @0x121,
  segment SHA-256s 96 B @0x18e) plus 9 B in 3 ranges
  @0x146, 0x14e, 0x15a = the TLV 0x0012 mover-table
  rewrite (CM4 length and NVDM/ROFS srcOffset low
  bytes). DSP0: 0 diff bytes (sha 3fcca1fd… both
  sides). CM4 over the common length: 23,722 B /
  1,415 ranges, 0 outside; by covering class —
  source-rust 13,660 B, module-c-source 7,899 B,
  **source-nr-divergent 702 B**, source-oa-thunk
  1,100 B, seam-ranges inside the merged change set
  280 B, source-native 32 B, source-hook 31 B,
  source-data 11 B, source-pointer 7 B; plus the
  82,920 B extension region (29,697 B differ from
  0xFF fill; the rest is 0xFF gap fill and coinciding
  bytes). NVDM: 1,283 B / 100 ranges; 320 records per
  side; payload-changed records exactly {3901, F202,
  F203, FC06}, FC06 = "V310.1.865.10.CUSTOM.v8".
  ROFS: sha f4cca883c08e1e9a98e8a4f4a2039652d93a1a2c03e9d36257988a601cf596e7
  — byte-identical to JV4's v7 ROFS segment (26
  adopted / 7 stock / 1 ours by JV4's count).

**Named residual (inherited from OA/JV4, unchanged):**
the on-device FOTA mover's behaviour with a CM4 mover
length above 0x19D000 is proven by no artefact; emulator
viability is not device validity, and any flash decision
stays the maintainer's separate call.

## 7. State for B3

- B3: acceptance suite + witness + boot leg on the
  packaged v8 (segment 0c9f3406…, package db039284…).
  Manifest auditStatus is "pending" and the S865
  entry's audit block carries `acceptanceStatus`
  naming the un-run legs (boot, witness, install-over,
  MagicPairing harness).
- Open items: 190 layout refusals (re-cave at gated-
  recipe layout size + re-gate is the route, as §3b);
  10 .bss records (need a flash home decision); the
  12 group-(a) records (comparable collapse at the OA
  relocated gate — a harness/testability question, not
  a port verdict); 0x0833fa28 (ABI: an eabi-compiled
  form would need its own gate); 0x0827cbd8 (entry
  inside the NR cluster span).

Token-savers: rtk 24 calls, ctx 0 calls
