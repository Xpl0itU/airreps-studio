# RESULTS-EXTENDED-JV4 — Task JV4 Phase 5: artefact B (extended variant of v7) + acceptance

Branch jv4, worktree ~/workspace/airreps/jv4-wt. Emulator only;
nothing flashed to hardware; nothing published to main. B does
NOT enter manifest.json (both manifest copies byte-identical to
Phase 4's, sha256 258f3e6ce5a3c2c9f32d69623b02256f50bf36abc7b46896d391ab093ef8840c);
artefact A's package byte-untouched (sha256
ceb2786692f056dfa6b84ff805bac95475301c494d770c692ce9770e2652c471);
ledger.json untouched.

## Package B

**V310.1.865.10.CUSTOM.v7, extended variant** —
`decomp/cwork/jv4/extended/V310.1.865.10_custom_fota_v7-extended.bin`,
**sha256 7cc5594498354df92c0d055a4e81f7c6ae018384cf5f850e81998b36529f8429,
1,621,504 bytes** (same package size as A; raw image 2,715,648 →
2,715,780 B). B = A + the Tier-2 record 0x082a13e4 at cave
0x08367000 via the extended segment: placed total **171**
(116 in-span + 55 relocated; A: 170).

## Build

Wrapper `extended/ext_build.py` (OA tier2-probe pattern,
generalised): build_segment.py main() with exactly one
in-process change, MODELS["865"]["seg_len"] += 132;
build_segment.py's committed behaviour not edited. Inputs:
--oa-rescue decomp/tools/jv4/oa-rescue-jv4-ext.json (55 rows),
--rust-allowlist decomp/tools/jv4/inspan-allowlist.json,
--jv4-recipes recipes-ext.json (see the finding).

**Finding + named fallback (Phase 3b precedent).** With the
chartered recipes-final.json verbatim, the Tier-2 record is
REFUSED: its snapshot6 rs `o3` layout needs **140 B > cave
132 B** at 0x08367000 (report-o3-attempt.json). The Tier-2
charter fixes the extension at 132 B (mover 0x19D000 →
0x19D084), so the record is pinned to standing in
`extended/recipes-ext.json` (byte-copy of
decomp/tools/jv4/recipes-final.json with only
0x082a13e4's rs recipe changed o3 → standing, note recorded
in the entry's rs_ext_fallback field — the same mechanism as
Phase 3b's four cave pins). Standing is the layout OA's
Tier-2 probe validated at this exact cave: 132 B
(.text 120 @ 0x8367000 + .rodata 12 @ 0x8367078), relocated
gate exact-hold (30/0, blocks 8/8, C-semantic) + fn_diff
91 comparable IDENTICAL. The tools/ copy of recipes-final.json
is untouched.

Extended segment: **sha256
28310fdbab68af1e03dbe43c9a882a3fee10e2a519be9f05f3a6c92d803166a1,
1,691,780 B = 0x19D000 + 132**; build exit 0; oa-rescue
**55 placed / 0 refused**; in-span 116 placed (same as A).

Pack (`extended/pack_ext.py`, OA pattern applied to A):
extended segment inserted into A's raw image at the CM4 raw
slot; extended bounds (0, 0xa8000, 0x245084, 0x265084,
0x297084); TLV 0x0012 rewritten in the header copy — CM4
{src 0xa9000, len 0x19D000 → **0x19D084**, dst 0x1ca000},
NVDM src 0x246000 → 0x246084, ROFS src 0x266000 → 0x266084,
dstAddresses unchanged (pack-leg.json).

## Acceptance (all on B's shipped bytes, this run; extended/acceptance.py + acceptance.json)

- **Presence: PASS.** Packaged CM4 segment sha256 =
  28310fdbab68af1e03dbe43c9a882a3fee10e2a519be9f05f3a6c92d803166a1,
  byte-identical to the extended segment built above;
  CM4 length 1,691,780 B.
- **Pack round-trip: PASS.** unpack(B, extended bounds) ==
  raw, exact (also asserted inside pack_ext.py through
  fota_pack's header/mover SHA checks).
- **Confinement under the extended bounds: PASS.** Build
  report: 22,432 diff bytes vs stock, 244 declared regions,
  **0 outside**. Independent re-derivation over the common
  length: 22,304 B / 1,015 ranges vs stock CM4, **0 bytes /
  0 ranges outside** the declared change set; the 132 B
  extension tail beyond the standing segment end is the
  Tier-2 block (131 of 132 bytes differ from 0xFF fill; 1 B
  coincides). B vs A CM4 over the common length: exactly
  **4 B in 1 range** — the B.W thunk at segment offset
  0xd73e4 (record entry 0x082a13e4) — plus the extension
  region; nothing else.
- **Boot trace of the packaged image: PASS, identical in
  full to A.** Independent trace (emulator cli.ts via
  vite-node on B's .bin, extended/boot-ext.json +
  boot-compare.json): **24,002,696 instructions /
  50,000,000 cycles / reason budget / PC 0x4000920 /
  SP 0x14241180 / IPSR 5**, sole fault = stock's own
  BusFault (exc 5, read 0x1c20b608 at PC 0x081e50d2) at
  cycle **6,938,003**, DSP mailbox writes 0 — every field
  equal to A's profile (delta 0 insns / 0 cycles; the
  Tier-2 record is not a boot-path record, as chartered;
  no revert attribution was needed because there is no
  delta). This packaged-image boot is also the emulator
  smoke-flash leg.
- **Full bindiff vs stock .10 (NS method, extended bounds;
  0 unattributed bytes).** Header [0, 0x1000): 141 B /
  7 ranges — A's 138 B / 4 ranges (header SHA-256 32 B @0x0,
  payload-length 1 B @0x10b, version TLV 9 B @0x121, segment
  SHA-256s 96 B @0x18e) plus **3 B in 3 ranges @0x146,
  0x14e, 0x15a, classified explicitly as the TLV 0x0012
  mover-table rewrite** (CM4 length low byte and the NVDM /
  ROFS srcOffset low bytes). DSP0: 0 diff bytes (sha
  3fcca1fd… both sides; segment byte-identical to A's).
  CM4: 22,304 B / 1,015 ranges over the common length,
  0 outside the merged change set; by covering class —
  source-rust 13,098 B, module-c-source 7,899 B,
  source-nr-divergent 702 B, seam-ranges inside the merged
  change set 309 B, source-oa-thunk 215 B (A's 211 + the
  Tier-2 thunk 4 B), source-native 32 B, source-hook 31 B,
  source-data 11 B, source-pointer 7 B; plus the 132 B
  extension region, classified as the Tier-2 block.
  NVDM: 1,283 B / 100 ranges, segment byte-identical to
  A's; 320 records per side; payload-changed records
  exactly {3901, F202, F203, FC06}, FC06 =
  "V310.1.865.10.CUSTOM.v7". ROFS: sha
  f4cca883c08e1e9a98e8a4f4a2039652d93a1a2c03e9d36257988a601cf596e7
  (byte-identical to A's segment); 193,821 B / 2,074 ranges
  vs stock, all inside file spans; 34 files: 26 byte-equal
  to ULTRA v1.7.0, 7 stock-identical, 1 ours.
- **Install-over: PASS both** (extended/install-over-ext.test.ts,
  vitest: flashTwsFota + RaceClient + VirtualTbDevice, FC06
  read-back): stock .10 → B PASS (23.96 s) and v5 → B PASS
  (23.83 s); 2/2 tests; both read back firmwareVersion
  "V310.1.865.10.CUSTOM.v7", stages included ready-to-commit
  and complete (install-over.log).
- **MagicPairing harness on B: PASS 93/93, run standalone
  against B's own build.** The harness entry exists
  standalone (scripts/magicpairing/unicorn_harness.py, the
  builder's run_harness target): run this run against B's
  segment build's module.bin + mp-module/module.elf with the
  builder's exact flags — exit 0, "RESULT: all checks
  passed", 93 [PASS] lines (extended/mp-harness.log).
  Byte-identity precondition also holds: B vs A CM4 diff is
  only the Tier-2 thunk + extension, so the MagicPairing
  module bytes in B are byte-identical to A's.

No acceptance leg was skipped or substituted.

**Named residual (inherited from OA, unchanged):** the
on-device FOTA mover's behaviour with a CM4 mover length
above 0x19D000 is proven by no artefact; emulator viability
is not device validity, and any flash decision stays the
maintainer's separate call.
