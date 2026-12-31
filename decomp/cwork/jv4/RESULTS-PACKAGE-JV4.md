# RESULTS-PACKAGE-JV4 — Task JV4 Phase 4: artefact A package + acceptance

Branch jv4, worktree ~/workspace/airreps/jv4-wt. Emulator only;
nothing flashed to hardware; nothing published to main.

## Package

**V310.1.865.10.CUSTOM.v7** —
`public/firmware/custom/V310.1.865.10_custom_fota.bin`,
**sha256 ceb2786692f056dfa6b84ff805bac95475301c494d770c692ce9770e2652c471,
1,621,504 bytes.**

Build inputs (final, all under decomp/tools/jv4/ so the witness
generation extraction carries them): inspan-allowlist.json,
oa-rescue-jv4.json (54 rows), recipes-final.json (byte-identical
copy of decomp/cwork/jv4/recipes-final.json, sha256
91a3d9971d6d91e91073062a96efeace6504ff62481b67aef70f017debc29f6d).
scripts/build_custom_firmware.py's run_segment_build passes
--oa-rescue oa-rescue-jv4.json and --jv4-recipes
recipes-final.json in the 865 rust-ports branch. A direct
build_segment run with those inputs first reproduced the Phase 3d
joint segment exactly: **sha256
815cd3b5b921d645c70d3e0e6cd1e65bd0a302f478e3cc993e786cbb4c9ac348,
confinement PASS (22,300 B inside / 0 outside)** — before any
packaging.

Builder work in the same commit: the .CUSTOM.v7 boot-acceptance
branch pins the Phase 3d profile (end PC 0x4000920, +101
instructions / −1 cycle vs stock; attribution recorded in the
adjacent comment: ring-buffer trio +91, new-19 +10, 0x0828be94 0),
and the CHANGES Rust items were rewritten with JV4's measured
numbers (170 placed = 116 in-span + 54 relocated; 14,476 placed
Rust bytes = 10,820 in-span spans + 3,440 cave + 216 thunk; the NR
fix as the one deliberate divergence; MagicPairing as the Rust
module; recipe effect over the final placed 170 from Phase 3a's
per-record data — 169 measured, the unmeasured placed record
0x082eb4f2 excluded and shipping standing: Rust 3,902,701 →
2,887,769 executed insns, −26.0%, 0.01876 s → 0.01388 s; C twins
12,506,549 → 7,616,912, −39.1%, 0.06013 s → 0.03662 s; 208 MHz,
CPI 1.0). No JV3 v6 numbers remain in the v7 CHANGES text.

## Acceptance (all on the shipped package bytes, this run)

- **Presence: PASS.** Packaged CM4 segment sha256 =
  815cd3b5b921d645c70d3e0e6cd1e65bd0a302f478e3cc993e786cbb4c9ac348,
  byte-identical to the Phase 3d joint segment (builder audit
  segmentSha256Recomputed + the bindiff leg's fresh unpack).
- **Confinement: PASS.** Builder audit: 22,300 CM4 diff bytes vs
  stock in 1,014 ranges, **0 ranges / 0 bytes outside** the
  declared change set (241 regions); round-trip exact; header
  SHA-256 valid.
- **Boot: PASS, two runs.** Builder audit on the packaged image:
  24,002,696 instructions / 50,000,000 cycles / PC 0x4000920 /
  reason budget vs stock 24,002,595 / 50,000,001 / 0x4000920 —
  the pinned +101 / −1 explained delta. Independent boot trace
  (emulator cli.ts via vite-node on the packaged .bin, this run,
  package/boot-independent.json): identical profile —
  24,002,696 insns, 50,000,000 cycles, PC 0x4000920, sole fault
  = stock's own BusFault (exc 5, read 0x1c20b608 at PC
  0x081e50d2) at cycle 6,938,003 (stock: 6,938,006).
- **Emulator smoke flash: PASS.** The builder's boot audit above
  ran on the packaged image; the NX cli flash rig
  (flashTwsFota + RaceClient + VirtualTbDevice) is the
  install-over leg below — no new rigging built.
- **Full bindiff vs stock .10 (NS method, fresh unpack of both
  packages; package/bindiff.py + bindiff.json): 0 unattributed
  bytes.** Header [0, 0x1000): 138 B / 4 ranges (header SHA-256
  32 B @0x0, payload-length 1 B @0x10b, version TLV 9 B @0x121,
  segment SHA-256s 96 B @0x18e). DSP0: 0 diff bytes (sha
  3fcca1fd… both sides). CM4: 22,300 B / 1,014 ranges, 0 outside
  the merged change set; by covering class — source-rust 13,098 B,
  module-c-source 7,899 B, source-nr-divergent 702 B,
  seam-ranges inside the merged change set 309 B, source-oa-thunk
  211 B, source-native 32 B, source-hook 31 B, source-data 11 B,
  source-pointer 7 B. NVDM: 1,283 B / 100 ranges; 320 records per
  side; payload-changed records exactly {3901, F202, F203, FC06},
  FC06 = "V310.1.865.10.CUSTOM.v7" (the rest is the tag-growth
  layout knock-on, as in NS's v5 audit). ROFS: sha
  f4cca883c08e1e9a98e8a4f4a2039652d93a1a2c03e9d36257988a601cf596e7;
  193,821 B / 2,074 ranges, all inside file spans; 34 files
  classified three-way: 26 byte-equal to ULTRA v1.7.0 (adopted),
  7 byte-identical to stock, 1 ours (Slide_Up).
- **Install-over: PASS both.** NX S1/S2 method
  (package/install-over.test.ts, vitest: flashTwsFota +
  RaceClient + VirtualTbDevice, FC06 read-back after commit):
  stock .10 → A PASS (23.9 s) and v5 → A PASS (23.8 s); both
  read back firmwareVersion "V310.1.865.10.CUSTOM.v7"; stages
  included ready-to-commit and complete. 2/2 tests passed.
- **MagicPairing in-package harness: PASS 93/93** (builder audit
  mpHarnessChecks 93, mpHarnessPass true).
- Placement reconciliation (builder audit): rustPorts placed
  114 spans / 10,820 B + 2 contained alternates (= 116 in-span),
  refused 549 by name; oaRescue placed 54 / 3,440 B, refused 0.
  Total placed 170.

No acceptance leg was skipped or substituted.

## Manifest + pin

Manifest merged to publication form (JV3's 59374d2bd pattern):
main's three-model manifest with the S865 entry replaced by the
v7 entry (package sha ceb27866… above); S705 v3 / S605 v2 entries
verified byte-identical to the base manifest and their packages
byte-untouched (S705 sha b63d2eb8438a07993020d9ae7c00b0379d8ce7de26c65e9c0ce0d59165c9038f,
S605 sha 0f19df7b5b0efccae70d633336f81c73e2666f7438f656c4c135919ea2ab626e);
every manifest packageSha256 re-verified against the package
files on disk. Both copies — public/firmware/custom/manifest.json
and src/lib/custom-manifest.json — written identical (cmp clean).

Follow-up commit pins GENERATION_TREES["865"] to the
candidate-landing commit (the commit carrying this file, the
package and the merged manifest); the pin commit's own hash is
recorded in STATE.md's Phase log, since a commit cannot name
itself.
