# STATE-PK — CTAB/sbd packing decoder, continuation of PG item 1

Status: COMPLETE 2027-01-01. RESULTS-PK.md written. General grammar NOT
cracked; MANB sub-grammar decoded (structural form); blocker sharpened to
one question + one copy-op segment. Shard reports in decomp/cwork/pk/shards/.
Branch `pk-decoder`, worktree ~/workspace/airreps/pk-wt (off pg-tranche 6d0b3dd62).
Scratch: ~/workspace/airreps/pk-scratch/w1/ (evidence), w2/ (grammar).

## Inherited ground truth (PG, proven — do not re-derive)
- Blocks [token section][literal section], bundle-dependent split points.
- MANB unary 1-run law: 48 − ((entry_index+3) mod 8) = 43,42,41,48,47,46,45,44, both bundles.
- Minimized failing unit: 13-byte MANB token section
  `e7 07 00 00 80 07 1e ff ff ff ff ff ff` (phyb→rkof); op list in RESULTS-PG-PF1 §3.
- Failed families (do not re-run unchanged): byte-pair, u16LE pairs, LEB128,
  nibble quads, flag-bit LZSS fixed fields, bit-shift equivalence.
- Tool: decomp/tools/ctab-tool (Rust std-only, no unsafe); `verify` = 10/10 DGST MATCH.

## Workers
- W1 (evidence hunt): Gen 3 6F21 packed case bundle? (ftab_Gen3_6F21 has a case.bin
  segment — lead), exact Pro2/Pro3 MANB prefix bit-lengths per transition,
  rkof string-cluster block boundary pin attempt.
  Deliverable: pk-scratch/w1/RESULTS-PK-W1.md + data.
- W2 (grammar attack): new families — bit-order × unary/Elias-gamma codings,
  literal-run-length ops, phase-0 field layout from table sections rotated to
  MANB phases, header-block single-variable constraint (fa 36 36 vs fa 37 37).
  Deliverable: pk-scratch/w2/RESULTS-PK-W2.md + prototype.

## Success ladder (claim only what is reached)
(a) 13-byte unit's op list reproduced by a stated grammar;
(b) full CTAB unpack, every segment IM4M-DGST-verified;
(c) sbd decoded + thresholds as spec note (inside standing caps);
(d) B2P numeric ids if case code yields them (UNKNOWN stays UNKNOWN);
(e) PE A1 CLHE retest over newly readable spans.

## Update 2027-01-01 (W1 returned)
- W1 DONE: pk-scratch/w1/RESULTS-PK-W1.md + manb_phase.json + plain_blocks.json.
- Gen 3 6F21: NO packed bundle (definitive — only large binary is the plain FTAB,
  no firmware.uarp; case.bin is a plain FTAB segment). Deciding evidence (1) does
  not exist in programme holdings. PG evidence (2) partially landed (below).
- MANB prefix bit-length diffs Pro3−Pro2: +16, +24, +16, 0, 0, 0, −1,
  sbd1→sbd2 caveated (core starts 96 bits pre-DGST in P2 vs 88 in P3).
  phyb→rkof core starts bit 13 both bundles, 155-bit core. Run law reproduced.
- PG's (len,dist) u16-tail reading REFUTED with numbers — tails are not pairs
  in either field order.
- Blob boundaries pinned CT-side: blob1 CT 0x4DB382..0x4DB395, blob2
  0x4DB3EA..0x4DB40B, blob3 0x4DB454..0x4DB47B (39 B; literal section starts
  0x4DB47B). Plain-side start unpinned (needs token copy total).
- Side-fact: Pro 2 sbd1/sbd2 DGSTs are bit-packed-covered in CTAB (ctab-tool
  verify still 10/10, DGSTs "NOT FOUND" as literals).
- All four constraint sets relayed to W2 (submission 732ef12e).

## Update 2027-01-01 (W2 returned; W3 dispatched)
- W2 DONE: pk-scratch/w2/RESULTS-PK-W2.md + 20 prototype files.
  Grammar NOT cracked: 0/16 MANB samples decode under any family tested.
- New hard facts from W2: exact op lists for all samples collapse to 4 forms
  (C56 L4 C6 L4 C19 L48 ×4; C55 L5 C6 L4 C19 L48; C59 L1 C9 L1 C19 L48 ×2;
  C57 L3 C7 L3 C19 L48; all copies @137). PG's unary sawtooth = boundary
  artefact: LSB-first, every P3 token has a 1-run of exactly 48 (the L48 DGST
  literal run); phase advances exactly +1 bit/transition; code is
  stateful/phase-carrying, not per-block stateless.
- PARTIAL GRAMMAR (falsifiable): literal runs are unary in ones (L→that many
  1-bits, in op order, all 5 phase-locked P3 tokens). Copy ops occupy
  zero-heavy segments between literal runs, ~16 bits/op incl. dist 137;
  lengths are not 1-runs or byte fields at any rotation.
- Exhaustive refutation grid (flag × {gamma,gamma-inv,delta,unary,Rice1-3,
  fixed6/8} × dist modes × bit orders × reversals × head-skip 0-8): 0 parses,
  best prefix 7 bits = chance. Header ±1 field = raw byte-aligned 8-bit value
  ×2 (count 54 P3 / 55 P2, referent unidentified).
- W3 DISPATCHED (final focused attack): controlled comparison — extract exact
  copy-op bit segments via the unary-literal segmentation; diff first-copy
  segments at lengths 55/56/57/59 @137 (identical dist/position) to isolate
  the length field's footprint; C19 op as phase-model control; test W2's
  uncovered combination (quotient-unary on dist≫3 + short len code) and
  neighbours. Deliverable: pk-scratch/w3/RESULTS-PK-W3.md + segment table.

## Final update 2027-01-01 (W3 returned; task closed)
- W3 DONE: pk-scratch/w3/RESULTS-PK-W3.md + segments.json + pk_w3.py.
- Canonical segmentation: [lead 0^a][head 11 bits][region][1^48][pad];
  region = 0^Z 1^litA 0^c2 1^litB 0^3, exactly 36 bits in clean tokens.
- C2 length = zeros-unary (0^len) in 7/8 locked tokens. C3 segment = 0^3
  constant. C1 length NOT in its segment: Z = 33 − litA − C2 − litB slack;
  C1 only from budget C1 = 70 − litA − C2 − litB. Candidates (a),(c),(d)
  fail with named counterexamples.
- Mechanical decode 7/16 byte-exact under partial grammar (structural
  constants for C1/C3/L48/dist) — does not transfer to table/string blocks.
- Smallest failing unit now ONE copy-op segment: P3 sbd1→sbd2 C9 —
  expected 0^9, actual 0^1, litB displaced exactly 8 early, zero totals
  conserved (1+11 = 9+3) → 8-bit phase slip at region end; C3 reads 0^11
  in lpda/bver too. Successor's first test: phase model with 8-bit slips
  at region boundaries.
- Remaining unknown: copy-length encoding in blocks with no fixed budget
  (table/string). Deciding evidence named in RESULTS-PK §4.
- ctab-tool unchanged (landing the MANB-only prototype would overclaim).

## Next step on worker return
Fold W1 constraints into W2's grammar test; implement winning grammar in
ctab-tool on pk-decoder; run full unpack + verify; write RESULTS-PK.md.
If grammar resists: sharper minimized blocker per charter.
