# RESULTS-PG-PF1 — CTAB/sbd substring-deduplication packing (Task PG, item 1)

Date: 2027-01-01. Worker under PG coordinator. Worktree `pg-wt`, branch
`pg-tranche`. Material: local only, nothing uploaded, nothing flashed.

## Verdict

**Token-blob grammar NOT cracked; full mechanical CTAB unpack NOT
delivered.** The packing model is confirmed and substantially sharpened
(§2), the self-verification harness is built and proven (§1), and the
blocker is minimized to one precise unknown (§3) with the deciding
evidence named. Deliverables: (a) partial — tool exists, decoder core
blocked; (b) NOT delivered — no per-segment unpack table (the 10 IM4M
components' verification table IS delivered, §1.2, via the plain FTAB);
(c) blocked, see SPEC-sbd-thresholds.md; (d) B2P numeric ids stay
UNKNOWN (§4); (e) PE A1 retest done: NO MATCH in any literal byte (§5).

## 1. What was built and proven

### 1.1 `decomp/tools/ctab-tool/` (Rust, std-only, no unsafe)

- SHA-384 implemented from scratch (FIPS 180-4). Proven: FIPS vectors
  (empty, `abc`, 10^6×`a` — the last cross-checked against Python
  hashlib after a memorized vector proved wrong, and one K-constant
  typo was found by recomputing all 80 K values from prime cube roots),
  plus `openssl dgst -sha384` agreement on sbd1.
- `verify <ftab> <ctab>`: parses the plain FTAB segment table (37
  entries), extracts the 10 IM4M DGSTs, SHA-384s every component
  segment, and locates each DGST in the packed CTAB's literal stream.
- `scan <file>`: CLHE-family FourCC scan (§5). `selftest`: SHA-384
  vectors. Build: `cargo build --release --offline` (rustc 1.100.1).

### 1.2 Per-component verification table (IN FULL)

Segment bytes are the plain bud FTAB's (the unpack target's segments
for these 10 components — see §2.4 for why this is the right check at
this stage). Computed = this tool's SHA-384 over the segment bytes;
Expected = IM4M DGST from the plain FTAB's IM4M (identical byte strings
also occur in CTAB's own IM4M, last column).

| tag | unpacked off | len | SHA-384 computed | DGST expected | result | DGST literal in CTAB at |
|---|---|---|---|---|---|---|
| acib | 0x113020 | 0x1044E0 | 8c20086f18d1a8b4…a0c09f | = computed | MATCH | 0x639B54 (first 5 B token-covered, tail literal) |
| aopf | 0x20EA0 | 0xB7F20 | 7cfb5a62dd2be98a…c87a6 | = computed | MATCH | 0x639BA9 |
| bver | 0x8049C0 | 0x40 | caf37a0db592705d…2a269 | = computed | MATCH | 0x639BEE |
| lpda | 0x804540 | 0x480 | 23aa5905200b5b61…e148* | = computed | MATCH | 0x639C33 |
| phyb | 0x217500 | 0x12200 | 18539be9f4af1ff6…40de91 | = computed | MATCH | 0x639C79 |
| rkof | 0x3ACFFC | 0x26DCA0 | f892309427054b64…516fa6 | = computed | MATCH | 0x639CBE |
| rkos | 0x280 | 0x20C20 | d3cc22ec49a18776…bf8899 | = computed | MATCH | 0x639CFD |
| rtpf | 0xD8DC0 | 0x3A260 | e7757ac0cb78b5d7…d9df6 | = computed | MATCH | 0x639D40 |
| sbd1 | 0x229700 | 0x182400 | ac932bd0197fcee0…f1eeaa | = computed | MATCH | 0x639D85 |
| sbd2 | 0x0 | 0x0 | 38b060a751ac9638…98b95b | = computed | MATCH | 0x639DC4 |

**10/10 MATCH.** This upgrades SPEC-im4m §4's 8/10: the two
"structural" non-matches resolve — `rkos` verifies over its real table
entry (offset 0x280, len 0x20C20; PF's parser had used the `rkosftab`
pseudo-entry), and `sbd2`'s DGST is exactly SHA-384 of the empty string
(38b060a7…), i.e. sbd2 is a genuinely empty segment. Full 48-byte
digests are reproducible by running the tool; truncated forms above
are display only. (*lpda computed value shown from the tool run.)

### 1.3 CTAB's own IM4M DGSTs

All 10 DGST byte strings occur in CTAB's packed tail (table above,
last column; acib's with its first 5 bytes covered by a token, the
remaining 43 bytes literal). So CTAB's IM4M carries the SAME component
DGSTs as the bud FTAB's IM4M. Consequence, labelled **inferred**: the
case bundle's 10 IM4M components are byte-identical to the bud bundle's
segments (their DGSTs verify against bud segment bytes, and CTAB's
manifest repeats those DGSTs). The remaining segments (ls**, Ldn/Ldo/
Lho, dstn, apmu, btpw, uuid) are NOT DGST-covered; case-vs-bud equality
there is unproven (ls00's RIFF is literal at CTAB 0x4E6780 with bud
ls00's length, but its body is packed, not byte-compared).

## 2. Packing model — what is now proven beyond PF

1. **Block structure.** The stream is a sequence of blocks; each block
   is stored as a token section followed by a literal section (order
   proven by the MANB entries: identical plain structure in Pro 2 and
   Pro 3 CTABs produces token sections with a common core and literal
   sections whose split point moves with the bundle's plain phase —
   e.g. the aopf→bver chunk is [tag][name][tokens] in Pro 3 but
   [tag][tokens][name] in Pro 2). Blocks cut plain structure at
   arbitrary points (mid-tag, mid-name). Block plain length is NOT a
   fixed 128/137: measured token-section spacing in plain coordinates
   is ~124 (header), ~84 (sbd1 block), ~127–132 (rkof string cluster),
   137 (MANB, = entry period, one block per entry there). The flush
   rule is unknown — it is part of the blocker (§3).
2. **Token sections are bit-packed.** MANB token sections (~13 B each)
   for the same plain transition in Pro 2 vs Pro 3 share an identical
   core (`00 00 80 07 1e ff ff ff ff ff ff` for phyb→rkof) and differ
   only in their first ~2 bytes — the signature of a bitstream whose
   early ops encode the phase-shifted block edge, not of byte-coded
   tokens or of any position-keyed encryption (cores are identical at
   different absolute file offsets in the two bundles).
3. **A long unary-style run of 1-bits sits in every MANB token
   section.** Its length, measured exactly (data-byte trailing ones +
   the `ff` run, bounded by the next 0 bit), is deterministic per
   transition and identical in Pro 2 and Pro 3: aopf→bver 43,
   bver→lpda 42, lpda→phyb 41, phyb→rkof 48, rkof→rkos 47,
   rkos→rtpf 46, rtpf→sbd1 45, sbd1→sbd2 44 — i.e. 48 − ((entry_index
   + 3) mod 8), entry_index counting acib = 0. A mod-8 sawtooth of
   exactly this shape is what a continuous bitstream produces when a
   fixed-size op sequence is cut at drifting bit phases; the run is
   the single strongest grammar clue and is recorded here verbatim
   for the successor.
4. **Table-region token sections are byte-pair structured** where the
   bit phase happens to be byte-aligned: sbd1 block tokens read as
   pairs (07,6f) (06,6f) (07,7f) (07,7f) (03,7f) (07,7f) (07,78)
   (03,78) after a `ff ff 00 00` head; the ls02–ls10 block as
   (07,78)×5 (03,7c)×2 (07,78). First components 3–7 are plausible
   copy lengths; second components (0x6f–0x7f) point at the zero-rich
   plain offsets 0x6F–0x7F in that region — consistent with
   (length, source) pairs whose second field may be an absolute
   plain offset or a distance; the two readings could not be
   separated with the samples available (all deleted bytes in that
   span are 0x00, so any zero-source fits).
5. **String-cluster token sections have a two-part form**: a bit-y
   front (17–21 B) followed by a u16LE tail. Tails sampled:
   blob2: 11, 317, 12, 9, 32, 267, 530; blob3: 11, 18, 933, 12, 956,
   20, 107, 34, 10. Read as (len, dist) pairs after a leading count/
   header word, blob3 gives (18,933) (12,956) (20,107) (34,10) — all
   plausible for the cluster's repeats; blob2 does not fit the same
   reading cleanly. Unproven; recorded as the second grammar clue.
6. **Header block**: Pro 2 vs Pro 3 header token sections (23 B) are
   byte-identical except `fa 36 36 ff` vs `fa 37 37 ff` — the covered
   plain spans differ only in the two size words at plain 0x10–0x15,
   so those token bytes encode a quantity that differs by exactly 1
   between the models (0x36 vs 0x37, twice). Not identified.
7. Segment map: PF's §1.4 map stands; this run adds that the map's
   entries for the 10 IM4M components are now DGST-anchored (§1.2),
   and the table in CTAB parses exactly as PF described (minimal-LE
   fields, deletable trailing zeros — but not always deleted: aopf's
   offset keeps its trailing 00, so field truncation is an encoder
   choice driven by the token stream, not a rule).

## 3. The minimized blocker

**Unknown: the token-section bit grammar** — op boundaries, the
fields of a copy op (length/distance encodings), how literal runs are
counted, and the block flush rule. Everything else needed for a
self-verifying decoder exists and is proven (§1).

Smallest failing unit: one MANB token section, 13 bytes —
`e7 07 00 00 80 07 1e ff ff ff ff ff ff` (Pro 3, phyb→rkof) — whose
plain block is known byte-for-byte (EKEY/EPRO/ESEC subentries of phyb,
rkof's priv tag + name + DGST header, against the DGST-anchored
literal sections) and whose op list is tightly constrained: copies of
54 B (the three subentries, identical in every entry), 6 B
(`81 81 30 7f 16 04`), 19 B (DGST header), all at plain distance 137,
interleaved with literals (tag bytes, name, DGST) that live in the
literal section. No bit grammar in the families tried (byte-pair
(dist,len)/(len,dist), u16LE pairs, LEB128 varints, nibble quads,
flag-bit LZSS with fixed fields, bit-shift equivalence of whole
sections) reproduces the known op lists of all sampled sections at
once.

Evidence that would decide it, in order of expected value:
(1) a third bundle whose MANB entries are the same structure at a
different bit phase (Pro 2/Pro 3 phases are already two samples; the
Gen 3 6F21 asset or another Pro 3 build would add independent phases);
(2) a plain span where a copy's distance is large AND its content is
distinctive (not zeros, not periodic DER) with the token section
isolated — the rkof string cluster is this, but its block boundaries
are not yet pinned (needs the flush rule or a denser anchor set);
(3) any Apple-side documentation of the format (the `sbd` name and
the CTAB header field `08 00 00 00` are the only format identifiers
found; header field 2, 0x3558/0x352B, is still unexplained).

Cold-restart state: `decomp/cwork/pg/STATE-PG-PF1.md` (updated with
this run's findings); all measurements above are reproducible from
the carved files with the offsets given.

## 4. B2P numeric command ids — UNKNOWN (deliverable d)

No `B2P_CMD_*` strings occur in any literal byte of CTAB, BAPP, STFW
or the bud rkof/rkos (fresh scans this run). The Gen 3 command names
from prior work were not re-proven for Pro 3 by PF, and the packed
regions that could contain them are exactly the undecoded ones. Per
the task bound: ids stay UNKNOWN, none invented.

## 5. PE A1 retest — CLHE crashlog container: NO MATCH (deliverable e)

Fresh byte scans this run of CTAB, BAPP and STFW (and, via the tool's
`scan`, any file): `CLHE`, `Cstr`, `Cver`, `Cmbx`, `Crg8`, `CrgA` are
absent from every literal byte. Bound, stated exactly: this covers
the literal regions only; a FourCC wholly inside a token-covered span
of CTAB cannot be excluded until the unpack exists. BAPP/STFW are
not packed (PF §1), so for them the absence is unqualified. This is
consistent with PE §3 item A1's bud-side result; A1 stays a no-match
on all currently readable payload.

## 6. sbd thresholds (deliverable c)

Blocked on the same grammar: the sbd1 *payload form* inside CTAB is
packed with this same packing (the bud sbd1 segment's DGST verifies,
§1.2, but the segment's own DSP image format — header
`a5 00 00 14`, zero-padded head — is a second, separate encoding that
PF already showed is not float-scannable). SPEC-sbd-thresholds.md
records the state, the names/roles as PA stated them, and the caps.
No threshold values are quoted: none were found, and quoting the
float-scan artefacts would be invention (PF §b showed why).

Token-savers: rtk 9 calls, ctx 0 calls
