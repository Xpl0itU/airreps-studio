# STATE-PC — Phase 1 landing (worker, branch pc-landing)

Status: COMPLETE. All Phase 1 commits pushed fast-forward to
origin/main; final main head at push-verification time:
522143f77 (pc-landing == origin/main). A closing commit
(report push-section + this state file) follows on pc-landing
via the same FF route.

Delivered (full detail: RESULTS-PC-P1.md in this directory):
- Job 1: fix sources landed + sha256-verified for
  0x081d014c, 0x082aeb40, 0x0823ca1c, 0x0825d514, 0x082827a8,
  0x082d901c, 0x082deafc, 0x082dec90, 0x0833b188, 0x08309870,
  0x08294340 (landed — main did NOT already carry OI sources),
  0x0821283c, 0x0825644c, 0x082b3e56, 0x082d49f8, plus the
  Phase 4 addendum 0x0825e02c, 0x0828be94 (residue named),
  0x0828d7dc, 0x0828f5a4; OY tooling (oy_fndiff, handler_probe,
  ram_model, ram_gate) landed byte-identical.
- Not landed (named gaps): 0x0823cce8 (no OC fix exists —
  OC pulled it unedited), 0x0828f5bc (real defect, no fix
  exists), 0x0822f0e0 (no sources exist).
- Job 2: fn_diff_test.py resolution repaired (named-clean
  in-tree → git history → cache last). Proof: 0x082aeb40
  re-resolves to src/app/082a/index_code_table_write.c
  (e4b2ef17…), formed-model IDENTICAL 210/210 reproduced;
  6 controls verdicts+tallies unchanged (ALL MATCH).
  Artefacts: controls-baseline.json, controls-repaired.json,
  082aeb40-repaired.json, 082aeb40-proto.json, before/after
  hash lists — all in this directory.
- Job 3: push FF f17cbfc17..522143f77; content verification
  sample 28/28 EQUAL.

Cold restart: nothing pending in Phase 1. Phases 2–3 run on
the landed oy tooling in decomp/cwork/oy/.

# STATE-PC — Phases 2+3 (worker, branch pc-landing)

Status: COMPLETE. Full detail: RESULTS-PC-P23.md in this
directory; gate artefacts in p23/.

- Job 1: 12/12 OY records re-validated on the landed tree
  through the repaired resolution, production Blood daemon
  pin md5 3244bc5e4d067de62ddc5fd1552c4347 — every tally
  reproduces OY exactly (formed: 081d014c 97, 082aeb40 210;
  RAM: 0823ca1c 234, 0825d514 233, 0823cce8 237 with the
  same 1 corpus-a joint_fail, 082827a8 20 comparable
  residue standing, 082d901c 92, 082deafc 84, 082dec90 84,
  0833b188 97, 08309870 97, 08294340 205; all divergent 0).
- Job 2: 0x081df6e0 gated IDENTICAL 234, 0/0 — LANDED as
  commit b7005c4bc, pushed FF to origin/main, content
  verified 2/2 EQUAL. 0x081cc2ac gated twice: IDENTICAL
  headline, comparable 235, divergent 0, joint_fail 1
  (corpus a) — fails the landing rule; fix reverted,
  nothing landed, reported as a finding in RESULTS-PC-P23.
- Standings: the 12 + 0x081df6e0 are in the next custom
  build's population under the maintainer's 2026-12-31
  automatic-inclusion rule; 0x081cc2ac is not.

Cold restart: nothing pending in Phases 2+3. Open item for
the coordinator: the 0x081cc2ac joint_fail-1 case.

# STATE-PC — Phase 5 + final report (worker, branch pc-landing)

Status: COMPLETE. Task PC is complete. Full detail:
RESULTS-PC.md in this directory.

- Job 1: payload decomp/cwork/adjudication-pc.json, 13
  rows (12 Phase 2 + 0x081df6e0), OF form, committed
  60f800dd9, pushed FF to origin/main.
- Job 2: ledger integration committed 913809abb, pushed
  FF. Guards pass (no dissolved, no STAY-over-C).
  Record-diff = exactly the 13 payload rows,
  c_conversion only; 11,650 records unchanged in count.
  Confinement: confinement_pass true, 8,012 inside /
  0 outside, segment sha 3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148.
  Verified by content via git show origin/main:
  decomp/ledger.json (13/13 rows, count unchanged).
- Job 3: RESULTS-PC.md assembled from P1/P23/P4 shards
  + the integration record; committed and pushed with
  this state update.

Cold restart: nothing pending in Task PC. Open items for
the coordinator: 0x081cc2ac joint_fail-1 case
unadjudicated; span-correct packaged leg owed for the
10 Phase 4 artefact records; 0x0828f5bc has no fix.
