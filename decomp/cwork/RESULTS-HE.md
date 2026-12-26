# RESULTS-HE — instruction-level first-divergence traces for the undecidable divergence population

Population: GX's 53 undecidable records + HB's 3 new FAILs = **56 records**
(`population-he.json`; GX's set derived from the gate-verified GX payload —
RESULTS-GX §4 prose names a different non-completion trio than its payload;
the payload is the record of truth and HE used it: non-completion =
0x081d0074 / 0x08301ef8 / 0x0834a300).

Method: per record, capture the minimal diverging case in its origin
configuration (GX: GU config; HB: GU config + HA_EXT with HB's production
table) inside a self-declaring gate harness (`tools/he_trace.py`,
AE2RUN_GROUND_TRUTH=1 — Python is trace-capture ground truth only, never
an adjudication), re-run both sides with instruction-level tracing
(register file before every in-span instruction + memory-write stream),
and find the first architectural divergence. Conviction tests
(`tools/he_convict.py`) re-run the captured case under three mechanical
hypotheses — (A) fuller extent, (B) out-of-span callees declared,
(C) candidate table materialised — before any manual dive. Every record
carries a class + trace evidence (`he-trace-<addr>.json`, index
`he-traces.json`). Fixes were re-adjudicated on the wired daemon only
(`tools/he_readjudicate.py`).

## Conviction table

| class | count | mechanism |
|---|---|---|
| (a) candidate defect | **0** | none convicted — the programme finding holds |
| (b) original-side behaviour, model built | **11** | entry-LR consumption: the original saves its entry LR (`mov rX, lr`) and stores it; the render's `lr_` was 0 because the records were never declared for the Task FI entry-register model. FY's 7-record declaration never reached the formed chain (its runner owned the set; the daemon shim never sent `entry_regs_addr`) — 0x0833f2ac, an FY record, failed in GX for exactly this |
| (c) extent truncation | **15** | adjudicated span truncates the true body (candidate header + GZ oracle agree); original span-clipped, candidate executes the whole function |
| (c) ext-target-in-blob | **3** | out-of-span direct call targets abstracted for the original but inside the longer candidate blob, so the candidate executes its own bytes there (0x081ca76c: 2,574 beyond-span steps; 0x08301ef8 / 0x0834a300: GX's "candidate non-completion" was this shape) |
| (c) table-not-materialised | **4** | the candidate build extracted only `.text.<symbol>`; its compiler-emitted `.rodata` table was never placed, so the candidate read original-image bytes as its table (0x08228f7c: deciding load reads image byte 0x20 at an address past the blob) |
| (c) escaped frame pointer | **7** | a frame pointer (or its low byte / halfword / masked form) escapes into compared state; the word-aligned FY relativizer refuses each sub-shape by design: masked 1, byte-truncated 3 (incl. sxtb), unaligned store 1, halfword store 1, sp-imbalanced 1 |
| (c) fragment slice | **6** | span contains no return instruction; the original exits by fall-through/abstraction, the standalone render executes the slice's stores with drawn registers. Regeneration at the fuller extent still yields no adjudicable function |
| (c) daemon pair-runner divergence | **6** | the wired daemon FAILs records the Python ground-truth reference adjudicates divergence-free, on drawn extreme cases (all-one / all-zero / arg=0 driving wild addresses at the address-space edges). Convicted head-to-head on 0x082d4fac case 1001 (daemon: r0 differs; reference: pass; with and without HE's callees forwarding — not an HE regression) |
| (c) indirect-call placement | **1** | 0x081d0074: an indirect-call target from image data lies inside the candidate blob but outside the original span; candidate executes overlaid bytes and faults. Fix named, not built (paired per-case indirect-call abstraction) |
| (c) sp-at-abstraction-exit | **1** | 0x08218508: only exit sp differs; the original's run terminates via a call abstraction mid-frame |
| (c) data-as-code | **1** | 0x08340b6c: span bytes are a data table (repeating `movs r0,r0` pattern), just past the dissolved region's bound — flagged as a dissolution candidate for the maintainer (HE does not dissolve unilaterally) |
| (d) still undecidable | **5** | HB trio (jointly drawn stack values; deciding evidence = caller-executed slot values in an in-image caller run) + 0x081ca76c second case (soft-float helper packing path; deciding evidence = standalone helper differential over the drawn operand pair) + 0x08301ef8 (candidate loop; deciding evidence = loop-bound value provenance) |

Total: 56. Promotions: **13**. Verdict improvements (FAIL → coverage-partial
at corrected terms): **16**. Convicted stays: **22**. Undecidable with
named deciding evidence: **5**.

## Fixes built and swept

1. **Callees declaration (class c, ext-target-in-blob).** `ft_formed.run_case`
   now computes the original's out-of-span direct call targets (capstone
   scan incl. IT-predicated forms) and declares them to both runners;
   `ae2run_formed.run_case_rs` forwards them; the daemon's pair job parses
   `"callees"` (it hardcoded an empty list) and `"entry_regs_addr"` (it
   hardcoded None). Daemon rebuilt via build.sh (--pgo + --v2) and
   re-admitted through the GV gate (binary md5 4d540800c2a444c19228f54456305d0a
   in admitted.json). Re-adjudication: 0x0834a300 FAIL → coverage-partial
   (320 comparable, zero failures); 0x081ca76c's captured case passes fully
   (a second case remains — class (d)); 0x08301ef8 remains (class (d)).
2. **Table materialisation (class c2).** `ft_formed._link_extract` places
   the candidate's `.rodata*` sections immediately after its text and
   extracts them at the linked offsets. Re-adjudication: 0x08228f7c,
   0x082aeb40, 0x082f7820 → C-semantic; 0x08339818 → coverage-partial.
3. **Entry-LR declaration (class b).** `ft_formed.ENTRY_LR_RECORDS` is now
   the declaration's single home (FY's 7 + HE's 10 trace-convicted);
   run_case seeds the entry page on both backends. The 10 undeclared
   records' candidates were regenerated with the declaration
   (`tools/he_regen.py`, sources in `he-gen/`). Re-adjudication:
   7 promotions (0x08298b3c, 0x0833f2ac, 0x083466c8, 0x08346810,
   0x08362458, 0x0836248c, 0x083624bc), 2 coverage-partial (0x0833efe4,
   0x0834714c), 2 blocked by the daemon-divergence class (0x08342dd8,
   0x08342ea8 — C-semantic on the Python reference, 5/5 blocks).
4. **Extent corrections (class c-A).** 15 records re-adjudicated at the
   corrected extents on the daemon: 3 promotions (0x081d9bac 82→86,
   0x0828b604 76→160, 0x0828bcd6 92→100), 12 coverage-partial; every
   payload entry carries its `size_correction`. Zero FAILs at the
   corrected extents.

GX's named leads: **0x081ca76c's named suspect (the render's hand-modelled
flag state) is EXONERATED** for the originally failing case — the render
compiled standalone returns the original's exact value (0x91285cd9), and
the case passes fully once callees are declared; the record's remaining
case is a separate soft-float packing divergence (class (d)).
**0x08228f7c** is the table class's worked example (above).

## The daemon-divergence class (new, convicted)

Six records FAIL on the wired daemon while adjudicating divergence-free
on the Python ground-truth reference: 0x0825ceec (Python: coverage-partial
114 comparable, 15/18), 0x082cbe78 (112, 3/34), 0x082d4fac (81, 2/3),
0x08359f4c (Python: C-semantic 36, 6/6), 0x08342dd8 and 0x08342ea8
(Python: C-semantic 36, 5/5 with the HE candidates). Their payload
entries stay asm: no HE verdict rests on a Python adjudication. The fix
belongs to the daemon's pair runner (demand-page / wild-address
semantics at the top page under drawn extreme registers) and requires
the GV admission re-gate (parity + fail probe + mutation battery)
before these records can be re-adjudicated. This class also explains
the four records whose GX diagnoses proved stale in trace capture
(fresh runs produce no failing case on the reference).

## Regression evidence for the chain changes

Spot-check on the new chain, 8 records outside HE's population with
known GX verdicts: 4 GX promotions re-adjudicate C-semantic, 3 GX
coverage-partial stays re-adjudicate coverage-partial — identical.
One change, disclosed: **0x081cad98** (GX coverage-partial) now FAILs a
joint case on BOTH backends (daemon and Python reference agree). The
callees declaration corrected an unsound pass — under the old shape the
candidate executed its own beyond-span bytes at an out-of-span target
and happened to match. The record is outside HE's population; its
ledger verdict should be revisited when it is next adjudicated. The
same caveat applies census-wide in principle: any record whose cases
passed by beyond-span execution may change verdict under the
declaration; a full sweep is follow-up work, not HE scope.

## §gates (Ship-It)

(a) Promotion headers vs raw chain output: all 13 staged headers'
figures re-derived from `he-readjudication.json` — match (the assembler
embeds the raw figures; verified programmatically for every promotion).
(b) Counts re-derived from the raw files: 56 payload entries =
13 promoted + 16 improved stays + 22 convicted stays + 5 undecidable,
recounted from `adjudication-he.json` by class.
(c) Staged sources syntax-checked as a set: the assembler ran
arm-none-eabi-gcc -fsyntax-only on every staged source at staging
(13/13 pass); the confinement build below additionally compiles the
full staged tree.
(d) Name-scrub: no matches for the maintainer's personal name across
the payload, RESULTS, trace/con
...[truncated 1206 chars]