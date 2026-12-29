# RESULTS-ML — B2 hub migration pilot: atomic fan-out migration (Task ML, 2026-12-29)

Direction tested: RESULTS-MK §7 direction (1) — a hub plus its
complete caller closure as one indivisible migration unit,
gated as a unit, staged whole or not at all. **Outcome: the
pilot migrates 0 records. Both of the brief's stop conditions
fire, on measured data**: every hub with meaningful fan-out
has a caller closure far above the 60-record bound, and
every unit that fits the bound was refused whole at variant
construction. The blocking structure underneath is
many-to-many, not hub-and-spoke — §5 states what that means
for the direction choice. Payload `adjudication-ml.json` is
empty (0 rows); the ledger is untouched; the headline is
unmoved (§6). Artefacts: `decomp/cwork/ml/` (census scripts
and tables, attempt table). All work ran in a scratch
worktree (`ml-wt`) based on origin/main dd9ad2e25; the
shared tree was never touched. The FIXED generator
(Task LK, `assign_clean_names`) and IT2's simulator pair
were the only registry machinery used.

## 1. Census, recomputed fresh (ml_census.py, ml_census2.py)

Population on the current tree: 7,300 converted records in
the registry (7,278 C-semantic + 17 C-byte + 5
out-of-census C-semantic); 676 named rows; 352 records
migrated cumulatively (MK §7 closing census). The named,
unmigrated, C-form pool is **119 records**: 25 callee-closed
(the B1-remainder class, not this task) and **94
callee-blocked — the current B2 population** under the
operative B1 discipline (named + unmigrated + C form +
source present + at least one unbindable callee, where
bindable = registry entry named, clean name in
by_clean_name, not ambiguous; blocking references counted
by `ext_<addr>` token — the widened token-reference test
gives the identical set, 94 = 94).

Reconciliation with IT's 238: IT's figure was the shipped
census under its looser test (named rows of any form,
callee counted unnamed on named-ness only) on the older
tree. Recounted IT-loose on the current tree: 247 blocked
named rows. The drop from 247 to 94 is population and
discipline, not tree movement: the operative set excludes
the Rust named rows (their binding discipline belongs to
the Rust batches) and already-migrated rows, and applies
the full bindability test. B2 as a migratable-now class is
94 records.

The 94 are blocked by **523 distinct unbindable callees**:
375 are in-registry unnamed placeholders (converted records
with no decided name) and 148 have no registry entry at all
(unconverted addresses — those records wait on conversion,
not naming). Per-record blocker counts: 10 records have
exactly 1 blocker; the distribution runs 2, 3, 4 … up to
single records blocked by 46, 62 and 65 callees (full table
in ml-census.json). Composition: 47 records are blocked
solely by in-registry unnamed callees, 6 solely by
unconverted callees, 41 by a mix of both.

First-pass note: ml-census.json's caller graph dropped
references to unconverted addresses, understating closures
for unconverted hubs (0x082f58d8: 1 vs the true 4).
ml_census2.py fixes the graph; the blocked census (94
records / 523 hubs) is identical in both passes, and every
closure figure below is ml-census2.json's.

## 2. Caller closures (hub + complete transitive caller closure)

Closure = the hub plus every converted record that
references it, transitively (references by `ext_<addr>`
token, entry-symbol token, or clean-name token), computed
from the current tree/registry for all 523 hubs. Size
distribution over the 523 hubs:

| closure size | hubs |
|---|---|
| ≤ 5 | 324 |
| 6–10 | 58 |
| 11–20 | 40 |
| 21–40 | 30 |
| 41–60 | 14 |
| 61–100 | 12 |
| 101–200 | 7 |
| 201–500 | 33 |
| 501–1000 | 4 |
| > 1000 | 1 |

The top fan-out hubs (by direct blocked callers; closure =
the atomic unit under direction 1):

| hub | direct blocked callers | total callers | closure |
|---|---|---|---|
| 0x08309de0 | 25 | 381 | 921 |
| 0x081fd344 | 24 | 204 | 274 |
| 0x08267dd4 | 24 | 211 | 302 |
| 0x08309150 | 18 | 280 | 342 |
| 0x081fc310 | 17 | 95 | 411 |
| 0x082665c0 | 15 | 366 | 919 |
| 0x081fc7fc | 13 | 164 | 550 |
| 0x081fc2e4 | 12 | 207 | 497 |
| 0x082824b0 | 10 | 36 | 253 |
| 0x08309260 | 8 | 1,079 | 1,533 |

(0x08309260's 46 blocked callers were IT's census figure;
on the current tree 8 named unmigrated C records are blocked
by it, while its transitive caller closure is the largest
in the tree at 1,533 records.) Every top-10 unit exceeds
the brief's 60-record bound by 4× to 25×. **Stop condition
(1) fires for every hub whose migration would matter.**

## 3. Unit attempts at ≤ 60 (ml_attempt.py)

466 hubs have closures ≤ 60; they are the low-yield tail
(direct blocked callers 1–8). Six units were attempted,
largest-yield first, plus the strongest candidate in the
tree — for each: variant construction via
`make_variants2.transform` (the callee-closure drift guard)
for every migratable member and for the hub itself where
converted, and the fixed-generator simulation over the
member set.

| hub | closure | direct | migratable members | variants passed | variants refused |
|---|---|---|---|---|---|
| 0x082d2e18 (unconverted) | 37 | 8 | 8 | 0 | 8 |
| 0x082d287c (unconverted) | 44 | 7 | 7 | 0 | 7 |
| 0x082cf614 (unnamed) | 45 | 6 | 6 + hub | 0 | 7 |
| 0x08272104 (unnamed) | 34 | 5 | 6 + hub | 0 | 7 |
| 0x082d32dc (unnamed) | 16 | 5 | 5 + hub | 0 | 6 |
| 0x082f58d8 (unconverted) | 4 | 3 | 3 | 0 | 3 |

**38 variant constructions attempted, 0 passed, 38
refused** — every refusal is the drift guard's "callee …
has no bindable clean name; record is not callee-closed".
Two refusal shapes: (a) members of a ≤60 unit are refused
on callees *outside the unit entirely* (other hubs —
0x08267dd4, 0x081fd344, 0x081fc2e4 and their kin recur),
because each blocked record answers to many hubs, so no
single-hub unit is callee-closed as a set; (b) the
strongest candidate, 0x082f58d8 — the only hub in the tree
whose 3 blocked callers are blocked by it alone (closure
4) — refuses on the hub itself: 0x082f58d8 is an
unconverted address with no registry entry, so there is no
name in the registry system for its callers to bind.

The fixed-generator simulation over each unit's member set
is clean for all six units (0 duplicates, 0 not-landing, 0
renamed others): the renumber model is not what refuses
these units. Callee bindability is. **Stop condition (2)
fires: every attempted unit is refused whole; none was
split, per the brief.** No unit staged, so no exact-hold
gate ran and no caller gates apply (there are no staged
bindings for outside callers to be gated against). No
daemon was built: the daemon serves the exact-hold gate,
which sits downstream of variant construction, and gating
zero constructible variants would be theatre; the brief's
daemon instruction is a pre-gating step and no gating
occurred. Standings of all 94 records are untouched.

## 4. Single-hub yield curve (what naming hubs would actually unblock)

Records unblocked if the top-K hubs by direct blocked
count acquired bindable clean names (a record unblocks
only when *every* callee it binds is bindable):

| K | records unblocked (of 94) |
|---|---|
| 1 | 0 |
| 3 | 3 |
| 8 | 5 |
| 20 | 8 |
| 50 | 17 |
| 100 | 23 |
| 200 | 28 |
| 523 (all) | 94 |

IT's B2 expectation — name the top 8 hubs, unblock their
fan-out — yields **5 of 94** on the current tree.

## 5. What this means for the direction choice (data, not a decision)

Direction 1's premise is that B2's blocking is
hub-and-spoke: one unnamed callee freezing a fan-out of
otherwise-ready callers. The measured structure is
many-to-many: 94 records × 523 blockers (median 6.5
blockers per record, mean 9.3), and the fan-out hubs' caller
closures spanning 253–1,533 records because the callers
themselves are widely called. No atomic unit at any
workable size is callee-closed. Direction 2 (carried alias
binding) does not change the arithmetic: an alias still
requires a decided clean name for the hub, and no name
decision exists for any of the 523 blockers (the rename
map records "identity not yet established" for them; the
IS/IS2 decision sets cover none). On this data the 94
records unblock only as their callees acquire names
through the ordinary naming programme (375 in-registry
placeholders) and as the 148 unconverted callees are
converted — B2 dissolves into the B3/conversion flow
rather than yielding to a hub-first wave. Choosing whether
to fund that naming work, or to leave the 94 until it
arrives organically, is the naming line's call; this pilot
supplies the numbers.

## 6. B2 remainder, restated exactly

**94 records**, all unmigrated, all standings untouched
(full per-record blocker lists in ml-census2.json,
`blocked_detail`). B1 remainder (15 recipe-sensitivity,
MK §7) and B3 (6,574 placeholders, IT census figure, not
re-derived here) are unchanged by this pilot.

Ledger: payload `adjudication-ml.json` is empty (0 rows) —
nothing to integrate; record-diff against the ledger is 0
rows by construction. Recount in this worktree: **7,295
in C of 11,228** (7,278 C-semantic + 17 C-byte, plus 5
out-of-census C-semantic) — unmoved, as a zero-migration
pilot requires.

## 7. Gates

- Census re-derived from raw sources/registry/ledger by
  two independent passes (ml_census.py, ml_census2.py);
  the blocked census agrees exactly (94 / 523); the one
  first-pass defect (closure graph) is recorded in §1 and
  its figures superseded.
- Attempt evidence is the raw table (ml-attempts.json):
  38 transform refusals verbatim, 6 clean simulations.
- Confinement on the untouched tree (no source staged):
  `build_segment.py --model 865 --baseline custom` →
  `"confinement_pass": true`, built segment sha
  `3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148`
  unmoved (8,012 diff bytes inside the change set, 0
  ranges outside — the standing figures).
- Name scrub over all ML artefacts and this file: **0**
  (pattern from `~/workspace/.scrub-name`, read, never
  printed). The maintainer's personal name appears
  nowhere in this pilot.
