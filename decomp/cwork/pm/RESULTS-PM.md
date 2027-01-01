# RESULTS-PM — CTAB packing grammar: table distances, head field, tail rule

Date: 2027-01-01. Coordinator + 3 workers (W1 encoder-true hunt,
W2 head field, W3 tail rule / surplus / −8); coordinator probes in
`shards/` (`walk_table.py`, `ct_only_spans.py`, `walk_b3.py`).
Branch `pm-decoder`, worktree `~/workspace/airreps/pm-wt`, scratch
`~/workspace/airreps/pm-scratch/{w1,w2,w3,coord}`. Local analysis
only; Apple material never left the box; nothing flashed, no
package built, no ledger standings changed, no other branches
touched. Blanket authorization (the maintainer, 2026-12-29):
"I authorize everything, there are no execution risks at all."

Shard reports: `shards/RESULTS-PM-W1.md` (job 1),
`shards/RESULTS-PM-W2.md` (job 2), `shards/RESULTS-PM-W3.md`
(job 3). Inherited ground truth: PL RESULTS-PL.md (branch
`pl-decoder`), PK, PG — see STATE-PM.md.

## 0. Headline

**Table-block distances remain UNLOCATED — but every remaining
candidate location PL named is now eliminated with numbers, and
the hunt produced three hard results PL did not have:** blob2 is
parsed encoder-true end-to-end (W3), the −8 run deficit is proven
one mechanism across all block classes (W3), and the ~32-bit head
is proven to carry no per-block content at all (W2). W1 proves no
encoder-true table block exists in holdings, and that this is not
a search failure: all-zero copy distances are content-unobservable
in principle, so an op list could never have seeded the answer.
The coordinator's bit accounting then shows b3's token contains
head + front + an 11-bit terminator and **nothing else** — its 17
copies' distances are not in the token, not in the head, not in
any adjacent CT byte. What remains is a derivation rule or a
different op model, and §5 names the exact evidence that decides
between them.

Success ladder, claimed exactly as reached:

- Job 4's proof (one table block decoded end-to-end from its
  token alone): **NOT REACHED** — the distances are the missing
  term, and they are now proven absent from every location the
  token format was known to have.
- (a) One full block class end-to-end: **NOT REACHED** for table;
  the string class advanced to one fully encoder-true block
  (blob2) plus a bit-walked second (blob3, ops 0–18 exact + tail
  region accounted to 14 named bits).
- (b) Full CTAB unpack: **NOT REACHED.** ctab-tool unchanged
  (still DGST verify 10/10 only, branch `pg-tranche`).
- (c) sbd thresholds / B2P ids stay **UNKNOWN**; CLHE retest
  stays **NO MATCH** (no readable payload changed).

## 1. Job 1 — the encoder-true table op list: proven absent (W1)

**Route 1 (case asset) is dead, byte-proven.** Full comparison of
the standalone case asset (A3122, `pf-scratch/zip1_carved`) against
the bud corpus: 17/19 payloads byte-identical; CTAB (6,530,464 B)
differs in exactly 403 bytes in 6 ranges, **all inside the final
2,716 B** (common prefix 6,527,748 B — the entire packed stream,
every token and literal section, is byte-identical); FTAB's 403
diff bytes in 3 ranges all sit after the last segment. All five
table tokens are byte-identical at the same CT offsets. The case
asset holds no packed table block with different values.

**Route 2a — all 10 known blocks fail the strict test.** Every
block carries all-zero deletions whose achievable distance sets
are large (minimum observed count 12, typical 25–107, maximum 187
— W1 §2.1): a copy of `0^len` can source from any earlier zero
run, so its distance is **unobservable from content in
principle**, not merely split-ambiguous. 9 of 10 blocks also
carry non-zero deletions that are not partition-robust pinned.
Partial deliverable, as specified, not rounded up: **Pro 2 sbd**
is the only block failing *solely* on its all-zero ops (11/11
deletions all-zero, each named in W1 §2.3 with its
achievable-distance count, 50–104 for len ≥ 3). The header block
is explicitly NOT clean: its decisive D6@0x5b pins distance 32
only (length 3–6 is a zero-run split), and it also carries
D6@0x4b {32,48}. The only fully pinned single op in the corpus
remains pro3 b3's (3, 16) at plain 0x1d6. W1 §2.2 adds a model
finding the coordinator carries into §5: several len 1–2 zero
"deletions" sit in maximal zero runs of length 1–2, where **no**
min-len-3 copy can cover them — at those bytes the difflib op
list is provably not the encoder's parse.

**Route 2b — wider hunt.** Second FTAB-format tables: proven
absent with complete coverage (716,429 pro3 / 785,772 pro2
candidate positions tested; the only tables found are the segment
table itself). The 3 nested `rkosftab` sites per bundle are all
false positives (banner art, a string-variable table, a code/data
test pattern). Grid-structured regions are ubiquitous (699 pro3 /
657 pro2) but are segment-internal code/data, mostly
copy-covered. The windowed decisive sweep tested 3,435 (pro3) /
3,691 (pro2) deletions and found 189 / 183 decisive — all
code/text copies, **0 candidate windows** in either bundle (no
window whose deletions are all decisive). Coverage limits are
stated in W1 §3.5 (the sweep anchored ~10% of windows; the
conjunction of §3.1's completeness with §3.4 is what closes the
table-class question; the named residual is a non-FTAB-format
table inside an unanchored window, with no evidence pointing to
one). Bottom line, W1's sharpening: **zero ops can never be the
seed; the answer must come from the distance encoding itself.**

## 2. Job 2 — the head field: eliminated as content (W2)

Dataset: 29 token rows (10 table, 3 Pro 3 string blobs, 1 partial
Pro 2 blob row, 15 MANB), 28 with full bit strings and all
covariates (`pm-scratch/w2/dataset.json`).

**The head is a function of block label, not block content.**
For header, ls and b3, the first 32 token bits are bit-identical
across the two bundles while their plains, op/copy counts, and
literal/deleted bytes all differ; within Pro 3, sbd and ls share
head32 while their literal bytes differ (70 vs 57). PL's surplus
figures (33/32/32/34/37) are likewise label-constant across
bundles while op counts differ (sbd 32 vs 23). Every content
candidate falls to that fact or individually (fit-one-bundle /
predict-the-other discipline throughout; full table in W2):

- (a) counts (op/copy/lit/deleted/plain/token lengths) in any
  window, offsets 0–16, widths 8–32, both bit orders: **0
  held-out hits**. Counterexample: the ls pair — identical head,
  ops 32 ≠ 34, copies 15 ≠ 17.
- (b) bitfield splits [8][8][16] / [16][16] / [8][8][8][8],
  ±1 per field: 0 hits.
- (c) checksums (CRC-32, Adler-32, FNV-1a, sum, XOR over plain /
  literals / token-rest, full/low/high): **0/10 exact** (ls pair:
  crc32(plain) cee6f27b vs 8057383b, identical head).
- (d) φ-derived: MANB-only, and MANB has no 32-bit head.
- (e) **distances-in-head: killed arithmetically.** Table blocks
  carry 11–42 copy ops; even at the minimum viable 4 bits/dist
  (dist/16 scaling — the dist-128 pin kills 3 bits) they need
  ≥ 44 bits; the budget is ≤ 37. Positional slot test (widths
  3–8, offsets 0–8, both orders, scales 1/16, slot = the pin's
  op index): 0 hits; the one any-slot 4-bit "hit" is vacuous and
  flagged as such in W2.
- (f) self-delimiting prefix, (g) plain-status bitmaps,
  (h) head-as-RLE-of-op-lengths, (i) deinterleaved planes: all
  killed, named rows in W2.

What survives: the head behaves like a per-block **constant
descriptor** — or is not a token field at all. The header token
at CT 0x17 sits inside a longer `11 00 09 ff ff ff ff ff ff`
structure and the blocks.json starts were pattern-chosen, so part
of the "head" may be the tail of a preceding segment-descriptor
stream. That possibility is job 4's inheritance (§4, §5).

## 3. Job 3 — tail rule, surplus bits, the −8 (W3)

**blob2 is parsed encoder-true, bit-exact.** Re-derived from the
front runs + literal section + tail (PL's leftmost lists were not
encoder-true): the front after the 32-bit head consumes **152/152
bits, no field, no padding** (28 ops, plain 0x24F48C..0x24F50C,
128 B). Corrections that fall out: blob2's "stray" tail value 9
is a real distance (C6 `%c%c%c` d9 — the leftmost parse had the
copy shifted a byte); **tails are pure op-order u16LE distance
lists and never carry lengths**, in any blob. blob2 ends with a
trailing unlisted C1 `t`, so **blob3 starts at 0x24F50C exactly**
(the ±1 B ambiguity is gone).

**The −8 is one mechanism across all classes.** Long-copy table
(W3 §4.1, encoder-true or securely aligned rows only): blob2 C9
len 9 → run 1; blob3's commands copy likewise; table b3 D12
len 12 → run 4 in **both** bundles (dist 16); b4 pro3 D9 len 9 →
run 1; b4 pro2 three consecutive −8s at lens 10/9/11; MANB C3
len 19 → −8 or −16 by φ; MANB C2 len 9 → −8 at φ=4 but full run
at φ=1. Deficits are only ever 0, 8, or 16. Threshold is ≥ 9, not
≥ 8 (a len-8 copy under len−8 would have run 0 and be invisible;
all securely aligned len-8 copies read full). In MANB the deficit
count is φ-modulated (PL's law); **the gating in string/table
blocks is not identified** (no shared bit phase; attested string
cases have exactly one len ≥ 9 copy per blob).

**Part A — no inclusion rule; minimized counterexample.** Every
listed copy uses its **nearest** occurrence (16/16 listed copies
in blob2+blob3); content-unique ⇒ listed (8/8); no len ≤ 2 copy
is listed. But no function of (len, dist, occurrence count,
source position/region, op position, bit phase) tested
reproduces all tails. The smallest separating set is three
copies: blob3 `case` (4, 449) **unlisted** vs blob3 `ead\0`
(4, 933) **listed** — same block, same length, both
out-of-block sources, both nearest-chosen; blob2 `\0btm_`
(5, {11,22}) vs `tm_hci` (6, 11) — exactly one owns tail value
11, and the unlisted one has a valid match at that same
distance; blob2 `%02X` (4, {8,12,20}) vs blob3 `dock` (4, 11),
which closes the previous-listed-distance escape from both sides
(`case`/`ec`/`r` kill it directly as well).

**Part B — blob3's surplus, accounted.** PL/W2's L2 was an
overcount (the run is L1 ` `). Front bits 126–167: L1 ✓, the
commands copy's run is the single `0` at bit 127, L4/C5/L10 all
exact, **14 surplus bits at 147–160 (`00000100000111`)**, C7's
`0^7` closes the front. The high 9 bits (152–160), LSB-first,
read **449 — the distance of `case`**, blob3's first copy and
its only unlisted len ≥ 4 copy. Named **hypothesis, not proof**:
the field carries an unlisted copy's distance, deferred to near
the front's end. It cannot be the general mechanism: blob2 has
two unlisted len ≥ 4 copies and a bit-exact front with zero
surplus. Two readings of the commands region remain, each
costing exactly one extra anomaly beyond the −8 (W3 §3.2, both
named). **Part C verdict: two mechanisms** — the −8 (shared)
and blob3's field (separate). Separating counterexample: blob2
carries the −8 with a field-free front, so the −8's bits are
not relocated into any field.

Limits, plainly (W3 §5): blob1 got **no** encoder-true parse —
its run totals are exact (literal runs sum 80 = its literal
section; front run bits 112 after the head) but its plain start
is unpinned in [0x24F404, 0x24F40F] and three DP grids timed out
under host contention (600–1200 s); Part A rests on its 3
content pins only. The Pro 2 cluster parse also did not finish
in 900 s (its blob3-equivalent token is located at CT 0x437B7D,
tail [12, 819, 20, 107, 34, 4997, 10] — a fourth sample awaiting
compute; no assignments claimed from it).

## 4. Job 4 — the table distances (coordinator)

Three probes, all in `shards/`:

1. **No hidden stream adjacent to the blocks**
   (`ct_only_spans.py`). Re-running the table-region alignment
   enumerating CT-only spans (W3 enumerated plain-only spans):
   in CT[0:0x1400] the **only** CT-only spans in either bundle
   are the token sections themselves. The gaps between tokens
   are literal sections exactly. There is no tail, side stream,
   or dist list hiding between or beside the table blocks.
2. **b3's token, bit-accounted** (`walk_b3.py`, `walk_table.py`).
   Guided strict walk of both bundles' b3 tokens (head 32,
   LSB-first, op list from W3): **29 ops exact, 1 def8 — D12's
   run is 4 = 12−8 at bit 95 — 5 split (≤2, zero-run freedom),
   0 bad**, identical score in both bundles; MSB-first scores 0
   at every head. The walk ends at bit **149 of 160**; the
   leftover 11 bits are zeros carrying a single 1 at bit 156 —
   a terminator/padding pattern that cannot hold even one u16
   distance. **b3's token is therefore head (32) + front (117)
   + terminator (11) and nothing else.** Its 17 copies' distances
   are not in the token. (The other blocks' fronts do not walk
   from bit 32 under their difflib lists — header/sbd/ls break
   at op 0–1 — which §5 reads together with W1 §2.2.)
3. **Pair format, eliminated with numbers.** Post-head byte
   pairs number 8–10 per token against 11–42 copy ops per block,
   and the pair bytes track the plain's field *values* (ls pro3
   pairs (7,120)×5/(3,124)×2 vs ls pro2 (7,127)×7/(7,111),
   following the two bundles' differing offset bytes), not op
   properties. The pair rhythm is the bit-front read at byte
   granularity over repetitive plain, not a pair encoding.
   (One low-weight observation, recorded with its caveat: in 5
   of the 6 blocks that carry a pinned distance, the token
   window's final byte equals a pinned distance of that block —
   0x20/32 header ×2, 0x10/16 b3 ×2, 0x10/16 pro2 b4; pro3 b4,
   whose alignment PL flagged as drifting, is the exception at
   0x14. Window ends were pattern-chosen, and blob2 consumes its
   token exactly with no trailing byte, so this is not claimed
   as a mechanism — it is the cheapest falsifiable check for
   whoever next gets a table block with a pinned dist outside
   {16, 32} in final position.)

**Conclusion.** Table distances are not in the head (job 2),
not in the front runs (PL + probe 2), not in a token tail
(probe 2), not adjacent in CT (probe 1), and not in a byte-pair
field (probe 3). Since Apple's unpacker decodes CTAB from the
packed stream alone, the distances must be either **derived at
decode time** from decoder state, or the table op model itself
is wrong where it matters (§5.2). All six pinned ops are
consistent with a nearest-occurrence encoder policy (each pin's
source is unique, hence trivially nearest — W3 proved listed
string copies are nearest-chosen), but nearest-occurrence is
not by itself decoder-computable for non-zero copies: the
decoder cannot search for bytes it has not yet emitted. For
all-zero copies any all-zero source reproduces the plain, so a
decoder-side policy could satisfy the *output* without matching
the encoder's distances — which is precisely why W1's zero ops
are unobservable. The end-to-end decode is therefore blocked
not only on missing dists but on the op parse itself (§5).

## 5. The sharper blocker (successor to PL §4)

PL asked where table distances live. PM eliminates the
locations and reframes the question:

1. **Distance locations eliminated, with numbers.** Head:
   label-constant across bundles and ≤ 37 bits against ≥ 44
   needed at the minimum viable width (W2). Front runs:
   run == len at every securely aligned op (PL), and b3's front
   is now walk-confirmed to bit 149/160 with an 11-bit
   terminator (PM probe 2). Token tail: none exists in table
   tokens. Adjacent CT: the only CT-only spans in the table
   region are the tokens themselves (PM probe 1). Byte pairs:
   8–10 pairs vs 11–42 copy ops, values tracking plain fields
   (PM probe 3). Offset readings and block period: killed by PL.
   Not searched: a dist stream elsewhere in the 6.5 MB CTAB —
   no pointer to one exists, the string class keeps its tails
   adjacent to its blocks, and the table dists are grid values
   ({16, 32, 48, …}) that would match anywhere; the search is
   underdetermined and was not run, stated as such.
2. **The op-model doubt is now load-bearing.** W1 §2.2 proves
   len 1–2 zero "deletions" inside zero runs of length 1–2
   cannot be copies under the min-len-3 model, and header/sbd/ls
   fronts do not walk under their difflib lists at all (PM
   probe 2) while b3's does. The table-class parse the dist
   hunt has been fitted against is therefore provably not the
   encoder's parse at those bytes. The string class proves
   len 1–2 copies exist *there*; whether the table class uses
   the same op model, or a field-level op the difflib alignment
   renders as short deletions, is undecided — and until it is
   decided, "where are the dists" may be a question about a
   model artefact.
3. **The string inclusion rule is a counterexample, not a
   rule** (W3 §2.3's three copies), and blob3's 449-field is a
   hypothesis that blob2's surplus-free front contradicts as a
   general mechanism. Unlisted copies' distances are accounted
   for in *some* blocks (blob3, if the hypothesis holds) and
   provably nowhere in others (blob2) — the same
   present-or-derived fork as the table class.
4. **The −8 gating** in string/table blocks is unidentified
   (φ-gating is proven only in MANB).

**Next deciding evidence, named exactly:**

- **(i) An encoder-true parse of blob1.** Its plain start is
  unpinned in [0x24F404, 0x24F40F] and its run totals are exact
  (literal runs sum 80; front run bits 112 after the head), so
  the search is a bounded DP over ≤ 12 starts — it failed only
  on host contention (W3 §5). blob1's ~12 copies have exactly 3
  listed, so ~9 unlisted distances must be produced by whatever
  rule exists. Any candidate derivation/inclusion rule must
  reproduce those ~9, blob2's and blob3's unlisted sets, **and**
  the six table pins, simultaneously. One rule, four samples,
  no free parameters left to hide in.
- **(ii) The Pro 2 cluster's blob3-equivalent parse** (token
  located at CT 0x437B7D; tail [12, 819, 20, 107, 34, 4997,
  10]; literal section split around the token — a layout
  difference from Pro 3). A fourth sample whose first copy
  tests the deferred-field hypothesis of §3 directly.
- **(iii) For the table class specifically:** a CTAB from a
  different build whose segment table differs from 9B47's —
  W1's route-1 test then has different values to bite on, and a
  single content-unique table entry (an offset/length field
  shared by exactly two distant entries, as in PL's dist-128
  pin, but in a block whose remaining ops are all pinned or
  zero) would give the front walk a second fully anchored
  block beside b3. The Gen 3 asset cannot supply this (no
  packed case bundle — PK); the 9B47 case asset cannot
  (byte-identical — W1 §1).

## 6. What was NOT done

- ctab-tool unchanged; no decoder landed (a partial decoder
  would overclaim — the table class cannot be decoded
  end-to-end and the string class's inclusion rule is open).
- No sbd threshold or B2P id values extracted; both stay
  UNKNOWN. CLHE retest: NO MATCH stands.
- No global CTAB dist-stream search (§5.1, underdetermined,
  stated not run).
- W2's flagged suspect rows (pro2 sbd's 25 B token, pro2 b4's
  different plain clip) were not cleaned; W2 notes cleaning
  would strengthen, not weaken, its kills.

Token-savers: rtk 11 calls, ctx 0 calls
(coordinator 3, W1 0, W2 2, W3 6 — self-counted; the bulk of the
evidence was verdict-deciding and read in full directly, and the
coordinator's probes ran as small direct scripts)
