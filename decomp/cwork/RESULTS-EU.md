# RESULTS-EU — S605 stay-candidate regeneration (Task EU, 2026-12-18)

Scope: the 196 EO stay records in scope for regeneration — 144
inconclusive + 52 candidate-wrong (FAIL) from the 2,148-record S605
batch (Task EO). Out of scope and untouched: 51 coverage-incomplete,
6 VFP-refused, TBH-extent, no-passing-candidate.

All 196 records were regenerated and gated on EK's ladder
(probe_ek.py + verify_ek.py / verify_band, LADDER_MODEL=s605,
FLASH_OF_RAW0 0x0810C000 as parameterised by EO and confirmed in
the tool source), probe in 4 sequential shards, verify batch-isolated
and sequential (batches of 40, fresh subprocesses, single-record
isolation reruns — EO's driver retargeted, one worker). No ledger
was touched; verdicts live in `adjudication-s605-regen.json`, probe
record in `results-s605-regen-full.json`, verify record in
`results-s605-regen-verify.json`, staged list in `staged-eu.json`.

## Outcome: 17 promotions of 196

- **1 C-byte, 16 C-semantic** — staged into `src/unassigned/` with
  Task EU proof headers (EO naming; `_s605` suffix on the 7 whose
  plain name was an S865/S705 staging of a different function).
  All 17 pass `arm-none-eabi-gcc -fsyntax-only` (Cortex-M4/Thumb).
- 179 stay asm with fresh evidence recorded per record.

Per EO original class:

| EO class | n | promoted | stay: INCONCLUSIVE | stay: FAIL | stay: other |
|---|---|---|---|---|---|
| inconclusive | 144 | 2 C-semantic | 141 | 0 | 1 PASS, coverage-downgraded |
| candidate-wrong | 52 | 14 C-semantic + 1 C-byte | 0 | 35 | 1 PASS, coverage-downgraded; 1 harness crash (no verdict) |

Notes on the three "other" stays:

- `0x082d09dc` (ex-inconclusive) and `0x081d75a2`
  (ex-candidate-wrong): the regenerated candidates PASS the
  extended differential but the coverage case set exercises only
  2/3 and 3/4 basic blocks respectively, so the ladder downgrades
  them to asm. They belong to the coverage-incomplete class now;
  steering/coverage work, not regeneration, is the follow-up.
  (0x081d75a2 is the same address that was ET's coverage-downgrade
  on S705 — on both models the defect is fixed and only coverage
  is missing.)
- `0x08343028` (ex-candidate-wrong): verify_ek/verify_band
  segfaults deterministically on this record (rc 139 in the batch
  run, in isolation, and in a standalone retry) — the EK/EO
  harness crash/hang class. No extended verdict could be produced;
  it stays asm pending a runner fix, recorded as NO-VERDICT in
  the adjudication entry (its probe-tier semantic FAIL is not the
  stay reason).

Net effect if the parent merges: S605 batch conversions
1,893 → 1,910 of 11,631 (735 C-byte + 1,158 C-semantic become
736 C-byte + 1,174 C-semantic).

## Route performance — free route materially better than in ET, paid still carried the winners

Generation used ET's minimal-session driver shape from the start
(one record per opencode session, input inlined, single file
write), adapted in place (`eu_drive.py`): route budget per the
brief — the free combo `openrouter-free-fallback` (Flint 1.1 free
→ GLM 5.3 free) gets ONE attempt per record, any failure goes
straight to the paid alias `~deepseek/deepseek-flash-latest`.
Two driver instances ran in parallel over disjoint seq ranges
(generation is network-bound); the per-attempt timeout was cut
180 s → 150 s after the first hours (ET's successful free sessions
completed in ~90–125 s; wedges burn the full timeout).

Attempts and successes logged in `route.jsonl` (a success =
candidate file written):

| route | attempts | files written |
|---|---|---|
| openrouter-free-fallback (Flint 1.1 free → GLM 5.3 free) | 213 | 79 |
| ~deepseek/deepseek-flash-latest (paid fallback) | 136 | 126 |

Route of the final accepted candidate per record (all 196):
paid DeepSeek 121, combo 73, not logged 2 (route-log appends lost
across VM restarts; the adjudication file carries the per-record
attribution, with "unknown" stated where the log line is gone —
the same honesty convention as ET).

Route of the 17 winners: paid 13, combo 3, unknown 1.

Comparison with ET: the free route produced a usable candidate
for 73/196 records (37%) against ET's ~1/3, and its success rate
per attempt was higher (79/213 ≈ 37% vs ET's 61/374 ≈ 16% across
its two free routes) — the one-attempt budget plus the minimal
driver from the start avoided most of ET's wedge costs. Paid
remained the reliable route (126/136 ≈ 93% per attempt) and
produced 13 of 17 winners. Late in the run the free pool hit the
account's daily free-model rate limit (GLM 429,
free-models-per-day-high-balance, 1000/day) — another reason the
paid fallback is structural, not incidental.

Three records (seqs 185/187/188) repeatedly failed inside the
driver on both routes (sessions hit the 150 s cap or exited
without writing); all three were produced by manual paid
minimal sessions with a longer leash and are marked as such in
route.jsonl (`manual: true`).

Quality fallout, all caught before gating: 11 of 196 first-pass
candidates failed the EF format checks (undeclared register
variables used as locals, a `#define JOIN` trick smuggling in
`__builtin_return_address`, a bare `fn(...)` call, syntax
errors). All 11 were regenerated through the same driver and the
final set passes the EF checks 196/196. No probe-time builtin
rejections this time (ET's `memset` case did not recur).

## Survivability notes

The VM/runtime restarted at least four times during the task.
Generation and both gating passes checkpointed per record and
resumed cleanly each time; the verify driver was relaunched twice
and the generation loops three times, with no verdict lost (the
batch-4 segfault records were recovered by the driver's isolation
protocol; only 0x08343028 never produced a verdict, above). The
opencode gateway allowlist fix from ET was verified present
before generation — no config change was needed. Compiler temp
files were pointed at a workspace directory (TMPDIR) throughout
gating, per EO's /tmp incident.

## Deliverables

- `decomp/cwork/adjudication-s605-regen.json` — per record: EO
  original class, route used, probe tier, ladder verdict,
  coverage figures.
- `decomp/cwork/results-s605-regen-full.json` (probe),
  `results-s605-regen-verify.json` (verify_band adjudications),
  `dispositions-s605-regen.json`, `staged-eu.json`.
- 17 staged sources in `decomp/src/unassigned/` with proof
  headers; all 17 pass `arm-none-eabi-gcc -fsyntax-only`
  (Cortex-M4/Thumb).
- Regenerated candidates in `decomp/cwork/s605-regen/` (196).
- Batch tree + drivers + route log:
  `~/workspace/freebuff-scratch/batch-s605-regen/` (driver:
  `~/workspace/freebuff-scratch/_eh/eu_drive.py`).
