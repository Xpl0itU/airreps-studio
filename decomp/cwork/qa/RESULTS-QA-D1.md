# RESULTS-QA-D1 — build-input integrity hash audit (Workstream D, ground 1)

Branch `qa-d1` @ oz-v8 tip d7ebd2afa. Audit only: no source edited, no
gate run. Machine tables: `audit-qa-d1.csv` (573 records),
`audit-qa-d1-modules.csv`, `audit-qa-d1-machinery.csv`,
`audit-qa-d1-summary.json`; driver `audit_qa_d1.py` (re-runnable).
Method per record: build source resolved exactly as build_segment does
(ledger `c_conversion.source`, in-tree under `decomp/`), sha256 in this
tree and on `origin/main` (`git show`), compared against every recorded
hash tied to gate evidence (PC landing after-hashes on origin/main;
W9 source audit `p3b2s/p1w9/w9-source-audit.json`).

## HEADLINE

**No MISMATCH, no NO-VERDICT. 573/573 placed records HASH-MATCH**
(99 in-span + 474 relocated, of 573 placed; the 93 out records of the
666 pool are not build inputs and were not audited as such).
The v9 failure mode (branch forked before fix landings, build compiled
pre-fix sources) **does not recur in this tree**: the 8 records it
convicted now match the PC landing hashes byte-for-byte, C twin and
Rust port alike (16/16 files, §2).

Assurance structure, stated plainly: the original per-record gate
accounts (OZ/JV4 campaigns) record verdict + source path, **no source
hash**. Hash linkage for 565/573 records rests on the W9 source audit
(hash of the oz tree state the v10 build consumed, tied to the shipped
segment by the W9 byte-account and the W10 acceptance on those bytes),
not on hashes inside the original gate accounts. That is a real
assurance gap in the gate-account format, closed here only by the W9
audit layer. Per-record gate account/bfndiff files exist for 417/573
records; 11 more are named in W9/W10 campaign accounts; 146/573 rest on
the population.json evidence string plus the W9 hash row.

## 1. Population classification (of 573)

| class | count | basis |
|---|---|---|
| HASH-MATCH, gate-landing hash | 8 | build sha256 == PC after-hashes (origin/main `decomp/cwork/pc/after-hashes.txt`) |
| HASH-MATCH, W9-audit hash | 565 | build sha256 == `w9-source-audit.json` sha_wt (oz tree state at the v10 build) |
| VERDICT-ONLY | 0 | — |
| MISMATCH | 0 | — |
| NO-VERDICT | 0 | — |

Every record's current source is also unchanged since the W9 audit:
current sha == sha_wt for 565, and for the 8 synced records current sha
== sha_main (W9 audit) == PC landing hash. Nothing in the population's
source set changed between the W9 audit and this tip (W10/W11 commits
touched no population source).

## 2. The v9 eight — re-verified against landing hashes

0x0821283c, 0x0825644c, 0x0825e02c, 0x0828be94, 0x0828d7dc,
0x0828f5a4, 0x082b3e56, 0x082d49f8: ledger (Rust) source **and** C twin
each sha256-equal to the PC-P1 landing after-hash recorded on
origin/main (16/16 files). The gated form is the build form. Closed.

The other 10 PC after-hash addresses are not in the placed population
(they are the validated-no-cave set); out of scope here.

## 3. Cross-tree check (qa-d1/oz-v8 vs origin/main) — prospective v9 test

- Ledger source **paths agree on both sides for 573/573** (0 path
  divergences).
- **55/573 records' source bytes differ vs origin/main.** All 55 are
  exactly W9's OZ-ONLY class (set-compared against
  `w9-source-audit.json` divergent rows minus the synced 8: equal, no
  additions): oz-side fix landings (OZ P1-G/P1-L/L5/L6/L7, P3-INC-B)
  whose gate campaigns ran in oz-wt on the oz forms. For all 55 the
  **gated form is the build side**; main simply never received those
  landings. Not findings for a v11 build from this tree; they are the
  standing re-divergence watch list (any future main-side landing this
  branch does not merge reappears here).
- **0 records** differ in the dangerous direction (main carrying a
  gated/fixed form this tree lacks).

## 4. Module sources (scope 3)

Full hashes in `audit-qa-d1-modules.csv`.

| file | qa-d1 sha256 (head) | origin/main | verdict |
|---|---|---|---|
| src/rust/teardown_log.rs | 4f0ef6ef51… | ABSENT | oz-only (PB import, W11). W11 records this exact sha256 and byte-identity to pb-tranche1 @ 60008687e: HASH-MATCH at module-account level. Gate status per W11: PLACED-INERT, named partial (not bound-live) — a placement verdict, not a source-integrity gap. |
| src/rust/aacp_caps.rs | 5cb2086eab… | ABSENT | same: W11-recorded sha256 matches; PLACED-INERT by design. |
| src/rust/magicpairing.rs | de2b17d18a… | identical | MATCH |
| src/rust/magicpairing/siv_crypto.rs | f4feca18a8… | identical | MATCH |
| src/magicpairing/magicpairing.c | 880258235c… | identical | MATCH |
| src/include/magicpairing.h | e0ea955c51… | identical | MATCH |
| src/rust/shared/mod.rs | 8bcc0ed90a… | identical | MATCH |
| src/rust/shared/handover_cluster.rs | 5300b936c2… | identical | MATCH |
| src/include/nvkey.h | cd9d690e1c… | identical | MATCH |
| src/modules.json | b4f4a86479… | identical | MATCH |
| tools/jv4/nr-divergent-spans.json | 4b64a28ed6… | ABSENT | oz-only build input (JV4 port); the form the v8–v10 builds consumed. |

NR cluster byte forms: 28 `src/app/cluster_*.S` audited; **27/28
byte-identical to origin/main**. The one divergence is the NR cluster
itself: `src/app/cluster_081f8000.S` (holds the NR divergent spans
0x081fa540 / 0x081fab14) — qa-d1 b95ee45b3b… vs main 3151348713…,
diff 65 insertions / 113 deletions. The oz form landed in 8dd81799e
(OZ P3-B2, JV4 machinery port) and is the form the v8/v9/v10 builds
compiled; the W10 acceptance NR-scenario leg PASS ran on the segment
built from it. Gated form = build side; main carries the pre-JV4 form.
Not a finding for v11; listed because it is exactly the file class
that convicted v9.

## 5. Build machinery (scope 4) — v11 vs the v10 build/acceptance

Hashes + last-commit per file in `audit-qa-d1-machinery.csv`.

- `decomp/tools/build_segment.py` and `decomp/cwork/oz/p3b2/ext_build.py`:
  **unchanged since the W9 build commit c8a389a47** (git log
  c8a389a47..HEAD for both paths is empty). A v11 build from this tree
  uses byte-identical machinery to the one that built v10 and that the
  W10 acceptance ran against.
- Build inputs of record likewise predate the v10 build:
  `recipes-final-v8.json` + `ext_build.py` last touched 8dd81799e;
  `allowlist-b2s.json` (147) + `rescue-b2s.json` (488) last touched
  bc216ef8a (W9 step 4b, before the v10 build).
- Cross-tree note: `build_segment.py` differs from origin/main's
  version and the p3b2/p3b2s drivers + population/placed files are
  absent on main. Provenance only: the v10 acceptance never ran main's
  machinery, so this delta does not bear on v11-from-this-tree.

## 6. Findings and recommendations

Findings (MISMATCH / NO-VERDICT): **none**, of 573 records, 11 module
files, 28 cluster forms.

Recommendations (coordinator's call; nothing run here):
1. Gate-account format: future gate accounts should record the gated
   source sha256 in the account itself. 565/573 records currently rely
   on the W9 audit layer for hash linkage; a fresh campaign without an
   equivalent audit would land as VERDICT-ONLY.
2. Re-run this audit (driver is committed, ~1 min) as a pre-build step
   for v11 and after any merge from origin/main; the 55-record
   OZ-ONLY watch list (§3) is the regression surface.
3. No re-gates recommended: no record's provenance was left unresolved
   by hash evidence.

Skipped by design (task rules): no gates run, no sources edited, no
rebuild. The 93 out records of 666 were classified only as
not-build-inputs.
