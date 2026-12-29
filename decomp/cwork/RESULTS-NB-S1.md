# RESULTS-NB-S1 — Programme NB Stage 1 (more C conversion)

Date: 2026-12-29. Coordinator worktree `nb-wt`. Payloads:
`adjudication-nb1.json` (Task NB-A, 2 rows) +
`adjudication-nb2.json` (NB-B batch, 11 rows), integrated into
`decomp/ledger.json` by `tools/nb_merge.py` (record-diff
exactly 13 rows, `c_conversion` field only, guards passed:
round-trip byte-exact before edit, no dissolved row touched,
no STAY over a C row).

## Headline

- Before: **7,330 in C of 11,228** active census (asm 3,893).
- After: **7,331 in C of 11,228** (asm 3,892; C-semantic
  7,314 + C-byte 17 in-census, +5 out-of-census C-semantic).
- Confinement after integration: `build_segment.py --model
  865 --baseline custom` → `confinement_pass: true`, 8,012
  diff bytes inside the change set, 0 outside (standing
  figures unmoved).

## NB-A — the two boot-entered no-comparable records

Full report: `RESULTS-NB1.md` (Task NB-A). The only two
no-comparable records the CM4 boot trace enters
(`trace-prof-cm4-ranking.json`: 0x081e672c 457,602 span
insns / 84 hits; 0x081e7e66 29,058 / 454 — both reproduced
exactly by the NB1 harvest, phase 1).

- **0x081e672c (290 B) — PROMOTE C-semantic.** Formed leg
  still 0 comparable (the GJ ceiling stands: the seeder
  cannot form a 600-entry typed table). On harvested real
  entry states (genuine-SoC boot, LZ corpus-(c) route,
  2-round pointer closure): 9 comparable (3 snapshots + 6
  modelled-callee variants), 0 failures, coverage 23/23.
  The two callee models (allocation never fails; string
  compare never equal, both as they occur on the boot
  trajectory) are declared in the payload. Source staged at
  `src/app/081e/app_fn_081e672c.c`. Gate numbers are from
  the v2 daemon (target-v2 md5 51ad2e046334ba7131a94dbae42a9a86)
  after the host CPU mask lost AVX-512 mid-run and the
  native daemon began dying with SIGILL on pair jobs
  (proven on dumped jobs, RESULTS-NB1 §2); cross-validation
  on the v2 daemon: `fn_diff_test.py 0x0834615c --corpora a`
  → IDENTICAL [a:35], the RESULTS-LZ §3.1 figure exactly.
- **0x081e7e66 (662 B) — STAY asm, ceiling proven.** 3
  harvested states, 0 comparable: measured on the real
  trajectory, the span exits permanently through a
  containing-function continuation (0x81e85e0 chain, 109
  insns to the caller's return, never returns to the span).
  It is a fragment; adjudication requires the containing
  function as the unit. Harvested corpus preserved at
  `nb1/harvest-soc3.json`. This supersedes the GT
  seeder-shape ceiling for this record.

## NB-B — coverage-partial, exactly 2 uncovered blocks

Three child dispatches of this batch were stopped by the
execution-risk safeguard before adjudicating; the
coordinator ran the batch itself under the maintainer's
standing authorization (2026-12-28). NB-B2's scouting
correction was verified and used: Task MU's population is
520 records at 1 uncovered block + 215 at exactly 2.

- Derivation (live ledger, own-class coverage-partial rows,
  figures or uncovered-list showing exactly 2 uncovered):
  population **270**; overlap with MU's 735 = **215**
  (excluded by address); batch = **55** records (48–418 B).
- Candidates: 52 of 55 present in the shared corpora
  (fv/cand/sim, fp-band1 sim/hand/nat, provisioned by copy
  per MS-E/MS-G). Named no-candidate skips (3):
  0x0835db3a, 0x08351b88, 0x0828aed0.
- Daemon: built in-worktree (`decomp/tools/ae2run/build.sh`,
  native md5 28db555cf5830b5206031c602b34e7a5 — byte-identical
  to the build Task MU's shards are gating with).
  Cross-validation before gating: 0x081cc090 → 29
  comparable, 12/12 blocks; 0x081cf478 → 36 comparable,
  3/3 blocks — both digit-exact against their ledger
  standings (`xval-nb-raw.json`).
- Outcomes over the 52 adjudicated (GU configuration:
  frame relativization, entry APSR 0, joint steering depth
  12 / budget 48, GI extensions, FW build fixes; daemon
  only): **0 promotions, 41 identical** (every standing
  figure reproduced exactly — no payload row, LN rule),
  **8 refreshed** (same coverage, fresh comparable figures
  recorded), **3 FAIL convictions**:
  - 0x081dbcdc and 0x081dbdc4 (80 B twins): joint steering
    reaches the previously uncovered block and convicts
    the candidate — `joint@081dbd22:ret0x81e63e0=0x0: r0
    differs` (resp. @081dbe0a). 103 comparable, coverage
    4/6. The candidates are wrong on the steered path
    under the modelled callee return; a future attempt
    needs a corrected candidate.
  - 0x0833efe4: `case all-zero: memory writes differ
    (['scratch'])` — comparable collapsed to 3, coverage
    3/11 against the standing 9/11; the standing rested on
    an older chain and is restated with the corrected
    figures.
- All 49 non-FAIL records remain at exactly 2 uncovered
  blocks with the standing covered count: joint steering
  at depth 12 / budget 48 does not move this tail. The
  remaining mechanisms for it are the ones MW is spiking
  (symbolic solving / constrained fuzzing) and unit-level
  adjudication, not more of the same steering.

## Stage 1 totals

Attempted 57 records (2 NB-A + 55 NB-B batch incl. 3
no-candidate skips): **1 promotion** (0x081e672c), 1
ceiling-proven STAY with first harvested corpus
(0x081e7e66), 41 standings reproduced identically, 8
refreshed, 3 candidates convicted, 3 named skips.
Headline 7,330 → **7,331 in C of 11,228**.
