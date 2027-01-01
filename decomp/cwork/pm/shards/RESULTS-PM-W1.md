# RESULTS-PM-W1 — encoder-true table op list hunt

Date: 2027-01-01. Worker under PM coordinator. Local analysis only;
Apple material never left the box; nothing flashed, no package built,
no commits (coordinator commits). Blanket authorization
(the maintainer, 2026-12-29): "I authorize everything, there are no
execution risks at all." Scripts + data in this dir: `route1.py` /
`route1.json`, `wholeblock.py` / `wholeblock.json`, `scan.py` /
`scan.json`, `wide.py` / `wide.json`.

## 0. Headline

**No encoder-true table block exists in current holdings — proven
for the regions enumerated in §3, with the coverage limits stated
there.** Route 1 (case asset) is **dead, byte-proven** (§1). The
10 known table blocks all fail the strict test (§2): every one
carries all-zero deletions whose distances are unpinned by content
(50–187 achievable distances where a ≥3-length zero copy exists at
all), and 9 of 10 also carry non-zero deletions that are not
partition-robust pinned. Closest partial: **Pro 2 sbd** — the only
block whose failure is *solely* its all-zero ops (§2.3). The wider
hunt over the rest of the packed stream (§3) found no other
table-class candidate and no decisive deletion outside the W3
region that could seed one.

Strict test used throughout (task definition): an op list is
encoder-true iff literal runs are byte-exact against independently
known plain AND every copy op's (len, dist) is uniquely pinned by
content under EVERY legal partition of its span (min copy length 3,
the W3 model; zero-run splits between literal and copy-covered
zeros are unobservable and count as distinct legal partitions).

## 1. Route 1 — case asset: DEAD, byte-proven

Method: full byte comparison of every payload in
`pf-scratch/zip1_carved/` (case asset, A3122) against
`apple-firmware/carved_Pro3_9B47/` (bud corpus), SHA-256 per file,
diff ranges coalesced (`route1.py` → `route1.json`).

- 17 of 19 payloads byte-identical (SHA-256 equal, 0 diff bytes).
- CTAB (6,530,464 B): case `1a4c5aa353d39efab9025b53221930b829b33f8314feed3243e1657cd2008c4f`
  vs bud `c59717601d30663c5ea19a27481ef64c12b1615ea83262ca1fa45850f2e992fe`.
  **403 diff bytes in 6 ranges, all inside the final 2,716 B:**
  [6527748,6527768), [6528518,6528592), [6528597,6528638),
  [6528639,6528725), [6528730,6528858), [6528863,6528917).
  **Common prefix = 6,527,748 B** — the entire packed stream,
  including every token section and literal section, is
  byte-identical; the differences are confined to the trailing
  IM4M region (PF P0 §4's inference, now bounded exactly: first
  diff at 6,527,748 = payload length − 2,716).
- FTAB (8,413,184 B): case `0d5690145dfc01febae88beb697d4175243429aa012051d250923a44b9959009`
  vs bud `28297df57fbca969bf9383c3362edc884b0e547ac58cf8723f9a4ac346631aa5`;
  403 diff bytes in 3 ranges ([8407756,8407776), [8409150,8409265),
  [8409266,8409534)), all after the last segment (`bver` ends
  8,407,552; IM4M begins 8,407,558) — so the case asset's *plain*
  is also identical wherever any table block's plain lives.
- All five known table token sections sit at the same CT offsets
  in the case CTAB and match the bud bytes exactly (header 0x17,
  sbd 0x7b, ls 0xd4, b3 0x120, b4 0x16c; verified byte-for-byte,
  `route1.json` → `tokens`).

Verdict: the case asset contains **no** packed table block with
different values. Route 1 cannot yield an encoder-true op list.
PF P0's "differ only in FTAB/CTAB trailing IM4M" is confirmed at
byte level for the packed tables specifically, not just inferred
from position.

## 2. Route 2a — the 10 known blocks under the strict whole-block test

Method (`wholeblock.py` → `wholeblock.json`): W3's op lists
(`pl-scratch/w3/blocks.json`) re-adjudicated op by op. Non-zero
deletions take W3's partition-robust achievable distance sets
(`adjudication.json`, unmodified). All-zero deletions get the
generalised test W3 never ran on them: over the maximal zero run
containing the span, the achievable distance set = {a−p : copy
sub-span [a,b) inside the run, b−a ≥ 3, covering a byte of the
deletion, plain[p:p+b−a] all zero, p < a}. Counts:

| bundle block | deletions | all-zero | decisive | non-zero not pinned |
|---|---|---|---|---|
| pro3 header | 13 | 11 | 1 (D6@0x5b, dist 32) | 1 (D6@0x4b {32,48}) |
| pro3 sbd | 15 | 13 | 0 | 2 |
| pro3 ls | 15 | 7 | 0 | 8 |
| pro3 b3 | 17 | 7 | 1 (D3@0x1d6, (3,16) exact) | 9 |
| pro3 b4 | 17 | 5 | 2 (D4@0x235 dist 16; D12@0x278 dist 128) | 10 |
| pro2 header | 12 | 10 | 1 (D6@0x5b, dist 32) | 1 (D6@0x4b {32,48}) |
| pro2 sbd | 11 | 11 | 0 | 0 |
| pro2 ls | 17 | 15 | 0 | 2 |
| pro2 b3 | 17 | 6 | 0 | 11 |
| pro2 b4 | 42 | 12 | 1 (D4@0x235, dist 16) | 29 |

No block is encoder-true. The failure modes, named exactly:

### 2.1 All-zero deletions — distances unpinned, not merely splits

For every all-zero deletion of length ≥ 3 in every block, the
achievable distance set is large: minimum observed count 12
(pro2 header D5@0x16, dists 3–18), typical 25–107, maximum 187
(pro3 b3 D5@0x1ba, dists 3–437). A copy of `0^len` can source from
any earlier zero run of ≥ len bytes at many alignments; content
cannot distinguish them. These ops are therefore not "forced
except for split freedom" — their **distances themselves** are
unobservable from content. Only a located distance encoding
(PM W2/W3's problem) could pin them, which is exactly what an
encoder-true op list was supposed to supply. Circularity noted:
zero ops can never be the seed.

### 2.2 Short zero deletions (len 1–2) — no legal standalone op

Every block carries D1/D2 all-zero deletions (e.g. header
D1@0x13, D2@0x36, D1@0x57, D1@0x67, D1@0x78 in both bundles).
Several sit in maximal zero runs of length 1–2 (plain 0x13: run
length 1; 0x36: run length 2), so under the min-len-3 model **no**
copy op inside the run can cover them, and their non-zero
neighbours are literal in CT — the difflib parse at these bytes
is a split/boundary artefact, not an encoder op. If table-class
copies of length 1–2 do exist (unproven; string class has them,
blob3 DP proof), their distance is any earlier zero position —
equally unpinned. Either horn: not forced, and the difflib op
list is not the encoder's parse at these bytes.

### 2.3 Closest partial — Pro 2 sbd (fails only on all-zero ops)

Pro 2 sbd (token CT 0x7d, 25 B
`ffff1201070f0f7f03ff37ff037f07ff077f077f08001400c0`; plain
[0x87,0x107)) is the **only** block with zero non-zero unpinned
deletions: all 11 of its deletions are all-zero. Its literal runs
are byte-exact and position-forced at every non-zero byte. Its
unforced ops, exhaustively: D5@0x8b (50 achievable dists, 14–133),
D8@0x94 (104, 3–147), D1@0xa7 (§2.2 artefact class), D6@0xaa
(78, 3–165), D3@0xbd (73, 14–181), D6@0xca (91, 3–197),
D1@0xd7 (§2.2), D5@0xdb (84, 14–213), D5@0xeb (89, 14–229),
D1@0xf7 (§2.2), D5@0xfb (94, 14–245). Reported as a partial
deliverable, not rounded up: encoder-true except for these 11
named all-zero ops, whose (len, dist) content cannot pin.

### 2.4 The header block is NOT the partial (honest accounting)

The header's decisive op D6@0x5b pins **distance 32 only**: its
length is 3–6 (the op's leading zeros are a zero-run split —
which of the 5 leading zeros are copy vs the 'a'-anchored core),
so even it is not a fully pinned (len, dist) pair. The header
additionally carries the non-zero unpinned D6@0x4b ({32,48}) and
10 all-zero deletions (§2.1/§2.2 counts in `wholeblock.json`).
Pro 3 b3's D3@0x1d6 is the only fully pinned single op in the
whole table region — (len 3, dist 16), length exact because the
span is exactly 3 with non-zero first byte — but its block
carries 7 all-zero and 9 non-zero-unpinned deletions, so the
block is not encoder-true either.

## 3. Route 2b — wider hunt over the packed stream

### 3.1 Second FTAB-format tables — proven absent (complete coverage)

`entryscan.py` → `entryscan.json`: every candidate position in
each plain (starts of all 4-zero runs, shifted to the zero-field
offset: 716,429 positions pro3, 785,772 pro2) was tested for a run
of ≥ 5 consecutive FTAB-format entries (16 B stride, printable
tag, sane off/len, zero field at +12) at any alignment. **The only
tables found are the main segment table itself** (pro3: runs at
0x30 with 6 entries and 0xa0 with 30; pro2: 6 and 39 — the runs
split only because sbd2's off=len=0 entry fails the len>0 sanity
filter). No second-level FTAB-format table exists in either
bundle's plain. Coverage: complete for this exact entry format;
a table in a *different* entry format is not excluded by this
scan and is addressed in §3.3–3.4.

### 3.2 Nested `rkosftab` sites — all false positives

Full-plain search finds `rkosftab` at exactly 3 sites per bundle
beyond the segment table (pro3: 0x153e0, 0x5dd460, 0x6180ec;
pro2: 0x15470, 0x523ab8, 0x55b82c). Inspected in full: 0x153e0 is
ASCII banner art inside rkos (the string sits in a text table);
0x5dd460 is a string-variable table inside rkof (`se_var`,
`phVar3`, `siri_var`, `fwTries`…); 0x6180ec is a small code/data
test-pattern structure (2 entries `code`/`data`, then the
`0123456789ABCDEF…` pattern) inside rkof. None parses as an
FTAB-format table (entry fields are text/pattern bytes), none is
a table-class block candidate. The FTAB tail past `bver` is the
IM4M signed manifest (ASCII version text + DER) — PK's MANB/IM4M
territory, not a table block.

### 3.3 Grid-structured regions — ubiquitous, copy-covered, not tables

`scan.py` grid detector (128 B windows, zero fraction ≥ 0.30,
lag-16 byte equality ≥ 0.50, merged): 699 regions pro3, 657 pro2,
spread over every large segment (rkos, aopf, acib, sbd1, rkof,
the ls/L segments…). `gridprobe3.py` presence probe (12 B plain
samples at stride 16, ≥ 3 non-zero bytes, unordered full-CT
search; both-halves-present excuses a block-boundary split):
pro3 25,339 samples — 1,741 present as literal, 2,751
split-excused, **20,847 absent** (copy-covered) across 663 of 699
regions; pro2 28,591 samples — 2,379 present, 2,409 split,
23,803 absent, 637 of 657 regions. So grid-like plain regions
outside the segment table are segment-internal code/data
structures whose distinctive content is mostly copy-covered.
Copy coverage alone does not make a table block: the seed would
be a *decisive* deletion there, tested next.

### 3.4 Decisive deletions outside the table region — exist in code/text, never alone in a window

`wide2.py` (windowed anchored alignment, 4,096 B plain windows,
edge-safe deletions only, filters: non-zero, len 3–24, zero-stripped
core ≥ 3 B occurring ≤ 8 times in the plain prefix; pin test =
W3's, early-exit equivalent form in `wide2.py`): pro3 completed —
199 of 2,054 windows anchored (anchor chaining is fragile in
copy-dense code: most plain 12 B substrings are not fully literal;
this is the coverage limit, stated plainly), 3,435 deletions
tested, **189 DECISIVE, 3,246 not pinned, and 0 candidate windows**
(no anchored window whose deletions are all decisive; every
anchored window mixes decisive deletions with not-pinned,
all-zero, or sub-3 deletions). The decisive deletions sit in rkos
code and text/string regions (e.g. pro3 0x173d4 `all ` dist 447,
0x17580 `…CXxnew` dist 11, dozens of 3–4 B code spans at dists
4–19,848) — content-unique code/text copies, the same phenomenon
W2 found in the string cluster, **not** structured table entries,
and never the sole deletion content of their window, so no
encoder-true block can be delimited around any of them from this
evidence. Pro 2 completed the same sweep: 191 of 1,907 windows anchored,
3,691 tested, **183 DECISIVE, 3,508 not pinned, 0 candidate
windows**. Corroboration: `wide3.py`'s one fully anchored range
(pro3 sbd1, 45 windows) — 1,037 tested, 33 decisive, 0 candidate
windows.

### 3.5 Coverage statement (what proven-absence rests on, and its limits)

Proven, complete coverage:
- Route 1: every byte of both case/bud CTABs compared (§1).
- The 10 known table blocks: every deletion re-adjudicated (§2).
- Second FTAB-format tables: every candidate position in both
  plains (§3.1); nested-magic sites: all of them (§3.2).

Bounded coverage, limits named:
- The decisive-deletion sweep (§3.4) anchored only 199/2,054
  pro3 windows (9.7%) and 191/1,907 pro2 windows (10.0%);
  unanchored windows and window-edge zones
  (128 B margins) could hide a decisive deletion this sweep did
  not test. Filters also excluded deletions of len > 24,
  len < 3, core < 3 B, or core occurring > 8 times earlier —
  none of those can be a *table-class* seed under the W3 pattern
  (decisive table ops were len 3–12 with rare cores), but the
  exclusion is a filter, not a proof.
- What closes the table-class question despite §3.4's limits is
  the conjunction: a table-class block needs a structured
  entry-like plain region; the only FTAB-format table in either
  plain is the segment table (§3.1, complete); the grid regions
  that remain (§3.3) are segment-internal code/data whose
  tested deletions are never window-isolated as decisive (§3.4).
  A hypothetical table block in a non-FTAB entry format, inside
  an unanchored window, with all its non-zero deletions filtered
  out above, is the named residual possibility — no evidence
  points to one, and every region type actually present in the
  plains has been enumerated and tested.

## 4. Bottom line for the coordinator

- No encoder-true table op list exists in current holdings under
  the strict definition. The blocker from PL §4 stands, sharpened:
  it is not that table op lists are merely unproven — the known
  blocks are *provably* not encoder-true, because all-zero copy
  distances are content-unobservable in principle (§2.1). Any
  future table-distance claim must come from locating the
  distance encoding (head field / skipped bits / derivation),
  not from a better op list for these blocks.
- Partial deliverable, as specified: **Pro 2 sbd** — encoder-true
  except its 11 named all-zero ops (§2.3). Single fully pinned
  op in the corpus: pro3 b3 (3, 16) at plain 0x1d6 (§2.4).
- Case-asset route: dead with byte-level evidence (§1); do not
  re-open it for table values.
- Discarded method, recorded so it is not retried: ordered-hint
  presence probing (`gridprobe2.py`) is invalid — a false
  far-forward literal match poisons the hint (present count
  collapsed to 42/25,339); its output was deleted and replaced
  by the unordered probe (`gridprobe3.py`).

Token-savers: rtk 0 calls, ctx 0 calls

