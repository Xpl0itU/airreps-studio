# STATE-PN — CTAB grammar: blob1 parse, Pro 2 cluster, op-model (Task PN)

Status: COMPLETE 2027-01-01. Deliverable: RESULTS-PN.md
(this directory) + shards/ (RESULTS-PN-W1/W2/W3 +
crosscheck.py). Ladder: (a) REACHED — blob1 encoder-true
(unique parse) + Pro 2 verdict (deferred-field hypothesis
DIES; blob3 alone 1 of 4). (b) NOT reached as stated — the
corrected op model is delivered (min copy length 1; sbd/ls/
b3 parse in both bundles; header conditional at head 35;
b4 unparsed), but the coordinator cross-check kills every
candidate derivation/inclusion rule on named samples: the
listing rule is unidentified on four encoder-true parses,
and W3's deficit candidate is killed by the Pro 2 block's
C9. (c)/(d) NOT reached — no table block decodes from its
token alone; ctab-tool unchanged. (e) sbd/B2P UNKNOWN, CLHE
NO MATCH. CLOSE: parked with named unblocker — a
different-build CTAB / cross-revision differential (one
encoder-true (len,dist) pair for a multi-feasible copy in a
parsing block). In-holdings residuals named in RESULTS-PN
§5 (Pro 2 preceding block, pro2 sbd post-front 5 B, header
head-35, b4 front) are the first sweep for a future round
that HAS new material, not a next round on this material.
- W1 (agent cb27a878) — blob1's encoder-true parse: resumable,
  checkpointed DP over the known run sequence. Scratch:
  ~/workspace/airreps/pn-scratch/w1/. Deliverable:
  pn-scratch/w1/RESULTS-PN-W1.md.
- W2 (agent ae0c7b03) — Pro 2 cluster blob3-equivalent parse
  (token at Pro 2 CT 0x437B7D, tail read [12, 819, 20, 107, 34,
  4997, 10], literal section split around the token) + the
  deferred-field hypothesis verdict (blob3's surplus high bits
  read 449 = unlisted `case`'s distance; blob2 is the
  surplus-free control). Scratch: pn-scratch/w2/.
- W3 (agent c92f73d3) — table op-model: front-constrained DP
  for header/sbd/ls/b4 (b3 = control) in both bundles;
  min-copy-len ∈ {1,2,3}; corrected copy set vs difflib; the
  six pins must survive; parse-dependent eliminations re-run
  under the corrected parse only. Scratch: pn-scratch/w3/.

Branch `pn-decoder` (off `pm-decoder` tip f11452c0f), worktree
~/workspace/airreps/pn-wt. Blanket authorization (the
maintainer, 2026-12-29): "I authorize everything, there are no
execution risks at all." Apple material local only; decoded
content is specification/evidence only. Nothing flashed, no
package built, no ledger standings changed, no other branches
touched.

## Inherited ground truth (PG/PK/PL/PM, proven — see STATE-PM.md)
- Lengths unary in the bit-front, ALL classes (`0^len` copies,
  `1^len` literals), LSB-first per byte, front after a 32-bit
  head. −8 mechanism: some copies with len ≥ 9 read run len−8
  (deficits only 0/8/16; string class 0/8; gating unidentified).
- String block = [front][literal section][u16LE dist tail,
  listed subset, op order, distances only]. blob2 encoder-true
  (152 front bits incl. head, 28 ops, plain 0x24F48C..0x24F50C);
  blob3 walks ops 0–18 exact, surplus 14 bits @147–160 whose
  high 9 bits = 449 (hypothesis). blob1: token CT
  0x4DB382..0x4DB39A (24 B = front 18 B + tail 6 B), tail
  [11, 32, 30], front run bits 112 after head, 1-runs sum 80 =
  literal section, 0-runs sum 32, pins (8,11) (18,32) (7,30)
  listed in op order, plain start unpinned [0x24F404,
  0x24F40F], span ends 0x24F48C.
- Table: distances in NONE of head / front runs / token tail /
  adjacent CT / byte pairs / offset readings / block period
  (PM §5.1, with numbers). b3 walks exactly under its difflib
  list (29 exact + D12 def8 + 5 split, ends bit 149/160,
  11-bit terminator); header/sbd/ls do NOT walk under theirs.
  Six pins: header @0x5b d32 (len 3–6); b3 @0x1d6 (3,16) exact;
  b4 @0x235 d16 (len 3–4); b4 P3 @0x278 d128 (len 3–8).
- PM's load-bearing doubt: len 1–2 zero "deletions" in zero
  runs of length 1–2 are uncoverable under min-len-3; the
  difflib table parse is provably not the encoder's parse at
  those bytes.

## Coordinator synthesis owed when shards return
1. Any candidate derivation rule (from W3, or the field
   hypothesis from W2) must be tested against ALL FOUR
   samples: blob1's unlisted set (W1), blob2's, blob3's, and
   the six table pins. Name the sample that kills it, if any.
2. Ladder: (a) blob1 encoder-true + Pro 2 verdict;
   (b) derivation rule / corrected op model + rule reproducing
   every unlisted set and pin; (c) one table block decoded
   end-to-end from its token alone, DGST-verified;
   (d) full CTAB unpack → only then ctab-tool gains the
   decoder on this branch; (e) sbd thresholds / B2P ids /
   CLHE retest only as far as (d) honestly reaches.
3. If W1 and W2 both fail: PM's named close — the fork cannot
   be resolved from 9B47 material alone; the unblocker is a
   different-build CTAB the programme does not hold. Say so
   plainly; do not spawn another round on the same material.

## Deliverable
RESULTS-PN.md in decomp/cwork/pn/ + shard reports in
decomp/cwork/pn/shards/ (copied from pn-scratch/w{1,2,3}/),
committed on pn-decoder.

## Update 2027-01-01 (W1 returned — blob1 ENCODER-TRUE, unique)
- RESULTS: ~/workspace/airreps/pn-scratch/w1/RESULTS-PN-W1.md +
  search_blob1.py (checkpointed, resumable — proven: re-run
  skipped all 12 starts) + state.json + verify_blob1.py.
- **blob1 parsed encoder-true, uniquely: start 0x24F40C, span
  128 B, ends 0x24F48C, 24 ops, front 144/144 bits (32 head +
  112 runs, ZERO surplus), literal section 80/80, tail exactly
  the 3 pins (8,11) (18,32) (7,30) in op order.** Independent
  rebuild byte-identical 128/128. All 12 window starts searched;
  exactly 1 complete parse; the other arithmetic survivor
  0x24F404 dies at run 0, 5 more at run 0, 5 at run 1.
  Arithmetic: span = 112 + Σdeficits → only 0x24F404 (+24) and
  0x24F40C (+16) survived; the solution's Σdeficits = 16 from
  ONE copy.
- **DEFICIT CORRECTION (byte-proven, supersedes PM): blob1
  run 12 has run 2, true len 18, dist 32 pinned — a deficit of
  16 in a STRING blob.** String class now attests {0, 8, 16}.
  The solution's sole deficit copy is the block's longest
  (len 18) — same pattern as blob2 (len 9, −8) and table b3
  D12 (len 12, −8). Runs satisfy run = len mod 8 in all
  string/table samples (9→1, 12→4, 18→2); MANB C3 (len 19)
  reads run 3 (= mod 8) at φ∈{0..3} but run 11 at φ∈{4..7}.
- **Part A hardens:** blob1 run 0 = C7 `te\0FSM `, feasible
  distance set exactly [10] (content 2× in whole FTAB),
  UNLISTED, and it is the block's FIRST copy — matching blob3
  `case` (first copy, unlisted). But blob1's front has NO
  surplus field, so its first copy's distance is carried
  nowhere — blob3's 449-field is now 1-of-3 Pro 3 blobs.
  PM's "content-unique ⇒ listed (8/8)" is counterexemplified
  under the preceding-history definition by this copy.
  blob1's other 8 unlisted copies are all len 1.
- Steering notes with these results sent to W2 and W3 in
  flight (deficit branch {0,8,16}; first-copy/field pattern;
  run = len mod 8 question for W3's op-model section).
- Ladder: (a) half-reached — blob1 done, Pro 2 verdict
  pending W2.

## Update 2027-01-01 (W2 returned — Pro 2 parsed; field hypothesis DIES)
- RESULTS: ~/workspace/airreps/pn-scratch/w2/RESULTS-PN-W2.md +
  pn_parse2.py / pn_enum.py / result_flex.json / enum_stats.json.
- **Layout corrections (byte-proven):** front CT
  0x437B7D..0x437B90 (19 B) and tail [12, 819, 20, 107, 34,
  4997, 10] verified exactly as PM read them. But the block's
  plain is FTAB **0x542A08..0x542A88 (128 B)** — Pro 2 block
  boundaries in the cluster are shifted +48 B vs Pro 3 — and
  its literal section is ONE contiguous 68 B section after
  the tail (CT 0x437BA4..0x437BEC). PM's "split literal
  section" was wrong: the "before" bytes (CT
  0x437B5F..0x437B7D) are the PREVIOUS block's literal tail.
  dp_p2 timed out parsing the wrong span against wrong
  literals; with the corrected span the DP finishes in 122
  states. A 6 B gap at CT 0x437B9E..0x437BA4 is unassigned.
- **Parse secured:** 28 ops, literals 68/68, tail 7/7 in op
  order, rebuild byte-identical. Deficits used: 0 and 8.
- **VERDICT: the deferred-field hypothesis DIES.** Achievable
  end-bit set over ALL valid parses (split runs allowed,
  deficits {0,8,16}) = exactly {152}: **152 = 32 head + 120
  op runs + 0 surplus + 0 terminator.** Yet a FORCED unlisted
  len ≥ 4 copy exists: C9 `commands\0` @rel47, run 1,
  deficit 8, nearest distance **5749**, present in all 20,000
  enumerated parses; its distance appears nowhere. Four-block
  table: blob1 field-free, blob2 field-free, Pro 2 block
  field-free, blob3 sole carrier — **blob3 stands alone
  1 of 4.** If a deferred field exists at all it is
  blob3-local, not the general route for unlisted distances.
- First copy: C1 `c` @rel24, len 1; listed/unlisted genuinely
  undecided (two constructed parses swap the d12 assignment
  between `c` and `\0conv` @rel26, whose feasible set is the
  singleton [12]; if unlisted, `c`'s nearest is 9). NOT a
  len ≥ 4 unlisted first copy — the blob1/blob3 positional
  pattern does not hold here.
- This block's unlisted set (for the coordinator cross-check):
  C9 `commands\0` (9, nearest 5749, forced); C4 `ers\0`
  (nearest 9581), C4 `ing\0` (3392), C4 `ause` (3898);
  C1 ×3 (33, 10, 1); and exactly one of {C1 `c`, C5 `\0conv`
  (unique [12])} — the other owns tail value 12.
- Caveat: this is the token's block, not a span-for-span
  blob3 counterpart (boundaries shifted); the preceding
  block (literals ending at CT 0x437B7D) is the next sample
  if one is ever needed.
- Ladder: (a) REACHED — blob1 encoder-true + the Pro 2
  verdict (hypothesis dies). (b) still open on W3's op
  model / a derivation rule surviving the four-sample
  cross-check, which the coordinator now runs over: blob1
  unlisted {C7 run0 (unique 10, first copy); C1 ×8}, blob2
  unlisted {`\0btm_` (5,{11,22}), `%02X` (4,{8,12,20}),
  C1 ×5}, blob3 unlisted {`case` (4,449, first copy, field-
  carried), `ec` (2), `d` (1), `r` (1)}, Pro 2 unlisted
  above; listed sets per the four reports.
