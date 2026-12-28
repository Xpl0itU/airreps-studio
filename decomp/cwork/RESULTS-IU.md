# RESULTS-IU — C-vs-Rust performance benchmarks, snapshot 1

**Every figure in this report is an EMULATOR number**:
executed-instruction counts under Unicorn (the ae2run
daemon), measured over the formed case corpus the chain
adjudicated each record with. Instruction counts are
**not hardware cycles** — no Cortex-M4 pipeline, flash
wait-state, or bus timing is modelled anywhere in this
measurement. The headline statistics below carry that
label; do not quote them without it.

## §1 Headline (emulator numbers — see the label above)

Population: **209 records** integrated as ported when
the measurement ran — IR 30 + IR2 59 + IR3 60 + IR4 60.
Measured into the table: **207**. Two records are
quarantined (§5). IR5's 60 keeps were integrated during
the measurement window, after the population was fixed;
they are listed as unmeasured in iu-benchmarks.json and
are first in line for snapshot 2.

Per-record ratio = (Rust in-span executed instructions)
÷ (C in-span executed instructions), totalled over the
formed cases both legs share (case-key intersection;
§2). Emulator numbers:

| statistic | ratio RS/C |
|---|---|
| min | 0.667 |
| p25 | 0.677 |
| **median** | **1.057** |
| p75 | 1.168 |
| max | 2.500 |
| corpus total (25,666,878 C → 17,415,542 RS) | 0.679 |

Bands: <0.95 → 76 records; 0.95–1.05 → 26; 1.05–1.25 →
74; >1.25 → 31.

The distribution is bimodal, and the two aggregates
answer different questions. The median record (1.057)
is a small function where rustc's codegen costs ~6%
more instructions. The corpus total (0.679) is
dominated by one family: 56 records sit in a tight
0.667 cluster and carry **97.4% of all C-side
instructions** — those are the frame-zeroing records of
§4 class A, where the *C* code is the slow side. Text
size over the same 207 (re-derived by IU's own driver
runs, not copied from the IR tables): C 29,204 B →
Rust 30,820 B (+1,616 B, +5.5%).

## §2 Method — the counting route

fw-opt's driver records executed-instruction counts as
null (RESULTS-IB §6): the formed chain never exposed
them. IU adds the exposure without touching the verdict
path:

- **Daemon** (`decomp/tools/ae2run/src/`): `pair` /
  `pair_batch` jobs accept an opt-in `"count": true`.
  Counting rides the runner's existing per-instruction
  code hook: a counter increments only on the hook's
  executed-in-span branch (the branch that sets the
  arrival tracker) — abstracted callee targets, the
  return sentinel and out-of-span stub pages never
  reach it, so the metric is exactly *instructions
  executed at addresses inside the function's own span*
  (original: [lo, entry+span); candidate: its own
  blob). `formed::run_pair_counted` shares
  `compare_snaps` with the production `run_pair`; the
  original side re-executes instead of reading the
  snapshot cache (a cache hit has no execution to
  count; re-execution is deterministic, so the snapshot
  — and every verdict — is identical). Absent the flag,
  every job kind is the production path, unchanged.
  Built to a scratch target dir and pinned via the
  client's sanctioned `AE2RUN_BIN` route; the canonical
  daemon binary was never rebuilt or replaced.
- **Harness** (`decomp/tools/fw-opt/iu_driver.py`,
  `decomp/cwork/tools/iu_run.py`): per record, the
  standing drivers run both legs (C via fw_opt_driver.py
  on the record's readable C source — recovered from
  git at its deletion commit, since a keep's C source
  leaves the tree; Rust via fw_opt_driver_rs.py on the
  ledger's Rust source) with a capture wrapper on the
  daemon client that records every pair case (key =
  case no + regs + scratch digest) with its status and
  per-side counts. Ratios are computed over the two
  legs' case-key intersection. Per record the harness
  also asserts: original-side counts identical across
  legs per case; per-case statuses identical across
  legs; repeated case keys never repeat with different
  counts. Any assertion failure quarantines the record.
- Coverage shape: distinct-PC collection was **not**
  enabled (a hash insert per instruction is not free;
  brief's option 3 is conditional on free). The
  chain's own blocks_covered/blocks_total per record
  (original-side, from the cover jobs) is carried in
  the table instead.

## §3 Validation — the counter must not change verdicts

Three layers, all green:

1. **Population level**: for 207 of 209 records, both
   legs' driver aggregates (verdict, comparable,
   failures, blocks covered/total, candidate .text
   bytes) under the counting daemon equal the IR
   tables' recorded baseline/variant exactly. The 2
   exceptions are §5's quarantined pair — behaviour
   figures equal there too; only .text size moved,
   because Task IV refactored those ports after IR's
   tables were written.
2. **Case level (production daemon)**: 13 records
   spanning the ratio range (0.667 cluster, ~0.9,
   median, ~1.1, 1.5 class, 2.0–2.5 outliers, the
   pilot smoke record) were re-run end-to-end on the
   **production** daemon through iu_validate.py:
   **0 per-case status mismatches** against the
   counting run, on both legs of all 13 (1,846
   captured leg results = 923 cases × 2 legs).
   Two of the 13 (0x081ecfe8, 0x08210a60) show the RS
   aggregate differing from the *IR table* on the
   production daemon too — the same post-IR IV-refactor
   staleness as §5, not a counting effect: production
   and counting runs agree with each other.
3. **Self-check**: counting was exercised on/off
   through the smoke record (0x081dbf6c) before the
   population run; statuses identical, counts present
   only when requested.

## §4 Outlier cause classes (from disassembly + sources)

Investigated individually: 0x08265674 (class A),
0x081ecfe8 (B), 0x0828ca60 (C), 0x081f4838 /
0x08210a60 / 0x082e28c4 (D), plus static histograms
for the class exemplars (`decomp/cwork/iu/obj/`).
Remaining outliers are classed by the same measured
signature and marked (shape).

**Class A — the C side is slow (56 records, ratios
0.667–0.75; the reverse outliers).** These records
zero a 1024-byte frame with the IJ-prescribed volatile
byte loop. Per byte, GCC's -Os codegen executes 6
instructions (it recomputes `sp + index` into a fresh
pointer every iteration: add.w / adds / cmp / bne /
strb / b) where rustc executes 4 (running induction
pointer: strb / adds / cmp / bne). 6:4 = the observed
0.667, to the third decimal on the exemplars
(0x08265674: C 6,163/case ≈ 1025×6 + 13; RS 4,111 ≈
1024×4 + 15). (a) inherent — a compiler codegen
difference on identical source shape; the Rust ports
are the efficient side and there is nothing to fix in
them.

**Class B — rustc branch/epilogue style on small
blocky functions (most of the 1.25–1.61 band; 24 of
the 31 high outliers, shape-classed).** GCC lowers
null tests to cbz/cbnz and shares one epilogue; rustc
at opt-level=s emits cmp + branch pairs and duplicates
the pop epilogue per exit block (checked_decrement_
word: RS pop ×4 vs C ×1 static; 9 → ~14 insns/case
dynamic). (a) inherent to the recipe's opt-level=s
lowering; the only lever is the recipe's opt level
itself (fix list F3).

**Class C — trivial-leaf tax (0x0828ca60 and
0x08294d14, both ratio 2.5).** The C candidate is a
2-instruction constant return (literal-pool ldr +
bx lr). The Rust port executes 5: push {r7, lr} +
movw + movt + pop + bx — rustc's frame-pointer
prologue and movw/movt constant materialisation for a
function whose body is the literal `0x0832DD9A`.
(b) fixable pattern — F1.

**Class D — fixed-address rematerialisation in
init/search loops (0x081f4838 2.35, 0x082e28c4 2.40,
0x0820f2dc 2.22, 0x08210a60 2.02, 0x08266534 1.74).**
Where C hoists a table/record base address with one
literal-pool ldr, the ports re-derive fixed addresses
from u32 literals — movw+movt pairs (static movt +3
vs C on all three histogrammed members) — and stage
record fields through extra mov/str steps. Inside a
loop that is +2 instructions per iteration. Mixed:
the rematerialisation is (b) fixable in the source
(F2); the staging is (a) rustc codegen style.

**Quarantined pair** (§5): 0x082ee9f8 (ratio 2.69)
and 0x0835ead4 (1.25) are measured but excluded —
their sources are Task IV's refactors, not the IR
ports the tables describe; classing them against the
IR-era C baseline would misattribute IV's changes to
the port. Their ratios are recorded here for the
snapshot-2 comparison, nothing more.

## §5 Quarantine and accounting

209 population − 207 tabled = 2, both
validation-flagged by the harness for exactly one
reason: the RS leg's re-derived .text bytes differ
from the IR table (0x082ee9f8: 92 vs 58;
0x0835ead4: 74 vs 92) because Task IV rewrote those
ports after IR measured them. Every behaviour figure
(verdict, comparable, failures, blocks) reproduces
exactly, and their instruction counts were measured
cleanly (per-case orig/status cross-checks pass);
they are excluded from §1's distribution so the
headline rests only on records whose full figure set
validates against the IR record, and they are listed
in iu-benchmarks.json under `validation_failed` with
their ratios in this section. No record errored out
of the population: transient driver failures during
the run (compile terminations under box contention,
files briefly missing while Task IT/IV renamed them)
were all resolved by re-runs against the final tree —
0x0833bed8's C leg, the last one, passes solo and in
the harness.

## §6 Pattern-fix list (for IV / the IR series — IU
changed no shipped source)

- **F1 (class C)**: add `-C force-frame-pointers=no`
  to the port recipe in
  `fw_opt_driver_rs.rust_compile`, re-gate a sample of
  leaf ports on exact holds before adopting. Expected:
  removes the push {r7, lr}/pop tax on leaves (5 → 3
  insns on constant returns; movw/movt vs literal pool
  remains).
- **F2 (class D)**: when a port loops over a fixed
  table/record address, hoist the address into a `let`
  raw pointer bound **before** the loop; never
  re-derive it from a u32 literal inside the loop
  body. Removes the per-iteration movw+movt pair.
- **F3 (class B)**: the opt-level=s recipe mirrors
  the C build's -Os. If a future recipe change is
  ever considered, measure opt-level=2 on the class-B
  population with this harness before adopting —
  expected smaller instruction counts, larger .text;
  a programme trade-off, not a defect fix.
- **F4 (class A)**: no Rust-side action. If the C
  tree is ever re-baselined, the frame-zeroing
  prelude is where GCC's 6-vs-4 per-byte difference
  lives (a running-pointer form of the loop in C
  source is the candidate change — the standing C
  sources are frozen standings, so this is a note,
  not a recommendation to reopen them).

## §7 What these numbers do NOT measure

Executed-instruction counts under Unicorn are a
*work* metric, not a *time* metric. On real CM4
silicon: instructions take 1–3+ cycles depending on
the instruction and pipeline interlocks; loads and
stores to flash vs SRAM differ; flash wait states at
the part's clock stretch fetch; the emulator's
abstracted callees return in zero instructions where
real callees execute bodies (identically abstracted
on both sides here, so ratios are internally
consistent, but absolute counts are not predictions
of on-device totals); and the formed corpus is the
chain's case set, not a field workload. A ratio of
1.05 in this report means "5% more instructions
executed in emulation over the proof corpus" —
nothing stronger.

## §8 Evolution (standing series)

This is **snapshot 1** of the maintainer's standing
benchmark series. Baseline for evolution: the IR
pilot reported size only (C .text 6,550 B → Rust
7,120 B over its 30; IU's re-derived size over the
207 tabled records: 29,204 → 30,820 B, +5.5%).
**Instruction-count evolution starts at snapshot 2**
— there is no earlier instruction baseline to compare
against, and none is reconstructed here. The series
standard is the tooling as committed: the daemon
`count` flag, iu_driver.py, iu_run.py, iu_validate.py,
iu_analyse.py, and the iu-benchmarks.json format
(provenance + distribution + per-record table +
outliers + unmeasured + validation_failed), re-runnable
unchanged by later snapshot tranches. IR5's 60 keeps
(head §1) are snapshot 2's first population addition.

## §gates (Ship-It, adapted)

(a) Verdict reproduction: §3 layers 1–3 — population
aggregates vs IR tables (207/209 exact, 2 explained),
production-daemon per-case statuses on 13 records
(0 mismatches), counting on/off self-check.
(b) Counts re-derived: every figure in §1/§4 comes
from `iu-benchmarks.json`, regenerated by
iu_analyse.py from iu-rows.jsonl; per-case detail in
`decomp/cwork/iu/cap/` (both legs, all 209 records).
(c) Sources syntax-checked: not applicable — IU
changed no shipped C/Rust source; the daemon change
compiles clean (`cargo build --release`, warnings
only, pre-existing) and the harness is stdlib-only
Python.
(d) Name scrub: 0 hits across all IU files.
(e) Confinement: not run — IU builds no firmware and
touches no shipped source; the deliverables are a
default-off daemon measurement flag (production jobs
without `"count"` are byte-identical in behaviour),
harness scripts, and data. The canonical daemon
binary was never rebuilt: the counting build lives in
`decomp/tools/ae2run/target-iu/` and was pinned per
run via AE2RUN_BIN.

## Incidents (recorded, none affected a figure)

- The measurement runner was killed three times by
  runtime restarts mid-population; the rows-file
  design lost zero completed records (each relaunch
  resumed from iu-rows.jsonl).
- Task IT/IV renamed and refactored Rust sources
  concurrently: several records errored transiently
  on missing/renamed files and were re-measured
  against the final tree; two records' post-IR
  refactors are the §5 quarantine.
- The production-validation batch took OOM kills in
  child processes under multi-tranche memory
  pressure; all 13 sample records' validation files
  were written and are committed.
