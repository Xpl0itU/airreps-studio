# RESULTS-NXOA — independent validation of Task OA's rescued set

Task NX-OA (re-dispatch 2), 2026-12-31. Audit/test only —
nothing was fixed. Branch `nxoa-validation` (base
`origin/oa` 683f45692). Population: OA's 48 rescued records
— Tier 1's 47 in-segment (candidate
`oa/tier1/segment-tier1.bin`, sha256 92913ae7…) plus the
Tier-2 beyond-segment record 0x082a13e4 at cave 0x08367000.
Artefacts: `decomp/cwork/nxoa/` (shard accounts in `g1/`,
`g2/`, `seg/`, `boot/`, `ref/`; per-record account in
`nxoa-master-account.csv`).

## Verdict

**40 VALIDATED / 8 NOT VALIDATED.**

The 40: relocated gate exact-hold re-derived under the
tail-exec-repaired runner (gate comparable **1,814 =
baseline 1,814 exactly, 0 failures**), fn_diff IDENTICAL
(**4,857 comparable, 0 divergent, 0 joint_fail**),
reference audit clean, segment confinement clean, boots
identical in full. The exact list is §8.

The 8: every one is a record whose stock function exits
through a **tail call the port does not perform** — the
same class Task NX convicted across the pool, inherited
by these ports from their C twins. OA's legs could not
see it: OA's daemon predates the runner repair, so its
gate abstracted tail arrivals exactly as the pre-OC
runner did. The relocations themselves (caves, thunks,
confinement) are sound for all 48 — the defect is in the
8 ports, not in OA's route. §3 gives each record's
grounds.

## 1. The validation daemon (provenance + one deviation from the brief)

The brief named the repaired-runner daemon by md5
`32ef6f1f…` (OC's build). That binary **cannot execute
this audit**: it has no `cand_addr` support (grep of
origin/oc-fix's formed.rs/main.rs: 0 hits), so it cannot
run a relocated candidate at all. OA's own daemon
(md5 33bd44ee…) has cand_addr but its runner.rs predates
the tail-exec repair (0 tail_exec hits). The runner.rs
delta between this tree and origin/oc-fix is exactly
OC's Phase-0 fix (119 diff lines, nothing else), so the
audit daemon was composed: this tree's ae2run source
(OA's cand_addr lineage) with `src/runner.rs` replaced
by origin/oc-fix's, built in-worktree x86-64-v2 —
md5 `44506103fee29d3fa5b60304ab0f8e9c`. Every shard ran
with `AE2RUN_BIN` pinned to it and recorded the md5.

Cross-validation: fn_diff control 0x0834615c →
IDENTICAL [a:35]. One limitation, verified with both
binaries: NX's exemplar discrimination does **not**
reproduce in this tree's harness revision — 0x082827a8
reads IDENTICAL [a:79 b:105] in-tree under the composed
daemon *and* under OC's canonical 32ef6f1f… binary (the
exposing cases live in the newer oc-wt harness lineage;
comparable tallies differ accordingly). The tail-class
evidence for this population therefore rests on (a) the
repaired runner being in the execution path for every
re-gate, and (b) the independent static exit-form census
(§3), which convicted the same 8 records the gate did —
a 1:1 correspondence, with no ninth record in either
set.

## 2. Relocated re-gates (G1 + G2 + SEG shards)

All 47 Tier-1 records re-gated at their packing caves
(daemon above), exact-hold = comparable ≥ baseline,
0 failures, blocks covered == total ≥ baseline, verdict
== baseline tier; fn_diff re-derived per record
(corpora a+b; corpus c untestable for all 48 — §7).

- **39 of 47 exact-hold**, comparable equal to baseline
  on every record; fn_diff IDENTICAL with 0 divergent
  and 0 joint_fail.
- **8 fail** — §3. Tier-1 gate totals: comparable 1,970
  of 2,313 baseline; 243 failures, **all 243 inside the
  8 convicted records**; the 39 confirmed contribute
  1,784 comparable = their full baseline, 0 failures.
- Tier-2 record 0x082a13e4 (SEG shard): gate exact-hold
  at 0x08367000 (30/0, blocks 8/8, C-semantic); fn_diff
  IDENTICAL, 91 comparable (a 30, b 61 of 62, 1
  non-comparable — the same accounting OA recorded).

fn_diff read IDENTICAL on all 48 records, including the
8 convicted — on those, the verdict is **vacuous where
joint_fail is total**: both twins fail together against
stock, so no divergence can register (e.g. 0x08298d18:
joint_fail 18/18 and 36/36; 0x08294340: 79/79, 72/72).
The gate leg and the static census carry the
convictions; fn_diff's 0-divergent total (4,857 + the
convicted records' comparable) is quoted only with this
caveat attached.

## 3. The 8 convictions — one class, two independent proofs

Static proof (REF shard, fresh Capstone disassembly of
stock span + candidate cave bytes): in each record the
stock function's terminal exit is a tail branch to a
target the relocated port **never branches to and never
calls** — its exits are plain returns (0x08294340 and
0x0825644c's first exit substitute a *different* tail
target). Dynamic proof (G1/G2 gate legs under the
repaired runner): the stock side now executes the tail
body; the candidate does not reproduce its effects.

| entry | cave | stock tail exit → target | gate (mine) vs baseline | fn_diff joint_fail a/b |
|---|---|---|---|---|
| 0x082aeb40 | 0x8310430 | 0x082aeb6e b.w → 0x8267dd4 (direct) | comp 5/80, blocks 8/9, coverage-partial, 0 fail | 0/0 (comparable collapsed to 11) |
| 0x0821283c | 0x8327930 | 0x08212866 b.w → 0x8288c94 (pop+branch) | comp 79/103, **24 fail** (memory writes differ) | 24/35 |
| 0x08298d18 | 0x8323f4a | 0x08298d40 b.w → 0x81fd13c (direct) | comp 0/18, **18 fail** (r0 differs) | 18/36 |
| 0x082d49f8 | 0x8340ab2 | 0x082d4a2c b.w → 0x82d11a0 (pop+branch) | comp 0/21, **21 fail** (r0 differs) | 21/61 |
| 0x08294340 | 0x83264a6 | 0x08294364 b.w → 0x82832ec (pop+branch); port tails to 0x0826be5c instead | comp 0/79, **56 fail** (r0 differs) | 79/72 |
| 0x082b3e56 | 0x8322cdc | 0x082b3e8e b.w → 0x82d11a0 (pop+branch) | comp 0/21, **21 fail** (r0 differs) | 21/61 |
| 0x081e6128 | 0x8326380 | 0x081e6154 b.w → 0x8267e20 (pop+branch) | comp 102/104, blocks 2/4, coverage-partial, 0 fail | 0/0 (231 comparable pass; the shortfall is the tail arm) |
| 0x0825644c | 0x8366d54 | 0x0825647c b.w → 0x8255d18 dropped; first exit 0x08256460 b.w → 0x8255f08 replaced by tail to 0x08257204 | comp 0/103, **103 fail** (r0 differs) | 103/129 (total — fn_diff vacuous) |

Notes: 0x82d11a0 — the target two of these records drop
— is the submit-record function NX convicted five pool
records for dropping; the class is identical, the
mechanism is identical (C twin renders the tail as a
return; the Rust port transcribes the twin). 0x081e6128
and 0x082aeb40 are the coverage form of the same
conviction: once the tail executes, the stock side
faults/skips into the 0x8267dd4/0x8267e20 handler family
(the formed-state wall OC's pulled records hit), so the
corpora collapse instead of diverging — the static proof
is what convicts them, and it is byte-level. Each
conviction's minimized reproduction is the gate command
+ first failing case in `nxoa/g1|g2/repro-gate-*.json`
and the exit site/target pair above (full disassembly
in `nxoa/ref/disasm-dump.json`).

Disposition: all 8 go back to the fix line with these
reproductions (C twin first, Rust mirror, OC's pattern).
Their caves, thunks and placements remain valid — a
fixed port re-gates at the same cave.

## 4. Reference audit (REF shard, own code)

- Stock side: entry-site and bare-interior sets match
  OA's `oa-refcensus.json` **exactly for all 48**;
  contained victims 0 in every span; no bare-interior
  target has a site outside its span → OA's eligibility
  census is confirmed, no leg-1 conviction.
- Candidate side: for all 48 (Tier-2 on the probe's
  common region), changed bytes inside each stock span
  are confined to the first 4; every thunk decodes to
  its assigned cave; no site targets a thunk-window
  interior; every stock entry site still targets the
  entry in the candidate. Two benign extras, both
  cave-internal calls landing on a thunk (entry-point
  entry, as designed): 0x082124a4 ← site 0x0832793a
  (inside 0x0821283c's port), 0x082b4a98 ← site
  0x08366ec0 (inside 0x082a2608's port).

## 5. Segment legs (SEG shard, own builds)

- **Flag-off control: PASS** — segment sha256
  `3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148`,
  report carries no `oa_rescue` block.
- **Tier-1 rebuild: PASS** — sha256 `92913ae7…`,
  byte-equal to OA's `segment-tier1.bin`, and a second
  independent rebuild produced the identical hash.
  Confinement vs the shard's own flag-off build:
  **3,251 diff bytes / 190 ranges / 0 outside** the
  declared spans (recomputed from its own report rows:
  47 thunk + 48 cave-layout spans). Thunks 47/47 decode
  to their caves; span-rest stock-identical 47/47.
- **Census delta re-run: PASS** — site sets unchanged
  for 43/47; the 4 deltas are exactly OA's explained
  ones (head-decode at 0x082aeb40 + 0x081ceac8;
  relocated-port-outgoing at 0x082124a4 + 0x082b4a98);
  `delta_unexplained` empty for all 47; no site targets
  a thunk-window interior.
- **Tier-2 segment + pack: PASS** — probe segment
  sha256 matches OA's; common-length diff vs flag-off =
  exactly the 4 thunk bytes, 0 outside {thunk, block};
  extension byte-equal to OA's block; pack round-trip
  `unpack(pkg, extended bounds) == raw` re-run true,
  package and raw byte-equal to OA's artefacts.

## 6. Boots (BOOT shard + coordinator)

Independent re-runs, full trace JSON compared (not just
summaries): Tier-1 47-record segment vs stock —
**identical in full** (24,002,595 instructions /
50,000,001 cycles / budget / pc 0x4000920 / sp
0x14241180 / ipsr 5 / the single stock fault event /
DSP mailbox writes 0). Tier-2 extended package vs
stock — **identical in full**, same numbers (stock run
independently in the second tree; its full trace equals
the first tree's). Attempt history: one OOM kill on a
stock run, retried — environment, recorded in
`nxoa/boot/attempts.log`.

The 47-record segment boots identical *while containing
7 of the convicted records* — the boot trace never
exercises their exit paths observably. Boot-pass is
necessary, not sufficient (OA's own Limits said the
same); the per-record legs are the behaviour evidence.

**Validated-set segment (coordinator):** the Tier-1
segment rebuilt with only the 39 validated records
(`nxoa/oa-rescue-tier1-39.json`): 39 placed / 0 refused,
sha256 `6e7f111523c6f741f78b69e8f42d1055ebbdea0792976bda5131909b6ca5764e`;
confinement vs flag-off **2,717 diff bytes / 158 ranges
/ 0 outside** declared spans; boot vs stock
**identical in full** (full trace JSON equal,
`nxoa/boot/boot-compare-tier39.json`). The route's
incorporable Tier-1 artefact is this segment, not the
47-record one.

## 7. Fuzz + coverage honesty

No mutation/fuzz driver for relocated candidates exists
in this tree (searched; `decomp/cwork/nx/` is absent
from this branch). The REF shard's named substitution:
the full generated boundary pool (`oa_fn_diff.py
--max-b 100000`) + standing corpora on 8 sampled records
(the first 4 tail-exit records, the three largest
baselines, 0x082a13e4): all IDENTICAL, 0 divergent —
including the 4 convicted records, which is the
expected blindness (their joint_fail patterns match
§2). 0x08202fd0's full-pool run timed out at 1,800 s and
was completed at the standing `--max-b 160` (233
comparable, 0 divergent) — recorded in
`nxoa/ref/fuzz-results.json`.

Coverage honesty, once for the population: fn_diff
corpus (c) is untestable for all 48 records (absent
from the LZ harvest) — every fn_diff verdict here rests
on corpora (a)+(b), exactly as OA's did. Gate block
coverage exists as counts, not block addresses (the
standing harness limit). All evidence is
emulator/harness; nothing here is hardware evidence.

## 8. Closing statement — what a build may incorporate

**Via the relocation route, exactly these 40 records:**

Tier 1 (39, in the §6 validated-set segment):
0x081cd39c, 0x081ceac8, 0x081ddc9c, 0x081ecfe8,
0x081f05d4, 0x081f4618, 0x081fcb3c, 0x08202fd0,
0x082091d8, 0x0820ebcc, 0x0820ecd4, 0x082124a4,
0x08217338, 0x0821a27a, 0x0821d744, 0x0821e0c0,
0x0823f23c, 0x08240064, 0x08243124, 0x082431ae,
0x08244bec, 0x0824b828, 0x08281f64, 0x0829b89c,
0x0829cfa8, 0x082a2608, 0x082a56b0, 0x082a60ea,
0x082a7b70, 0x082abfb8, 0x082b4a98, 0x082b7c4c,
0x082b8484, 0x082cc010, 0x082d057c, 0x082e8c66,
0x0834a2cc, 0x0834b6d0, 0x08364e20.
Tier 2 (1): 0x082a13e4, via the extended-segment route
proven in §5–§6. The machine-readable list of record is
`nxoa-master-account.csv` (nxoa_verdict = VALIDATED,
40 rows).

**NOT incorporable:** the 8 records of §3
(0x082aeb40, 0x0821283c, 0x08298d18, 0x082d49f8,
0x08294340, 0x082b3e56, 0x081e6128, 0x0825644c) — back
to the fix line with the §3 reproductions.

**Not cleared by implication (untouched by this pass):**
the 14 odd-cave OUT records, the 216
eligible-but-unattempted, the 44 census-ineligible, the
8 `.bss` records.

**Named residual, restated exactly:** the on-device
FOTA mover's behaviour with a CM4 mover length above
0x19D000 is proven by no artefact. The Tier-2 record's
validation is emulator validation; it is not device
validity, and any flash decision remains the
maintainer's separate call.

Boundaries held: ledger.json untouched, v5
package/manifest byte-frozen, JV3 branch untouched,
nothing built into any package, nothing flashed.
