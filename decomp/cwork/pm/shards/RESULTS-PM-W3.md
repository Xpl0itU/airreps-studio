# RESULTS-PM-W3 — string-tail inclusion rule, blob3 surplus bits, b3 D12 −8

Date: 2027-01-01. Worker W3 under PM coordinator. Local analysis
only; Apple material never left the box; nothing flashed, no
package built, no ledger standings changed, no commits (the
coordinator commits). Blanket authorization (the maintainer,
2026-12-29): "I authorize everything, there are no execution
risks at all."

Scripts + data in this directory (`~/workspace/airreps/pm-scratch/w3/`):
`dp2.py` (front-constrained DP parser; its blob2/blob3 output is
the evidence base), `walk3.py` (blob3 front walk), `runparse.py`,
`features.py` / `tabulate.py` (per-copy feature tables),
`probe3_copy.py` + `probe3_out.txt` (PL probe3 rerun for Part C),
`enum3.py`, `dp_blob1.py`, `dp_blob1b.py`, `dp_p2.py` (blob1 /
Pro 2 attempts, see §5).

## 0. Headline

1. **blob2 is now parsed encoder-true, bit-exact** (§1). Its
   "stray" tail value 9 is a real distance (C6 `%c%c%c` d9);
   no tail value in any blob is a leaked length.
2. **Part A: no inclusion rule in (len, dist, position, source)
   reproduces all four tails.** The minimized counterexample is
   three copies (§2.3): blob3 `case` (4, 449) unlisted vs blob3
   `ead\0` (4, 933) listed is the cleanest separating pair.
3. **Part B: blob3's surplus is 14 bits at front bits 147–160**
   (`00000100000111`); bits 152–160 read LSB-first = **449 =
   the distance of `case`**, the block's one otherwise
   unaccounted copy (§3). W2's L2 in this region is an
   overcount: the literal run is L1 ` ` (lit-section byte 56).
4. **Part C: the −8 is one mechanism, the blob3 field is a
   second one.** Copy-length runs at long copies read
   `len − 8` in string blobs, table b3/b4, and MANB (deficits
   only ever 0, 8, or 16). Separating counterexample for
   "one mechanism": blob2's C9 carries the −8 with **zero**
   surplus bits in its front (152/152 exact), so the −8 bits
   are not relocated into a field; blob3's field is 14 bits,
   sits two ops away from its −8 copy, and encodes 449, not 8
   (§4).

## 1. The encoder-true blob2 parse (method + result)

PL's blob1/blob2 op lists are leftmost-subsequence parses, not
encoder-true. Re-deriving ops from the front itself — head
32 bits, LSB-first, `1^len` literal runs, `0^run` copy runs,
literal section and u16LE tail as hard constraints (`dp2.py`) —
gives a parse of blob2 (plain seg 0x24F48C..0x24F50C, 128 B,
28 ops) that consumes the front **exactly: 152/152 bits, no
field, no padding**:

L3 `CAL` · C1 · L7 `btm_hci` · C1 · L4 `cl\0b` · **C6 `tm_hci`
d11** · L3 `cmd` · C5 `\0btm_` · L3 `clk` · C1 · L2 `al` · C1 ·
L15 `Primary\0Seconda` · **C4 `ry\0b` d317** · L16
`vd%02X%02X\0bvm%0` · **C9 `2X%02X\0bv` d12** · L1 `i` · C4
`%02X` · L10 `\0%c%c%cpt\0` · **C6 `%c%c%c` d9** · L2 `%0` ·
**C7 `2X%02X\0` d32** · L1 `C` · **C4 `ase ` d267** · L4
`Comm` · **C5 `ands\0` d530** · L2 `ba` · C1 `t`

(bold = tail-listed, dist as listed). Corrections to the
inherited picture:

- **The stray 9 is resolved.** It is the distance of C6
  `%c%c%c` @0x24F4EC; its source @0x24F4E3 is the `%c%c%c`
  inside the just-emitted literal run `\0%c%c%cpt\0`. The
  leftmost parse had this copy shifted one byte (`c%c%c%`,
  unlisted). Every tail value in every blob is a distance of
  a real copy, in op order; tails never carry lengths.
- The leftmost parse's C4 `tm_h` + L1 `c` + C2 `ic` is really
  C6 `tm_hci` + L3 `cmd`; its L11 is really L10 + L2.
- blob2's span is 128 B and ends with an unlisted trailing
  C1 `t` @0x24F50B; **blob3 therefore starts at 0x24F50C
  exactly** (the ±1 B start ambiguity is gone).
- C9 `2X%02X\0bv` (len 9, d12, content-unique) has front run
  `0^1` at bit 104 — the −8 rule of §4, inside a front that
  is otherwise bit-exact. This one parse simultaneously
  proves the run rule and that the −8 needs no field.

blob3's front walk (head 32) verifies ops 0–18 exactly over
bits 32–126 (`walk3.py`), including the merged `0^12` run of
the adjacent listed copies C6 `ation ` (d956) + C6 `detect`
(d20). Its tail region is §3.

## 2. Part A — the tail inclusion rule

### 2.1 The full table (encoder-true parses; listed copies in op order)

blob1 (content-pinned only; full parse not secured, §5):
listed (8,11) ` enable\0`, (18,32) `\0Timestamp latest `,
(7,30) `sample\0`. Tail [11, 32, 30] — exactly these three.

blob2 listed: (6,11) `tm_hci`, (4,317) `ry\0b`, (9,12)
`2X%02X\0bv`, (6,9) `%c%c%c`, (7,32) `2X%02X\0`, (4,267)
`ase `, (5,530) `ands\0`.
blob2 unlisted: C1 ×5 (lens 1), (5) `\0btm_` dists {11, 22},
(4) `%02X` dists {8, 12, 20, …} (19 occurrences).

blob3 listed: (4,11) `dock`, (5,18) `\0dock`, (4,933)
`ead\0`, (5,12) `\0conv`, (6,956) `ation `, (6,20) `detect`,
(8,107) `ommands\0` — or (1,107) `\0`, see §3.2 — (5,34)
`\0conv`, (7,10) `_signal`.
blob3 unlisted: (4) `case` dists {449, 52576, 126929, …}
(9 occurrences), C1 `d`, C2 `ec`, C1 `r`.

Pro 2 blob3-equivalent: token located (front 19 B at CT
0x437B7D, tail read as [12, 819, 20, 107, 34, 4997, 10], lit
section split around the token in CT — a layout difference
from Pro 3); its DP parse did not finish (§5), so no
assignments are claimed from it. The three shared values
(20, 107, 34) match Pro 3 blob3's in order, as W2 reported.

Positive facts that DO hold on every forced assignment:

- Every listed copy uses its **nearest** occurrence as its
  distance (chosen == minimum dist, verified for all 16
  listed copies in blob2+blob3, `features.py`).
- Every content-unique copy is listed (8/8 pins, both new
  parses agree).
- No len ≤ 2 copy is listed in any forced assignment.
- Exactly one of {`tm_hci` (6,11), `\0btm_` (5,11)} owns
  blob2's first tail value: both match at d11, no other copy
  in the interval can (the C1 `\0` @0x24F48F cannot — its
  d11 source byte is `0`, not `\0`, verified). One of the
  two is therefore unlisted despite a valid d11 match.

### 2.2 Rules tested and killed

Tested against the table above (features computed per copy
in `features.py`: len, nearest dist, occurrence count,
source in/out of block, source region type lit-only /
copy-only / mixed, previous listed dist, run bit-phase):

- **Length threshold** (listed iff len ≥ 4): killed by
  `\0btm_` (5), `%02X` (4), `case` (4), all unlisted.
- **Distance thresholds / windows / 8-bit fit**: listed
  dists span 9…956; unlisted nearest dists are 8, 11, 449 —
  fully interleaved. Killed.
- **Nearest-occurrence policy as the rule**: all listed
  copies are nearest-chosen, but so would the three
  unlisted ones be. Not sufficient. Killed.
- **Source inside/outside the block**: listed includes
  both (`tm_hci` in, `ry\0b` out); `case` is out and
  unlisted. Killed.
- **Source region type**: listed includes lit-only
  (`tm_hci`), copy-only (`2X%02X\0` d32, `\0conv` d34),
  mixed (`detect` d20); unlisted includes all three
  (`\0btm_` mixed, `%02X` copy-only at d8, `case` out).
  Killed.
- **rep0** (unlisted iff dist == previous listed dist):
  fits `\0btm_` (11) and `%02X` (12), killed three times —
  `case` (previous listed 530 ∉ its 9 dists), `ec`
  (previous listed 933 ∉ its 241 dists), `r` (previous
  listed 12; source byte at d12 is `d`, not `r`).
- **First-copy-of-block unlisted**: fits `case` only;
  explains neither `\0btm_` nor `%02X` (mid-block,
  unlisted, with listed copies after them). Incomplete.
- **Every-kth / run bit-phase (bp mod 8)**: `\0dock` is
  listed with run at bit 58 (phase 2); `%02X` is unlisted
  with run at bit 106 (phase 2). Killed.
- **Content-uniqueness**: true as a one-way implication
  (unique ⇒ listed, 8/8) but nine listed copies have
  2–38 occurrences, so it is not the rule.
- **Tail is not a subset list** (interleaved field /
  different traversal): killed for blob2 — the §1 parse
  reproduces its tail exactly as a flat dist list in op
  order, all 7 values, including the former "stray" 9.

### 2.3 Minimized counterexample

No function of (len, dist, occurrence count, source
position/region, op position, bit phase) tested reproduces
all tails. The smallest separating set is three copies:

1. **blob3 `case` (4, 449) unlisted vs blob3 `ead\0`
   (4, 933) listed.** Same block, same length, both
   out-of-block sources, both nearest-chosen. Every
   tested feature except op position (1st copy vs 5th)
   and the dist value itself agrees; any dist threshold
   separating 449 from 933 also kills `ation ` (956,
   listed) or `ands\0` (530, listed). `case` is unlisted
   in *every* valid parse (it is the block's first copy
   and tail[0] = 11 does not match its content at d11).
2. **blob2 `\0btm_` (5, {11, 22}) vs `tm_hci` (6, 11):**
   exactly one is listed; a valid d11 match exists for
   the unlisted one, at the same distance as the listed
   one. Kills any rule of the form "listed iff a match
   exists at dist D" for a single derivable D.
3. **blob2 `%02X` (4, {8, 12, 20}) vs blob3 `dock`
   (4, 11):** same length; `%02X` unlisted although it
   has a match at d12, the immediately preceding listed
   copy's distance — the rep0 escape hatch is closed
   from both sides (cf. `case`/`ec`/`r` in §2.2).

The one positive lead is §3's field: blob3's front
carries 449 — `case`'s distance — in its surplus bits.
That suggests unlisted copies' distances are not always
absent, but blob2 has two unlisted len ≥ 4 copies and a
bit-exact front with **no** surplus, so a front-field
rule cannot be the whole story either. The inclusion
question is sharper than PL left it — the tail is a pure
op-order dist list (blob2 proven end-to-end), listing
correlates with nothing in the copy's own (len, dist)
— but it is not closed. Next deciding evidence: an
encoder-true parse of blob1 (its start is still
unpinned; §5), whose listed set is already pinned at
exactly 3 copies against ~12 copy ops, or a second
cluster with a first-copy len ≥ 4 copy whose distance
does or does not appear in a front surplus.

## 3. Part B — blob3's tail region, bit by bit

Re-derived op list for front bits 126–168 (plain from
`detect` @0x24F564 to span end 0x24F58E). W2's narrative
list overcounts by exactly the 1 B PL flagged: the literal
run before `ommands` is **L1 ` `**, not L2 ` c` (literal
section byte 56 is ` `, byte 57 is `m` of `mode`). The
region's true ops are:

L1 ` ` · C? `commands\0` region · L4 `mode` · C5
`\0conv` (d34) · L10 `_signal\0dl` · C7 `_signal` (d10)

Bit accounting (front = 21 B, head = bits 0–31, ops 0–18
verified at bits 32–126 by `walk3.py`):

| bits | content |
|---|---|
| 126 | `1` — L1 ` ` ✓ unary |
| 127 | `0` — the commands copy's entire run (see below) |
| 128–131 | `1111` — L4 `mode` ✓ |
| 132–136 | `00000` — C5 `\0conv` d34 ✓ |
| 137–146 | `1^10` — L10 `_signal\0dl` ✓ |
| 147–160 | **14 surplus bits: `00000100000111`** |
| 161–167 | `0000000` — C7 `_signal` d10 ✓ closes the front |

The commands copy: C9 `commands\0` **cannot** be the
listed d107 copy — its d107 source @0x24F500 is
`Commands\0` with a capital C (byte-0 mismatch, verified
against the plain). Two front-valid readings remain, and
exactly one anomaly beyond the −8 rule is required
either way:

- (i) C1 `c` (unlisted) + C8 `ommands\0` (listed d107,
  source @0x24F501 exact). Then C8's front run is the
  single `0` at bit 127 shared with C1 — i.e. C8's run
  is 0 bits, `len − 8` at len 8. §4 argues a run-0 copy
  is decoder-invisible and the −8 threshold is ≥ 9, so
  this reading is disfavoured.
- (ii) C9 `commands\0` (unlisted; nearest dist 637) +
  C1 `\0` (listed d107) + C4 `conv` (listed d34, the
  C5 run at 132–136 read as 1+4). Then the final copy
  splits as C5 `_sign` (listed d10, run at 147–151) +
  C2 `al` (unlisted, run at 161–162), the surplus is
  bits 152–160 (9 bits) and bits 163–167 are `0^5`
  padding. Cost: a listed 1-byte copy, against every
  forced assignment in §2.

The surplus itself, under either reading: bits 147–160
contain a 14-bit non-op field whose low 5 bits are zero
and whose **high 9 bits (152–160), read LSB-first, are
exactly 449** (`100000111`) — the nearest distance of
`case`, blob3's first copy and its only unlisted
len ≥ 4 copy. 449 needs 9 bits (256 ≤ 449 < 512). I
report this as a named hypothesis, not a proof: the
field encodes `case`'s distance, deferred to near the
end of the front. It does not account for blob2's
unlisted copies (blob2's front has no surplus at all),
so it cannot be the general inclusion mechanism.

What the surplus is **not**: it is not the −8 copy's
missing length bits (14 ≠ 8, wrong position — the −8
copy is at bit 127, the field at 147–160 — and blob2
proves the −8 occurs with no field anywhere). It is
not op-list error: the re-derived list (L1, not L2)
removes W2's 1 B overcount and the remaining 14 bits
are exactly accounted as above, under both readings.

## 4. Part C — one mechanism or two?

### 4.1 The long-copy table (run vs len, all samples)

Encoder-true rows (string blobs, this task) and
secure-alignment rows (table, PL probe3 rerun
`probe3_out.txt`); difflib-op rows are marked as such.

| sample | copy | len | 0-run | deficit |
|---|---|---:|---:|---:|
| blob2 | `2X%02X\0bv` d12 | 9 | 1 | **−8** |
| blob2 | all other 13 copies | 1–7 | = len | 0 |
| blob2 | all literal runs (incl. L16, L15) | ≤16 | = len | 0 |
| blob3 | commands-region copy | 9 (or 8) | 1 (or 0) | **−8** |
| blob3 | all other copies | 1–7 | = len | 0 |
| blob3 | literal runs (incl. L25) | ≤25 | = len | 0 |
| table b3, P3+P2 | D12@0x1c7, dist 16 (unique) | 12 | 4 | **−8** |
| table b3, P3+P2 | neighbours of D12 | ≤9 | = len | 0 |
| table b4, P3 | D9@0x257, dist 48 | 9 | 1 | **−8** |
| table b4, P2 | D10@0x257 / D9@0x267 / D11@0x278 | 10/9/11 | 2/1/3 | **−8 ×3** |
| MANB C3 | all 15 segments (true len 19) | 19 | 11 (φ∈{4..7}) / 3 (φ∈{0..3}) | **−8 / −16** |
| MANB C2 | sbd1→sbd2 (true len 9) | 9 | 1 | **−8** |
| MANB C2 | rkof→rkos, both bundles (true len 9) | 9 | 9 | 0 |

Counter-instances, stated plainly: MANB C2 (len 9) takes
run 9 at φ=1 but run 1 at φ=4 — in MANB the deficit
count is φ-modulated (PL W1's law) and deficits are
always multiples of 8. Several difflib-derived table
len-9 ops show run 9 (sbd D9@0xfa, b3 D9@0x1da, b4
D9@0x20a/0x21a/0x23a/0x24a); those op lists are not
encoder-true (PL's own caution) and b4's alignment
drifts after 0x257, so they bound confidence but do not
falsify. Pro 3 b4 D12@0x278 (pinned dist 128) reads
excess −10 under the same drifting alignment — not
used. The gating condition for the −8 in string/table
blocks (why this long copy and not another) is **not**
identified: the attested string cases have exactly one
len ≥ 9 copy per blob, b3's D12 is its block's longest
copy, and no bit-phase is shared (blob2's C9 run starts
at bit 104, phase 0; blob3's at bit 127, phase 7).

### 4.2 Verdict

**Two mechanisms, one of them shared.**

- The **−8 run deficit is one mechanism** across
  Parts B and C: at a long copy, the front run reads
  `len − 8` (never any other deficit; MANB extends the
  same quantum to −16 under φ). The b3 D12 anomaly
  (run 4, len 12, dist 16, both bundles) is exactly
  blob2 C9's signature (run 1, len 9) in the table
  class. The threshold is ≥ 9, not ≥ 8: a len-8 copy
  under `len − 8` would have run 0 and be invisible in
  the front, which no decoder can parse; all securely
  aligned len-8 copies (table ls D8 series, run 8)
  read full length.
- **blob3's 14-bit field is a second mechanism.**
  Separating counterexample: blob2 — its C9 carries
  the −8 and its front is bit-exact with no field, no
  padding, no surplus (152/152). If the field were
  the −8's compensation, blob2 would need one too.
  The field's content (449, §3) points at Part A's
  unlisted copy `case`, not at the long copy.

## 5. What was NOT done / limits

- **blob1**: no encoder-true op list secured. Its
  run-level totals are exact (sum of literal runs =
  80 = literal section; total run bits = 112 = front
  bits after the 32-bit head), but its plain start is
  unpinned (W2: [0x24F404, 0x24F40F]) and three
  front-constrained DP attempts over (start, head,
  field) grids timed out under host contention
  (600–1200 s each, `dp_blob1.py` / `dp_blob1b.py`).
  Part A therefore rests on blob1's three content
  pins only.
- **Pro 2 cluster**: token + tail located (§2.1) but
  the DP parse (split literal section hypothesis) did
  not finish in 900 s (`dp_p2.py`); no Pro 2
  assignments are claimed. Its blob3-equivalent's
  literal splits differ from Pro 3's, so it remains
  the cheapest fourth sample when compute allows.
- Parse non-uniqueness: front+lit+tail admit
  re-segmentations of runs into same-type pieces; all
  claims above are stated on the maximal/natural parse
  (§1) and on assignments forced across parses
  (`case`'s unlisted status, the `tm_hci`/`\0btm_`
  exclusive-or), not on any single parse where a swap
  exists (§3.2 names blob3's).
- MANB rows are PL W1's published segment data
  (`pl_w1_segments.json`), re-tabulated, not re-derived.

Token-savers: rtk 6 calls, ctx 0 calls
