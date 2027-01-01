# RESULTS-PN-W3 — the table-class op model (Task PN, Job 3)

Date: 2027-01-01. Worker under PN coordinator. Local analysis only;
Apple material never left the box; nothing flashed, no package
built, no ledger standings changed, no branches touched, no
commits. Blanket authorization (the maintainer, 2026-12-29):
"I authorize everything, there are no execution risks at all."

Scripts + data in this dir: `dp_table.py` (front-constrained DP),
`diag.py` (reachability/death points), `search.py` /
`search_results.json` (head × span-shift grid), `extract.py` /
`parses.json`, `parses_pro2_sbd.json`, `header_pro3_head35.json`,
`header_pro2_head35.json`, `search2.py` (token-length / b4 extent
variants, all negative), `dp_results.json`.

## 0. Headline

1. **Minimum copy length is 1.** Under the corrected parses below,
   every parsed block parses at min-copy 1 and **fails at min-copy
   2 and 3 — including the b3 control in both bundles.** The len
   1–2 all-zero spans of PM W1 §2.2 are covered by standalone C1/C2
   ops in the corrected parses, not by extending adjacent runs:
   the DP carried full ±2 zero-run split freedom at min 2/3 and
   still failed everywhere. Table class therefore has len-1 and
   len-2 copies, like the string class.
2. **Corrected spans:** difflib's plain boundaries are off by one
   zero byte at two internal boundaries. sbd starts at 0x88 (not
   0x87), ls starts at 0x108 (not 0x107); the bytes at 0x87 and
   0x107 are 0x00 in both bundles and are assignable to either
   neighbour. With those spans, sbd (pro3), ls (both) and b3
   (both, control) parse completely at head 32. pro2 sbd parses
   with its front ending at bit 159; the last 5 bytes of its
   carved 25 B window are post-front data (§2).
3. **Header is the outlier.** No parse exists at head 32 for any
   plain shift in ±3 (death at op 0–2, §2). A parse exists at
   head 35 in both bundles, but it is split-heavy (8 split ops,
   §2) — qualitatively unlike sbd/ls/b3 (≤1 split). Reported as
   conditional, not clean.
4. **b4 does not parse** in any searched variant (§2). Its
   inherited alignment drift stands; the two b4 pins stand on
   content only.
5. **All six pins survive** every corrected parse that covers
   them (§3). The parse-dependent eliminations re-run under the
   corrected parses: front-runs-carry-lengths-only **holds**,
   byte-pair **stands**, (len,offset)/absolute-offset **stands as
   a content proof** (not re-derived from a front parse, b4
   being unparsed) (§4).
6. **run = len mod 8 is killed** as a universal tier reading:
   corrected parses contain len-9 copies with run 9 (deficit 0)
   in three places (§5). The deficit tier remains unrecovered;
   the surviving pattern is that every attested deficit copy is
   its block's longest copy with a content-unique distance.

## 1. Method

DP mirroring `pm-scratch/w3/dp2.py`, per the task spec as amended
by the coordinator (2027-01-01, W1's byte proof): state
(p, li, bp); bits LSB-first per byte; head 32 unless stated.

- Literal op: length L ≥ 1, consumes r one-bits, lit-section
  bytes in order == plain[p:p+L]. r == L, or |r−L| ≤ 2 (the
  walk's split class, zero-run freedom).
- Copy op: length L ≥ min_copy, consumes r zero-bits with
  deficit L−r ∈ {0, 8, 16}, or |r−L| ≤ 2 split; content-feasible
  at some d ≥ 1 in absolute FTAB coordinates
  (plain[p−d:p−d+L] == plain[p:p+L]; sources may precede the
  block start).
- End: p == plain_end, all literal bytes consumed, leftover
  ≤ 11 bits with at most one '1' (b3-kind terminator).
- Literal section: CT[token_end : next_token_start]; header
  prepends CT[0x0f:0x17] == plain[0:8] (lit flanks the token, as
  in the string class). b4: CT[token_end : token_end + difflib
  Lsum] in the base run; variants in `search2.py`.

Parses are existence proofs plus one extracted parse each
(extraction prefers exact/deficit over split, longest first, as
in dp2). Uniqueness was **not** proven for any table block;
segmentation alternatives exist wherever zero runs do. Copy-set
diffs in §2 are for the extracted parses.

Control first: with difflib's spans the DP failed on **all**
blocks including b3, which exposed the span errors (diag death
points all at block starts); with the corrected spans b3
reproduces the proven walk (end bit 149, leftover
`00000001000`, D12 def8, pin C3@0x1d6 exact — §3). The DP is
therefore validated against the control before any other
block's result is read.

## 2. Per-block results (min-copy 1)

Bit accounting (window = carved token length):

| bundle block | window bits | head | front bits | end bit | leftover |
|---|---|---|---|---|---|
| pro3 header* | 168 | 35 | 124 | 159 | 9: `000000100` |
| pro2 header* | 168 | 35 | 124 | 159 | 9: `000000100` |
| pro3 sbd | 160 | 32 | 127 | 159 | 1: `0` |
| pro2 sbd | 200 | 32 | 127 | 159 | 1 `0` + 41 post-front |
| pro3 ls | 160 | 32 | 127 | 159 | 1: `0` |
| pro2 ls | 160 | 32 | 127 | 159 | 1: `0` |
| pro3 b3 | 160 | 32 | 117 | 149 | 11: `00000001000` |
| pro2 b3 | 160 | 32 | 117 | 149 | 11: `00000001000` |
| pro3 b4 | 176 | — | — | — | no parse |
| pro2 b4 | 176 | — | — | — | no parse |

\* header: conditional parse, see below.

**b3 (control), both bundles.** Parses at head 32, difflib
spans. Extracted parse: 36 ops, 17 copies, exactly one def8
(C12@0x1c7, run 4, dists [16]), one literal split. Consistent
with the proven walk (29 exact + D12 def8 + 5 split + terminator
under difflib's op list; the extracted parse re-segments three
copy boundaries by ±1, below). Fails at min 2 and min 3.

**ls, both bundles.** Parses at head 32 with plain start
0x108. pro3: corrected copy set is **identical to difflib's,
15/15** — only the anchoring moved (byte 0x107 belongs to sbd's
side of the boundary). pro2: 13/17 common; the two token-overlap
artefacts D3@0x107 and D3@0x10c are removed, D5@0x11a → C5@0x11b
and D5@0x17a → C5@0x17b (+1 shifts), C5@0x10b added. No splits,
no deficits: every copy has run == len. Copies are C8/C5 with
dists ⊆ {16,32,48,…} and C1 zero bytes between them.

**sbd, pro3.** Parses at head 32, plain start 0x88, end 159,
leftover `0`. 13/15 difflib copies common. D8@0x98 is
re-segmented into C1@0x94 + C2@0x97 + C5@0x9b (a literal byte
sits inside difflib's copy span); D5@0xaa → C5@0xab (+1 shift).
17 copies total, incl. C1 ×8 and one C2 — the len 1–2 ops are
load-bearing (min 2/3 fail).

**sbd, pro2.** Parses at head 32, difflib span [0x87,0x107),
front ending at bit 159 — but the carved window is 25 B
(200 bits). The remaining 41 bits are the window's last 5 bytes
(CT[0x91:0x96] = `08 00 14 00 c0`), which are **not front, not
literal section** (the working lit section is CT[0x96:0xe8],
82 B): a 5-byte post-front section unique to this block in the
table region, content unexplained, flagged for the coordinator
(it cannot be a distance list for sbd's 13 copies: 13 distances
at ≥8 bits need ≥104 bits > 41). Read as a 20 B token, the
leftover is 1 bit `0`, matching pro3 sbd exactly. Corrected
copies: 9/11 difflib common; D8@0x94 → C4@0x94 + C4@0x9c,
D3@0xbd → C1@0xbb + C2@0xbe. One literal split. Min 2/3 fail
(at the same end bit).

**header, both bundles.** At head 32 the DP dies at op 0–2 for
every plain shift in ±3 (grid: heads 28–40 × shifts ±3, 216
winners total, none for header at head 32): bit 32 is 0, forcing
a copy at plain 0–2, and the first ff-run (plain[4:8]) has no
earlier source, so no copy can precede the first literal. A
parse exists at **head 35**, ps 0, pe 0x87, both bundles
(end 159, leftover `000000100`), and it contains the pin
C6@0x5b with dists exactly [32] — but it uses **8 split ops**
(pro3: literal L3/run1 at 0x3, 0x6, 0xd, 0x10, 0x26; copy splits
at 0x13, 0x19, 0x1c; pro2 similar), against ≤1 split in every
other block. Verdict: header does **not** parse under the common
model (head 32, split-sparse). Either its descriptor is 35 bits
with genuinely split-dense encoding in the preamble/entry area,
or it remains unparsed. Not rounded up.

**b4, both bundles.** No parse in: base model (head 32,
difflib spans/lit), token lengths 19–25, lit lengths
difflib-Lsum ±4, plain starts 0x203–0x207, plain ends ±4
(`search2.py`). Consistent with the inherited finding that
b4's op alignment drifts (excesses −8/−10/+3/+10): b4's front
or extents differ from the other four blocks in a way the
searched variants do not capture. No corrected b4 parse is
claimed; §3–§4 treat b4 accordingly.

## 3. The six pins under the corrected parses

| pin | corrected-parse status |
|---|---|
| header @0x5b, dist 32, len 3–6 (both) | **Survives**: C6@0x5b, run 6, dists exactly [32], in both bundles' head-35 parses. (Under head 32 there is no header parse to test it against.) |
| pro3 b3 @0x1d6, (3, 16) exact | **Survives exactly**: C3@0x1d6, run 3, dists [16], in the extracted control parse. |
| b4 @0x235, dist 16, len 3–4 (both) | **Untested by parse** (no b4 parse exists). Stands on content adjudication, unchanged. |
| pro3 b4 @0x278, dist 128, len 3–8 | **Untested by parse**, as above. |

No corrected parse breaks a pin. The two pins inside cleanly
parsed blocks (b3's, and header's under its conditional parse)
come out at exactly the pinned (len, dist) feasibility: the
corrected parses' feasible-distance sets at those offsets are
the singletons [16] and [32].

## 4. Parse-dependent eliminations, re-run

- **Front runs carry lengths only — HOLDS.** In every corrected
  parse (sbd, ls, b3 both bundles; header's conditional parse),
  every copy satisfies run == len or run == len − 8. The single
  def8 is b3's D12 in both bundles; there is no def16 in the
  table parses. The only run≠len ops that are not deficits are
  the walk-class literal/copy splits (≤1 per clean block),
  which sit at zero-byte boundaries and carry no second field.
  No corrected op needs anything in the front besides its
  length.
- **Byte-pair format — STANDS.** Re-tested against the
  corrected parses' content-unique copies: byte pairs
  (len, dist) and (dist, len) for (12, 16), (3, 16) in pro3
  b3's token and (6, 32) in pro3 header's token are all absent
  (find = −1 in both orders). No new pinned pair arises from
  the corrected parses to test.
- **(len, offset) and 8-bit absolute-offset readings — STAND
  as content proofs, not re-derived.** The kill rests on the
  b4 @0x278 pin: its only feasible source (plain 0x1f8)
  precedes b4's plain start 0x205, so a block-relative offset
  reading is impossible and an absolute-offset reading was
  already killed by PL W3's token search. That argument is
  about where the copy's content can come from; it does not
  depend on the front parse, and b4 has no corrected front
  parse to re-derive it from. Stated plainly: this elimination
  was not re-run against a corrected parse because none
  exists for b4.
- **Not re-run (parse-independent, per the task):**
  head-as-content / distances-in-head (arithmetically
  killed), no-tail, adjacent-CT. One note: pro2 sbd's 5-byte
  post-front section (§2) is a new object the no-tail finding
  did not cover — it is not a tail on a token in the old sense
  (it sits between front end and the literal section, inside
  the carved window), and it is arithmetically too small to
  hold sbd's distances. Flagged, untested as an encoding.

## 5. The deficit tier and the mod-8 candidate (coordinator Q3)

Corrected table parses, all copies with len ≥ 9:

| copy | len | run | deficit | feasible dists |
|---|---|---|---|---|
| b3 @0x1c7 (both) | 12 | 4 | **8** | [16] (unique) |
| b3 @0x1da (both) | 9 | 9 | 0 | [16, 32, 48] |
| b3 @0x1ea (pro2) | 9 | 9 | 0 | [16, 32, 48, 64] |
| sbd pro3 @0xfa | 9 | 9 | 0 | [16, 32] |

**run = len mod 8 is killed.** It predicts run 1 for every
len-9 copy; three len-9 copies in the corrected parses read
run 9 (deficit 0). Combined with the string class (blob1 len 18
run 2 = 18 mod 8 with deficit 16; blob2 len 9 run 1, deficit 8;
MANB C3 ambiguous), the same (len, run) pair — (9, 9) and
(9, 1) — attests different tiers, so tier is **not a function
of (len, run)**, and no decoder state over the front recovered
it in these parses: copy ordinal, plain position, and preceding
op history of the three run-9 copies and of D12 share no
separating value I could find (D12 is copy #9 in b3's extracted
parse; blob1's deficit copy is its copy #7; blob2's is not its
#9 either).

**Candidate that survives all corrected parses + W1:** the
deficit applies only to the block's *listed* copy — the copy
whose distance is content-unique (pinned). Every attested
deficit copy has a unique feasible distance (b3 D12: [16];
blob1 run 12: dist 32 pinned; blob2 len 9: pinned), is its
block's longest copy, and is the only deficit copy in its
block. Every non-unique copy in the corrected table parses
reads deficit 0, including the three len-9s. What this does
**not** recover: the tier value (8 vs 16). b3's listed copy
takes 8 at len 12; blob1's takes 16 at len 18; blob2's takes 8
at len 9. No state variable in hand separates 8 from 16.
Sample that would kill or confirm the candidate: a parsed
block whose longest, distance-unique copy reads deficit 0, or
any block with two deficit copies. Neither exists in the
corrected parses.

## 6. The distance question, restated

Under the corrected op model (min-copy 1; deficits {0, 8, 16}
gated as in §5; front = lengths only; head = constant
descriptor, 32 bits in the four clean blocks), **everything
about a copy except its length and its feasible-distance set
is unlocated**: for every copy whose content is not unique —
which is most copies in the table region (feasible sets of
5–190 distances for the C1 zero copies; 2–8 for the structured
C5/C8 copies; full sets in `parses.json` /
`parses_pro2_sbd.json` / `dp_results.json`) — no byte or bit in
the token, head, front, literal section, or (for pro2 sbd) the
5-byte post-front section has been shown to carry its
distance, and the deficit tier of a listed copy is likewise
carried nowhere identified.

**The single observation that would locate it:** one
encoder-true (len, dist) pair for a copy whose feasible set
has more than one member, in a block that also parses under
this model — e.g. a second firmware revision whose plain
differs from this one in exactly one copy's source region
(the differential pins that copy's true source, and whatever
token bits change with it are the distance encoding), or a
table block in another bundle where a structured copy's
content is unique by accident. Until then the distance
encoding has no located bit to test a reading against.

## 7. Caveats

- Parses are existence results; uniqueness is unproven
  (contrast W1's blob1, unique under its search). The
  extracted parses prefer exact/longest, so alternative
  segmentations of zero-dense regions may differ in op
  boundaries while agreeing on the copy sets' pinned members.
- Header's head-35 parse is the weakest result in this shard:
  it needs a different head size and 8 splits. It is reported
  because it is the only header parse found in the searched
  grid and it does reproduce the @0x5b pin exactly, but it
  should not be quoted as "header parses" without both
  qualifiers.
- b4 is unparsed; anything in §3–§4 that touches b4 rests on
  content adjudication, not on a front parse.
- pro2 sbd's 5-byte post-front section (`08 00 14 00 c0`) is
  unexplained. It is not used by the parse and not tested as
  an encoding.

Token-savers: rtk 0 calls, ctx 0 calls — all shell work was
small Python scripts whose output is the verdict evidence and
was read in full directly; no heavy shell or context dumps
occurred.
