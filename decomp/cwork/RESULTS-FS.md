# RESULTS-FS — Task FS: S865 full-census programme, band 3

Band 3 (leaf, no calls, size ≥ 128 B: 123 strict rows + the
827-row overlaps-next annex from `population-fr-band3.json`,
950 rows total) is adjudicated end to end: FR's extent
adjudication first, then probe → 128-case verify + block
coverage → directed steering in the same pass. No
coverage-pending backlog: every coverage-partial was steered
in this pass and carries its post-steering verdict.

## 1. Closing state

- **950 rows: 37 PROMOTE C-semantic (3.9%), 913 STAY asm.**
  No C-byte promotions (expected at this size stratum).
- **S865 census: 1,766 → 1,803 of 11,650 (15.5%)** once the
  parent integrates `adjudication-fs.json` (FS does not touch
  the ledgers).
- The low band yield is structural, not a pipeline failure:
  372 of the 950 rows are not functions at all (§2) and 375
  are extent-unit verdicts (rows swallowed by, or flowing
  into, an adjudicated neighbour). Of the 514 rows actually
  probed as units, 73 produced a C-semantic winner and 37
  survived verify + steering at full coverage.

Pipeline accounting (all counts re-derived from the raw
chain files by gate (b), §gates):

| stage | rows |
|---|---|
| work list | 950 (123 strict + 827 annex) |
| extent: merged heads probed as units | 400 |
| extent: strict rows probed directly | 114 |
| extent: swallowed records (unit verdicts) | 359 |
| extent: flows-into-next (band X) | 16 |
| extent: undecodable heads | 61 |
| probed units | 514 |
| probe C-semantic winners | 73 |
| verify confirmed (full coverage, 0 failures) | 36 |
| verify coverage-partial → steered | 34 |
| steering confirmed | 1 |
| verify extended-differential FAIL | 3 |
| **promotions** | **37** (17 of them merged extent heads) |
| size corrections declared in the payload | 396 |

## 2. The data region: 372 rows are not functions

The annex's dominant class is a census defect, found by
class diagnosis before per-record grinding (the standing
pattern: FQ's pool class, FR's D1 class).

- Probed rows in **[0x08313424, 0x083394e0)**: **314 rows,
  zero C-semantic winners**. Immediately below the region
  the same pipeline converts 57 of 172 probed rows;
  immediately above it, 16 of 28. The first winner above
  the region sits exactly at 0x083394e0; the last dead row
  inside is 0x08338862.
- Sampled disassembly inside the region (0x08313424,
  0x0831412a) shows an incoherent instruction stream: a
  repeating byte motif decoded as nonsense register use,
  no prologue/epilogue structure, no reachable-block shape.
  The bytes are data (a table/blob the census swept in);
  813 of the 827 annex rows carry only 'probable'
  confidence.
- Verdicts: every work-list row in the region carries a
  per-record payload verdict naming the region, its bounds
  and this evidence — 314 probed stays + 58 undecodable
  extent heads = **372 rows**. These are band-X dissolution
  candidates: if the parent dissolves them from the census,
  the honest S865 denominator shrinks by the dissolved
  count; FS supplies the per-record verdicts, the census
  decision is the parent's.

## 3. Stay classes (913, payload-derived)

| count | class |
|---|---|
| 372 | non-function — data region (§2) |
| 359 | unit stay — alternate entry inside an adjudicated span (swallowed) |
| 63 | divergence — pipeline model inconclusive / candidate diverges |
| 34 | no-comparable-cases (→ band-4 formed-input population, §5) |
| 33 | coverage-partial after steering (semantic PASS, blocks unexercised) |
| 20 | no-candidate — generator produced no candidate |
| 16 | unit stay — flows into next entry (band X) |
| 6 | candidate-nontermination |
| 3 | extended differential FAIL (0x081d0f8c, 0x081e35dc, 0x0824f324) |
| 3 | extent undecodable (outside the data region) |
| 2 | candidate-invalid |
| 2 | probe-stay residuals (incl. 0x082e8bb6, §4) |

## 4. Method notes and incidents

- **Extent adjudication ran first**, per the brief: the
  annex's 827 rows resolved to 400 merged units probed as
  single functions (payload verdicts and proof headers
  carry the corrected extents), 359 swallowed records with
  unit verdicts, 16 flows-into-next to band X, 61
  undecodable heads. 396 size corrections are declared in
  the payload.
- **Probe timeout, one record:** 0x082e8bb6 (176 B) did not
  finish the ae2 ladder in 900 s on the per-record retry
  (cap-bound execution on the seeded cases, not candidate
  size — a solo 240 s run also produced no result). It
  carries an explicit probe-timeout probe entry and a
  probe-stay payload verdict; unconvicted as either a
  harness or a candidate defect.
- **/tmp exhaustion incident:** all three verify shards
  crashed mid-run with gcc's `compilation terminated` —
  root cause was the 512 MB `/tmp` tmpfs at 100% (filled
  by other work on this box), not the candidates. Fixed by
  redirecting TMPDIR into the workspace for every FS tool
  run; all shards resumed from their per-record
  checkpoints, no records lost, no verdict affected.
- **External generation route: used nowhere.** As in FQ
  and FR, generation never bound: the binding constraints
  were extent adjudication, the data region, and block
  coverage. The local ladder produced every winner that
  verify could confirm.

## 5. Band 4, stood up

- `population-fs-band4.json`: **5,018 rows** by the FP
  rule (unattempted, calls ≥ 1, 4 ≤ size < 128) — matches
  FP §2.1's count for the callee-dependent stratum
  exactly.
- `population-fs-band4-formed.json`: **87 rows** — the
  formed-input no-comparable stays of bands 1–2 (FQ 42 +
  FR 45), extracted by verdict from
  `adjudication-fq.json` / `adjudication-fr.json`. Band 3
  adds 34 more no-comparable stays (§3), so the
  formed-input queue stands at 121 when band 4 runs.
- Plan for the formed-input population: these rows stay
  because the flat random case generator never produces a
  comparable run — the function dereferences its pointer
  arguments into structured buffers the flat fill faults
  on, or never reaches. Band 4 takes them with
  formed-input case generation on the verify_ej chain:
  pointer arguments seeded with structured, self-consistent
  buffers (length-prefixed, sentinel-terminated and
  back-pointer shapes derived from the function's own
  loads) instead of flat fills, then the same 128-case
  verify + coverage + steering pass. They run as their
  own population file so their yield is measurable
  separately from the 5,018-row callee-dependent stratum.

## §gates — Ship-It gate outcomes (run over these deliverables)

- **(a) Header-vs-raw — PASS.** 20 promotions checked:
  all 17 merged-extent-head promotions (the new FS
  mechanism) plus a deterministic sample of the remainder
  (37 total promotions; 20 checked = 54%, above the 10%
  floor). Every staged header's build string and coverage
  numbers match the raw verify/steer entry; every
  payload verify block equals its raw entry. 0 problems.
- **(b) Counts re-derived — PASS.** Promotions/stays
  recomputed from the raw probe + verify + steer files
  and compared against `adjudication-fs.json` row by row:
  950 rows, 37 promotions, 0 mismatches.
- **(c) Staged-source syntax — PASS.** All 37 staged
  sources pass `arm-none-eabi-gcc -fsyntax-only` as a set;
  0 failures.
- **(d) Name-scrub — PASS.** 68 FS product files scanned
  (payload, staged sources, FS cwork files, this file):
  the maintainer's personal name occurs 0 times.
- **(e) Segment build confinement — PASS, with the
  integration caveat named.** `tools/build_segment.py
  --model 865 --baseline custom` runs clean with the FS
  sources staged in the tree: `confinement_pass: true`,
  all 8,012 diff bytes inside the standing change set,
  zero diff ranges outside it. The build's promoted set is
  ledger-driven and FS does not touch the ledgers, so the
  37 new sources are inert for the segment build until the
  parent integrates `adjudication-fs.json` into the
  ledger — the post-integration rebuild is the parent's
  check, as with FQ and FR.

Deliverables: `adjudication-fs.json` (950 verdicts;
promotions carry `source`, staged per the FG2 layout
under `src/app/<band>/` with FG2-form proof headers),
`population-fs-band3.json` + `extent-fs.json` (extent
pass), `population-fs-band4.json` +
`population-fs-band4-formed.json` (band 4 stood up), raw
chain files `results-fs-band3-{a,b,c}.json`,
`results-fs-a1.json`, `adjudication-fs-raw-{a,b,c}.json`,
`adjudication-fs-steer{,-b,-c}.json`, tools `fs_extent.py`,
`fs_assemble.py`, `fs_probe_each.py`, `fs_steer_run.py`,
`fs_gates.py`. Payload + this file mirrored to the old
work copy's `decomp/cwork/`.
