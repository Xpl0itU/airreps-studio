# RESULTS-OZ-P3B2R — Task OZ P3-B2R (recovery round) — STOPPED at step 1 corollary

Branch `oz-v8`, worktree `~/workspace/airreps/oz-wt`. Artefacts in
`decomp/cwork/oz/p3b2r/` (`diagnosis.json`, `check_blob2.py`).

## 0. Verdict — STOP, per the task's own stop condition

Step 1's diagnosis of the 190 is complete and clean (§1). But the
build-integrity corollary (§2) FAILED: a named class of records B2
placed carries build blobs that are **not byte-identical to the
blobs their gates validated** (different size, different
prologue/epilogue codegen). The task states: if any placed record's
build blob differs from its gate-validated blob, STOP and report
before doing anything else — it changes what B2's package means.
Steps 2–4 (re-cave + re-gate of the 190, the 2 named refusals,
rebuild) were **not** attempted. B2's package
(`V310.1.865.10.CUSTOM.v8`, sha256 db039284…, segment 0c9f3406…)
stands exactly as B2 delivered it; nothing was rebuilt, published
or flashed by this round.

## 1. The 190 layout>cave mechanism — diagnosed, exact

Mechanism: **recipe-selection discrepancy between cave sizing and
gate/build, not between gate and build.** The staged caves were
sized from the **standing** compile size (the shard assignment
files `p1j*/ext-assignment-shard*.json` carry `size` = standing
bytes = `cave_len`; P1-D's `p1d/size-*.json` records the same
figure as `standing.bytes`). The shard gates and the B2 block
build both used the **NY recipe** (snapshot-6 rs=o3/json, c=o2/o3),
whose compiled layout is larger. The gates never checked cave fit
(the gate driver adjudicates the blob at the cave in isolation),
so the oversize surfaced only at build time.

Proof, full population (not just the sample): for **190 of 190**
refused records, the build's `layout needs N` figure equals the
final clearing gate's `cand_blob_bytes` exactly
(`p3b2r/diagnosis.json`). The one apparent exception resolves:
0x0828f5bc — stale p1j5 account cand 154, but its final clearing
gate (P3-INC-A, `p3inca/account.json`) has cand_blob_bytes **166**
== build layout 166. Gate and build agree on every record; the
cave was the only wrong figure.

Sample (≥12, spanning shards; standing/cave = staged cave_len,
gate = clearing gate cand_blob_bytes, build = B2 layout needs):

| shard | record | standing/cave | gate cand | build layout |
|---|---|---|---|---|
| p1j | 0x081d26bc | 634 | 894 | 894 |
| p1j | 0x081cd8ec* | 2784 | 3040 | 3040 |
| p1j2 | 0x0828b230 | 140 | 400 | 400 |
| p1j3 | 0x081cc4e8 | 130 | 398 | 398 |
| p1j4 | 0x08290f52 | 88 | 232 | 232 |
| p1j5 | 0x082e4570 | 428 | 618 | 618 |
| p1j6 | 0x082a0d20 | 204 | 214 | 214 |
| p1l | 0x081cd8ec | 2784 | 3040 | 3040 |
| p1l2 | 0x081f8d70 | 130 | 2456 | 2456 |
| p1l3 | 0x08270758 | 322 | 822 | 822 |
| p1l4 | 0x081cae68 | 136 | 398 | 398 |
| p1l5a | 0x0825d288 | 96 | 122 | 122 |
| p1l6 | 0x082d0d90 | 198 | 218 | 218 |
| p1l7 | 0x082263f0 | 80 | 82 | 82 |
| p3incb | 0x082131d4 | 78 | 102 | 102 |

(*0x081cd8ec appears under both its p1j account and its p1l
verify; P1-D independently records standing 2784 / recipe 3040
for it — the two figures the whole mechanism turns on.)

Corrected accounting for a future recovery: cave_len must be the
gate-validated recipe layout (= gate cand_blob_bytes = build
layout needs, all three now proven equal), allocated from the end
B2 left: staged allocation ended 0x083798F4, B2's leftover (b)
caves ended **0x0837B3E8** — recovery caves start there.

## 2. Corollary — placed blobs are NOT all gate blobs — STOP

Method: for placed records, recompiled the gate blob through the
gate's own path (`oa_reloc.make_relocated_compile` +
`fw_opt_driver_rs`, per-record NY recipe env from the shard
account) and compared byte-for-byte with the packaged segment
(`p3b2/segment-v8-ext.bin`, byte-identical to packaged CM4 per
B2 §6) at the record's build cave. 13 records byte-checked:

IDENTICAL (7): 0x082abfb8 (json, 38 B), 0x082b8484 (json, 46 B),
0x082cc010 (json, 46 B), 0x08243124 (o3, 104 B), 0x0825e0ec
(o3, 428 B), 0x0821a27a (standing, 52 B), 0x081ca9d8
(standing, 46 B).

DIFFER (7 — one overlaps the size sample below): all rs=json in
`recipes-final-v8.json`, all gated by the p1e/p1ab in-segment
shards. Build text = gate text of a **different codegen**: the
build form carries an expanded prologue/epilogue
(`80b5 6f46` push {r5,r6,r7,lr} / `80bd` pop) where the gate form
is a leaf ending `7047` (bx lr); interior body bytes otherwise
largely coincide at an offset. Verified pairs (gate len → build
layout len):

| record | cave | gate cand | build layout |
|---|---|---|---|
| 0x081cc0c6 | 0x830e3c4 | 12 | 16 |
| 0x081cc444 | 0x8326e9c | 40 | 44 |
| 0x081cc95c | 0x8326dd6 | 56 | 60 |
| 0x0826537c | 0x830c0cc | 12 | 16 |
| 0x081d0004 | 0x8326b84 | 60 | 62 |
| 0x08237e78 | 0x8326f20 | 40 | 50 |
| 0x0828d694 | 0x83271f6 | 46 | 56 |

Example, verbatim: 0x0826537c gate blob
`48f20450c1f2204000787047` (12 B) vs segment at cave
`80b56f4648f20450c1f22040…` (16 B layout). 0x081cc0c6 gate
`012180f8511080f850107047` vs segment
`80b56f46012180f8511080f8501080bd…`.

Size-level scope: among the 232 placed records with a
cave-matching gate account on file, 199 have build layout ==
gate cand_blob_bytes and **33 differ in size** (the 7 above are
byte-verified members; every size-differing record byte-checked
in this round — 7 of 7 — differs in bytes, and every
size-equal record byte-checked — 7 of 7 — is byte-identical).
The differing class is the rs=json population gated at the
in-segment caves: the gate compile (NY json target via
`NY_RS_TARGET_DIR`, snapshot-6) and the build compile
(build_segment's `_jv4_rs_cmd` JV4 json sysroot, described in
its docstring as "NY's exact invocation shape") produce
different codegen for these records. Same source, same nominal
recipe, different target/sysroot — different bytes. The gates
adjudicated the NY-form blobs; the package carries the
JV4-form blobs. (This is the recurring P1J3 measure note —
cand_blob_bytes vs cave_len — in its byte form.)

What this means, plainly: for that class, B2's packaged-byte
proofs (presence, confinement, PH audit, bindiff) remain true
of the packaged bytes, but the **gate evidence does not cover
the packaged bytes** — the packaged forms were never gated.
Whether the JV4-form blobs are semantically equivalent is
exactly what a gate run would decide; it has not been run on
them. This predates B2: the same in-segment json placements
were JV4's route, so the v7 candidate's corresponding records
carry the same property. No judgement is made here about
whether the maintainer accepts a re-gate of the build-form
blobs as the remedy — that decision, and whether B2's package
stands, is the parent's/maintainer's.

## 3. Not attempted (unchanged from B2, complete out-list tail)

- Steps 2–4 of this task: not attempted (stop condition).
- 0x0833fa28 (eabihf/VFP link refusal) and 0x0827cbd8 (thunk
  orphaned, entry inside the hooked cluster span): not
  adjudicated this round; stay out as B2 left them.
- 10 .bss FRAME statics, stay out: 0x08240c60, 0x0823cb08,
  0x08265d38, 0x082969e8, 0x081f0b4c, 0x0827acc0, 0x0821ab20,
  0x08240b68, 0x0824511c, 0x081ccf70.
- 4 standing placement refusals, stay out: 0x081e4fc8,
  0x081d1138, 0x081d6a90, 0x08339684.
- Population unchanged: 401 placed + 265 out = 666
  (`p3b1/population.json` not amended by this round).

## 4. Recommended next step (not taken)

Re-gate the differing class (33 size-differing placed records,
then the full rs=json placed set) at their build caves using
the **build's own compile form** as the candidate (or gate the
segment-extracted bytes directly), before any recovery build
adds the 190 on top. If the build forms pass, the corollary
closes with the evidence covering the packaged bytes; if any
fails, it comes out of the population.

Token-savers: rtk 11 calls, ctx 0 calls
