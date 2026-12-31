# STATE-PF — checkpoint, Task PF (Apple firmware, second material drop)

Updated: 2026-12-31, end of Phase 0. Deliverable: `decomp/cwork/pf/RESULTS-PF-P0.md` (this branch, `pf-apple2`).

## Phase 0 outcome (one line each)

- zip2 (`aec064f2…_1_wvm9.zip`) = corpus Pro 3 bud OTA A3064, byte-identical (zip sha256 `cbfe1a82…`). Duplicate, no new content.
- zip1 (`7eb62b86…_0_1qhy.zip`) = **standalone Pro 3 case asset A3122**, build 9B47 — first copy in the programme. Same 19-payload 9B47 superbinary as the bud asset; only FTAB/CTAB trailing IM4M bytes (403 B each) and asset metadata differ. Full proof in RESULTS-PF-P0.md.
- Prior premise (case-analysis.md / case-analysis-apple-part.md): CONFIRMED with refinement — case asset is a second packaging of the whole-system superbinary, not a case-only image.

## Scratch layout (`~/workspace/airreps/pf-scratch/`)

- `zip1/`, `zip2/` — extracted archives (8 files each).
- `zip1_carved/`, `zip2_carved/` — UARP payloads carved as `NN_TAG.bin` (19 each).
- `report.json` — full machine record: zip/file/payload SHA-256, plist dumps, corpus hashes, corpus UARP tables.
- `summary.txt`, `diff.txt` — human-readable run outputs.
- `pf0.py` (extract+hash+plist+UARP parse/carve), `pf1.py` (manifest/plist/segment diffs), `gen_md.py` (deliverable generator).

## Where Phase 1 starts

1. The only byte-level novelty in the new material is the FTAB/CTAB trailing IM4M difference (zip1 vs zip2) — decode the IM4M (DER) structure of both FTAB tails (IM4M at FTAB offset 0x804A06, tail 5,626 B) and name the differing sub-fields; Phase 0 left this UNIDENTIFIED.
2. CTAB internal structure remains encoded (segment table not decodable with on-disk tools); any CTAB work starts there, not from the new asset — its CTAB code bytes are identical to corpus.
3. No new build, payload, tag, or case component exists in this material; do not re-inventory. Corpus reference: PA-P0 on branch `pa-apple` (`decomp/cwork/pa/RESULTS-PA-P0.md`).

## PE facts Phase 1 inherits (Task PE, RTKit reference study — COMPLETED)

Source: `RESULTS-PE.md` on branch `pe-rtkit` (tip `fe56721b4`); full C fact sheet + Rust analysis in `~/workspace/airreps/pe-scratch/`. Phase 1 adopts PE's protocol reference and cites PE's bounds where it touches the same ground rather than re-deriving them.

- The buds' `rkos` core carries RTKit build strings (`RTKit_release-3514.0.15`, `RTKitOSPlatform-3431.46.4`) and named endpoints (`crashlog-ep`, `maag-ep`, `io-ep2`, `mment-ep`) consistent with the Linux model — names confirmed, numeric endpoint ids NOT confirmed bud-side.
- The Linux crashlog container magic (`CLHE` and its FourCCs) appears NOWHERE in the 18 carved FTAB segments — the container format is unconfirmed for bud payloads, not their format.
- PE's classified candidates (A1–A4 decoding aids, B1–B5 design items) are in RESULTS-PE.md §3.

## Boundaries observed

Apple material local-only, nothing uploaded, nothing executed from the archives, no ledger/package changes, no other branches touched.
