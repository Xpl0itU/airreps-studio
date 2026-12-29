# RESULTS-NR — Task NR: the role-adoption fix, implemented as gated source

Date: 2026-12-29 (night). The maintainer approved the
flagged fix on 2026-12-29 21:51 ("Approve the
role-adoption fix for the next build") under his
behaviour-change rule: demonstrated case (NN's
capture + INVESTIGATION-T1 §§8–9), flagged exact list
(§9.4), his approval before any build includes it.
This task produced SOURCE + RECORDS only: no package
built, nothing placed, nothing flashed; .CUSTOM v5
and its manifest are untouched (neither unit is in
v5's placed set). Full record: INVESTIGATION-T1 §10.

## 1. Conversion state (step 1)

Both containing units were already in C,
stock-faithful — no conversion step was needed:

- 0x081FA540 (refresh): C-semantic, Task CP
  2026-12-14, `src/app/081f/app_fn_081fa540.c`,
  9/9 blocks.
- 0x081FAB14 (rhos_event_handler, contains the id-9
  case): C-semantic, Task FA2 2026-12-18,
  `src/app/081f/rhos_event_handler__081fab14.c`,
  69/69 blocks.

The fix landed as two commits on those sources, one
per unit, separate from the historical conversion
commits: 6755a49a2 (refresh), fbf739679 (handler).
Both source headers carry a Task NR addendum: the
conversion proofs cover the pre-fix sources and are
not restated for the modified ones. The ledger is
untouched; its standings for both records describe
the pre-fix sources (see §10.6, last bullet).

## 2. The condition (step 2)

"No AWS link exists" := the AWS link byte at
0x1424193C + 8 != 0x40. Proof (§10.4): 0x40 is
stored only at sync_proc's update(0x40) site; that
site needs latch != 0, whose only bootstrap is the
parser's latch := 2 on the partner-frame path
(§§7.3/9.5 census); the parser's input graph is
partner-RX only (§8.2); the only other update()
caller (0x081FE148) can never store 0x40 (§7.2).
So link == 0x40 implies a partner frame was
received — the link exists — and partner-absent
implies link != 0x40. It is also the query gate's
own leg-2 predicate. Caveat recorded: the byte is
sticky (proves establishment, not current range).

## 3. The change (step 3)

Minimal, one added test per unit, at each unit's
own finalisation boundary (argued from the bytes in
§10.5):

- Refresh: at the [ctx+6] == 0x40 compare point,
  adopted 0x40 ∧ link != 0x40 branches to the
  existing 0xF8300002 epilogue, skipping [ctx+7] :=
  1, [ctx+0x2C] := 10 and the 0x081FA0C8 fan-out.
  The [ctx+6] write stands (it precedes all three
  non-finalising stock exits; it is state sync, not
  finalisation), as do the log call and the OS post
  (shared with the non-finalising 0xF8300000 exit).
- Handler id-9: between the payload check and the
  [ctx+7] store, adopted 0x40 ∧ link != 0x40
  returns 0 (this case's usual early-exit value),
  skipping [ctx+7] := 1, the OS post, the fan-out
  and the message-field processing — in this case
  the post sits inside the finalise block, after
  the [ctx+7] store, so it is gated with the rest.

Link-present behaviour is stock-identical (gate,
§4). The deferral is self-healing in dual-bud use
(the blocking state is the callers' re-entry
condition; §10.5, labelled inferred).

## 4. The gate (step 4) — evidence in decomp/cwork/nr/

- fn_diff_test.py: **UNTESTABLE** on both records
  ("no Rust port for this record"). Its corpora
  have no axis for absolute-address global state
  and cannot construct the partner-absent scenario;
  the legs below run on its own execution engine.
- Scenario differential (nr_scenario_diff.py —
  ft_formed.run_case daemon pair jobs, directed
  corpus poking the ctx object and the AWS link
  byte at their real addresses, getter/payload
  returns steered via call_model, same case id on
  both legs; daemon: in-worktree x86-64-v2 build,
  sha256 39cea41c0322d72d8ad39e87ef3385e0c541c2f8d8a5b9d20750c8e4f30ac590):
  - Refresh: 192 cases — control (faithful C vs
    stock) 192/192 comparable, 0 failures;
    in-class **5/5 diverged**; out-of-class
    **187/187 identical**.
  - Handler: 212 cases — control 212/212, 0
    failures; in-class **20/20 diverged**;
    out-of-class **192/192 identical**.
- Full-diff inspection (nr_diff_probe.py,
  ground-truth backend, inspection only): the
  refresh's in-class diff is exactly r0
  (0xF8300002 vs stock success-path 0), [ctx+7]
  (1 vs 0) and [ctx+0x2C] (10 vs 0); the handler's
  is [ctx+7] (1 vs 0). No other memory differs.
  Model boundary named in §10.6: skipped callee
  calls (post, fan-out) are environment effects the
  pair model abstracts; the unit's own writes are
  the compared divergence, as designed.
- Corpus (a) (nr_corpus_a.py — fn_diff_test's
  formed + steered adjudication, C leg): refresh
  132/132 pass faithful and fixed; handler 111/111
  pass faithful and fixed; **0 status flips**.
- Confinement / boot: build_segment.py --model 865
  --baseline custom on the fixed tree — built
  segment sha256
  3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148
  (== the standing figure), 8,012 diff bytes all
  inside the change set, 0 outside,
  confinement_pass true. The changed sources feed
  no segment or package build, so the boot trace is
  unchanged by construction (segment byte-identical),
  not merely unrun.
- Not re-run, named: the records' standing
  conversion harnesses (CP's cp_recovery, FA2's
  verify_ej) — their presented link state is
  uncontrolled (RAM-zero), a single point on the
  axis the scenario differential sweeps in full.

## 5. Field evidence folded in (2026-12-29 21:53)

The maintainer reported the chimes also happen on
the LEFT bud (§10.2): H6's fixed-role form is dead,
the condition-driven form is strengthened, and the
fix is symmetric by construction — the same code in
both buds; the scenario class is bud-agnostic. No
scope change resulted.

## 6. Divergence list

The programme divergence list is no longer empty.
**Deliberate divergences: one entry, staged as
source only, in no package** — 0x081FA540 +
0x081FAB14 (rhos_event_handler id-9 case): a
local-mirror role adoption of 0x40 no longer
finalises role state while no AWS link exists (AWS
link byte != 0x40). Failing case, condition proof,
differential evidence and the approval
(2026-12-29 21:51) are recorded per record in
INVESTIGATION-T1 §10.7, which is the entry the next
build's (JV3) report inherits. Residual, plain:
the insertion→refresh trigger hop remains unproven
(§9.4); the hardware verdict awaits a build the
maintainer chooses to flash.
