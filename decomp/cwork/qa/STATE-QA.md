# STATE-QA — wire everything wireable, prove it, harden assurance, hunt bugs

Maintainer order 2027-01-02 12:14 CET: "Wire everything that can be
wired, prove to me that it works, improve the emulator so you can
assure it doesn't break anything. Make no mistakes. Find new bugs,
there surely are". Coordinator tree: qa-wt, branch `qa-wiring` off
oz-v8 @ d7ebd2afa (the v10 line). Nothing published, nothing flashed.

## Ground state (verified at charter)
- v10 FULLY ACCEPTED 11/11. Package sha256 86b8de68…, 573 placed of
  666 (99 in-span + 474 relocated), 1 deliberate divergence (NR fix).
  RESULTS-PR-P1.md (pr-campaign @ 6b68ee187); RESULTS-P1-W10.md /
  RESULTS-P1-W11.md (oz-v8 @ 504284f2b / d7ebd2afa).
- Step 5: teardown_log @ 0x08394000 (1,016 B compiled, span 0x400,
  PB_STATE bss 76 B at flash 0x083943F8) + aacp_caps @ 0x08394400
  (236 B) placed INERT in v10pb (sha aec3f13f…). v10 publish
  decision still open with the maintainer; v11 supersedes it if it
  accepts — the two decisions are NOT merged.
- Production gate engine: md5 e906c9c621c55534af184225483eb8ea
  (cand_addr-fixed), admitted. Cap N=2.
- PB call insertions (10 C twins, 22 insertions) exist ONLY on
  pb-tranche1 (pb-wt @ 60008687e) — not on main, not on oz-v8
  (verified by grep 2027-01-02). Porting them is part of WS-A.
- PB_STATE = PbState { count u32, slots [u32;8], ids [u32;8],
  wake_count u32, last_cause u32 } = 76 B (teardown_log.rs:188).

## Trees / branches
| tree | branch | base | owns |
|---|---|---|---|
| qa-wt | qa-wiring | oz-v8 d7ebd2afa | integration, WS-E build, STATE-QA |
| qa-chain-wt | qa-chain | origin/main a7a3c2fa5 | WS-A1 binding extension, WS-C1 formed repair |
| qa-d1-wt | qa-d1 | oz-v8 d7ebd2afa | WS-D1 hash audit |
| qa-b-wt | qa-b | oz-v8 d7ebd2afa | WS-B conversion + wiring |
| qa-boot-wt | qa-boot | origin/main a7a3c2fa5 | WS-C2 boot depth |

## Workstreams
- A teardown_log live: A1 binding extension (chain) → A2 PB_STATE
  RAM assignment → A3 gate the 10 wired records → placement in E.
- B aacp_caps live: B1 identify + convert the 0x0002 replay site →
  B2 wire evaluate() at the site (FLAGS_DEFAULT, trim OFF).
- C assurance: C1 formed tail-target environment repair
  (0x081cc2ac class) → C2 boot depth past the assert endpoint.
- D bug hunt: D1 build-input hash audit → D2 tail-pattern sample
  (≥30) → D3 wired-surface audit → D4 blocked-records cheap routes.
- E v11 build + acceptance (11 v10 legs + wired legs + boot-depth
  statement) → RESULTS-QA.md + publish recommendation.

## Wave log
- 2027-01-02 12:16 — charter, trees created, recon done (W11, PB
  INTEGRATION-MAP + RESULTS-PB §2/§3/§5/§6, NOTES-B2, NOTES-B3,
  STATE-PU read in full). Wave 1 spawning: D1, A1, B1, C2.
- 2027-01-02 12:25 — **D1 COMPLETE** (qa-d1 @ 24b0ebf):
  **573/573 placed records HASH-MATCH, 0 MISMATCH, 0 NO-VERDICT**
  (8 via PC gate-landing hashes, 565 via the W9 source-audit layer;
  VERDICT-ONLY 0). V9's eight re-verified 16/16 files. Named
  assurance gap: original gate accounts record no source hash —
  per-record account files exist for 417/573, 146 rest on the
  population evidence string + W9 hash row. Cross-tree: 55/573
  sources differ vs main = exactly W9's OZ-ONLY set, gated form =
  build side for all 55 (standing re-divergence watch list). NR
  cluster_081f8000.S divergence vs main is the gated/build side.
  Machinery byte-identical to the v10 build. ADOPTED for WS-E:
  re-run audit_qa_d1.py as a pre-build step for v11, and after any
  merge from main. RESULTS-QA-D1.md + audit CSVs on qa-d1.
