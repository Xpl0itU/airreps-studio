# RESULTS-KQ — audit of standings resting on the Python paths JR closed (U1–U3)

Task KQ answers the historical question JR left open: JR proved by
execution that three side paths could adjudicate outside the ae2run
daemon (RESULTS-JR §3) and closed all three. Does any standing in
`decomp/ledger.json` rest on one of them?

**Headline: yes — 17 standings, all convicted by daemon
re-adjudication. 1 audited standing stands. The U1 class is empty
as far as the artefacts can show, with the bound stated in §4.**

All re-adjudications ran on the daemon route only (verify_band /
fw_opt_driver_rs in default daemon mode; no ground-truth env
anywhere — the 13 `classify_frame_address` refusals in the run
logs are positive proof daemon mode was active). Run artefacts:
`decomp/cwork/kq/` (merged inputs, outputs, logs). The ledger was
not touched.

## 1. Census (deliverable, regardless of outcome)

### U2 — `verify_band.classify_frame_address` (frame-address caveat)

Method: the literal tier string in the era payloads + the
acceptance narrative in ledger proofs + the raw tier in
results-band2.json. The 12 Task AR records below carry payload
adjudications `confirmed C-semantic (frame-address caveat)`
(adjudication-band2.json; 4 of them re-confirmed identically in
adjudication-band2-b.json), ledger proofs narrating the sole
divergence as r0 = the function's own frame address at a constant
delta, and a raw band2 tier of **asm** (`case 0: r0 differs`) —
the promotion from the raw tier to the standing is exactly the
classifier's act. A 13th row, 0x082779e0, names the caveat class
in its ledger proof and was promoted by Task DN through
verify_dn.py, which calls the same classifier (JR §3 U2).

| address | delta | address | delta |
|---|---|---|---|
| 0x08215634 | 0x410 | 0x082773ec | 0x410 |
| 0x08271d2c | 0x418 | 0x08277a68 | 0x418 |
| 0x08272034 | 0x408 | 0x08277cfc | 0x408 |
| 0x08272dc8 | 0x410 | 0x08277d68 | 0x408 |
| 0x08273cdc | 0x410 | 0x08296654 | 0x408 |
| 0x08277240 | 0x410 | 0x08296680 | 0x408 |
| 0x082779e0 (DN) | +4 | | |

Census count: **13 rows**, all standing C-semantic.

### U3 — `fq_steer` Python strict compares

Method: RESULTS-FQ §2.4 names the complete fq_steer population —
10 coverage-partial records, 5 confirmed, 5 stayed — and
adjudication-fq-steer.json carries the emitted confirmations
(`confirmed C-semantic (FQ steering: …)`), whose steered cases
were strict-compared by the Python paths JR closed. No ledger
proof text mentions fq_steer (the FQ proofs read
`emulator differential (verify_ej.py): see source header`); the
provenance lives in the payload + the source headers (e.g.
app_fn_081cfd7c.c: "Steering: directed cases covered the blocks
the standard sweep missed; every steered case strict-compared
equal").

Confirmed by fq_steer (the census): **0x081cc090, 0x081cfd7c,
0x082547d4, 0x0835f164, 0x08364400** — 5 rows.

The 5 fq_steer stays do NOT rest on it: 0x0825d024, 0x0827e08a,
0x082e5fbc were later promoted by Task GU on the wired daemon
(their standings rest on GU); 0x082d0ab0 and 0x082d0b84 stand asm.

### U1 — `ae2run_probe` Python fallback (via fp_probe / probe_fn_rs)

Census: **0 enumerable rows.** The fallback produces tier text
identical in form to daemon tiers, so per-record firing is not
recoverable from any artefact (proofs, results files, payloads).
What the artefacts do show is structural: every tranche that used
fp_probe as its probe stage merged standings from a subsequent
verify step, never from the probe tier alone — FP ("fp_probe…,
then the chain"), FQ (winners "went to verify in the same pass"),
FR ("fp_probe, verify-confirmed"), GE, GX, GY, GZ, HD (probe
wired to the daemon; standings from the chain). A fallback firing
could at most have influenced which candidate was tried; the
standing's proof in every case is the verify adjudication. JR's
U1 demonstration record, 0x081e4e00, is not impugned: its standing
is a Task AR verify_band adjudication that predates the daemon
era entirely. The residual risk is bounded, not zero — see §4.

## 2. Re-adjudication — per-row outcomes

### U2: 13 of 13 CONVICTED (daemon FAIL)

verify_band, daemon mode, standing candidate, gcc13@-Os
(`cwork/kq/u2-out.json`, `u2dn-out.json`): every record's
extended differential FAILs at case 0 with the identical
frame-address divergence the era recorded (orig/cand r0 values
match results-band2.json byte-for-byte, e.g. 0x08215634 orig
0x20007FE0 cand 0x20007BD0; 0x082779e0 orig 0x20007FE0 cand
0x20007FDC, delta +4). The classifier refused in daemon mode on
all 13 (logged). Tool output for each: `DOWNGRADED to asm`.
The daemon-proven tier is the raw era tier: **asm**.

### U3: 4 of 5 CONVICTED (daemon proves a lower tier); 1 STANDS

verify_band, daemon mode, standing candidate, gcc13@-Os
(`cwork/kq/u3-out.json`): all four C records prove semantic PASS
with the extended differential PASS (128 seeded cases identical)
but **coverage-partial** — in each case exactly the one block
fq_steer had covered stays unexercised:

| address | daemon blocks | steered block (FQ payload) |
|---|---|---|
| 0x081cfd7c | 8/9 | 0x081cfd84 |
| 0x082547d4 | 2/3 | 0x082547d8 |
| 0x0835f164 | 5/6 | 0x0835f172 |
| 0x08364400 | 3/4 | 0x08364408 |

Post-JR, a steered confirmation cannot be produced in daemon
mode at all (strict_compare refuses; fq_steer fails closed, JR
T7), so the standings' full-coverage confirmations are not
reproducible by the daemon route. Tool output for each:
`DOWNGRADED to asm`. Daemon-proven tier: coverage-partial
(semantic PASS at the blocks above). The payload carries the
demotion in the programme's stay shape (asm + the daemon figures
in the reason, the HG precedent); the alternative shape —
C-semantic retained with a coverage-partial caveat (the HM
precedent) — is the parent's integration choice, and the figures
above are what either shape must carry.

0x081cc090 **STANDS**: its current standing is a Rust port whose
proof is Task IV's daemon measurement. Re-run here through
fw_opt_driver_rs on the daemon (`cwork/kq/u3-rs-090.json`):
verdict C-semantic, 29 comparable, 0 failures, blocks 12/12 —
exactly IV's figures. The fq_steer confirmation is this record's
history, not its current proof. The payload carries a proof
refresh recording the re-verification.

### Tally

18 census rows re-adjudicated: **17 convicted, 1 stands.**
Payload `decomp/cwork/adjudication-kq.json`: 17 correction
entries (form asm, `kq_outcome: convicted`) + 1 proof refresh
(0x081cc090). The 17 corrections are deliberate demotions of
rows currently in C — at integration they need the parent's
explicit handling, since the standing merge guard refuses to
let a stay-shaped entry overwrite a C row.

**Build impact of the corrections: none.** None of the 17 is
segment-placed as C: the 13 U2 records sit in
`src/modules.json` represented by assembly cluster files (.S),
and the 4 U3 records (and 0x081cc090) are absent from the
manifest — consistent with JC2's census (placement = the
byte-PASS promoted set). Demotion changes ledger truth only;
the built segment and its confinement diff are unaffected.
The candidates stay in the tree; their disposition is the
parent's integration call.

## 3. What this does and does not say about the records

The convicted candidates are not shown to be wrong code. The
frame-address family returns its own frame address in r0 — a
real, understood divergence the era chose to accept by rule;
the U3 candidates pass every daemon case and miss only the
steered coverage. What is convicted is the *proof route*: both
standings' confirmations were produced by Python adjudication
paths the maintainer banned (2026-12-25) and JR closed. Under
the daemon route, the proofs do not reproduce, so the standings
cannot stand as proven. Re-earning any of them needs a
daemon-side mechanism (a frame-relativized compare for the U2
family; a daemon strict-compare for steered cases for U3) —
neither exists today, and building one is a separate decision.

## 4. Spot-check: the class the census cannot see (step 3)

Standings produced from verify_band / fp_probe checkpoint files
before JR's provenance binding (the JH-1 pattern) are **not
enumerable from proof text** — a counted checkpoint entry and a
freshly adjudicated one leave identical ledger wording. This
audit does not pretend completeness there. The risk is bounded
by three independent measurements:

- JR §4 re-ran 40 band2 standings fresh through the fixed tool:
  36 reproduced exactly; the 4 divergences are coverage drift
  (case-set/block-map movement), proven engine-independent on
  the ground-truth reference for 2 of them — not Python
  provenance. Those 4 (0x081fa320, 0x0821e264, 0x08274ef8,
  0x0828b074) belong to the queued recipe-sensitivity
  re-certification tranche, not to this audit.
- Task HG's daemon callees sweep re-verified 5,418 records on
  the fixed daemon: zero standings impugned.
- The two Python-path classes that WERE enumerable (U2, U3)
  are now fully re-adjudicated above; the third (U1) is
  structurally verify-gated per §1.

Adjacent items named for completeness, out of scope and
unchanged: 0x081e64c0 (JH item U5 — a probe-path tier override
whose standing JR left recorded as unproven; it stands
C-semantic (out-of-census) on a 320/320 NVDM-checksum harness
claim with a self-recorded generic-check FAIL in its own proof
text); the boot-region ledger carries its own frame-address
caveat entries (results-bootregion-ce.json,
results-bootregion-cn.json) — a separate ledger and track,
outside this brief's scope, flagged here for the parent.

## §gates

- Name scrub over RESULTS-KQ.md, adjudication-kq.json and the
  cwork/kq/ artefacts: 0 matches (pattern from
  ~/workspace/.scrub-name, read by grep -f, never printed).
- Ledger untouched: `git status` on decomp/ledger.json clean;
  this task wrote only cwork/kq/*, adjudication-kq.json and
  this file.
- Daemon-mode evidence: no AE2RUN_GROUND_TRUTH / AE2RUN_CHAIN=0
  in any run environment; the 13 classifier refusals and the
  downgrade lines are in cwork/kq/u2-run.log and
  u2dn-run.log; run C's output in u3-out.json; the RS run's
  JSON in u3-rs-090.json.
- Counts re-derived from raw outputs: run A confirmed 0/12,
  run B confirmed 0/1, run C confirmed 0/4, run D verdict
  C-semantic 29/0/12-12. Census 13 + 5 = 18; convicted
  13 + 4 = 17; stands 1. Payload rows: 18 (17 corrections +
  1 refresh), matching this tally.
