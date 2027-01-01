# STATE-PL — CTAB packing grammar, phase-slip + deciding-evidence hunt (Task PL)

Status: COMPLETE 2027-01-01. Deliverable: RESULTS-PL.md (this directory). Ladder: (a) reached; (b) partial (string grammar identified, two named residuals; table length law confirmed, distances unlocated); (c)/(d) not reached. ctab-tool unchanged. Branch `pl-decoder`, worktree ~/workspace/airreps/pl-wt
(off `pk-decoder` tip 756bc9a3b). Scratch: ~/workspace/airreps/pl-scratch/{w1,w2,w3}.

## Inherited ground truth (PK/PG, proven — do not re-derive)
- MANB sub-grammar decoded in structural form: canonical segmentation
  [lead 0^a][head 11 bits][region 36 bits][1^48][pad]; region =
  0^Z 1^litA 0^c2 1^litB 0^3; literals unary in ones; C2 length zeros-unary;
  C1 implicit via budget C1 = 70 − litA − C2 − litB; phase advances exactly
  +1 bit per transition; code is stateful/phase-carrying. Mechanical decode
  7/16 MANB samples byte-exact (pk_w3.py, pk-scratch/w3).
- ctab-tool (decomp/tools/ctab-tool) verifies DGST digests 10/10; unchanged
  by PK on purpose (a MANB-only prototype would overclaim as a bundle decoder).
- Sharpened blocker (PK §4): copy-length encoding in blocks with NO fixed
  structural budget (table/string blocks) is unknown; MANB cannot teach it;
  string plain text is not periodic, so op lists cannot be derived MANB-style.

## The hypothesis under test (PK's named successor test)
An 8-bit phase slip at region boundaries. Smallest failing unit: Pro 3
sbd1→sbd2 C9 segment — expected 0^9, actual 0^1, litB displaced exactly 8
positions early, zero totals conserved (1+11 = 9+3). Corroboration: C3
segment reads 0^11 (= 0^3 + 8) in lpda/bver tokens too.

## Job order
1. Phase-slip test against ALL sampled token sections in both bundles;
   per-segment verdict; if it survives, restate phase model + re-derive
   MANB grammar under it (7 locked samples must still decode byte-for-byte).
2. Hunt the two analysis-only deciding evidences in held bundles:
   (a) non-periodic anchored string block (plain known independently,
   non-periodic, op list constrained by content);
   (b) table block deleting distinctive non-zero content (unique
   non-repeating copy source pinning (length, distance)).
   Each: found with aligned (token, plain) pair, or proven-absent with
   search coverage stated.
3. Copy-length grammar attack on budget-less blocks; success ladder
   (a) C9 decoded under a rule holding on every sampled segment;
   (b) one budget-less block class decoding byte-for-byte, DGST-verified
   where a DGST exists; (c) full CTAB unpack, all segments DGST-verified
   → only then ctab-tool gains the decoder; (d) sbd thresholds / B2P ids /
   CLHE retest only as far as (c) honestly reaches.

## Boundaries
Apple material local only; decoded content is specification/evidence only.
Nothing flashed, no package built, no ledger standings changed, no other
branches touched.

## Update 2027-01-01 (W1 returned — phase-slip test DONE)
- RESULTS: ~/workspace/airreps/pl-scratch/w1/RESULTS-PL-W1.md + pl_w1.py +
  pl_w1_segments.json.
- Forms (i) within-region and (ii) between-block CONTRADICTED as stated.
  Surviving form (iii) — the φ-law: φ(token) = pre48 mod 8 is slip-invariant
  and advances exactly +1 per MANB transition in both bundles (all 15
  extracted tokens, anchored φ(phyb→rkof)=0). C3 seg = 0^3 iff φ∈{0..3},
  0^11 iff φ∈{4..7} — 12/12 exact on W3-parsed tokens + P2 aopf final run.
  Killed predictors: lead, bundle, op values, absolute pre48.
- Two manifestations verdicted separately: M1 region-conserved (P3
  sbd1→sbd2 only: C2 zeros borrowed by C3, region 36, litB −8); M2
  region-expanded (P2 bver, P2 lpda, P3 lpda: +8 additive after litB,
  region +8, token 14 B in P2). P2 aopf: partial member (final 0^11 as
  predicted, Z +8, no C2/litB boundary).
- Patched decoder (pl_w1.py): 10/16 MANB byte-exact (baseline 7); all 7
  prior passes preserved; exactly 3 flips, all FAIL→PASS; zero reversals.
  Bonus: W3's byte-check hardcoded gap[13:] literals — M2 tokens are
  14 bytes, literals at gap offset 14 (verified byte-for-byte).
- Remaining MANB fails: P3 lpda (litA 2≠5 only; Z+litA=23 conserved; head
  anomaly unexplained), 3 rotation-unparsed, P2 aopf 3-run, 3 unextractable.
- Caveat: φ and transition identity are collinear on this data; separation
  needs a sample with a transition at a different φ.

## Update 2027-01-01 (W3 returned — evidence (b) FOUND)
- RESULTS: ~/workspace/airreps/pl-scratch/w3/RESULTS-PL-W3.md + deletions.json
  + adjudication.json + blocks.json + scripts.
- Enumeration complete, both bundles: table region = plain FTAB
  [0, first segment offset) — P3 [0,0x280) 37 entries, P2 [0,0x310) 46
  entries; 5 blocks per bundle (header, sbd, ls, b3, b4). Completeness
  exact (P3: 315 literal + 325 deleted = 640; P2: 404 + 380 = 784).
  P3: 75 deletions (41 all-zero, 34 non-zero); P2: 96 (51 zero, 45 non-zero).
  One candidate refuted as alignment artefact (P2 @0x107).
- SIX decisive deletions (partition-robust pin test: every ≥3-byte sub-op
  covering any non-zero byte, under every legal partition, has a unique
  earlier occurrence at one common distance):
  header block both bundles @0x5b `000000000061` dist 32, len 3–6;
  P3 b3 @0x1d6 `7d0000` dist 16, len exactly 3;
  b4 both bundles @0x235 (Lho0 off field) dist 16, len 3–4;
  P3 b4 @0x278 `40`+11x00 dist 128, len 3–8.
- Constraints: (len, offset-from-block-start) KILLED (dist-128 source at
  plain 0x1f8 precedes its block's plain start 0x205); 8-bit absolute-offset
  field KILLED (sources at 0x1c6/0x1f8 > 255); **(len, dist) SURVIVES all
  pinned ops** (16/32/128 all fit 8 bits) — separates the reading PK left
  inseparable. BUT: no decisive op appears as a phase-0 byte pair in its
  token (zero hits) — the (07,7e/7f) pairs cover at most other ops; the
  constraint is at (len,dist) value level, not bit level. Remaining
  candidates are grid-periodic ({16,32,48,...}) and decide nothing.

## Update 2027-01-01 (W2 returned — evidence (a) FOUND; distance law landed)
- RESULTS: ~/workspace/airreps/pl-scratch/w2/RESULTS-PL-W2.md + alignment.json
  + final_ops.json + scripts.
- Eight content-unique copy spans in the Pro 3 rkof string cluster pin
  (len, dist) uniquely (flanking literals byte-exact, occurrence count == 1
  in the whole plain FTAB): blob1 (8,11) (18,32) (7,30); blob2 (4,11)
  (4,317) (9,12); blob3 (5,18) (5,12).
- **The token-section u16LE tail is a flat DISTANCE list in op order**:
  blob1 tail == [11, 32, 30] exactly; blob2/blob3 tails contain the pinned
  distances in order plus verified distances for content-ambiguous copies.
  Tails carry distances ONLY, never lengths (blob2's stray 9 unexplained).
  => Copy lengths live in the 18–24 B bit-front. This refines PG's
  (len,dist)-pair reading and PK's tail refutation: pairs were wrong,
  a dist-only list is right.
- Correction to PK W1: blob1 token section is 24 B (CT 0x4DB382..0x4DB39A).
- blob3 start 0x24F50B or 0x24F50C (1 B ambiguity); end 0x24F587 or
  0x24F58E; blob1 start unpinned within 11 B. Internal pinned pairs
  unaffected. blob3: 123–124 B plain, 71 B literal, copy total 52–53 B.
- Hard encoder facts: 1-byte copies are FORCED (DP proof: no parse of
  blob3 with min copy >= 2 exists); greedy-longest-match LZ77 reproduces
  NO block's literal section (encoder is not greedy-longest).
- Sweep of both bundles: 0 additional content-unique copy spans outside
  the cluster. Pro 2 cluster: identical plain over 323 B, different
  literal splits, same tail distances (20, 107, 34) in its blob3-equivalent.

## Close-out 2027-01-01
- RESULTS-PL.md written; shard reports + coordinator probes under
  decomp/cwork/pl/shards/.
- Grammar: lengths unary in the bit-front (0^len copies / 1^len
  literals) in ALL block classes; string distances = u16LE tail in
  op order (listed subset); MANB closed by the phi-law at 10/16.
- Sharper blocker: table-block distances unlocated (no tail, not in
  front runs); ~32-bit head field uninterpreted (all classes); tail
  inclusion rule open; blob3 tail-region 4-6 surplus bits + b3 D12
  -8 anomaly named.
- Next deciding evidence: one encoder-true table op list (unique-
  content table bundle or the PF case-bundle line).
