# RESULTS — Task NK: upstream sync, tree reconciliation, CI witness fix

Maintainer instruction (2026-12-29 20:54): "First merge upstream,
reconcile the tree and fix ci so the rust stuff builds" — the
precondition set before flashing .CUSTOM v5. No new package built,
nothing flashed, the committed v5 package and manifest untouched.

## 1. Upstream sync (v2.5.2 + v2.5.3)

Upstream HAD advanced: head 19f50f03a9f0cb7b366fd94f0cae2b06f573139f
(tags v2.5.2, v2.5.3) vs last integrated 14fc7776. Delta: 19 commits,
40 files, +376/−99, NO firmware packages (public/firmware/ untouched,
nothing to byte-verify, no ULTRA ports). Merged clean (zero
conflicts) as a36692a1 on branch sync-v253; catalogue §21 appended
(37a76fb8); reuse review in the goal hidden_files
(reuse-review-2026-12-29-v253.md). Fork-feature unions verified in
the merged tree: de.ts keeps the fork's 10 German lab.* keys;
models.ts keeps the manifest-driven custom-build wiring; yfy.ts
carries both sides; race.ts/fota.ts/firmwareVerify.ts/
customFirmware.ts have ZERO diff vs the fork parent. Upstream's
field finding that buds drop the link ~1 s after Hey Siri is
switched on (HEY_SIRI_DROPS = {S705, S865}) is catalogued NOTED for
the double-connection track (settings-triggered, distinct shape).

Tests on the merged tree: 202 files — 192 passed, 9 skipped, 1
failed; tests 3,496 passed, 34 skipped, 1 failed. The one failure
is src/lib/race.test.ts "ignores late diagnostic replies during a
subsequent user dump". Solo re-run with a 60 s timeout fails it
identically, and the pre-merge fork head 43bac2b90 fails it
identically as a control (the merge changed race.ts/race.test.ts
by 0 lines): PRE-EXISTING on main, NOT merge-caused. Reported as
such; not fixed here (outside this task).

## 2. Placed-source drift audit (exhaustive)

Method: for all 150 records in the v5 manifest's rustPorts set
(149 placed + 1 contained alternate 0x08294ecc), byte-compared each
record's Rust source at JV2 commit 743bb2bd0 vs the tree. Result:
exactly ONE drifted placed source — 0x08210a60
(decomp/src/rust/find_table_entry__08210a60.rs), changed by NB-S3
commit c6d7dcea1. The diff is a pure optimisation (four probes
unrolled to the C's sequential-probe shape), NOT a demonstrated-bug
fix, so the Step-3 exception did not trigger. NB-S3's other two
keeps (0x0820f2dc, 0x082e28c4) are not placed records. The audit
was re-run against the final origin/main before push: still
exactly one drift (0x08210a60).

## 3. Reconciliation

Commit 1b74c80b4 reverts find_table_entry__08210a60.rs to its JV2
(shipped) blob; RESULTS-NBS3.md §6 records the keep as
measured-but-unshipped (RS 5,273 → 2,944, ratio 2.0226 → 1.1293,
exact-hold, LZ IDENTICAL), riding the next package build (JV3)
with a republish decision. The measurement record is not deleted;
no other source was touched by this step.

## 4. Witness diagnosis and fix

First witness run after the revert still failed — at the segment
LINK, not a hash compare: "multiple definition of
aws_mce_partner_state_query__08295d64" plus a residue overlap.
Evidence chain: the build's Rust candidates are the ledger rows
whose c_conversion.source ends in .rs (build_segment.py). JV2's
ledger had 480; the current ledger has 564+. 84 rows were added as
.rs-sourced after JV2 (81 NC audio ports + NE's 3 keeps), zero
JV2-era rows removed. Three independent post-JV2 drift classes
therefore break a live-tree rebuild of the v5 generation:
(a) the placed-source keep (reverted, §3); (b) 84 new Rust
candidates the generation never contained — one of them,
0x08295d64, has its C twin inside a shared cluster file, so its
span is promoted twice and the link breaks outright; (c) new C
promotions since JV2 (headline 7,330 → 7,338+) whose compiled C
replaces stock bytes the shipped segment carries. Reverting (b)
and (c) would un-land the conversion programme's work — the
maintainer's lead front — so the reconciliation is at the witness,
not the programme:

Commit c4c2dfae6 pins the generation. In --check mode, a
Rust-bearing generation's segment build now runs against the
generation's own decomp tree, extracted from the recorded commit
(GENERATION_TREES in scripts/build_custom_firmware.py: 865 →
743bb2bd00ddf6de4e82c37adcdae032aed93e55, JV2's publish commit);
packaging and audits stay in the current builder — the combination
Task NA proved reproduces the v5 package byte-exact. pages.yml:
the witness job now checks out full history (fetch-depth: 0) so
the pinned commit exists in CI. The live tree keeps moving; the
next package build (JV3) records its own generation commit the
same way. Side effect, by design: concurrent ledger landings
(e.g. NC3-5550's 0x082d5550 port, which took the live .rs count to
565 while this task ran) can no longer break the v5 witness.

## 5. Local proof

- scripts/ci/build-custom-firmware.sh (the committed witness):
  exit 0 — "check OK: rebuild matches the committed packages +
  manifest". All three packages reproduced; S865 sha256
  2bf34988bfe18fe7eb3493b12a6f743690f71e137e62f1e88da06ed856df46ee.
- Generation-pin tests (src/lib/customFirmware.test.ts): 7/7.
- Emulator smoke flash (emulator/customFirmware.test.ts): 3/3 —
  S865 reboots into V310.1.865.10.CUSTOM.v5, S705 into
  V310.1.705.59.CUSTOM.v3, S605 into V310.1.605.27.CUSTOM.v2.

## 6. CI read-back

(appended after the push lands — see the follow-up commit)

CI run 52611390423 (head 2fd83b302 — the first completed run whose
tree contains this task's head f7d7d7e6f; the run for f7d7d7e6f
itself, 52610840633, was cancelled by the workflow's concurrency
group when the next programme landing pushed): run conclusion
SUCCESS. Jobs: Verify source firmware build — success; Verify
custom firmware packages (rebuild witness) — success, with the log
line, verbatim: "check OK: rebuild matches the committed packages
+ manifest" (2026-12-29T20:56:24Z), followed by "Custom firmware
rebuild matches the committed packages + manifest."; Build Studio
site — success; Deploy to GitHub Pages — success. Browser shards
3/4 and 4/4 failed; those jobs are witness-only by design (MY's
wiring: continue-on-error, deploy gates on the build job), and the
run still concluded success. v5's provenance is clean end-to-end
again: the committed package is reproducible from its recorded
generation in CI.
