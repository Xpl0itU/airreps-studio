# RESULTS-MW — decomp-projects survey: evaluation and adoption (Task MW, 2026-12-29)

Survey of record: `~/workspace/research_notes/decomp-rewrite-projects-survey-20261229-1011/report.md`
(sections A–J + ranked Top-10 synthesis). This file is the mapping of
that survey onto our chain, the pre-registered spike rules (written
before any spike ran), the measured outcomes, and the adopt/reject
verdicts. Worktree: `~/workspace/airreps/mw-wt` at origin/main
f801c7d03. Ledger access read-only throughout; no placement, Rust,
or MT/MU working-set files touched.

Standing constraints applied throughout: the Python-adjudication ban
(any new tooling adjudicates through the ae2run daemon or is
ground-truth-reference only); BinDiff stands rejected on measured
operand-blindness (Task KB) — BSim is a different mechanism (P-code
feature vectors) and is not covered by that rejection; Nexmon-style
placement engineering is paper evaluation only (the fail-closed
placement discipline and Programme MT own that line).

## Phase 1 — mapping of the survey's Top-10 onto our chain

| # | Technique | What it would concretely change here | Cost | Call |
|---|---|---|---|---|
| 1 | Gate emits the ledger (objdiff `report.json` pattern) | `decomp/cwork/tools/*_gates.py` drivers emit verdicts that each tranche hand-transcribes into `adjudication-<task>.json`, re-typing the measured numbers into prose (the digit-exactness re-checks in MQ/MN exist because of this). Change: gates emit one structured per-record report (form, comparable, failures, blocks covered/total, insns, size, config, provenance hashes); a renderer builds the payload row from the report so prose numbers can only come from measured fields. | One small tool + tests; opt-in per tranche | **SPIKE 4** (below) |
| 2 | Jetset-style targeted symbolic solving for named uncovered blocks | New tool in `decomp/cwork/tools/`: given a record + a named uncovered block, solve for an entry state that reaches it (Z3 over the guarding path condition / angr over the lifted function), emit the solution in the chain's existing case format; replay adjudicates in the daemon. Attacks the coverage-partial class (2,170 ledger rows mention it; MU's lead population). | z3-solver in a spike venv; per-record modelling effort; solver CPU | **SPIKE 1** (below) |
| 3 | Two-tier acceptance as a first-class build (NON_MATCHING / shiftable) | Already our architecture: C-byte vs C-semantic tiers, placement refuses oversize rather than relocating. The untransferred remainder is a *relocated* deliverable build for oversize semantic functions. Our package format is a fixed stock segment (confinement proof, header/segment SHA vs stock); a shifted build is a new package class, and the maintainer's v5 acceptance is defined on the placed set in the real segment. | New package class + new proof basis | **REJECT** (for now): tiers exist; the shifted deliverable conflicts with the fixed-segment package format. Revisit only on a maintainer request for a modding build. |
| 4 | Fuzzware input-space reduction + afl-unicorn harness fuzzing | Coverage-guided mutator over the entry-state fields a function actually reads (from its daemon access trace), persistent-mode over the gate harness; grows corpora for the same coverage-partial class as #2. | Harness work in the spike; CPU budget per record | **SPIKE 2** (below), head-to-head vs Spike 1 on the same sample |
| 5 | BSim + Version-Tracking naming propagation, ML proposer-only | Ghidra 11.4.2 headless BSim DB over the named functions of S865/S705/S605 + boot region; query the 523 unbindable callees (RESULTS-ML census); proposals verified against disassembly before they count; ledger/naming provenance recorded per name. Polypyus handling: our census boundaries are the ground truth — functions are created in Ghidra at census addresses, Ghidra's own function-start analysis is not trusted on raw Thumb-2. | Headless Ghidra + BSim DB build (one-off, hours of CPU at census scale — spike samples it) | **SPIKE 3** (below) |
| 6 | Debug/symbol-rich variant first, port matches outward | No symbol-bearing S865 build exists in the corpus we hold (the three model packages + ULTRA packages are all production). There is nothing to adopt: the primary-target choice was made by what exists. | — | **REJECT** (no artefact): standing note only — if a debug/eval S865 package ever surfaces, it becomes the primary census and names propagate outward per #5. |
| 7 | decomp-permuter for the last byte-diff | Our C-byte population is 17 records and the class is closed by decision (IJ5 series: 346 of 363 rewritten; the 17 stand by named class — 8 reference-excluded, 3 baseline exclusions, 6 route-refused), i.e. they are excluded for non-diff reasons, not near-miss diffs. A permuter needs a near-miss population to work on; none exists. Byte-tier growth is also not the current bottleneck (maintainer's steer: C-conversion volume, then Rust). | Permuter port to GCC/LLVM + scorer loop | **REJECT** (no eligible population): revisit if a near-miss C-byte population appears. |
| 8 | HALucinator/Frankenstein "model less" + real entry-state harvesting | Already adopted in substance: LZ's corpus (c) *is* Frankenstein-style harvesting (boot-trace entry states replayed as seeded cases), and RESULTS-LX §5's real-stack seeding is its designed extension (owned by the LZ line). The HAL-boundary half targets full-system execution, which the per-function daemon harness deliberately avoids; the full-system emulator is the separate D-track. | — | **ALREADY ADOPTED** in the part that transfers; no MW spike. Recorded so the mapping is complete. |
| 9 | Static-recomp literal lift as a fallback tier | Programme-rules conflict: the shipped tree is human-readable source with clean names and no address-named generated code (maintainer's standing direction); a literal ctx-struct lift is neither, and would sit in the tree as a permanent non-source tier. | Lifter build | **REJECT** (rules conflict), paper note only. |
| 10 | Nexmon-style placement engineering | Paper only, per brief. Note: the per-file-flag half is already in flight as Programme MT's per-record recipe re-gates (gcc13@-Oz restated per record — the SM64 Makefile pattern). Trampoline/compression placement would change the segment format and the confinement proof basis; MT and the fail-closed guard own that line. | — | **PAPER ONLY**, no action in MW. |

## Phase 2 — spikes, rules pre-registered before running

Samples (drawn 2026-12-29 from the live ledger at f801c7d03,
`random.seed(20261229)`, files in `decomp/cwork/`):

- **Spikes 1+2 sample** (`mw-spike12-sample.json`): 20 records drawn
  from the 77 ledger rows whose `c_conversion.reason` states
  coverage-partial with 1–2 uncovered blocks and ≥4 blocks total
  (all STAY-asm): 0x081dea30, 0x081e39c4, 0x081ea4a8, 0x081edfc0,
  0x081fce0c, 0x08214604, 0x0821c144, 0x0821c55c, 0x08229fe0,
  0x0822ec34, 0x0827b7fc, 0x0827f430, 0x08282bac, 0x0829bd40,
  0x082e1c4c, 0x082eb220, 0x082fd7cc, 0x08347db0, 0x08348960,
  0x083531d0.
- **Spike 3 sample** (`mw-spike3-sample.json`): 30 of the 523
  unbindable callees from RESULTS-ML's census (union of
  `ml-census2.json: blocked_detail` values, = 523 exactly).

### SPIKE 1 — targeted symbolic solving (Jetset pattern). RULE, pre-registered:
Budget ≤ 20 CPU-min per record (solver + modelling), ≤ 7 CPU-hours
for the arm. A record SCORES if ≥1 of its named uncovered blocks is
exercised by a produced entry-state seed that replays GREEN through
the daemon gate (the seed added as a case in the record's gate corpus
via the chain's per-case runner — `ft_formed.run_case` path —
comparable against stock, no failure; adjudication in the daemon
only, the solver produces inputs, never verdicts).
**ADOPT if ≥ 10 of 20 records score within budget.** Report per
record: target block(s), seed produced or solver outcome, replay
result, CPU cost.

### SPIKE 2 — coverage-guided harness fuzzing (Fuzzware/afl-unicorn pattern). RULE, pre-registered:
Same 20 records, same budget class (≤ 20 CPU-min per record,
≤ 7 CPU-hours total). Mutations constrained to entry-state fields
the function actually reads (access-trace-derived where available;
otherwise the formed profile's field structure), coverage objective
= the record's uncovered blocks. Same scoring as Spike 1 (daemon
replay green). **ADOPT if ≥ 10 of 20 records score within budget.**
Head-to-head: the winner is the arm with more newly-exercised
blocks per CPU-hour. If both arms clear the bar, **adopt both**,
roles separated by which records each arm scored on (symbolic for
the records fuzzing plateaued on, fuzzing for broad shallow gaps —
final role text written from the measured split, not assumed).

### SPIKE 3 — BSim naming/similarity propagation. RULE, pre-registered:
Ghidra 11.4.2 headless (JAVA_HOME = decomp-tools JDK 21), functions
created at census addresses (Polypyus handling — Ghidra's own
function-start analysis on the raw segment is not trusted). BSim
database built from already-named functions (S865 named rows +
S705/S605 registries + boot-region ledger). Proposals counted only
at BSim similarity ≥ 0.70. EVERY proposal is verified against the
disassembly (structure, constants, callees) before it counts —
proposer-only discipline, no name is assigned by this spike.
**ADOPT if verified precision ≥ 80% among ≥0.70 proposals AND
≥ 8 of the 30 sampled callees receive a verified identification**
(an existing decided clean name from another census/registry that
the naming programme could assign, or a verified
duplicate-of-a-named-function finding). Precision and yield
reported honestly either way.

### SPIKE 4 — objdiff-pattern gate report (process adoption). RULE, pre-registered:
**ADOPT if** (a) a shared emitter (`gate_report.py`: gate-out →
frogress-shaped per-record report) + renderer (`ledger_row.py`:
report + verdict template → adjudication payload row) land as NEW
files only (no in-flight gate modified; opt-in import), with tests
green; **and** (b) on a recorded historical gates-out sample, the
rendered rows' measured numbers match the hand-integrated payload
exactly for ≥ 95% of sampled rows (residue explained as prose-only
differences). Landing only when the tree is quiet (MU/MT in
flight); otherwise the patch stays in the mw branch for the parent.

## Phase 2/3 — outcomes

### SPIKE 4 — objdiff-pattern gate report: **ADOPTED** (rule met)

- (a) New files only, no in-flight gate touched:
  `decomp/cwork/tools/gate_report.py` (report schema + fail-closed
  validation + canonical `measure_clause` rendered only from
  measured fields), `decomp/cwork/tools/ledger_row.py` (payload
  row rendered from a record + verdict template; an unknown
  placeholder raises KeyError — a verdict cannot carry a number
  the gate did not measure), `test_mw_gate_report.py` **5/5**.
- (b) Historical validation (`mw_spike4_validate.py`): 682 ledger
  proofs carry the standard measure patterns; 681 rebuild into
  well-formed records and render back with **0 mismatched numbers
  (match rate 1.0000 ≥ the 0.95 bar)**; 1 row's prose pair spans
  two gate legs and is not a well-formed measurement — excluded
  and counted, and itself an instance of the fragility this
  removes.
- Landing: held in the mw branch while MU/MT/MV are landing on
  main; lands when the tree is quiet (see the closing section).
- Evidence, as printed (maintainer's standing rule, 2026-12-29
  12:09 — proof artefacts, not claims). Test run:

  ```
  PASS test_measure_clause_numbers_come_from_record
  PASS test_missing_and_bad_fields_refuse
  PASS test_render_payload_duplicate_refuses
  PASS test_render_row_and_unknown_placeholder_refuses
  PASS test_valid_record
  5/5
  ```

  Historical validation run:

  ```
  rows sampled: 681, mismatches: 0, ambiguous-prose excluded: 1, match rate: 1.0000 (bar: 0.95)
  ```

### SPIKE 1 — symbolic solving: **ADOPTED** (rule met, measured)

Artefacts: mw1-wt branch `mw-spike1`, commits 77764c945 +
1493ee8ec (`decomp/cwork/mw1/`: RESULTS-MW1.md, mw1_solve.py,
results.json / results2.json / results-merged.json, run.log /
run2.log, gvadmit*.log, daemon stamps).

Rule (pre-registered): ≤20 CPU-min/record, ≤7 CPU-hours arm;
a record scores on ≥1 named uncovered block exercised by a
produced seed replaying GREEN through the daemon;
**ADOPT if ≥10/20 score.**

Measured, as printed (run.log / run2.log):

```
0x0822ec34 scored=True new=['0x0822ecca', '0x0822ece2'] wall=0.17min err=None
0x0827f430 scored=True new=['0x0827f49e'] wall=0.07min err=None
0x0821c144 scored=True new=['0x0821c1bc'] wall=0.06min err=None
0x081fce0c scored=True new=['0x081fce58', '0x081fce66'] wall=0.09min err=None
0x081dea30 scored=True new=['0x081deaa8'] wall=0.03min err=None
0x082fd7cc scored=True new=['0x082fd858', '0x082fd85c'] wall=0.1min err=None
0x08214604 scored=True new=['0x0821463c'] wall=0.04min err=None
0x081ea4a8 scored=True new=['0x081ea4d6'] wall=0.03min err=None
0x08282bac scored=True new=['0x08282bd4'] wall=0.05min err=None
0x08348960 scored=True new=['0x083489c0'] wall=0.07min err=None
0x083531d0 scored=True new=['0x083531e0', '0x08353248'] wall=0.06min err=None
0x0829bd40 scored=True new=['0x0829bd62', '0x0829bd6c'] wall=0.06min err=None
```

Run 2 (after solver-bug fixes) added 0x0821c144's second block,
0x0821c55c and 0x0827b7fc. Every scored attempt carries the
daemon's own verdict fields in results.json (`replay: pass`,
`target_hit: true`, via ft_formed.run_case; coverage via
verify_band._run_cov). **Totals: 14/20 scored (bar ≥10),
20 newly-exercised blocks, arm cost ≈1.1 CPU-h of the 7 CPU-h
budget; worst record 0.42 wall-min against the 20 CPU-min cap.**

Daemon admission, as printed (gvadmit6.log):

```
fail probe ok: 36 comparisons, 0 mismatches
gv_admit: ADMITTED /home/hatch/workspace/airreps/mw1-wt/decomp/tools/ae2run/target/release/ae2run
```

(Two intermediate gv_admit runs were rejected under sibling
memory pressure and no verdict was taken from them; the
adjudicating binary is the chain recovery's rebuild, admitted
fresh under the current hostsig. AE2RUN_HOST_OFF never used;
no Python adjudication.)

Non-scores, honestly classed: 0x082eb220 — seed produced and
hit its target block, but the candidate DIVERGES on the newly
covered path (replay fail): the seed exposed a real candidate
defect, the record correctly does not score — a finding for
the conversion line, not a spike failure. 3 records: seed
passes but does not hit (path model incomplete, incl. the
1,974 B 0x082e1c4c). 2 records: no seed (0x08347db0's table
base literal 0x04025b98 lies outside the gate segment image;
0x081e39c4's modelled loop equality has no witness in the
flash tables as read).

**Verdict: ADOPT.** The Jetset pattern works on this chain at
~1/14 of its pre-registered budget. The hand-modelled Z3 route
(mw1_solve.py) is the spike form; the production form for MU
is the same per-record solve against the record's guard
condition, seeds entering the corpus as ordinary cases (see
the closing section's MU integration note). Head-to-head vs
Spike 2 and the role split are recorded there once Spike 2
reports.

### SPIKE 2 — harness fuzzing: **NOT ADOPTED** (rule missed, measured)

Artefacts: mw2-wt branch `mw2-work`, commits 45e9e82e5 +
2044119d7 (`decomp/cwork/mw2/`: RESULTS-MW2.md, mw2_fuzz.py,
mw2_replay.py, fuzz-results.json, replay-results.json,
replay-run.log, seeds/, gv-admit*.log).

Rule (pre-registered): same 20 records, ≤20 CPU-min/record,
≤7 CPU-hours; daemon-green replay scores; **ADOPT if ≥10/20.**

Measured, as printed (replay-run.log):

```
0x081dea30:0x081deaa8 pass block_hit SCORED
0x081e39c4:0x081e39f4 pass no-hit not-scored
0x0821c144:0x0821c198 pass block_hit SCORED
0x08229fe0:0x0822a05a pass block_hit SCORED
0x0822ec34:0x0822ecce pass block_hit SCORED
0x0822ec34:0x0822ece2 pass block_hit SCORED
0x0827f430:0x0827f49e pass block_hit SCORED
0x08282bac:0x08282bd4 fail block_hit not-scored
0x0829bd40:0x0829bd62 pass block_hit SCORED
0x0829bd40:0x0829bd6c pass block_hit SCORED
0x082e1c4c:0x082e22e0 nonreturn block_hit not-scored
0x082eb220:0x082eb234 pass no-hit not-scored
0x082fd7cc:0x082fd85c pass block_hit SCORED
0x08347db0:0x08347e00 pass block_hit SCORED
0x083531d0:0x083531e0 pass block_hit SCORED
replayed 15 seeds, 11 scored
```

**Totals: 9/20 records scored (bar ≥10 — missed by one),
11 newly-exercised blocks.** Loop: 206,148 iterations,
9.05 CPU-min; every record ≤2.60 CPU-min; arm total ≈85
CPU-min incl. daemon infrastructure (cap 420). All 20 read
sets resolved to the access-trace derivation (the formed-
profile fallback was never needed). Daemon admission as
printed (gv-admit-v2d.log): the same 8 parity lines + "fail
probe ok: 36 comparisons, 0 mismatches" + ADMITTED as
Spike 1's, on the in-worktree x86-64-v2 build.

Non-scores classed: 2 loop hits the daemon coverage runner
does not reproduce (0x081e39c4, 0x082eb220 — the loop's
Unicorn hit does not transfer to the daemon harness), 1 hit
with a failing case (0x08282bac, r0 differs), 1 hit that does
not return under the daemon (0x082e1c4c). 7 records produced
no seed at all in ≤2.60 CPU-min each.

**Verdict: NOT ADOPTED** — 9/20 misses the pre-registered
≥10 bar. Recorded as evaluated-and-rejected with its numbers,
in the KB/lemmeknow style; the rejection is of the standing
route, not of the measurement, which is solid (loop and
replay both complete, daemon admitted through the full GV
gate).

### Head-to-head (Spikes 1 vs 2, same 20 records)

| | Spike 1 (symbolic) | Spike 2 (fuzzing) |
|---|---|---|
| Records scored | **14/20** | 9/20 |
| Newly-exercised blocks | **20** | 11 |
| Arm cost, gross (incl. infra) | ≈66 CPU-min | ≈85 CPU-min |
| Blocks / CPU-hour, gross | **≈18** | ≈7.8 |
| Marginal cost (solve/loop+replay only) | ≈1.85 CPU-min | 9.08 CPU-min |
| Blocks / CPU-hour, marginal | **≈649** | ≈73 |

Spike 1 wins on both accountings and is the only arm that
cleared its bar, so the pre-registered both-adopt branch does
not trigger: **the symbolic route is adopted alone.** Record
overlap: 7 records scored by both arms; 7 by Spike 1 only;
2 by Spike 2 only (0x08229fe0, and 0x08347db0 — the record
whose table base lies outside the modelled image, which
fuzzing reached and symbolic modelling could not); 4 by
neither (0x082eb220 — both arms reached the block, neither
replay is green: Spike 1's seed exposes a candidate
divergence there; 0x082e1c4c; 0x081e39c4; 0x081edfc0).
Union coverage if both were run: 16/20 — recorded as the
measured ceiling of the pair, not adopted as a route.

### Environment finding (both arms, programme-level)

The box presented three different CPU-flag sets across VM
reboots (hostsigs 45258db9…, c9b9d560…, ce3fd053…), and each
flip invalidated the `-march=native` ae2run daemon stamps
(GV fail-closed working as designed), while host memory
pressure OOM-killed daemons mid-gate in both arms. The
x86-64-v2 daemon build is the only stamp that survived every
observed hostsig. **Standing recommendation: future
daemon-gated tranches on this box build the v2 variant
first.** (Spike 1's adjudicating binary was the chain
recovery's admitted rebuild under the then-current hostsig;
Spike 2's was the v2 build, admitted in full.)

## Phase 3 — adoption summary

| Survey item | Verdict |
|---|---|
| #1 gate emits the ledger (Spike 4) | **ADOPTED** — gate_report.py + ledger_row.py, tests 5/5, historical match 681/681 |
| #2 Jetset symbolic solving (Spike 1) | **ADOPTED** — 14/20, 20 blocks, ≈1.1 CPU-h gross |
| #4 Fuzzware/afl-unicorn fuzzing (Spike 2) | Rejected — 9/20 vs the ≥10 bar, 11 blocks |
| #5 BSim propagation (Spike 3) | Rejected — 0 proposals ≥0.70, yield 0/30, control 33/34 invisible |
| #3 shifted two-tier build | Rejected (paper) — conflicts with the fixed-segment package format |
| #6 symbol-rich variant first | Rejected (paper) — no such artefact in the corpus; standing note recorded |
| #7 permuter | Rejected (paper) — no eligible near-miss population |
| #8 model-less harvesting | Already adopted in substance (LZ corpus (c); LX §5 extension owned by the LZ line) |
| #9 literal-lift tier | Rejected (paper) — programme-rules conflict |
| #10 Nexmon placement | Paper only — per-file-flag half already in flight as Programme MT |

### Integration note for Task MU (the parent relays this)

The adopted corpus-growth route is **per-record symbolic
solving of the guard condition** (Spike 1's mw1_solve.py
pattern, Z3 over the record's modelled path condition):

1. Work the coverage-partial population in the measured
   order: records at 1–2 uncovered blocks first (the spike's
   class: 14/20 scored, worst record 0.42 min). Seeds are
   ordinary cases in the chain's format — produce them via
   the ft_formed case path and replay through the daemon
   exactly as the spike did (ft_formed.run_case; coverage
   via verify_band._run_cov). Adjudication stays in the
   daemon; the solver emits inputs only.
2. Build the daemon as the **v2 variant first** (see the
   environment finding above) and keep gv_admit's full gate
   before any verdict is taken.
3. Expected non-scores, from the spike's measurement: table
   bases outside the gate segment image (0x08347db0 class —
   needs the table mapped or the record skipped, named);
   modelled equalities with no witness in the flash tables
   (0x081e39c4 class); large records whose path model is
   incomplete (0x082e1c4c, 1,974 B — pass-but-no-hit).
4. **Finding for the conversion line, not MU's corpus work:**
   0x082eb220's solved seed reaches its previously uncovered
   block and the candidate DIVERGES there (daemon replay
   fail). That record's candidate needs a defect look before
   any corpus growth can certify it.
5. Fuzzing is not a standing route (Spike 2, 9/20). Its one
   measured advantage — reaching 0x08347db0, whose guard
   table is unmodelable in-image — is recorded; if MU hits a
   cluster of that class, a fuzz pre-pass for those records
   specifically is a fresh decision with this spike's numbers
   as its evidence, not an MW adoption.

### Landing

RESULTS-MW.md, the two sample files, the Spike 4 tools +
tests, and the three spikes' artefact directories
(decomp/cwork/mw1/, mw2/, mw3/) land on origin/main from the
mw worktrees in one integration commit set, verified by
content. The Spike 4 tools are opt-in (new files only); no
in-flight gate was modified at any point in MW.

### SPIKE 3 — BSim propagation: **REJECTED** (rule not met, measured)

Artefacts: mw3-wt branch `mw3-spike`, commit 46c462946
(`decomp/cwork/mw3/`: QueryBSim.java, query_results.jsonl,
control_results.jsonl, mw3-results.json,
mw3-verification-notes.md). The agent ended without a chat
report; the verdict below is integrated by the coordinator from
its committed artefacts, quoted as printed.

Rule (pre-registered): proposals count only at similarity
≥ 0.70; every proposal verified against the disassembly;
**ADOPT iff verified precision ≥ 80% among ≥0.70 proposals AND
≥ 8/30 verified identifications.**

Measured, as printed in mw3-verification-notes.md:

```
proposals 0 verified 0 precision None yield 0/30
```

DB composition (commit 46c462946 message): BSim H2 DB
(medium_32) over named census functions only — S865 668,
S705 46, S605 48, boot 145 (907 program functions; 2 boot
signature timeouts). Functions were created at census
addresses (the Polypyus handling); signature generation is
proven on both sides (DB listfuncs 670/48/50/146 lines vs
program counts 668/46/48/145; query side signed all 30).

Of the 30 sampled callees, exactly one returned any match at
all (raw line, query_results.jsonl):

```
{"sample":"0x081fcd20","matches":[{"exe":"cm4_s865.bin","name":"alloc_struct_install_handlers","addr":"08240064","sim":0.16531074409372373,"signif":2.7395707582482114}, …]}
```

sim 0.165 — far below the 0.70 proposal threshold. The other
29 returned empty match lists.

Positive control (same query path, same DB): 34 S705 functions
whose decided names also exist in the S865 registry — only
1/34 returned any match (nvdm_cksum_section, its S865 twin at
sim 1.0, raw in control_results.jsonl); 33/34 returned no
matches at all, not even self-matches.

**Verdict: REJECT.** Precision is undefined (0/0) and yield is
0/30 against the ≥8 bar. The mechanism is measured, not a setup
failure: BSim's P-code feature vectors return no nearest
neighbours for this corpus — the functions are call-heavy and
feature-sparse, so even known cross-model twins are
vector-invisible (33/34 control misses). BSim joins BinDiff
(KB) as evaluated-and-rejected for naming propagation on this
firmware, for a different measured reason: KB's tool matched
too loosely (operand-blind), BSim here matches effectively
nothing. The 523-callee naming blockage stays with the
ordinary naming programme (B3) and conversion of the 148.
No names were assigned; no ledger/registry was touched.
