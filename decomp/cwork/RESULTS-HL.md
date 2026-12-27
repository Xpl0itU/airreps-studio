# RESULTS-HL — the last 5 undecidable divergence records, decided

Population: the 5 class-(d) records named by RESULTS-HE (GX's 53 + HB's 3
undecidables, minus the 51 HE convicted): 0x081ca76c (second case),
0x08223954, 0x0824cec0, 0x0824f230 (the HB trio), 0x08301ef8.
All 5 end convicted into a class with evidence. No promotions:
**S865 headline unchanged — 7,218 in C of 11,228 active census (64.3%)**,
422 rows dissolved. Two records' verdicts improve (FAIL → coverage-partial,
non-completion → coverage-partial); both stay asm.

Daemon rules held: every adjudication verdict came from the wired ae2run
daemon (hl_readjudicate / hl_exp2 evidence mode); Python was used only in
self-declaring ground-truth gate harnesses for trace/evidence capture
(GX/HE precedent).

## Conviction table

| record | class | one-line mechanism |
|---|---|---|
| 0x081ca76c | **(a) candidate defect** | gen_band flag model: non-S `adc` rendered as flag-setting, clobbering the modelled C a later `bhs` consumes |
| 0x08223954 | (c) compare-environment | joint ('S',…) stack-arg draws never delivered into the candidate's relativised frame |
| 0x0824cec0 | (c) input-model artefact | drawn gated byte decoupled from its producer (callee writes arg1's low byte); evidenced run passes |
| 0x0824f230 | (c) compare-environment ×2 | veneer "return" is a global byte getter (real return 0, not the drawn 0x20); plus the same S-draw delivery gap |
| 0x08301ef8 | (c) compare-environment | callees scan desync at a literal pool → undeclared target inside the candidate blob → fixed-point cycle; chain fix applied |

## Experiment 1 — 0x081ca76c, standalone helper differential

Harness `tools/hl_exp1.py` (gate), trace `hl-exp1-trace.json`. The GX case
(arg3=0, pointer-drawn buffers at 0x30003800/0x30003c00/0x30004000, values
used as scalars) re-captured in the GU configuration; both sides traced.

- Entries identical; exits reproduce exactly (orig r0=0xff4bf712,
  cand r0=0xfffff000).
- Split pinpointed: the original `adc r4, r4, #0xfd` at 0x081ca7ca is
  **non-flag-setting** (trace APSR 0x20000000 before and after); the
  `bhs` at 0x081ca7d2 reads C=1 from the cmp/cmpeq pair at
  0x081ca7c4/0x081ca7c6 and skips the divisor shift at 0x081ca7d4.
- The render's adc block models the adc as flag-setting and replaces its
  modelled fC with the adc carry-out (0), so the candidate executes the
  shift: the divisor is shifted twice (original once), and the loop-head
  working sets realign one shift apart from then on.
- **This is the programme's first true candidate-source conviction**: a
  gen_band render flag-model defect pattern (non-S arithmetic modelled
  as flag-setting, clobbering a flag a later branch consumes). GX's named
  suspect (the render's hand-modelled flag state) is convicted for this
  second case after being exonerated for the first.
- Fix (targeted, `hl-gen/fn_081ca76c__081ca76c.c`): the adc block
  preserves fN/fZ/fC/fV; value semantics unchanged. A sibling non-S
  `adc.w r1` near the exit carries the same pattern but no flag consumer
  follows it — noted, left alone.
- Daemon re-adjudication (`hl_readjudicate.py prior`, GU config):
  **FAIL → coverage-partial, 35 comparable (was 28), 0 failures,
  10/12 blocks.** Not a promotion (2 blocks uncovered).

## Experiment 2 — the HB trio, caller-executed slot values

### What was attempted first (the named route)

Caller harvest per the brief: adjudicate each real caller (oracle
extents + ledger call graph; one BL site per caller) and harvest regs +
stack at the site; plus a direct drive of the real caller code (base
formed case + bounded entry-register scalar sweep). **Result: 0 call-site
hits across all six callers** (`hl-exp2-harvest.json`). The callers are
barely reachable under the chain's case models — e.g. caller 0x0824f324
covers 3/27 blocks in its own adjudication (a TBB dispatcher on r1 whose
arms the formed cases never enter). The harvest route is blocked by
caller reachability, so the two callee-coupled records were decided by
linked original runs (real callee bytes) in the failing cases' own
constructed environments (`tools/hl_exp2c.py`, `hl-exp2-linked.json`),
and 0x08223954 by a direct pair run + a static slice of all four sites.

### 0x0824cec0 — convicted (c), evidenced run passes

- The gated byte at entry−0x12 is written by the target's own callee
  0x08252500 (12 B: `cbz r1 / strb r0,[r1] / cbz r2 / lsrs r0,#16 /
  strb r0,[r2]`): byte = arg1 & 0xff, sibling byte at −0x11 =
  (arg1 >> 16) & 0xff. Standalone sweep of the callee over 7 arg1
  values: exact on every one.
- Linked original run in the failing case's environment
  (arg1 = 0x30003c00): the gate reads bytes (0, 0). The drawn 0x3 is
  decoupled from arg1.
- Daemon evidenced re-adjudication (failing case captured from a live
  adjudication; draws replaced by the produced bytes):
  **pass** (`hl-exp2-evidence.json`).
- The unmodified adjudication still draws the byte independently, so
  the record stays asm; fix named in the payload (couple callee-store
  draws to the producing register's value in the solver).

### 0x0824f230 — convicted (c), two layers

- Linked run (real callee 0x08255704 + real veneer body 0x08221b84,
  entered via the `lo` floor) in the failing case's environment: the
  callee produces the drawn slot words **exactly** (w@−0x20 = 1,
  w@−0x1c = 0x56) — those draws were realisable. The veneer body is a
  6-byte global byte getter (`ldr r3,[pc,#4]; ldrb r0,[r3,#0x1c];
  bx lr`) that ignores its input; its executed return is **0**, not
  the drawn 0x20. The ret draw is the unrealisable ingredient.
- Daemon evidenced run (slots 1/0x56 + ret 0): **still fails**
  (r0 differs). Traced (`tools/hl_exp2d.py`, `hl-exp2d.json`,
  `hl-dbg8.log`): the original proceeds through both gates in 28
  steps; the candidate reads its relativised frame slot
  ([frame+992], the [sp+0x10] equivalent) as 0 — the ('S',…) poke at
  STACK_ENTRY_SP−32 is never materialised into its frame — and exits
  with r0 = arg1. **The candidate-side S-draw delivery gap.**
- HB's earlier "passing" joint case for this record (slots only, no
  ret draw) is explained: with the veneer unmodelled both sides exit
  with r0 = 0x30003c00 coincidentally.

### 0x08223954 — convicted (c); caller question narrowed statically

- Direct pair run of the failing case (`tools/hl_exp2e.py`,
  `hl-exp2e.json`): original reads the draws (word@+4 = 0,
  word@+8 = 0xffffffff) and returns 2; the candidate reads 0 at both
  slots (same delivery gap) and returns 1.
- Static slice of the four call sites (caller stores to [sp+4]/[sp+8]
  immediately before the BL):
  - 0x082239a0 @0x08223a06: word@+4 = **1** (r5, constant), word@+8 =
    a call return → combo impossible here.
  - 0x08223f6c @0x0822431e: word@+4 = **1**, word@+8 = **1** (strd
    r6,r6 with r6=1) → combo impossible here.
  - 0x08223b58 @0x08223bba: word@+8 = **1** (r1, constant), word@+4 =
    caller r5 → combo realisable iff r5's low byte is 0.
  - 0x08224794 @0x0822483c: word@+8 = **1** (r3, constant), word@+4 =
    caller r7 → combo realisable iff r7's low byte is 0.
- Remaining deciding evidence (named in the payload): the S-draw
  delivery fix + re-adjudication, and a caller execution reaching
  0x08223bba / 0x0822483c settling the two register low bytes.

## Experiment 3 — 0x08301ef8, loop-bound provenance

Harness `tools/hl_exp3.py` (gate), trace `hl-exp3-trace.json`.

- The genuine loop: a nearest-entry search at 0x083022fc–0x08302458.
  Counter sl counts to **r8**, which is the modelled return of callee
  0x8302bc0 (called with r1=5 at 0x0830201e); in the all-zero case the
  abstraction returns 5, the original checks sl = 0..5 (6 visits to
  the check at 0x08302306, 5 iterations) and completes in 442 steps.
  That is the bound's provenance — the original side is sound.
- The candidate never reaches that loop. Its failing-case callees list
  was `[0x83027e4, 0x830281c, 0x8302828, 0x8302b92, 0x8302bc0]` —
  **missing 0x08302880, 0x08302810, 0x08302834**. Root cause:
  `ft_formed._span_callsites` disassembles the span linearly; capstone
  stalls at the literal pool at **0x083021a4** and every later BL is
  missed. Undeclared, the target 0x08302810 falls inside the candidate's
  3,836 B blob, so the candidate executes its own bytes there and
  enters a **fixed-point cycle**: 33-step period, register state
  identical every iteration, 8,867 iterations at the 300,000 cap.
  (HE's "candidate loop at 0x08301f0e" was the candidate's _frame
  byte-clear, 1,025 iterations — not the terminal loop.)
- **Fix applied** (`tools/ft_formed.py`): `_span_callsites` resyncs on
  a stall (skip 2 B and resume). The resync scan reproduces the
  ledger's 8-target call set for this record exactly.
- Daemon re-adjudication: **non-completion → coverage-partial,
  101 comparable, 0 failures, 70/165 blocks.**
- Spot regression under the fuller declaration (daemon): 0x081dadb4,
  0x081fff24, 0x081ca1a8 re-adjudicate coverage-partial with 0
  failures — no adverse movement (the two GX divergence records move
  in the same direction as HE's declaration fix). Noted follow-ups:
  derive callees from gen_band's block map (resync can invent targets
  inside data regions) and a census sweep under the fuller declaration
  (HE's standing caveat).

## §gates (Ship-It)

- (a) Promotion headers vs raw chain output: no promotions. The two
  verdict improvements are taken verbatim from the daemon's raw output
  (`hl-readjudication.json`, written by the re-adjudication driver
  itself): 0x081ca76c coverage-partial 35 comparable 10/12;
  0x08301ef8 coverage-partial 101 comparable 70/165.
- (b) Counts re-derived: payload entries = 5 = the HE class-(d)
  population (56 HE records − 51 convicted by HE = 5; the 5 are
  exactly GX's 0x081ca76c + HB's trio + 0x08301ef8). Comparable/block
  figures above are the daemon outputs, not tranche arithmetic.
  Census: 7,218 of 11,228 (64.3%) before and after — no ledger form
  changes (all 5 stay asm; two stay-reasons update).
- (c) Staged sources syntax-checked: `hl-gen/fn_081ca76c__081ca76c.c`
  was compiled and linked by the chain itself during its daemon
  re-adjudication (the run that produced the 35-comparable result);
  `tools/ft_formed.py` (the resync fix) is exercised by every daemon
  re-adjudication in this tranche, including the 3-record spot
  regression.
- (d) Name-scrub: the maintainer's personal name appears in no HL
  file (payload, RESULTS, tools, traces, hl-gen) — grepped, 0 hits.
- (e) Confinement: no firmware sources are staged by HL (all 5 records
  stay asm; the corrected 0x081ca76c source is a cwork evidence file,
  not a ledger source). The segment confinement build was re-run
  post-integration style on the untouched tree and passes
  (`build_segment.py --model 865 --baseline custom`,
  confinement_pass true).

## Follow-ups named (not HL scope)

1. Generator-level gen_band flag-model fix (non-S arithmetic must not
   touch the modelled flags) + a sweep of renders carrying the pattern
   between a compare and a consuming branch. (From exp 1 — the first
   candidate-source conviction in the programme.)
2. Chain fix: deliver joint ('S',…) draws into the candidate's
   relativised frame (or disable frame relativisation for S-carrying
   joint cases); then re-adjudicate 0x08223954 and 0x0824f230.
3. Solver fix: couple callee-store ('S') draws to the producing
   register's drawn value (0x0824cec0); model global-getter veneers
   (0x81fdb00 class) as global reads, not input-dependent returns.
4. Derive the callees declaration from gen_band's block map instead
   of a raw scan (resync false positives in data regions), and run
   the census sweep of verdicts under the fuller declaration.
5. Caller execution reaching 0x08223bba / 0x0822483c (0x08223954's
   last open question) — needs a caller-reachability lever the chain
   does not currently have.
