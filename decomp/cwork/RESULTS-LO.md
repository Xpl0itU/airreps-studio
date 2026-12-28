# RESULTS-LO — Task LO: bisection of the Rust placed set (JV boot fault)

Date: 2026-12-28. Tree: JV's preserved worktree `~/workspace/airreps/jv-build`
(pristine checkout of origin/main at 1fe4ed48, the tree JV built in).
All builds and packages in this task are internal bisection evidence only.
No v5 package was built for publication, nothing was published, nothing was
flashed.

## 1. Verdict

JV's fault is not one record. **Seven records are convicted**, each proven on
its own singleton placement (one exception noted in §4.5, proven by entry
attribution plus singleton divergence). Removing exactly those seven, the
remaining **226 of 233 placed records** produce a package whose emulator boot
is **identical-or-explained vs stock**:

| | stock | admissible set (s31-minus7) |
|---|---|---|
| stop reason | budget | budget |
| cycles | 50,000,001 | 50,000,001 (budget) |
| instructions | 24,002,595 | 24,002,597 (+2, explained below) |
| end PC | 0x4000920 | 0x4000922 (same poll loop, phase-shifted by the +2) |
| fault events | exactly one: cycle 6,938,006, BusFault read of 0x1c20b608 at PC 0x081e50d2 (a handled host-init probe) | exactly one, byte-identical event (same cycle, address, PC) |
| segment sha256 | — (OFF control `3996c307f25244d3…`) | `82bb25fbb343375ce26921f6179e52003ac43a49acb5ae9889a5f80047351bd3` |
| package sha256 | — | `6e152fe8578707057fdaa2b8a2345c4263ddd6d4861833f47c3b3c535544ab32` |
| confinement | — | PASS |

The +2 instructions are explained, not waived: entry attribution over the
full s31 boot (driver in §6) records exactly **one** placed-span entry in the
entire boot — record 0x08267e78, entered once at its own entry (offset 0) at
cycle 14,072,862 from 0x08268227 — and zero contained-entry entries. The only
placed code the boot executes is that single call; the trajectory is
otherwise cycle-identical to stock (stock's own fault event fires at the
identical cycle), and the executed port's call accounts for the +2
instruction delta and the end-PC phase shift inside the same terminal poll
loop.

**Final admissible placed count: 226 of 233.** The seven convicted records
lose placement (refusal set, named with evidence in
`adjudication-lo.json`), return to unplaced status pending a fix, and keep
their per-record exact-hold standings as gate facts (§5).

## 2. Harness

- Subset mechanism: additive `--rust-subset <json-list>` flag patched into
  the JV worktree's `decomp/tools/build_segment.py` only (JV did not modify
  that file; the patch is uncommitted and confined to the JV worktree).
  Non-subset records are refused by name with the reason "excluded by
  --rust-subset selection (Task LO bisection)" before any compile. Default
  behaviour without the flag is unchanged: step s0 reproduced JV's ON
  segment (`eccbd602e6a8a2c5…`) and JV's faulting package
  (`3b052d60fb276fb11…`) byte-for-byte, and the fault with them.
- Driver `lo_step.py` (LO scratch): subset segment build, package assembly
  through `build_custom_firmware.py`'s own modules with the v5 tag, emulator
  CLI boot (`emulator/cli.ts --pkg --raw --json`). Audits are skipped;
  packages are internal evidence only. Per-step artefacts and the log of
  record (`bisect-log.jsonl`, 44 steps) live in `~/workspace/airreps/lo-scratch/`.
- Trace drivers (JV worktree, uncommitted, additive): `emulator/lo_trace.ts`
  (batch to just before a fault cycle, then single-step with a 2^18 PC ring
  buffer; validated — it reproduces the batched runs' fault events and
  cycles exactly) and `emulator/lo_entries.ts` (full-boot span-entry
  attribution, §4.5/§1).
- Stock baseline (corpus stock package, same CLI): 24,002,595 instructions,
  50,000,001 cycles, budget, end PC 0x4000920, exactly one fault event
  (above). "Identical to stock" in the log means those totals and that
  single event; "identical-or-explained" means the same profile with the
  +2-instruction delta of §1.

## 3. Bisection log

First-fault column: cycle / faulting address. Stock's own event is
6,938,006 / 0x1c20b608.

| step | placed | stop | instructions | first fault | outcome |
|---|---|---|---|---|---|
| s0-full | 233 | fault | 1,085,909 | 1,799,384 / 0xfffffffe | FAULT (lockup) — JV's fault reproduced byte-for-byte |
| s1-suspect-only | 1 | budget | 26,541,909 | 1,799,384 / 0xfffffffe | DIVERGENT — convicts 0x08266534 |
| s2-minus-suspect | 232 | fault | 1,479,467 | 2,502,247 / 0xfffffff1 | FAULT (lockup) — fatal-handler signature |
| s3-h1 | 116 | fault | 1,102,481 | 1,872,173 / 0xfffffff1 | FAULT (lockup) |
| s4-q1 | 58 | fault | 1,102,481 | 1,872,173 / 0xfffffff1 | FAULT (lockup) |
| s5-q1a | 29 | fault | 1,102,481 | 1,872,173 / 0xfffffff1 | FAULT (lockup) |
| s6-q1a1 | 15 | fault | 1,102,481 | 1,872,173 / 0xfffffff1 | FAULT (lockup) |
| s7-b1 | 8 | budget | 23,531,978 | 2,513,651 / 0xfffffff1 | DIVERGENT (survives) |
| s8-c1 | 4 | budget | 24,002,595 | stock event only | identical to stock |
| s9-c2 | 4 | budget | 23,531,978 | 2,513,651 / 0xfffffff1 | DIVERGENT (survives) |
| s10-d1 | 2 | budget | 23,531,978 | 2,513,651 / 0xfffffff1 | DIVERGENT (survives) |
| s11-e1 | 1 | budget | 24,002,595 | stock event only | identical to stock (0x081cf78c clean) |
| s12-e2 | 1 | budget | 23,531,978 | 2,513,651 / 0xfffffff1 | DIVERGENT — convicts 0x081d1138 |
| s13-minus2 | 231 | fault | 2,330,966 | 4,373,578 / 0xfffffb1f | FAULT (lockup) |
| s14-m1 | 115 | fault | 3,105,290 | 6,296,891 / 0x1c20b608 | FAULT (lockup) — stock's event arriving early, then cascade |
| s15-f1 | 1 | budget | 24,055,725 | 6,296,891 / 0x1c20b608 | DIVERGENT (survives) — 0x081de474, see §4.5 |
| s16-f2 | 1 | fault | 3,396,749 | stock event cycle | FAULT (lockup) — convicts 0x081e4fc8 |
| s17-minus3 | 230 | budget | 26,512,506 | 4,373,578 / 0xfffffb1f | DIVERGENT (survives) |
| s18-ram2 | 7 | budget | 23,442,215 | 4,392,623 / 0xfffffb22 | DIVERGENT (survives) |
| s19-0x08339684 | 1 | budget | 23,442,215 | 4,392,623 / 0xfffffb22 | DIVERGENT — convicts 0x08339684 |
| s19-0x0833a06c | 1 | budget | 24,002,595 | stock event only | identical to stock |
| s19-0x0833bed8 | 1 | budget | 24,002,595 | stock event only | identical to stock |
| s19-0x0833cab0 | 1 | budget | 24,002,595 | stock event only | identical to stock |
| s19-0x0833cfc4 | 1 | budget | 24,002,595 | stock event only | identical to stock |
| s19-0x0833f324 | 1 | budget | 24,002,595 | stock event only | identical to stock |
| s19-0x0833fa28 | 1 | budget | 24,002,595 | stock event only | identical to stock |
| s20-minus4 | 229 | budget | 26,374,693 | 6,130,912 / 0x10a | DIVERGENT (survives) |
| s21-minus5 | 228 | budget | 26,226,231 | 6,772,019 / 0x10a | DIVERGENT (survives) |
| s22-h228a | 114 | budget | 24,002,597 | stock event only | identical-or-explained (+2) |
| s23-h228b | 114 | budget | 26,226,231 | 6,772,019 / 0x10a | DIVERGENT — reproduces s21 exactly |
| s24-hb1 | 57 | budget | 24,002,595 | stock event only | identical to stock |
| s25-hb2 | 57 | budget | 26,226,231 | 6,772,019 / 0x10a | DIVERGENT — reproduces s21 exactly |
| s26-hb2a | 29 | budget | 24,002,595 | stock event only | identical to stock |
| s27-hb2b | 28 | budget | 26,226,231 | 6,772,019 / 0x10a | DIVERGENT — reproduces s21 exactly |
| s28-hb2b1 | 14 | budget | 26,226,231 | 6,772,019 / 0x10a | DIVERGENT — reproduces s21 exactly |
| s29-hb2b1a | 7 | budget | 26,226,231 | 6,772,019 / 0x10a | DIVERGENT — reproduces s21 exactly |
| s30-0x083439e0 | 1 | budget | 26,201,227 | 6,149,953 / 0x137b8 | DIVERGENT — convicts 0x083439e0 |
| s30-0x0834460e | 1 | budget | 24,002,595 | stock event only | identical to stock |
| s30-0x0834615c | 1 | budget | 24,090,384 | 7,069,236 / 0xffffffff | DIVERGENT — convicts 0x0834615c |
| s30-0x08346da8 | 1 | budget | 24,002,595 | stock event only | identical to stock |
| s30-0x08346e0c | 1 | budget | 24,002,595 | stock event only | identical to stock |
| s30-0x0834a2cc | 1 | budget | 24,002,595 | stock event only | identical to stock |
| s30-0x0834ae68 | 1 | budget | 24,002,595 | stock event only | identical to stock |
| s31-minus7 | 226 | budget | 24,002,597 | stock event only | **identical-or-explained — admissible set** |

Notes on the log: s2's first attempt was interrupted mid-segment-build by a
service restart and re-run cleanly; s18's boot was interrupted by a service
restart after packaging and was run manually on the preserved package (row
in the log carries the note); the s30 loop was interrupted after four
singletons and resumed for the remaining three. No step's numbers come from
an interrupted run.

## 4. Convicted records

Common mechanism for §4.1–§4.5 (**placement-mechanics defect**): a placed
Rust record's census span straddles the entry of a second, independently
referenced census function. The Rust audit admits exactly one defined text
symbol per port object, so a port cannot carry the contained function as a
separate symbol; placement writes the port's compiled section over the whole
census span and destroys the contained function's head bytes. When the boot
calls the contained entry it lands in the head port's unrelated code with
foreign register state, and the result is a wild access, a corrupted return,
or a fatal-handler invocation, followed (in the full set) by the
exception cascade to the lockup JV saw. **Guard gap**: JC2/JU's displacement
guard A protects entries the C-only build would place (promoted entries) and
other Rust candidates; it does not protect *residue* census entries
(C-semantic only, never placed by the C build) contained in a Rust span.
Every contained victim below is such a residue entry with its own ledger
conversion. Static screening does not bound the class (179 of the 233 spans
contain another census entry; census sizes in this region are unreliable),
so the boot trace is the only arbiter — which is why the convictions below
are each boot-proven, and why §7 recommends a guard extension rather than a
static purge.

### 4.1 0x08266534 — `fn_08266534` (src/rust/fn_08266534.rs, span 180 B)
Contains **0x082665c0** (own census record; C-semantic via
`src/app/0826/app_fn_082665c0.c`, Task FX; a byte-replication helper;
pointer references to 0x082665c1 at 0x0834004c, 0x08340b30, 0x08366584 in
the stock segment). JV's first fault event PC 0x08266588 sits inside this
span: in the placed build it is an `ldrh.w r0, [r1, #-2]` in the head port's
loop. The port's own entry cannot produce the faulting state (its loop base
is set up with a +2/−2 compensation); entering at the contained entry
0x082665c0 lands on the port's post-call re-loop check with the base
register never set (0 in the caller), giving the read of 0xfffffffe, then
PC-0 execution, HardFault, lockup. Singleton (s1): budget reached but
divergent, carrying that exact fault. Segment `189dc6e828c06da4…`,
package `20a8af4b1a7563e1…`.

### 4.2 0x081d1138 — `poll_status_until_clear__081d1138` (span 106 B)
Span covers the head function, its literal pool (0x081d1170–0x081d117c),
and the first 38 B of **0x081d117c** (own census record, census size 96 B
extending past the span end; C-semantic via
`src/app/081d/app_fn_081d117c.c`, Task FX; stock entry is a register-saving
prologue). In the placed build, 0x081d117c onward is the head port's
timeout/error path (log-hub call, then a branch into 0x081d0f54); calling
the contained entry executes that fragment with foreign arguments and
reaches the firmware's fatal handler at **0x08267e20** (identified during
this hunt: on its fatal path it disables interrupts, logs diagnostics, then
deliberately writes 1 to 0xfffffff1 to force a crash — the
`0xfffffff1` unaligned-write event at PC 0x08267e62 is its signature, and
it is the first-fault signature of steps s2–s12). Singleton (s12)
reproduces the fatal-handler invocation exactly (23,531,978 instructions,
end PC 0x14201dec). Segment `c8acd3bce5d58cbe…`, package
`47481dc0568e5916…`. Its pair-mate 0x081cf78c alone (s11) is identical to
stock.

### 4.3 0x081e4fc8 — `report_status_bits__081e4fc8` (span 272 B)
Span contains **two** victims: **0x081e50a0** (6-byte thunk
`ldr r0, [pc,#4]; b.w 0x81cfa84` with literal 0xdeadcafe; own ledger row,
`src/app/081e/app_fn_081e50a0.c`, Task FV) and **0x081e50ac** (a real
function; own ledger row, `src/app/081e/app_fn_081e50ac.c`, Task GC) whose
return instruction at **0x081e50d2 is the PC of stock's own boot fault
event** — the contained function is on the stack when the handled host-init
probe read faults. In the placed build the bytes at 0x081e50a0–0x081e50d8
are the head port's epilogue; the contained call returns through a foreign
frame to PC 0 and locks up. Singleton (s16) reproduces the full lockup at
stock's own event cycle. Segment `63df470c686229b1…`, package
`fd375d1c0125c97b…`.

### 4.4 0x08339684 — `read_field_by_index__08339684` (span 370 B)
A TBB jump-table dispatcher in stock (indices 0..21). The span contains
**0x0833979c** (own census record; C-semantic via
`src/app/0833/app_fn_0833979c.c`, Task GE). The port's head visibly
re-implements the dispatch, including an added range path for indices
22..31 that stock routes to its default case. Singleton (s19) reproduces
the divergent boot of the 7-record RAM-resident group (s18) exactly: a wild
read (0xfffffb22) from RAM-resident code at 0x14202af0 at cycle 4,392,623,
boot surviving on a wrong trajectory (23,442,215 instructions). Which of
the two span-level facts (contained-entry overwrite, dispatch
re-implementation) carries the corruption was not separated; both are
placement-level facts about this span, and the conviction stands on the
singleton reproduction either way. The other six RAM-resident records are
each identical to stock alone (s19 rows). Segment `0f44b86c168a3038…`,
package `ebc62417daebbf29…`.

### 4.5 0x081de474 — `fn_081de474` (src/rust/fn_081de474.rs)
Span contains **0x081de5b4** at offset 320 (own census record; C-semantic
via `src/app/081d/app_fn_081de5b4.c`). Conviction rests on two independent
measurements: (a) singleton placement (s15) boots divergent — 24,055,725
instructions, end PC 0x0826817c, with the stock event arriving at the
shifted cycle 6,296,891; (b) entry attribution over the full 229-record
boot (s20) recorded exactly one placed-span entry in the entire boot: this
span, entered at offset 320 — the contained entry, never the port's own
entry — called 3 times from 0x081ddbe5, first at cycle 2,482,308. In the
229/228 sets the resulting corruption surfaces as the wild-pointer fault at
PC 0x10a (steps s20/s21); the halving chain s23→s29 isolated that signature
to the hb2b1a group, whose singleton sweep then convicted §4.6/§4.7 — the
0x10a signature in the full sets is the combined downstream effect of the
records convicted in §4.5–§4.7, and it is absent from the final set (s31). Segment (s15) `e85be8d580f9a6db…`, package
`f74d04401e736128…`.

### 4.6 0x083439e0 — `fn_083439e0` (src/rust/fn_083439e0.rs, span 148 B)
**Port defect class.** No contained census entry; the placed-byte diff
against stock is confined exactly to the 148-byte span. Singleton (s30)
boots divergent: first non-stock fault is an instruction fetch from
unmapped 0x137b8 at cycle 6,149,953; 26,201,227 instructions total. The
port behaves differently from stock on a boot-exercised path its per-record
corpus did not cover. Segment `9c84a4309a19cc5f…`, package
`69b75179e51c35d4…`.

### 4.7 0x0834615c — `stage_frame_copy__0834615c` (span 100 B)
**Port defect class.** No contained census entry; the placed-byte diff is
confined exactly to the 100-byte span. Singleton (s30) boots divergent:
first non-stock fault is a read of unmapped 0xffffffff at PC 0x081cf754 at
cycle 7,069,236; 24,090,384 instructions total. Same classification as
§4.6. Segment `c712013c8e243996…`, package `1d5449b7cf2bd425…`.

## 5. What the convictions do and do not say

- Each convicted record's **per-record exact-hold standing (C-semantic)
  stands as a gate fact**: its adjudication corpus was generated from the
  head record's own entry and passed; nothing in this task re-runs or
  impugns those corpora. For §4.1–§4.5 the corpora never exercised the
  contained entry at all — the defect lives in placement, not in the port's
  implementation of its own function. For §4.6–§4.7 the corpus evidently
  did not cover the boot-exercised path; that is a corpus-coverage fact,
  recorded here, not a retroactive change to the standing.
- The convictions are **package/placement-level**: the seven records are
  refused placement by name with the evidence above (payload
  `adjudication-lo.json`), and their ports return to unplaced status
  pending a fix. No ledger verdict is demoted by this task; the payload
  rows are restatements that append the conviction to the existing rows.
- The admissible set (226) is proven for the **emulator boot trace only** —
  the same evidence class as JV's gate. It says nothing about hardware,
  and nothing about exercised behaviour beyond the boot trace (the boot
  executes exactly one placed record; the other 225 placements are
  boot-silent in both stock and admissible builds).

## 6. Tooling left behind (all uncommitted, additive)

- `--rust-subset` patch in the JV worktree's `build_segment.py` (§2).
- `~/workspace/airreps/lo-scratch/lo_step.py` — subset build/package/boot
  driver; `~/workspace/airreps/lo-scratch/bisect-log.jsonl` — log of
  record; per-step artefacts under `~/workspace/airreps/lo-scratch/steps/`.
- `emulator/lo_trace.ts` and `emulator/lo_entries.ts` in the JV worktree —
  fault-window single-step tracer and full-boot span-entry attribution.

## 7. Recommendation (for the parent / JV2; not implemented here)

Extend displacement guard A to refuse, by name, any Rust entry whose
audited span contains a census entry that (a) has its own ledger conversion
row and (b) is not reachable solely from within the span. That is the exact
shape of §4.1–§4.5. §4.6–§4.7 are not caught by any placement guard — they
need their ports re-examined against the boot path (or a boot-trace leg in
the per-record gate for records the boot executes). JV2 should build v5
from the 226-record admissible set and carry this report's §1 table as the
boot-trace leg's expected result.

## 8. Gates

- (a) Every number in §1/§3/§4 was re-derived from the raw step artefacts
  (`bisect-log.jsonl` + per-step `boot.json`/`report.json`) in this run;
  the s31 fault event was verified byte-identical to stock's from the two
  `boot.json` files directly.
- (b) Counts: 233 placed (s0) − 7 convicted = 226 admissible (s31 placed
  count from its build report). Refusals in the full build: 36 pre-existing
  (27 named by JU + 9 contained alternates); the 7 convictions are new,
  additional, and named in the payload.
- (c) `adjudication-lo.json` parses as JSON; its 7 rows carry census_row,
  source, verdict and a machine-readable placement block each.
- (d) Name scrub: the deliverables were grepped against the pattern in
  `~/workspace/.scrub-name`; 0 hits. No personal name appears anywhere in
  this report or the payload.
- (e) Confinement: every step's segment build, including s31, reports
  `confinement_pass: true`; s0 reproduces JV's segment and package
  byte-for-byte, anchoring the whole chain to JV's artefacts.
- Nothing was committed, published, or flashed by this task. The v5 build
  itself remains JV2's work, on the 226-record set.
