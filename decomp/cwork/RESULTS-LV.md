# RESULTS-LV — migration of the LK-unblocked B1 records (Task LV, 2026-12-28)

Batch: the 49 records LK's re-simulation found stageable under the
fixed generator, plus the 0x0831bbaa / 0x0831bc3e pair migrated
together — **51 records, all migrated**. Every record is a
restatement (clean-name migration); no standing changes form, and
the ledger headline is unmoved (§6). Payload:
`decomp/cwork/adjudication-lv.json`, integrated into
`decomp/ledger.json` by this tranche (§6). Artefacts:
`decomp/cwork/lv/` (batch, simulation, variants, gate rows,
caller rows, regen census, scripts).

## 1. Tool source (the fixed generator)

The brief's prerequisite: the fixed `gen_name_registry.py`
(carried-name state, `assign_clean_names`) is the only generator /
simulator used. At tranche start Task LU had **not** landed LK on
origin/main (verified: no `test_lk.py`, no RESULTS-LK, model-v2
simulator on main), so the fixed generator was taken from
**commit 5ef18b6c in lk-wt**, cherry-picked into the LV scratch
worktree as cbc70751. LU has since landed the identical fix on
origin/main (`assign_clean_names` verified present there at push
time); the cherry-pick is content-identical and drops on rebase.
The pre-fix generator was never used.

Worktree discipline: the shared tree was mid-interactive-rebase,
so all work ran in a scratch worktree (`lv-wt`) based on
origin/main a5135fd1.

## 2. Batch

- 49 records: LK's `lk-resim.json` greedy-stageable set, each with
  its original IT2 chunk gate row (25 chunk-1, 6 chunk-2,
  18 chunk-3).
- Head 0x0831bbaa: the 50th stability-refused record (IT2 chunk-2
  row). Its registry symbol was shared with its unit sibling.
- Sibling 0x0831bc3e: outside B1 (IT2 selection class
  "derivation-diff (B4)"); Task DQ's gen_band conversion of the
  whole unit (span 152 from the head), ledger size 4, standing on
  DQ's unit proof — so its gate legs ran at gate_address
  0x0831bbaa / gate_size 152 over the unit source, baseline held
  to its own ledger standing.

## 3. Simulation (fixed generator / simulator pair)

| run | result |
|---|---|
| all 51 | clean: 0 duplicates, 0 not-landing, 0 renamed others |
| only the 49 (control) | clean — reproduces LK |
| pair only | clean |
| head only | REFUSES (1 duplicate, 1 not-landing) |
| sibling only | REFUSES (same) |
| greedy over the 49 | 49/49 stageable |

Together-or-not-at-all is confirmed on this tree, not just in
LK's: neither pair member stages alone. Simulator faithfulness
check passed (0 bystander mismatches; its default B1 run under
the fixed model gives 149/150, the one refusal being the head
without its sibling).

## 4. Variants and exact-hold gates

Variants were built with IT2's `make_variants2.transform`
imported verbatim (one definition, so staged bytes are the
gated bytes), plus one documented LV extra substitution of the
same EXTRA_SUBS kind: the sibling source's entry label
`L0831bbaa` → `Lunit_entry` (the label is the unit head's
address as a whole name; labels are function-local, never reach
.text, and the gate's byte comparison covers the change).
0 leftovers across 51 variants.

Gate (IT2 criteria unchanged: baseline reproduces the standing
at ≥ its tier, 0 failures, full block coverage; variant ==
baseline on verdict, comparable, failures, blocks and candidate
.text bytes): **51/51 done** (`lv-rows.jsonl`). Both pair
members hold exactly (head: 28 comparable, 1/1 blocks; sibling
at unit span: 29 comparable, 1/1 blocks).

Gate environment, stated for provenance: lv-wt had no admitted
in-tree ae2run build and a cold build was abandoned; legs ran
against the daemon binary pinned through the client's
documented gate-harness mechanism (`AE2RUN_BIN` +
`AE2RUN_HOST_OFF=1`) — the canonical build in the iv4-wt clean
checkout, sha256
`dfbca9562dc1f460de42ddc239b8bda8adc5c8a031c3f5250b2e256f3932ef0f`,
whose gates reproduced standings throughout Task IV4. Baseline
and variant legs of every record ran through the same daemon.

## 5. Caller gates (IT2/LJ practice, IS precedent)

177 distinct converted callers bind a batch record (by
`ext_<addr>` or clean name); cap-48 deterministic sample gated,
baseline leg only: **24 reproduce, 21 baseline-not-reproduced,
3 driver errors** (cprobe RuntimeError / empty driver output —
the callers' own chain failures on this tree, itemised in
`lv-caller-rows.jsonl`). Skipped and counted: 1 in an active
tranche set (0x08251c2c), 45 whose source is missing on this
tree state. Per the IS precedent these are pre-existing caller
properties and do not block the batch; no caller binds either
pair member.

## 6. Staging, registry, ledger

- 51 sources moved to their clean-name paths, 0 drift (staged
  bytes == gated variant bytes for every record). The pair's
  files: `leaf_push_lsls_cmp_ldrh.c` (head) and
  `leaf_push_lsls_cmp_ldrh_alt.c` (sibling — the `_alt`
  distinguisher kept, address suffix removed; the only
  collision-free naming, as both files define one symbol).
- Registry regenerated deterministically at the settled tree
  state with the fixed generator (overlay-ledger route) and
  committed with the batch: entries 7,198 → 7,183.
  **Clean-name changes outside the staged set: 0** (and 0 among
  all common entries). Source changes: 51 batch + 39 pre-existing
  tree repoints; symbol changes: 51 batch + 6 drift; added 30 /
  removed 45 entries and named rows 670 → 663 are population
  drift (45 missing-source rows itemised in
  `registry-census-lv.json`), the same class LK reported.
- **The pair's name is ambiguous by design.** The generator
  derives a symbol's defining address from its address suffix;
  the migrated symbol `leaf_push_lsls_cmp_ldrh` has none and two
  rows, so the name is flagged in `ambiguous_clean_names`
  (2 → 3) and binding resolution must refuse it — the
  generator's documented rule. Precedent in the shipped
  registry: `default_bt_a2dp_sink_vendor_frame_size_parser` and
  `scatter_copy`, all rows named. The refusal is dormant: no
  source outside the pair's own two files references the name
  (grep-verified), and §5 found no caller binding either member.
  Both entries carry clean_name == symbol ==
  `leaf_push_lsls_cmp_ldrh` at the new source paths.
- Ledger integration (this tranche, from the scratch worktree):
  record-diff = exactly the 51 payload rows, `c_conversion`
  only, subfields by/date/proof/source (LJ's shape; the ledger
  `symbol` field keeps its pre-migration text, as in LJ's IT2
  integration). Recount: **7,223 in C of 11,228** (7,206
  C-semantic + 17 C-byte) — unmoved, as restatements require.
- Confinement, staged tree and again after integration:
  `"confinement_pass": true`, built segment sha
  `3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148`
  unmoved.

## 7. Closing census

- Clean-name migration cumulative: 58 (IT2) + 29 (LJ) + 51 (LV)
  = **138 records**.
- B1 remainder: 279 at LJ/LK's count = 216 never-in-batch + 50
  stability-refused + 13 recipe-sensitivity. This batch takes
  all 50 stability-refused (the 49 + the head, the 50th, via the
  pair). **B1 remainder: 229** = 216 never-in-batch + 13
  recipe-sensitivity.
- The sibling 0x0831bc3e came from outside B1 and is not counted
  against the 279. It was classed with the B4 group in IT2's
  selection data; B4 stands at 101 (IT2's count) — whether the
  sibling stood inside that 101 was not re-derived here, so no
  adjusted B4 figure is claimed.
- B2 (238 hub-blocked) and B3 (6,574 placeholders) untouched,
  still queued behind B1's remainder.

## 8. Gates

- Simulation before staging (§3): pass, fixed generator only.
- Exact-hold gate per record: 51/51 (§4).
- Caller gates: run and itemised (§5), non-blocking per IS.
- Registry landing verification: every staged record's entry
  has symbol == clean_name == assigned name and source == new
  path; pair ambiguity as §6; clean-name changes outside the
  staged set: 0.
- Syntax: gcc13 + gcc15 `-fsyntax-only` over all 51 staged
  sources as a set: 0 failures. ADDRTOK grep gate per staged
  file: 0 address-shaped tokens.
- Confinement: pass, segment sha unmoved (§6).
- Name scrub over all LV artefacts, the payload, the registry
  and this file: **0** (pattern from `~/workspace/.scrub-name`,
  read, never printed). The maintainer's personal name appears
  nowhere in this batch.
