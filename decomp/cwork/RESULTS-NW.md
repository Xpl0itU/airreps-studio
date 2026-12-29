# RESULTS-NW — S705/S605 manifest ROFS counts settled (NS-LAND residual)

Task NW, 2026-12-29. NS-LAND corrected the S865 manifest entry to
the counts reproduced from the shipped bytes (rofsFiles 34 /
rofsOurFiles 1 / rofsAdoptedFiles 26) but left S705 (.CUSTOM v3)
and S605 (.CUSTOM v2) carrying the builder-emitted 35/3/28, because
Task NS audited only the S865 package. This addendum settles the
two remaining entries the same way. Manifest text only — no
package bytes changed, nothing flashed.

## Method (NS-WS1's, unchanged)

Each shipped package was unpacked fresh in this run with the
repo's `fota_pack.unpack` (header SHA-256 and mover SHA-256s
asserted on the way), its ROFS segment parsed with the repo's
`rofs_build.inventory`, and every entry classified by content
against the model's own stock package and the recorded adoption
source (`V310.1.865.10_ultra_v170_fota.bin` — the
`rofsAdoptionSource` named in all three manifest entries).
Classification rule and precedence, recovered from
`decomp/cwork/ns/ns-ws1-bindiff.json`: content equal to the stock
entry of the same name → stock-identical (this wins ties — four
files are in the ULTRA provenance set with stock-identical
content and NS counted them as stock); else content equal to the
ULTRA entry of the same name → ULTRA-equal (adopted); else ours.
Runner: `decomp/cwork/nw/nw_rofs_counts.py`; full per-file table:
`decomp/cwork/nw/nw-rofs-counts.json`.

Identity anchors, all verified in this run before any count was
trusted: shipped package sha256 == manifest `packageSha256`
(S705 `b63d2eb8…`, S605 `0f19df7b…`); corpus stock package sha ==
the `fota_pack` `stock_sha` pin (705 `0fcdac7d…`, 605
`a7f2fe02…`); ULTRA source sha == the manifest's recorded
`a8507484…`; unpacked custom ROFS segment sha == manifest
`segments.rofs.sha256` (`f4cca883…`).

## Verdicts

Both models: **34 distinct files — 26 adopted, 7 stock-identical,
1 ours** — identical to the settled S865 entry, as the bytes
require: the three custom packages carry a byte-identical ROFS
segment (sha `f4cca883…`), and the three stock packages carry a
byte-identical stock ROFS (sha `2f7b8123…`, 34 entry records).

- **S705** `V310.1.705.59.CUSTOM.v3`: 26 adopted / 7
  stock-identical / 1 ours. Manifest was 35/3/28 → **corrected to
  34/1/26**.
- **S605** `V310.1.605.27.CUSTOM.v2`: 26 adopted / 7
  stock-identical / 1 ours. Manifest was 35/3/28 → **corrected to
  34/1/26**.

Stock-identical (both models, same names as S865): Double.mp3,
Twc_Incoming_Call.mp3, YFY_NT_Touch_Up.mp3,
leakage-detection.mp3, ui.lz4, ui.nvr, vpConfig.bin. Ours (both):
YFY_NT_Slide_Up.mp3. No stock file is dropped by either custom
ROFS.

Counting convention, stated so the header number is not
re-litigated: the segment physically holds **35 entry records**
because `ui.lz4` appears under two rids (0x00fe and 0xffff) with
identical content — in stock (34 records / 33 distinct files),
in ULTRA (35 / 34) and in all three customs (35 / 34). The
manifest counts, like the NS audit, are over distinct files:
34 = 26 adopted + 7 stock-identical + 1 ours. At entry-record
level the same classification reads 26 adopted / 8
stock-identical / 1 ours = 35.

## Manifest change

`public/firmware/custom/manifest.json` and its twin
`src/lib/custom-manifest.json`: for the S705 and S605 entries
only, `audit.rofsFiles` 35 → 34, `audit.rofsOurFiles` 3 → 1,
`audit.rofsAdoptedFiles` 28 → 26. The edit round-tripped through
the builder's own serialisation (`json.dumps(indent=1)` +
newline); the resulting diff is exactly those six lines per file,
the twins remain byte-identical, and every `packageSha256` is
untouched.

Safety evidence, re-verified in this run (not inherited from
NS-LAND): the CI witness (`scripts/build_custom_firmware.py
--check`, lines 883–891) compares only the rebuilt
`packageSha256` against the committed manifest and the committed
package bytes against the rebuild — no audit field is compared.
No test asserts the three fields: a grep over the tree finds them
only in the builder (which writes them), `src/lib/customFirmware.ts`
(type declarations) and `src/firmware/BuildDetails.tsx` (display);
`src/lib/customFirmware.test.ts` asserts audit booleans
(confinement, harness, round-trip, header/segment recompute,
boot match) and `mpHarnessChecks > 0`, none of them ROFS counts.
The test suite was not re-run for this text-only change (no
node_modules in the scratch worktree); the claim rests on the
source-level evidence above.

## JV3 note — the builder will re-emit 35/3/28 (do not fix here)

From NS-LAND, confirmed and mechanised in this run:
`scripts/build_custom_firmware.py` (lines 637–639) computes the
three fields from its own anchors, not from the shipped-bytes
content classification used here —

- `rofsFiles = len(packaged_inv)`: the entry-record count of its
  assembled inventory — 35, counting both `ui.lz4` records —
  where the settled manifest convention counts 34 distinct files;
- `rofsAdoptedFiles`: membership in the adopted-provenance set
  (28 names in `decomp/src/data/rofs/adopted-ultra-v170.json`),
  which counts the four stock-tie files as adopted where the
  content classification counts them stock-identical (→ 26);
- `rofsOurFiles`: asset provenance — the generated chimes plus
  the generated prompt tables (`en-US.bin`, `zh-TW.bin`) = 3 —
  where the content classification counts those two tables as
  ULTRA-equal/adopted and only Slide_Up as ours (→ 1).

A JV3 rebuild therefore re-emits 35/3/28 and re-opens this
discrepancy unless the builder's counting is reconciled with the
shipped-ROFS parse (distinct files, content classification
26/7/1). Per the tasking, the builder is NOT changed here.
