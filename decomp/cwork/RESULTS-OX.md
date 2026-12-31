# RESULTS-OX — Task OX: what the C port and the Rust port each touched, analysed

Data work only. No standings, sources or packages changed. Every number below is
re-derived in one run from the sources listed in §0 and is reproducible from the
companion listing `port-coverage.csv` (11,650 main-ledger rows + 154 boot-track
rows, one per record). Where two sources disagree, the disagreement is reported,
not averaged away.

## 0. Sources and heads read

- `decomp/ledger.json`, `decomp/ledger-bootregion.json`, `decomp/census-s865.json`
  at origin/main `f17cbfc173c389abe30bb12e84a0ade081fb6970`.
- `decomp/cwork/nb-benchmarks-snapshot6.csv` (666 rows) at the same head.
- `decomp/cwork/nx/nx-master-account.csv` (665 rows) at the same head.
- NX-2 account (branch `nx2-validation`), NX-OA and NX-OI accounts
  (branch `nxoa-validation`) — read from their standing worktrees.
- JV4 placement: `decomp/cwork/jv4/placed-a.json`, `placed-b.json`,
  `RESULTS-RELOCATION-JV4.md` at branch `jv4` tip `0cef96d89`.
- Audio attribution: `decomp/cwork/nc/nc-audio-census.json` (135 AUDIO verdicts).

## 2g. PLAIN-LANGUAGE BREAKDOWN — what was optimised, area by area, and how you'd notice

Written to be lifted as-is. Areas come only from evidence: the audio census's
own categories, the named connection-handling (handover/role) cluster, the boot
track, and the MagicPairing module. Everything that cannot be attributed from
evidence sits in the last row, counted, not guessed into a nicer label.

| Area (plain words) | Functions | In C | In Rust | In v7 |
|---|---|---|---|---|
| Sound — control and processing | 100 | 83 | 67 | 16 |
| Sound — link to the DSP chip | 17 | 13 | 10 | 1 |
| Microphone input | 7 | 4 | 4 | 0 |
| Sound — codec (encode/decode) | 7 | 6 | 5 | 1 |
| Sound — output stage | 3 | 2 | 0 | 0 |
| Noise cancelling (microphone) | 1 | 0 | 0 | 0 |
| Bluetooth connection handling | 5 | 5 | 3 | 1 (+ the drop fix, below) |
| Pairing (MagicPairing) | one module, not a census function | yes (original) | yes (rewritten) | yes |
| Starting up (boot) | 154 | 134 | 0 | 0 (boot untouched by v7) |
| Everything else (internal plumbing — area not recorded) | 11,088 | 7,333 | 577 | 152 |

**Sound — control and processing (100 functions).** These run the audio
pipeline's control side: setting up streams, gains and processing blocks.
Two-thirds are now Rust ports, 16 of them ship in v7, and the whole group got
the per-function compiler tuning. *How you'd notice:* You wouldn't notice
anything. Each port was machine-checked to produce exactly the original's
results; the tuning makes the measured set cheaper (the audio group's Rust
executions drop from 971,579 to 341,764 executed instructions across the
benchmark cases), and that saving is real but far below anything an ear could
detect — it is headroom, not a sound change. Evidence: emulation and harness
proof only.

**Sound — link to the DSP chip (17).** The messengers between the main
processor and the chip that does the heavy audio maths. *How you'd notice:*
You wouldn't notice anything: same messages, same results, cleaner code.
Evidence: emulation only.

**Microphone input (7), codec (7), output stage (3), noise cancelling (1).**
Small groups, partly converted, almost nothing placed in v7 yet — the single
ANC-microphone function is still assembly only. *How you'd notice:* You
wouldn't notice anything; where a port exists it reproduces the original
exactly, and most of this area has not been touched at all. Evidence:
emulation only.

**Bluetooth connection handling (5 functions, plus the fix).** This is the one
area with a change aimed at something you can feel. Three of the five
handover functions are Rust ports (internal only). The fix itself is in the
role-adoption code: a lone bud was finalising a partner-role change from a
local guess, with no partner present, and tearing its own connection down.
*How you'd notice:* You're using one bud on its own. You put it in your ear —
and it no longer drops the connection and reconnects a second later. Before
v7, that drop is the bug you reported; the fix removes the step that caused
it. Evidence level, stated plainly: the fix is proven in scenario testing in
the emulator, on the exact bytes v7 ships. The noticing itself can only be
tested on real hardware — nothing has been flashed.

**Pairing — MagicPairing (one module).** The custom pairing code was rewritten
in Rust and passes the full feature test suite identically on all three
models (93 of 93 checks, three times over). *How you'd notice:* You wouldn't
notice anything: pairing behaves exactly as before; only the language the
code is written in changed. Evidence: emulation/feature harness.

**Starting up — boot (154 functions).** 134 of the 154 boot functions were
rewritten in C on their own track; none are Rust ports, and v7 does not
change the boot region (its boot trace is instruction-identical to stock).
*How you'd notice:* You wouldn't notice anything: the buds start exactly as
stock starts them. Evidence: emulation.

**Everything else — internal plumbing (11,088 functions; area not recorded for
each one).** Protocols, drivers, data handling, system services — the sources
do not record a user-facing area for these, so they are counted here honestly
instead of being labelled by guesswork. 7,333 are in C, 577 are Rust ports,
152 ship in v7. This bucket also holds most of the audit's correctness fixes:
a family of defects where a converted function returned early instead of
making its final call, skipping whatever that call did. *How you'd notice:*
You wouldn't notice anything in normal use — the fixed functions now do the
full job the original did. You would only ever have noticed the old defect
if a skipped final step caused a visible glitch, and no specific symptom was
ever tied to one. The one honest exception in this bucket runs the other
way: in the older v5 build, some of those defective functions shipped; v7's
difference is that they are fixed or absent. Evidence: emulation and harness
proof only.

**Performance, in noticing terms, for the whole build:** the placed set's
Rust code executes 26.0% fewer instructions and its C code 39.1% fewer than
before the tuning (JV4's measurement on the shipped set). Translated
honestly: you wouldn't notice. The savings are real in the counts and they
buy headroom and battery in principle, but no single saving is anywhere near
a delay a hand or an ear could feel, and no wall-clock time on real hardware
has ever been measured.

## (a) The overlap table — who touched what

Denominator: 11,228 active main-image records (11,650 ledger rows − 422
dissolved). Boot track (154) separate, below.

| Population | Count | % of 11,228 |
|---|---|---|
| In C (C-semantic 7,424 + C-byte 17, census convention) | 7,441 | 66.3% |
| Ported to Rust | 666 | 5.9% |
| Both (in C **and** ported to Rust) | 666 | 5.9% |
| C only (in C, no Rust port) | 6,775 | 60.3% |
| Rust only (ported, not in C) | **0** | 0% |
| Neither (assembly-only) | 3,787 | 33.7% |
| Dissolved (not functions; outside the denominator) | 422 | — |

Structural fact, with its count proof: **every Rust port stands on a C
conversion.** The derivation checked all 666 ported records against the
ledger: the set of records that are ported but not in C is empty
(`ported_without_c = []`). A Rust port is a second implementation of a C
conversion, never a first touch.

Counting-convention note (a real source disagreement, kept visible): the
ledger's form field reads "C-semantic" for 7,446 active rows, five more than
the 7,441 headline. The five extra rows carry the form
`C-semantic (out-of-census)` (0x081e64c0, 0x0824fe24, 0x08252600, 0x0825cdb4,
0x08263b0c) — conversions of records outside the census population. The
programme headline counts them on the not-converted side (7,441 in C /
3,787 not in C); the ledger form field counts them as C. The CSV keeps the
ledger's form verbatim, so a raw count of the CSV's `in C` rows gives 7,446;
both figures are stated here rather than reconciled silently.

The Rust count itself has two layers, both reported: 665 records carry a
`.rs` source reference in the ledger; snapshot 6 lists 666 rows. The 666th
is 0x081e672c, a port that exists in the benchmark population without a
ledger source reference (see §f).

Boot track (own ledger, own denominator):

| Population | Count | % of 154 |
|---|---|---|
| In C (C-semantic 125 + C-byte 9) | 134 | 87.0% |
| Assembly-only | 20 | 13.0% |
| Ported to Rust | 0 | 0% |

Derivation: count of `c_state`/`rust_state` over the CSV rows; forms counted
from the ledger `c_conversion.form` field verbatim.

## (b) Coverage by region (64 KiB address banks of the app segment)

The ledger records no subsystem field per record; the grouping the data
supports is the address bank. Audio is broken out separately in §2g from the
audio census (the one functional attribution the sources record).

| Bank | Records | In C | % C | Rust ports | % Rust |
|---|---|---|---|---|---|
| 0x081c | 236 | 172 | 72.9% | 108 | 45.8% |
| 0x081d | 525 | 425 | 81.0% | 35 | 6.7% |
| 0x081e | 540 | 373 | 69.1% | 24 | 4.4% |
| 0x081f | 558 | 393 | 70.4% | 27 | 4.8% |
| 0x0820 | 420 | 329 | 78.3% | 23 | 5.5% |
| 0x0821 | 427 | 314 | 73.5% | 30 | 7.0% |
| 0x0822 | 295 | 202 | 68.5% | 17 | 5.8% |
| 0x0823 | 446 | 317 | 71.1% | 29 | 6.5% |
| 0x0824 | 457 | 333 | 72.9% | 23 | 5.0% |
| 0x0825 | 546 | 382 | 70.0% | 31 | 5.7% |
| 0x0826 | 422 | 301 | 71.3% | 20 | 4.7% |
| 0x0827 | 430 | 317 | 73.7% | 19 | 4.4% |
| 0x0828 | 546 | 438 | 80.2% | 59 | 10.8% |
| 0x0829 | 471 | 392 | 83.2% | 25 | 5.3% |
| 0x082a | 521 | 285 | 54.7% | 31 | 6.0% |
| 0x082b | 443 | 266 | 60.0% | 24 | 5.4% |
| 0x082c | 290 | 180 | 62.1% | 14 | 4.8% |
| 0x082d | 401 | 281 | 70.1% | 36 | 9.0% |
| 0x082e | 226 | 166 | 73.5% | 15 | 6.6% |
| 0x082f | 119 | 60 | 50.4% | 8 | 6.7% |
| 0x0830 | 721 | 466 | 64.6% | 4 | 0.6% |
| 0x0831 | 448 | 27 | 6.0% | 0 | 0% |
| 0x0832 | 289 | 10 | 3.5% | 0 | 0% |
| 0x0833 | 322 | 208 | 64.6% | 10 | 3.1% |
| 0x0834 | 411 | 258 | 62.8% | 12 | 2.9% |
| 0x0835 | 333 | 216 | 64.9% | 18 | 5.4% |
| 0x0836 | 385 | 335 | 87.0% | 24 | 6.2% |

The unevenness is the story: bank 0x081c (segment head, the sim-render and
audio-heavy region) is 45.8% Rust-ported while most banks sit near 5%;
banks 0x0831 and 0x0832 are nearly untouched by either port (6.0% and 3.5%
in C) — the conversion frontier is geographic, not uniform. The audio
subset against the whole: 135 audio functions, 108 in C (80.0%), 86 ported
(63.7%) — audio is far ahead of the 66.3% / 5.9% programme averages
because it was worked as its own line (Programme NC).

Derivation: bank = address >> 16 over the CSV rows; audio from the census
join in the CSV's `audio_class` column.

## (c) Coverage by validation state

The independent audit programme (NX and its successors) examined the Rust
pool and its C twins. It did not examine the other C conversions; their
audit state is "not recorded" and is stated as such, not filled in.

Rust ports (666), latest verdict per record (later audits supersede):

| Verdict | Count | Source |
|---|---|---|
| Validated | 505 + 44 + 40 + 5 = 594 | NX plain; NX-2 (of the fixed 60); NX-OA (of the rescued 48); NX-OI (of OI's fixes) |
| Validated with residue (named) | 35 + 15 = 50 | NX; NX-2 |
| Validated after conviction and fix, re-validated | 1 | 0x082d4e24 (OE fix, OE-CHECK) |
| Failed at NX, fixed by OC, in the validated rows above | (60 of the 77) | OC/NX-2/OE-CHECK |
| Failed at NX, **not** fixed — pulled or blocked | 17 | OC: 16 pulled + 1 blocker (0x082d4b00) |
| Not validated at NX-OA, fix written, missing leg named | 3 | OI's pulls (formed-state/full-image leg owed) |
| No audit verdict recorded | 1 | 0x081e672c (byte-check only population) |

(The rows partition the 666: 594 + 50 + 1 + 17 + 3 + 1 = 666.)

C conversions (7,441 census-convention): 666 of them are the twins of the
Rust pool and carry the verdicts above (the audits judged C and Rust
together; NX's root-cause finding was that the convicted defects were
C-conversion defects the ports inherited — zero RS-vs-C divergences in
75,374 comparable fuzz cases). The remaining 6,775 C conversions have **no
independent audit verdict recorded** in the sources — they stand on their
conversion gates, and this table does not upgrade that to "validated".
Boot track: no NX-class audit; verdicts not recorded.

Derivation: `validation` column of the CSV, composed latest-first
(NX-OI > OE-CHECK > NX-2 > NX-OA > NX); counts summed from that column.

## (d) Placement — where the ports actually ship

Of the 666 Rust ports:

| Placement | Count |
|---|---|
| In v7 Artefact A, in-span | 116 |
| In v7 Artefact A, relocated | 54 |
| In v7 Artefact B only (extended variant) | 1 |
| Not in v7 | 495 |
| — of which placed in v5 but dropped from v7 | 54 |
| — of which never placed in v5 or v7 | 441 |
| **Total** | **666** |

Cross-cut: 47 of the 495 are the records JV4 names as validated but
unplaced (the 46 of RESULTS-RELOCATION-JV4 plus 0x0822f010, named in
RESULTS-JV4); the rest of the 495 were simply never chartered for
placement in this generation. The 54 dropped from v5 are the convicted,
pulled, or guard-displaced records — v5's set does not carry forward by
default.

JV4's shortfall split for its 46 (from RESULTS-RELOCATION-JV4): 42 fit no
in-segment cave fragment (post-rescue pool 6,815 B in 181 fragments, largest
118 B, blobs up to 576 B) and 4 cleared nothing on cave size; their route is
the extended-segment block build. 0x0822f010 is separately named by JV4 as
never in any placed set (it is validated — NX-2 — and was the pool's one
fuzz conviction, fixed RS-side by OC). Extraction note: a regex over
RESULTS-RELOCATION-JV4 yields 47 addresses in the ported-unplaced set, one
more than the 46 JV4 names — the extra is the control record 0x0834615c,
which that file mentions as a reference, not as an unplaced entry; it is
counted in the 448 below, and the table's 47 is the named 46 plus
0x0822f010 (named in RESULTS-JV4 itself).

v5 comparison: 150 of the 666 were placed in v5; 54 of those 150 are not in
v7 (convicted, pulled, or displaced by the stricter guard), and v7's 170
include 74 records v5 never placed.

Derivation: `placed_v7` and `in_v5` columns of the CSV (JV4 placed-a/b JSON;
NX account's `in_v5_placed`).

## (e) Performance summary (snapshot 6, recipes before → after)

Seconds are instruction counts ÷ 208 MHz at CPI 1.0 — lower-bound
estimates, emulator-side; ratios exact. Population: the 588 records NY
measured comparably (OC's 77 excluded by NY's own design, their after-cells
marked; 0x081e672c unmeasured). This run's sums reproduce NY's published
snapshot-6 aggregates exactly (C 0.55323 → 0.29295 s; Rust 0.27543 →
0.08059 s), which is the cross-check.

| Group | n | C before | C after | C Δ | Rust before | Rust after | Rust Δ |
|---|---|---|---|---|---|---|---|
| All comparable | 588 | 0.55323 s | 0.29295 s | −47.0% (faster) | 0.27543 s | 0.08059 s | −70.7% (faster) |
| Frame-zero family (snapshot-6 class `sim-render-frame`) | 85 | 0.17320 s | 0.08992 s | −48.1% | 0.00071 s | 0.00059 s | −17.1% |
| Ordinary remainder | 503 | 0.38003 s | 0.20303 s | −46.6% | 0.27472 s | 0.08000 s | −70.9% |
| Audio subset (audio-census ∩ comparable) | 77 | 0.15137 s | 0.07905 s | −47.8% | 0.00467 s | 0.00164 s | −64.8% |

Honesty split, as it stands in NY and reproduced here: the aggregate deltas
are dominated by the harness frame-zero preamble getting cheaper under the
new recipes (NY: 98.8% of the Rust delta, 99.8% of the C delta), not by the
ported code itself; on the ordinary remainder with no frame-zero preamble,
NY's per-record figures are C −2.92% and Rust −14.49% (medians near 1.0 —
a typical individual port is about even with its C twin). Two definitional
disagreements are recorded, not smoothed: NY's "frame-zero family" counts
267 records by a harness-preamble definition, while snapshot 6's own class
column marks 93 `sim-render-frame` rows (85 comparable) — the table above
uses the CSV column so it reproduces from the listing; and NY's audio
subset is 73 where the audio-census join here gives 77 comparable.

Derivation: sums of the CSV's `c_before/c_after/rs_before/rs_after`
columns over the stated subsets; seconds = insns / 208,000,000.

## (f) Named exceptions and source disagreements

- **The 3 standing non-ports** (in C, port attempted, blocked, standing):
  0x08209d9c (unregistered callee), 0x082f7ec0 (coverage-partial baseline,
  8 of 12 blocks), 0x08223954 (harness geometry; re-attempt only under
  changed geometry). All three read `not ported` in the CSV.
- **The boot convict** 0x081cbf6c: its Rust port is gate-proven at its own
  extent (NX class VALIDATED-WITH-RESIDUE in the CSV) but carries a
  **standing placement refusal** — its audited span (80 B) overshoots its
  30 B census span onto live boot-path bytes. Record-level validation and
  placement refusal coexist; JV4 honoured the refusal (`placed_v7 = no`).
- **0x081e672c**: the 666th port. Present in snapshot 6's population and in
  JV4's accounting; the ledger carries no `.rs` source reference for it and
  no audit verdict is recorded. Counted as ported (snapshot 6 is the
  source), flagged here because the ledger disagrees by omission.
- **The 5 out-of-census C rows** (§a): ledger form says C-semantic;
  programme headline counts them outside the 7,441. Named in §a.
- **0x0822f010**: validated (NX-2, after OC's RS-side fix of the pool's one
  fuzz conviction) yet never placed in any candidate, named as such by JV4.
- **Snapshot-6 definitional splits** (§e): frame-zero family 267 (NY text)
  vs 93 (CSV class column); audio subset 73 (NY) vs 77 (census join here).
- **MagicPairing** is a module, not a census record: it has no row in the
  CSV and no count in any table above; its Rust rewrite is reported in §2g
  at module level only.

## Deliverables

- `port-coverage.csv` — the full per-function listing (11,650 main rows +
  154 boot rows) with the header block stating sources, heads and the area
  rule, in the goal's files.
- This file, on branch `ox-analysis`.

Token-savers: rtk 5 calls, ctx 2 calls
