# RESULTS-OY — pushing the emulator further with the new data

Task OY, 2026-12-31. Coordinator report; shard reports
RESULTS-OY-A/B/C/D.md in this directory are the evidence.
Branch `oy-emulator`, base origin/main f17cbfc17. Emulator /
harness / tooling only: nothing flashed, nothing published,
no ledger standing changed (proposals in §6 only), JV4/OV/OW
branches untouched. Privacy: the harvest bundle was used
structurally only; no unit-identifying values in any artefact.

**Headline: both standing walls fell.** The formed-state wall
and the RAM-resident-code wall turned out to share one root —
code the firmware keeps in RAM that the harness seeded with
pseudo-random bytes or abstracted away. With the boot
scatter-load modelled and one exact formed-state constraint
derived, **13 of the 20 pulled/blocker records advanced**
(12 validated under the new tooling, 1 coverage-completed),
2 more are unblocked with their standing twins convicted and
their fixes ready to gate, and the Phase-2 sample measured
the tail-class confirmation rate at **91.7 % (95 % CI
78–97 %)** — the 2,029-record static queue is mostly real
defects, not detector noise.

## §0 Data inventory — what each new item closed

| Data | Gap it closed |
|---|---|
| Harvest (both buds' 8 MB flash, .8) + RESULTS-NH | Proved the RAM copy sources and DSP0 sit in the .8↔.10 identical set (§2 cross-check, §5); settled that the handler gate consumes NO stored/NVDM field (route (ii) eliminated on evidence, Shard A §2) |
| NI delta map | Localised .8↔.10 divergence to one ~192 KB CM4 region; outside it the corpus carries over — the RAM/DSP work above inherits this |
| HCI captures (NF, NN) | Session shapes for Shard C's scenario legs (NR corpus is NN's mechanism at function level; no transport model exists, so captures inform shapes, not executable sessions — §4) |
| JV4 candidate + acceptance artefacts | Shard C re-ran boot/NR/MP/audio legs against the packaged v7 bytes (not build intermediates) |
| Repaired production daemon (cand_addr + tail-exec) + repaired mirror | Every re-gate below ran on the OS-adopted pin md5 `3244bc5e4d067de62ddc5fd1552c4347`; the tail-exec semantics are what make the newly-comparable cases adjudicable at all |
| DSP annex + DSP0 ground truth | §5: static DSP assurance now transfers to the real pair |

## §1 Formed state — the wall was one exact constraint (Shard A)

The handler check behind the wall, derived from the image:
handlers 0x08267dd4 / 0x08267e20 call gate 0x081E4F7A, which
returns 0 **iff the RAM-resident status getter at 0x040019F8,
called with the constant 0, returns exactly 4** (a subsystem
status enum; the audio-init poll sequence in-image shows it
advancing 2 → 3 toward the terminal 4). Under plain call
abstraction the gate body never executes, the handler tests
its own non-null argument, and every case takes the
deliberate-fault path — the stock leg skips, comparable = 0.
The gate reads no stored field, so harvested-state seeding
had nothing to seed; the honest route is **derived
constraint seeding**: a declared `call_model {0x081E4F7A:[0]}`
merged into every case, both legs identically — the standing
Task FJ precedent for these very handlers, generalised.
Prototype: `oy_fndiff.py` (+ `handler_probe.py`, the
mechanism proof: modelled-0 passes, modelled-1 faults).

Per record (fn_diff corpora a+b, production daemon;
baselines reproduce the standing OC/OI tallies exactly):

| Record | Baseline | Under the model | Verdict |
|---|---|---|---|
| 0x081cc2ac | UNTESTABLE, comparable 0 | comparable 233, joint_fail 233/233 | Unblocked; standing unfixed twins **convicted** on every case (OC's fix was reverted; it is transcribed in OC-P1A and can now be gated) |
| 0x081d014c | UNTESTABLE, comparable 0 | unfixed convicted 97/97; **fixed twins IDENTICAL 97/97, joint_fail 0** | **VALIDATED** (fix re-applied from OC-P1A's transcription in a scratch clone) |
| 0x081df6e0 | UNTESTABLE, comparable 0 | comparable 233, joint_fail 233/233 | Unblocked; standing unfixed twins **convicted** (same disposition as 0x081cc2ac) |
| 0x082aeb40 | IDENTICAL 11 (vacuous on the tail arm) | **fixed pair IDENTICAL 210/210, joint_fail 0** | **VALIDATED**. The first proto run exposed why OI stalled: fn_diff resolves this record's C twin from a **stale cache file** (`cwork/lz/csrc/app_fn_082aeb40.c`, the unfixed IJ4 text) while OI's fixed C lives in `src/app/082a/` — a source-resolution defect, named in §3 |
| 0x081e6128 | IDENTICAL 231 (102/105 + 129/130) | **IDENTICAL 234 (104 + 130), joint_fail 0** | **Coverage completed** in the fn_diff lens. The OA-cave relocated-gate leg (blocks 2/4) is still owed before an integrated FIXED claim |
| 0x082d4b00 | a 0/58, b 5 | **unchanged** | Still blocked — and NOT by the handler gate (corrects OC §3's grouping): corpus-a's tail chain 0x082ABC2C → veneer 0x08309150 / 0x082D13DC faults first. Next lever is that veneer chain |
| 0x08361c0c | UNTESTABLE 0 | **unchanged** | Still blocked — NOT the handler gate: stock's tail-executed 0x0835EE90 chain walks from a globals-derived base out of the formed windows. Needs formed globals for that walk, a different seed |

Counts: 7 in scope — 4 fully unblocked, 1 coverage-completed,
2 validated end-to-end, verdicts changed 5/7, 2 unmoved with
minimized non-handler reasons. Not proven: that a real boot
reaches status(0)==4 before these records run — the model
asserts formed state as an environment precondition, exactly
FJ's precedent; the stronger claim needs a boot/RAM dump
(route (i) evidence, still owed).

## §2 RAM-resident code — the boot scatter-load, modelled (Shard B)

The firmware's reset code at 0x081CA000 hand-rolls a
scatter-load (helpers 0x081CA180/0x081CA190, table in the
literal pool at 0x081CA0D4+). Shard B re-derived the full
table from the reset disassembly and verified every triple
against the pool: 6 copy ranges + 6 zero ranges. All five
named targets land in copy ranges — memcpy 0x04000378 ←
flash 0x08342BA0, 0x040006D0, the log fn 0x040039C4,
0x0401F3D8, and ccni_send 0x14201E24 ← flash 0x0833B304 —
each disassembly-verified as the expected function shape.
Harvest cross-check: the copy sources are effectively inside
the .8↔.10 identical set (extents differ 0–40 B total; all
five target prologues byte-identical in .8), so the model
derived from .10 is also the .8 boot RAM image at these
targets.

Prototype: `ram_model.py` builds the boot RAM overlay
{addr: bytes} from the raw image (self-check: pool triples +
Unicorn execution of the built RAM memcpy on 5 cases,
byte-exact); `ram_gate.py` merges the overlay into every
formed case's pokes, both legs identical, per-case pokes win.
Uncovered RAM stays seeded, named: [0x040286F8,0x0402F000),
[0x04030000,0x04800000), [0x14249324,0x14400000), the 0x0
window.

Per record (fn_diff a+b; baseline = standing seeded RAM,
same daemon; "fixed" = OC's recorded fix text re-applied —
the branches carry them reverted; patches in Shard B's
`raw/fix-*.patch`):

| Record | Comparable before → after | Verdict |
|---|---|---|
| 0x0823ca1c | 9 → 234, 0 div / 0 joint | **Validated** on standing sources; the OC fix passes identically too — gate-invisible pair, named |
| 0x0825d514 | 9 → 233, 0 / 0 | **Validated**, same gate-invisibility note |
| 0x0823cce8 | 10 → 237 (1 joint-fail, corpus a) | **Validated** on standing sources; its three F21 flash-tail transcriptions remain gate-invisible — named residue |
| 0x082827a8 | 20/215 both modes | **Validated with residue**: on the comparable set the fix is exact (0/0) where standing twins joint-fail 18/20; the non-comparable residue is a seeded *data* word feeding memcpy length, not RAM code |
| 0x082d901c | 4 → 92 | **Validated (fixed)**; standing twins convicted by the model on every comparable case |
| 0x082deafc | 2 → 84+ | **Validated (fixed)**; standing twins convicted |
| 0x082dec90 | seeded baseline leg wedged (>31 min daemon CPU, killed; OC's with-fix seeded artefact stands as baseline) | **Validated (fixed)**; model run of the same sources finished in 200.5 s — the wedge is seeded-model pathology |
| 0x0833b188 | 4 → 97 | **Validated (fixed)** — both the arg5 forwarding and the RAM tail now gate |
| 0x08309870 | 5 → 97 | **Validated (fixed)** — the faithful form is NEW in this shard (OC never wrote it): C + Rust transfer all args to `ext_14201e24` (ccni_send) and return its result |
| 0x08294340 | 8 → 205, 0 / 0 | **Validated** on its committed OI sources; OI's corpus-a asymmetry was this same mechanism |

Summary: **9 validated, 1 validated-with-residue, 0 blocked,
0 convicted** among the best sources. The model's second
effect matters as much: for five records the *standing*
twins move from untestable to cleanly convicted — seeded RAM
was masking real defects; the OC fixes are what pass.

Limits (Shard B §4): boot state only (runtime-built/patched
RAM unmodelled); 0x042/0x142 alias coherence unmodelled
(harness windows are separate memories; boot state is
correct in both views because the scatter writes both);
uncovered ranges stay seeded (listed above); no evidence of
self-modifying code in the scatter, not proven absent
firmware-wide.

## §3 The pulled population — full account after OY

Universe: OC's 16 PULLED + 1 BLOCKER + OI's 3 PULLED = 20.

- **Validated under the new tooling (12):** 0x081d014c,
  0x082aeb40 (formed model); 0x0823ca1c, 0x0825d514,
  0x0823cce8, 0x082d901c, 0x082deafc, 0x082dec90, 0x0833b188,
  0x08309870, 0x08294340 (RAM model); 0x082827a8
  (validated-with-residue).
- **Coverage completed (1):** 0x081e6128 (fn_diff lens;
  relocated-gate leg still owed).
- **Unblocked, standing twins convicted, fixes ready to
  gate (2):** 0x081cc2ac, 0x081df6e0 (transcriptions in
  OC-P1A).
- **Still blocked, reasons minimized (4):** 0x082d4b00
  (0x082ABC2C veneer chain), 0x08361c0c (0x0835EE90 globals
  walk), 0x081dec34 (call model returning the continuation's
  real return — untouched by this task), 0x08226c14
  (compare-set extension for r3-at-call / stack descriptors
  — untouched).
- **Excluded by design (1):** 0x081d9e5c (placement defect;
  no runner work applies).

**A defect class the shards exposed twice, named for the
parent:** the chain's source resolution does not reliably
reach the fixed sources. fn_diff resolved 0x082aeb40's C
twin from a stale cache while the fix sat in `src/app/`;
Shard C (§4) found the standing main-tree Rust sources of
four v7-placed records diverging from stock while their
OI-fixed forms (what JV4 actually shipped) validate. The
shipped bytes are not convicted — NX-OI and JV4 gated the
fixed forms — but **the tree as it stands would rebuild the
defects**, and any future gate run that resolves sources the
standing way will keep tripping over this. Landing the fix
sources on main (several exist only as branch texts or
re-applied patches) is the single highest-value follow-on.

## §4 Coverage and the Phase-2 queue (Shard C)

Measure (named proxy — block addresses are not emitted by
any tool in tree): a record is covered by a leg if the leg
executed it against stock with ≥1 comparable case;
byte-weighted by ledger size. Denominators recomputed:
D2 (in-C census) = 7,441 records / 800,602 B.

- **Baseline honesty:** the standing formed-gate standings
  "cover" 7,441/7,441 by construction — but they predate the
  repaired runner, so for the tail class that coverage is
  the thing Phase 2 questions. Quoting 100 % without the
  caveat is false assurance; this report does not.
- **Boot leg:** per-record boot coverage is **not
  measurable** (no PC trace; the count is dominated by the
  BusFault-handler spin). The only honest boot statement is
  endpoint equivalence, re-run on all four artefacts this
  task (stock 24,002,595; v5 24,002,669; v7 A/B 24,002,696
  insns; same fault, same endpoint).
- **Session-shaped legs** (function/scenario level; **zero
  BT connection coverage claimed** — no transport model
  exists): NR corpus vs packaged v7 A — control 192/192 +
  212/212 comparable, v7 diverges in-class only (the NR
  fix), +2 records under scenario states the formed corpora
  never present, +404 comparable cases. MagicPairing on the
  packaged v7 module: **93 PASS / 0 FAIL**, byte-bound to the
  build module; stock = module absent (correct). NC audio
  renders vs packaged v7 A: 119/135 clean at the
  formed-profile leg, **16 divergent — flagged, not
  adjudicated** (6 profiles, not a full fn_diff
  adjudication; several are records whose fixes live on
  unmerged branches — §3's disease again). That leg is owed
  a proper adjudication before any verdict is quoted.
- **Phase-2 sample** (rule stated before running; n=51:
  4 placed-relevant exhaustive + 39 stratified-random of the
  2,029 + 8 UNKNOWN-class; production daemon; control
  IDENTICAL [a:35] exact): **40 confirmed-defect, 7
  rendered-clean, 4 untestable.** Random-stratum rate
  **33/36 testable = 91.7 % (Wilson 95 % CI 78.2–97.1 %)** →
  plausibly **~1,590–1,970 of the 2,029** are dynamically
  confirmable tail-class defects (point ~1,860), the ~8 %
  untestable rate included. UNKNOWN stratum: 3/7 confirmed
  (42.9 %, CI 15.8–75.0 %) — the register-indirect class is
  not benign. Failure class: "r0 differs" dominant (139/157
  sampled fail-details) — the dropped tail callee's return
  value; fail density usually near-total where reached.
  Discipline: no per-record verdict beyond the 51; no
  severity claim (reachability on real states stays a
  per-record question); nothing licensed about the 204
  statically-clean or 5,346 no-tail-exit records.
- **Placed stratum (n=4, exhaustive):** 0x0821283c,
  0x0825644c, 0x082b3e56, 0x082d49f8 — C leg passes, the
  **standing main-tree Rust sources fail vs stock** on the
  standing corpora (divergent 59/233, 232/232, 82/82, 82/82).
  Read with §3: JV4 shipped the OI-fixed forms, which NX-OI
  validated; the conviction lands on the tree's standing
  sources, and it is exactly the maintainer's 2026-12-31
  rule (ports checked against stock assembly, not only the
  C twin) failing where the check is run the standing way.

## §5 DSP assurance (Shard D — assessment only)

Bottom line: **the strongest static assurance in the
programme, the weakest dynamic.** Proven: exactly 11 DSP
modules, no 12th, on two independent real-device images;
on-device DSP0 byte-identical to the corpus except the
6-byte build timestamp, so every static DSP result
transfers to the real pair (stronger than CM4, which has
133,459 diffs); a fail-faithful Xtensa core executes the ANC
control path end-to-end and one genuine single-module load
byte-exactly. Not proven: any audio frame has ever run (the
ANC kernel stops at instruction 228 verified / 232
assumption-track); 10 of 11 modules have never executed
their payload paths; per-mode gains exist in no data held;
stream-open load order is unservable from every in-tree
surface; NH's ANC no-transition has three causes the bundle
cannot separate. Every remaining wall (DSP boot at word
0x824D, stream_init at maddn.s, the kernel at 0x601514) is a
vendor-encoding question whose result is dead at every
reached site. Next steps, by kind: emulator — a
task-switching DSP load harness + multi-stream descriptor
drive, per-module constructed drives starting with PEQ on
real state; hardware data — the worn-buds FlyEQ cross-check
retest (settles the no-transition and unlocks host-shadow
per-mode gains); vendor material — TIE definitions / a
symbolised build / a licensed ISS, or a hardware
differential at a consumed-result site (named: the /100
helper at file 0x367BC for A1). One in-tree contradiction
flagged, not fixed: `dspCore.ts`'s header claims boot
reaches "scheduler steady state"; the pinned record says it
stops at instruction 399,892 on 0x824D. The record wins.

## §6 Proposals (not integrated — the standard route)

For the parent's follow-on task, in order:
1. Land the fix sources on main (OC batch texts, OI fixes,
   Shard B's new 0x08309870 form, the fix patches in Shard
   B's `raw/`) and refresh the lz-csrc twin cache — §3's
   defect class closes here, not in any gate.
2. A ledger payload proposing FIXED standings for the 12
   validated records of §3, after an NX-standard independent
   re-validation of exactly those 12 on the landed sources
   under the two new models (the models land as harness
   tooling with this branch: `oy_fndiff.py`,
   `handler_probe.py`, `ram_model.py`, `ram_gate.py`).
3. Gate the transcribed fixes of 0x081cc2ac / 0x081df6e0
   under the formed model (now possible; expected to join
   the validated set or be convicted trying).
4. Adjudicate Shard C's 16 audio divergences properly
   (full fn_diff, per record) before quoting them either way.
5. The Phase-2 campaign over the remaining ~2,078 queue
   records, now justified by a measured 91.7 % rate — with
   the two new models in the harness, since richer formed
   state moves records in both directions.

## §7 Residue — what still cannot be emulated or proven

- Full-image anything beyond the pinned boot endpoint: the
  0x1c20b608 fault wall, no BT/HCI/UART transport, no audio
  stream source/sink — OV's blocked scenarios stay blocked.
  OY moved the function-level walls, not the image-level one.
- status(0)==4's reachability in a real boot (route (i)
  evidence) — the formed model is a declared precondition,
  FJ-precedented, not a boot observation.
- Runtime-formed RAM (init-written handler tables,
  descriptors) and 0x042/0x142 alias coherence.
- 0x082d4b00 and 0x08361c0c, with their minimized chains
  (§1); 0x081dec34's call-model return and 0x08226c14's
  compare set (different harness extensions, untouched).
- Everything in §5's not-proven list on the DSP side.
- The 16 audio divergences: flagged, not adjudicated.

Tooling entry points landed with this branch (for OV/OW to
adopt): `decomp/cwork/oy/oy_fndiff.py` (formed gate-model
wrapper over fn_diff), `handler_probe.py` (mechanism proof),
`ram_model.py` (scatter-load RAM overlay builder +
self-check), `ram_gate.py` (overlay gate wrapper). Shard
raw artefacts: ~/workspace/airreps/oy-scratch/{a,b,c,d}/.

Token-savers: rtk 68 calls, ctx 2 calls
