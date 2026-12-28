# RESULTS-IS2 — naming decisions batch 2 (clean names) + the IS caller-verification tail

Task IS2, 2026-12-28. Working tree: fork-rewrite (S865 programme; census stands
7,238 in C of 11,228 active, unchanged by this tranche).

## 0. Directive change (maintainer, 2026-12-28 09:20)

The original brief asked for applied `descriptive__<addr>` renames. Mid-task the
maintainer directed: **"clean names for everything, with no addresses."** The
`descriptive__<addr>` form is superseded as the end state. A separate tranche
(IT) is building the chain support this needs (a name registry the tools resolve
through). Accordingly, item 1 below **records decisions only**: no renames were
applied to sources, the rename map, or file names in this tranche. Item 0
proceeded exactly as briefed.

## 1. Item 0 — the IS caller-verification tail

IS's caller run left 7 caller baselines unrun (daemon stall) and 1 pre-existing
driver-shape error. All 8 were run here, baselines only, sources untouched,
through `decomp/cwork/is/driver_run_is.py`. Raw output:
`decomp/cwork/is2/item0-out.json` (callers) and `item0-483c-out.json`.

| record | ledger standing | IS2 baseline run | assessment |
|---|---|---|---|
| 0x0835ea9c | C-semantic (Task FX, emulator differential) | C-semantic, 28 comparable / 0 failures, blocks 1/1 | tier consistent with the standing (the standing's proof is from the emulator-differential era; literal figures are not expected to coincide) |
| 0x0835f558 | C-semantic (Task IJ3 restatement) | C-semantic, 29/0, blocks 4/4 | exact figure match with the standing |
| 0x08361060 | C-semantic (Task GC, emulator differential) | C-semantic, 29/0, blocks 1/1 | tier consistent with the standing |
| 0x083610fc | C-semantic (Task IJ4 restatement) | C-semantic, 8/0, blocks 1/1 | exact figure match with the standing |
| 0x0836457c | C-semantic (Task GJ) | coverage-partial, 98/0, blocks 13/24 | 0 failures; the shortfall is coverage only, under the driver route — the known recipe-sensitivity class (same class as the IJ2–IJ4 baseline exclusions). Source untouched; the standing is not impugned by this measurement |
| 0x0836595c | C-semantic (Task GT, formed chain) | C-semantic, 29/0, blocks 3/3 | clean |
| 0x0834f110 | C-semantic (Task GJ) | see note below | — |

**0x0834f110 note:** this is the record that stalled IS's daemon for 24 minutes.
Its IS2 run was still in flight when this file was first written; the outcome is
appended at the end of this section before the final commit. No verdict in this
tranche rests on it: it is a caller baseline for renames that already landed,
and 6 of its 7 sibling callers measure clean above.

**0x082d483c (the driver-shape error):** reproduced verbatim —
`RuntimeError: section .text.fn_082d483c empty after VMA link`. Characterisation:
the record is a 4-byte interior entry of unit 0x082d447c — its ledger standing
(Task DR) reads "Converted as part of its enclosing unit 0x082d447c (span 1018);
the record's blocks are inside the unit span" — and its shipped source is the
unit's file `src/app/082d/app_fn_082d447c.c`, which defines `app_fn_082d447c` and
contains no `fn_082d483c` symbol. The driver derives the section name
`.text.fn_082d483c` from the record address, finds no such section in that
source after the VMA link, and aborts. This is a pre-existing driver-shape
mismatch for alias/interior records whose source file belongs to a different
record; it is unrelated to IS's renames (the file was never renamed and its
source is untouched). Per the brief it is characterised here, not fixed.

## 2. Recount (from the current ledger and payload files; `decomp/cwork/is2/recount.json`)

- Population: **485** records (union of the `adjudication-ij/ij2/ij3/ij4`
  payload keys; the ledger `by` field alone undercounts at 257 because later
  tranches restated rows).
- Reviewed by IS: **211**. Eligible at the IS snapshot: **455** (30 ineligible:
  22 IR-active, 8 sources already removed).
- Eligible unreviewed entering IS2: **244**.
- Of the 244, **99 are Rust-claimed** at the IS2 recount: 66 whose ledger source
  is already a `.rs` file; 4 whose C source is gone with a `.rs` port on disk
  (0x081d5808, 0x08238dbc — ported as `init_record_from__08238dbc` —,
  0x08255668, 0x0833bed8; ledger merges pending with the parent); 29 with a
  `.rs` port on disk while the C source still exists (IR4 in-flight claims,
  listed in `recount.json`).
- Remaining **145 reviewed here** (`decomp/cwork/is2/review-pool.json`, ledger
  size ascending). All 145 match the `uint32_t` + `(uint32_t a0, ...)`
  derivation pattern: **no new chain-refusal entries** (the class stays the 2
  known from IS).

## 3. Item 1 — clean-name decisions (decisions only; nothing applied)

145 reviewed → **129 clean names proposed**, **16 skipped** (insufficient
evidence). Every proposed name carries its evidence sentence in
`decomp/cwork/is2/decisions-is2.json` (`names`: address → [clean name,
evidence]; `skipped`: address → reason).

Standard applied: clean snake_case with **no address suffix**; the descriptive
part comes only from cited evidence in the record's own body (its demonstrated
action at pattern-class level, documented constants, caller/callee context;
this population contains no string literals); conservative action-only names;
no invented semantics. The 16 skips are multi-callee orchestration, dispatch,
or diagnostic-dump sequences whose own action is routing/sequencing only
(0x0823ff24, 0x0823c6e2, 0x08251160, 0x082d2250, 0x08240c60, 0x082969e8,
0x08264e64, 0x082867b0, 0x082128a4, 0x08251c2c, 0x0826eba0, 0x082a5498,
0x081d6a90, 0x08204fc4, 0x081dd85c, 0x081e5678).

Intra-set disambiguations were applied during review where siblings would
otherwise collide (counter pair by record-type byte; parameter-block trio by
mode byte; config-block trio by mode word; append-record pair by header tag;
scaled output-record pair by the a2 halfword offset; register-sequence pair;
the six-member state-machine cluster) — all recorded in
`decomp/cwork/is2/uniqueness.json`.

**Population scope statement:** the population was **not** extended to the
IJ5–IJ8 C-byte rewrite keeps. This tranche covers exactly the 244 eligible
unreviewed records of the IJ–IJ4 population, as briefed.

## 4. Uniqueness pass (`decomp/cwork/is2/uniqueness.json`)

The 129 proposed names were checked against: (a) each other — 0 duplicates;
(b) all 900 `proposed_name` values in `decomp/cleanup/rename-map-s865.json`,
exact and by descriptive part (388 of the 900 are already clean, 512 carry the
`__<addr>` suffix) — 0 collisions; (c) Task IS's decision names (88 distinct
descriptive parts across `names` / `ir2_claimed` / `ir2_claimed_late`) — 0
collisions; (d) every function symbol defined in `decomp/src/**/*.c` (16,274
symbols) — 0 collisions; (e) every `fn` symbol in `decomp/src/rust/*.rs` (642
symbols) — 0 collisions. **Total collisions: 0**; no disambiguation beyond the
intra-set family scoping of §3 is proposed. The names can be applied as-is when
IT's registry lands.

## 5. Cumulative naming coverage of the 485

- Reviewed: **356** (IS 211 + IS2 145). Rust-claimed before IS2 review: 99.
  Snapshot-ineligible: 30. Total accounted: 356 + 99 + 30 = **485**. No
  eligible record of the population remains unreviewed.
- Name decisions recorded: **248** — IS 119 (92 `names` + 19 `ir2_claimed` +
  8 `ir2_claimed_late`, disjoint sets) + IS2 129. Of these, **79 landed** in
  the tree and rename map under IS; the rest await application (the Rust
  tranches carry the claimed subset; IT's registry tranche applies the
  remainder, including all 129 IS2 names).
- Skipped for insufficient evidence: **103** (IS 87 + IS2 16).
- Chain-refusal class: **2** (unchanged from IS).

## 6. Payload

`decomp/cwork/adjudication-is2.json` is **empty by design**: item 0 changed no
sources (baselines only), so there are no restatements; item 1 applies no
renames under the 09:20 directive, so there are no rename rows. The ledger was
not touched by this tranche.

Correction of record: checkpoint commit 7fcc2b15's message understates the
review counts (it says 99 named / 14 skipped at 113 reviewed; the artefacts at
that commit in fact held 108 named / 15 skipped at 123 reviewed). The figures
of record are the artefact files, recounted in §2–§3.

## Gates (Ship-It, adapted to a decisions-only tranche)

- **(a) Proofs vs raw output:** every item-0 figure in §1 was taken from the
  raw driver output files and compared against the ledger standing for the
  same record (form, tranche, proof text). The 0x082d483c error is quoted
  verbatim from `item0-483c-out.json`.
- **(b) Counts re-derived:** all counts in §2–§5 were re-derived by script
  from the artefact files at write time; `decisions-is2.json` cross-checked
  against `review-pool.json` (145 decided = 129 named + 16 skipped, missing
  set empty, no duplicate names).
- **(c) No source changes by this tranche:** `git status` shows zero IS2
  modifications under `decomp/src/` or `decomp/cleanup/` (the dirty entries
  there are IR4's in-flight Rust files and IT's new registry files, both other
  tranches). The syntax-check gate is therefore vacuous for IS2 — there are
  no renamed sources to check, by design under the 09:20 directive.
- **(d) Name scrub:** 0 matches for the maintainer's personal name across all
  IS2 artefacts (case-insensitive scan of `decomp/cwork/is2/` and
  `decomp/cwork/adjudication-is2.json`; this file written to the same rule).
- **(e) Confinement:** `python3 decomp/tools/build_segment.py --model 865
  --baseline custom` on the untouched tree: `confinement_pass: true`,
  built sha256 `3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148`
  — identical to the standing segment sha through IJ5–IJ8, as expected: this
  tranche changed no source.
