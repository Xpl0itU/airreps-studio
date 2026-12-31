# RESULTS-PC-P23 — NX-standard re-validation of the 12 OY records on the landed tree + gating of the two transcribed fixes

Task PC Phases 2+3 worker shard, 2026-12-31. Tree:
pc-landing == origin/main 1a20b1fce at start (Phase 1
landing). Daemon for every run: production Blood ae2run,
OS-adopted OJ pin, `AE2RUN_BIN` =
`os-wt/decomp/tools/ae2run-blood/ae2run`, md5
`3244bc5e4d067de62ddc5fd1552c4347` (verified by md5sum
before use; no fallback taken). Harness: landed OY tooling
on main (`decomp/cwork/oy/oy_fndiff.py` proto mode,
`ram_gate.py` model mode) over the repaired fn_diff
resolution. Corpora a+b in every run. Gate artefacts:
`p23/{formed,ram1,ram2,ram3,gate2,gate2b-cc2ac}.json/.log`
in this directory; driver `run-p23.sh`.

## Job 1 — the 12 re-validated on the landed sources

Tallies are cases/comparable/divergent/joint_fail per
corpus, landed run vs OY's tally for the same sources
(RESULTS-OY §1/§2; for RAM records the OY "model, fixed"
column, except 0x0823cce8 = OY "model, standing" — no fix
exists, Phase 1 landed nothing for it). Every record's
verdict is the triple-source reading: fn_diff adjudicates
the C twin and the Rust port against stock separately and
the tallies below are the combined record reading —
divergent and joint_fail are quoted, not just the headline.

| Record | Model | Resolved C source (sha256) | Resolved Rust source (sha256) | Landed a · b | OY a · b | Verdict |
|---|---|---|---|---|---|---|
| 0x081d014c | formed | src/app/081d/app_fn_081d014c.c (e3d5d581aafd0c13f0be1c63992dc961cf0a1bf5d94e668dd10808ec379a85bb) | src/rust/fn_081d014c.rs (bdb6e4e682841d005da1ec1c7b190ec3131a0787f967720245ed0a8bd74c70c3) | 35/35/0/0 · 62/62/0/0 | 35/35/0/0 · 62/62/0/0 | RE-VALIDATED, IDENTICAL 97/97 |
| 0x082aeb40 | formed | src/app/082a/index_code_table_write.c (e4b2ef17f214d3a95ff52e66afb32d1c9f127ac7c94d7d87c93d4daf08292e71) | src/rust/index_code_table_write.rs (0f29273b64d6c2ed69a6f1a5eb3caa1b0a6372018f651b9238a1a6e4e0427ac1) | 80/80/0/0 · 130/130/0/0 | 80/80/0/0 · 130/130/0/0 | RE-VALIDATED, IDENTICAL 210/210 |
| 0x0823ca1c | RAM | src/app/0823/app_fn_0823ca1c.c (c229d4892bb54ae6f181967152daae33f95c55ba629d9dbbd61f607e88be9585) | src/rust/register_four_handlers__0823ca1c.rs (ef18c497688589dd5f265bf5c8b4496f9b1d6b783fa0b53a4e7400cf173c120f) | 104/104/0/0 · 130/130/0/0 | 104/104/0/0 · 130/130/0/0 | RE-VALIDATED, IDENTICAL 234. Gate-invisibility note stands (Phase 1): the gate cannot distinguish the OC fix from standing on these corpora |
| 0x0825d514 | RAM | src/app/0825/app_fn_0825d514.c (15e89ef618c35f7036c49d27ab8bd221fc9a2f311d3c94365e59b394f4897089) | src/rust/fn_0825d514.rs (462f137fd76243ef0cf6a9868ab47888cfe82c8610fc714efa685989d63dd617) | 103/103/0/0 · 130/130/0/0 | 103/103/0/0 · 130/130/0/0 | RE-VALIDATED, IDENTICAL 233. Same gate-invisibility note |
| 0x0823cce8 | RAM | cwork/lz/csrc/app_fn_0823cce8.c (e63ac5128ed948bbc94776cbdb6462eb3a2f346ca7cc1363afb990a7c97de08c) — history/cache route, no in-tree C twin exists | src/rust/fn_0823cce8.rs (62b59b9a8b1727760942ec1e218dc4ee26e25377ed93ab5d0af6cf42f283fd2b) | 115 cases/107/0/1 · 130/130/0/0 | 107/107/0/1 · 130/130/0/0 | RE-VALIDATED on standing sources, IDENTICAL 237 comparable, joint_fail 1 (corpus a) — exactly OY's tally incl. the 1 joint-fail. Its three F21 flash-tail transcriptions remain gate-invisible named residue (OY §2), not cleared by this run |
| 0x082827a8 | RAM | src/app/0828/app_fn_082827a8.c (ae3c476639da1a405e9a8762d8d89ace156568f542cf7bcf0aab49f9c1497b80) | src/rust/checked_end_pointer__082827a8.rs (3ebe9e78555405a6e2a38b9763a77dd0bd39bd493ae4d4678ea185135316811b) | 79 cases/7/0/0 · 136 cases/13/0/0 | 79/7/0/0 · 136/13/0/0 | RE-VALIDATED-WITH-RESIDUE, IDENTICAL on the comparable set 20/215, 0 divergent, 0 joint_fail where standing twins joint-fail 18/20. Residue unchanged: seeded data word feeding memcpy length, not RAM code |
| 0x082d901c | RAM | src/app/082d/app_fn_082d901c.c (e12181a30ded91ef6641296784b7d8f347083e0f55dcd4dc55fe99e60454720c) | src/rust/fn_082d901c.rs (e6214461cafc3857305093271db5f3e8b7c65ba47d98be10022b4caeb5ea4882) | 29/29/0/0 · 63/63/0/0 | 29/29/0/0 · 63/63/0/0 | RE-VALIDATED, IDENTICAL 92 |
| 0x082deafc | RAM | src/app/082d/app_fn_082deafc.c (f606e4b89fb33677882a3767619b60aceb423d3ee766dc95c3192d339aae36fb) | src/rust/fn_082deafc.rs (fa67c642a6a580a70db33b55635a87686c69a0b983d371ba4a505d355a94f5bd) | 29/29/0/0 · 63 cases/55/0/0 | 29/29/0/0 · 63/55/0/0 | RE-VALIDATED, IDENTICAL 84 |
| 0x082dec90 | RAM | src/app/082d/app_fn_082dec90.c (adfbd37b1ca4867414eb3305badfd4bd09431a9761874929cee4b0c2f037b548) | src/rust/copy_halfwords_to_indexed_slot__082dec90.rs (8dc218e2ffed0ca3db257e41719216c8410ea0d5ca821097ad3a31abb7167f71) | 29/29/0/0 · 63 cases/55/0/0 | 29/29/0/0 · 63/55/0/0 | RE-VALIDATED, IDENTICAL 84 |
| 0x0833b188 | RAM | src/app/0833/app_fn_0833b188.c (7d255a4a6d5d042ab776c1e8b11f59668fc81fddc2d9d0e028a579b8382e2188) | src/rust/fn_0833b188.rs (e0b7d2ad98c66ef4fc3e2a5b7819b849b4540d1793eaa8b5add5e6157d62d28e) | 35/35/0/0 · 62/62/0/0 | 35/35/0/0 · 62/62/0/0 | RE-VALIDATED, IDENTICAL 97 |
| 0x08309870 | RAM | src/app/0830/app_fn_08309870.c (5d52e5e8c1fbb6ca68279bdc1559e63007d7de8c12af192ee970ca839803a0d2) | src/rust/fn_08309870.rs (a0852b77e905c3ae5f688581d3b96d7f1e4e8c90a2dfab130cd94168d4d03b0f) | 35/35/0/0 · 62/62/0/0 | 35/35/0/0 · 62/62/0/0 | RE-VALIDATED, IDENTICAL 97 |
| 0x08294340 | RAM | src/app/0829/app_fn_08294340.c (82d2e18bb35ddbaa9f185caffa779a93d24731ef3ec8ff7ed27b70699628857d) | src/rust/fn_08294340.rs (f723bd8ddcf2ec3b2c68e8aa6a901a08300fa32087b8e90edf8576b8eb306073) | 79/79/0/0 · 130 cases/126/0/0 | 79/79/0/0 · 130/126/0/0 | RE-VALIDATED, IDENTICAL 205 |

Result: **12/12 reproduce OY's tallies exactly** on the
landed tree, through the repaired resolution path. Every
landed in-tree sha256 above also equals the Phase 1
landing hash for that file (RESULTS-PC-P1 table) — the
sources gated here are byte-identical to the sources
Phase 1 landed. No differences to report.

## Job 2 — the two transcribed fixes

Provenance: OC's edits for both records were written then
reverted in OC Phase 1 (RESULTS-OC-P1A: "PULLED records
carry no source change"); no fixed file survives on any
branch. The transcriptions are RESULTS-OC-P1A's rows
(NX R4 F1 for 0x081cc2ac, NX R1 F7 for 0x081df6e0) plus
the byte-verified register state at each exit, re-derived
here from the stock disassembly (oc-p1a
`decomp/cwork/oc/p1a/dis1.txt` for 0x081df6e0; fresh
capstone disassembly of the stock image for 0x081cc2ac,
pool word at 0x081cc340 = 0x06000CEB verified) — the same
discipline OY-A used to re-apply the sibling 0x081d014c
fix from OC-P1A's transcription. Both fixes were applied
in pc-wt, gated under the formed model on the production
daemon, and disposed of per the landing rule.

### 0x081df6e0 — GATED CLEAN, LANDED

Fix: in-range exit tail-calls 0x081df604 (a0, a1, a2, a0);
out-of-range exit, after the 0x08309e10 report call,
tail-calls handler 0x08267e20 (0x06011F28+0x40,
0x06011F28, 0xFD, a0). C twin restored at its standing
path `src/app/081d/app_fn_081df6e0.c` from git history
(IJ2 text) with the fix applied — OC's own landing
discipline for history-only twins; Rust port mirrored.

Gate (`p23/gate2.json`): **IDENTICAL, comparable 234
(a 104/104, b 130/130), divergent 0, joint_fail 0.**
(OY's standing-twin run: comparable 233, joint_fail
233/233 — the fixed run has one more comparable corpus-a
case, 104 vs 103, and passes all of them.)

Landed as its own commit **b7005c4bc** on pc-landing,
pushed fast-forward to origin/main
(1a20b1fce..b7005c4bc). Content-verified after push:
`git show origin/main:<path>` sha256 equals the gated
files — C `src/app/081d/app_fn_081df6e0.c`
3f9595177b52305a99d244ff0d7ace866a73e6aac5d74597f1763a17658f1dda,
Rust `src/rust/range_check_or_report__081df6e0.rs`
660a911145eebd7879cd61fa91d5bb2b67118649b3443722fd820f384293c129
(2/2 EQUAL). Triple-source reading: the gate adjudicated
both the C twin and the Rust port against stock asm;
0 divergent / 0 joint_fail is the combined reading, so
the record joins the re-validated set as its 13th member.

### 0x081cc2ac — GATE NOT IDENTICAL-CLEAN, NOT LANDED (finding)

Fix as transcribed: eight dropped tail calls restored
(classes 1→0x081cb510, 2→0x081cb310 with r1=1,
3→0x081cb558, 5→0x081cb3e8 call then tail 0x081cbca4,
6→0x081cb5b0, 7→0x081cb598, 8→0x081cb580, and the >8 path
→ handler 0x08267e20 (0x06000CEB+0x3A, 0x06000CEB, 0x9A,
r3=table 0x0830C24C)), C twin first, Rust mirrored.
Gated files (reverted after the gate; hashes of the
gated texts): C a586206aa5255e7f93867f6cd5d8833ad1a316f5d5696782e975ca7d703edfb2,
Rust fb3ee77bd1514e5b3aa8cd1e7c9cf3050fbe877e022917d7744285fd554458b3.

Gate, run twice with identical results (`p23/gate2.json`,
`p23/gate2b-cc2ac.json`): headline IDENTICAL, comparable
235 (a 107 cases/105 comparable, b 130/130), **divergent
0, joint_fail 1 (corpus a)**. The landing rule for this
phase requires IDENTICAL with 0 divergent AND 0
joint_fail on the newly-comparable cases; joint_fail 1
fails it. Per the rule the application was reverted
(`git checkout` of both files; working tree verified
clean of the record) and **nothing was landed for
0x081cc2ac**. This is a finding for the coordinator: the
fix is divergent-clean on all 235 comparable cases and
convicts nothing, but one corpus-a case joint-fails in
both legs under the formed model with the fix applied —
its nature (candidate-shared fault vs a case the model
still cannot form) is not adjudicated by the fn_diff
headline and was not investigated further in this phase,
per the no-re-fix rule. Standing twins remain convicted
233/233 (OY §1) and the record stays unfixed on main.

## Standings under the maintainer's automatic-inclusion rule (2026-12-31 23:38)

Every record that re-validated / gated clean above is
thoroughly tested and validated on the emulator at
NX standard with the triple-source reading, and is
thereby in the next custom build's population:

- The 12 Job 1 records: 0x081d014c, 0x082aeb40,
  0x0823ca1c, 0x0825d514, 0x0823cce8, 0x082827a8
  (validated-with-residue, residue named above),
  0x082d901c, 0x082deafc, 0x082dec90, 0x0833b188,
  0x08309870, 0x08294340.
- Plus 0x081df6e0, gated clean and landed on main in
  this phase (commit b7005c4bc).
- NOT in the population: 0x081cc2ac — gate not clean
  (joint_fail 1), fix not landed, standing twins still
  convicted.

This report is committed on pc-landing and pushed to
origin/main (Job 2 pushed, so the report follows it
there).

Token-savers: rtk 21 calls, ctx 0 calls
