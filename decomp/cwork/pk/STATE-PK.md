# STATE-PK — CTAB/sbd packing decoder, continuation of PG item 1

Status: STARTED 2027-01-01. Coordinator run; two workers dispatched.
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

## Next step on worker return
Fold W1 constraints into W2's grammar test; implement winning grammar in
ctab-tool on pk-decoder; run full unpack + verify; write RESULTS-PK.md.
If grammar resists: sharper minimized blocker per charter.
