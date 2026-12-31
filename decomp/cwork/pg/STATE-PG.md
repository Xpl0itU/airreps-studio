# STATE-PG — Task PG checkpoint (coordinator)

Task: implement PF's first tranche — PF-1 (CTAB/sbd dedup-packing decoder) + PF-3 (Studio FOTA readiness preflight).
Source dossier: branch `pf-apple2` tip `333d93e9d`, `decomp/cwork/pf/` (RESULTS-PF.md, SPEC-case-system.md, SPEC-im4m.md, SPEC-bud-case-pair.md, SPEC-bud-openlegs.md).

## Layout
- Coordinator/integration tree: `~/workspace/airreps/pg-wt`, branch `pg-tranche` off origin/main `1a20b1fce`.
- PF-1 worker: same tree/branch (pg-wt / pg-tranche), paths `decomp/tools/` + `decomp/cwork/pg/`.
- PF-3 worker: `~/workspace/airreps/pg3-wt`, branch `pg-pf3` off origin/main; coordinator merges into pg-tranche at integration.

## Status
- [x] Seeding + dossier read (RESULTS-PF §§PF-1/PF-3, SPEC-case-system §1, SPEC-im4m §§1–6, SPEC-bud-case-pair §§1–2).
- [x] PF-1 worker complete — minimized blocker (token bit grammar); tool + 10/10 DGST verification landed. RESULTS-PG-PF1.md.
- [x] PF-3 worker complete — preflight landed on pg-pf3. RESULTS-PG-PF3.md.
- [x] Integration: pg-pf3 merged into pg-tranche (70a3d6a8e); RESULTS-PG.md written; coordinator reproductions done (ctab-tool verify 10/10, hashlib digest table identical, post-merge flashGates suite 20/20); pushed and verified by content read-back from origin.

## Outcome
- PF-3 DONE. PF-1 closed with minimized blocker (§3 of RESULTS-PG-PF1.md); open items in RESULTS-PG.md §3.

## Key ground (do not re-derive)
- CTAB = FTAB-format bundle under substring-dedup packing; segment map recovered (SPEC-case-system §1.4); codecs ruled out: LZVN/LZ4/zstd/LZFSE/zlib.
- Decoder self-verifies: DGST = SHA-384 over segment bytes (SPEC-im4m §4; 8/10 FTAB components verified by PF; rkos/sbd2 non-matches are structural).
- PF-3 incumbent = `src/lib/flashGates.ts` (routing refusals only; no readiness/charge gate). Extend, never parallel.
- Material: `~/workspace/airreps/apple-firmware/` (carved_Pro3_9B47, ftab_Pro3_9B47, tools/), PF scratch `~/workspace/airreps/pf-scratch/`.

## Boundaries
Apple material local-only; decoded content = specification/evidence only (hashes/digests allowed). Nothing flashed, no package built, no ledger standings changed, no other branches touched. Maintainer's name nowhere.
