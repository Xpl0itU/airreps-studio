# RESULTS-NE2 — Task NE-T2: frame-zero optimization, hot records only

Worktree `~/workspace/airreps/ne2-wt`, branch `ne2-work` at
origin/main `f67430f04`. Verdict first: **the hot set is
empty.** No family record has any evidence of running
often on a real path, so no port was modified, nothing
was gated, and there are no discards. This is the result
the work order names as valid; the evidence follows.

## §1 Family re-derived (MZ §2 rule)

`mj_analyse` rule (MJ snapshot-3 ratio in [0.66, 0.76])
applied to `decomp/cwork/mj/mj-rows.jsonl` (read from the
mz-wt artefact copy; the `mj/` directory and
`mz-benchmarks.csv` are untracked artefacts, absent from
origin/main): **73 records, C 31,239,325 insns, RS
20,922,779, ratio 0.6698** — identical to MZ §2's exact
sums and MJ's printed aggregates. Family membership is
the 73 addresses in the §4 table.

## §2 Hotness evidence — sources and what each covers

1. **CM4 trace-prof boot path** (RESULTS-ID §4;
   `trace-prof-cm4-hist.json`): a per-PC executed-
   instruction histogram over the genuine SoC boot path,
   21,122,284 instructions, pass-2 replay deterministic,
   histogram sum reconciled. Attribution here re-done by
   census range [address, address+size), the report's
   own CM4 rule. This covers every family member (stock
   image, all census ranges present). It covers the
   boot path only: it ends in the periodic service loop;
   no pairing, connection, or streaming activity occurs
   in it.
2. **LO full-boot entry attribution** (RESULTS-LO §1;
   driver `emulator/lo_entries.ts`, span set
   `lo-scratch/steps/s0-full/subset.json`): over the
   full s31 boot (24,002,595 stock insns, 50,000,002-
   cycle budget) exactly **one** placed-span entry was
   recorded — 0x08267e78, once, at cycle 14,072,862 —
   and zero contained-entry entries. 0x08267e78 is not
   a family member (MJ ratio 1.1689). 54 of the 73
   family members were in that 233-span set; all 54
   recorded **zero** entries. The other 19 were not
   placed spans, so this source does not cover them;
   source 1 does.
3. **LZ trace harvest** (`lz/harvest-boot.json`): the
   harvester watched exactly three targets over the
   boot — 0x083439e0, 0x0834615c (0 snapshots each) and
   0x08267e78 (1 snapshot). No family member was a
   watched target, so this source gives no family
   evidence either way; it corroborates source 2's
   single boot-executed record.
4. **JV2 boot legs** (RESULTS-MZ §2): stock / C-only /
   Rust-bearing boots are instruction-identical but for
   the explained +74 of the one entered placed record —
   no further family execution on the boot path.
5. **Gate-corpus C mass** (mj-rows `c_insns`, §4 table):
   how much code the records' formed corpora exercise
   per gate pass. It is a corpus-workload proxy, **not**
   real-path frequency, and was not used to promote any
   record to hot. (It is large for the family precisely
   because the corpora re-run each record's frame build
   ~100 times; the boot path shows the firmware itself
   does not.)
6. **DSP trace-prof** (RESULTS-ID §3): Xtensa address
   space, pinned audio drives; no CM4 family address
   appears in it. No evidence.

No instrumented trace of a post-boot real path (pairing,
connection, audio streaming on CM4) exists in the
artefacts. For such paths every family record is
**unknown** — no evidence either way — and unknown is
not hot under the work order.

## §3 Classification

- **Hot: none (0 of 73).** No source shows any family
  member executing repeatedly, or at all beyond a
  single boot call.
- **Cold at boot: 73 of 73.** On the trace-prof boot
  path, 71 family members execute **0 instructions**
  (entry PC never hit). Two execute exactly once:
  - 0x08266a08 — entry PC hit 1 time, 18 instructions
    in range. Cross-check: it was in LO's placed-span
    set and recorded 0 entries in the s31 package boot
    (different image/configuration; both boots agree it
    is at most a single call).
  - 0x081d5808 — entry PC hit 1 time, 9 instructions in
    range. Not in LO's span set (no cross-check).
  One entry in 21,122,284 boot instructions is a
  cold-path call, not a hot path. Family total on the
  boot path: **27 instructions of 21,122,284 (0.00013%)**.
- **Unknown (post-boot paths): 73 of 73**, per §2 — no
  trace evidence exists for those paths.

## §4 Per-record table

Gate C/RS are the MJ snapshot-3 corpus totals (proxy,
§2 item 5 — not frequency). Boot entry/range counts are
from the trace-prof histogram (§2 item 1).

| record | gate C insns | gate RS insns | boot entries | boot insns in range | class |
|---|---|---|---|---|---|
| 0x0823ed18 | 708,289 | 475,411 | 0 | 0 | cold-at-boot |
| 0x08274d3c | 700,587 | 469,622 | 0 | 0 | cold-at-boot |
| 0x0824b16c | 698,892 | 467,801 | 0 | 0 | cold-at-boot |
| 0x08228ea0 | 697,633 | 466,748 | 0 | 0 | cold-at-boot |
| 0x08265674 | 696,455 | 464,591 | 0 | 0 | cold-at-boot |
| 0x08266a08 | 696,449 | 465,034 | 1 | 18 | cold-at-boot (single entry) |
| 0x081faf6c | 696,012 | 464,752 | 0 | 0 | cold-at-boot |
| 0x081fea6c | 670,683 | 450,039 | 0 | 0 | cold-at-boot |
| 0x08255668 | 647,017 | 434,639 | 0 | 0 | cold-at-boot |
| 0x081cb26c | 645,164 | 435,969 | 0 | 0 | cold-at-boot |
| 0x081ed7f0 | 643,644 | 432,527 | 0 | 0 | cold-at-boot |
| 0x08263814 | 642,926 | 433,019 | 0 | 0 | cold-at-boot |
| 0x081ce5f4 | 641,786 | 429,103 | 0 | 0 | cold-at-boot |
| 0x081ff6d4 | 641,468 | 428,581 | 0 | 0 | cold-at-boot |
| 0x081e4fc8 | 641,381 | 431,158 | 0 | 0 | cold-at-boot |
| 0x082969e8 | 639,738 | 428,693 | 0 | 0 | cold-at-boot |
| 0x082777dc | 637,261 | 426,626 | 0 | 0 | cold-at-boot |
| 0x08271cdc | 637,158 | 429,407 | 0 | 0 | cold-at-boot |
| 0x0833bed8 | 636,987 | 425,947 | 0 | 0 | cold-at-boot |
| 0x0825a0fc | 636,746 | 425,700 | 0 | 0 | cold-at-boot |
| 0x08201074 | 636,439 | 425,364 | 0 | 0 | cold-at-boot |
| 0x08258c10 | 636,437 | 425,699 | 0 | 0 | cold-at-boot |
| 0x08275d20 | 636,435 | 426,099 | 0 | 0 | cold-at-boot |
| 0x0825e0ec | 636,049 | 425,820 | 0 | 0 | cold-at-boot |
| 0x08277cc4 | 636,025 | 425,081 | 0 | 0 | cold-at-boot |
| 0x082110e0 | 635,721 | 424,314 | 0 | 0 | cold-at-boot |
| 0x081fdbc8 | 635,371 | 424,737 | 0 | 0 | cold-at-boot |
| 0x081fd3f4 | 635,304 | 424,257 | 0 | 0 | cold-at-boot |
| 0x0822d1fc | 550,199 | 373,283 | 0 | 0 | cold-at-boot |
| 0x08264e64 | 544,614 | 364,544 | 0 | 0 | cold-at-boot |
| 0x0828f67c | 542,992 | 362,938 | 0 | 0 | cold-at-boot |
| 0x08257b20 | 515,677 | 346,436 | 0 | 0 | cold-at-boot |
| 0x08294a64 | 508,434 | 341,160 | 0 | 0 | cold-at-boot |
| 0x0827ab5c | 506,360 | 338,509 | 0 | 0 | cold-at-boot |
| 0x0826eba0 | 496,922 | 333,241 | 0 | 0 | cold-at-boot |
| 0x0828f704 | 493,440 | 329,293 | 0 | 0 | cold-at-boot |
| 0x081d6d98 | 491,775 | 329,035 | 0 | 0 | cold-at-boot |
| 0x082840a4 | 488,615 | 326,902 | 0 | 0 | cold-at-boot |
| 0x08294bc0 | 488,299 | 326,665 | 0 | 0 | cold-at-boot |
| 0x08218d80 | 488,169 | 326,214 | 0 | 0 | cold-at-boot |
| 0x08297efc | 488,141 | 326,428 | 0 | 0 | cold-at-boot |
| 0x082cac18 | 487,588 | 325,796 | 0 | 0 | cold-at-boot |
| 0x083536a4 | 394,396 | 264,933 | 0 | 0 | cold-at-boot |
| 0x081e7abc | 391,185 | 261,806 | 0 | 0 | cold-at-boot |
| 0x08270758 | 364,296 | 243,647 | 0 | 0 | cold-at-boot |
| 0x0827acc0 | 357,953 | 239,296 | 0 | 0 | cold-at-boot |
| 0x081e5378 | 296,189 | 197,994 | 0 | 0 | cold-at-boot |
| 0x081d5808 | 289,627 | 193,280 | 1 | 9 | cold-at-boot (single entry) |
| 0x081f67d4 | 253,068 | 168,975 | 0 | 0 | cold-at-boot |
| 0x0829afd0 | 237,444 | 159,190 | 0 | 0 | cold-at-boot |
| 0x0835833c | 235,480 | 157,582 | 0 | 0 | cold-at-boot |
| 0x0823ba54 | 222,775 | 149,119 | 0 | 0 | cold-at-boot |
| 0x0834ae68 | 222,053 | 148,362 | 0 | 0 | cold-at-boot |
| 0x0833a06c | 220,412 | 148,716 | 0 | 0 | cold-at-boot |
| 0x0824511c | 216,720 | 144,725 | 0 | 0 | cold-at-boot |
| 0x082f7d78 | 216,230 | 144,725 | 0 | 0 | cold-at-boot |
| 0x081f7560 | 216,125 | 144,165 | 0 | 0 | cold-at-boot |
| 0x081fb3b6 | 216,090 | 144,515 | 0 | 0 | cold-at-boot |
| 0x0827b290 | 215,990 | 144,276 | 0 | 0 | cold-at-boot |
| 0x08306348 | 215,985 | 144,270 | 0 | 0 | cold-at-boot |
| 0x082883bc | 215,955 | 144,276 | 0 | 0 | cold-at-boot |
| 0x082434b8 | 215,820 | 144,175 | 0 | 0 | cold-at-boot |
| 0x0821c274 | 179,862 | 120,471 | 0 | 0 | cold-at-boot |
| 0x082f7fec | 173,464 | 116,066 | 0 | 0 | cold-at-boot |
| 0x081fb48a | 135,943 | 90,916 | 0 | 0 | cold-at-boot |
| 0x083610fc | 49,961 | 33,517 | 0 | 0 | cold-at-boot |
| 0x08258c5c | 21,947 | 15,396 | 0 | 0 | cold-at-boot |
| 0x083616c0 | 10,121 | 7,511 | 0 | 0 | cold-at-boot |
| 0x082f3108 | 8,133 | 5,825 | 0 | 0 | cold-at-boot |
| 0x08361ab4 | 5,280 | 3,840 | 0 | 0 | cold-at-boot |
| 0x082e4570 | 3,408 | 2,574 | 0 | 0 | cold-at-boot |
| 0x0825fa00 | 1,291 | 866 | 0 | 0 | cold-at-boot |
| 0x08256e44 | 840 | 588 | 0 | 0 | cold-at-boot |

## §5 State of the ports (for the record; nothing changed)

The optimization material exists and stays unapplied:
64 of the 73 family ports match the byte-by-byte
volatile zeroing pattern exactly (a `write_volatile(zp,
0)` pointer-walk loop over the frame — e.g.
`fn_0823ed18.rs` zeroes 1024 bytes one byte at a time
over its 2048-byte frame). The remaining 9 use other
spellings and were not individually audited; immaterial,
since none is a target. ME's wide-store form
(RESULTS-ME §2.4) remains proven on 0x082075e8, which is
not a family member and was not touched.

Input note: `RESULTS-MH.md` does not exist in the repo
at origin/main (nor in any worktree checked); the
idiom-table annotations the work order attributes to MH
are in `docs/rust-idiom-standard.md` ("Measured
deviations from this catalogue", Task ME annotations)
and `decomp/cwork/ix-idiom-table.json`, both read.

## §6 Gates / discipline

- No source modified, no daemon run owed: with an empty
  hot set there was nothing to gate. The chain was not
  edited, weakened, or skipped; it was not invoked.
- No counts converted to time anywhere in this report.
- Commits: this report only (no optimization commits —
  none were earned). Name scrub: §7.
- Skipped, per ponytail: per-record constraint analysis
  (frame size/alignment/volatile) for all 73 — owed
  only for hot targets, of which there are none.

## §7 Name scrub

Run over this file with the pattern read from the scrub
file (never printed): 0 hits.
