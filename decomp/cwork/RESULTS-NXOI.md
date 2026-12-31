# RESULTS-NXOI — independent spot re-validation of Task OI's 5 FIXED records

Task NX-OI, 2026-12-31. Audit/test only — nothing was
fixed. Branch `nxoi-validation`, based on `oi-fix`
(`70d2eaa2a`). Population: exactly the 5 records OI
marked FIXED-and-provable out of the 8 NX-OA convicted
(0x0821283c, 0x08298d18, 0x082d49f8, 0x082b3e56,
0x0825644c). Artefacts: `decomp/cwork/nxoi/` (per-record
account in `nxoi-master-account.csv`; gate/fn_diff JSONs
at original and final caves; tail traces; joint segment
+ confinement + boot artefacts).

## Verdict

**5 of 5 VALIDATED.** Every leg re-derived, none copied:
the relocated gates and fn_diff tallies reproduce OI's
account digit-for-digit at the original caves, the tail
targets are directly observed executing on the stock
side, fitting placements are established for the four
records whose fixed blobs outgrew their OA caves, and a
joint segment carrying the validated 39 + these 5
passes confinement and boots identical in full to
stock.

**Cleared for incorporation via the relocation route:
the 45 records** — NX-OA's 40 (39 Tier-1 + Tier-2
0x082a13e4) plus these 5. The joint Tier-1 segment
below carries 44 of them (the Tier-2 record travels the
extended-segment route NX-OA proven, unchanged).

## 1. The validation daemon (verified, not rebuilt)

The composed audit daemon NX-OA built (OA-lineage
ae2run source + `origin/oc-fix`'s tail-exec `runner.rs`,
x86-64-v2) still exists at
`~/workspace/airreps/nxoa-daemon-src/target-v2/release/ae2run`
and its md5 is exactly the charter value
`44506103fee29d3fa5b60304ab0f8e9c` — it has both
`cand_addr` support and the tail-exec repair, so no
rebuild was needed. Cross-validation before trusting
it: control 0x0834615c fn_diff IDENTICAL [a:35],
joint_fail 0 (`nxoi/control-0834615c.json`), matching
OI's and NX-OA's control runs. Every leg below ran
with `AE2RUN_BIN` pinned to this binary.

## 2. Tail targets observed executing on the stock side

Instrument: the daemon's cover job with per-case trace
(`nxoi/tail_trace.py`), run over the standing 128
coverage cases on each record's stock bytes. The trace
records every out-of-span arrival; an arrival at the
tail target is stock execution reaching the tail
branch. (Cover mode abstracts the arrival after
recording it; the repaired-runner gate in §3 is where
the tail body executes and its effects are compared —
the two legs together are the observation the brief
asked for.)

| entry | stock tail target(s) | arrivals / 128 cases |
|---|---|---|
| 0x0821283c | 0x08288c94 | 28 |
| 0x08298d18 | 0x081fd13c | 72 |
| 0x082d49f8 | 0x082d11a0 | 127 |
| 0x082b3e56 | 0x082d11a0 | 127 |
| 0x0825644c | 0x08255f08 (nonzero path) | 126 |
| 0x0825644c | 0x08255d18 (zero path) | 2 (the all-zero cases) |

No record's pass rests on an unexercised tail arm:
every tail target is reached by stock execution, and
for 0x0825644c both exit tails are reached. Full
arrival maps in `nxoi/tail-*.json`.

## 3. Re-gates + fn_diff (independent re-runs)

At the **original OA caves**, my runs reproduce OI's
claimed tallies exactly — comparable, failures, blocks,
fn_diff comparable and blob bytes all digit-identical
to RESULTS-OI (OI: 103/18/21/21/103 comparable, 0
failures; fn_diff 233/54/82/82/232, joint_fail 0).
That agreement is itself a cross-check of OI's
account; the verdicts here rest on my runs, not on
the agreement.

At the **final caves** (§4), the four moved records
re-gated and re-diffed at their new link bases with
the same results: exact-hold (comparable == baseline,
0 failures, blocks full, tier C-semantic) and fn_diff
IDENTICAL with joint_fail 0 on corpora a+b. Corpus
(c) is untestable for all 5 (absent from the LZ
harvest), exactly as for OA and NX-OA — every fn_diff
verdict rests on corpora (a)+(b).

## 4. Placement feasibility — the cave problem, closed

OI's caveat: four fixed blobs exceed their OA cave
lengths. From OA's cave census (`oa/oa-caves.json`,
candidate caves only), excluding the ranges the
validated-39 packing already occupies, each oversized
record was assigned a bigger cave. Three of the four
donor runs start at odd addresses; placement starts at
the even neighbour (usable length = run length − 1),
the alignment the gate compile and the segment build
both handle. 0x08298d18's blob (84) fits its original
cave (104) and does not move.

| entry | blob | final cave | usable len |
|---|---|---|---|
| 0x0821283c | 84 | 0x83240f4 | 138 |
| 0x08298d18 | 84 | 0x8323f4a (original) | 104 |
| 0x082d49f8 | 78 | 0x8340652 | 234 |
| 0x082b3e56 | 90 | 0x8366c84 | 128 |
| 0x0825644c | 116 | 0x8323b5c | 570 |

No two of the 44 placements overlap (checked over the
joint rescue file, `nxoi/oa-rescue-tier1-44.json`).

## 5. Joint segment (validated 39 + these 5)

Built with `build_segment.py --model 865 --baseline
custom --oa-rescue nxoi/oa-rescue-tier1-44.json`:

- **44 placed / 0 refused.** The build's own layout
  sizes for the 5 (84/84/78/90/116) match the gate
  blob bytes exactly.
- Segment sha256
  `0360c19f79fb0f56056d7f6791dfdff8a0ce45c9de99a2b67e72bce0f403cc7f`
  (`nxoi/segment-tier1-44.bin`).
- Flag-off control reproduced first: sha256
  `3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148`.
- **Confinement** (NX-OA SEG method; declared spans
  recomputed from my own report's `oa_rescue` rows —
  44 thunk spans + 44 cave layout spans): **3,165
  diff bytes / 190 ranges / 0 outside** declared spans
  vs my flag-off build. All 44 thunks decode to their
  assigned caves; every record's span-rest is
  stock-identical (`nxoi/confinement-44.json`).
- **Boot**: the 44-record segment spliced into the
  stock image and packed (round-trip asserted) boots
  **identical in full** to stock — 24,002,595
  instructions / 50,000,001 cycles, Δ0, same fault
  event, full trace JSON equal (`nxoi/boot/`). As
  NX-OA noted for its segments, boot-pass is necessary,
  not sufficient; the per-record legs in §2–§4 are the
  behaviour evidence.

Scope note: the 39's per-record verdicts are NX-OA's
and were not re-derived here (out of population);
what this pass adds for them is only their presence in
the joint build's confinement and boot legs, which
cover the segment as an artefact.

## 6. Closing statement — the cleared list

**Cleared for incorporation via the relocation route:
45 records.**

- NX-OA's 40: Tier-1 0x081cd39c, 0x081ceac8,
  0x081ddc9c, 0x081ecfe8, 0x081f05d4, 0x081f4618,
  0x081fcb3c, 0x08202fd0, 0x082091d8, 0x0820ebcc,
  0x0820ecd4, 0x082124a4, 0x08217338, 0x0821a27a,
  0x0821d744, 0x0821e0c0, 0x0823f23c, 0x08240064,
  0x08243124, 0x082431ae, 0x08244bec, 0x0824b828,
  0x08281f64, 0x0829b89c, 0x0829cfa8, 0x082a2608,
  0x082a56b0, 0x082a60ea, 0x082a7b70, 0x082abfb8,
  0x082b4a98, 0x082b7c4c, 0x082b8484, 0x082cc010,
  0x082d057c, 0x082e8c66, 0x0834a2cc, 0x0834b6d0,
  0x08364e20; Tier-2 0x082a13e4.
- This pass's 5, at the §4 caves: 0x0821283c,
  0x08298d18, 0x082d49f8, 0x082b3e56, 0x0825644c —
  all in the §5 joint segment (sha256 `0360c19f…`).

**Not cleared by this pass:** OI's 3 PULLED records
(0x082aeb40, 0x08294340, 0x081e6128 — transcriptions
stand; their unblock is the formed-state/full-image
runner work), and the untouched OA residue classes
(14 odd-cave OUT, 216 eligible-but-unattempted, 44
census-ineligible, 8 `.bss`).

**Named residual, restated:** nothing here is device
evidence. All legs are emulator/harness; the Tier-2
record's FOTA-mover question (on-device mover
behaviour with a CM4 mover length above 0x19D000,
proven by no artefact) is untouched by this pass, and
any flash decision remains the maintainer's separate
call.

Boundaries held: ledger.json untouched, v5
package/manifest byte-frozen, JV3 branch untouched,
nothing built into any package, nothing flashed.
