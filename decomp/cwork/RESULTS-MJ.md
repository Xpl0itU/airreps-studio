# RESULTS-MJ — C-vs-Rust performance benchmarks, snapshot 3

**Every figure in this report is an EMULATOR number**:
executed-instruction counts under Unicorn (the ae2run
daemon), measured over the formed case corpus the chain
adjudicated each record with. Instruction counts are
**not hardware cycles** — no Cortex-M4 pipeline, flash
wait-state, or bus timing is modelled anywhere in this
measurement. The headline statistics below carry that
label; do not quote them without it.

## §1 Headline (emulator numbers — see the label above)

Population: **480 records** — every Rust port standing
on origin/main at the as-of commit `62d8b53c9` (Task
IR9 close). Fixed by enumeration, three ways, all
agreeing: the IR..IR9 payload union is 480 keeps (IR
30 + IR2 59 + IR3 60 + IR4 60 + IR5 60 + IR6 60 + IR7
59 + IR8 60 + IR9 32 — the IR series' closing census
of 480 of 485); the tree holds 481 `.rs` files under
`src/rust/`, of which 480 are the union's port sources
and the one extra is `src/rust/shared/mod.rs`, the JD
shared module, not a record port; the ledger names a
Rust source for 448 of the 480 (the 32 IR9 keeps take
their Rust source from the IR9 payload, LB §2 delta 1
unchanged). No port from any other line stands outside
the IR union (ledger check: 0; tree check: only
`shared/mod.rs`). The population reconciles against
the expected 480 exactly, with no difference to name.

Measured into the table: **480 of 480** — zero errors,
zero validation-failed, zero quarantined (snapshot 2:
329 of 329 after a 4-record recovery; snapshot 1: 207
of 209, 2 quarantined). Per-record ratio = (Rust
in-span executed instructions) ÷ (C in-span executed
instructions), totalled over the formed cases both
legs share (case-key intersection; RESULTS-IU §2).
Emulator numbers:

| statistic | ratio RS/C |
|---|---|
| min | 0.0027 |
| p25 | 0.8352 |
| **median** | **1.0629** |
| p75 | 1.1956 |
| max | 3.0 |
| corpus total (56,531,618 C → 42,232,113 RS) | 0.7471 |

Bands: <0.95 → 168 records; 0.95–1.05 → 60;
1.05–1.25 → 170; >1.25 → 82.

Text size over the 480: C 62,352 B → Rust 65,820 B
(+3,468 B, +5.6%).

The bimodal shape persists. The median record (1.0629)
is a small function where rustc's codegen costs ~6%
more instructions. The corpus total (0.7471) is again
carried by the frame-zero family (§3), whose share
keeps diluting as the population grows (97.4% of C
instructions in snapshot 1, 72.7% in snapshot 2,
55.3% here) while the family itself is metrically
frozen: 73 records at ratio 0.6698 — the same family
ratio to four decimals in all three snapshots (0.6696
/ 0.6698 / 0.6698). The snapshot's min is not the
family: it is 0x0834615c at 0.0027, LX's repaired
record (§3). The max is 3.0, held by two
new-population records (0x081d1738, 0x081d7d6e, both
IR7); snapshot 2's max (0x082476bc at 3.135) is gone,
fixed by ME (§3).

## §2 Method — deltas from snapshot 2

The counting route, bands and case-intersection
definition are IU/LB's, unchanged (RESULTS-IU §2,
RESULTS-LB §2). The harness is LB's, extended
(`tools/mj_run.py`, `mj_analyse.py`, `mj2_validate.py`;
rows/captures under `cwork/mj/`). Four deltas, each
forced by the tree moving since snapshot 2:

1. Selection reads the IR..IR9 payloads and the
   ir2..ir9 selection files; IR tables load from the
   ir2..ir6 dirs as in LB plus the ir7/ir8/ir9 merged
   `table-b*.json` files only (the `.part`/`.sel`
   fragments in those dirs are partial runs; the
   merged file is the table of record, and loading
   both would double-count). Verified at build time:
   480 selection rows, 480 IR table rows, 0 missing.
2. The post-IR rewrite excuse set grows by the
   tranches that landed after snapshot 2 and changed
   port internals by design — IV4/IV5/IV6 refactors,
   ME's four port fixes, LX's two port repairs — while
   JD/IT/IT2/LV restatements stay in the zero-delta
   note class (a mismatch there is NOT excused on
   source-change grounds; see delta 4 for the one
   corpus-shape exception).
3. `recover_c_source` first copies the C source from
   the working tree when it still stands there (the
   32 IR9 keeps whose C sources were never deleted —
   their ledger rows still name the C file); the git
   deletion-commit recovery is unchanged otherwise.
   All 480 C sources were recoverable (448 by deletion
   commit, 32 in-tree).
4. An aggregate mismatch confined to the comparable
   field, with the two legs measuring the same
   comparable (lockstep), is recorded in `table_check`
   as **chain corpus drift** instead of failing
   validation — the formed corpus re-formed under the
   post-KZ chain (Task JR's coverage-drift class).
   Verdict, failures, blocks and .text still have to
   match the IR table exactly on the leg in question,
   and the post-IR rewrite excuse keeps precedence on
   the RS leg. This delta fired on exactly 10 records
   (§4); every other record's aggregates match its IR
   table outright or carry a rewrite excuse (54 rows
   carry a `table_check` note in total).

As in LB, snapshot 3 measures each port **as it now
stands** against its IR-era C baseline, so movement on
a rewritten or repaired record attributes that
tranche's effect, not measurement drift. §3 names the
movers with their tranches; §4 separates the one
movement class that is neither — corpus drift.

## §3 Snapshot-2 comparison (emulator numbers)

| statistic | snapshot 2 (329) | snapshot 3 (480) | snapshot 3 over snap2's 329 |
|---|---|---|---|
| min | 0.667 | 0.0027 | 0.0027 |
| p25 | 0.8337 | 0.8352 | 0.8338 |
| median | 1.0597 | 1.0629 | 1.0583 |
| p75 | 1.1865 | 1.1956 | 1.1842 |
| max | 3.135 | 3.0 | 2.5 |
| corpus total | 0.7253 | 0.7471 | 0.7229 |
| text | 44,492 → 46,928 B (+5.5%) | 62,352 → 65,820 B (+5.6%) | 44,492 → 46,868 B (+5.3%) |

329 records are tabled in both snapshots. Band
stability is high: **322 of 329 stayed in their
snapshot-2 band**. The 7 movers, with causes
attributed from the tranche record:

- **ME's four fixes account for three movers and the
  intersection's largest movements.** Snapshot 2's
  named regressions are repaired: 0x082476bc
  **3.135 → 0.8982** (>1.25 → <0.95; snapshot 2's max,
  now below even its snapshot-1 value of 1.1084) and
  0x0823abf4 **1.8571 → 0.8574** (>1.25 → <0.95; back
  to its snapshot-1 level, 0.8604). 0x082075e8
  **1.9997 → 1.2208** (>1.25 → 1.05–1.25). ME's fourth
  record, 0x0821480c, improved 2.3882 → 1.5932 without
  changing band (>1.25 in both). The question LB §8
  left open — whether the v2 restatement programme's
  instruction cost was a pattern or a tail — is
  answered on this evidence: a tail. The three
  regressions were individual port defects, ME fixed
  them as defects, and no other v2-restated record
  moved band upward.
- **LX's two repairs:** 0x0834615c **0.6676 →
  0.0027** (the snapshot's min; band unchanged, <0.95
  in both). The C leg is byte-identical to snapshot
  2's (same recovered source, same 215,782 C
  instructions over the same 35 cases — the IR-era C
  transcribes a literal 2048-byte frame). LX proved
  that transcription a frame-model defect, fixed the
  C first, and re-derived the port (100 B → 84 B
  .text); the re-derived port executes 585
  instructions where the faithful transcription
  executed 144,064. The 0.0027 is the fixed port
  measured against the pre-fix C baseline, which is
  this series' standing semantics; it is a defect
  repair, not an optimisation claim. 0x083439e0 moved
  1.1288 → 1.0870 (same band) under LX's dead-zeroing
  removal.
- **IV5/IV6 refactors (73 records): no band movers.**
  The v2 adoption batches that landed between the
  snapshots changed no intersection record's band;
  their aggregate effect is inside the intersection's
  text figure (Rust .text over the 329 fell 60 B net
  against snapshot 2's build: 46,928 → 46,868 B).
- **IV4 refactors (landed on main after snapshot 2's
  as-of tree was fixed — payload commit 73b866361 is
  a descendant of LB's 536902d18): two movers.**
  0x08299468 **1.1846 → 1.0051** (1.05–1.25 →
  0.95–1.05) and 0x08238dbc **0.9087 → 0.9753**
  (<0.95 → 0.95–1.05). For both, snapshot 3's C leg
  reproduces snapshot 2's exactly (identical case
  keys, identical C counts); only the Rust side
  moved, which is the IV4 rewrites landing.
- **Corpus drift (§4) accounts for the remaining two
  movers:** 0x081ec024 **1.0046 → 1.2406** (0.95–1.05
  → 1.05–1.25) and 0x081fcf2c **0.7641 → 0.9929**
  (<0.95 → 0.95–1.05). No tranche touched either
  port; their formed corpora re-formed smaller/larger
  under the current chain (35 → 29 and 80 → 89
  comparable cases), and the ratios moved with the
  corpus. These are measurement-basis movements, not
  port movements, and are named as such.

The corpus-total rise across snapshots (0.6785 →
0.7253 → 0.7471) remains a composition effect: the
frame-zero family's C-instruction share dilutes
(97.4% → 72.7% → 55.3%) while its own ratio never
moves (0.6696 / 0.6698 / 0.6698). On snapshot 2's own
329 the total is essentially flat (0.7253 → 0.7229).

**The new population** (the 151 post-IR6 keeps:
IR7 59 + IR8 60 + IR9 32), as its own distribution —
emulator numbers: min 0.6683, p25 0.8643, **median
1.0844**, p75 1.2143, max 3.0; bands 50 / 18 / 53 /
30; corpus total 14,508,370 C → 11,854,138 RS =
0.8171; text 17,860 → 18,952 B (+6.1%). The shape
matches the older population's (snapshot 2's 120 new
records: median 1.0586, corpus 0.7767) with a slightly
higher median and a thinner frame-zero presence (6
records, 14.8% of its C instructions), which is why
its corpus total sits higher. Its two max records
(0x081d1738, 0x081d7d6e, both exactly 3.0) are small
ports whose C counterparts are near-trivial; they are
named here as the population's tail, not classed
further in this snapshot.

## §4 The recovered and drifted records

**Three records errored in the first pass**, all IR8,
all the registry-shape class LB §4 root-caused:
0x081ceac8, 0x081d7508, 0x081e31bc. Their C sources
define pure clean names (`table_bit_mask_apply`,
`bitmask_gated_byte_stores`, `advance_wrapping_cursor`
— no address suffix) and the as-of registry has **no
entries at all** for the three addresses (45 population
records lack registry entries, all IR8; the other 42
define `fn_<addr>` entries and derive without one), so
symbol derivation fell back to `fn_<addr>` and section
extraction found nothing. Fix, LB2's exactly: the
three entries were overlaid into the worktree's
registry file — additive only, for addresses absent
from it, so no other record's derivation can change —
the three records were re-measured through the
unmodified harness, and the registry file was then
restored byte-identical to its committed state
(sha256 `121122b7…` before and after; `git status`
clean; the overlay is recorded in
`mj/registry-overlay.json`). The measured C and Rust
sources are exactly the as-of ones; the registry is
harness metadata for symbol resolution, not a
measured source. Results (emulator numbers):
0x081ceac8 ratio 1.0215 (91 cases, text 72 → 92 B);
0x081d7508 ratio 1.3256 (28 cases, 64 → 58 B);
0x081e31bc ratio 1.0049 (28 cases, 62 → 62 B). All
three pass the harness's internal validation, and
0x081ceac8 is in the §5 production-path sample.

**Ten records drifted corpus** (the §2 delta-4
class): 0x081e05d8 (105 → 93 comparable), 0x081ec024
(35 → 29), 0x081fcf2c (80 → 89), 0x08266534
(134 → 116), 0x0826c8e8 (104 → 97), 0x0826eba0
(104 → 80), 0x08283940 (58 → 79), 0x08353534
(72 → 63), 0x083536a4 (72 → 63), 0x0836173c
(49 → 54). The evidence that this is case-formation
drift and nothing else, per record: verdict, failures
(0), blocks covered/total and .text bytes match the
IR table exactly on both legs; the two legs measure
the *same* new comparable (lockstep — the corpus both
legs share is one corpus); the recovered C sources are
byte-identical to snapshot 2's recoveries; and the
captured case keys are disjoint from snapshot 2's
(the corpus genuinely re-formed — e.g. 0x081ec024:
35 counted cases in LB, 29 in MJ, zero keys in
common, all passing on both chains). Four of the ten
also match a later documented standing exactly
(0x081fcf2c: IV4 recorded 89 comparable on the standing
port; 0x0826eba0 / 0x083536a4 / 0x0836173c: their
IV5/IV6 ledger standings record 80 / 63 / 54). All ten
re-measured deterministically: each reproduced its
first-pass figures exactly on re-run (three times, in
the cases that went through both mop-up rounds). The
drift set is confined to pre-IR7 tables — the IR7/8/9
tables were formed on the current chain generation
and validate outright — which is the expected shape
for a chain-formation change. First-pass rows are
preserved in `mj/mj-rows-pass1.jsonl` and
`mj/mj-rows-mopup1.jsonl`; the final table's rows are
the re-measurements, figures unchanged.

## §5 Validation

Four layers, mirroring RESULTS-IU §3 / RESULTS-LB §5,
plus the daemon-provenance check Task MF's finding
made necessary:

0. **Daemon provenance and liveness (Task MF
   steering).** The numbers were produced by the
   IU/LB counting build of the ae2run daemon
   (`decomp/tools/ae2run/target-iu/release/ae2run`,
   sha256 `70316643…`), copied byte-identical from the
   shared tree into the snapshot worktree and pinned
   per run via `AE2RUN_BIN` — the same build that
   produced snapshots 1 and 2. It is **not** the
   LV-pinned iv4-wt binary (sha `dfbca956…`) that
   RESULTS-MF §2 found dying with SIGILL on this host;
   that binary was never used here. That this build
   executes jobs correctly on the current host is
   proven three ways: (a) the run itself — 480 records
   × 2 legs of real job execution, with the harness's
   internal cross-leg assertions passing on all 480
   (a dead daemon yields driver failures, as in MF's
   discarded first attempt; snapshot 3's first pass
   produced exactly 3 error rows, all root-caused to
   the registry class in §4, none to the daemon);
   (b) cross-validation against known-good recorded
   results, MF's remedy applied to the counting route:
   of the 58 snapshot-2 records with no post-IR
   rewrite touch or note and a done snapshot-2 row,
   **55 reproduce snapshot 2's (C insns, RS insns,
   .text) exactly**, and the 3 exceptions are the
   §4 drift records 0x081fcf2c / 0x08283940 /
   0x08353534, whose .text bytes also match and whose
   counts differ only because their formed corpora
   differ (named, §4) — every record where exact
   reproduction is expected, reproduces; (c) layer 3
   below re-ran 12 records on the daemon's production
   code path with 0 mismatches.
1. **Recomputation.** A 12-record random sample of the
   final rows was recomputed from the raw per-case
   captures in `mj/cap/`: every ratio, instruction
   total and case count matched `mj-benchmarks.json`
   exactly. The full distribution, bands, corpus
   totals and text totals were re-derived from the
   final table by `mj_analyse.py` from
   `mj-rows.jsonl`; §1/§3 figures are its output.
2. **Harness internal validation (all 480).** Per
   record, the counting harness asserts original-side
   counts identical across legs per case, per-case
   statuses identical across legs, and repeated case
   keys consistent. Final table: 0 validation
   failures, 0 errors, 0 quarantines. 54 records carry
   `table_check` notes (post-IR rewrite stale tables
   and the §4 drift class) — expected state, not
   validation failures.
3. **Production-path sample.** `mj2_validate.py`
   (lb2_validate's comparison, unchanged) with the
   daemon pinned to the counting build but IU_COUNT
   unset, so every job takes the daemon's production
   code path: 12 records spanning the ratio range
   (class A exemplar 0x08265674, class C 0x0828ca60,
   class D 0x081f4838 / 0x08210a60, the ME repair
   0x082476bc, the §4-recovered 0x081ceac8, the §4
   drift record 0x081ec024, the LX repair 0x083439e0,
   new-population records 0x08258c5c (IR9) and
   0x081d1738 (IR7, a snapshot max), and the mid-range
   records 0x081cd39c / 0x0827d4c0) — **0 per-case
   status mismatches on both legs of all 12 (834 cases
   × 2 legs = 1,668 leg results)**, and every driver
   aggregate equals the counting run's stored row.
   Artefacts: `mj/mj2-validate-<addr>.json`.

**Open leg, stated plainly:** the cross-binary half
of IU §3 layer 2 — the same sample on a *separately
built* production daemon — did not complete, for the
reason RESULTS-LB §5 recorded: this tree holds no
admitted production daemon on this host, and host
resolution enters the fail-closed recovery cascade.
It was not re-attempted. The cross-binary evidence
remains snapshot 1's (13 records, 0 mismatches,
RESULTS-IU §3); layer 0(b) above adds this snapshot's
own cross-*snapshot* reproduction evidence on the
counting build, and layer 3 covers this snapshot's
measurement binary on its production path. A later
tranche with an admitted production daemon in-tree
can close the leg by running `tools/lb_validate.py`
unchanged.

## §6 Status of IU §6's pattern-fix list (from the artefacts)

- **F1 (class C, `-C force-frame-pointers=no` in the
  port recipe): NOT adopted.** The recipe in
  `fw_opt_driver_rs.py` contains no such flag, and the
  class-C pair measures exactly what it measured in
  snapshots 1 and 2: 0x0828ca60 = 2.5, 0x08294d14 =
  2.5. The trivial-leaf tax stands, third snapshot
  running.
- **F2 (class D, hoist fixed addresses into a `let`
  before loops): no recipe-level adoption; no
  movement.** Four of IU's five class-D members are
  unchanged to four decimals (0x081f4838 2.3487,
  0x0820f2dc 2.2161, 0x08210a60 2.0226, 0x082e28c4
  1.9705 — the last being IV3's snapshot-2
  improvement, held). The fifth, 0x08266534, moved
  1.744 → 1.7162, but it is a §4 drift record (corpus
  134 → 116), so the figure is not comparable as an
  F2 observation and is recorded as drift, nothing
  stronger.
- **F3 (opt-level trade): not taken.** The recipe
  still maps the C build's -Os to opt-level=s
  (OPT_MAP in fw_opt_driver_rs.py, unchanged).
- **F4 (class A frame-zero C loop): no action, by
  design.** The family grew 68 → 73 records at the
  identical ratio (0.6698 in snapshots 2 and 3;
  0.6696 in snapshot 1): the new population's C
  sources carry the same volatile byte loop and their
  ports the same running-pointer form. A standing
  property of the C source shape, exactly as IU
  classed it.

Net: F1–F4 are in the same state as at snapshot 2.
The snapshot's real movements are repairs, not recipe
changes: ME closed the v2 programme's three named
regressions, LX closed its two convicted records, and
the remaining band motion is IV4's landing and corpus
drift, both named in §3.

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
nothing stronger. Snapshot 3 adds one more caveat of
its own: for the §4 drift records the corpus itself
changed between snapshots, so their cross-snapshot
ratio differences measure the corpus change, not the
port.

## §8 Evolution (standing series)

Snapshot 3 of the maintainer's standing benchmark
series; snapshots 1 and 2 are RESULTS-IU and
RESULTS-LB. The IR port series is now closed (480 of
485), so this is the first snapshot over the complete
port population, and — unless new ports land — the
last whose population grows. The series standard is
the tooling as committed: the daemon `count` flag,
iu_driver.py, and lb_run.py / lb_analyse.py /
lb_validate.py / lb2_validate.py with mj_run.py /
mj_analyse.py / mj2_validate.py extending them, and
the mj-benchmarks.json format (provenance +
distribution + comparison + per-record table +
outliers + validation_failed + errors).

## §gates (Ship-It, adapted)

(a) Verdict reproduction: §5 layers 0–3 — daemon
    provenance + cross-snapshot reproduction (55 of
    58 exactly, 3 named exceptions), full-table
    recomputation from the raw rows (exact),
    harness internal validation over all 480 records
    (0 failures), production-path sample on 12 records
    (0 mismatches, 1,668 leg results). The
    cross-binary leg is open with its reason stated
    in §5.
(b) Counts re-derived: every figure in §1/§3/§4/§6
    comes from `mj/mj-benchmarks.json`, regenerated by
    mj_analyse.py from mj-rows.jsonl after the §4
    recovery and drift reclassification, and
    independently checked in §5 layer 1; per-case
    detail in `mj/cap/` (both legs, all 480 records).
(c) Sources syntax-checked: MJ changed no shipped
    C/Rust source; the three new tools (mj_run.py,
    mj_analyse.py, mj2_validate.py) compile clean
    (py_compile); the harness scripts are stdlib-only
    Python. The registry overlay of §4 existed only
    for the duration of the recovery re-measurement
    and the validation sample; the file on disk is
    byte-identical to its committed state (sha256
    verified, git status clean).
(d) Name scrub: 0 hits across RESULTS-MJ.md,
    mj-benchmarks.json and the MJ tooling.
(e) Confinement: not run — MJ builds no firmware and
    touches no shipped source; deliverables are
    harness scripts and data. The canonical daemon
    binary was never rebuilt or replaced: the counting
    build was copied byte-identical into the snapshot
    worktree's (git-ignored) target-iu path and pinned
    per run via AE2RUN_BIN.

## Incidents (recorded, none affected a figure)

- The counting run and its monitoring were
  interrupted repeatedly by runtime restarts; the
  rows-file design lost zero completed records — the
  same property IU and LB recorded. One monitoring
  session was lost to a restart and recovered from
  the rows file, which is the record of truth
  throughout.
- The §4 registry overlay existed only for the
  duration of the recovery re-measurement and the
  validation sample; the file on disk is
  byte-identical to its committed state (verified by
  sha256 and git).
