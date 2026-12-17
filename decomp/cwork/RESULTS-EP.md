# Task EP — EJ's owed re-runs + hand-steering tranche over the coverage-partial remainder

Scope: (1) fresh standard-harness adjudication of the
10 records Task EJ could not re-run (its runs were
OOM-killed under a sibling tranche's shard probe);
(2) ~30 coverage-partial records, smallest-first by
ledger uncovered-block count, steering_synth first on
fresh blocks, hand steering for the residual. Relaxed
behavioural-equivalence standard, no assembly as a
resting state, every promotion individually verified
on a fresh run. Tool: cwork/tools/verify_ej.py,
extended in place (an EP_RECORDS registration, the
synth-ep case dir, two HAND corpora) — no new runner
minted. Verdicts live in adjudication-ep.json; the
ledger is untouched. Baseline at EJ integration:
286 C-byte + 462 C-semantic + 194 asm + 57
unattempted = 999.

## 1. Item 1 — EJ's 10 owed re-runs (all complete)

All 10 re-adjudicated fresh under verify_ej.py.
Every record: standard seeded differential PASS,
zero failures in every corpus (generic 148+96,
bespoke as listed in the payload). All stay asm
(coverage-partial) at these fresh figures:

- 0x082f94c0 — 5/34 (29 uncovered)
- 0x082388a0 — 9/59 (50)
- 0x0826c668 — 35/57 (22)
- 0x0820a0f4 — 6/34 (28)
- 0x081d8f20 — 31/57 (26)
- 0x082a3b30 — 25/58 (33)
- 0x08274788 — 9/36 (27)
- 0x081e87d8 — 21/50 (29)
- 0x08246728 — 21/61 (40)
- 0x081f0f90 — 15/74 (59)

The two records EJ flagged as retry-exhausted
(0x082f94c0, 0x082388a0, three OOM-killed tries each)
completed cleanly once memory freed: their EJ-era
non-adjudication was purely environmental, as EJ
suspected. One batch was itself killed mid-record by
a runtime restart (0x0820a0f4, no entry written);
the re-run is the verdict of record. No verdict in
this section rests on an interrupted run.

## 2. Item 2 — steering tranche: 2 promotions

- **0x0821cd68, 36/38 → 38/38. PROMOTED
  (C-semantic).** The two uncovered blocks are the
  wrap arms of two 16-bit counter increments. Gates
  probe-verified against the running original before
  the corpus was written (the first corpus draft had
  the type dispatch wrong — type 0x10, not 8, reaches
  the first counter): type 0x10 with halfword
  [0x1420733e] poked 0xffff takes 0x0821d040; type
  0x40 with halfword [0x1420733c] poked 0xffff takes
  0x0821d050 (the two counters are adjacent
  halfwords; r5's value at the second gate was read
  from the running original, not the literal pool).
  steering_synth produced 0 cases for this record;
  the --mine step gained 0. Bespoke corpus: 2 cases,
  zero failures; std PASS (128/128).
- **0x082204f0, 33/42 → 42/42. PROMOTED
  (C-semantic).** EC's cap-confirmed record (std at
  the declared 3,000,000 cap: PASS, 35 cases
  compared, identical). The 9 uncovered blocks fell
  to a 5-case formed corpus in verify_ej.py's HAND:
  the table-scan loop walked by ext_0820c214
  modelled nonzero ×4 (blocks 0x0822058c,
  0x0822055a), the allocator-returns-0 arm
  (0x082205b0), the [B+0x19] != 0 copy loop
  (0x08220728/0x08220736/0x0822074e/0x0822073e),
  and — after two compared-but-non-reaching drafts
  were corrected on the listing — the table-found
  path (ext_0820c214 -> 0 at r5 == 0, [sb+8] poked
  0, allocator modelled to a formed object) for
  0x082205e0 and 0x08220784. Bespoke: 5 cases, zero
  failures; generic 146+56, zero failures.

Stays with fresh EP figures (synthesis gains are
real but partial):

- **0x0820087c — 24/81** (baseline 3/81; synth
  +21 blocks; --mine +0). 57 uncovered.
- **0x08245c34 — 29/54** (baseline 3/54; synth
  +26; --mine +0). 25 uncovered.
- **0x0820cdbc — 7/232 baseline only.** Its
  --mine/synth phases were killed by a runtime
  restart and not re-run in this tranche; the
  baseline entry (std PASS, zero failures) is the
  adjudication of record. Plainly partial.

**Not yet adjudicated under EP (25 records):**
0x082341a4, 0x082e0348, 0x082065c0, 0x0823e4c0,
0x0825d5ec, 0x081e8c34, 0x0820a9b4, 0x081ffbf0,
0x0823f31c, 0x08249fe4, 0x082cd9a0, 0x08306904,
0x082446ee, 0x0829034c, 0x0829f684, 0x082aaf50,
0x08273e94, 0x08276204, 0x08263ec4, 0x082e10a4,
0x08215a38, 0x0824e6bc, 0x0826d85c, 0x08272e54,
0x08289610. Their ledger stay texts stand. The
per-record cycle (baseline → --mine → synth →
rerun, best entry kept) is mechanical and resumes
from adjudication-ep.json + cwork/synth-ep/.

## 3. Programme finding — band-era figures do not reproduce

The ledger's coverage figures for the band-era
"DOWNGRADED" records (0x0820087c 78/81, 0x08245c34
51/54, 0x0820cdbc 227/232) do NOT reproduce under
the current verify_ej chain: fresh baselines are
3/81, 3/54, 7/232. Those figures rested on band-era
corpora the current builders do not replay, and
the DZ-chain --mine step gained 0 blocks on both
records tried (its mined set came back empty).
steering_synth remains effective on fresh
territory (+21, +26 blocks above). Consequences:
(a) smallest-first ordering by ledger figures is
unreliable for this class — fresh baselines
re-measure every record anyway; (b) the
coverage-partial remainder is deeper than the
ledger figures suggest, and the named next step
for the class is recovering the band-era mined
corpora into the builder chain (or re-mining with
the band-era miner), not more synth.

## 4. Process / incidents

- verify_ej.py extended in place only: EP_RECORDS
  registration, SYNTH_DIRS += synth-ep, HAND
  corpora for the two promoted records. No shared
  machinery changed, so no programme-wide sweep
  was owed. steering_synth.py untouched.
- Two runtime restarts hit this tranche (the first
  owed batch mid-0x0820a0f4; the driver during
  0x0820cdbc's mine phase plus the first
  0x082204f0 W-corpus run). Every affected verdict
  was re-run fresh; the W run's interrupted first
  attempt wrote no entry and its re-run is the
  verdict of record (42/42).
- RAM stayed the binding constraint throughout
  (sibling S605 shards + an unrelated gradle build);
  runs were kept sequential, checkpointed per
  record into adjudication-ep.json.

## 5. Totals

Promotions: 2 (both C-semantic, both full
coverage, individually fresh-verified).
**286 C-byte + 464 C-semantic + 192 asm + 57
unattempted = 999** once the parent merges
adjudication-ep.json (15 entries: the 10 item-1
re-runs, 2 promotions, 3 stays with fresh figures;
record-diff should show c_conversion changes on
exactly those 15 records).
