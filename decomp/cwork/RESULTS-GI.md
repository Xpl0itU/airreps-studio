# RESULTS-GI — steering-vocabulary tranche 2: the coverage-partial successor pool

Date: 2026-12-23. Working tree: fork-rewrite @ f5b06ddb (plus
GH's uncommitted cprobe linked-build fix in the tree, untouched).
Ledgers untouched. Payload: `adjudication-gi.json`; promoted
sources staged under `src/app/<band>/`.

## Headline

**74 promotions of 514 pool records (14.4%)** — 65 census rows
and 9 out-of-census (population-B) records. 439 records stay
coverage-partial, 1 record is a formed-chain DIVERGENCE lead
(§6). Of the pool's 2,607 uncovered blocks, 481 are now covered
(18.5%); 2,126 remain, class-diagnosed in §7.

S865 census effect (for the parent's integration): the 65 census
promotions move the census count from 5,432 to **5,497 in C of
11,278 active census rows (48.7%)**.

## §1 Population — 514, not 517

Every record whose current verdict across adjudication-gc.json,
adjudication-ge.json and adjudication-gh.json is a
coverage-partial PASS (zero failures, comparable cases, coverage
short): **514 unique records** (GC-only 304, GE 197 including 3
records adjudicated coverage-partial by both GC and GE —
0x081d76ac, 0x0825eff0, 0x0827c014, counted once with origin GE —
and GH 13). The brief's ≈517 double-counts those 3. Census rows
411, out-of-census 103 (payload entries carry
`"census_row": false`). Total uncovered blocks: 2,607.
`tools/gi_population.py` → `population-gi.json`.

## §2 Classifier first (measured ceilings for THIS pool)

`tools/gi_classify.py` re-ran the FZ static joint diagnosis over
all 2,607 uncovered blocks (recorded joint_diag draw outcomes
take precedence where they exist). Blocks / records:

- no path ≤6 edges: 995 / 75 (BFS depth histogram peaks at 7–12;
  4 blocks unreachable in the graph model at any depth)
- no-operand provenance: 440 / 135 — writer classes: load via
  base r0 166, stack-slot load 53, load via r5 43, r3 43, r4 25,
  indexed base 11, small ALU classes, call-clobbered 2
- not completable (drawn, original doesn't complete): 244 / 144
- satisfied but not entered: 160 / 87
- logic/shift not inverted: 140 / 50 (overwhelmingly `lsls` by
  immediate 0x17–0x1f — the sign/bit-extraction idiom; register
  shifts negligible)
- derived-pointer provenance: 140 / 24
- fixed values: 103 / 42 (mostly `cmp` const-vs-imm — genuinely
  infeasible paths; the remedy is path diversity, not steering)
- no flag-setting site governs: 68 / 17
- fld+ provenance: 60 / 18; pointer beyond NULL: 55 / 23; rhs
  provenance: 53 / 13; already drawn: 48 / 36; no common value:
  42 / 28; gld+: 18 / 10

Sample reads before building: 0x081d0bfc (value = field of a
flash-table record), 0x0820e358 (callret shape: `bl` → `mov` →
`ldrb [r4,#8]` → cbz — the base is the callee's return object),
0x08241dc0 (array shape: const base + arg-scaled index).

## §3 Extensions built (all in ft_formed.py, gated on GI_EXT, default off)

Build order followed the measured ceilings. All extensions are
per-record declared in the proof headers of records that used
them (gate (a) verified this against the raw runs).

- **E-DEPTH** (gi_formed loop): joint search depth 6→12,
  paths/target 3→6, budget 32→48, node-visit budget on the path
  search; the recorded stay reason is the one from the path that
  progressed furthest.
- **E-PROV** (derive, sites mode only; none of the new forms
  resolve() in the base sweep, so case formation is unchanged):
  stack-slot provenance (str/ldr [sp,#off] slot map; pop/ldm
  from sp clears); loads through callee-return pointers →
  `('rld', target, callsite, disp, width, signed)`; const-base +
  arg-index addressing (add-with-shifted-reg and indexed loads)
  → array forms resolving to `('garr', …)` (RAM) / `('ftab', …)`
  (flash) field locations; shift-by-immediate provenance
  `('shl'/'shr'/'sar', inner, k)`; immediate logic forms
  `('pand'/'pbic'/'porr'/'peor', inner, imm)` (added by the §5
  fix round).
- **E-SHIFT**: `_derive_site` records immediate-shift S sites as
  invertible `lsl`/`lsr`/`asr` kinds; `_cond_true` evaluates
  them exactly (N/Z exact, C = last bit shifted out,
  V-dependent conditions return None).
- **E-PTRVAL**: pointer operands classify to `('pv', base,
  delta)` locations; solver candidates are the addresses the
  formed input can place (the formed sub-buffer address, 0,
  the arg's buffer, neighbours) plus the gate's own fixed
  address; materialisation via a new `pointer_overrides`
  parameter on build_case — the sub-buffer is still allocated
  and formed identically, only the stored pointer value
  changes, so the layout every other field sees is unchanged.
  Formed addresses are computed by `_formed_addr_pf` /
  `_formed_addr_pg`, which replicate build_case's allocation
  order exactly (smoke-verified against real build_case images
  on 11 records).
- **E-GOVX**: a gate branch whose own block has no flag-setting
  site falls back to the nearest predecessor block's last site
  along the current path.
- **Solver** (`_solve_reqs_gi`): requirement tuples may carry a
  unary transform (shift / affine-add / logic) — the predicate
  applies to the transformed value, candidates are pre-images
  of the fixed side's candidates (`_invert_cands`), and drawn
  values are filtered by representability (`_rep_ok`: a value
  the location's width/sign cannot represent is not a solution —
  build_case masks on write, so without the filter a "solution"
  could silently truncate). Callret-object fields materialise
  via a per-target return buffer seeded into the image plus a
  call_model entry; global-array fields via an absolute poke
  at the base-case index (the index argument itself must not be
  steered on the same path); flash-table fields are solved by
  scanning the image for an index whose field satisfies the
  gate (none of the pool's promotions needed the flash-table
  scan to win — the one array-form promotion is a RAM array).

Named, not built (ponytail): register-shift inversion
(negligible in the census), nested `rld+` loads (second-order
callret dereference — refused by name), pointer-vs-pointer
candidate pairs beyond the drawable set.

## §4 Run

`tools/gi_run.py` + `tools/gi_formed.py` (gc_formed's loop with
the §3 deltas), configuration: FW build fixes,
FRAME_RELATIVIZE, ENTRY_APSR=0, JOINT_STEERING, GI_EXT on,
depth 12, budget 48. Two shards, checkpointed per record
(gi-formed-raw-{0,1}.json); a service restart at 275/514 lost
no records (checkpoints are per-record; shards resumed).
Promotion bar unchanged: full coverage + zero failures; a
steered case whose original doesn't complete is discarded,
never counted; a joint case failing the differential fails
the record.

**Result: 74 promotions (GC-origin 43 of 304, GE-origin 30 of
197, GH-origin 1 of 13; census 65, population-B 9), 439
coverage-partial stays, 1 FAIL, 0 errors, 0 no-comparable.**
Winning joint cases by GI form (record-level, overlapping):
pointer-value steering 22 records, callee-return object fields
26, global-array 1 — 47 of the 74 promotions carry a GI
materialisation form in a winning case; the other 27 promoted
on joint cases in FZ forms under the extended search
depth/budget. Every promotion drew at least one joint case.

## §5 The not-entered class, diagnosed dynamically (E-STATE)

223 blocks in 104 records carried "satisfied but not entered"
after the first run. `tools/gi_diag.py` (trace hook in
gi_formed) re-ran the 4 worst records and walked the intended
path against the blocks the steered execution actually
reached. Three mechanisms convicted:

- **M1 — per-target call_model ambiguity (named, not built).**
  Sequential gates on the SAME callee's return value at
  different callsites (e.g. 0x082fc18c: `cmp #0x200` then
  `cmp #0x2000` on consecutive calls), and gates whose
  compared return comes from a different callsite than the
  linear sweep last saw. call_model is keyed by target, so
  per-callsite return steering does not exist. Fixing this is
  a runner-contract change (ae2_probe), not a steering
  vocabulary change — named for a future tranche.
- **M2 — scalar value transforms misread as pointers (FIXED).**
  resolve() produces `fld+`/`gld+` from ANY derived field
  value; the first GI build classified all of them as
  pointer-value locations. For a scalar field the register
  holds (value + delta) — an affine transform of the field
  (0x081eed58: `ldrh [r0,#4]; sub #0xa00; cmp #0xd` was being
  "steered" by drawing pointer values). Fixed: fld+/gld+/
  arg+delta classify by the field's pointer flag — pointer →
  pv (unchanged), scalar → an `('X', loc, 'add', delta)`
  transform location; transform candidates are pre-images
  (`_invert_cands`). The same round added the immediate
  logic-form provenance (M2b: `and r7, r5, #0xfb; cmp r7, #1`
  in 0x08223f6c — the sweep copied the field's provenance
  through the mask unmodelled).
- **M3 — stale provenance through unmodelled ALU ops**
  (partially fixed): the pand/pbic/porr/peor branch clears or
  transforms provenance for those four mnemonics under GI;
  other unmodelled register writes can still leave stale
  provenance in the linear sweep (the differential remains
  the judge — a stale model can only waste draws, never
  promote).

The fix round re-ran the 136 records whose sites carry
fld+/gld+ operands or an in-span immediate logic op
(gi-formed-raw-{2,3}.json, merged over the first run):
**net +9 promotions (65 → 74)** and fld+ block coverage
5 → 29 of 60.

## §6 Divergence lead

0x082355bc (GH-origin; its coverage-partial verdict came from
the std chain via adjudication-gh-x.json — the formed chain
had never run on it): the formed chain FAILs it on a base
case (`arg0=0x0`: r0 differs), identically with GI_EXT off and
on. Not a GI effect. The record's payload entry is
DIVERGENCE with the detail; it joins the conviction queue
(candidate defect vs candidate-build shape — unconvicted).

## §7 Per-ceiling outcomes and the stays that remain

Block-level movement (classifier category → covered by the GI
run; block identity is by address against the origin tranches'
uncovered lists — the GI run's own block model can merge
blocks, so read as movement, not proof):

- derived-pointer provenance: 95/140 covered — E-PTRVAL's
  home ground; 45 remain (mostly coupled to a second,
  unmodelled value)
- logic/shift: 71/140 — E-SHIFT; the remainder are
  register-shift and multi-op chains
- fld+: 29/60 after the §5 fix; gld+: 6/18
- no governing site: 30/68 — E-GOVX
- depth: 122/995 — E-DEPTH covers what it can reach; the
  surviving stay census (below) shows 219 blocks with NO
  path of ≤12 edges — the block graph's edge model does not
  reach them at any searched depth (indirect/model-gap
  edges), a graph problem, not a search problem
- no-operand provenance: 88/440 — the largest surviving
  class (658 stay blocks): loads through bases the sweep
  still cannot model (call-clobbered values, indexed bases,
  loop-carried pointers); each needs its own provenance
  form, in writer-class order (r0-base loads first)
- fixed values: 0/103 — confirmed infeasible on every tried
  path; stays as a class
- not completable: 9/244 covered; 361 stay blocks — drawn
  assignments the original itself does not complete on
  (the steered state is outside the function's contract)
- not entered: 6/160 covered pre-diagnosis; 173 stay blocks
  with M1 the named head

Surviving stay census (blocks, from the GI runs' own
joint_diag): no-operand provenance 658; not completable 361;
no path ≤12 edges 219; fixed values 203; not entered 173;
joint predicates with no common value 163; rhs provenance
109; already drawn 61; masked-form inner provenance
unmodelled (pand 54, pbic 27, porr 10, shl 27, shr/sar 4)
122; no compare site at the cbz 21; couples-to-no-drawable-
base 27; no governing site 13; misc ≤4 each.

## §8 A/B regression sweep

`tools/gi_ab.py`: 48 already-promoted records (spread across
FZ/FX/FY/GC/GE/GH payloads) re-adjudicated off-vs-on with the
loop configuration otherwise identical. **Zero GI-attributable
violations: non-joint case statuses identical in 48/48, no
joint-case failures in either configuration.** 46/48 promote
under both configurations. The 2 exceptions (0x081cb5ca,
0x0833e544) are sample-selection artifacts, reported rather
than hidden: both were promoted by GH through the
linked-build std chain (FQ steering / verify_band), not the
formed chain — 0x081cb5ca's own GH formed block already reads
6/7 — and both reproduce the identical coverage-partial
formed outcome (6/7, 8/9) with GI off and on.

## §9 Ship-It gates (tools/gi_gates.py — all PASS)

- (a) headers vs raw: all 74 promotions are GI-mechanism
  promotions (every one drew joint cases under the extended
  vocabulary/search); all 74 checked — header coverage and
  comparable counts match the raw runs, payload formed
  blocks equal the raw entries. Problems: 0.
- (b) counts re-derived: 514 payload rows = 514 pool rows;
  independent re-derivation from population-gi.json +
  gi-formed-raw-*.json reproduces every verdict; promotions
  74 = 74. Mismatches: 0. (An earlier gate run caught the
  assembler racing the fix round's tail shard — 2 records
  re-derived as PROMOTE against a stale payload; the
  assembler was re-run after the shard finished and the
  gate now passes clean. The gate did its job.)
- (c) sources syntax-clean as a set: 74/74
  (arm-none-eabi-gcc -fsyntax-only).
- (d) name-scrub: 0 hits across 103 GI product files
  (payload, RESULTS, population, run/gate/diag files,
  tools/gi_*.py, staged sources).
- (e) segment confinement: build_segment.py --model 865
  --baseline custom with the GI sources staged:
  confinement_pass = true, diff_bytes_total = 8,012 (the
  standing diff). Pre-integration caveat: the payload is
  not integrated into the ledger, so the staged sources are
  inert for the build until the parent integrates
  adjudication-gi.json — the post-integration rebuild is
  the parent's check.

## §10 Files

- `adjudication-gi.json` (payload, 514 entries; promotions
  carry "source"; population-B entries carry
  "census_row": false)
- `population-gi.json`, `gi-diag-merged.json`,
  `gi-classify-{0,1}.json`, `gi-formed-raw-{0,1,2,3}.json`,
  `gi-ab.json`, `gi-gates.json`, `gi-outcomes.json`,
  `gi-diag-state.json`, `gi-rerun-addrs.json`
- tools: `gi_population.py`, `gi_classify.py`, `gi_formed.py`,
  `gi_run.py`, `gi_smoke.py`, `gi_diag.py`, `gi_ab.py`,
  `gi_outcomes.py`, `gi_assemble.py`, `gi_gates.py`;
  `ft_formed.py` gained the GI_EXT-gated extensions
  (default off — FT/FW/FX/FY/FZ/GC/GE/GH behaviour unchanged
  unless a caller opts in)
- 74 staged sources under `src/app/<band>/`

External delegation: none used — generation never bound, as
in every full-census band before this one. The external
route was available and unnecessary.
