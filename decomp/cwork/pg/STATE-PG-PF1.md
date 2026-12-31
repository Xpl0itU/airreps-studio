# STATE-PG-PF1 — CTAB/sbd dedup-packing decoder (Task PG item 1)

Status: RECON phase done, token grammar NOT yet cracked. Cold-restartable.

## Ground established (proven, this run)
- Plain reference: carved 13_FTAB.bin (bud, 8,413,184 B) + ftab_Pro3_9B47/*.bin segments.
  FTAB header 0x20 B; pseudo-entry at 0x20 ('rkos'+'ftab'+count); real entries at 0x30,
  16 B each: tag, off u32le, len u32le, zero u32. rkos off 0x280 len 0x20C20 etc.
- CTAB (6,530,464 B, sha256 c5971760…2e992fe): 16 B outer header, then packed stream =
  plain bundle bytes from plain offset 1, literals byte-exact, deletions of previously
  seen substrings, token blobs interleaved (CT-only insertions in an alignment).
- Table entries in packed form: tag (leading char deletable), off/len as minimal LE
  (trailing zeros deletable, but not always deleted — encoder choice), zero field deleted.
- CTAB tail IM4M at 6,527,594 (magic from +2). FTAB's 10 DGSTs (SHA-384, verified vs bud
  segments this run: acib/aopf/bver/lpda/phyb/rkof/rtpf/sbd1 all MATCH) — 9 of 10 DGST
  byte strings found LITERALLY in CT tail at 0x639ba9..0x639dc4, period ~0x45:
  aopf 0x639ba9, bver 0x639bee, lpda 0x639c33, phyb 0x639c79, rkof 0x639cbe,
  rkos 0x639cfd, rtpf 0x639d40, sbd1 0x639d85, sbd2 0x639dc4.
  acib DGST found with first 5 B (8c 20 08 6f 18) deleted, rest literal from d1 a8…
  => CTAB IM4M DGSTs == FTAB IM4M DGSTs (for these 10) => case segments for the 10
  IM4M components are byte-identical to bud segments IF CTAB DGSTs are over its own
  segments (to confirm on full unpack).
- Pro2 CTAB header blob vs Pro3: identical except bytes `fa 36 36 ff` vs `fa 37 37 ff`
  (blob: ff ff 10 00 fa XX XX ff 01 3f 07 ff 07 7e 07 7e 07 7f 07 7f 20, 23 B,
  at stream offset 9). Header-span deletions: P3 zeros 2+1+9, P2 zeros 1+1+6.

## Token-blob samples (CT stream offsets, Pro3)
- header blob (above): covers plain 0x08..~0x84 (table head + entries to sbd1 off).
- sbd1 blob at stream ~0x7B: ff ff 00 00 then pairs (07,6f)(06,6f)(07,7f)(07,7f)
  (03,7f)(07,7f)(07,78)(03,78); span = sbd1 len..ls00 tag (zero-heavy deletions).
- ls blob: ff ff 00 00 (07,78)x5 (03,7c)x2 (07,78); span = ls02..ls10 entries.
- string-cluster blobs (rkof plain anchor 0x24F3A0 area, CT 0x4DB340):
  blob1 19 B `7f fe 84 04 80 fd 01 7e ff 7f fb fc 80 f7 ef ff ff b7 0b`;
  blob2 33 B front `ff fd 44 f2 f7 f7 c0 c1 ed ff 0f ff ff c2 ff c0 80 f0 60` +
  u16 tail 11,317,12,9,32,267,530;
  blob3 front 21 B `ff ef 2d be 0f ff 0f 83 fb c3 ff ff 7f 82 02 40 0f fe 07 c1 01` +
  u16 tail 11,18,933,12,956,20,107,34,10.
  (len,dist) reading of tails is plausible in places ((18,933),(12,956),(20,107),
  (34,10) if blob3's leading 11 is a header/count) but NOT confirmed.
- MANB component entries: plain period 137 B (names at FT tail 0xe6,0x16f,0x1f8,…),
  CT period ~69 B. Inter-DGST gaps (~21 B) encode EKEY/EPRO/ESEC subentries (27 B
  each, repeated) + next entry header + name. Gap bytes look like bit-shifted
  variants of one another (ff-run ~40 bits in each) — bit-level token packing
  suspected; simple shift equivalence NOT confirmed (best 131/168 bits).

## Next step (named)
Align each CT MANB entry against its known plain entry (difflib, entry-bounded)
to get 10 exact blob->deletion samples with known distances (subentry repeats at
27/54, entry repeat at 137). Infer grammar from those; then validate on
header/table span; then implement Rust decoder in decomp/tools/, self-verify:
segment map (SPEC-case-system §1.4) + SHA-384 vs IM4M DGSTs (own SHA-384 impl,
test vectors = FTAB's 8 verified DGSTs + openssl cross-check).

## Deliverables status
(a) decoder tool: not started. (b) full unpack table: blocked on grammar.
(c) sbd thresholds: blocked (needs sbd1 decode; note bud sbd1.bin is the PLAIN
bud segment — its own encoding is the DSP image format, separate question).
(d) B2P ids: not looked yet. (e) CLHE retest: literal regions only so far —
CLHE/Cstr/Cver/Cmbx/Crg8 absent in CT literal text (consistent with PF §2.2).

## Update 2027-01-01 (worker run 1, final)
- RESULTS-PG-PF1.md written: verdict = token grammar NOT cracked, unpack NOT
  delivered; minimized blocker = the 13-byte MANB token section
  `e7 07 00 00 80 07 1e ff ff ff ff ff ff` (phyb->rkof) with known plain block.
- Key new findings (all in RESULTS §2): block structure [token section]
  [literal section] with bundle-dependent split points (P2 vs P3 chunks);
  token sections bit-packed with identical cores across bundles; MANB unary
  1-run lengths 43,42,41,48,47,46,45,44 per transition (= 48-((idx+3) mod 8),
  acib idx 0) — strongest grammar clue; table token pairs (len,src?) with
  src bytes 0x6f-0x7f pointing at zero-rich plain offsets; cluster blobs =
  bit-front + u16LE tail (blob3 pairs (18,933)(12,956)(20,107)(34,10) if
  leading 11 is a header word).
- Tool built: decomp/tools/ctab-tool (Rust, std-only, no unsafe):
  selftest PASS (SHA-384 FIPS + hashlib cross-check; K[38] typo found via
  prime-cube-root recomputation and fixed), verify = 10/10 DGST MATCH
  (upgrades PF 8/10: rkos via real entry, sbd2 = SHA384("")), scan = CLHE
  family absent. Build: cargo build --release --offline in that dir.
- (d) B2P numeric ids: UNKNOWN (no B2P_CMD strings in any literal byte).
- (e) PE A1: NO MATCH in literal bytes of CTAB/BAPP/STFW (bounded: CTAB
  token-covered spans cannot be excluded pre-unpack).
- (c) SPEC-sbd-thresholds.md: blocked note, no values (none found).
- Successor's next step: attack the 13-byte MANB section with the op list
  in RESULTS §3 (copies 54/6/19 at dist 137 + the mod-8 run law), or get a
  third bundle phase sample (Gen 3 6F21 / another build).
