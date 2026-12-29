# RESULTS-LB — C-vs-Rust performance benchmarks, snapshot 2

**Every figure in this report is an EMULATOR number**:
executed-instruction counts under Unicorn (the ae2run
daemon), measured over the formed case corpus the chain
adjudicated each record with. Instruction counts are
**not hardware cycles** — no Cortex-M4 pipeline, flash
wait-state, or bus timing is modelled anywhere in this
measurement. The headline statistics below carry that
label; do not quote them without it.

Task LB ran the measurement; the run died on a runtime
infrastructure error (database lock timeout) before
writing its report. Task LB2 recovered LB's artefacts
from disk and finished the tranche (§0). LB left no
partial RESULTS-LB.md, so this is the single final
report for the snapshot.

## §0 Recovery accounting (LB2)

Recovered from LB's worktree (`lb-wt`, base commit
`536902d18`, "Task IR6 final") and used as-is after
verification: the full counting run over the
329-record population (`lb/lb-rows.jsonl`, append-only
across LB's half-a / half-b / mopup passes), the
per-leg captures (`lb/cap/`, both legs for every
record), the recovered C sources (`lb/csrc/`, 329
files), and LB's tooling (`tools/lb_run.py`,
`lb_analyse.py`, `lb_validate.py`). Re-run by LB2:
the four population records LB's run left in `error`
(§4 — a symbol-resolution failure, root-caused and
fixed without touching any measured source), the
aggregation (`lb_analyse.py`, regenerated), a
12-record recomputation sample from the raw per-case
rows (§5a), and the production-path validation sample
(§5c). Nothing else was re-measured: LB2's sample
recomputation of LB's stored counts matched exactly
(§5a), so LB's counts stand as measured.

## §1 Headline (emulator numbers — see the label above)

Population: **329 records** — every Rust port keep in
the IR..IR6 payloads (IR 30 + IR2 59 + IR3 60 + IR4 60
+ IR5 60 + IR6 60), fixed at the as-of tree
`536902d18` (Task IR6 final). IX's 10 demo ports are a
subset of the IR union (verified by lb_run at
selection time); the IV3/IV4 keeps are refactors of
ports already in the population, not additions.
Measured into the table: **329 of 329** — zero errors,
zero quarantined (contrast snapshot 1: 207 of 209,
2 quarantined). Per-record ratio = (Rust in-span
executed instructions) ÷ (C in-span executed
instructions), totalled over the formed cases both
legs share (case-key intersection; RESULTS-IU §2).
Emulator numbers:

| statistic | ratio RS/C |
|---|---|
| min | 0.667 |
| p25 | 0.8337 |
| **median** | **1.0597** |
| p75 | 1.1865 |
| max | 3.135 |
| corpus total (40,583,507 C → 29,433,411 RS) | 0.7253 |

Bands: <0.95 → 118 records; 0.95–1.05 → 40;
1.05–1.25 → 116; >1.25 → 55.

Text size over the 329: C 44,492 B → Rust 46,928 B
(+2,436 B, +5.5%).

The distribution keeps snapshot 1's bimodal shape. The
median record (1.0597) is a small function where
rustc's codegen costs ~6% more instructions. The
corpus total (0.7253) is again dominated by the
frame-zero family (§3), but less extremely than in
snapshot 1: the family is 68 records carrying 72.7%
of all C-side instructions (snapshot 1: 56 records,
97.4%), at the same family ratio (0.6698 vs 0.6696).

## §2 Method — deltas from snapshot 1

The counting route, bands and case-intersection
definition are IU's, unchanged (RESULTS-IU §2). Two
deliberate deltas in lb_run, both forced by the tree
moving since snapshot 1:

1. The Rust source of record comes from the ledger
   where it already names the Rust file, else from the
   record's port payload (IR6's 60 rows were not yet
   ledger-integrated when LB ran).
2. An RS-leg aggregate mismatch against the IR-era
   table is a quarantine only when no post-IR rewrite
   payload (IV/IV2/IV3/JU/IX) names the record. For
   rewritten records the IR table is stale by
   construction (RESULTS-IU §5's own quarantine
   explanation), so the mismatch is recorded in the
   row's `table_check` instead. 43 records carry such
   a note. The internal cross-leg validation (original
   counts and per-case statuses identical across legs,
   repeated keys consistent) is unchanged and remains
   the quarantine criterion for every record; in the
   final table it failed zero records.

Snapshot 2 therefore measures each port **as it now
stands** (post-IV/IX rewrites included) against its C
counterpart — the right semantics for an evolution
series, at the cost that snapshot-1→2 movement on a
rewritten record attributes the rewrite tranche's
effect, not measurement drift. §3 names the movers
with their tranches.

## §3 Snapshot-1 comparison (emulator numbers)

| statistic | snapshot 1 (207) | snapshot 2 (329) |
|---|---|---|
| min | 0.667 | 0.667 |
| p25 | 0.6765 | 0.8337 |
| median | 1.0571 | 1.0597 |
| p75 | 1.1682 | 1.1865 |
| max | 2.500 | 3.135 |
| corpus total | 0.6785 | 0.7253 |
| text | 29,204 → 30,820 B (+5.5%) | 44,492 → 46,928 B (+5.5%) |

207 records are tabled in both snapshots. Band
movement on those 207 is nearly nil: **201 stayed in
their snapshot-1 band**; the 6 movers are
0x082476bc (1.05–1.25 → >1.25), 0x082075e8
(1.05–1.25 → >1.25), 0x0823abf4 (<0.95 → >1.25),
0x0820c358 (<0.95 → 0.95–1.05), 0x08299468
(0.95–1.05 → 1.05–1.25) and 0x08238dbc
(0.95–1.05 → <0.95). Every mover carries a
`table_check` stale-table note naming its rewrite
tranche — the movement is the rewrites' measured
effect:

- **0x082476bc: 1.1084 → 3.135** — the snapshot's
  largest single regression and its new max. IX's
  idiom-standard-v2 restatement rewrote the port
  (.text 110 → 158 B); the v2 form executes ~3× the
  C instructions over its 30 cases (C 904 → RS
  2,834). Named here as a fact for the IV/IX line:
  v2 compliance was bought with instructions on this
  record.
- 0x0821480c: 1.3289 → 2.3882 (JU + IX rewrites).
- 0x0823abf4: 0.8604 → 1.8571 (JU + IX; .text
  62 → 98 B).
- 0x082075e8: 1.1526 → 1.9997 (IV3 refactor).
- Improvement: **0x082e28c4: 2.3955 → 1.9705** under
  IV3's refactor (.text 90 → 72 B) — the only class-D
  member whose ratio moved (§6, F2).

The corpus-total rise (0.6785 → 0.7253) is a
composition effect, not a regression: snapshot 1's
total was carried by the frame-zero family at 97.4%
of C instructions; the 120 new records dilute that
share to 72.7% while the family itself is unchanged
(0.6696 → 0.6698). The 120 records new in snapshot 2
(IR5/IR6 keeps, plus IU's 2 quarantined records now
tabled) have the same shape as the original
population: median 1.0586, bands 43 / 15 / 43 / 19,
corpus total 14,914,680 C → 11,584,717 RS = 0.7767,
text 15,164 → 15,998 B.

Snapshot 1's quarantined pair is tabled now, measured
on its current (IV-refactored) sources: 0x082ee9f8 at
2.0147 (snapshot 1's quarantined measurement was
2.6895 against the pre-refactor port) and 0x0835ead4
at 1.2532 (unchanged).

## §4 The four recovered records

LB's passes left 4 of 329 records in `error`, all
IR6: 0x081d7228, 0x081ec024, 0x082e8c66, 0x083445d8.
The C leg failed in ft_formed's `_link_extract`:
"section .text.fn_<addr> empty after VMA link" (and
the prefixed-assembly twin for 0x082e8c66). Root
cause, proven from the tree: these records' C sources
are IJ3/IJ4 readability rewrites defining pure clean
names (`set_register_field_from_arg`,
`list_find_node_by_probe`, `copy_strided_word_pairs`,
`ring_buffer_push_word` — no address suffix), and the
name registry in the as-of tree (`536902d18`) has **no
entries at all** for the four addresses (they were
registered only by the later IT work on main), so
gi_formed's symbol derivation fell back to
`fn_<addr>`, the compiled object carried
`.text.<clean_name>`, and extraction found nothing.
The other 325 records' sources define `fn_<addr>`
entries, address-suffixed names, or registry-covered
clean names, which is why only these four failed.

Fix (LB2): the four entries were copied from
origin/main's current registry into the LB tree's
registry file — additive only, for addresses absent
from it, so no other record's derivation can change —
the four records were re-measured through the
unmodified lb_run, and the registry file was then
restored byte-identical to its committed state (git
diff verified as exactly the overlay, then checked
out). The measured C and Rust sources are exactly the
as-of-IR6 ones; the registry is harness metadata for
symbol resolution, not a measured source. Results
(emulator numbers): 0x081d7228 ratio 1.1071 (35
cases, text 44 → 46 B); 0x081ec024 ratio 1.0046 (35,
42 → 64 B); 0x082e8c66 ratio 0.9082 (7 intersection
cases, 38 → 52 B); 0x083445d8 ratio 0.9276 (36,
46 → 46 B). All four pass the harness's internal
validation and the §5c production-path sample.

## §5 Validation

Three layers, mirroring RESULTS-IU §3:

1. **Recomputation (LB2).** A 12-record random sample
   of LB's stored rows was recomputed from the raw
   per-case captures in lb-rows.jsonl: every ratio,
   instruction total and text figure matched
   lb-benchmarks.json exactly. The full distribution,
   bands, corpus totals and text totals were
   re-derived from the final table independently and
   match §1 to the last digit.
2. **Harness internal validation (all 329).** Per
   record, the counting harness asserts original-side
   counts identical across legs per case, per-case
   statuses identical across legs, and repeated case
   keys consistent. Final table: 0 validation
   failures, 0 quarantines. 43 records carry
   `table_check` stale-table notes (§2) — expected
   post-IR-rewrite state, not validation failures.
3. **Production-path sample (LB2).** lb_validate's
   comparison run with the daemon pinned to the
   counting build but IU_COUNT unset, so every job
   takes the daemon's production code path (RESULTS-IU
   §2: absent the flag, every job kind is the
   production path, unchanged): 12 records spanning
   the ratio range (class A exemplar 0x08265674,
   class C 0x0828ca60, class D 0x081f4838 / 0x08210a60,
   the IX regression 0x082476bc, the ex-quarantined
   0x082ee9f8, the four §4 records, and the mid-range
   records 0x081cd39c / 0x0827d4c0) —
   **0 per-case status mismatches on both legs of all
   12 (694 cases × 2 legs = 1,388 leg results)**, and
   every driver aggregate (cand_text_bytes, blocks
   covered/total) equals the counting run's stored
   row. Artefacts: `lb/lb2-validate-<addr>.json`,
   tool `tools/lb2_validate.py`.

**Open leg, stated plainly:** the cross-binary half
of IU §3 layer 2 — the same sample on a *separately
built* production daemon — did not complete. LB's own
lb_validate process (8-record sample) spent its whole
life queued in the ae2run host recovery cascade: the
LB tree holds no admitted production binary on this
host, the resolver rebuilt the v2 variant (built and
stamped) and was still inside the native PGO rebuild
when a runtime restart killed the process; it left
no output artefacts. The counting-route design's
cross-binary evidence remains snapshot 1's (13
records, 0 mismatches, RESULTS-IU §3), and §5 layer 3
above covers this snapshot's measurement binary on
its production path. A later tranche with an admitted
production daemon in-tree can close this leg by
running `tools/lb_validate.py` unchanged.

## §6 Status of IU §6's pattern-fix list (from the artefacts)

- **F1 (class C, `-C force-frame-pointers=no` in the
  port recipe): NOT adopted.** The measured tree's
  `fw_opt_driver_rs.py` contains no such flag (recipe
  otherwise as IU left it), and the class-C pair
  measures exactly what it measured in snapshot 1:
  0x0828ca60 = 2.5, 0x08294d14 = 2.5. The trivial-leaf
  tax stands; F1's re-gate sample is still the entry
  point if the recipe change is ever taken.
- **F2 (class D, hoist fixed addresses into a `let`
  before loops): no recipe-level adoption; one
  record-level improvement.** Of IU's five class-D
  members, four are unchanged to four decimals
  (0x081f4838 2.3487, 0x0820f2dc 2.2161, 0x08210a60
  2.0226, 0x08266534 1.744) and 0x082e28c4 improved
  2.3955 → 1.9705 under IV3's v2 refactor. No
  artefact attributes that improvement to the F2
  pattern specifically; it is recorded as an IV3
  refactor effect, nothing stronger.
- **F3 (opt-level trade): not taken.** The recipe
  still maps the C build's -Os to opt-level=s
  (OPT_MAP in fw_opt_driver_rs.py, unchanged). It
  remains a measured programme trade-off note, not a
  defect.
- **F4 (class A frame-zero C loop): no action, by
  design.** The family grew 56 → 68 records at the
  same ratio (0.6696 → 0.6698): IR5/IR6's new C
  sources carry the same volatile byte loop and their
  ports the same running-pointer form. The 6-vs-4
  per-byte codegen difference is a standing property
  of the C source shape, exactly as IU classed it.

Net: none of F1–F4 changed state between snapshots;
the only class movement is IV3's on 0x082e28c4 and
the IX regressions named in §3, which are the v2
restatement programme's measured cost on three
records — flagged here for that programme, not
adjusted in this snapshot (IU/LB change no shipped
source).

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

Snapshot 2 of the maintainer's standing benchmark
series; snapshot 1 is RESULTS-IU. The series standard
is the tooling as committed: the daemon `count` flag,
iu_driver.py, and now lb_run.py / lb_analyse.py /
lb_validate.py / lb2_validate.py with the
lb-benchmarks.json format (provenance + distribution
+ comparison + per-record table + outliers +
validation_failed + errors).

Growth since this snapshot's as-of commit (stated,
not measured here): IR7 (60 keeps) and IR8 (60 keeps)
have since landed, IV5/IV6 re-refactored 99
already-ported records to idiom standard v2, and the
IT2/LV naming migrations renamed sources across the
tree. Snapshot 3's population will be fixed from the
payloads current when it runs; on the §3 evidence its
most interesting question is whether the v2
restatement programme's instruction cost (three named
regressions here) is a pattern or a tail.

## §gates (Ship-It, adapted)

(a) Verdict reproduction: §5 layers 1–3 — full-table
    recomputation from the raw rows (exact),
    harness internal validation over all 329 records
    (0 failures), production-path sample on 12 records
    (0 mismatches, 1,388 leg results). The cross-binary
    leg is open with its reason stated in §5.
(b) Counts re-derived: every figure in §1/§3/§4/§6
    comes from `lb/lb-benchmarks.json`, regenerated by
    lb_analyse.py from lb-rows.jsonl after the §4
    recovery, and independently re-derived by LB2
    (§5 layer 1); per-case detail in `lb/cap/` (both
    legs, all 329 records).
(c) Sources syntax-checked: LB/LB2 changed no shipped
    C/Rust source; the one new tool (lb2_validate.py)
    compiles clean (py_compile); the harness scripts
    are stdlib-only Python.
(d) Name scrub: 0 hits across RESULTS-LB.md,
    lb-benchmarks.json and the LB/LB2 tooling.
(e) Confinement: not run — LB builds no firmware and
    touches no shipped source; deliverables are
    harness scripts and data. The canonical daemon
    binary was never rebuilt or replaced by LB2: the
    counting build lives in
    `decomp/tools/ae2run/target-iu/` and was pinned
    per run via AE2RUN_BIN. (The host resolver's own
    recovery builds in target-v2/ and target/ were
    triggered by LB's lb_validate run, not by LB2,
    and are the resolver's designed behaviour.)

## Incidents (recorded, none affected a figure)

- Task LB's coordinator died on a runtime
  infrastructure error (database lock timeout) after
  the measurement completed but before any report;
  LB2 recovered the tranche from the worktree (§0).
- LB's counting passes were themselves interrupted
  repeatedly (OOM kills and restarts are visible in
  the run logs); the rows-file design lost zero
  completed records — the same property IU recorded.
- LB2 briefly ran a second lb_validate sample
  concurrently with LB's still-living one; the
  duplicate was killed on discovery, before either
  wrote output, and LB2's sample was re-scoped to the
  non-colliding lb2_validate route (§5).
- The §4 registry overlay existed only for the
  duration of the recovery re-measurement and the
  validation sample; the file on disk is byte-identical
  to its committed state (verified by git).
