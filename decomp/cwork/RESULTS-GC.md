# RESULTS-GC — Task GC: the extent-merger population (band-4 inside-larger rows + the FW fragments)

Date: 2026-12-22. Tree: fork-rewrite main @ ea708c92. Scope: S865 only
(the maintainer's 2026-12-19 re-scope). Payload:
`decomp/cwork/adjudication-gc.json` (1,457 rows). GC does not touch
the ledgers; the parent integrates.

**Headline: 739 promotions** (611 formed-chain + 124 verify-confirmed
+ 4 steer-confirmed) of the 1,325 records probed as units/singles,
**60 unit (dissolution) verdicts** for popA rows swallowed by an
adjudicated unit, **74 fragment verdicts** (0 released by a promoted
parent — §5), **62 declared size corrections**. Populations covered
exactly: popA 1,253/1,253, popB 74/74.

## §1 The FU framing, corrected by Ghidra's own body data

FU's overlay stored Ghidra `size` = body byte count and min/max =
body extremes, so its "inside a larger Ghidra function" test was a
min/max-shadow test, not body membership. GC re-exported true body
address ranges (`ghidra-pilot/scripts/GcBodyExport.java`, headless
run over the FU project) and re-measured: **only 137 of the 1,253
popA rows lie inside a true Ghidra body (72 distinct containers);
1,116 are shadow-only** — for them the merged-unit hypothesis is
refuted by Ghidra's own body data, and they were adjudicated
individually at their census spans. The 72 containers became the
unit population; their adjudicated spans come from gen_band
reachable sets (the FR/FS method — Ghidra extents are hypotheses,
never verdicts): 64 heads' reachable sets close inside the Ghidra
range, 8 close inside the Ghidra body range but past the census
head's own end. 52 popA rows are swallowed by those units; 85
in-body rows are loose (no reachable-set claim) and were probed
individually; 14 further individual rows' reachable sets merge
into the next census row, claiming 8 more popA rows as swallowed.
Full per-row evidence: `cwork/extent-gc.json`.

## §2 Chain and outcomes (1,325 probed records)

Probe pool: 72 unit heads (52 census rows + 20 non-census Ghidra
heads) + 1,193 individual popA rows + 59 fragment parents + 1
wide-search parent (§5). Probe (std chain, adjudicated spans):
195 C-semantic winners, 0 C-byte, 1,129 asm-tier (dominant class
no-comparable 1,031 — the original faults/never returns on flat
inputs). Verify (128-case + coverage) over the 195: **124
confirmed**, 58 coverage-partial, 13 extended-FAIL. Steering
(fq_steer) over the partials: 40 of 58 run before the driver was
killed, **4 confirmed**; the 18 unsteered partials went to the
formed chain with the rest. Formed chain (FT seeder + FW build
fixes + FY compare fixes + FZ joint steering; `gc_formed.py`
extracts `ft_formed.adjudicate` for non-census heads — the
--smoke check reproduced ft_formed exactly on a census record)
over 1,085 records: **611 promotions (56.3%)**, 307
coverage-partial, 113 no-comparable, 53 divergence, 1 thin,
0 errors.

Promotions by extent kind: closes-early (shadow singles)
712/1,179; closes-in-ghidra-range heads 26/64; closes-in-ghidra-body
heads 0/8; merged singles 1/14; fragment parents 0/59. **Unit
heads: 26/72 promoted.** Of the 60 swallowed-row unit verdicts,
15 sit under a promoted head (their bytes convert with the unit)
and 45 under a stayed head.

Pool stay classes (585 stays): coverage-partial 307,
no-comparable-cases 113, divergence 70, candidate-nontermination
47, no-candidate 28, extended-FAIL 13, candidate-invalid 4,
probe-timeout 1, thin 1, plus the formed-route splits recorded
per record in the payload. 62 size corrections declared (unit
heads and merged singles whose adjudicated span differs from the
census span).

## §3 What the units showed

The 72 true-body containers are mostly NOT single functions the
probe chain can take whole: 18 no-candidate at the unit span (the
generator refuses the shape), 21 coverage-partial, only 26
promoted. Ghidra merged too much for this stratum in the sense
that matters here — the bodies are real code regions, but the
unit spans carry entry-state variety (alternate entries,
callee-saved conventions) that a single candidate + seeded cases
rarely covers whole. The coexistence case exists in GC's output:
loose in-body rows probed individually promoted at their own
spans while their container head stayed (and vice versa) — both
conversions stand on their own proofs, per the FR precedent.

## §4 Tooling

New: `tools/gc_extent.py` (body-membership + reachable-set extent
adjudication), `tools/gc_probe_each.py` (per-record probe driver,
fs pattern), `tools/gc_formed.py` + `tools/gc_formed_run.py`
(formed chain for arbitrary spans incl. non-census heads),
`tools/gc_steer_run.py`, `tools/gc_assemble.py`,
`tools/gc_gates.py`; `ghidra-pilot/scripts/GcBodyExport.java`.
Process notes: every run set TMPDIR into the workspace (the FS
/tmp lesson); verify shards and the steer driver were reaped
mid-run and relaunched from their checkpoints; the formed run's
4-shard layout OOM-killed twice on the 6 GB box and finished at
2-shard concurrency with checkpoint relaunches — no record was
lost or double-counted (gate (b) re-derives every outcome).

## §5 Population B — the fragments: 0 released, and why that is a result

No fragment's parent unit converted. The 59 census-row parents
were probed as units at their adjudicated spans: **0 promoted —
46 diverge under formed inputs**, 9 no-candidate, 2
no-comparable, 2 are themselves fragments (nested chains exist:
e.g. 0x0830a890 is both a fragment of 0x0830a7bc and the parent
of 0x0830a8a4). The 46 formed divergences are unconvicted at GC
(the standing programme pattern is that divergence classes
usually convict harness/generator shapes, and GC ran no
conviction pass), but they make the fragment parents the
best-characterized divergence cluster in the programme: the
slices FW convicted as fragments sit inside bodies whose whole-
unit candidates now also fail, which is consistent with FW's
exit-state diagnosis — these regions' code does not behave like
a set of ordinary functions at any granularity the chain tried.
Of the 15 parentless fragments: the wide search (6 nearest rows,
32 KiB) found exactly one parent, 0x0831800e for fragment
0x0831828a, but the generator produced no candidate at its
1,194 B span; the other 14 keep FW's diagnosis with GC's negative
evidence recorded in their verdicts. One tension flagged for the
parent: 0x0831828a and its parent sit inside the address range FS
dissolved as a data region, yet FW instruction-traced the
fragment as a coherent code slice and GC's reachable set from
0x0831800e closes over 1,194 B — the region's edges are not
clean; GC did not re-litigate the dissolution.

## §gates — Ship-It gates (tools/gc_gates.py, fresh run)

- (a) Header-vs-raw: 687 promotions checked — all 614 that used
  a mechanism first exercised here (611 formed-chain promotions
  + non-census head promotions) plus a 73-record ≥10% sample of
  the rest; staged headers' coverage figures match the deciding
  raw entries and payload verify/formed blocks equal the raw
  entries. 0 problems.
- (b) Counts re-derived from the raw probe/verify/steer/formed
  files by an independent implementation of the precedence
  rules: 739 promotions both ways, 0 mismatches; popA
  1,253/1,253 and popB 74/74 payload coverage asserted.
- (c) All 739 staged sources syntax-clean as a set
  (arm-none-eabi-gcc -fsyntax-only). 0 failures.
- (d) Name-scrub: 756 GC product files scanned (payload,
  RESULTS, extent/population files, gc tools, staged sources) —
  the maintainer's personal name occurs in none.
- (e) Segment confinement with sources staged:
  `build_segment.py --model 865 --baseline custom` —
  confinement_pass true, diff_bytes_total 8,012 (the standing
  custom-baseline diff). Pre-integration caveat: the payload is
  not integrated into the ledger, so the staged sources are
  inert for the build until the parent integrates
  adjudication-gc.json; the post-integration rebuild is the
  parent's check.

## §6 Band 4 — closing account

Band 4 (4,618 census rows) after GC: the 3,048 Ghidra-confirmed
rows are fully adjudicated (FV 354 + FX 1,414 + FY/FZ tranches +
GC's 739 promotions and stays over the 1,253 inside-larger rows
and their units). What remains:

- **The 717 Ghidra-unseen rows** — never adjudicated; FS's
  read (unproven) is that they pattern-match the dissolved
  data-region annex. That population is Task GB's, running
  under the parent in parallel; GC did not touch it.
- **The 367 Ghidra-only entries** (FU's lead list) — still
  untriaged; no census rows, no proofs either way.
- GC's own stays, stood up as the next mechanical populations:
  the **307 formed coverage-partials** (largest single stay
  class; joint steering drew cases but the remaining arms'
  reaching conditions are outside its vocabulary — a
  steering-vocabulary tranche is the natural successor), the
  **70 divergences** (53 formed + 17 probe/std; the 46
  fragment-parent divergences of §5 are the densest cluster
  and the first conviction look), and the **113 formed
  no-comparables** (input structures outside the seeder's
  derived shapes).

S865 in-C total moves by +739 promotions + 60 unit dissolutions
on the parent's integration (parent recounts against the
11,278-row active census).
