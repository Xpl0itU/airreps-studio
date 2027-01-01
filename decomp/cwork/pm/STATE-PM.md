# STATE-PM — CTAB grammar: table distances, head field, tail rule (Task PM)

Status: RUNNING 2027-01-01. Branch `pm-decoder` (off `pl-decoder` tip
f2413f537), worktree ~/workspace/airreps/pm-wt. Scratch:
~/workspace/airreps/pm-scratch/{w1,w2,w3}. Blanket authorization
(the maintainer, 2026-12-29): "I authorize everything, there are no
execution risks at all." Apple material local only; decoded content
is specification/evidence only. Nothing flashed, no package built,
no ledger standings changed, no other branches touched.

## Inherited ground truth (PL/PK/PG, proven — do not re-derive)
- Lengths: unary in the bit-front, ALL classes (`0^len` copies,
  `1^len` literal runs), LSB-first per byte. MANB's implicit C1 was
  the special case (36-bit region budget), not the rule.
- String blocks = [unary front][literal section][u16LE distance tail
  for a listed subset]; tail is a flat distance list in op order,
  distances only, never lengths. blob1 tail == [11,32,30] exactly;
  blob2 [11,317,12,9,32,267,530]; blob3 [11,18,933,12,956,20,107,34,10].
  8 content-unique pins (len,dist): blob1 (8,11)(18,32)(7,30);
  blob2 (4,11)(4,317)(9,12); blob3 (5,18)(5,12). Every content-unique
  copy IS listed; all len ≤ 2 copies unlisted; some len ≥ 4 unlisted
  (blob3 `case` len 4; blob2 `\0btm_` 5, `%02X` 4, `c%c%c%` 6).
  blob2's stray tail 9 unexplained (= len of its (9,12) copy).
- φ-law: φ(token) = (bits before the 1^48 run) mod 8, slip-invariant,
  +1 per MANB transition, both bundles; patched decoder 10/16 MANB
  byte-exact, zero reversals (PL W1). Caveat: φ collinear with
  transition identity on this data.
- Table region (plain FTAB [0, first seg offset)): P3 [0,0x280) 37
  entries, P2 [0,0x310) 46; 5 blocks/bundle (header, sbd, ls, b3, b4);
  enumeration complete (P3 315+325=640; P2 404+380=784). Six decisive
  deletions pin (len,dist): header both @0x5b dist 32 len 3–6;
  P3 b3 @0x1d6 dist 16 len exactly 3; b4 both @0x235 dist 16 len 3–4;
  P3 b4 @0x278 dist 128 len 3–8. (len,offset) and 8-bit
  absolute-offset readings KILLED; (len,dist) survives at value level;
  no decisive op is a phase-0 byte pair in its token.
- Table tokens (CT offsets): P3 header 0x17 (21 B), sbd 0x7b, ls 0xd4,
  b3 0x120 (20 B), b4 0x16c (22 B); P2 header 0x17, sbd 0x7d, ls 0xe8,
  b3 0x14b, b4 0x195 (22 B). Full hex + op lists: PL W3 blocks.json.
- b3 D12@0x1c7 anomaly (BOTH bundles): front 0-run 4 vs len 12
  (excess −8), dist uniquely 16, neighbours excess 0. P3 b4 tail
  alignment drifts (excesses −8/−10/+3/+10) — alignment not secure.
- Head field: blob3's unary stream starts at front bit 32; head bits
  `11111111111101111011010001111101` uninterpreted. Table token
  surplus (token bits − op bits): header 33, sbd 32, ls 32, b3 34,
  b4 37; table tokens begin `ffff`/`fffe`/`fffb`-ish.
- blob3 tail region: front bits 126..168 (42 bits) carry ops
  L2 C8 L4 C5 L10 C7 (36 bits unary); L4/C5/L10 match contiguously at
  offset +2, C7's 0^7 closes the front; L2 ` c` + C8 `ommands\0` not
  contiguous unary; 4–6 surplus bits between L10 and C7. W2's op list
  may overcount the gap region by 1–2 B (op-list error possible).
- blob1/blob2 fronts do NOT walk cleanly under their subsequence op
  lists (no head ≤ 48 gives ≥ 8 matched ops) — those op lists are
  not encoder-true; no verdict on their fronts.
- ctab-tool (branch pg-tranche, ~/workspace/airreps/pg-wt) verifies
  DGST 10/10, carries NO decoder; a partial decoder must not land.

## The blocker (PL §4, exact)
Table-block distances are UNLOCATED: no tail in table tokens, not in
the front runs, offset readings killed. Candidates: the ~32-bit head
field, bits the run-alignment skips, or an unfound derivation rule
(block period killed). Also open: tail inclusion rule, head field
meaning, blob3 tail-region surplus, b3 D12 −8 anomaly.

## Data locations
- PL shards + probes: decomp/cwork/pl/shards/ (this branch).
- PL scratch (scripts + JSON): ~/workspace/airreps/pl-scratch/{w1,w2,w3}
  (w2: final_ops.json, alignment.json; w3: deletions.json,
  adjudication.json, blocks.json, enumerate/adjudicate/blocks/ops.py).
- PK scratch: ~/workspace/airreps/pk-scratch/ (pk_w3.py MANB decoder).
- Firmware: ~/workspace/airreps/apple-firmware/carved_Pro3_9B47/
  {12_CTAB.bin (6,530,464 B), 13_FTAB.bin (8,413,184 B)};
  carved_Pro2_9B47/{11_CTAB.bin, 12_FTAB.bin}; ftab_Gen3_6F21/.
- Case asset (PF): ~/workspace/airreps/pf-scratch/{zip1,zip1_carved,
  zip2,zip2_carved}; PF reports: ~/workspace/airreps/pf-wt/decomp/
  cwork/pf/ (RESULTS-PF-P0/P1, SPEC-case-system). PF P0: zip1 = the
  standalone Pro 3 case asset (A3122); it carries the same 19-payload
  9B47 superbinary as the bud asset, 17/19 payloads byte-identical
  outright, the two .uarp differ (403 B each) only in FTAB/CTAB
  trailing IM4M regions — VERIFY what that means for the packed
  tables before assuming "different values" exist.

## Job order
1. (W1) Encoder-true table op list: case-asset route first (verify),
   then any bud table block meeting the encoder-true standard
   (every op forced under every legal partition), or proven-absence
   with enumeration coverage stated.
2. (W2) Head field: per-token dataset across all classes/bundles;
   regress bits against entry index, plain len, op count, φ, block
   type, pinned pairs. Semantics predicting held-out blocks, or an
   elimination table with named counterexamples.
3. (W3) Tail inclusion rule + surplus bits: hypotheses tested against
   all three blob tails exactly (incl. blob2's stray 9); blob3's
   4–6 surplus bits + L2/C8 non-contiguity accounted; test whether
   the b3 D12 −8 anomaly is the same mechanism.
4. (Coordinator, after 1–3) Table distances: locate them (head field /
   skipped bits / derivation rule), proven by decoding ONE table
   block end-to-end byte-for-byte from its token alone, DGST-verified
   where a DGST covers the plain. Ladder beyond: (a) one full block
   class end-to-end; (b) full CTAB unpack, all segments DGST-verified
   → only then ctab-tool gains the decoder on this branch;
   (c) sbd thresholds / B2P ids / CLHE retest only as far as (b)
   honestly reaches (UNKNOWN stays UNKNOWN).

## Update 2027-01-01 (W2 returned — head field ELIMINATED as content)
- RESULTS: ~/workspace/airreps/pm-scratch/w2/RESULTS-PM-W2.md +
  dataset.json (29 rows) + scripts.
- **head32 is a function of block LABEL, not content**: for header,
  ls, b3 the first 32 token bits are bit-identical across both
  bundles while plains, op/copy counts, literal and deleted bytes
  all differ; within P3, sbd and ls share head32 (lit 70 vs 57).
  PL surplus (33/32/32/34/37) is likewise label-constant across
  bundles while op counts differ (sbd 32 vs 23).
- All candidate semantics killed with named counterexamples:
  (a) counts in any window (0 held-out hits both directions);
  (b) bitfield splits; (c) checksums CRC-32/Adler/FNV/sum/XOR (0/10);
  (d) φ (MANB-only, no 32-bit head there); (f) self-delimiting
  prefix; (g) plain-status bitmaps; (h) head-RLE; (i) deinterleave.
- **(e) distances-in-head KILLED ARITHMETICALLY**: D-op counts
  11–42/block need ≥44 bits at the minimum viable 4 bits/dist
  (dist/16 scaling; the dist-128 pin kills 3-bit); budget ≤37.
  Positional slot test 0 hits. => Job 4 must NOT look in the head
  for per-op distances.
- Surviving structural hypothesis: the "head" behaves like a
  per-block constant descriptor — or is not a token field at all:
  the header token at CT 0x17 sits inside a longer
  `11 00 09 ff ff ff ff ff ff` structure and blocks.json starts
  were pattern-chosen, so part of the "head" may be the preceding
  segment-descriptor stream's tail. Next evidence: W1's
  encoder-true front start; then parse the interleaved descriptor
  stream at CT 0x0–0x1C0+.

## Deliverable
RESULTS-PM.md in decomp/cwork/pm/ + shard reports in
decomp/cwork/pm/shards/. If the distances still resist: a blocker
sharper than PL's — head-field elimination table, tail rule's
minimized counterexample, distance candidates eliminated with
numbers, next deciding evidence named exactly.
