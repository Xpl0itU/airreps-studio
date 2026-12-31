# RESULTS-PC — Task PC final report

Task PC, 2026-12-31. Shard reports: RESULTS-PC-P1.md,
RESULTS-PC-P23.md (this directory), RESULTS-PC-P4.md
(pc-scratch). Emulator/harness work only; nothing
flashed, no package bytes modified.

## Phase 1 — landings + fn_diff resolution repair

Fix sources landed on main, one commit per record-group,
every landed file sha256-verified byte-identical to its
gated artefact before commit. Commits (in order):
c907ca27f (0x081d014c), 0601a461e (0x082aeb40), ae695fc15
(P1B trio), ca3d5be25 (0x082d901c), 0c99689b5 (P1D
quartet), d86ac8a9e (0x08294340), 0050c88fc (v7-placed
quartet), b3a951602 (OY tooling), 15428977d + d0f6b0dc8
(Phase 4 addendum quartet), a23a35c4f (resolution repair).

Resolution repair (a23a35c4f, decomp/cwork/tools/
fn_diff_test.py `recover_c_source`): the old order never
looked for named-clean in-tree C files and let the lz
cache (a write-through of git history) outrank history,
so a stale cache file won over fixed in-tree sources.
Order is now (1) in-tree canonical path, (2) in-tree
named-clean path from the registry, (3) git history for
either path (written through to cache), (4) cache only
as last resort. Control proof: 0x082aeb40 through the
repaired path resolves to src/app/082a/
index_code_table_write.c (e4b2ef17…), formed-model
IDENTICAL 210/210 reproduced; 6 control records'
verdicts and tallies unchanged baseline → repaired
(ALL MATCH).

Push verification: FF push f17cbfc17..522143f77, then
`git show origin/main:<path>` sha256 sample over every
record-group, the OY tooling, the repair and the report
— 28/28 EQUAL. Final Phase 1 head: 1a20b1fce.

Not landed in Phase 1 (named gaps): 0x0823cce8 (no OC
fix exists — OC pulled it unedited), 0x0828f5bc (real
defect, no fix exists), 0x0822f0e0 (no sources exist).

## Phase 2 — re-validation of the 12 on the landed tree

12/12 reproduce OY's tallies exactly, through the
repaired resolution, production Blood ae2run daemon
(OS-adopted OJ pin, md5 3244bc5e4d067de62ddc5fd1552c4347).
Tallies: cases/comparable/divergent/joint_fail per
corpus; every landed in-tree sha256 equals the Phase 1
landing hash for that file.

| Record | Model | a | b | Verdict |
|---|---|---|---|---|
| 0x081d014c | formed | 35/35/0/0 | 62/62/0/0 | RE-VALIDATED, IDENTICAL 97/97 |
| 0x082aeb40 | formed | 80/80/0/0 | 130/130/0/0 | RE-VALIDATED, IDENTICAL 210/210 |
| 0x0823ca1c | RAM | 104/104/0/0 | 130/130/0/0 | RE-VALIDATED, IDENTICAL 234 (gate-invisibility, below) |
| 0x0825d514 | RAM | 103/103/0/0 | 130/130/0/0 | RE-VALIDATED, IDENTICAL 233 (gate-invisibility, below) |
| 0x0823cce8 | RAM | 115 cases/107/0/1 | 130/130/0/0 | RE-VALIDATED on standing sources, IDENTICAL 237 comparable, joint_fail 1 (corpus a) — exactly OY's tally |
| 0x082827a8 | RAM | 79 cases/7/0/0 | 136 cases/13/0/0 | RE-VALIDATED-WITH-RESIDUE, IDENTICAL on comparable set 20/215 |
| 0x082d901c | RAM | 29/29/0/0 | 63/63/0/0 | RE-VALIDATED, IDENTICAL 92 |
| 0x082deafc | RAM | 29/29/0/0 | 63 cases/55/0/0 | RE-VALIDATED, IDENTICAL 84 |
| 0x082dec90 | RAM | 29/29/0/0 | 63 cases/55/0/0 | RE-VALIDATED, IDENTICAL 84 |
| 0x0833b188 | RAM | 35/35/0/0 | 62/62/0/0 | RE-VALIDATED, IDENTICAL 97 |
| 0x08309870 | RAM | 35/35/0/0 | 62/62/0/0 | RE-VALIDATED, IDENTICAL 97 |
| 0x08294340 | RAM | 79/79/0/0 | 130 cases/126/0/0 | RE-VALIDATED, IDENTICAL 205 |

Resolved-source hashes (C twin / Rust port, sha256):
0x081d014c e3d5d581… / bdb6e4e6…; 0x082aeb40 e4b2ef17… /
0f29273b…; 0x0823ca1c c229d489… / ef18c497…; 0x0825d514
15e89ef6… / 462f137f…; 0x0823cce8 e63ac512… (lz cache,
history route — no in-tree C twin) / 62b59b9a…;
0x082827a8 ae3c4766… / 3ebe9e78…; 0x082d901c e12181a3… /
e6214461…; 0x082deafc f606e4b8… / fa67c642…; 0x082dec90
adfbd37b… / 8dc218e2…; 0x0833b188 7d255a4a… / e0b7d2ad…;
0x08309870 5d52e5e8… / a0852b77…; 0x08294340 82d2e18b… /
f723bd8d… (full hashes in RESULTS-PC-P23).

## Phase 3 — the two transcribed fixes

0x081df6e0 — GATED CLEAN, LANDED b7005c4bc. Formed-model
IDENTICAL, comparable 234 (a 104/104, b 130/130),
divergent 0, joint_fail 0. C twin restored at its
standing path from git history (IJ2 text) with the
OC-P1A transcription applied (NX R1 F7); Rust mirrored.
Pushed FF (1a20b1fce..b7005c4bc); content-verified after
push, 2/2 EQUAL (C 3f959517…, Rust 660a9111…).

0x081cc2ac — NOT LANDED. Gate run twice, identical
results: headline IDENTICAL, comparable 235 (a 105,
b 130), divergent 0, **joint_fail 1** (corpus a). The
landing rule requires 0 divergent AND 0 joint_fail;
joint_fail 1 fails it. Fix reverted, working tree
verified clean of the record, standing twins remain
convicted 233/233 (OY §1). Named follow-up: its one
joint-fail case is unadjudicated — candidate-shared
fault vs a case the formed model still cannot form was
not investigated in this phase (no-re-fix rule).

## Phase 4 — adjudication of the 16 OY audio divergences

16 adjudications: **10 profile artefact / 5 real defect /
1 harness limit.**

- PROFILE ARTEFACT ×10: 0x082111b0, 0x08239030,
  0x0825dc38, 0x0828b2fc, 0x0828d724, 0x0828d8c8,
  0x0828e2e8, 0x0828e4fc, 0x0828f16c, 0x082adf1c.
  Mechanism: the OY audio leg slices the candidate at
  the **census size**; for 9 of the 10 the placed port's
  compiled .text is larger than the census size, so the
  leg executed a truncated port (first `size` bytes of
  the placed form, stock bytes resuming after) — a byte
  stream neither stock nor the port ever was. The 10th,
  0x0828b2fc, is the mirror image: census size 5912 B is
  an over-large span of mostly other functions' bytes.
  Full-candidate fn_diff for all 10: IDENTICAL, 0
  divergent, 0 joint_fail. No defect in the standing C
  twin, the Rust port, or (on this evidence) the
  packaged form of these 10.
- REAL DEFECT ×5: the 4 tail-class records 0x0825e02c,
  0x0828be94, 0x0828d7dc, 0x0828f5a4 (dropped exit tail
  call, C twin + Rust port, joint_fail 233/233, 230/232,
  230/232, 90/90) — their NX-2 fixes are the ones Phase 1
  landed from oc-p1b / oc-p1c, byte-identical to their
  OF-era forms — plus 0x0828f5bc, Rust-only: fn_diff
  DIVERGENT 237 comparable (corpus a 17 divergent, of
  which 1 behavioural — `all-one`, r0 differs; 16 are
  corpus asymmetry), C twin clean, **no fix exists**.
  0x0828f5bc also carries a packaged entry-halfword
  corruption: exactly 2 B at its entry (0x0828f5bc–
  0x0828f5bd, stock push halfword `f7b5` replaced by
  `31bf`), cause untraced in the JV4 build inputs.
- HARNESS LIMIT ×1: 0x0822f0e0 — UNTESTABLE, no C twin
  and no Rust port exists in tree or git history;
  adjudication requires a C conversion first.

**Packaged v7 fact, stated plainly:** packaged v7 A
carries the pre-fix port form for 0x0825e02c, 0x0828be94,
0x0828d7dc, 0x0828f5a4 — in-span for 0x0828d7dc /
0x0828f5a4, relocated caves 0x083267a6 (0x0825e02c) /
0x08340ab2 (0x0828be94). The tree is fixed now (Phase 1
landings); the shipped v7 bytes are not.

Phase 4 open item: a span-correct packaged leg is still
missing for the 10 artefact records' packaged forms —
the audio leg as constructed slices census size and
cannot run that test.

## Phase 5 — payload + ledger integration

Payload: decomp/cwork/adjudication-pc.json, 13 rows
(the 12 Phase 2 records + 0x081df6e0), in the standing
OF form: each row restates `c_conversion` only, keeping
`form: C-semantic` and the existing `source`; only `by`
(Task PC), `date` (2026-12-31) and `proof` change.
0x082827a8 follows OF's validated-with-residue form.
Not in the payload: 0x081cc2ac (joint_fail 1, not
validated), 0x081e6128 (PC changed nothing for it), all
Phase 4 records (standings already set by OF / unchanged
by PC).

Guards verified before the merge: none of the 13 rows
is `dissolved`; none is a STAY overwriting a C row (all
13 are C-semantic → C-semantic); no row excluded.

Integration (commit 913809abb, ledger only — census
files pristine): parsed before/after diff = **exactly
the 13 payload records, `c_conversion` field only**;
total record count unchanged (11,650). Serialization:
indent=1, insertion order, no trailing newline
(round-trip of the unmodified ledger verified
byte-identical before the merge). Confinement:
`python3 decomp/tools/build_segment.py --model 865
--baseline custom` → `"confinement_pass": true`, 8,012
diff bytes inside the change set / 0 outside, built
segment sha256
3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148
— the standing figures, reproduced. Pushed FF-only
(60f800dd9..913809abb). Verified BY CONTENT:
`git show origin/main:decomp/ledger.json` — all 13 rows
carry the payload values (by Task PC / 2026-12-31 /
C-semantic, sources unchanged), total record count
11,650 unchanged.

## Standings under the maintainer's automatic-inclusion rule

The maintainer's rule (2026-12-31 23:38, verbatim):
"Every piece of custom/rewritten/optimized code that
gets thoroughly tested and validated on the emulator,
gets automatically added to the custom build. New rule
(which should've been obvious)".

Under it: the 12 Phase 2 re-validated records +
0x081df6e0 are validated on the emulator at NX standard
and are in the next custom build's population.
0x081cc2ac is not (gate not clean, fix not landed).
Publishing and flashing remain the maintainer's
separate calls.

## Pulled-population account (universe 20), restated after PC

- Validated: 13 (the 12 + 0x081df6e0)
- Coverage-completed: 1 — 0x081e6128 (under OY, fn_diff
  lens; OA-cave relocated-gate leg still owed)
- Unblocked-with-convictions: 1 — 0x081cc2ac
  (transcription gated, joint_fail 1, not landed)
- Still blocked, reasons minimized: 4 — 0x082d4b00,
  0x08361c0c, 0x081dec34, 0x08226c14
- Excluded by design: 1 — 0x081d9e5c

Arithmetic check: 13 + 1 + 1 + 4 + 1 = 20. Sums to the
universe of 20.

## Named residue

- 0x0823cce8: no in-tree C twin; resolved via
  history/cache; its three F21 flash-tail transcriptions
  are gate-invisible residue, not cleared by Phase 2.
- 0x0823ca1c + 0x0825d514: gate-invisibility — the gate
  cannot distinguish the OC fix from standing on these
  corpora; the fixes pass identically.
- 0x082827a8: residue = seeded data word feeding the
  memcpy length, not RAM code.
- 0x0828be94: named residue — mid-body call 0x0828380c
  arg r3 (twin passes entry a3; stock's last
  record-placed r3 is a0; byte-exact value
  indeterminate, unobserved by gate and fuzz).
- 0x0828f5bc: real defect, Rust port only, DIVERGENT
  237, no fix exists; plus the 2 B packaged
  entry-halfword corruption, cause untraced.
- 0x0822f0e0: harness limit — needs a C conversion
  first; no C twin or Rust port exists.

Token-savers: rtk 18 calls, ctx 0 calls
