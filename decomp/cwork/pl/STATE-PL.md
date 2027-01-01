# STATE-PL — CTAB packing grammar, phase-slip + deciding-evidence hunt (Task PL)

Status: STARTED 2027-01-01. Branch `pl-decoder`, worktree ~/workspace/airreps/pl-wt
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
