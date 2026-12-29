# RESULTS-MS4 — Programme MS Phase 1 follow-on (Task MS-D): bisection of the boot divergence at cycle 4,132,248

Date: 2026-12-29. Tree: msd-wt (branch msd-bisect, base origin/main
d82b26a0f). Approval: the maintainer's plain go-ahead 2026-12-29
07:57 on top of the standing authorization in ~/AGENTS.md.
Directive: v5 working 100%, blockers fixed not excluded;
convictions by singleton proof only, nothing waived.

Starting evidence: RESULTS-MS1 §4 — the ON build (195 placed)
and the guard-only 180 control both fault first at cycle
4,132,248 (0xfffffff1 write at PC 0x08267e62, the fatal handler
at 0x08267e20); culprit inside the pre-existing 180; zero flash
entries into any placed span before the fatal call, so the
channel is RAM-copy execution or data consumption.

Method: LO precedent. The additive `--rust-subset` patch from
the jv-build worktree's build_segment.py was re-applied onto
this tree's build_segment.py (worktree only, additive,
default-off; the landed guard and truncate_proof stay active).
Each step builds the S865 segment with a named subset, packages
it through the JV packaging path (audits skipped, internal
evidence only), and boots the emulator CLI at the stock
50,000,001-cycle budget. Pass shape (LO §1): stock's own profile
or identical-or-explained — stock is 24,002,595 instructions,
end PC 0x4000920, sole fault its handled BusFault at cycle
6,938,006 (read of 0x1c20b608 at PC 0x081e50d2). Full step log:
`decomp/cwork/ms4/bisect-log.jsonl` (checkpointed per step).

Reproduction first: the full ON build on this tree reproduces
MS-A exactly (segment sha256 f67dfcf3…, package f12e42bf…,
26,360,186 instructions, first fault cycle 4,132,248), and the
180-subset build reproduces the MS-A control segment byte-for-
byte (sha256 fdcb6a64…, package d12b0be9…, 24,271,651
instructions, first fault cycle 4,132,248). The bisection
population is exactly MS-A's 180 (the report's placed list;
one entry, 0x08294ecc, is a contained alternate entry the
builder lists but does not place — it is inert in every subset).

## 1. Bisection over the 180 — fault 1 (cycle 4,132,248 signature)

| step | subset | placed | instructions | first fault |
|---|---|---|---|---|
| full195 | all (ON build) | 194* | 26,360,186 | 4,132,248 fatal-handler write |
| ctrl180 | 180 | 180 | 24,271,651 | 4,132,248 fatal-handler write |
| h1 | 90 (low half) | 90 | 24,271,634 | 4,132,243 fatal-handler write |
| h2 | 90 (high half) | 90 | 24,002,664 | stock BusFault only (6,938,000) |
| h1a | 45 | 45 | 24,271,632 | 4,132,243 fatal-handler write |
| h1b | 45 | 45 | 24,002,597 | stock BusFault only (6,938,006) |
| q1 | 22 | 22 | 24,271,632 | 4,132,243 fatal-handler write |
| q2 | 23 | 23 | 24,002,595 | stock BusFault only (6,938,006) |
| e1 | 11 | 11 | 24,271,639 | 4,132,625 fatal-handler write |
| e2 | 11 | 11 | 24,002,595 | stock BusFault only (6,938,006) |
| f1 | 5 | 5 | 24,271,639 | 4,132,625 fatal-handler write |
| f2 | 6 | 6 | 24,002,595 | stock BusFault only (6,938,006) |
| s-081cb26c | 1 | 1 | 24,002,595 | stock only — clean |
| s-081cc090 | 1 | 1 | 24,002,595 | stock only — clean |
| s-081d1738 | 1 | 1 | 24,002,595 | stock only — clean |
| **s-081d6a90** | **1** | **1** | **24,271,639** | **4,132,625 fatal-handler write** |
| s-081d7508 | 1 | 1 | 24,002,595 | stock only — clean |

*full195 placed count is the report list minus the inert
alternate entry (see above); MS-A counted the list as 195.

**Convicted #1: 0x081d6a90** (src/rust/fn_081d6a90.rs,
IR6 port, C-semantic 35 comparable / 0 failures / blocks 1/1).
Singleton segment sha256 e4bdc501…, package b0c46985…;
first fault cycle 4,132,625, unaligned write 0xfffffff1 at
PC 0x08267e62, end PC 0x8308e86. (Fault cycle shifts by a few
hundred cycles in small subsets; the signature — exc, address,
PC, instruction count 24,271,639 — is constant from e1 down.)

Mechanism (placement-mechanics, succeeding overlap the guard
cannot see): the port's audited section span is **286 B**
against a census span of **118 B** (build report
span_adjustments [118, 286]). Its placed bytes overwrite two
independent **unconverted** stock census functions,
0x081d6b08 (86 B) and 0x081d6b70 (118 B). The contained-entry
guard's victim set is converted entries only, and guard A
protects promoted entries only, so an overshoot into
unconverted stock code is invisible to both. Batched
trajectory (lx_break.ts, 5M cycles): in the clean remainder
build, stock 0x081d6b70 is entered at cycle 4,126,247 from
LR 0x081d6cab and calls 0x081d6b08 at 4,126,499
(LR 0x081d6bcf); in the singleton build 0x081d6b70 is entered
at 4,126,242 from the same LR but executes the port's tail
bytes, never reaches the 0x081d6b08 call, and the fatal
handler 0x08267e20 is entered at 4,127,838. The port's own
entry is never flash-entered during boot in either build
(0 hits) — the damage is its placed bytes, not its executed
logic; its per-record gate standing is not impugned.

Fix (for the fix tranche, not landed here): (i) guard
extension — treat every census entry of any form inside a
candidate's audited span as a victim, not converted entries
only; (ii) restate the port to fit its 118 B census span
under the standing re-gate. Note the shape audit: span >
census is common in this population and in most cases the
inside entry is an alternate/sub-entry of the same function
(the admissible 179 below, which includes many such records,
boots clean) — span>census alone is not a conviction;
independence of the inside entry is the deciding fact,
proven here by the boot trajectory. The guard extension
must therefore key on independent entries (own ledger row /
external callers), exactly the distinction LO drew for
contained entries. (Counts from the same audit: 140 of the
195 have section span > census span; 80 of those have an
unconverted census entry inside the section span.)

Remainder check: minus1-179 (the 180 minus 0x081d6a90) boots
clean — 24,002,669 instructions (+74 vs stock: placed ports
on the boot path execute marginally different instruction
counts; every fault event is stock's own), sole fault the
stock BusFault at cycle 6,938,000, end PC 0x4000920.

## 2. Second divergence — inside the TRUNCATE 15 (masked by fault 1)

Re-running the full set as admissible194 (179 + the 15
TRUNCATE-recovered placements) does **not** boot clean: a
second, later divergence appears — first fault cycle
4,164,228, undefined instruction fetch at PC 0x4,
26,357,536 instructions, end PC 0x81cbc7c. MS-A exonerated
the truncated 15 only for fault 1; fault 1 masked this one.
The trunc15 subset alone reproduces it (cycle 4,164,222,
26,357,504 instructions, end PC 0x81cbc84), so the second
culprit is inside the 15. Bisection:

| step | subset | placed | instructions | first fault |
|---|---|---|---|---|
| admissible194 | 194 | 193* | 26,357,536 | 4,164,228 undef-insn at PC 0x4 |
| trunc15 | 15 | 15 | 26,357,504 | 4,164,222 undef-insn at PC 0x4 |
| t1 | 7 | 7 | 24,002,595 | stock only — clean |
| t2 | 8 | 8 | 26,357,504 | 4,164,222 undef-insn at PC 0x4 |
| t2a | 4 | 4 | 26,357,504 | 4,164,222 undef-insn at PC 0x4 |
| t2b | 4 | 4 | 24,002,595 | stock only — clean |
| st-82b99c8 | 1 | 1 | 24,002,595 | stock only — clean |
| st-82c0948 | 1 | 1 | 24,002,595 | stock only — clean |
| st-82ddb98 | 1 | 1 | 24,002,595 | stock only — clean |
| **st-8339684** | **1** | **1** | **26,357,504** | **4,164,222 undef-insn at PC 0x4** |

**Convicted #2: 0x08339684**
(src/rust/read_field_by_index__08339684.rs), placed by MS-A's
TRUNCATE recovery truncated at G=280 of its 370 B audited
span. Singleton segment sha256 32c10ca8…, package 60546bf9….

This record was **already convicted by Task LO** (full-span
singleton, RESULTS-LO §4; placement revoked on its ledger
row, adjudication-lo.json). The TRUNCATE recovery re-placed
it without consulting the LO refusal set, and truncation
does not cure it. Mechanism (same class as LO's conviction):
contained census entry 0x0833979c sits **inside the port's
own census span** [0x08339684, 0x083397f6), and the stock
head is a TBB jump-table dispatcher — tail code past G is
reachable by computed dispatch, which the truncate proof's
branch/literal/reloc enumeration cannot see (MS1 §2 already
flagged this record as one of two the decoder-only pass
misread). Channel is RAM copy, per this task's instruction
to attribute there: lx_break records 0 flash entries into
the entry, the victim, or the fatal handler in 5M cycles;
lx_watch records the boot copy loop at 0x81ca184 reading
all 280 placed bytes at cycle 939,011 — the span is copied
to RAM and the divergent execution (wild fetch at PC 0x4)
is RAM-resident, the same channel as LO's original
conviction of this span (wild read from RAM-resident code).
Process finding for the fix tranche: any recovery route
(TRUNCATE/SHRINK/UNIT) must first exclude records carrying
a standing placement refusal.

## 3. Final admissible set

180 − {0x081d6a90} = 179, plus 14 of the 15 truncated
(15 − {0x08339684}); total **193 named records** in
`decomp/cwork/ms4/admissible-193.json` (the 179 alone in
`admissible-179.json`). Full-set boot (step minus2-193,
subset 193, 192 placed + the inert alternate entry):

| | stock | admissible 193 |
|---|---|---|
| segment sha256 | — (OFF 3996c307…) | 56709c8d9625e6ea… |
| package sha256 | — | 2af685c31738c9b6… |
| stop reason | budget | budget |
| cycles | 50,000,001 | 50,000,002 |
| instructions | 24,002,595 | 24,002,669 (+74, explained §1) |
| end PC | 0x4000920 | 0x4000920 |
| fault events | exactly one: cycle 6,938,006, BusFault read of 0x1c20b608 at PC 0x081e50d2 | exactly one: cycle 6,938,000, BusFault read of 0x1c20b608 at PC 0x081e50d2 |

Verdict: the admissible 193 boot identical-or-explained
against stock. Both convicted records lose placement until
their causes are fixed (§1/§2 fixes, for the follow-on
tranche; nothing was fixed or landed in this task beyond
the worktree-only --rust-subset patch). No further culprit
exists in the 195 population at this boot profile: every
subset not containing a convicted record that was booted
passed, and the full remainder passes.

## §gates

- (a) Every number re-derived from raw artefacts in this
  run: step rows in ms4/bisect-log.jsonl, per-step
  report.json/boot.json in the scratch steps dir; the
  reproduction steps match MS-A's segment/package hashes
  byte-for-byte (f67dfcf3…, fdcb6a64…, f12e42bf…, d12b0be9…).
- (b) Confinement PASS on every step build (27/27 rows).
- (c) Convictions are singleton-only: 0x081d6a90 (step
  s-081d6a90) and 0x08339684 (step st-8339684); the other
  seven singleton boots in the two chains are exact-stock
  clean. Remainder boots (minus1-179, minus2-193) run after
  each conviction, per the task loop.
- (d) Adjudication payload delivered as
  decomp/cwork/adjudication-ms4.json (both convicted
  records, LO payload shape); ledger.json and census files
  untouched by MS-D — the coordinator integrates.
- (e) Name scrub: this file, adjudication-ms4.json and the
  ms4/ lists grepped against the pattern in
  ~/workspace/.scrub-name: 0 hits.
- (f) Internal bisection packages are evidence only —
  nothing published, nothing flashed.
