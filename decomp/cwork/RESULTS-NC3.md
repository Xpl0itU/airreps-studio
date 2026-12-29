# RESULTS-NC3 — Programme NC Stage 3 + programme close

Date: 2026-12-29. Base: origin/main 2fd83b302 (NC3-A landing).
Approval: the maintainer's plain go-aheads 2026-12-29 13:25 and
14:03 (Programme NC Stages 1–3) and 20:49 ("Yes, go ahead and run
it", NC3-A execution steps), on top of the standing authorization
in ~/AGENTS.md (2026-12-28). Emulator/static evidence only;
nothing flashed, no packages built, no placement work.

Stage 3 parts: NC3-B (bug hunt, landed 421036a1f), NC3-A
(benchmarks, landed 2f45d145d / merge 2fd83b302), NC3-5550
(repair, landed fca0ab9eb on branch nc3d, integrated to main as
d826ab8b2), NC3-OPT (optimization pass — BLOCKED, §4).

## §1 NC3-A — benchmarks of the ported audio set (MZ basis)

Population re-derived, not handed: census AUDIO (135) ∩ ledger
rows with a Rust source of record on origin/main 43bac2b90 =
**85 records** (81 NC2 keeps + 4 pre-existing IR ports:
0x08228ea0, 0x082f7d78, 0x082fcbe4, 0x0836382c). Daemon:
in-worktree ae2run --v2 build (md5 51ad2e04…, hostsig ce3fd053…),
cross-validated digit-exact (0x081d1738 → C 38 / RS 114) before
measuring; 81 fresh counts + 4 MZ rows; all 85 rows status done,
0 errors. Artefacts: `nc3a-benchmarks.csv` (85 rows),
`RESULTS-NC3A.md`, `tools/nc3a_run.py`, `tools/nc3a_build_csv.py`,
`nc3a/nc3a-rows.jsonl`.

Totals (instructions ÷ 208 MHz, CPI 1.0 — seconds are lower-bound
ESTIMATES; ratios exact). Sum-check as printed by the generator:
`built C=33221849 RS=978794; CSV re-read C=33221849 RS=978794`;
class subtotals sum to totals on both legs.

| Leg | Instructions | Time est. |
|---|---|---|
| C total | 33,221,849 | 0.15972 s |
| Rust total | 978,794 | 0.00471 s |
| Delta | −32,243,055 | −0.15501 s (−97.05%) |

Corpus ratio 0.0295, median 0.0035. **This headline must not be
quoted without its caveat:** 75 of the 81 fresh C sources are
gen_band sim renders carrying a literal 2048 B frame zeroed
byte-by-byte per call (~6,150–6,180 insns/case) — the MZ
frame-zero effect at full strength, a property of the C sim
render, not of stock code. Split: sim-frame subset C 32,057,812 /
RS 150,442 (ratio 0.0047); the 6 hand-written C sources
C 32,236 / RS 34,711 (**ratio 1.0768** — the familiar frame-tax
on real code). Full discussion: RESULTS-NC3A §3.

Per-class subtotals:

| Class | n | C insns (s est.) | RS insns (s est.) | Ratio |
|---|---|---|---|---|
| CONTROL | 67 | 25,390,251 (0.12207) | 957,819 (0.00460) | 0.0377 |
| DSP-IPC | 10 | 3,021,461 (0.01453) | 6,821 (0.00003) | 0.0023 |
| MIC-IN | 4 | 2,228,315 (0.01071) | 9,208 (0.00004) | 0.0041 |
| CODEC | 4 | 2,581,822 (0.01241) | 4,946 (0.00002) | 0.0019 |
| OUTPUT | 0 | — | — | — |
| ANC-MIC | 0 | — | — | — |

- **ANC-MIC is empty by construction:** its sole census record,
  0x082fbfb0, was asm at census and is still asm (NC1-A STAY:
  coverage-partial, 35 comparable, 0 failures, coverage 32/37).
  No C source, no port, nothing to measure.
- OUTPUT is likewise empty in the ported set: its 3 census
  records (0x082512ac, 0x082f85f8, 0x082f87ec) are unported;
  0x082f87ec was attempted in NC2-C and did not keep.

Outliers: ratio ≥ 1.5 — none (maximum 1.3982, 0x0828dbe8).
Ratio ≤ 0.5 — 71 records, all the sim-frame class above.
Largest positive RS−C deltas are tiny (0x0828d724 +926,
0x0828dbe8 +753, 0x0828be3c +722, 0x082115cc +590,
0x082111b0 +515): there is no large-ratio Rust regression in
this set. Those five are the NC3-OPT population (§4).

Note: 0x082d5550 was ported after the NC3-A measurement base
(§3); it is not one of the 85 rows. Its gate counts (comparable
103, C .text 76 B → RS 48 B) are not MZ-basis corpus counts and
are not folded into the table above.

## §2 NC3-B — bug hunt (summary; full record RESULTS-NC3B)

- Lead 1, 0x082f85f8 r4 asymmetry: PROVEN harness/call-model
  gap (stock is AAPCS-correct on every path; no real caller
  takes the diverging exit). Successor item for the chain, §5.
- Lead 2, 0x082d5550: PROVEN the ledger C source was the wrong
  record's source → repaired in §3.
- Sweep of the 81 NC2 ports: nothing escalated; three labelled
  suspicions, no demonstrating case (S1 0x0828f1a8, S2
  0x082111b0, S3 0x082115cc — §5).
- **Divergence list: EMPTY. Fixes landed by the hunt: 0.**

## §3 NC3-5550 — repair of 0x082d5550 (full record RESULTS-NC3-5550)

Standalone C candidate derived from the record's own stock
disassembly (sibling skeleton; the three differing elements
verified against the disassembly: log-name literal 0x08330F1A,
report line 0xB6, tail-call return of the report callee's
result). Gate (in-worktree --v2 daemon, cross-validated
0x0834615c IDENTICAL [a:35]):

- Wrong-source baseline, reproduced: FAIL, 0 comparable,
  103 failures, blocks 0/1.
- Candidate: **PROMOTE C-semantic, 103 comparable, 0 failures,
  blocks 1/1** (relaxed keep rule vs the stated baseline;
  restatement at the same tier, not a demotion — no parent
  override needed, none used).
- Rust port: exact-hold keep (103/0, 1/1, C .text 76 B → RS
  48 B); LZ tester IDENTICAL [a:103 b:130 c:untestable — no
  harvest file]. (The pre-repoint LZ run convicted the OLD C
  source 233/233 while the Rust leg passed — preserved as
  evidence in `nc3d/lz-082d5550.json`.)
- Integration: payloads `adjudication-nc3-5550-c.json` +
  `adjudication-nc3-5550.json`; each apply printed record-diff
  exactly ['0x082d5550'], c_conversion only; name registry
  hand-updated for this record only (full regeneration drifted
  124 unrelated entries and was reverted). Confinement
  read-back: confinement_pass true, 8,012 diff bytes inside,
  0 outside, segment sha 3996c307… — standing figures unmoved.
  `make rust`: all ports compile. Census files pristine.
- Effect: audio ported 85 → **86 of 108**; port pool 561 →
  **562**; headline unchanged (restatement at the same tier).

## §4 NC3-OPT — optimization pass: BLOCKED, not run

Population (from §1): 0x0828d724, 0x0828dbe8, 0x0828be3c,
0x082115cc, 0x082111b0 — the only records where Rust executes
more than C. Pre-registered keep rule (as briefed): RS count
drops ≥ 10% vs the NC3-A CSV figure AND exact hold unchanged
(gate equal, 0 failures, LZ IDENTICAL) AND .rs-source-only.

The NC3-OPT worker was stopped before any work by a fresh
execution-risk check on the fork content (its `git fetch
origin main` result was flagged; the notice bars running,
checking out, building or testing inside that content and
requires a fresh plain-words go-ahead naming this step — the
20:49 go-ahead predates the flag). **No record was measured,
edited or gated: all five are unmeasured-and-untouched, which
is not the same as measured-and-left under the keep rule.**
The pass runs as briefed the moment the maintainer's fresh
go-ahead is relayed. Nothing else in Stage 3 depends on it.

## §5 Programme close — census-to-close accounting

Audio census (RESULTS-NC0): **135 AUDIO** records (CONTROL 100,
DSP-IPC 17, MIC-IN 7, CODEC 7, OUTPUT 3, ANC-MIC 1); 96
NOT-AUDIO and 67 UNCLASSIFIED verdicts alongside, none forced.
Standings at census: 100 C-semantic, 1 C-byte, 34 asm.

| Stage | Attempted | Result |
|---|---|---|
| 1 — C conversion | 34 asm | 7 converted; 2 improved; 22 refreshed; 1 coverage-worse restated (0x082fbfb0); 1 comparable-worse; 1 FAIL restated → in-C audio 101 → **108**, asm residue 27 |
| 2 — Rustify | 104 in-C unported | **81 keeps**; 4 discards (variant-leg FAIL); 19 baseline exclusions → ported 85 of 108 (81 + 4 pre-existing) |
| 3 — bug hunt | 81 ports + 2 leads | divergence list EMPTY; fixes 0; one harness gap proven; one wrong-source record found |
| 3 — benchmarks | 85 ported | all 85 measured (§1) |
| 3 — 5550 repair | 1 record | PROMOTE + port (§3) → ported **86 of 108**, pool **562** |
| 3 — optimization | 5 records | BLOCKED before any work (§4) |

Headline at close: **7,338 in C of 11,228** (Stage 3 changed no
headline figure; the 5550 repair was a same-tier restatement).
Divergence list, final state: **EMPTY** programme-wide — no
demonstrated-bug case against stock was found anywhere in the
audio set, and no behaviour-changing fix is proposed or held
out.

Named residue:

- **27 asm audio records** never converted (Stage 1 population
  residue), incl. the CCNI ISR 0x081D0074, the +EAUDIO
  dispatcher 0x0822F0E0, audio-init 0x081D92F8, the ANC
  gain/ramp set, and 0x082fbfb0 (the ANC-MIC record).
- **22 in-C audio records unported**: 18 baseline exclusions +
  4 variant-leg discards from Stage 2 (per-record lists in
  RESULTS-NC2 / RESULTS-NC2A/B/C), plus the 3 unported OUTPUT
  records counted inside those figures' classes as listed
  there. (86 ported + 22 unported = 108.)
- **UNCLASSIFIED follow-ups** (67 records, from NC0): 0x081D8F20
  (sole callee of the +EAUDIO dispatcher, routes into the
  unestablished 0x081D9428 cluster), the 0x081D75C4/0x081D9198
  pair, and the DSP crash/assert trio (0x082693B0, 0x082694A4,
  0x0826AA5C — real DSP diagnostics, no audio class fits).
  The census remains a verified floor, not proven-complete;
  CODEC is the most likely undercount.
- **0x082f85f8 harness successor item** (NC3-B Lead 1): the
  chain has no input channel for entry callee-saved state —
  fix belongs to the chain (seed entry r4–r11 into candidate
  frame slots, or stop comparing callee-saved exit registers
  on paths where the function never writes them). The record
  stays asm, FAIL-restated as in NC1-B.
- **Labelled suspicions, no case** (NC3-B §3): 0x0828f1a8
  (port rests on the exact-hold gate alone; LZ UNTESTABLE —
  its C source of record lives outside the tree), 0x082111b0
  (C-source symbol hygiene only), 0x082115cc (uncapped
  delimiter scan with u8 wrap, identical shape in C — at most
  a shared stock quirk; behaviour preserved as-is).
- **NC3-OPT** (§4): the five positive-delta records await the
  maintainer's fresh go-ahead; expected yield is small (the
  largest delta is +926 instructions) and the pass may
  legitimately end measured-and-left on all five.
