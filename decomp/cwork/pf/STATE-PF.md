# STATE-PF — checkpoint, Task PF (Apple firmware, second material drop)

Updated: 2026-12-31, end of Phase 2 (task complete). Deliverables on this branch (`pf-apple2`): `decomp/cwork/pf/RESULTS-PF-P0.md`, `RESULTS-PF-P1.md`, `SPEC-case-system.md`, `SPEC-im4m.md`, `SPEC-bud-openlegs.md`, `SPEC-bud-case-pair.md`, `RESULTS-PF.md` (Phase 2 dossier).

## Phase 2 outcome (RESULTS-PF.md)

- 4 new candidates: PF-1 dedup decoder (tooling), PF-2 per-class case-tone gating (bud, extends MagicPairing-Rust), PF-3 Studio FOTA readiness preflight (extends flashGates.ts), PF-4 per-client watchdog registry (investigation-led). First tranche: PF-1 + PF-3.
- PA moves: PA-1 NO CHANGE (stays retired per PD; same 9B47 build, srvn is packaging only, dspControls comparison unchanged); PA-2/PA-4/PA-14/PA-15 strengthened, PA-6 strengthened + isPrimary correction, PA-9 blocker sharpened (= PF-1), PA-18 recommended RETIRED (TMAP premise invalid); all others NO CHANGE. PA-3 not resurrected.
- PE: A1 bound refined (CTAB token regions), A3 narrowed (APMU format resolved), B1/B2 strengthened; rest NO CHANGE.
- Non-transfer list refreshed: PA's 7 stand + 12 case-side items (§4 of RESULTS-PF.md). Open items carried forward: 10, each with unblocker (§5).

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

## Phase 1 outcome (one line each; full record RESULTS-PF-P1.md)

- IM4M closed: zip1↔zip2 = the `srvn` MANB property (20 B) + consequential re-signing; both signatures valid over their own MANB; `srvn` = per-bundle signing value (inferred nonce/personalisation). No board/asset property differs.
- CTAB partially decoded: FTAB-format bundle under substring-dedup packing; segment map recovered; token-blob format NOT reversed (blocks full unpack and sbd threshold extraction alike).
- Case system + bud↔case pair specified (SPEC-case-system.md, SPEC-bud-case-pair.md): B2P-over-UART peer channel on Pro 3 bud and case; bud = UARP controller, case accepts/denies, dual-bank fallback in BAPP; case runs its own pairing FSM and Find My identity.
- Bud open legs: watchdog decoded (per-client periods 16M/4M/1M, units inferred µs; rkof consequence log-only; kernel consequence blocked — rkos wrapper 0x5f98 unreferenced); APMU format resolved (plain Cortex-M RAM image), internals blocked on mailbox protocol; ULLA post-timeout state narrowed to 0x32710+, unnamed.
- Ghidra retry failed again (`Script not found: Decompile` after JDK located); no claim depends on it.

## Where Phase 2 starts

- Input set: RESULTS-PF-P0.md, RESULTS-PF-P1.md, the four SPECs (this branch), PA's dossier RESULTS-PA.md + SPECs (branch `pa-apple`, `decomp/cwork/pa/`), PD's retirement of PA-1 (branch `pd-consolidation`), PE's classified candidates (branch `pe-rtkit`, RESULTS-PE.md §3).
- Output: RESULTS-PF.md — new candidates from the case/pair/IM4M evidence, disposition moves for PA-1…PA-18 where the new evidence moves them (PA-1 stays retired unless the dspControls comparison itself changes), refreshed non-transfer list, ranked by gain-per-risk.
- Named TB-side ground Phase 2 must check before sketching any case-related candidate: the TB case is a charger, not a computer (~/workspace/airreps/case-analysis.md §1, PROVEN: no case firmware image exists in any TB package) — Apple-case behaviours mostly have no TB-case substrate; candidates must name where the behaviour would live instead (bud firmware / Studio host side) or be classed non-transferable.

## PE facts Phase 1 inherits (Task PE, RTKit reference study — COMPLETED)

Source: `RESULTS-PE.md` on branch `pe-rtkit` (tip `fe56721b4`); full C fact sheet + Rust analysis in `~/workspace/airreps/pe-scratch/`. Phase 1 adopts PE's protocol reference and cites PE's bounds where it touches the same ground rather than re-deriving them.

- The buds' `rkos` core carries RTKit build strings (`RTKit_release-3514.0.15`, `RTKitOSPlatform-3431.46.4`) and named endpoints (`crashlog-ep`, `maag-ep`, `io-ep2`, `mment-ep`) consistent with the Linux model — names confirmed, numeric endpoint ids NOT confirmed bud-side.
- The Linux crashlog container magic (`CLHE` and its FourCCs) appears NOWHERE in the 18 carved FTAB segments — the container format is unconfirmed for bud payloads, not their format.
- PE's classified candidates (A1–A4 decoding aids, B1–B5 design items) are in RESULTS-PE.md §3.

## Boundaries observed

Apple material local-only, nothing uploaded, nothing executed from the archives, no ledger/package changes, no other branches touched.
