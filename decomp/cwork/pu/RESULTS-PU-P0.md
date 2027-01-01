# RESULTS-PU-P0 — tooling & emulator improvement programme, Phase 0

Coordinator synthesis of RESULTS-PU-P0A.md (local audit) and
RESULTS-PU-P0B.md (online research), same directory. No tool,
daemon, resolver, or ledger changed. No gate verdicts run.

## Headlines — the surprises first

1. **The boot wall is mostly a wiring defect, not a missing
   model.** The fault fires at cycle 6,938,006 (the ~24.0M
   figure is the cycle budget spent spinning in the fault
   handler afterwards). The faulting read at 0x1c20b608 is a
   wild index-derived pointer: a binary search over a
   registry that reads erased when the boot region is
   unmapped. A source-built registry model already exists
   (`setBootRegion()`) and makes the fault vanish in its
   test — but the acceptance boot leg's entry points never
   call it, so every acceptance run still executes the
   erased configuration. Wiring it in is days of work, not
   a research programme.
2. **Two held artefacts disagree about the fault itself**:
   the acceptance leg reports fault PC 0x081e50d2, the
   fault-model dissection reports 0x081E5A82. Nobody has
   reconciled them. That reconciliation is backlog item 1
   — until it lands, "the boot wall" is two different
   observations wearing one name.
3. **The Rust daemon's tail-exec fix already exists.**
   Written on the oc-fix line, present in pq-wt, and per
   PQ's W3 shard that build is admitted with a 94/94
   shadow. What remains is the normal landing route
   (admission on the production path + verdict sweep),
   which is PQ's to finish — PU does not duplicate it.
   PU's assessment: the code change is small (+102/−6,
   one flag, one pure decode function, 4 tests); the risk
   is admission/hostsig churn, not the code.
4. **The ~608 symbolic-pointer figure could not be
   grounded in-tree.** Nearest documented numbers: 418
   solver attempts (not distinct records) and 156
   coverage-partial stays. The figure is retired until a
   census from the attempt logs proves a real count.
5. **Research found live correctness traps in how we use
   the emulator engine** (P0B §2): host memory writes do
   not invalidate translated blocks without an explicit
   cache call, and a known store-path slowdown (~15× on
   executable-marked pages, mitigated by mapping data
   non-executable) may be taxing every long run. Both are
   checkable in days and either could be silently taxing
   or corrupting results today.
6. **No step-change tool exists for any wall** (P0B,
   all six areas). Every gain on offer is incremental and
   engineering-shaped. The honest surprise is item 1:
   the biggest wall was a call nobody made.

## Wall state, re-verified

| Wall | State | One-line truth |
|---|---|---|
| 1 Boot | Partial | Model exists, unwired into acceptance; fault-PC discrepancy unreconciled; past it sit the NVDM assert + the B-1 accepted unknown (evidence gap) |
| 2 Transport | Absent | No BT/HCI/UART model; seams named exactly (peripheral dispatch, SoC quantum loop, IRQ chain); the IRQ path is armed but sourceless and BASEPRI-masked, so a transport model behind it proves nothing until wall 1 + B-1 move |
| 3 Audio/DSP | Partial | WAV→frame scaffold exists; the ANC processor throws by design on an unmodelled DSP instruction; of 11 DSP modules only #00 was ever entered (no return) and #10 given a 577-insn constructed drive; no audio frame has ever run |
| 4 Formed state | Files landed, chain integration absent | OY's models are on main byte-identical with zero call sites in the standing chain; both wrappers need hand-pinned manual invocation; reachability from a real boot unproven |
| 5 Harness seams | Confirmed | Callee declaration collects BL/BLX only — the tail-target population is the 2,095-record candidate queue + 122 UNKNOWN; formed-case r4–r12 seeding is zeros except 17 records; PH's artefact adjudication reproduced |
| 6 Throughput | Cited, not re-measured | Per-record gate up to 200 s in model mode; cold admission 588 s vs 0.019 s cached (hostsig rotation lapses all cached admissions); top bottlenecks: per-case Python chain overhead, daemon seeded-pathology behaviour, serialised cold-start rebuild+admission |

## Ranked backlog (assurance bought per unit risk)

Each item: wall → assurance → cost/risk → before/after
measurement. Tranches execute in this order unless a
later phase re-ranks with evidence.

1. **Reconcile the fault PC, wire `setBootRegion()` into
   the acceptance boot leg, re-pin the leg.** Wall 1.
   Assurance: the acceptance boot leg stops testing a
   configuration no build ships; every downstream boot
   claim becomes about one named configuration. Cost:
   days. Risk: low (a test that already passes in its own
   harness). Measure: fault cycle/PC before vs after on
   stock + candidate; instructions executed past cycle
   6,938,006; the next honest endpoint named.
2. **Emulator-engine hygiene audit** (P0B §2): verify the
   engine version pin; check translated-block cache
   invalidation after host writes; test non-executable
   data-page mapping on the long boot run. Walls 6, 1.
   Assurance: removes a possible silent-wrongness source
   from every verdict the engine has produced; possible
   large speed-up. Cost: days. Risk: low; any behavioural
   delta gets a before/after control run on a fixed
   sample and is reported, never absorbed silently.
   Measure: boot-run wall time and verdict identity on
   the control sample, before vs after each change.
3. **Tail-target callee declaration** in the formed
   harness: declare B/B.W/BX exit targets, or route
   declaration-blocked records to the relocation gate.
   Wall 5. Assurance: the 0x081cc2ac class stops being
   adjudicated as artefact-by-construction; a named slice
   of the 2,095-record queue becomes honestly gateable.
   Cost: days–weeks. Risk: medium — declaration changes
   can move verdicts, so a fixed-sample control run with
   the delta named is mandatory. Measure: records newly
   gateable; control-sample verdict delta (must be
   explained record by record).
4. **Integrate the OY formed-state models into the
   standing chain** as declared options at the formed
   runner's case entry. Wall 4. Assurance: re-gates stop
   depending on hand-pinned wrappers; the 13+ records
   validated under the models become reproducible by the
   chain itself. Cost: days. Risk: low–medium (option-off
   must be byte-identical behaviour; prove it). Measure:
   the OY-validated set re-run through the integrated
   chain, verdicts identical.
5. **Formed-case entry-state seeding**: give the formed
   runner a declared r4–r12 entry-state family instead of
   zeros, or stamp every formed verdict with the
   zero-seeding limit by name. Wall 5. Assurance: closes
   a known model limit that currently rides silently on
   formed verdicts. Cost: days. Risk: low. Measure:
   verdicts on the control sample under both seedings;
   any movement named.
6. **Boot checkpoint snapshots** (engine COW snapshot +
   context save/restore at staged boot points). Walls 4,
   6, 1. Assurance: gates and experiments start from a
   real reached state instead of a constructed one —
   this is the only route that can ever prove formed-
   state reachability; also collapses repeated boot cost.
   Cost: days–weeks. Risk: medium (snapshot fidelity is
   itself a claim needing a control: resume-vs-continuous
   equivalence on a fixed run). Measure: resume
   equivalence verdict; seconds saved per gate batch.
7. **Fuzzware-method MMIO classification at any window
   that still blocks boot after item 1** (per-access-site
   modelling, guessed sites kept as a named list).
   Wall 1. Assurance: a disciplined way past residual
   peripheral reads without pretending the guesses are
   hardware truth. Cost: days–weeks. Risk: medium — the
   literature's convergent warning (P0B §1) is that an
   unblocking model silently falsifies downstream reads
   of the same window; the named-guess list is the
   mitigation and is non-optional. Measure: instructions
   past the previous endpoint; guess list size.
8. **Coverage-guided corpus generation for the function
   gates** (AFL++ unicorn mode with comparison coverage;
   corpus shared across the differential run). Walls 5,
   6. Assurance: raises comparable-case counts on the
   coverage-partial population with machine-found inputs
   instead of hand steering. Cost: days–weeks. Risk:
   low–medium (inputs are just inputs; verdicts still
   come from the admitted chain). Measure: comparable
   counts before/after on a fixed record sample.
9. **Per-site symbolic queries** (angr in the bounded,
   concretely-seeded shape; solver outputs re-verified
   concretely before use). Walls 5, 1. Assurance: clears
   individual symbolic-pointer blocks that fuzzing
   cannot. Cost: days per site class. Risk: medium
   (lifter fidelity is documented imperfect — concrete
   re-verification is mandatory, not optional). Measure:
   records unblocked, each with a concrete witness.
10. **Transport seam, staged**: byte-pipe peripheral
    model at the named seams + a synthetic peer
    (Bumble-class, if an HCI/UART seam proves real);
    else mock injection at the internal seam. Wall 2.
    Assurance: the first image-level connection scenario
    of any kind. Cost: weeks. Risk: high, and gated on
    items 1 + the B-1 unknown being re-scoped — an HCI
    model behind a masked, idle IRQ path proves nothing.
    Measure: one named scenario executing end-to-end, or
    a minimized statement of the exact missing evidence.
11. **DSP frame-feed harness**: mailbox-level modelling +
    frame-fed function gates with golden-render hashing
    for the modules that can be driven. Wall 3.
    Assurance: partial by construction — the first
    executed payload paths for modules #01–#09.
    Cost: weeks. Risk: medium. Measure: payload
    instructions executed per module, before (0) vs
    after; renders compared by hash, never by ear.
12. **Symbolic-pointer census** (replaces the retired
    ~608): distinct records counted from solver attempt
    logs. Wall 5 bookkeeping. Cost: days. Assurance:
    every later tranche sizes itself against a real
    denominator. Measure: the count itself, with method.

Explicitly not recommended (P0B): QEMU/Renode device
models per peripheral (weeks each, no fidelity gain for
our questions), whole-program symbolic execution
(source-based tools don't apply; wrong-ISA variants
don't transfer), a second emulator for its own sake.

## What Phase 1 will do

Tranche 1 = items 1 + 2 (both days-class, both capable
of changing what every later number means). Item 1's
reconciliation comes first: if the two fault PCs turn
out to be two different faults, the boot work re-plans
before anything is wired.

Token-savers: rtk 51 calls, ctx 3 calls (workers'
counters included; coordinator synthesis was direct
reads of the two shard reports).
