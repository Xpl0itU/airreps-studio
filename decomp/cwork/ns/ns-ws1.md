# NS-WS1 — bindiff with full attribution (audit only, nothing changed)

Run 2026-12-29, generation tree 743bb2bd0 (JV2), branch ns-ws1.
Method: all four packages unpacked fresh in this run with the repo's
`scripts/unpack_tb.py` (header SHA-256 valid on all four), segments
compared byte-by-byte in Python; attribution sources are the JV2
`on-report.json` change-set (166 regions) read from the generation
tree, the repo NVDM parser (`decomp/tools/nvdm_assemble.py`) and the
repo ROFS parser (`decomp/tools/rofs_build.py`). No JV2/NJ/NA number
is quoted without re-derivation; every number below was recomputed
from the shipped bytes in this run.

Package identities (fresh sha256):
- v5 `2bf34988…` 1,618,432 B, version `V310.1.865.10.CUSTOM.v5`
- stock .10 `47e72be0…`, version `V310.1.865.10.CC`
- v4 `427ff193…` (extracted from git at 743bb2bd0^), `.CUSTOM.v4`
- ULTRA .10 = corpus `V310.1.865.10_ultra_v170_fota.bin` `a8507484…`

## (a) v5 vs stock .10 — ZERO unattributed bytes

| segment | diff bytes | ranges | verdict |
|---|---|---|---|
| DSP0 | 0 | 0 | byte-identical (direct comparison; sha 3fcca1fd… both) |
| CM4 | 20,766 | 806 | fully attributed, see below |
| NVDM | 1,283 | 100 | fully attributed, see below |
| ROFS | 193,821 | 2,074 | fully attributed per-file, see below |
| header [0,0x1000) | 138 | 4 | fully attributed, see below |

JV2's claimed CM4 20,766 B and NVDM 1,283 B: CONFIRMED exactly
(re-derived: 20,766 B / 806 ranges; 1,283 B / 100 ranges).

CM4 attribution (flash base 0x81ca000; per-range mapping in
ns-ws1-bindiff.json `cm4_attribution.pieces`, 149 rust records named):
- placed Rust spans (149 `source-rust` change-set regions): 12,754 B
  — equals the JV2 ON-vs-OFF figure, re-derived independently here
  as the v4→v5 CM4 diff (below).
- C build change-set, 17 regions, 8,012 B total: module-c-source
  @0x822f300 7,931 B (MagicPairing module); source-native 4 regions
  32 B; source-hook 7 regions 27 B; source-pointer 3 regions 7 B;
  source-data @0x831788c 11 B. (Full per-region table in the JSON.)
- The 150th placed entry fn_08294ecc is JV2's contained alternate:
  no span of its own, contributes no diff bytes. Not a gap.
- Unattributed: 0 B.

NVDM attribution (segment offsets; record = group AB15):
- Payload-changed records are exactly {3901, F202, F203, FC06} —
  320 records parsed each side, checksums verified, no other payload
  differs. Direct in-record diff: 13 B each = 52 B (3901/F202/F203 =
  Bluetooth name value; FC06 = version tag, record grew 45→55 B,
  payload size field 0x0d→0x17).
- Remaining 1,231 B are layout knock-on from FC06's +10 B growth,
  NOT new content: 9 payload-identical records after FC06 in sector 0
  shift +10 B (E300 64, E301 46, E302 101, E306 64, E308 103,
  E30A 64, E30B 90, E1C1 326, E1C2 296 = 1,154 B of positional diff,
  each shifted record also rewriting its header position field and
  trailing checksum), and E1E0 (44 B, payload-identical) no longer
  fits sector 0 and is relocated to sector 0xD @0xd91f (77 B of
  positional diff across old+new spans).
- Slack/free-space diff bytes: 0. Unattributed: 0 B.

ROFS attribution (repo parser; v5 34 entries, stock 33):
- Entry-table region [0,2464): 178 diff B (one added entry +
  offset/size fields of relocated files).
- Content region: 193,643 diff B, 0 B outside a file span.
  Per-file content verdicts: 26 files byte-equal to ULTRA v1.7.0
  (adopted chimes/prompts, incl. en-US.bin/zh-TW.bin), 7 files
  byte-identical to stock (Double, Twc_Incoming_Call, Touch_Up,
  leakage-detection, ui.lz4, ui.nvr, vpConfig), 1 added file
  YFY_NT_Slide_Up.mp3 (2,640 B, ours; ULTRA v1.7.0 carries a
  different Slide_Up). 63,324 of the content diff bytes sit inside
  stock-identical files and are pure relocation knock-on (adopted
  files changed sizes, shifting later files); 130,319 B sit inside
  adopted/added file spans.

Header attribution (138 B): header SHA-256 [0x00,0x20) 32 B;
payload-length byte @0x10b 1 B; version TLV text [0x121,0x12a) 9 B;
segment SHA-256s [0x18e,0x1ee) 96 B = CM4+NVDM+ROFS hashes
(DSP0 hash @0x16e identical). Rest of header identical.

## (b) v5 vs v4 (range level)

- DSP0: 0 B. ROFS: 0 B (segments sha-identical).
- CM4: 12,754 B / 653 ranges, 0 B outside the 149 placed Rust spans
  — v4→v5 CM4 delta is exactly the placed Rust set, nothing else.
- NVDM: 2 B / 1 range @ seg 0x813, inside the FC06 record span
  [0x7df,0x816): the `.CUSTOM.v4`→`.v5` tag byte + record checksum.
- JV2's "placed-byte delta v3→v4 empty" is consistent with what is
  checkable here (v4 CM4 = JV2's OFF segment sha 3996c307…, fresh).

## (c) v5 vs ULTRA v1.7.0 (range level)

- DSP0: byte-identical (ULTRA also ships stock DSP0).
- CM4: diff 17,515 B / 782 ranges; equal 1,674,133 B. Three-way
  (v5/stock/ULTRA): all-equal 1,670,783 B; v5==ULTRA only (adopted
  data in CM4) 3,350 B; v5==stock only 99 B; stock==ULTRA only
  (our change-set where ULTRA kept stock) 12,821 B; all-differ
  4,595 B. Cross-check: 3,350+12,821+4,595 = 20,766 = (a) CM4 diff.
- NVDM: diff 1,124 B / 67 ranges. Three-way: adopted (v5==ULTRA
  only) 244 B; all-differ 961 B (incl. both sides' name/version
  records and layout knock-on).
- ROFS: diff 5,422 B / 131 ranges only; three-way adopted
  188,500 B — the ROFS is overwhelmingly ULTRA's content, as built.

## FINDINGS

F1 (minor, manifest bookkeeping only — no byte impact): the JV2
release manifest in the generation tree
(`public/firmware/custom/manifest.json`, RESULTS-JV2 §4) states
`rofsFiles: 35, rofsOurFiles: 3, rofsAdoptedFiles: 28`. The shipped
ROFS segment parsed with the repo's own `rofs_build.rofs_entries`
has 34 entries: 26 content-equal to ULTRA v1.7.0, 7 identical to
stock, 1 added (Slide_Up). The manifest counts do not reproduce
from the shipped bytes under any grouping I tried (26+7+1=34 ≠ 35;
adopted 26 ≠ 28). Reproduce: unpack v5, run `rofs_build.inventory`
on seg3, compare hashes against stock/ULTRA inventories
(full table in ns-ws1-bindiff.json `rofs_attribution_v5_vs_stock`).

No other findings. In particular: no unattributed byte exists in
any segment or the package header for comparison (a); DSP0 and
ROFS-vs-v4 are byte-identical where claimed; the NVDM record diff
is exactly the claimed set {3901, F202, F203, FC06}.

## NOT verified / limits

- ULTRA provenance version: comparison (c) uses the corpus
  v1.7.0 package (the adoption version in the project record).
  The corpus also holds v1.4/v1.5/v1.6 ULTRA .10 packages; adopted
  ROFS/CM4 bytes were not cross-checked against those versions.
- Attribution of CM4 diff bytes to *records* rests on the JV2
  change-set spans (generation-tree artefact). The spans themselves
  were not re-derived from source in this shard (that is WS2/WS3
  territory); what is proven here is that the shipped diff is
  confined to those spans with 0 B outside, and that the rust-span
  subset equals the independently computed v4→v5 diff byte-for-byte
  in extent (12,754 B, 0 outside).
- Package bytes beyond the header [0,0x1000) are the encrypted/
  compressed payload; file-level diff there is meaningless and was
  not attempted — all payload claims are on unpacked segments.
- Emulator/boot behaviour: out of scope for WS1, not re-run.
