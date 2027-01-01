# RESULTS-PR-P0 — Task PR Phase 0: ground truth, precondition, inheritance, plan

Branch `pr-campaign` (worktree ~/workspace/airreps/pr-wt), base
origin/main 193fe2378. No gate verdicts were run in this phase
(precondition, §2). Nothing flashed, nothing published.

## 1. Ground truth, re-derived (not inherited)

From `decomp/ledger.json` on origin/main @ 193fe2378, counted this run:

| figure | value | derivation |
|---|---|---|
| ledger rows | 11,650 | dict size |
| dissolved | 422 | form counts (372 data + 47 unit-member + 2 GE + 1 data-as-code) |
| active census | 11,228 | 11,650 − 422 |
| in C | **7,441** | C-semantic 7,424 + C-byte 17 |
| asm-only | 3,782 | form = asm |
| C-semantic (out-of-census) | 5 | counted outside the 7,441 (OX convention) |
| Rust pool | **666** | OX derivation (665 ledger .rs rows + 0x081e672c); OZ population reconciles 666 independently |
| C-only frontier | 6,775 | 7,441 − 666 |

Benchmark basis (snapshot-6 CSV, 666 rows, 588 measured/comparable):
raw digit-row sums reproduce NY's after-recipe totals exactly —
C after 60,933,783 insns = 0.29295 s est; Rust after 16,763,016 insns
= 0.08059 s est. NY's published comparable before/after: C 0.55323 →
0.29295 s est (−47.0%), Rust 0.27543 → 0.08059 s est (−70.7%).
Basis: executed instructions, 208 MHz, CPI 1.0 — lower-bound
estimates; the deltas are dominated by the harness frame-zero
preamble (NY/OX), ordinary per-record remainder C −2.92% / Rust
−14.49%. Hardware wall-clock unmeasured (nothing flashed).

## 2. PQ precondition — FAILED at PQ's W1; PR gating is FROZEN

PQ (branch pq-revert, worktree pq-wt) has not landed RESULTS-PQ.md.
Its W1 shard (decomp/cwork/pq/W1-REVERT-PROOFS.md, read this run):

- Rust ae2run rebuilt in-worktree, x86-64-v2 (build.sh --v2, exit 0;
  binary md5 c5e6a0ff64a81e9cc23ff500632632c8, 2,371,976 B).
- Fresh gv_admit under the repaired mirror: **REJECTED** — parity
  mismatch at 0x081cb500: mirror verdict FAIL ("case 1: r0 differs
  (orig r0=0x0600048B cand r0=0x0000007A)") vs the fresh Rust build's
  PASS. Corpora were provisioned the standing way (copied from
  os-wt, removed after, file list diffs clean).
- Per PQ's stop rule: control and shadow legs NOT run, resolver NOT
  edited. Production still serves the outgoing daemon by default.

Consequences for PR, per charter: no PR gate verdicts until a Rust
daemon passes fresh admission and the flip is recorded. Every OZ
verdict on file (including B2S's build-form re-gates) was produced on
the outgoing daemon (pin md5 3244bc5e…) — any population claim must
name that. Resolving the 0x081cb500 mirror-vs-Rust-runner divergence
is PQ's next step; it is the same record that blocked the OK adoption
attempt, at the same parity seam.

## 3. OZ inheritance — v8 exists, is unaccepted, and B2S is mid-flight

OZ ran far beyond the state in the campaign brief. Verified from
branch oz-v8 @ 737290b66 (pushed; oz-expansion @ 2602b75e3 pushed):

- **B1**: population assembled 631 placed + 35 out = 666; JV4
  machinery ported with the PH guard fix; joint segment built.
- **B2**: candidate `V310.1.865.10.CUSTOM.v8` built — sha256
  db039284ecb08f9644f03c2e6baab2143c08410274f692bf7531ccfeb627004b,
  1,639,680 B; segment sha 0c9f3406…, 1,774,568 B; **placed 401/666**
  (124 in-span entries + 277 relocated incl. Tier-2 0x082a13e4);
  confinement PASS (53,419 B inside / 0 outside, 696 regions); NR
  fix carried (702 B, sole deliberate divergence); B1's Δ5
  accounting corrected (348 shard-route, both sides had miscounted).
- **B2R**: STOP on its corollary — for the rs=json class, gate blobs
  (NY sysroot compile) differ from build blobs (JV4 sysroot compile):
  same source, same nominal recipe, different bytes; the packaged
  forms of that class were never gated. 190 records were refused at
  build for layout>cave; B2R proved gate cand bytes == build layout
  needs for 190/190 — the caves were sized from standing sizes.
- **B2S** (incomplete at quiesce; §§1–2, 4 committed in the report
  file, §§3 and 5 still placeholder): exhaustive bytecheck —
  relocated with gate account 232: 199 byte-identical, 33 differing;
  in-span 114: 103 identical, 11 differing, of which 2
  (0x0828bc80, 0x08294ecc) carry NO packaged Rust bytes (stock
  residue; population label to be corrected). Build-form re-gate
  (candidate = segment-extracted bytes, outgoing daemon): **33
  relocated PASS** (corollary closed for them); **9 in-span FAIL →
  OUT** (packaged .text is a partial/short section, does not
  implement the gated port). Refusals adjudicated OUT: 0x0833fa28
  (hard-float VFP vs soft-float segment link — intrinsic),
  0x0827cbd8 (entry inside the NR cluster span — no non-disturbing
  route). Still owed by B2S: §3 the 190-record recovery (recovery
  caves start 0x0837B3E8; cave sizes = gate cand bytes) and §5 the
  rebuild + restated population (401 − 9 − 2 = 390 pre-recovery).
- **B3 acceptance never ran** (boot, witness, install-over, full
  suite). v8 is a built candidate, not an accepted one.
- PB's teardown_log + aacp_caps remain unplaced (PB §6).

## 4. WS2(a) — the PH guard fix: verified, and landed on pr-campaign

RESULTS-PR-P0A.md (worker, this phase), from code, not reports:

- origin/main build_segment.py: **NOT FIXED** (blob 27c6f834b —
  contained-entry guard skips ledger Rust candidates; TRUNCATE
  victim set filters .rs; guard A covers only attempted rentries).
- oz-v8 build_segment.py: **FIXED** (union holds; TRUNCATE
  unfiltered). PH audit re-run by P0-A: v8 segment Class-1 = 0;
  flag-off standing build Class-1 = 0 (AFFECTED 9 = the known
  MagicPairing superseded entries only).
- Port: OZ commit 05f1ef5c3's diff alone cherry-picked onto
  pr-campaign (33799fb2a); resulting file blob byte-identical to
  oz-v8's fixed file; flag-off build on the ported tree reproduces
  sha 3996c307… with confinement_pass true. The fix is therefore on
  the campaign branch and on oz-v8; main still lacks it (landing
  to main is the parent's call). Missing proof leg, named: no
  Rust-ports build was run on the ported tree (gating frozen, §2).

## 5. WS1 — tranche 1 worklist landed

RESULTS-PR-P0B.md + ws1-tranche1.csv (52 rows, full columns):
the 22 audio C-only records re-derived independently (NC 135 →
108 in C → 86 ported → 22; 13,178 B total; heaviest 0x082fdc7c
6,320 B CONTROL, 0x082327bc 1,974 B DSP-IPC, 0x081da06c 1,478 B
DSP-IPC; no tail candidates, no ledger blockers; ranks 1–3 carry
absolute RAM/MMIO refs — volatile shared helpers only, formed-state
check owed at gate phase), then 30 non-audio tail-clean records
(50,638 B; heaviest 0x082694a4 4,894 B). Gain proxy named honestly:
snapshot-6 carries orig_insns for 0 of the 52 (it covers ported
records only) — ordering is ledger size, then caller_count. Two
reconciliations with named causes: coverage C-only 6,780 vs
frontier 6,775 = the 5 out-of-census rows; NC-era audio standings
(101 C / 34 asm) vs current (108 / 27) = 7 post-NC conversions.
New filter: 56 C-only records fail size-sanity (ledger span >
gap-to-next; worst 0x082de47c claims 179,262 B vs a 144 B gap) —
excluded from tranches, flagged as a ledger-hygiene follow-up.

## 6. Tranche plan (order fixed; execution gated on §2 clearing)

1. **Unfreeze**: PQ lands an admitted Rust daemon + resolver flip;
   PR spot-re-gates a sample of OZ build-form verdicts on it.
2. **WS2 build-form unification + B2S completion**: gate candidates
   are compiled with the build's own form (or segment-extracted) —
   the B2R corollary class cannot recur; run the 190 recovery;
   rebuild; restate the population.
3. **WS2 B3 acceptance** on the rebuilt candidate: presence,
   confinement, PH entry audit (Class-1 = 0), boot-to-endpoint vs
   stock with attributed delta, install-over legs, MagicPairing
   93/93, NR image-level scenario, span-correct packaged audio
   fn_diff leg, bindiff 0 unattributed, all-model witness.
4. **WS1 tranche 1**: port the 22 audio records (triple-source,
   idiom v2), NX-standard gates, snapshot-7 benchmark rows,
   ledger payload via the standing procedure; then the 30.
5. **WS2(c)**: place teardown_log + aacp_caps (slots, shipped-form
   hooks, confinement + boot re-proof).
6. **WS3**: Phase-2 tail-queue dynamic-confirmation campaign
   (~2,078 records) as capacity allows; 0x082d4b00 stays
   fail-closed; 0x081cc2ac via the relocation route only.

## 7. The maintainer's table — initial form

| What | Number |
|---|---|
| Functions rewritten in C | 7,441 of 11,228 (66.3%) |
| Functions ported to Rust | 666 of 7,441 (9.0%) |
| Placed in the newest candidate (v8, unaccepted) | 401 of 666 |
| Placed after the build-form re-gate (9 out, 2 relabelled) | 390 of 666, + 190 recovery pending |
| Speed, benchmark set (588 functions) | C: 0.55323 → 0.29295 s; Rust: 0.27543 → 0.08059 s (estimates, see below) |
| Packages built by the programme | v5 (superseded), v7 (170 placed, unpublished), v8 (401 placed, unpublished, unaccepted) |

Seconds are lower-bound estimates: executed instructions ÷
208 MHz at CPI 1.0, on the benchmark cases. On ordinary functions
(not the frame-clearing family that dominates the totals) the
recipe gains are C ≈ 3% and Rust ≈ 14% fewer instructions. Nothing
has been flashed; hardware timing is unmeasured.

**What is actually improved (end-user terms):**
- Audio: you'd notice nothing yet — no audio behaviour changes in
  any candidate; the audio work so far is speed headroom inside
  functions, proven in emulation only. 22 audio functions are next
  in the porting queue.
- Bluetooth: the single-bud drop fix (NR) is in v7 and v8; you'd
  notice it only on real hardware, which is unproven — the
  emulator proof shows it fires exactly in the failure class and
  nowhere else.
- Everything else in v8 vs v7: 231 more functions running our
  rewritten code instead of stock bytes, each gate-proven
  identical in behaviour; you wouldn't notice any of them
  individually — that is the point of the gates.
- Honest blocker: the test daemon switch is mid-flight (the fresh
  Rust test build failed its admission check at one record), so
  new verification work is paused until that is resolved; the
  building and planning above did not need it.

Token-savers: rtk 27 calls, ctx 2 calls (coordinator + P0-A + P0-B, real counters as reported)
