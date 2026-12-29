# RESULTS-MT3 — Programme MT Stage 1, batch 1 (Task MT-B): recipe re-gate of the 21 contained-entry z-fits + one special case

Date: 2026-12-29. Tree: worktree mt-wt at origin/main
7a6f13b21 (MT-C's landing; the z recipe is frozen there:
per-record config "gcc13@-Oz" = rustc opt-level=z +
-enable-machine-outliner=never in both compile paths).
Method: every record gated fresh at gcc13@-Os (baseline) and
at gcc13@-Oz (candidate) through the chain driver
(fw_opt_driver_rs.py via cwork/mt/mt_gate.py; artefacts in
cwork/mt/gates-mtb/). Exact hold required under the standing
relaxed keep rule: comparable ≥ baseline, 0 failures, full
block coverage, tier ≥ baseline. Candidate cand_text sanity:
must equal the sweep's S_z (MT-A sweep.json; MT-C sweep2.json
for 0x81d8d58). No source edits; the only change is the
per-record build config. Daemon: the in-tree mt-wt build
admitted by MT-A (md5 f62b722dba3ab5d5d9d03ad54ac30843); the
iv4-wt daemon was never pinned; no AE2RUN_HOST_OFF
adjudication; no Python adjudication.

## 1. Per-record gates

All 22 records: baseline and candidate cand_text reproduce
the sweep figures exactly (S_s and S_z, 22/22 both legs).

| addr | baseline s: verdict comp/fail blocks cand | candidate z: verdict comp/fail blocks cand | S_s→S_z vs G' | keep |
|---|---|---|---|---|
| 0x081d7228 | C-semantic 35/0 3/3 46 B | C-semantic 35/0 3/3 44 B | 46→44 / 44 | yes |
| 0x081e61a8 | C-semantic 104/0 4/4 74 B | C-semantic 104/0 4/4 68 B | 74→68 / 72 | yes |
| 0x081f2210 | C-semantic 79/0 7/7 78 B | C-semantic 79/0 7/7 76 B | 78→76 / 76 | yes |
| 0x082596a4 | C-semantic 89/0 6/6 94 B | C-semantic 89/0 6/6 88 B | 94→88 / 92 | yes |
| 0x082a32d0 | C-semantic 28/0 3/3 86 B | C-semantic 28/0 3/3 84 B | 86→84 / 84 | yes |
| 0x082b17f0 | C-semantic 35/0 1/1 50 B | C-semantic 35/0 1/1 48 B | 50→48 / 48 | yes |
| 0x082cacec | C-semantic 79/0 9/9 94 B | C-semantic 79/0 9/9 88 B | 94→88 / 92 | yes |
| 0x082d591c | C-semantic 35/0 3/3 70 B | C-semantic 35/0 3/3 68 B | 70→68 / 68 | yes |
| 0x0833fa28 | C-semantic 35/0 3/3 58 B | C-semantic 35/0 3/3 52 B | 58→52 / 56 | yes |
| 0x0835ead4 | C-semantic 103/0 8/8 74 B | C-semantic 103/0 8/8 68 B | 74→68 / 72 | yes |
| 0x0820fc80 | C-semantic 12/0 5/5 84 B | C-semantic 12/0 5/5 80 B | 84→80 / 80 | yes |
| 0x082b109c | C-semantic 79/0 7/7 104 B | C-semantic 79/0 7/7 96 B | 104→96 / 100 | yes |
| 0x08248088 | C-semantic 103/0 4/4 86 B | C-semantic 103/0 4/4 80 B | 86→80 / 80 | yes |
| 0x08294ecc | C-semantic 104/0 4/4 62 B | C-semantic 104/0 4/4 56 B | 62→56 / 56 | yes |
| 0x081cf78c | C-semantic 29/0 1/1 92 B | C-semantic 29/0 1/1 84 B | 92→84 / 84 | yes |
| 0x08210a60 | C-semantic 113/0 6/6 98 B | C-semantic 113/0 6/6 88 B | 98→88 / 88 | yes |
| 0x0823cce8 | C-semantic 114/0 8/8 168 B | C-semantic 114/0 8/8 152 B | 168→152 / 156 | yes |
| 0x082d17e0 | C-semantic 103/0 7/7 150 B | C-semantic 103/0 7/7 132 B | 150→132 / 136 | yes |
| 0x083484c0 | C-semantic 125/0 9/9 134 B | C-semantic 125/0 9/9 116 B | 134→116 / 116 | yes |
| 0x082c2154 | C-semantic 98/0 17/17 224 B | C-semantic 98/0 17/17 204 B | 224→204 / 204 | yes |
| 0x081d8d58 | C-semantic 103/0 4/4 132 B | **FAIL 0/0 0/4 124 B** | 132→124 / 128 | **no** |
| 0x08339684 | C-semantic 45/0 33/33 370 B | C-semantic 45/0 33/33 244 B | 370→244 / 280 | gate yes; boot no (§3) |

20 of the 21 fits hold exactly at z and enter the payload.
The payload is decomp/cwork/adjudication-mt1.json (20 rows;
per row the full restated proof, source unchanged, plus
"probe_semantic_build": "gcc13@-Oz").

## 2. The one gate failure: 0x081d8d58 (MT-C's outliner recovery)

Baseline at -Os holds (C-semantic 103/0, blocks 4/4, 132 B).
The z candidate faults in the gate harness: verdict FAIL,
comparable 0, blocks 0/4, cand_text 124 B (the sweep2 figure,
so the gate and the sweep compiled the same artefact);
fail_detail: "candidate did not return at cap 300000 where
the original completed (103 case(s); first: case all-zero:
fault: Invalid instruction (UC_ERR_INSN_INVALID))". The
record fails the keep rule (candidate not C-semantic,
comparable 0 < 103), keeps its old config and standing, and
is excluded from the payload. No source edit was attempted
(out of scope). Named for a later look: the z codegen of
this one port executes an invalid instruction on the
all-zero case where the s codegen completes; this is a
candidate-side z defect, not a divergence in the port's
semantics as gated at -Os, and nothing was installed from it.

## 3. Special case 0x08339684: gate passes, build places, singleton boot does not clear it

Gate: holds exactly at z (C-semantic 45/0, blocks 33/33,
370→244 B; G' 280 to the contained census entry 0x0833979c,
the TBB case body). Verification builds:

- Batch build (all 21 payload rows applied): the build
  PLACED it by the normal route — at 244 B its span no
  longer contains the victim, so no recovery route was
  needed and the standing placement block (which guards the
  recovery routes, Task MS-F) was never consulted. Placed
  144 / refused 336 / truncated 17, segment sha256
  048db6b2538d2a4d0095e353f7ff60ae9fa3aebf6a5ad117849eb7e92a7ee9f1,
  confinement PASS (report: cwork/mt/on-build-mtb.json).
- Singleton build (base placed set + only this record):
  124 placed, segment sha256
  9c9a97eb299a675871f87ab191145333bc6aba9237441779bda71e940950797a,
  confinement PASS (report:
  cwork/mt/on-build-mtb-singleton.json).

Singleton boot (MS boot pattern, ms_boot.py, package sha256
8c8d7d6003bd1e2b790b9f64501283efc0908755e3bbed54d29ed81fd637ce10;
artefacts in the task scratch, boot.json retained), against
a same-day control boot of the base placed set (segment
8e981268…, package sha256
ce0d95f9349c4ef3ed2f186e0a0b6fa2968689864b018f9f46e14977ef9588fa).
Both boots are deterministic (two runs each, identical):

| | stock (recorded) | control (base 123) | singleton (+0x08339684) |
|---|---|---|---|
| stop reason | budget | budget | budget |
| cycles | 50,000,001 | 50,000,002 | 50,000,000 |
| instructions | 24,002,595 | 24,002,669 | 24,002,581 |
| end PC | 0x4000920 | 0x4000920 | **0x4000924** |
| fault events | one: cycle 6,938,006 BusFault read 0x1c20b608 at 0x081e50d2 | one: cycle 6,938,000, same event | one: cycle 6,938,000, same event |

The sole fault event is stock's own in all three. But the
singleton's end PC is 0x4000924, not stock's 0x4000920, and
its instruction total is −88 against the same-day control
(−14 against the recorded stock figure). The delta is real,
not noise: segment diff singleton-vs-control is confined to
242 bytes inside the record's own 244 B placed span, both
boots are run-to-run deterministic, and breakpoint probes
show neither the entry 0x08339684 nor the contained entry
0x0833979c is ever fetched during boot in either build — so
the placed bytes perturb boot execution through a mid-span
path (the span's TBB case bodies are reachable without
touching either census entry point), the same mechanism
class that convicted this record under Task LO. The
specified singleton proof (end PC == stock's; instruction
total identical-or-explained) is therefore NOT met: the
end-PC leg fails outright and the instruction delta is
attributable to the placement through that uncharacterised
mid-span path. Fail-closed: 0x08339684 is excluded from the
payload, its ledger row and standing placement refusal are
untouched, and no placement_note is issued. It counts as
gated-clean at z and build-placed, but not boot-proven; it
stays refused.

## 4. Verification of the final payload (20 rows)

Applied to a scratch copy state of mt-wt's ledger (script:
record-diff vs the pre-apply ledger is exactly the 20
payload rows, c_conversion only), then reverted — the
coordinator integrates on the real ledger.

- ON build (build_segment.py --model 865 --baseline custom
  --rust-ports): **143 placed (17 truncated) / 337 refused**;
  placed delta vs the base 123 is exactly the 20 payload
  rows, nothing lost; segment sha256
  e1b5a183e97ab751933d2973c502e13e510ba6b3d5f92bc872a78119eee5028e;
  confinement PASS (report: cwork/mt/on-build-mtb-final.json).
- OFF build (--baseline custom, no --rust-ports): segment
  sha256
  3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148
  reproduced exactly, confinement PASS.
- Ledger in mt-wt reverted after verification (git-clean).

The batch boot leg runs after coordinator integration
(standing programme order); it is not part of this task.

## §gates

- (a) All counts re-derived from this run's own artefacts:
  gates-mtb/*.json (44 chain-driver gates), on-build-mtb.json
  (21-row batch build), on-build-mtb-singleton.json,
  on-build-mtb-final.json (20-row payload build), boot.json
  artefacts for the singleton and control boots.
- (b) Keep rule applied per record with fresh figures on
  both legs: 20/21 fits hold exactly (comparable equal,
  0 failures, full coverage, C-semantic both legs); the one
  failure (0x081d8d58, §2) is named with its fail_detail and
  excluded. Sweep sanity: gate cand_text equals the sweep
  S_s/S_z on all 44 legs.
- (c) Payload discipline: 20 rows, record-diff on apply is
  exactly those rows and c_conversion only; every payload
  record appears in the final verification build's placed
  set (delta check exact, nothing lost).
- (d) Neutrality: OFF segment sha256 3996c307… reproduced
  with the payload applied; base ON state (123/357,
  8e981268…) reproduced as the boot control build.
- (e) 0x08339684 handled fail-closed: gate-clean and
  build-placed, but the singleton boot proof's end-PC leg
  failed (0x4000924 vs stock 0x4000920) with a deterministic,
  placement-attributable instruction delta (−88 vs the
  same-day control); excluded from the payload, standing
  placement refusal untouched (§3).
- (f) Name scrub: RESULTS-MT3.md, adjudication-mt1.json and
  the gates-mtb artefacts grepped against the pattern in
  ~/workspace/.scrub-name: 0 hits.
- (g) No source edited, no ledger change landed (mt-wt
  ledger git-clean), no config changed outside the payload
  rows' probe_semantic_build, nothing published as a
  package, nothing flashed. Behaviour-changing fixes: none
  found, none installed; 0x081d8d58's z-side invalid
  instruction is recorded in §2 as a named candidate-side
  defect for a later task, not a fix installed here.
