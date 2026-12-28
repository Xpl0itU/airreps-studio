# Task LK — name-registry generator: the renumbering hazard is fixed

The generator no longer derives clean names statelessly.
Assigned names are carried state: a name once written to
`decomp/cleanup/name-registry.json` is kept for its address
on every later regeneration while the record's symbol still
derives from the same name family, so a collision-group
member leaving — by migration, Rust port or
reclassification — can never renumber the survivors. IT2's
simulator was re-validated against the fixed generator
(0 mismatches over the whole 7,193-entry population), and
49 of the 50 stability-refused IT2 migrations are stageable
under the fixed model (the one refusal is a shared-symbol
record, cause-classed in §4). No migration was staged in
this task; the ledger was not touched.

## 1. Design as implemented (gen_name_registry.py)

Three mechanisms, in assignment order
(`assign_clean_names`, shared verbatim with the simulator):

1. **Carried names.** The generator reads the existing
   registry as state (`previous`: address → clean name).
   A symbol whose rows' previous entries agree on one name
   keeps that name iff the name belongs to the symbol's
   current family: equal to the family root, or prefixed
   by `root + "_"`. Carried names are assigned first and
   occupy their names. Two previous names for one symbol's
   rows = inconsistent state → generation FAILS
   (detected-and-refused, never silently resolved).
   A placeholder (unnamed) symbol's name is its own text
   and needs no state; a symbol whose base genuinely
   changed family (a deliberate rename to an unrelated
   descriptive name) is NOT carried — it is assigned fresh
   (regression test T5), so naming progress still lands.
2. **Numeric-strip family roots.** A fresh symbol's root
   strips a trailing `_<digits>` only when the stripped
   prefix is another symbol's base in the same population
   (`root_and_claimed`). A migrated numeric name therefore
   rejoins its group at its own position instead of
   founding a singleton group; a genuinely numeric name
   with no family present keeps its full text as its root.
   A fresh symbol whose base already carries its
   disambiguator reclaims that exact name when free.
3. **Fresh assignment around carried names.** New
   addresses and renamed bases go through the previous
   cascade (root, then subsystem, then numeric, in
   defining-address order) with one change: every cascade
   skips occupied (carried or already-assigned) names.
   The naming style is decided by the WHOLE family,
   carried members included. A fresh symbol can therefore
   never take a carried name; the duplicate validation
   remains as a hard-fail backstop.

Entry `disambiguation` labels are a property of the
name's shape (root / root_subsystem / root_N / singleton),
computed identically whether the name was carried or
fresh — that is what makes regeneration byte-idempotent
(§2). The census gains a `carried_names` count.

Named limits: (a) a deliberate rename whose new name
extends the old family root (`foo` → `foo_bar` as a NEW
name) is read as a disambiguation of the old family and
carried back — such a rename must also change the family
root to land; (b) a record whose source is transiently
missing drops out of the population (the generator's
standing skip class) and its name is not reserved while
it is gone; it re-enters fresh on return, around whatever
names are carried then.

## 2. Regeneration diff accounting (this tree, origin/main b12feb56)

Baseline first — the PRE-fix generator run on this same
tree against the shipped registry: 7,198 → 7,193 entries,
30 added, 35 removed, 43 entries changed, 25 by_clean_name
keys churned, including the live hazard: 0x0825ef5c
renumbered `update_cached_byte_if_changed` →
`update_cached_byte_if_changed_app` because the ported
0x0820ebcc joined its family (the LJ divergence, still
live pre-fix).

The FIXED generator on the same tree (run 1,
`lk/census-fixed-run1.json`): 7,193 entries; 656 of 662
named symbols carried, 6 assigned fresh (5 clean, 1
subsystem). Against the shipped registry:

- **Clean-name changes: 0** (of 7,163 common entries).
  No bystander renumbered; no name changed hands
  (by_clean_name diffs = 17, all of them removals of
  departed entries' names (11) or additions of new
  entries' names (6) — zero re-pointings).
- Entries differing at all: 45, first-party fields only —
  `source` on 39 (the record's own source moved, e.g.
  C → Rust port repoints), `symbol` on 6 (the record's
  own symbol text changed under its port), and
  `disambiguation` label on 8 (all clean → numeric, name
  unchanged: 0x081d1738, 0x081d7d6e, 0x081da7c6,
  0x081da7dc, 0x0825ef5c, 0x082cf6ec, 0x0834aa1a,
  0x08362d34 — in each case the family gained a member
  since the shipped generation, so the bare base is now
  honestly labelled the first of a numeric series).
- The 0x0825ef5c family, individually: 0x0825ef5c KEEPS
  `update_cached_byte_if_changed` (carried); 0x0820ebcc,
  absent from the shipped registry (its port landed after
  that generation), joins fresh as
  `update_cached_byte_if_changed_rust` — the base was
  occupied by the carried survivor, so the port takes
  the subsystem name. Deterministic, and a fixed point:
  **run 2 of the fixed generator is byte-identical to
  run 1** (idempotence verified by cmp).
- Added 30 / removed 35, the same population classes as
  the baseline run: additions are records converted or
  ported since the shipped generation (first-party);
  all 35 removals have their source file missing on
  disk (in-flight port casualties — the generator's
  documented skip class; they re-enter when their
  ledger repoints land). Ambiguous-name list identical.

The regenerated registry is NOT committed by this task:
with 35 in-flight removals it would bake a transient
population into the shipped file. The shipped registry
remains valid carried state; the next migration tranche
regenerates at a settled tree and gets exactly these
names for everything that has not moved since. The
regenerated file was staged in the worktree for the
confinement gate (§gates (e)) and then restored.

## 3. Simulator re-validation (it2/stability.py, it2/simulate.py)

Both tools previously re-implemented the generator's
naming rules inline — the drift risk that made IT2's
faithfulness assertion necessary. They now call
`gen_name_registry.derive_base` / `assign_clean_names`
directly (the model cache key was bumped to
model-v3-carried). Measured on this tree
(`lk/lk_resim.py`, `lk/lk-resim.json`):

- Model vs fixed-generator output: **0 mismatches over
  7,193 entries**.
- Faithfulness vs the shipped registry, classified:
  **0 bystander** mismatches, 0 first-party, 74
  missing-source entries skipped (the model's registry
  fallback covers the rest). simulate.py's __main__
  faithfulness check now asserts the bystander class
  only and reports first-party changes, per this
  classification.

## 4. The 50 stability-refused, re-simulated

Candidates = the 50 refused addresses of
stageable-chunk{1,2,3}.json (25 + 7 + 18), each carrying
the name the shipped registry assigns it today; all 50
are still in the registry. Greedy simulation in chunk
order under the fixed model (`lk/lk-resim.json`):

- **49 stageable** (chunk 1: 25/25, chunk 2: 6/7,
  chunk 3: 18/18). Single-shot simulation of all 50 at
  once agrees: renamed_others 0 — no migration in the
  set renumbers anybody, which is the property the 50
  were refused for lacking.
- **1 still refused: 0x0831bbaa** (chunk 2) — NOT the
  renumbering hazard. Its symbol
  `leaf_push_lsls_cmp_ldrh__0831bbaa` is shared with the
  unit sibling 0x0831bc3e (the `_alt` source), which is
  outside the B1 batch entirely (absent from b1-order
  and the IT2 payload). Migrating the record alone would
  split the shared symbol: the sibling keeps a symbol
  whose base claims the same clean name (duplicate +
  not_landing in the simulation). The pair must migrate
  together in a follow-on batch, or the sibling must be
  renamed first — a naming decision, not a generator
  defect. The fixed tooling detects and refuses it by
  name instead of failing opaquely at staging.

These 49 are stageable, not staged: the follow-on batch
owes the usual per-record gates (exact holds, caller
gates, confinement) before any of them lands. B1's
remaining 279 eligible (216 never in the IT2 batch + the
50 + the 13 recipe-sensitivity records) are unblocked on
the generator side by this fix.

## 5. Files

- `decomp/cleanup/gen_name_registry.py` — derive_base
  extracted; root_and_claimed + assign_clean_names added;
  main() loads carried state, refuses on conflicts;
  census gains carried_names.
- `decomp/cwork/it2/stability.py`, `simulate.py` —
  de-duplicated onto the generator's functions;
  faithfulness re-classified (bystander asserted,
  first-party reported).
- `decomp/cwork/tools/test_lk.py` — regression tests
  (new).
- `decomp/cwork/lk/` — lk_resim.py, lk-resim.json,
  census-fixed-run1.json (the regenerated registry
  itself is reproducible by running the generator and
  was not committed; see §2).

## §gates (Ship-It)

(a) Figures from raw outputs: generator censuses
    (baseline + fixed run 1, on disk in the worktree /
    lk/census-fixed-run1.json), the field-level registry
    diff computed from the two JSON files, lk-resim.json.
(b) Counts re-derived: 25 + 7 + 18 = 50 refused
    re-counted from the stageable files; 656 carried +
    6 fresh = 662 named symbols from the run-1 census;
    30 + 35 population moves matched between the
    baseline and fixed runs.
(c) Syntax: py_compile clean on gen_name_registry.py,
    stability.py, simulate.py, test_lk.py; the generator
    ran to exit 0 three times (baseline pre-fix, fixed
    run 1, fixed run 2).
(d) Name scrub: 0 matches over every file in this
    task's commit.
(e) Confinement: with the regenerated registry staged,
    `build_segment.py --model 865 --baseline custom` →
    "confinement_pass": true, built sha256
    3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148
    — the standing segment sha, unmoved. (The shipped
    registry was restored afterwards; the registry is
    not a build input, and no committed file of this
    task changes any built byte.)
(f) Regression tests: test_lk.py 5/5 groups pass —
    T1 member-migrates (the lc_fn_3 pattern), T2
    holder-ported (the 0x0825ef5c pattern, incl. the
    holder rejoining on its carried name), T3
    fresh-cannot-take-carried, T4 idempotence (names
    AND labels), T5 genuine-rename-flows.
(g) Ledger untouched: no ledger file in this task's
    diff (git status verified).
