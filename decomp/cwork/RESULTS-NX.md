# RESULTS-NX — exhaustive audit, bug hunt and stress test of the Rust porting output

Task NX, at the maintainer's order (2026-12-30 06:31): everything the Rust
porting has integrated or will integrate, audited, bug-hunted and
stress-tested. Audit/test only — **nothing in this report was fixed**;
convicted records are named so they are pulled from the validated set and
do not ship. Ten shards (R1–R4 line-level review, F1–F2 differential
fuzzing, M1 stateful sequences, S1/S2 package stress, CV count-validity),
artefacts under `decomp/cwork/nx/`, master per-record account in
`decomp/cwork/nx/nx-master-account.csv`. All executions ran on the NX
x86-64-v2 ae2run daemon (md5 `51ad2e04…`, hostsig-matched, cross-validated
by five shards: fn_diff 0x0834615c IDENTICAL [a:35]; counting control
0x081d1738 C 38 / RS 114). No iv4-wt binary was used anywhere.

## 0. Verdicts first

- **Shipped v5 placed set (150): NOT validated as a whole.** 64 of 150
  records carry ≥1 demonstrated divergence from stock (67 review findings
  across R1–R3). 70 records are validated, 16 validated-with-named-residue.
  The divergences are C-conversion defects the Rust ports inherited
  faithfully — on 75,374 comparable fuzz cases the ports match their C
  twins with **zero** RS-vs-C divergences (F1); the divergence is
  C+Rust vs stock.
- **JV3 v6 candidate (sha256 `997abfc2…`): GATE = NO-GO as built.** Its
  package legs pass (S2: 20/20 boots identical to JV3's pinned profile,
  install-over stock→v6 and v5→v6 both pass, in-situ diff 0 bytes outside
  JV3's declared change set) — but **76 of its 189 placed records are
  convicted** below (the 64 ex-v5 records plus 12 of the 40 JV3 newly
  placed). Those records must be fixed or pulled and the candidate
  rebuilt and re-gated before publication. Two further gate facts:
  the candidate does **not** contain the maintainer-approved NR
  role-adoption fix (JV3 §5: the fix's C sources never reach the build —
  both units' build inputs are a shared cluster `.S`, and the C forms
  overshoot their spans 220 B vs 136 B and 1,200 B vs 756 B), and the
  branch carries one deterministic catalog-test failure from its
  held-publication manifest state (S2 F1 — paperwork class, not
  candidate behaviour; every test exercising the v6 package itself
  passed).
- **Pool (665 conversion ports): 77 FAILED, 35 validated-with-residue,
  553 validated.** Plus the MagicPairing Rust module:
  validated-with-residue (§3). Plus one JV3-convicted record
  (0x081cbf6c, §1.4) counted in the residue class.

## 1. Findings — every demonstrated divergence

### 1.1 The systematic class: exit tail calls rendered as returns (dominant)

In **all four review shards** the dominant defect is one shape: stock
exits the record through a tail call (`pop {…,lr}; b.w/bx target`) to a
real function; the C twin renders it as a plain `return`, dropping the
callee; the Rust port transcribes the C. Demonstrated per record by
following every exit tail and disassembling its target before convicting
(tail jumps to pure constant loaders were calibrated out — e.g.
0x0828ca60, 0x08294d14, 0x0828b2fc are correct and clean).

**Why the gate cannot see it (proven, not inferred):** ae2run's runner
abstracts *any* arrival at a modelled callee address — call or
tail-branch — by applying the call model and setting PC=LR
(`decomp/tools/ae2run/src/runner.rs`, read by R1). The callee body never
executes in either leg, so NS's IDENTICAL verdicts are consistent with
these findings. The gate's block model likewise counts a tail-jump exit
as the block's return. Any future trust in gate evidence for this class
requires a span-exit rule in the runner that distinguishes a tail call
from a return, and a conversion-render rule that transcribes exit
tail-branches as calls.

Counts: R1 (placed 1–50) 23 findings on 22 records; R2 (51–100) 19
findings on 19 records (18 of them this class); R3 (101–150) 25 findings
on 23 records; R4 (JV3's 40 new) 12 findings on 12 records. Full
reproductions (input/state, stock behaviour, port behaviour, disasm +
source evidence) in RESULTS-NX-R1/R2/R3/R4.md; the convicted record
lists are the FAILED rows of `nx-master-account.csv`.

Named severities inside the class (the rest are in the shard reports):
dropped callees that **write state** (0x081dbf6c: a `|= 0x100000` store;
0x082131d4: the 0x18-byte matched-entry clear), **clear gating bytes**
(0x082bb9d0: repeat calls re-enter a path stock would not), **copy data**
(0x082827a8: the copy never happens), **submit records** (0x082b08f8,
0x082b09b8, 0x082b54c4, 0x082b8f64, 0x082b99c8 → 0x82d11a0), and **return
the wrong value** (0x0829d42c: callee writes two zero bytes and returns
1, port returns the pointer; 0x08361df4: port returns the logger's first
argument as its return).

### 1.2 Divergences outside the tail-call class

- **Branch-sense inversions:** 0x082c0948 (R2 F19 — both signed tests
  inverted, exactly complementary to stock; the corpus passed it because
  its cases had opposite-sign byte pairs) and 0x083652c8 (R3 — entry
  guards inverted: stock exits when mode bits 0x20/0x80 are *clear*, the
  port returns when *set*; plus an arg3 mis-track). Fuzz corroboration:
  these two records plus 0x082f3108 produced 203 joint-fail mutated
  cases in F1 (both candidates fail vs stock, in agreement).
- **0x082f3108** (R3): the GAINS+0x50 output pair (dest+0x10/+0x14) is
  never written by C or Rust on either path; the other 10 output words
  verified equal instruction-by-instruction.
- **0x081d9e5c** (R1 F3+F4): the "record" is a 12-byte internal block of
  a larger function; the port is a standalone function that skips the
  enclosing continuation, and its 16-byte placed span overwrites the
  live neighbouring block at 0x081d9e68 (verified in shipped v5 bytes) —
  a placement defect, not only a port defect.
- **0x08226c14** (R1 F17, frame geometry): stock reads its 5th (stack)
  argument at entry sp+0 (its sole caller thunk forwards that word
  explicitly); the port is a 4-arg function reading an unwritten word in
  its own 1024-word frame. The gate's frame model seeds the slot
  identically in both legs, hiding it.
- **0x08309870** (R4 F11): the record is a RAM veneer (`bx r12` →
  ccni_send at 0x14201E25); the port returns a0. Blast radius: it is the
  ext_08309870 send callee for other ports, so in the v6 candidate those
  calls land on the return-a0 port.
- **0x082de19c** (R4 F12): the NV Phase-2 optimisation keep carries a
  demonstrated arg mis-track at the ext_08308BD0 call (stock's r1 is the
  fill loop's leftover byte[0xB0010190+3]; the port passes byte[+4] for
  both arg1 and arg2; the IJ4 C twin has the same defect).
- **Missing arguments / mid-body calls:** 0x082cacec (5th stack arg =1
  never passed; callee provably reads and stores it), 0x08308ad0
  (mid-body copy call dropped on the grow path), 0x0833b188 (arg5
  halfword not forwarded to a store at 0xA0070014), 0x08357fac
  (ext_0835E6C4 arg4 provably 0 in stock, port passes the raw byte),
  0x0833fa28 (s0 FP argument never set for a callee that multiplies it),
  0x0833f324 (also an omitted `msr basepri, 0`).

### 1.3 Fuzz conviction (dynamic, minimized, deterministic)

- **0x0822f010** (pool, F2): the Rust port **faults and does not return**
  (`UC_ERR_INSN_INVALID`) on 6 deterministic minimized cases where the C
  twin passes against stock (4 minimize to bare corpus-(b) arg-sweep
  seeds with r1 ∈ {0x83155, 0x397284, 0x7fffffff}; 2 need r1=0x00010000).
  Independently reproduced by a second full run. Minimized cases in
  `decomp/cwork/nx/f2/minimized/`.
- Pool-wide fuzz otherwise: **110,850 mutated cases, 108,658 comparable,
  exactly 1 divergent record** (above). F1 (placed 150 deep + pool
  1–170): 76,750 cases, 0 RS-vs-C divergences, 0 flaky. F2 (pool
  171–512): 34,100 cases, the 1 conviction, 1 UNTESTABLE (0x0828f1a8, no
  C counterpart in tree or git history — unexercised, counted as
  residue, not passed; it is also NC3-B's labelled suspicion).

### 1.4 JV3's own conviction (carried into this account)

- **0x081cbf6c** (NV-A port): JV3's boot bisection convicted it
  (in-Rust faults corrupt the boot flow after stock's own fault; JV3
  RESULTS §3.4) and JV3 excluded it from the candidate. NX's legs did
  not clear it either (fuzz clean 200/200; never NX-reviewed). It is
  counted as validated-with-residue in the pool table solely because no
  NX leg convicted it; **it is not validated** — its status is
  "convicted at package level by JV3, mechanism unexplained".

### 1.5 Count-validity (the maintainer's 11:34 leg, shipped-150 scope)

Five placed records sit at extreme snapshot-5 ratios (≤0.5 or ≥2.0);
CV checked all five three-way (stock disasm vs compiled C vs compiled
Rust, per-case path walks, every class total multiplying out to the
snapshot row exactly):

- **0x08364062 (ratio 0.1561) — RECONCILES.** The 84% saving is real:
  stock's inner loop re-loads the byte per bit test (stock is slower
  than C); the C count is **not** a render artefact; Rust's
  `rbit`+`clz` finds the same index with identical volatile reads. No
  payload skipped, no loop bound shrunk.
- **0x0828ca60 / 0x08294d14 (ratio 2.5) — RECONCILE.** Pure shape:
  frame-pointer tax +2 and constant synthesis +1 over a 2-instruction C
  body; same payload.
- **0x081d1738 (3.0) and 0x082131d4 (2.5056) — FINDINGS, not
  validated.** The arithmetic is exact, but both counted bodies are the
  truncated ports of §1.1 (R1 F1/F16): the ports do *less* real work
  than stock while the ratio compares the truncated bodies — true
  counts, not an equivalent-work comparison. (Pool-wide, this leg is
  Task NY's; the audio sim-render class is named there. Within NX's
  shipped set, these five were the whole extreme population.)

## 2. Validated-set accounting (denominators stated)

Class definitions: FAILED = ≥1 demonstrated divergence (review finding,
fuzz divergence, or CV non-reconciliation). VALIDATED-WITH-RESIDUE = no
demonstrated divergence, but ≥1 record-specific open item (a suspicion
with a named settling test, an UNTESTABLE leg, or joint-fail cases).
VALIDATED = no divergence and no record-specific open item, under the
class-level residues of §4 which apply to every record.

| Population | n | Validated | With residue | Failed |
|---|---|---|---|---|
| Shipped v5 placed | 150 | 70 | 16 | **64** |
| Whole pool (ledger .rs rows) | 665 | 553 | 35 | **77** |
| JV3 v6 placed set | 189 | 85 | 28 | **76** |
| MagicPairing Rust module | 1 | 0 | 1 | 0 |

Pool FAILED composition: 64 placed + 12 of JV3's 40 new (R4) + 1 fuzz
conviction (0x0822f010). JV3-set FAILED composition: the same 64
(0x08210a60, clean, is the one v5 record JV3 dropped) + 12 new = 76.
Per-record rows: `nx-master-account.csv`.

Suspicion classes left open (named, with settling tests in the shard
reports — none counted as findings): dropped stack-passed varargs whose
consumption is decided by a RAM-table-registered handler the flash image
cannot show (R3 class V across 7 records; R4 S3 across 8 more — the
forwarders provably pass the slots to the RAM handler table, so
consumption is runtime-decided); chained-call leftover-register
arguments (R2 S2, R4 S1/S2/S4); 0x082b2c50's hoisted loop read (R2 S3);
an uninitialised out-cell (0x083439e0, R3 S3). Settling any of these
needs full-image emulation with recording/clobbering callee models or a
boot RAM dump — named here so the residue is visible, not silent.

## 3. Stress results

- **v5 boots (S1):** 20/20 cycles byte-identical full reports at the
  standing figure (24,002,669 insns, sole fault stock's own); stock
  control 5/5 at 24,002,595. Smoke suite green on solo re-runs (the
  full-run load failures are the recorded environmental timing class;
  solo evidence quoted in RESULTS-NX-S1). Install-over stock→v5 and
  v4→v5 through the real flasher route: both PASS, FC06 reads back
  `V310.1.865.10.CUSTOM.v5`. ON-vs-OFF in-situ diff: 653 ranges /
  12,754 B, **0 B outside the 149 placed spans**.
- **v6 candidate boots (S2):** 20/20 identical to JV3's pinned full
  profile (20,216,853 insns / 50,000,001 cycles; the brief's 24,002,675
  figure is JV3's noaudio-revert profile — S2 used the full candidate
  profile per JV3 §6, correction recorded in RESULTS-NX-S2).
  Install-over stock→v6 and v5→v6: both PASS, FC06 reads back
  `V310.1.865.10.CUSTOM.v6`. In-situ diff vs stock: 954 ranges /
  23,352 B, **0 B outside JV3's declared change set**; vs v5: 265
  ranges / 9,270 B fully classified (new placements 2,688 B, MP module
  region 6,488 B, hook/pointer regions 24 B, 0x08210a60's span
  byte-identical to stock — the revert verified — other/unexplained 0).
- **MagicPairing sequences (M1 leg 1):** 22,502 randomized steps
  (S865 10,834 incl. adversarial DeleteKeys→re-init→RequestKeys cycles,
  double-init, pre-init steps; S705/S605 5,834 each at a stated reduced
  volume), full observable state compared after every step, **0
  divergences** — on top of NT's 134-step battery re-run IDENTICAL ×3
  models. Residues: the harness's backends are mocks (the NT gate's own
  limit), and corpus (c) does not exist for this module.
- **Handover cluster joint sequences (M1 leg 2):** 24 seeded scenarios
  × 100 steps = 2,400 joint steps across 0x082954dc / 0x08295d64 /
  0x0827cbd8 with shared AWS/RHOS state chained between steps (incl.
  partner-absent combinations), **0 divergences**. The units under test
  are the stock-faithful ports on main, **not** the nr-fix units.
  Residue: out-of-span callees are modelled (the runner abstraction of
  §1.1 bounds this leg too). The cluster's other four members
  (0x082966b8, 0x0826df18, 0x082ca248, 0x0826e2f8) have no landed port
  (NE-recorded baseline reasons) and are outside every leg.
- **Fuzz volumes:** §1.3. Achieved budgets under box contention, stated
  not hidden: placed 250–1,000 cases/record as run (per-record truth in
  F1's CSV), pool 100–200/record (F2 scaled uniformly 200→100 and said
  so). Divergences per million comparable cases: 55 pool-wide
  (6 / 108,658, all on 0x0822f010).

## 4. Coverage accounts — what the evidence actually exercises

Per record, the combined evidence is: gate corpus (comparable counts +
failures, from the ledger/NS), NX review (static, every exit path
followed), NX fuzz (mutated boundary space), and for the stateful
modules the sequence legs. The unexercised residue, stated once for the
whole population because no artefact supports finer accounting:

1. **Gate block coverage is recorded as counts, never block addresses.**
   No per-address-range uncovered-block list exists for any record; the
   review shards state this per record rather than fabricating ranges.
   The demonstrably-uncovered set is structural: callee bodies past
   span exits (where §1.1's findings live) are never executed by the
   gate model at all.
2. **Corpus (c) (trace-harvested entry states) covers ~1 of 150 placed
   records** (LZ's harvest watches flash entry PCs and misses RAM-copy
   entries). RAM-copy execution of the placed records themselves is
   bounded only by the boot-trace copy-descriptor evidence (R2/LX: the
   two SYSRAM-copied blocks are 0x083439e0 and 0x0834615c, neither a
   placed record in R2's range; R1's segment-wide descriptor scan found
   no SRAM-destination copies in its range). A runtime-only copy the
   boot trace never reaches would not be visible to any leg.
3. **Entry-state:** the review found no placed record whose head block
   reads callee-saved r4–r11 live-in at entry (the 0x082f85f8 class
   does not occur in the placed set); the two entry-state defects that
   do occur are 0x081d9e5c (F3) and 0x08226c14 (F17).
4. All dynamic evidence is emulator/harness evidence. **Nothing in NX
   is hardware evidence**; v5's standing residual (never run on real
   hardware) is unchanged, and now sits on top of §1's convictions.

## 5. The JV3 gate (Scope C) — full statement

JV3's candidate existed in time (branch `jv3`, generation 90e581575)
and was gated on both required legs:

(i) **Record level:** 149 of its 189 placed records are v5's set
    (reviewed by R1–R3) and the 40 new ones were reviewed by R4 under
    the identical method. **76 of 189 are convicted (§1) and are NOT
    cleared.** The 28 residue-class records carry their named open
    items (§2). The 85 validated records are cleared at record level.
(ii) **Package level:** S2 ran the full legs — PASS (§3), with the one
    branch-state test finding (manifest/catalogue state while
    publication is held; JV3 §7 owns it at publish time).

**Gate decision: the candidate must not publish as built.** Clearance
path, in order: fix or pull the 76 convicted records (the fix tranche
must also repair the C twins — the ports are faithful to them — and
re-gate under a runner that can see tail calls, §1.1); rebuild; re-run
the package legs on the rebuilt candidate; resolve the NR-fix
integration question (§0) as a content decision for the parent — the
candidate's divergence list is empty only because the approved fix is
absent. The boot convict 0x081cbf6c stays excluded until its mechanism
is explained.

## 6. Task OA handover — NOT received

Per the coordination note of 2026-12-30 14:16: OA's rescued set (a new
placement shape — natural-size ports in flash caves / a relinked block,
entry-thunked) had **not** arrived when this report closed (no
RESULTS-OA and no OA branch on origin as of landing). Those records and
any candidate carrying them still need the full NX legs (record-level
audit + fuzz, package-level stress) at the same standard before a build
may incorporate them — a follow-on validation pass (NX-OA) must be
sequenced by the parent when OA hands over. Nothing in this report
clears any OA record.

## 7. Method and artefact map

Review: Rust source vs fresh Capstone disassembly of the verified stock
CM4 (sha256 `cc95be57…`) vs the C twin, literals from bytes, every exit
tail followed and its target disassembled; generation sources verified
byte-identical to the placed generation before review (R2/R4 checked
this explicitly). Fuzz: mutation drivers on fn_diff_test's execution
path (ft_formed.run_case, daemon-adjudicated only — nothing adjudicated
in Python), seeds from gate corpora + corpus (b) boundary packs,
divergences determinism-rerun then minimized. Stateful legs: NT's
mp_diff_test extended with randomized sequences; NR's scenario pattern
(origin/nr-fix) for the cluster. Package legs: emulator/cli.ts via tsx
over fota_pack unpacks; install-over through flashTwsFota + RaceClient
+ VirtualTbDevice.

Artefacts: `decomp/cwork/nx/nx-master-account.csv` (per-record merged
account), `nx/r1…r4/` (reviews + per-record CSVs + disasm dossiers),
`nx/f1/`, `nx/f2/` (drivers, per-record CSVs, minimized cases),
`nx/m1/` (sequence drivers + result JSONs), `nx/s1/` +
`nx/RESULTS-NX-S1.md`, `nx/s2/` (package legs), `nx/cv/` (count
accounting + three-way disassembly excerpts). Shard reports:
RESULTS-NX-R1/R2/R3/R4/F1/F2/M1/S1/S2/CV.md alongside their artefacts.
