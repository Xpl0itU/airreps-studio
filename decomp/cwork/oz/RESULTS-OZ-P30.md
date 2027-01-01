# RESULTS-OZ-P30 — Task OZ Phase 3-0: build_segment.py guard fix (Task PH Item 2)

Branch `oz-expansion` @ 96cf3de9f + this commit. Emulator/build
work only; nothing flashed, nothing published, JV4 artefacts
untouched (read-only). Evidence artefacts in `decomp/cwork/oz/p30/`.

## The fix (one paragraph)

In `decomp/tools/build_segment.py`, `contained_entry_violations`
no longer excludes ledger Rust candidates from its victim set,
and the TRUNCATE recovery's `all_victims` list in the call site
no longer excludes them either (20 insertions / 13 deletions,
comments + docstring updated, no other code touched). PH's
smaller consumable form was the first option (evaluate
non-placed Rust candidates in the contained-entry guard): guard
A runs first and already refuses any container whose audited
span reaches an *attempted* Rust entry (`rentries`), and the
contained-entry guard runs only on guard A's accepted set, so
removing the exclusion adds exactly the non-attempted Rust
candidates — the two guards' victim sets now union to every
census entry. No existing refusal was weakened: the change only
adds victims, and the TRUNCATE `all_victims` change only moves
G earlier (to the first contained census entry of any form), so
a truncated placement can no longer overwrite a Rust candidate
past the old G.

## Proof leg 1 — PH audit catches the shipped v7 build

PH's `audit_entries.py` (copied verbatim into `p30/`, inputs =
the jv4-clone artefacts it was written against) run on JV4's
shipped v7 segments, `p30/audit-leg1.txt` / `audit-output.json`:

- Artefact A (sha 815cd3b5…): 170 placed (116 in-span + 54
  relocated), 11,480 non-placed census entries checked,
  AFFECTED 17 rows = the 3 Class-1 victims, each reported
  twice (inside-in-span-written-span + entry-bytes-differ):
  0x0828f5bc (owner 0x0828f5a4, 22→26 B, pkg `31bf0746` vs
  stock `f7b50746`), 0x08263814 (owner 0x0826378c, 114→138 B,
  `f7e7314b` vs `f0b5314b`), 0x082aeb40 (owner 0x082aeae2,
  92→114 B, `02213d70` vs `042811d8`); plus the 1 named
  contained alternate 0x081cb2d4 (×2 rows) and the 9
  MagicPairing module-superseded entries PH attributes to the
  declared module region. 65 in-span records have
  audited > census span.
- Artefact B (sha 28310fdb…): 171 placed, 11,479 checked,
  AFFECTED 17, same 3 victims.

The check demonstrably catches the known-bad build.

## Proof leg 2 — the fixed guard fires; Class-1 == 0 after

JV4's full segment cannot be rebuilt byte-for-byte on
oz-expansion (the JV4 recipe/allowlist/oa-rescue machinery
exists only on the `jv4` branch; oz-expansion's builder has
none of it — `git diff jv4 oz-expansion -- decomp/tools/` is
−4,791 lines of JV4-only machinery). The corruption
configuration was therefore reproduced and re-run in the two
forms this tree supports, both with JV4's placed set as input:

(a) Guard-level, exact JV4 spans (`p30/guard_delta.py`,
`guard-delta.txt`): the builder's own
`contained_entry_violations`, pre-fix vs fixed, over JV4
Artefact A's 116 in-span placed records at their JV4 audited
spans (reloc3d/report-joint.json span_adjustments; census span
where unadjusted), oz census/ledger, stock segment.
Pre-fix: **0 violations** (the guard was blind, exactly as
shipped). Fixed: **exactly 3 violations** — owner 0x0826378c →
victim 0x08263814 (outside site 0x8264b30), owner 0x0828f5a4 →
victim 0x0828f5bc (outside site 0x8290068), owner 0x082aeae2 →
victim 0x082aeb40 (outside sites 0x829c0f6, 0x82a707e) — PH's
victim set and outside sites, no more, no fewer. All 3 victims
are ledger Rust candidates JV4 did not attempt (not in the
172-record in-span allowlist).

(b) Builder-level (`--rust-ports --rust-subset` = the 3 owners,
standing recipes, scratch output in `p30/`): oz's standing
audited spans are 22 B (0x0828f5a4), 132 B (0x0826378c) and
122 B (0x082aeae2), so only the third reaches its victim on
this tree. Pre-fix build placed all 3 and corrupted
0x082aeb40's entry (`06f8012b` vs stock `042811d8`; PH audit
adaptation, `p30/audit-prefix.txt`: Class-1 = 2 rows, the one
victim in both classes). Post-fix build
(`p30/report-owners3-postfix.json`, segment sha bc830280…,
confinement PASS, 8,160 B inside / 0 outside): **0x082aeae2
refused by name** — "contained-entry guard: audited span
contains census entry 0x82aeb40 (referenced from outside the
span at 0x829c0f6 (+1 more))" — TRUNCATE proof did not rescue
it, and 0x082aeb40's packaged entry bytes are stock
(`042811d8`). The other two owners place legitimately (their
standing spans never reach their victims — the fix does not
over-refuse). PH audit on the post-fix segment
(`p30/audit-postfix.txt`): **Class-1 == 0**; the only
AFFECTED rows are the same 9 MagicPairing module-superseded
entries as in JV4's own audit.

A full 116-record subset build was also attempted pre-fix on
this tree and fails at link for unrelated tree divergence
(standing-recipe sections of records whose JV4 recipes /
OC-fixed sources are not on oz-expansion overlap residue,
e.g. 0x081cd3d0, 0x08295d64) — it is not used as evidence.

### Placement delta vs JV4's 170 (exact list)

Guard-flagged by the fix, from leg 2(a) over the whole JV4
in-span set: **exactly 3 records** —

| Owner | Victim | JV4 audited span | Disposition under the fix |
|---|---|---:|---|
| 0x0826378c | 0x08263814 | 138 B (census 114) | refuse, or TRUNCATE to G=136 B if the recipe build's truncate_proof passes |
| 0x0828f5a4 | 0x0828f5bc | 26 B (census 22) | refuse, or TRUNCATE to G=24 B if truncate_proof passes |
| 0x082aeae2 | 0x082aeb40 | 114 B (census 92) | refuse, or TRUNCATE to G=94 B if truncate_proof passes |

No other JV4 in-span record is flagged; the 54 relocated
records are untouched by this guard (their cave writes were
already Class-1-clean in PH's audit). So Artefact A's placed
total moves 170 → **167** if all three refuse outright, or up
to 170 with any owner rescued by TRUNCATE (a truncated owner
still places, with stock bytes preserved from the victim on).
Per-record TRUNCATE outcomes at JV4 recipes cannot be measured
on oz-expansion (no JV4 recipe machinery here); the one
standing-recipe measurement available, 0x082aeae2 in leg 2(b),
refused outright. Phase 3 must budget the population as
167–170, not 170-flat.

## Proof leg 3 — no-op control

Flag-off build (`--model 865 --baseline custom`, no
`--rust-ports`) on the fixed tree reproduces the standing
segment **sha256
3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148**
with confinement PASS (17 declared regions, 8,012 diff bytes,
8,012 inside / 0 outside) — byte-identical to the same build
run pre-fix on this tree (`p30/build-flagoff-{pre,post}fix.log`).
The fix moves nothing when Rust ports are off.

## Standing note (not done here, per task)

oz-expansion must incorporate main commit **193fe2378** (PH's
0x0828f5bc fix, gate IDENTICAL 237/0/0) before Phase 3.
Checked: `git merge-base --is-ancestor 193fe2378 oz-expansion`
→ **NO** (exit 1); the commit is an ancestor of origin/main
(exit 0). Not merged in this task, as instructed.

Skipped: no JV4-machinery port to oz-expansion (out of scope;
Phase 3 owns that decision). Risk: leg 2's builder-level
refusal is proven at standing recipes for one owner and at
guard level for all three; a Phase-3 build with recipes must
re-run PH's audit post-build (Class-1 == 0) as PH prescribed.
