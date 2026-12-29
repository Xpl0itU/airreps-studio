# RESULTS-NS — Full audit of the shipped .CUSTOM v5 (Task NS)

Audit only. No source, package or ledger standing was changed by this task.
Artefact: `V310.1.865.10.CUSTOM.v5`, sha256
`2bf34988bfe18fe7eb3493b12a6f743690f71e137e62f1e88da06ed856df46ee`, 1,618,432 B
(re-derived fresh in all three shards). Generation tree: JV2 commit
`743bb2bd00ddf6de4e82c37adcdae032aed93e55` — every source/config question about
the shipped bytes was audited against the generation tree, not main. (NK
reverted 0x08210a60's Rust source on main after the build; the generation tree
holds the shipped source — WS2 verified generation file sha256
`4cfe33301497…` == JV2's recorded rs_sha256 == current main file. Auditing the
shipped bytes against the generation is correct, not a discrepancy.)

Shard artefacts (branches ns-ws1 `415d333e1`, ns-ws2 `6ee1e989b`, ns-ws3
`4883af95e`, under `decomp/cwork/ns/`): ns-ws1.md + ns-ws1-bindiff.json;
ns-ws2.md + ns-ws2-rust-table.csv (150 rows) + fresh-run JSON twins;
ns-ws3.md + ns-ws3-audit.csv/.json + disasm backing files.

Landed on origin/main by Task NS-LAND (2026-12-29) together with the shard artefacts under `decomp/cwork/ns/`.

## 1. Attribution verdict — v5 vs stock .10 (Workstream 1)

**Unattributed bytes: 0.** Every differing byte in every segment is attributed
to a named cause, re-derived this run from freshly unpacked packages (header
SHA valid on all four packages; stock .10 `47e72be0…`, v4 `427ff193…`, ULTRA
.10 = corpus v1.7.0 `a8507484…`).

- **DSP0: 0 diff bytes** — byte-identical to stock by direct comparison
  (sha `3fcca1fd…` both sides).
- **CM4: 20,766 B in 806 ranges** — JV2's claim confirmed exactly.
  Placed Rust spans (149 change-set regions): 12,754 B. C change-set
  (17 regions): 8,012 B — MagicPairing module @0x822f300 7,931 B;
  source-native 32 B; source-hook 27 B; source-pointer 7 B; source-data 11 B.
  The 150th placed record, 0x08294ecc, is the contained alternate: no span,
  no diff bytes, by construction.
- **NVDM: 1,283 B in 100 ranges** — JV2's claim confirmed exactly.
  Payload-changed records are exactly **{3901, F202, F203, FC06}** (320
  records/side parsed, checksums verified), 13 B direct diff each = 52 B.
  The remaining 1,231 B are fully explained layout knock-on, not content:
  FC06 grew 45→55 B (tag `.CC`→`.CUSTOM.v5`), shifting 9 payload-identical
  sector-0 records by +10 B (1,154 B positional diff incl. header/checksum
  rewrites) and relocating payload-identical E1E0 (44 B) to sector 0xD
  (77 B positional). Slack diff 0 B.
- **ROFS: 193,821 B in 2,074 ranges, 0 B outside a file span.** Shipped ROFS
  parses to 34 entries: 26 byte-equal to ULTRA v1.7.0 (adopted), 7
  byte-identical to stock, 1 added (YFY_NT_Slide_Up.mp3, ours; ULTRA's
  Slide_Up differs). 63,324 content diff B are pure relocation knock-on
  inside stock-identical files; 130,319 B sit inside adopted/added spans.
- **Header [0, 0x1000): 138 B in 4 ranges, all attributed** — header SHA-256
  32 B; payload-length byte @0x10b 1 B; version TLV text 9 B; segment
  SHA-256s 96 B (DSP0's hash @0x16e is identical to stock's).

Cross-checks: **v5 vs v4** — DSP0 and ROFS sha-identical; CM4 delta is
exactly 12,754 B / 653 ranges, 0 B outside the 149 placed Rust spans (the
v4→v5 delta IS the Rust set, independently confirming the attribution);
NVDM 2 B inside FC06 (tag byte + checksum). **v5 vs ULTRA v1.7.0** — DSP0
identical; CM4 diff 17,515 B (three-way: 3,350 B adopted where v5==ULTRA
only; sums back to the 20,766 B stock diff); ROFS adopted content 188,500 B.

## 2. The Rust parts (Workstream 2) — 150 placed records

- **Presence: 149/149 spans PASS, 0 FAIL.** Fresh ON build from the
  generation tree (`build_segment.py --baseline custom --rust-ports`,
  per-record configs 123×gcc13@-Os / 27×gcc13@-Oz, rustc 1.100.1) yields
  segment sha `d9d0707a7b60b870…`; the fresh-unpacked shipped CM4 is
  byte-identical to it over all 1,691,648 B; per-span slice comparison
  149/149 equal; JU `asbuilt_verify.py` fresh: 149 placed / 149 ok / 0 bad.
  Record 150, 0x08294ecc, is the contained alternate — no span, presence
  N/A by construction, as recorded.
- **Correctness: LZ differential tester IDENTICAL 150/150** (corpora a+b+c,
  one fresh batch, pinned IU daemon `70316643c6de35…`). Corpus (a)
  comparable counts match the recorded JV2 case counts for all 149 span
  records, 0 mismatches; total comparable 8,762 (incl. the alternate's 104);
  divergent 0; joint_fail 0; corpus (b) 0 divergent everywhere. Corpus (c)
  was testable for 1 record only (0x08267e78: 1 comparable / 0 divergent);
  the other 149 are absent from the harvest — LZ's known blind spot, stated
  per-row in the table.
- **Full-package legs, re-run fresh:** boot trace stock 24,002,595 insns /
  50,000,001 cycles vs v5 **24,002,669 / 50,000,002** — **+74 insns / +1
  cycle**, the recorded explained profile; the sole fault in both traces is
  stock's own BusFault (read 0x1c20b608 @ PC 0x081e50d2). ON-vs-OFF diff:
  **653 ranges / 12,754 B, 0 bytes outside** the merged union of the 149
  placed spans. MagicPairing harness: **93/93 checks pass**.

## 3. Rewritten + custom code audit (Workstream 3)

Population derived fresh from the shipped diff: all 806 CM4 diff ranges lie
inside the merged 166-entry change set (149 Rust spans = WS2; **17 non-Rust
entries = this shard**), plus the module's 41 ELF functions, the 4 NVDM
records and 2 NR-check records = **23 rows, all read, no remainder.**
(Two diff ranges straddle seams between adjacent Rust spans; covered under
merged-interval semantics, explicitly checked, not findings.)

**Verdicts: clean 2, divergence-with-coverage 21, FINDING 0.**

- Four native forms, fresh Capstone on shipped vs stock bytes:
  `volume_swipe_prompts` — only the up-mid prompt 0x32→0x2E plus an
  equivalent request build; `popup_is_enabled` — only the FB03-absent path
  (defaults ON, as recorded); `popup_mode_is_conditional` — only the absent
  path's cached byte; `apple_mode_gate` — stub `movs r0,#1; bx lr` with the
  stock body byte-identical as unreachable residue after +4.
- MagicPairing module @0x822f300 (8,064 B): sources read in full
  (magicpairing.c 1,038 lines, siv_crypto.c, trampoline.S, targets).
  Shipped-byte proof: NVKEY 0xFC20 ×3 in disassembly, "AMP1" magic, KDF
  strings present, MP_DIAGNOSTICS absent (no "MPD1", no 0xFC21). Shipped
  behaviour = the recorded set only (CID 0x0030 SIV sessions, F3, F5,
  P1–P6, D3 case sounds, (S) swipe memory). 8 hooks all land on the named
  ELF symbols; 3 pointers re-target the module's replacements; 1 data
  change `cc ultimate\0` → `AirPods Pro\0` @0x831788c.
- **NR check cleared:** 0x081fa540 (110 B) and rhos_event_handler
  0x081fab14 (672 B) are byte-identical to stock over their census spans —
  the approved role-adoption fix is **NOT** in v5, as recorded.
- NVDM semantics (fresh parse): 3901/F202/F203 = name `cc ultimate` →
  `AirPods Pro`; FC06 = version → `V310.1.865.10.CUSTOM.v5`, in lockstep
  with header TLV 0x0013. Other 316 records identical.
- ROFS provenance: all 28 adopted build-input files hash-match their
  provenance (0 mismatches); Slide_Up insertion hash-matches the generated
  manifest; the 2 prompt tables reproduce as build output re-run this run.
- **Builder audit** (`build_custom_firmware.py` @743bb2bd0): every
  transformation maps to an audited cause — CM4 whole-segment replacement
  (the 166-entry change set), NVDM 4-record rewrite + checksum recompute,
  ROFS adopted/generated/inserted contents, DSP0 untouched, pack
  (LZMA1+AES-CBC; header writes limited to payload size, TLV 0x0013, mover
  SHA-256s, header SHA-256; header otherwise stock's first 0x1000 B),
  manifest documentation-only. Negative checks: build report flags
  `did_apple_vendor=false`, `fast_pair=false` — the DID correction and
  Fast Pair are NOT in v5, and confinement leaves no room for them. No
  uncaused transformation.
- One prose observation, not a finding: a section comment in magicpairing.c
  describes the swipe read hook as firing on the read's "abort code" while
  the code tracks only on rc==0; the code matches the builder's CHANGES
  text. Comment wording only, no behavioural effect.

## 4. FINDINGS LIST

**F1 — minor, manifest bookkeeping, no byte impact (WS1).** The JV2 release
manifest states `rofsFiles: 35, rofsOurFiles: 3, rofsAdoptedFiles: 28`; the
shipped ROFS, parsed with the repo's own `rofs_build` parser, has **34
entries: 26 ULTRA-equal, 7 stock-identical, 1 added**. The manifest counts
do not reproduce from the shipped bytes. No shipped byte is wrong; the
release paperwork's ROFS arithmetic is. Reproduction: parse the shipped
package's ROFS with the repo parser and count entries by three-way
comparison vs stock .10 and ULTRA v1.7.0 (full table in ns-ws1-bindiff.json).

**No other findings.** No unattributed byte anywhere in the stock diff; no
placed Rust span missing, altered or gate-divergent; no behavioural
divergence in the shipped bytes without gate/feature coverage; no uncaused
builder transformation.

## 5. Declared coverage limits (not findings, not hidden)

- WS2 did **not** re-derive per-record block coverage: `fn_diff_test.py`
  emits no coverage figure, and recorded coverage is parseable from ledger
  proof text for only 37/150 records. The gate leg was reproduced on
  comparable counts + failures + verdict. Corpus (c) covered 1 of 150
  records (harvest blind spot, §2).
- WS2 did not re-run `build_custom_firmware.py --check --rust-ports` as a
  separate leg; its Rust substance (byte-identical reproduction of the
  shipped CM4 from generation sources) was proven directly by the fresh ON
  build + fresh package unpack.
- WS3 audited the 8,064 B MagicPairing module at full-source level plus
  shipped-disassembly spot proof (constants, magics, KDF strings, hook
  targets), not line-by-line disassembly equivalence of all 8,064 bytes.
- WS1's ULTRA comparison used v1.7.0 only (the recorded adoption version);
  corpus v1.4/v1.5/v1.6 were not cross-checked.
- All dynamic evidence is emulator/harness evidence. Nothing in this audit
  changes the standing residual: **v5 has never run on real hardware.**
