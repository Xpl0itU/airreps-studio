# STATE-PR — best-custom-firmware campaign (Task PR)

Cold-restart state. Updated 2027-01-01 (Phase 0). Coordinator generations:
read this file first, then the latest RESULTS-PR-*.md.

## Charter
Maintainer directive 2027-01-01 14:15: build the best custom firmware,
full creative liberty, prove it works, more Rust ports. Standing gates
unchanged; flash remains the maintainer's separate per-step call;
nothing in this campaign flashes anything.

## Trees / branches
- Campaign branch: `pr-campaign` (worktree ~/workspace/airreps/pr-wt),
  off origin/main 193fe2378. Carries: RESULTS-PR-P0A, RESULTS-PR-P0B,
  ws1-tranche1.csv, the PH guard fix (cherry-pick 33799fb2a of
  pr-guardfix 9473a938e).
- Guard-fix port branch: `pr-guardfix` @ 9473a938e (local only) —
  build_segment.py blob byte-identical to oz-v8's fixed file.
- Build line: `oz-v8` @ 737290b66 (pushed) — v8 candidate + B2S state.
- `oz-expansion` @ 2602b75e3 (pushed) — OZ Phase 0–2 + P3-INC state.
- origin/main @ 193fe2378 — guard NOT fixed there (P0-A verified).

## Precondition (PQ daemon revert) — FAILED at PQ W1, gating FROZEN
PQ worker shard (pq-wt decomp/cwork/pq/W1-REVERT-PROOFS.md; RESULTS-PQ.md
not yet landed): fresh Rust ae2run build (x86-64-v2, md5 c5e6a0ff…)
built PASS, then gv_admit REJECTED it: parity mismatch at 0x081cb500 —
repaired Python mirror verdict FAIL (case 1: r0 differs) vs Rust build
PASS. Resolver NOT edited; production still serves the outgoing daemon
(default flavour unchanged). Control + shadow legs not run (stop rule).
=> PR runs NO gate verdicts until PQ lands a Rust daemon that passes
fresh admission and the resolver flip is recorded. All OZ verdicts on
file were produced on the outgoing daemon (pin md5 3244bc5e…) and must
be named as such in any population claim.

## Ground truth (re-derived Phase 0, origin/main ledger @ 193fe2378)
- Ledger rows 11,650; active census 11,228; dissolved 422.
- In C: 7,441 (C-semantic 7,424 + C-byte 17). Asm-only: 3,782.
  Out-of-census C-semantic: 5 (counted outside the 7,441).
- Rust pool: 666 (OX: 665 ledger .rs rows + 0x081e672c). C-only
  frontier: 6,775.
- Snapshot-6 (588 comparable): C 0.55323 → 0.29295 s est; Rust
  0.27543 → 0.08059 s est (executed insns, 208 MHz, CPI 1.0,
  lower-bound). Raw-CSV digit-row sums reproduce the after figures
  exactly (60,933,783 / 16,763,016 insns).

## OZ inheritance (the campaign resumes here, does not redo)
- v7 (JV4): 170 placed, unpublished, superseded (PH 3 entry
  corruptions; PC 4 pre-fix forms + 0x0828f5bc, since fixed on main).
- v8 (OZ B2, branch oz-v8): package V310.1.865.10.CUSTOM.v8,
  sha256 db039284…, 1,639,680 B; segment 0c9f3406…, 1,774,568 B;
  placed 401/666 (124 in-span entries + 277 relocated); confinement
  PASS (53,419 B inside / 0 outside); NR fix carried (702 B divergent,
  sole deliberate divergence); PH audit Class-1 = 0 (P0-A re-verified).
  NOT accepted: B3 acceptance suite never ran.
- B2R corollary: build blobs ≠ gate blobs for the rs=json class
  (gate compile NY sysroot vs build compile JV4 sysroot).
- B2S (INCOMPLETE at quiesce — §§3, 5 unwritten): exhaustive bytecheck
  (relocated w/ account 232: 199 identical / 33 differing; in-span 114:
  103 identical / 11 differing, of which 2 have NO packaged Rust bytes
  — 0x0828bc80, 0x08294ecc, population label corrected in B2S §5 draft);
  build-form re-gate on segment-extracted bytes: 33 relocated PASS
  (corollary closed for them), 9 in-span FAIL → OUT (0x0828b2fc,
  0x0828ca60, 0x08294d14, 0x082abf16, 0x082ddb98, 0x0833d9ee,
  0x083555cc, 0x0835e978, 0x08364062). Named refusals adjudicated OUT:
  0x0833fa28 (VFP link), 0x0827cbd8 (cluster-span thunk). Owed: §3
  190-record recovery (caves from 0x0837B3E8, sizes = gate cand bytes),
  §5 rebuild with the 9 out + population restated (401 − 9 − 2 relabel
  = 390 pre-recovery), then B3 acceptance.
- PB modules (teardown_log, aacp_caps) still unplaced (PB §6 owed).

## WS1
- Tranche 1 worklist landed (P0-B): 52 records (22 audio C-only,
  13,178 B total; + 30 non-audio tail-clean, 50,638 B). CSV:
  decomp/cwork/pr/ws1-tranche1.csv. Porting starts when gating
  unfreezes. 56 C-only records fail size-sanity (ledger span >
  gap-to-next) — ledger-hygiene follow-up, excluded from tranches.

## Next steps (in order)
1. PQ resolves the Rust-daemon admission failure (its task; PR waits).
2. On PQ pass: re-base check — spot re-gate a sample of OZ build-form
   verdicts on the Rust daemon before trusting the v8 population.
3. WS2: finish B2S §3 (190 recovery, build-form candidates from the
   start — gate the JV4-sysroot form, not the NY form) + §5 rebuild;
   unify the gate/build compile form so the corollary cannot recur.
4. WS2: B3 full acceptance on the rebuilt candidate (OV leg list).
5. WS1: port tranche 1 (audio 22 first), triple-source, NX gates.
6. WS2(c): place PB modules (slots + shipped-form hooks + re-proof).
7. WS3: Phase-2 tail-queue campaign (~2,078 records) as capacity allows.

Token-savers (Phase 0, coordinator + workers): rtk 27 calls, ctx 2 calls

---

# PHASE 1 STATE — PAUSED BY MAINTAINER ORDER 2027-01-01 20:41 CET

**CAMPAIGN PAUSED.** No new gate runs, tranches, or ae2run launches
until the maintainer lifts the pause (the tooling memory-optimisation
workstream's reported numbers are the lift condition). This section
is the cold-restart state for Phase 1. Coordinator: PR-P1 session
2027-01-01. Workers' own checkpoints live in oz-wt (branch oz-v8,
decomp/cwork/oz/p3b2s/RESULTS-P1-W*.md).

## Daemon (settled, do not re-derive)
- Production = Rust daemon, resolver default flipped on origin/main
  8ab23b485; binary decomp/tools/ae2run/target-v2/release/ae2run
  md5 32ef6f1f67b95a773cbee8759916a6a1; fresh admission PASS (parity
  8/8 incl. 0x081cb500, fail probe 36/0); control IDENTICAL; shadow
  vs the outgoing daemon (pin md5 3244bc5e…) 94/94 EQUAL. PQ's
  diagnosis: the old Rust runner was tail-blind, the mirror was
  right, the tail-exec repair is landed on main.
- W0 (commit 31d1eb429 on oz-v8): PQ's tail-exec source + resolver
  flip cherry-picked into oz-v8 (cf51fafcb + 79de54502, blob-
  identical to main 8ab23b485); in-worktree build reproduces the pin
  md5 exactly; resolver serves target-v2 with no env var; control
  0x0834615c IDENTICAL 97 in oz-wt. Guard blob: oz-v8
  build_segment.py = 6105afbb4…, a descendant of PT's landed fix
  3543eb2c…; PH union verified from code (W0 report §5).

## Step 1 — comparability ruling: **DISAGREE** (final, W1B
## checkpoint ef6db55d8 on oz-v8, RESULTS-P1-W1B.md)
- (a) 9/9 FAIL — AGREE, numbers identical per record.
- (b) 26 PASS / 7 FAIL — DISAGREE. The 7: 0x081cd37e, 0x081d4440,
  0x0825ef5c, 0x0826c8e8, 0x0828d694, 0x0828e328, 0x082de898.
  Adjudication: instrument-caused = NONE, daemon-caused = ALL 7
  (timing proof: all 7 re-runs executed post-fix; 0x081d4440 not
  env-affected at all; fixed-instrument re-runs 5/7 complete,
  number-identical FAILs; W2B census independently reproduced the
  divergent counts). Signature: candidate-leg fault/nonreturn
  (UC_ERR_EXCEPTION) against a passing C leg — the opposite
  signature to the NY_C_OPT artefact.
- (c) Pre-registered sample: 17 PASS / 13 FAIL vs outgoing 30/30
  PASS. Two of the 13 are timeout accounts, not adjudications
  (0x081cebb4 both legs at the 1,200 s cap; 0x08274d3c fn_diff at
  cap) — re-runs owed (R2).
- (d) Mode unchanged for 0x082d1942 only. 0x081f8d70 changed
  (coverage-partial → gate FAIL 87/94 blocks 9/16, fn_diff
  IDENTICAL→DIVERGENT 6); 0x082d0d90 changed (→ gate 0/87,
  DIVERGENT 90).
- CONSEQUENCE (ruling rule, applied): the OZ population verdicts
  do NOT stand as a class on the production daemon. No rebuild
  until R3: root-cause the candidate-leg fault class first, then
  the widened re-gate (all 33 set-(b) under the fixed instrument +
  the FULL 186 recovery population + set-(d); the (c) sample
  cannot clear the remaining 156). Owed re-runs: R1 0x0825ef5c
  (both legs timed out in rustfix) + 0x0828e328 (fn_diff leg
  killed rc −15; gate leg FAIL 0/103 stands); R2 the two set-(c)
  timeout records (exact commands in W1B §9). No admission
  refusal was ever hit during Step 1.

## Step 1 — comparability ruling: OPEN, leaning DISAGREE (superseded by the final ruling above)
OZ verdicts were all produced on the outgoing daemon (pin md5
3244bc5e…). Spot re-gate on the production Rust daemon, W1B worker,
oz-wt p3b2s/ accounts (regate-rust / rec190-rust):
- Set (a) 9 in-span build-form FAILs: **9/9 FAIL — AGREE.**
- Set (b) 33 relocated build-form PASSes: **26 PASS / 7 FAIL —
  DISAGREE** (checkpoint commit 8d0d6785d). CONFOUND, unresolved:
  W2B's instrument fix (below) landed mid-batch (bdcb04e42) between
  W1B's driver commit (ea1a4a7b1) and the a+b runs; the 7 may be
  instrument-caused, daemon-caused, or both. W1B was instructed
  (2027-01-01 ~19:42) to separate the two per record (original-leg
  env-affected? re-run pre/post-fix?) and re-run all 7 under the
  FIXED instrument on the Rust daemon before writing the ruling.
  That adjudication is MID-FLIGHT at the pause.
- Set (c) sample of the 186 recovery PASSes: pre-registered (seed
  20270101 over the sorted passer list, committed ea1a4a7b1 before
  any set-(c) gate); the batch (33 records incl. set (d)) was
  RUNNING at the pause (driver regate190_rust.py, accounts landing
  from ~17:36). Completion count at pause: NOT YET REPORTED.
- Set (d) 3 coverage-partial FAILs (0x081f8d70, 0x082d0d90,
  0x082d1942): in the same running batch; at least 0x081f8d70's
  rust accounts exist (rec190-rust-081f8d70.json, 17:40).
- RULING RULE (fixed in advance): sample agrees everywhere →
  population stands; ANY genuine disagreement → phase stops, no
  rebuild on a mixed population, report names the widened re-gate.
  The rebuild (Step 3) has NOT started and must not until the
  ruling is written.

## Step 2 — 0x0828f5bc instrument discrepancy: MECHANISM PROVEN,
## record NOT cleared
- Mechanism (W2, code-level; W2B controls): one fn_diff instrument;
  "cleanenv" = same file without the caller's recipe env.
  regate190.py:recipe_env() exports NY_C_OPT; cprobe.py compile_obj
  lets NY_C_OPT override EVERY C compile; fn_diff_test declares
  this record gcc13@-Os while its snapshot-6 C recipe is -O2 → the
  fn_diff C-reference leg compiled -O2 instead of -Os. The
  reference moved, not the record. All 17 B2S divergent cases were
  corpus-a C-leg artefacts (1 real all-one C fail at -O2 + 16
  absent-shadow cases).
- FIX LANDED (commit bdcb04e42 on oz-v8): oa_fn_diff.py pops
  NY_C_OPT/NY_C_EXTRA at startup; same pop in the blob_fn_diff
  derivative. Controls (abe170660): identity control clean
  post-fix even with NY_C_OPT=-O2 set; C-leg solo 95/95 post-fix
  with NY_C_OPT set; PRE-FIX Rust form (md5 7941ec10…) still
  DIVERGENT under the fixed instrument (fix is not a rubber stamp).
- RE-GATE RESIDUE (adjudication owed, W2C): gate leg 94/95 with a
  joint failure at 0x0828f620; fn_diff DIVERGENT with exactly 1
  remaining r-leg case. Record stays OUT until both are taken to
  ground truth and a confirmation re-run is fully clean.
- CENSUS (blast radius): 263 legs launched by W2B (p1w2b/census/,
  ~802 files at last check); completeness UNKNOWN at the pause —
  W2B was killed by a runtime restart drain at 19:40 (errored, not
  failed); continuation worker W2C was dispatched to finish the
  census + adjudicate the residue, and is itself now PAUSED with
  a checkpoint order. Census question: which records' original
  fn_diff legs were env-affected (declared recipe ≠ NY_C_OPT) and
  does any population verdict flip under the fixed instrument.
- Fixed Rust source of the record: md5 763cb2f0…, identical in
  oz-wt / ph-wt / origin/main; PH-gated IDENTICAL 237 standing.

## Step 3 — rebuild: NOT STARTED (blocked on the Step 1 ruling)
Inputs prepared in oz-wt decomp/cwork/oz/p3b2s/ (make_build_inputs.py
→ rescue-b2s.json + allowlist-b2s.json; p3b2/ext_build.py invocation
in RESULTS-OZ-P3B2S §5; pack_b2s.py, bindiff.py, run_ph_audit.py,
closing_check.py, update_population.py — all prepared, none run).
Pre-build population = 578 placed (401 + 186 recovery − 9 in-span),
± Step 1/2 outcomes (579 only if 0x0828f5bc clears; fewer if the
spot re-gate convicts). Guard precondition satisfied (see Daemon).

## Step 4 — acceptance: NOT STARTED; boot leg re-pinned + blocked
- PU Phase 1 re-pinned the boot leg: emulator boot mode maps the
  source-built boot region by default (hard exit if
  bootregion.bin missing; erased config only via explicit
  --erased-boot-region). Pinned stock endpoint: cycle 37,198,443,
  NVDM-scan assert crash {exc 6, addr 0xFFFFFFF1, pc 0x08267E62}.
  Old erased-era deltas (+74/+101 insns) SUPERSEDED, do not use.
  Old fault-PC discrepancy settled: transcription error; faulting
  instruction is 0x081E5A82 (RESULTS-PU-P1-W2.md §6, branch
  pu-tooling).
- v7 A/B and v8 do NOT meet the re-pinned profile (v7 diverges at
  cycle 27,825,526, unmapped read 0x142C0000; v8 faults at cycle
  6,929,369, transfer to 0x240) — UNADJUDICATED; PU Phase 2 owns
  model-gap vs candidate-defect. Step 4 boot leg = BLOCKED on PU
  P2, not failed. All other acceptance legs (presence, confinement,
  install-over, MagicPairing 93/93, NR image-level, span-correct
  packaged audio fn_diff, bindiff 0 unattributed, PH audit
  Class-1 = 0, all-model witness) run as chartered when Step 4
  starts; if PU P2 convicts candidate-side mechanisms, they become
  rebuild inputs (possible second rebuild).
- Admission note (PU): a gate hitting an admission REFUSAL gets a
  fresh admission re-run under the standing procedure, recorded —
  never treated as a verdict. Hostsig may predate PU's change.

## Step 5 — PB module placement: NOT STARTED
teardown_log + aacp_caps only (anc_delta stays retired per PD).
Per PB §6 (RESULTS-PB.md, pb-wt): slot allocation in the segment
layout (MagicPairing targets.json is the precedent), shipped-form
hook binding for the PA-2 call sites (several are cluster .S,
untouched by PB), then confinement + boot re-proof. Runs after
Step 4 acceptance, as its own mini-leg.

## Host rules in force at the pause (all briefs carry them)
- PSI supervisor v5: new long jobs ONLY under
  ~/workspace/tools/supervisor/batch-run (batch) or fg-run
  (priority); unlabelled = batch by default; frozen = PAUSED,
  never a stall, never respawn duplicates; 2–3 concurrent
  top-level batch drivers, ~3 GB budget.
- Naming (parent steering 2027-01-01 ~17:00): new text names the
  outgoing daemon descriptively + pin md5 only; no retired-line
  name, source-home path, or repo identifiers.
- Watchdog case 2027-01-01 ~19:15: the "silent worker" was a live
  throttled batch (driver state SN, accounts landing), NOT frozen,
  NOT wedged; recorded here so a successor does not re-litigate it.

## ADDENDUM (2027-01-01 ~20:46, W2C checkpoint b7f5b3b09 on oz-v8)
Supersedes the Step 2 census/residue unknowns above:
- Census: 268 of 287 unique runnable legs have final verdicts
  (scope correction: 299 enumerated = 287 unique + 11 duplicates +
  the cave-less control). Remaining: 19 legs, all named in
  RESULTS-P1-W2B.md §7 with the exact resume command
  (census_solo.py, no args, skips completed legs). By camp:
  rec190 184/188, regate_build 37/37, regate_build_rust 22/37,
  p3incb 25/25.
- **Census headline: 76 population-relevant verdict flips, ALL
  losing (IDENTICAL→DIVERGENT) under the fixed instrument**
  (pairs over the 268: 182 IDENTICAL→IDENTICAL, 76
  IDENTICAL→DIVERGENT, 10 DIVERGENT→DIVERGENT, 0
  DIVERGENT→IDENTICAL). Per-record adjudication of the 76 is NOT
  done — successor step 3, and it bears directly on the Step 1
  ruling (the 7 set-(b) disagreements may belong to this class).
  Full per-leg census table not yet generated (successor step 2;
  the counts are computed from the committed acc files).
- Control under the fixed instrument with recipe env present:
  0x0834615c IDENTICAL, comparable 97.
- **0x0828f5bc: adjudication COMPLETE — record stays OUT,
  population stays 578.** The residue is a remaining instrument
  artefact, proven: independent Unicorn ground truth (call model
  applied to both sides) shows the record fully equal; the
  production daemon's per-target callee-return model reaches the
  original side and the single-callsite C candidate but not the
  Rust candidate's split-callsite form (two callsites, a shape
  neither stock nor the C twin has). OUT per the no-special-casing
  rule until an instrument-side fix lands and both legs re-run
  fully clean (path in RESULTS-P1-W2B.md §8/§9). This closes
  Step 2's question with verdict (B)-equivalent for the record:
  the cleanenv clearing does not stand under the standard
  instrument, and the remaining divergence is instrument-side,
  not the record's.
- W1B's own pause checkpoint is still owed at this writing (its
  sets (c)/(d) + 7-record adjudication state); when it lands it
  will be RESULTS-P1-W1B.md on oz-v8.

## Resume order (when the maintainer lifts the pause)
1. W1B finishes the 7-record adjudication + sets (c)/(d); ruling
   written. If DISAGREE stands: widened re-gate as the ruling names.
2. W2C finishes the census + the 0x0828f5bc residue adjudication.
3. Step 3 rebuild at the ruled population (p3b2s inputs, cold).
4. Step 4 acceptance (boot leg only when PU P2 verdicts land).
5. Step 5 PB placement mini-leg.
6. RESULTS-PR-P1.md + this file updated; publish recommendation to
   the parent only on a full pass. Nothing published, nothing
   flashed — unchanged.

---

# PHASE 1 RESUMED — 2027-01-01 22:56 CET (maintainer's order)

Pause LIFTED. Production switched (Task PZ, RESULTS-PZ.md on
pz-land / origin/main): gate binary = round-2 optimised build,
md5 04d1e0385d22b83848f9284b2d49307e, resolver-served from the
main checkout's target-v2 pin, ADMITTED (parity 8/8, fail probe
36/0, hostsig 45258db9ba7a15ef), control IDENTICAL, cap N=2,
shrinker signal own-population-based. The PQ-era pin 32ef6f1f…
is superseded; oz-wt's in-worktree build is still that old pin —
no verdict may come from it (W3 brief enforces md5 checks).

Step 2 is CLOSED by the W2C addendum (b7f5b3b09): 0x0828f5bc
stays OUT (instrument-side mechanism proven by independent
Unicorn ground truth; joins only on a clean standard-instrument
PASS after an instrument-side fix — not chartered now).
Population pre-rebuild therefore excludes it (578 base, before
the widened re-gate restates it).

Resume order (fixed): R3 reproduction on the new binary (the 7
set-(b) + 11 set-(c) FAILs + R2 timeouts 0x081cebb4/0x08274d3c;
R1's owed legs are inside the 7) → R3 root-cause if it
reproduces → widened re-gate (all 33 set-(b) + full 186
recovery + set (d), production binary) → census remainder
(19 legs, RESULTS-P1-W2B.md §7) folded into the population
account → Step 3 rebuild (PU P2 bindings: 0x081CEE8C fit or
relocate; tail-call records never truncate-placed; both
classes audited over the whole population pre-build) →
Step 4 acceptance (boot leg re-pinned: stock endpoint cycle
37,198,443 assert; PU P2 convicted both v7/v8 faults
candidate-side, so the candidate must reach the stock
endpoint class) → Step 5 PB placement → RESULTS-PR-P1.md.

## RULING INPUT — PU Phase 2 (2027-01-01 ~23:43, RESULTS-PU-P2.md +
## RESULTS-PU-P2-W3.md, branch pu-tooling @ 26cf789d4)
Record 0x081cc2ac does NOT meet the landing standard and stays
OUT of the rebuild population. Formed re-gate under the item-3
declaration on the production binary (04d1e038…): headline
IDENTICAL by the divergent measure, comparable 233, divergent
0, joint_fail 233/233 — the standard requires 0. A 2×2 matrix
(production/outgoing binary × item-3/pre-change declaration,
all md5-verified) is field-identical in all four cells: PH's
earlier near-clean profile (235 comparable, 1 joint_fail) was
an artefact of the retired daemon port's tail abstraction and
reproduces on no Rust-daemon build. PU attribution: a shared
environment-model mismatch at the record's tail-call exits,
not a candidate divergence; the transcription is faithful and
divergent-clean on all 233 comparable cases; fn_diff leg
remains UNTESTABLE. Standing twins remain convicted 233/233 as
a gate fact. Routes that could still form it: the OA
relocation gate, or a formed-model repair of the tail-target
environment (PU future backlog, not chartered).
Population exclusions now standing: 0x0828f5bc (Step 2),
0x081cc2ac (this ruling).
Item 3 itself (B-immediate tail-exit callee declaration in
ft_formed.py) landed on origin/main @ 19162d99c, verdict-
neutral on its 15-record control — harness runs pick it up
on next pull; record which declaration each run used.

## R3 REPRODUCTION — DONE (W3, RESULTS-P1-W3.md on oz-v8 @ 6ef5cb833)
Fault class reproduces FULLY on the new production binary
(04d1e038…, admitted in oz-wt via the pin symlink; md5 verified
before/mid/after; control 0x0834615c IDENTICAL 97 joint 0).
18/18 adjudicated records still FAIL with numbers IDENTICAL to
the PQ-era run (all joint 0): set (b) 7/7, set (c) 11/11.
R1 DISCHARGED (0x0825ef5c both legs, 0x0828e328 fn_diff leg —
complete, still FAIL). R2 CLEARED: 0x081cebb4 and 0x08274d3c
PASS at outgoing numbers — their W1B FAILs were timeout
artefacts, never adjudications.
Signature families among the 18: nonreturn UC_ERR_EXCEPTION
(0x081d4440 div 124, 0x0825ef5c div 116); UC_ERR_INSN_INVALID
(0x0828d694 div 39, 0x0828e328 div 107); total gate-coverage
collapse 0/N (0x082603a0, 0x0822ba44, 0x08255fd8, 0x082d5f30
+ the INSN_INVALID pair); small divergences div 1–7
(0x081ce5f4, 0x082156e4, 0x081e7abc, 0x0826c8e8, 0x082a0d20,
0x081d5cf0, 0x08257b20, 0x081fea6c, 0x081cd37e).
NEXT: R3 root-cause (runner tail-exec seam is the named
suspect; W2C's split-callsite callee-return finding and PU
P2's tail-exit environment-model attribution are adjacent
evidence). No rebuild, no widened re-gate until it closes.

## CONTINUATION (2027-01-02, coordinator session e42e391c) — PZ2 landed, widened re-gate DONE

- PZ2 COMPLETE: cand_addr fix landed on origin/main @ a7a3c2fa5
  (daemon + client plumbing + Python mirror — PZ2 found the
  plumbing missing on main too: ft_formed had no CAND_ADDR,
  ae2run_formed.py no cand_addr parameter; both ported from
  oz-v8). Production pin = e906c9c621c55534af184225483eb8ea,
  admitted, control IDENTICAL, cap N=2. RESULTS-PZ2.md in
  decomp/cwork/pz2/ on origin/main.
- WIDENED RE-GATE on e906c9c6… (W5a oz-v8 @ 393dc2726,
  RESULTS-P1-W5A.md; W5b oz-v8 @ 32a260025, RESULTS-P1-W5B.md):
  - Set-(b) 33 relocated build-form: **33 PASS / 0 FAIL** (gate
    exact-hold, fn_diff IDENTICAL, joint 0). The 7 W1B FAILs all
    PASS; 26 standing PASSes unmoved. Post-fix comparable
    corrections: 0x0828d694 132→97, 0x0828e328 336→233,
    0x082de898 117→89.
  - Recovery 186: **186 PASS / 0 FAIL / 0 TIMEOUT.** No
    comparable corrections vs step-3 accounts in either
    direction.
  - Set-(d) 3: **0 PASS / 3 FAIL** — gate exact-hold only,
    fn_diff IDENTICAL joint 0 on all 3. Genuine coverage
    shortfalls (0x081f8d70 93/94 blocks 15/16; 0x082d0d90 86/87
    blocks 14/15; 0x082d1942 33/29 blocks 3/5). W1B's mode change
    does NOT reproduce on the fixed daemon. They were already
    OUT of the 578; no population change.
  - Census: **287/287 complete** (19 remainder legs run on
    e906c9c6…, 0 timeouts; 13 IDENTICAL / 6 DIVERGENT — the 6
    are regate_build_rust legs of records already OUT via the
    in-span FAIL set: 0x0828b2fc, 0x082abf16, 0x0833d9ee,
    0x083555cc, 0x0835e978, 0x08364062; recorded, not
    adjudicated — they do not touch the population).
  - Pin md5 verified before/mid/after by both workers; control
    IDENTICAL 97 both.
- POPULATION (pre-Step-3, subject to W6 + the Step 3 pre-build
  audits): **578 placed + 88 out = 666 stands** — every member
  of the 578 now holds a PASS on the fixed production binary
  (219 of them freshly re-gated: 33 + 186; the rest carry
  in-place verdicts the cand_addr bug never touched, per W4
  §6). 0x0828f5bc + 0x081cc2ac still OUT pending W6.
- W6 RE-CHECKS (oz-v8 @ a752058ad, RESULTS-P1-W6.md):
  0x0828f5bc CLEARS (gate exact-hold TRUE 95/95 blocks 12/12,
  fn_diff IDENTICAL 237 joint 0, cave 0x838fc08, production
  binary) — JOINS the population: **579 placed + 87 out**.
  0x081cc2ac: NO PU leg was relocated (artefact-proven: no
  CAND_ADDR anywhere in PU's tree/accounts; its formed path is
  single-address) — PU's OUT stands untouched, nothing re-run.
- STEP 3 BUILD (W7, oz-v8 @ cd056373e, RESULTS-P1-W7.md):
  guard union verified in the running code (blob 6105afbb4…).
  Audit (a): 9 members with unsuperseded census DIVERGENTs all
  re-gated PASS at build caves on e906c9c6…. Audit (b): 12
  oversize violators — 9 relocated + gate-cleared (incl.
  0x081CEE8C @ cave 0x83905f8, IDENTICAL 81), 3 OUT (0x081e05d8,
  0x08240a0c, 0x082eb4f2). Audit (c): 1 lone tail-call record
  (0x081CF064) — relocated gate FAIL joint 97/97 → OUT, not
  truncate-placed. Build mechanics: 2 more OUT (0x0825f67c,
  0x08230c26, orphan OA-thunk overlaps). FINAL: **573 placed /
  93 out = 666**. v9 package V310.1.865.10_custom_fota_v9.bin
  sha256 75f74e46…, 1,670,144 B; segment sha256 39017a4d…,
  2,030,920 B; confinement PASS (135,490 B inside / 0 out);
  PH Class-1 = 0; closing byte-check 570/573 (3 no-account:
  0x0828bc80, 0x0828be94, 0x08294ecc — Step 4 must dispose).
- STEP 4 ACCEPTANCE (W8, oz-v8 @ 8fe52df08, RESULTS-P1-W8.md):
  **FAIL — legs 2 + 8; the other 9 PASS.** Boot PASS (stock
  endpoint reproduced exactly; v9 reaches the same endpoint
  class, fault cycle 37,241,246; NEITHER the v7 0x081CEE8C
  mechanism NOR the v8 0x081CF064 mechanism present).
  Presence 573/573, confinement PASS, install-over PASS,
  MagicPairing 93/93, NR PASS, bindiff 0 unattributed, PH
  Class-1 = 0, witness PASS as labelled substitution
  (deterministic rebuild; the --check route does not cover
  the ext_build packaging — gap named). FAIL root (one):
  v9's packaged build forms of 4 tail-class records carry
  PRE-FIX sources — 0x0825e02c (joint 233/233), 0x0828be94
  (gate 1/103, joint 230), 0x0828d7dc (joint 230), 0x0828f5a4
  (joint 90/90) — the same 4 PC Phase 4 named in v7; their
  fixed sources are landed on origin/main (PC) but the
  oz-wt build tree resolved stale forms. Leg 2's other two
  records (0x0828bc80, 0x08294ecc) blob-re-gated PASS.
  0x0828f5bc clean in v9 (leg 8). W9 dispatched: diagnose the
  resolution mechanism, population-wide source audit vs the
  landed fixed sources, repair byte-verified, gate the fixed
  forms, rebuild v10, generalised byte-account; then the
  acceptance re-run.
- NEXT (this session): W6 re-checks → Step 3 rebuild (pre-build
  audits: oversize-in-span class + tail-call truncate class
  over the whole population; 0x081CEE8C fit-or-relocate
  binding) → Step 4 acceptance → Step 5 PB placement →
  RESULTS-PR-P1.md.

## R3 ROOT-CAUSE — CLOSED (W4, RESULTS-P1-W4.md on oz-v8 @ 084038a)
RUNNER CONVICTED — one mechanism, all four families. The
production daemon's pair/pair_batch jobs silently ignored the
job's cand_addr field (no occurrence of cand_addr in
decomp/tools/ae2run/src/): the client sends it whenever
ft.CAND_ADDR is set (OA relocated gate), but formed::run_pair
ran the candidate at the ENTRY address always. A cave-linked
candidate executed at entry lands every PC-relative branch
leaving the blob shifted by (entry − cave): wild branch →
UC_ERR_EXCEPTION (i), invalid instruction (ii), runaway /
coverage collapse (iii), rare-case divergence (iv). The
Python mirror's run_case has the same omission — which is why
mirror replays agreed with the daemon and shadow legs passed.
The tail-exec seam is EXONERATED (the candidate never reached
it at its linked address).
Proof: per-family representatives fault on the daemon and
PASS at true cave geometry on the identical spec (captures in
p1w4/capture-*.pkl). No candidate convicted; residue none.
FIX (in-tree on oz-v8's ae2run sources): run_pair /
run_pair_counted take a separate cand_addr; pair jobs parse
cand_addr, default = addr (non-relocated jobs byte-identical
in behaviour). Fixed binary md5 5414df0a9e4949219504ede17fd57ad7
at ~/workspace/airreps/oz-w4-scratch/build/.../target-v2/release/ae2run;
production pin 04d1e038… verified untouched. Proof package:
gv_admit ADMITTED (mini-parity 8×128, GM fail probe 36/36);
control 0x0834615c IDENTICAL 97; cargo arrival tests 4/4;
ALL 18 flipped records re-run on the fixed binary: 18/18 PASS
(exact-hold, fn_diff IDENTICAL, joint 0; accounts
regate-w4-*/rec190-w4-*); PASS sample 26/26 set-(b) fn_diff
legs IDENTICAL at unchanged comparable. Accounting note: 5
records' pz-era fn_diff comparable was inflated (faulting
leg's disjoint case names double-counted; names align 1:1
post-fix) — the widened re-gate uses post-fix counting.
RE-OPENED POPULATIONS (W4 §6): every verdict taken through
pair/pair_batch with a RELOCATED candidate on the broken
daemon — all OA relocated-gate verdicts, FAILs beyond the
18, and any PASS whose placement-sensitive paths entry
geometry happened not to exercise. In-place verdicts
unaffected.
BLOCKER FOR THE WIDENED RE-GATE: it must run on the FIXED
binary as production. Landing 5414df0a… (port the fix to
origin/main's ae2run, rebuild, admit, switch the pin —
PZ-style) is owned outside this campaign per the W4 charter;
the re-gate starts the moment it lands. Named re-checks
after landing (consistent with this root, NOT re-adjudicated
by W4): 0x0828f5bc (its residue was at a cave leg — plausibly
this same class; Step 2's OUT stands until a clean standard-
instrument PASS on the fixed binary) and 0x081cc2ac (PU P2's
OUT stands on its own matrix until re-checked).

- W9 REPAIR (oz-v8 @ c8a389a47, RESULTS-P1-W9.md): mechanism =
  BRANCH DIVERGENCE (oz-v8 branched at f17cbfc17, before PC's
  landings; no cache in the build path — build_segment reads
  ledger-named in-tree sources directly). Population audit:
  63 sources differ oz-wt vs main; 8 STALE (the 4 convicted +
  the OI quartet 0x0821283c, 0x0825644c, 0x082b3e56,
  0x082d49f8), 55 oz-ahead (OZ's own gated landings, fine).
  16 files synced from main, 16/16 sha-verified vs PC-P1.
  Pre-build gates 8/8 PASS on e906c9c6…. 3 tail records'
  fixed forms no longer fit in-span → relocated to fresh
  caves 0x8393d48/0x8393e48/0x8393f48, gates 3/3 PASS
  (rescue 488, allowlist 147). Population stays 573.
  v10 SEGMENT built: sha256 5e09b923…, 2,030,920 B, 573
  placed (99 in-span + 474 relocated), confinement PASS
  (135,645 B), PH Class-1 = 0, byte-account 9/9, leg-2 pair
  re-gated PASS on v10. PACK LEG was blocked: W9 missed
  fota-keys.env — it EXISTS at ~/workspace/airreps/work/
  fota-keys.env (coordinator-verified). W9b dispatched to
  run p1w9/pack_w9.py with keys sourced (values never
  recorded) + population route-count update; then W10 =
  full acceptance re-run on v10.

- PHASE 1 CLOSE (2027-01-02, maintainer approval 11:22 CET for
  the held content): W9b artefacts committed on oz-v8 @
  64b415cf4, verified from origin (package 86b8de68…, 1,670,400 B).
  W10 acceptance re-run on v10: 11/11 PASS on the shipped bytes
  (RESULTS-P1-W10.md, oz-v8 @ 504284f2b) — presence 573/573,
  confinement 135,645/0, boot endpoint class matched (v10 fault
  cycle 37,243,982), install-over 2/2, MagicPairing 93/93, NR
  PASS, audio 135 = 55 + 78 IDENTICAL + 2 attributed-contained +
  0 divergent (the 4 v9-convicted all IDENTICAL joint 0), leg-2
  pair cited PASS, bindiff 0 unattributed, PH Class-1 = 0,
  witness PASS as labelled substitution.
  W11 Step 5 (oz-v8 @ d7ebd2afa): teardown_log + aacp_caps both
  PLACED-INERT in the separate v10pb artefact (aec3f13f…,
  1,671,168 B); mini-leg PASS (confinement 136,890/0, boot same
  class). Blockers named: chain module-entry bindings (teardown
  call sites) + RAM-state assignment; capability replay-site
  conversion (aacp_caps). Accepted v10 untouched.
  RESULTS-PR-P1.md carries the publish recommendation for v10.
  Phase 1 COMPLETE. WS1 tranche 1 not started (separate charter).
