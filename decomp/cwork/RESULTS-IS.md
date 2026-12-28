# RESULTS — Task IS: function-naming standard + safe rename mechanics + first application

Date: 2026-12-28. Tree: fork-rewrite, branch main. Population: S865
records already readability-rewritten by Tasks IJ–IJ4 (485 ledger
keeps). All figures below are re-derived from the raw artefacts in
`decomp/cwork/is/` (see §gates).

## 1. Mechanics proof

**The blocker, measured.** fw-opt's Rust driver derives the entry
symbol once from the shipped source (`entry_symbol()`,
`decomp/tools/fw-opt/src/main.rs`) and passes that same symbol for
both its baseline and variant adjudications. A variant whose entry
is renamed therefore aborts: job `decomp/cwork/is/proof-var-job.json`
for 0x081ceac8 failed with `RuntimeError: section
.text.fn_081ceac8 empty/not found in object` (cprobe.py section
lookup), because the swapped-in variant defines
`table_bit_mask_apply__081ceac8`, not `fn_081ceac8`. This is the
IB §6 / IF §2 refusal class, measured for entry renames. fw-opt
itself was NOT modified.

**The route around it.** `fw_opt_driver.py` takes the entry symbol
as an explicit argument, and gi_formed re-derives the symbol from
the source text: the fn_/func_ primary pattern, or the Task IJ5
descriptive fallback (commits ac601a72 + e7ee9bd1) for a definition
named `*_<addr>` with a uint32_t or void return and a
`(uint32_t a0, ...)` signature. IS's runner
(`decomp/cwork/is/driver_run_is.py`, adapted from the IG/IJ driver
route) adjudicates the baseline with the shipped symbol, swaps the
renamed variant in at the shipped path, adjudicates with the new
symbol, then restores the shipped bytes and sha-256-verifies the
restore after every record.

**Callers need no change, by construction.** cprobe
(`decomp/cwork/tools/cprobe.py`) requires every undefined symbol of
a candidate to be an `ext_<addr>` binding or the VMA link raises.
Callers therefore reference a record by address, never by its entry
name: renaming an entry touches zero caller sources. The task's
"update every in-tree reference" step reduces to a measured
negative: a full-tree scan found no fn_-symbol reference to any
renamed record outside its own file (the only same-address hits are
S705-model files, a different model's candidates, left untouched).

**Proof trio** (already-rewritten records with strong naming
evidence and ≥1 shipped-source caller; raw rows in
`proof-driver.json` / `proof-callers-out.json`):

| address | old → new entry | baseline → variant (verdict / comparable / failures / blocks / .text) |
|---|---|---|
| 0x081ceac8 | fn_081ceac8 → table_bit_mask_apply__081ceac8 | C-semantic 91 / 0 / 5/5 / 64 B → identical |
| 0x08279960 | fn_08279960 → bt_packet_fill_and_timer_arm__08279960 | C-semantic 29 / 0 / 13/13 / 264 B → identical |
| 0x082454dc | fn_082454dc → stride_record_fields_fill__082454dc | C-semantic 38 / 0 / 6/6 / 144 B → identical |

A pure entry rename changes no codegen: all three candidate .text
sizes are byte-identical across the rename. Caller baselines
(sources untouched, ext_ bindings unchanged), all C-semantic with
0 failures and full block coverage: 0x081d0574 → 104 / 0 / 5/5;
0x08246cdc → 35 / 0 / 1/1; 0x08279a38 → 28 / 0 / 5/5. (Caller
0x08287c2c was excluded — it sits in IJ6's active set.)

**Chain-refusal class, counted.** Of the 455 eligible records, 453
have uint32_t entries, 1 returns char * (0x08285538) and 1 returns
undefined4 (0x082b2a48). The two non-uint32_t/void entries fall
outside gi_formed's descriptive derivation and keep their fn_
names; they are the chain-refusal class for this population.

## 2. The naming standard

Written as an addendum to `decomp/cleanup/rename-map-s865.md`
(§"Addendum — Task IS entry-naming standard") and summarised here:

- Form: `descriptive__<addr-lowercase-hex>`; the definition's file
  is renamed to match, same directory.
- The descriptive part comes ONLY from cited evidence, strongest
  first: established names.json/modules.json names (record or
  demonstrated callee action); documented constants in our docs
  (register maps, NVKEY ids, flag definitions); caller/callee
  context; the body's own demonstrated action (pattern class).
  This population contains no string literals, so string evidence
  does not occur. Weak evidence → a conservative action-only name
  or no rename. No invented semantics.
- Every name carries its evidence sentence (rename-map entry +
  `decomp/cwork/is/decisions.json`).
- Gate: exact hold only (same verdict tier, comparable, 0
  failures, block coverage, candidate .text bytes). Divergence =
  discard, source untouched.
- Adoption: IJ batches apply entry naming at rewrite time through
  the same driver route (fw-opt cannot adjudicate renames until it
  learns per-phase symbols — a future tooling item, not part of
  IS); IR ports use the same `descriptive__<addr>` form for Rust
  symbols (IR2/IR3 already do).

## 3. Application

Eligible population: 485 IJ–IJ4 keeps − 30 ineligible (22 in IR's
active set at snapshot, 8 whose sources were already removed) =
**455**. Reviewed in size order until the 100-rename cap was met:
**208** records (+ the 3 proof records). Outcomes of the 208:

| outcome | count |
|---|---|
| named, gated exact hold, staged | 94 |
| named, then claimed by the Rust tranches before staging | 25 |
| insufficient evidence (left fn_) | 87 |
| chain-refusal class (left fn_) | 2 |

Of the 94 gated keeps, 16 more were claimed by Task IR3 between
gating and staging (C source removed, Rust port staged by IR3),
and 2 more (0x0821480c, 0x0828ca60) were found at the commit step
to have been removed by a committed Task IR4 checkpoint
(84bafac8), so **76 application renames landed in the tree**, plus
the 3 proof renames = **79 records renamed**. All 94 gated renames were exact
holds — zero figure mismatches, zero gate discards
(`app-out-{a,c,d}.json`, `app-verdicts.json`). The 41 records
claimed by IR2/IR3 were skipped per the concurrency rule, never
fought over; several were independently given near-identical names
by the Rust tranches (e.g. first_set_bit__08364062,
clamp_value__082d591c), which cross-validates the standard.

**Coverage.** Of the 485 rewritten records: 79 renamed by IS
(16.3%); 43 named by IS but landed by the Rust tranches instead;
89 reviewed and left fn_ (87 insufficient evidence + 2
chain-refusal); 244 eligible but unreviewed (review stopped at the
cap); 30 ineligible at snapshot. Of the 211 records IS examined,
122 (57.8%) carried enough evidence for a real name.

**Callers.** The final 79 renamed records have 81 distinct
C-record callers via ext_ bindings (recounted from the tree after
staging). The caller run queued 80 callers of the renamed set as
it stood before the IR2/IR3 claims (callers in running tranche
sets and callers claimed mid-flight excluded); 73 baselines ran:
**72 clean** (C-semantic verdict, 0 failures), 1 driver error
(0x082d483c: `section .text.fn_082d483c empty after VMA link` —
its own baseline does not reproduce through the driver route; its
source is untouched by IS, a pre-existing chain-shape observation
of the recipe class, not a rename effect), and 7 not run (the run
was terminated after the daemon stalled 24 minutes on caller
0x0834f110 under multi-tranche contention; the remaining 6 were
behind it). Of the 73 baselined, 63 call at least one of the final
79 renamed records; the other 10 call only records the Rust
tranches claimed before staging — the caller-class evidence
covers both groups identically, since no caller source or binding
depends on the callee's entry name. No caller source changed (all
verified byte-identical to HEAD after the runs).

**Incidents during the runs** (all recovered, no state lost): the
first application run (single 98-record pool, output only at exit)
was lost when IR2 removed a source mid-run; the runner was patched
to dump results incrementally and pools were re-drawn. A runtime
restart interrupted pool C; the one record in flight (0x082ac034)
was found with its variant swapped in and restored from HEAD
before re-running. Two git index.lock collisions with IJ6 commits
were transient.

## 4. Deliverables

- 79 renamed sources in `decomp/src/` (file and entry renamed).
- `decomp/cleanup/rename-map-s865.json`: 900 entries (821 FG2 +
  79 IS); `rename-map-s865.md`: standard addendum appended.
- `decomp/cwork/adjudication-is.json`: 79 PROMOTE-restatements
  (one per renamed record; no caller rows — no caller source
  changed, by the cprobe ABI argument in §1).
- Artefacts in `decomp/cwork/is/`: decisions.json (every naming
  decision + evidence + skip reasons), population-analysis.json,
  coverage.json, app-pool*.json, app-out-{a,c,d}.json,
  app-callers*.json, proof-*.json, driver_run_is.py,
  finalize_is.py, staged.json, batch1–10.json.

## §gates (Ship-It)

- (a) Payload figures vs raw chain output: 12 randomly sampled
  application rows (15%) + all 3 mechanics-proof rows re-checked
  against `app-out-*.json` / `proof-driver.json` — all match
  exactly (comparable, failures, blocks, .text bytes).
- (b) Counts re-derived from raw files: population 485, eligible
  455, reviewed 208, outcomes 94 + 25 + 87 + 2 = 208, staged 78 +
  3 = 79, payload rows 79, map entries 900 — all recomputed from
  the artefacts (`coverage.json`), not carried from prose.
- (c) Staged sources syntax-checked as a set: all 81
  candidate renamed sources (the 79 staged + the 2 dropped at the
  commit step) pass `arm-none-eabi-gcc -fsyntax-only` under BOTH
  gcc 13.2.1 and gcc 15.2.1, zero failures.
- (d) Name scrub: the maintainer's personal name appears 0 times
  across the staged sources, the payload, decisions.json and the
  rename map.
- (e) Confinement: `python3 decomp/tools/build_segment.py --model
  865 --baseline custom` with all renames staged →
  `"confinement_pass": true`, built sha256
  `3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148`
  — identical to the pre-IS build (verified, not assumed: none of
  the renamed records is segment-placed per
  size-ledger-s865.json).

IS changes no census form: every payload row is a PROMOTE
restatement of a record already in C at the same tier, so the
census fraction is untouched by this task (the ledger of record
moves only when the parent merges this payload alongside the
other running tranches' results). No .CUSTOM package was built.
