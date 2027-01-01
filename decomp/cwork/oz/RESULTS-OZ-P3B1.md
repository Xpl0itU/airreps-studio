# RESULTS-OZ-P3B1 — Task OZ Phase 3 build, part 1 (B1)

Branch `oz-v8` (from `origin/oz-expansion` @ 2602b75e3), worktree
`~/workspace/airreps/oz-wt`. Building toward candidate label **v8**.
Segment level only; nothing packaged (B2), nothing published,
nothing flashed. Boot leg belongs to B3 acceptance (JV4 ran boot
at acceptance) — staged, named here, not skipped silently.
Artefacts in `decomp/cwork/oz/p3b1/`.

## 0. Verdict

- Population assembled, reconciles **631 placed + 35 out = 666**,
  zero unexplained (`p3b1/population.json`).
- Flag-off control: segment sha **3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148**,
  confinement PASS — reproduced twice, including after the JV4
  machinery port (below). The P3-LEDGER state does not move it.
- Joint segment built: sha **e764f21c92c0ad1b2f934cd5c3dcce99fd863ba4e040fa78cc9232a748f7f70d**,
  **204 placed** (124 in-span + 80 relocated), confinement PASS
  (22,283 B inside / 0 outside, 300 regions).
- PH audit on the built segment: AFFECTED 13 rows, all attributed
  ( §5); PH guard-gap Class-1 victims = **0** in PH's own sense
  (the 3 P3-0 victims all clean). One caveat row-for-row in §5.
- Extended set staged for B2: 378 records, caves verified
  non-overlapping, 4-byte aligned, one named exception (§6).

## 1. Machinery port (step 3 prerequisite)

oz-expansion's `build_segment.py` had none of JV4's machinery
(P3-0 finding). Ported from branch `jv4`, as single-purpose
hunks: `decomp/tools/build_segment.py` (JV4 form: `--rust-allowlist`,
`--jv4-recipes`, `--oa-rescue`, twin-strip) with the P3-0 PH
guard fix (commit 05f1ef5c3) re-applied cleanly on top — the
guard union is present in the ported file (verified by grep and
by §3's live refusal); `decomp/tools/jv4/*` (allowlist, recipes,
oa-rescue files, eabi configs, nr-divergent-spans); and
`decomp/cwork/jv4/{recipes-final,placed-a,placed-b,populations}.json`
as build inputs / population sources. No other JV4 files taken.
Flag-off sha after the port: 3996c307… (unchanged) — the port is
inert when its flags are off.

## 2. Population (step 2)

Machine-derived by `p3b1/assemble.py` from JV4 `placed-a/b.json`,
the 495-row oz worklist, and the OZ account/verify JSONs
(cleared = gate exact-hold + fn_diff IDENTICAL, L-fix verify
files superseding shard FAILs). Pool derivation:
**666 = 170 (JV4 placed-a) + 1 (B-only 0x082a13e4) + 495 (worklist)**.

| route | count |
|---|---:|
| in-span (JV4) | 116 |
| in-segment-relocated | 125 (54 JV4 + 71 OZ: p1ab 6, p1c 2, p1e 59, p1h 2, p2a 1, p3ledger 1) |
| extended | 378 |
| validated, no gated cave on file | 12 |
| **placed population** | **631** |
| out-with-blocker | 35 |
| **total** | **666** |

- Overlap JV4-relocated vs Block-4: **10 records** appear in both
  clear sets (0x081cb500, 0x081cd36a, 0x081cd7ec, 0x081ce434,
  0x081d0134, 0x0821fd24, 0x0825ef5c, 0x0825fa00, 0x0828d694,
  0x082de898) — each placed once, by its first clearing route
  (JV4/in-segment wins where present); the full list with both
  routes is in `population.json:jv4_vs_block4_overlap`.
- Extended count vs the charter's 352+1+19=372: this assembly
  counts **357 shard-route** records (312 direct shard PASS +
  45 L-fix recoveries, all within the 371 shard assignments) +
  19 INC-B + 1 INC-A + 1 Tier-2 = 378. The **Δ5 vs 352 is
  unresolved** — no L-clear falls outside the shard assignments,
  so the difference is a counting difference in the charter
  figure, not extra records. B2 should reconcile before packaging.
- The 12 validated-no-cave records (P2A/P2B fn_diff-level clears
  with no relocated-gate cave on file): 0x0823ca1c, 0x0825d514,
  0x0823cce8 (residue), 0x081d014c, 0x082aeb40, 0x08294340,
  0x082827a8 (residue), 0x082d901c, 0x082deafc, 0x082dec90,
  0x08309870, 0x0833b188. In the population, NOT in this segment.
- Out (35), each with blocker in `population.json:out_with_blocker`:
  0x081cc2ac, 0x081cd7f0, 0x081cee80 (formed-data termination),
  0x081d7d6e (DISSOLVED into 0x081d7ba0, P3-LEDGER), 0x081d9e5c,
  0x081de474, 0x081dec34, 0x081df6e0, 0x081e4da8, 0x081e6128,
  0x081e61a8, 0x081e672c, 0x082096c0, 0x0821e90c, 0x08226c14,
  0x08254a7c, 0x0825c210, 0x0825e8fc, 0x0827eeb0, 0x0828b0ec,
  0x08299468, 0x082bd16c, 0x082d1e44, 0x082d4b00 (fail-closed
  blocker), 0x082d5550 (coverage class), 0x082e6690, 0x082eb60e,
  0x082ec204, 0x082fcbe4, 0x0834615c, 0x08353534, 0x0835833c,
  0x083616c0, 0x08361c0c, 0x08361df4. Of these, 9 are the
  P3-INC-B coverage-partial set and the rest are records no
  RESULTS clears at gate level (incl. shard ungated remainders
  and the pulled/failed-not-fixed worklist rows; per-record
  worklist state is carried in the population file). The 9
  pulled-with-transcription and 9 Block-4 testability records
  named in the phase reports are inside this out set / the
  no-cave set per their individual dispositions — no record was
  placed without gate evidence.

## 3. In-span set under the PH-fixed guard (step 3)

JV4 joint build re-run on this tree (allowlist 172, recipes-final,
oa-rescue JV4 54): first attempt failed at link — 8 records are
dual-route (allowlist + rescue): 0x081cf064, 0x081e4fa0,
0x0825b18a, 0x0825e02c, 0x082ac034, 0x082b09b8, 0x082cab84,
0x082d4e24. On JV4 they were guard-refused in-span and placed
relocated; on this tree (OC-fixed sources) they place in-span,
colliding with their rescue copies. Route split applied per
JV4's own Phase-3c precedent: dropped from rescue, placed
in-span (one of them, 0x081cf064, as a TRUNCATE placement).
0x0835be7c also dropped from rescue: joint-build refusal on this
tree (compiled layout 83 B > its JV4 cave 62 B at 0x832665c, and
residue entry 0x08326686 starts inside that cave span) — it
places in-span instead (it is in the 124).

Result: **in-span placed 124** (JV4: 116; +8 = the dual-route
records), truncated placements 10, rescue (JV4 set) 45 placed /
0 refused. JV4-route total **169** (JV4: 170).

The 3 P3-0-flagged owners, measured on this tree:

| owner | victim | outcome |
|---|---|---|
| 0x0826378c | 0x08263814 | PLACED in-span, audited span 120 B (victim at +136 B, not reached); no TRUNCATE needed |
| 0x0828f5a4 | 0x0828f5bc | PLACED in-span, audited span 18 B < census 22 B; victim not reached |
| 0x082aeae2 | 0x082aeb40 | REFUSED by the PH-fixed guard: "contained-entry guard: audited span contains census entry 0x82aeb40 (referenced from outside the span at 0x829c0f6 (+1 more))" — TRUNCATE did not rescue it (same outcome as P3-0's postfix measurement) |

One further JV4 in-span record refused on this tree:
**0x083652c8** — contained-entry guard, victim 0x08365380
(referenced from outside at 0x8351006); its OC-fixed source's
audited span grew into the victim. Guard not weakened for any
record. The remaining 46 allowlist records not placed in-span
are the JV4-known guard-refused pool (48 incl. the two above;
the pool's relocated disposition is §2/§4 and the extended
staging, exactly as JV4 left it).

## 4. In-segment relocated joint build (step 4)

Merged rescue file: JV4 45 (after §3 splits) + OZ in-segment
clears. Of the 71 OZ clears, **19 collide with JV4 rescue caves**
(same OA fragments allocated twice, solo gates only):
0x081ca9e8, 0x081ca9fc, 0x081cd35c, 0x081cd370, 0x081cd7ec,
0x081ce3d0, 0x081ce434, 0x081ce4d0, 0x081ce4e4, 0x081ce4f4,
0x081ce5cc, 0x081ce5e4, 0x081d0134, 0x081f7560, 0x081faf6c,
0x0823d220, 0x082704d0, 0x0828d720, 0x082de130 — named
joint-build refusals (cave overlap), not forced. 52 merged
(`p3b1/oa-rescue-v8-inseg3.json`, cave_len = OA run remainder).

Joint build: rescue **80 placed / 17 refused**. The 17, all
"layout needs N B > cave M B" at their gated caves (compiled
layout on this tree exceeds the solo-gate fragment):
0x081cb170, 0x081cb500, 0x081cc1d4, 0x081cc1e6, 0x081cc200,
0x081cc354, 0x081cc7f0, 0x081ccce0, 0x081cd36a, 0x081cd37e,
0x081d053c, 0x081d7460, 0x08228f20, 0x08228f34, 0x0822a578,
0x08265370, 0x0828f154 (full reasons in
`p3b1/report-v8-inseg.json:oa_rescue.refused`).

**Segment: 204 placed (124 in-span + 80 relocated),
sha256 e764f21c…, confinement PASS (22,283 B inside / 0 outside).**
MagicPairing (Rust module) and the NR fix (cluster .S byte-form)
are carried exactly as JV4 carried them — both are in the
standing build this segment extends (flag-off control §0).

## 5. PH audit (step 5)

`p3b1/run_ph_audit.py` (PH's `audit_entries.py` verbatim) on
`segment-v8-inseg.bin`, 11,447 non-placed census entries checked:
AFFECTED **13 rows**:

- 9 × MagicPairing module-superseded entries inside the module
  region 0x822f300 — same attributed rows as JV4's own audit.
- 2 × thunk-contained alternates: 0x081cf04e (inside the 4 B
  thunk of relocated 0x081cf04c), 0x0825ef5e (thunk of
  0x0825ef5c) — census entries starting at thunk+2, by design.
- 2 rows for **0x081cb2d4**, inside in-span 0x081cb26c's written
  span — the named contained alternate of JV4's PH audit leg 1
  (P3-0 report), present identically in shipped v7.

PH guard-gap Class-1 victims (non-placed Rust-candidate entries
overwritten by a guard-blind owner — the 0x0828f5bc class):
**0**. All three P3-0 victims verify clean on this segment:
0x0828f5bc (owner 0x0828f5a4 span shrank to 18 B), 0x08263814
(owner span 120 B < 136 B offset), 0x082aeb40 (owner refused).
Caveat, stated plainly: under the raw row-counting formula in
P3-0's `audit_postfix.py` the 0x081cb2d4 pair counts as 2; PH's
own leg-1 accounting separates it as a named contained
alternate, and this report follows PH's accounting. B3 should
confirm that reading before the segment is called good.

## 6. Staged for B2 (step 6)

`p3b1/extended-manifest.json`: **378 records** (357 shard-route
+ 19 INC-B + 1 INC-A 0x0828f5bc @ 0x8375260 + 1 Tier-2
0x082a13e4). Assignment files p1j…p1j7 + p3incb verified present;
caves **non-overlapping, all 4-byte aligned**, all inside
0x08367084–0x083798F4 except one named exception: 0x082a13e4's
cave 0x08367000 sits 0x84 B below the span start — that is JV4
artefact B's own Tier-2 cave, carried as-is. B2 consumes the
manifest without re-derivation; the Δ5 shard count (§2) is the
one open reconciliation item.

## 7. State for B2/B3

- B2: extended block build (JV4 `ext_build.py`/`pack_ext.py`
  pattern) from `extended-manifest.json` + packaging as v8.
- B3: acceptance suite + witness + boot leg on the packaged
  segment (boot not run in B1, by JV4's staging).
- Open items: Δ5 shard count; 17 cave-size joint refusals +
  19 cave-overlap refusals + 12 no-cave validated records
  (routes owed if they are ever to place); 0x083652c8 guard
  refusal (new on this tree).

Token-savers: rtk 14 calls, ctx 0 calls
