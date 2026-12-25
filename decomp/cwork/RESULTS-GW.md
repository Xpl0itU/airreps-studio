# RESULTS-GW — Task GW: M1 per-callsite call_model

Date: 2026-12-25. Baseline: S865 7,091 in C of 11,276
active census (62.9%), fork head 781eec17 + GW checkpoint
aae5af9f. All adjudication ran on the ae2run daemon via
the wired chain; no Python adjudication anywhere (the
maintainer directive of 2026-12-25; Python appears only
as ground truth inside the gate harnesses, which
self-declare AE2RUN_GROUND_TRUTH=1).

## 1. What M1 is

GI §5 named the ceiling: the steering call_model assigns
ONE model per record, so a record whose callee must
return different values at different callsites is
unsteerable — the joint solver sees one location
(`ret<tgt>`) where the function's predicates live on
several. M1 makes the model per-callsite:

- Job contract (daemon + Python reference, identical):
  a call_model may carry `"site:0x%08x"` keys naming the
  call instruction's address. At an abstracted call the
  lookup order is site entry (keyed by the last in-span
  instruction executed, i.e. the call instruction) →
  per-target entry → "indirect"; spec lists index by
  per-key call count, as before. Jobs without site keys
  behave exactly as before (proven in §3).
- Steering (ft_formed, flag M1, default off; gw_run
  turns it on): a callee-return draw's provenance
  already carries the callsite, so under M1 the
  location is ('r', target, callsite) and materialises
  under the site key; callret-object ('R') draws get a
  return buffer per (target, callsite) instead of one
  shared buffer per target. A draw that would put two
  different specs on one site key is an unsolvable
  draw, like the shared-buffer conflict it replaces.
- Declared per record: promotions whose draws used M1
  forms carry the forms in their proof headers
  (gw_assemble.m1_forms) and in the payload
  (gw_m1_forms, gw_config.m1 = true).

## 2. Two defects GW convicted in its own first build

M1 as first built was unsound in the pair comparison,
and GW's own pool run convicted it before any verdict
was believed. Both defects are fixed; the poisoned runs
are preserved as gw-formed-raw-poisoned{,2,3}-*.json
and no verdict from them is used.

(a) Layout-variant keying. Site keys name the
ORIGINAL's call instructions; the recompiled candidate's
callsites sit at different addresses, so the candidate
side missed every site spec and ran under the default
model — mismatched environments. Signature: 100+
manufactured FAILs (joint=1, failing case = the site
draw itself) on records that were zero-failure stays.
Fix: the pair job carries an optional call_model_cand;
ft_formed.run_case translates the model for the
candidate before the pair run — for each target, the
original's callsites (ascending) pair ordinally with
the candidate's callsites to the same target
(ascending) and the spec moves to the candidate's key
(ft_formed._translate_model; per-target and "indirect"
keys copy verbatim; unpaired sites fall back). The
correspondence is declared in every M1 header.
gw_m1_check [4] proves the shape: a C-recompiled
candidate with different callsites passes under
translation on both backends and fails with translation
switched off (control).

(b) Translation cache keyed without the model. The
first fix cached the translated model per
(orig, cand, addr); the first case's translation was
replayed for every later case of the record. Signature:
84 FAILs in one shard, translations demonstrably wrong
for multi-draw records (0x081ce67c: expected three
translated entries, got one stale entry). Fix: only the
callsite LISTS are cached (they depend on the bytes
alone); the mapping is computed per model.
gw_m1_check [5] is the regression test.

(c) Replacement vs addition (found by the A/B control,
§4). M1-only materialisation NARROWED the environment:
draws GU won per-target were re-drawn per-site and lost
(5 of 12 control records flipped, one to FAIL). Fix:
the joint loop (ft_formed and gi_formed) builds BOTH
variants of a draw — per-target first (pre-GW
semantics), per-callsite second, reached only when the
target variant did not enter the target block. A fail
on either variant is a drawn case diverging, as with
any steering fail. After the fix the A/B control is
12/12 (§4) and the pool was re-run end to end.

## 3. Daemon contract change + admission

The daemon's job format grew site keys (all three job
kinds share parse_call_model) and the pair job's
optional call_model_cand. Both variants were rebuilt
through build.sh after each source change and admitted
before use:

- Semantics check (tools/gw_m1_check.py, assembled
  two-callsite function; gates on 0x42 after site 1 and
  0x24 after site 2): Python _run_vma r0=7 under the
  site model, r0=3 under the target model;
  semantic_check_vma Python == daemon (verdict AND
  detail) under site / target / no model; coverage hit
  sets identical on both backends under both models,
  success block hit only under the site model;
  translation checks [4] and [5] as in §2. ALL OK on
  the serving binary. Negative control: the same check
  FAILS against the pre-GW binary (site keys misparse
  as target 0x0; success block missed) — the check is a
  real serving-binary probe, and gw_run runs it against
  the canonically resolved daemon before adjudicating
  anything.
- Full battery on the final binary (native md5
  a0d463a596128109c371020bdde6d0f8; the pair-job change
  re-ran the whole battery after the first build's):
  GL parity 46/46 forced-fresh (verdicts, details,
  per-case outcomes identical); GM fail probe 36/36;
  mutation battery semantic 240 / pair 320 / cover 640,
  zero disagreements; formed parity 44 records, 8,554
  comparisons, 0 mismatches; cover parity 44 records,
  5,632 cases + 144 variants, 0 mismatches.
- gv_admit: both final variants admitted on the
  current host (native a0d463a5…, v2 c15ef884…);
  admitted.json carries both. Host note: the box
  migrated to an AVX-512 host before the first build
  (hostsig ce3fd053…); stamps track it and the resolver
  discipline held throughout.

## 4. Pool and results

Selection rule (from GU's recorded output only,
tools/gw_population.py): a GU coverage-partial record
with a harvestable prior is selected iff its recorded
joint draws used a callee-return location AND its
recorded diagnosis carries the collapsed-location
signature ("no common value") or the not-entered note,
OR its retobj draws place one target at ≥2 callsites.
Selected: 386 of 2,006 GU coverage-partial records
(228 not-entered, 189 no-common-value, 7 multi-site
retobj; overlapping).

Run (two shards, gw_run = the GU configuration plus
M1; per-record checkpoints; one runtime restart
resumed both shards from checkpoints with no verdict
lost):

- 25 PROMOTE C-semantic, all census rows, all with M1
  forms in their draws; 23 of 25 include a passing
  per-callsite case. Staged per FG2 layout under
  src/app/<band>/ with M1 provenance in the headers.
- 14 FAIL (divergence stays): 2 are pairing-ambiguous
  under the audit below and are NOT believed
  (0x0827d408 — candidate has no direct callsite to
  the drawn target; 0x0822f0e0 — callsite counts
  differ). The other 12 diverged under soundly paired
  per-callsite draws; root cause (candidate defect vs
  an unmodelled callee interaction) is not adjudicated
  here — they stay asm and are named for the bug-hunt
  phase. One was deep-dived during the run-3
  investigation (0x081e3ea0: translation verified,
  divergence reproduced on the Python ground-truth
  pair); under the additive semantics that record in
  fact PROMOTED (its per-target draws win first).
- 347 coverage-partial stays, re-classed with the new
  diagnoses in the payload; 32 of them covered more
  blocks than under GU.
- 35,583 comparable formed cases across the pool.

Pairing audit (tools/gw_pairing_audit.py): for every
promotion and FAIL with callee-return draws, original
vs candidate callsite counts per drawn target —
all 25 promotions paired (counts equal on every drawn
target); FAILs 12 paired / 2 ambiguous (above).

A/B control: 12 records GU promoted with callee-return
draws, outside the GW pool, re-run under the GW
configuration: 12/12 C-semantic, identical verdicts
(the regression gate that caught §2c at 7/12 before
the additive fix).

Census effect: 25 promotions, all census rows.
S865: 7,091 + 25 = 7,116 in C of 11,276 active census
(63.1%).

## 5. Ceilings — what moved, what is a wall

Moved: the two M1 classes in the selected pool —
collapsed-location (no-common-value) and not-entered
draws that turned on callee returns. 25 promotions +
32 coverage improvements out of 386 selected records
(6.5% promotion rate on the pool) is the measured
effect; the remaining 347 stays' uncovered blocks are
NOT dominated by call-model shape any more: their
joint diagnoses after the M1 run name the same
residual classes GU's block census measured (no path
within 12 edges, fixed-value gates, unsatisfiable
predicate sets, original-does-not-complete), i.e. the
draw never reaches a callee-return gate at all.

Not built, deliberately: the largest residual class in
GU's census is no-operand provenance (5,673 blocks) —
blocks whose covering path needs a value the formed
structure has no operand for. There is no sound
provenance form to model: the value's source is by
definition absent from the function's own instruction
stream analysis (it arrives via state the seeder does
not synthesise — chained-call returns into registers
the provenance walk doesn't track, and memory the
formed image doesn't contain). Extending provenance
into chained calls is a different mechanism (a
multi-function formed model), not a variant of M1;
building it speculatively inside GW would repeat the
mistake §2 documents. Stated plainly: after M1, the
named levers from GI/GU are exhausted; the residue is
walls for this chain's input model, and the next
yield, if any, is a new input model, not a new
steering vocabulary.

## gates

Ship-It gates (tools/gw_gates.py), all PASS:

(a) Headers vs raw: all 25 promotions checked (the
    brief's ≥10% sample and every M1-mechanism
    promotion — the pool is small enough to check
    all): comparable counts, coverage figures, and
    the M1 steering-provenance lines re-derived from
    gw-formed-raw-{0,1}.json match the staged headers.
(b) Counts re-derived: payload 386 entries == raw
    386; promotions 25, all census rows.
(c) Staged sources syntax-checked as a set:
    25/25 pass (arm-none-eabi-gcc -fsyntax-only,
    cortex-m4 soft-float).
(d) Name-scrub: no hits in the staged sources or the
    payload.
(e) Confinement with the staged sources in place:
    build_segment.py --model 865 --baseline custom →
    "confinement_pass": true, diff ranges outside the
    change set: none.

## Deliverables

- decomp/cwork/adjudication-gw.json (386 entries).
- Staged sources: decomp/src/app/<band>/ (25 files).
- Tools: gw_m1_check.py, gw_population.py, gw_run.py,
  gw_assemble.py, gw_gates.py, gw_pairing_audit.py,
  gw_fail_dive.py (all in decomp/cwork/tools/).
- Contract changes: decomp/tools/ae2run (site keys,
  call_model_cand), decomp/tools/gl/ae2run_formed.py,
  decomp/cwork/tools/ae2_probe.py, verify_band.py,
  ft_formed.py (M1, translation, additive variants),
  gi_formed.py (additive variants).
