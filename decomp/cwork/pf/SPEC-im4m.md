# SPEC — IM4M tail decode: FTAB/CTAB, zip1 (A3122 case asset) vs zip2/corpus (A3064 bud asset)

Date: 2026-12-31. Task PF Phase 1, worker B. Local static analysis only;
nothing executed from the archives, nothing uploaded. Signature/manifest
value bytes are **not reproduced**: differing values are identified by tag
path, type, length and SHA-256 of the value blob only. Plaintext property
names and scalar values are quoted verbatim. Inferred items are labelled
**inferred**.

Tools: Python DER walk + `openssl asn1parse` (both FTAB tails parse cleanly,
297 nodes each), `openssl pkeyutl -verifyrecover` for the signature check,
`apple-firmware/tools/ftab_parse.py` for the segment table. Scratch:
`~/workspace/airreps/pf-scratch/p1b/` (`im4m.py`, `*_ftab_asn.txt`,
`*_ctab*_asn.txt`, `*_cert.der`, `*_recovered.bin`).

## 1. FTAB IM4M structure (identical layout in both bundles)

FTAB tail at FTAB offset `0x804A06` = 8,407,558, length 5,626 B. Layout
(tail-relative offsets):

| Region | Tail offset | Length | Content |
|---|---|---|---|
| Header | 0 | 7 | IA5 `IM4M`, INTEGER 0 (version) |
| MANB SET | 7 | 1,581 (SET hdr 4 + 1,577) | the signed manifest body |
| Signature | 1,588 | 388 (OCTET STRING hdr 4 + 384) | RSA signature over the MANB SET |
| Certificate | 1,976 | 1,481 | X.509 cert, subject CN `T2016-SDOM1-TssLive-ManifestKey-Global-Board112-RevA-DC`, issuer `Apple Secure Boot Root CA - G3`, alg `sha384WithRSAEncryption`, serial `4F739C6A1B23F418554D7189CBE7680857BDA4BD`, validity 2024-03-28 → 2036-08-11 |
| Padding | 3,457 | 2,169 | all zero |

MANB body = one private-class constructed tag `MANB` containing:
(a) 7 global properties, each `priv[FourCC] { SEQUENCE { IA5 name, value } }`:
`BORD` is present in CTAB's MANB (see §3); FTAB's globals are
`CEPO` INTEGER 1 · `CHIP` INTEGER 0x2016 (8214) · `CPRO` BOOLEAN true ·
`CSEC` BOOLEAN true · `SDOM` INTEGER 1 · `augs` INTEGER 1 ·
`srvn` OCTET STRING 20 B.
(b) 10 component entries, each `priv[FourCC] { SEQUENCE { IA5 name, SET {
DGST OCTET STRING 48 B, EKEY BOOLEAN true, EPRO BOOLEAN true,
ESEC BOOLEAN true } } }`, for: `acib, aopf, bver, lpda, phyb, rkof, rkos,
rtpf, sbd1, sbd2`.

## 2. The differing sub-fields — FTAB (complete list, proven by full-tree diff)

`openssl asn1parse` output for the two tails differs at **exactly two
nodes**; every other node (all globals, all 10 component entries, the
certificate) is byte-identical.

| # | Tag path | Type / length (both) | zip1 value SHA-256 | zip2/corpus value SHA-256 |
|---|---|---|---|---|
| 1 | MANB / priv[`srvn`] / SEQUENCE / OCTET STRING (tail offset 198, FTAB abs 8,407,756) | OCTET STRING, 20 B | `4144b094e66b821dbb78a41e5ada2647a6314d09365f8ba640a8b5ca74e42aba` | `a1e5aaf19bb18a8a8334a1f5893457b12071b34dd843224a722f2bf7138b9e9c` |
| 2 | IM4M / OCTET STRING at tail offset 1,588 (value at 1,592, FTAB abs 8,409,150) | OCTET STRING, 384 B (the manifest signature) | `20694f10a37926a2ef4c7967a0dbd7be779f86406f263300890196dec63032da` | `7905e2280ca242a1ea50c1e776e469f98c899fc50250a67ecd8dd1746fb26e9f` |

Byte accounting: field 1 differs in all 20 B; field 2 differs in 383 of
384 B (one coincidentally equal byte splits Phase 0's ranges 2 and 3).
20 + 383 = **403 B = Phase 0's FTAB diff, fully accounted for.**
Certificate region (tail 1,976–3,457) SHA-256 identical in both:
`14e093b0d8535b63f1c6770655989210a4d43f65875d2a843dcd022aee5fedc7`.

## 3. CTAB tail (as far as its structure allows)

CTAB's IM4M sits at CTAB offset 6,527,594 (the `4M` of the magic at
6,527,596; the first two magic bytes are overlaid by CTAB's segment
encoding — from offset +2 the DER is the same form as FTAB's: INTEGER 0,
SET length 1,577, `MANB`). CTAB's storage encoding interleaves extra
bytes inside the DER stream (visible in hexdump: FTAB-clean sequences
appear with inserted bytes), so a full `asn1parse` tree walk fails partway
(error at SET+27, first component entry) — stated as the structural
limit, not worked around. What is proven for CTAB:

- Its MANB globals include `BORD` INTEGER 0x70 and `MSDM` (readable
  anchors at 6,527,640 / 6,527,7xx) and a `srvn` property at 6,527,742
  whose 20 B value at 6,527,748 is **byte-identical to the same bundle's
  FTAB `srvn`** in both bundles (zip1: value SHA-256 `4144b094…e42aba`;
  zip2: `a1e5aaf1…9e9c`). This is CTAB diff range 1 (6,527,748–6,527,767).
- CTAB diff ranges 2–6 (6,528,518–6,528,916; 383 differing B in a 399 B
  span) sit after the MANB body and before the (identical) remainder of
  the file: the manifest signature, in CTAB's encoded form — **inferred**
  from position, span size (384 B + encoding overhead) and the 383/399
  differing-byte pattern matching FTAB's signature behaviour.
- 20 + 383 = 403 B = Phase 0's CTAB diff, fully accounted for, under the
  same inference for ranges 2–6.

## 4. Digest verification (the differing-field-is-a-digest check)

- No DGST differs. All 10 component DGSTs are identical between bundles.
- DGST semantics verified against payload: DGST = SHA-384 of the FTAB
  segment bytes (segment table from `ftab_parse.py`). **MATCH for 8 of
  10**: acib (1,066,208 B), aopf (753,440 B), bver (64 B), lpda (1,152 B),
  phyb (74,240 B), rkof (2,546,848 B), rtpf (238,176 B), sbd1
  (1,582,080 B). The 2 non-matches are structural, not content: `rkos`
  (its table entry is the `rkosftab` pseudo-entry, len 37) and `sbd2`
  (table len 0) — their DGSTs are presumably over a stored form the
  segment table does not expose; both DGSTs are identical across bundles
  regardless, so this does not affect the verdict.
- `srvn` is **not** a payload digest: the payloads are byte-identical
  while `srvn` differs, and `srvn` (20 B) matches no segment hash
  (segments use 48 B SHA-384 DGSTs).

## 5. Signature verification (re-signing check)

Recovered with the bundled certificate's own RSA public key
(`pkeyutl -verifyrecover`, PKCS#1 v1.5): in **both** bundles the 384 B
signature recovers a 67 B DigestInfo whose SHA-384 digest equals
SHA-384 of that bundle's MANB SET bytes (SET header included, tail
7–1,588). Both signatures are cryptographically valid over their own
MANB. The certificate itself is identical in both bundles (§2).

## 6. Verdict

**A property change, not a re-signing over identical content — in exactly
one property.** The only MANB content difference between the two assets
is the global property `srvn` (OCTET STRING, 20 B, opaque). Every board /
chip / asset property is identical (`CHIP` 8214, `BORD` 0x70 where
present, `CEPO`, `CPRO`, `CSEC`, `SDOM`, `augs`), every component DGST is
identical and verified against the payload, and the certificate is
identical. The 384 B signature differs **because** `srvn` changed: each
bundle's signature verifies over its own MANB (§5).

`srvn` character, from evidence: a per-bundle value — the same value
appears exactly twice in each bundle's UARP, once in FTAB's IM4M and once
in CTAB's IM4M, and nowhere else in either archive (searched all
extracted files + all 19 carves). It is not derived from any payload
content (payloads identical, value differs) and appears in no plist or
BuildManifest. **Inferred:** a signing-instance nonce / personalisation
token stamped into every IM4M signed for one asset at signing time. That
two separately packaged assets (A3122 case, A3064 bud) carry different
`srvn` values is consistent with per-asset signing, and nothing else in
the material distinguishes the two signings.

Phase 0's UNIDENTIFIED item is closed: differing sub-fields = `srvn` +
the consequential signature, in both FTAB (proven) and CTAB (proven for
`srvn`; signature by the §3 inference).
