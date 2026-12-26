# RESULTS — Task GX: divergence conviction (bug-hunt opening tranche)

Date: 2026-12-26. Model: S865 (Pro 3 V7 TB) only.
Census of record at GX start (post-GW integration and the
44-row dissolution): 7,116 in C of 11,232 active census rows
(63.4%); GX does not touch the ledger — the parent merges
`adjudication-gx.json` by the standard record-diff procedure.

## 1. Population

Rule: every S865 census row whose current ledger form is
`asm` AND whose recorded stay reason matches
/diverg|extended-FAIL|std FAIL/i, excluding unit-class rows
(units follow their heads), derived mechanically by
`tools/gx_population.py` from the ledger + the FQ..GW
payload set. Broad scan matched 569 rows; **derived
population: 505 rows** (63 unit rows excluded by the rule;
2 further EW shredded-unit rows excluded in substance; 1 EW
row slipped the unit-prefix check and was adjudicated on
its merits). Origin mix: FR 98, GT 96, GJ 64, FS 63, GD 42,
GC 38, GU 24, GE 23, GW 14, FZ 12, FQ 8, FM 6, FW 6, FV 4,
FY 3, FH 2, EW 1, unstated 1. Cross-checks: 0 population
rows are among the 44 dissolved rows; 0 are already in C.
The named priority sets are inside the population: GT's 96
divergences, GU's 24 named FAILs (+ fix-set record
0x0830fb50), GW's 14 FAILs. GU's item-3 record 0x082355bc
is population-B (not a census row) and is NOT in GX; its
conviction stands as recorded in RESULTS-GU §4.

## 2. Method

Every record was re-run fresh on the wired chain (ae2run
daemon via the ae2run_host resolver; no Python adjudication
anywhere in GX — Python appears only inside the
self-declaring gate harness used for trace capture,
`AE2RUN_GROUND_TRUTH=1`):

1. **Std stage**: `fp_probe` candidate ladder over all 505;
   the 27 probe winners went to `verify_band`.
2. **Formed stage**: all 502 remaining records through the
   formed chain in the GU configuration (FW build fixes,
   FRAME_RELATIVIZE, ENTRY_APSR=0, joint steering depth 12 /
   budget 48, GI extensions on, M1 off). Priors: 492 from
   origin payloads, 9 recovered from `cwork/dp/`, 1 record
   with no prior from any source (formed no-candidate).
3. **Structural analysis** of every formed FAIL
   (`tools/gx_fragment.py`, capstone): live-in callee-saved
   reads, unpaired callee-saved writes, push/pop sets,
   in-span returns, out-of-span branch exits, and the
   differing register from the FAIL detail.
4. **Trace dives** (`tools/gx_dive.py`) on the 91 FAILs not
   classed by steps 1–3 or the FY precedents: first failing
   case captured on both backends, entry/orig/cand exit
   registers, memory-diff windows, original bytes, candidate
   source.
5. **Declared-model stage** (`tools/gx_declared.py`, the
   GH stage-X pattern on the daemon): all 91 dive records
   re-run with every direct out-of-span call target declared
   (identically abstracted on both sides) and frame
   relativization, 128 flat cases.

## 3. Outcomes (505)

| Outcome | Count |
|---|---|
| PROMOTE C-semantic (formed refutation) | 69 |
| PROMOTE C-semantic (std refutation) | 3 |
| STAY coverage-partial (formed) | 57 |
| STAY no-comparable / no-candidate | 5 / 1 |
| FAIL convicted — fragment exit-state shape | 260 |
| FAIL convicted — fragment shape, sp flavour | 15 |
| FAIL convicted — undeclared-callee asymmetry | 39 |
| FAIL convicted — FY precedents (re-confirmed) | 3 |
| FAIL unresolved — flat-case divergence, class (d) | 50 |
| FAIL unresolved — candidate non-completion | 3 |
| **Total** | **505** |

**Promotions: 72. Convictions: 317 of 370 formed FAILs.
Unresolved: 53, each with the deciding evidence named in
its payload verdict.**

## 4. Conviction table

| Class | Count | Mechanism |
|---|---|---|
| (c) compare-environment: fragment exit-state | 260 | The adjudicated span is a mid-function slice, not a function boundary. Structural test: the FAIL's differing register is callee-saved (r4–r11) AND the span reads a callee-saved register before writing it (live-in caller state) and/or writes callee-saved registers with no push/pop pairing in span. All 260 callee-saved-diff FAILs class; 0 callee-saved-diff FAILs fall outside it. The candidate render models registers as zero-initialised locals; only AAPCS return state is defined at its boundary, so a slice's exit callee-saved file cannot match by construction. Case-proven on 0x0824bc5c (36 B: entry `ldrb r4,[r5,#1]` reads live-in r5) and 0x081fb1d0. Same shape as Task GD's fragment-parent conviction, one level down. Remedy named: slice-aware compare or census-extent correction to the true function boundary. NO exit-state forgiveness added (standing programme decision). |
| (c) compare-environment: fragment, sp flavour | 15 | FAIL detail is sp-only and the span contains no return path at all (no `pop {..,pc}`, no `bx lr`) with unpaired pushes: exit sp is undefined at the span boundary. Case evidence: 0x08238688 (8 B span = two pushes, nothing else — a pure prologue fragment); 0x081fb230 (partial push {r0,lr}, branches out). |
| (c) compare-environment: undeclared-callee asymmetry | 39 | The GU §4 / 0x082355bc shape, at population scale: the formed run executes the ORIGINAL's real in-image callee code while the CANDIDATE takes the harness stub for the same call. Under the declared model (all out-of-span direct targets abstracted identically on both sides) all 39 PASS 128/128 semantic cases on the daemon. They stay as coverage-partial under the declared model: the flat case set covers only part of their blocks (6 of 39: block coverage not measurable, gen_band tbb/tbh span limit). Case-proven first on 0x081cd214 (orig stores an in-image address, cand a seeded-globals value; 5 callees declared → PASS) and 0x0824c12c (29 callees declared → PASS). |
| (c) compare-environment: FY precedents | 3 | 0x081cd740 candidate-placement clobber of an adjacent inline table (GX reproduced FY's exact values: orig r0 0x6be367ff, cand r0 0xd3081eff); 0x08237b24 frame-pointer sub-word escape; 0x082af7fc frame-delta-mediated data read. All re-confirmed on GX's fresh runs; convictions as recorded in RESULTS-FY §5. |
| refutation (diagnosis artefact) | 72 promotions + 57 coverage-partial + all 14 GW FAILs | The standing divergence diagnosis does not reproduce on the modern wired chain: 72 records pass at full standard (promoted), 57 reach coverage-partial with zero failures. **All 14 of GW's formed FAILs — including the 12 recorded as soundly-paired divergences — reach coverage-partial with zero failures in GX's fresh formed run (M1 off). Their divergences lived in GW's M1-extended run configuration, not in the candidates: the per-callsite model translation is the convicted layer (class (c) at the configuration level). The bug-hunt phase inherits NO confirmed candidate defect from GW's list.** GU's 0x0830fb50 (a genuine formed divergence in GU) classes as a fragment in GX. |
| (d) undecidable — flat-case divergence | 50 | Reproduced on the wired chain; excluded from every class above (complete function spans, no callee asymmetry: 45 also FAIL under the declared model, 7 INCONCLUSIVE there). Traces show first divergences in return values / stored data with both sides completing. Per-record trace evidence in the payload (`gx_dive`). Deciding evidence (named per record): an instruction-level differential trace of the first diverging case, localising the first state element written differently. Two records are individually closest: 0x081ca76c (integer soft-float helper; candidate returns 0 where the original returns float-bit patterns; its render carries hand-modelled flag state incl. an IT block and a TEQ/ADC carry chain — the flag model is the named suspect, unproven) and 0x08228f7c (case 18: orig r0 0x0 vs cand r0 0x20; no out-of-span calls at all). |
| (d) undecidable — candidate non-completion | 3 | The candidate faults (UC_ERR_INSN_INVALID) or does not return where the original completes, on both the daemon and the Python ground-truth pair: 0x081d0074, 0x081d719c, 0x08296d30. Not convicted as render defects: the deciding evidence is an instruction-level trace of the candidate's faulting path. |

**Headline for the bug-hunt phase: across 505
divergence-classified records, GX convicts ZERO candidate
defects.** Every resolved divergence is a compare-environment
shape (317), a stale diagnosis (129 records pass or
partial-pass fresh), or a census-extent artefact (the
fragment classes). The 53 unresolved records are the
phase's real starting list, with traces attached.

## 5. Incidents / notes

- Capstone 5.0.7 leaves `regs_read`/`regs_write` empty for
  ARM in this environment; `gx_fragment.py` derives
  reads/writes from operand access flags (an early version
  using the empty fields classed 0 records and was caught
  by its own zero-result before any use).
- The declared-model shards initially died on an unguarded
  `gen_band` tbb/tbh span exception in the coverage step;
  the step is now guarded (coverage recorded as an error
  note, verdict preserved) and the run completed 91/91.
- Two VM/runtime restarts during GX wiped /tmp scratch
  lists; all GX inputs were regenerated under `cwork/`
  (nothing was lost: every stage checkpoints to disk).

## 6. Gates (Ship-It)

- (a) Promotion headers vs raw chain output: **72/72
  verified programmatically** (comparable-case and
  coverage figures in every staged header match the raw
  stage files; ≥10% sample requirement exceeded — full
  check run). No new-mechanism promotions in GX (the
  declared model produced no full-coverage PASS), so the
  every-new-mechanism clause is vacuous.
- (b) Counts re-derived from raw files: payload 505 rows;
  formed raw verdicts FAIL 370 / coverage-partial 57 /
  C-semantic 69 / no-comparable 5 / no-candidate 1;
  payload class counts match §3 exactly
  (`tools/gx_gates.py` output).
- (c) Staged sources syntax-checked: all 72 staged files
  passed `arm-none-eabi-gcc -fsyntax-only` at staging; a
  fresh syntax pass on a 10-file sample re-verified in
  the gates run.
- (d) Name scrub: 0 hits in `adjudication-gx.json` + all
  staged sources.
- (e) Confinement with sources staged:
  `build_segment.py --model 865 --baseline custom` →
  `"confinement_pass": true` (with the 72 GX sources
  staged in `src/app/`).

## 7. Files

- `decomp/cwork/adjudication-gx.json` — all 505 rows.
- `decomp/cwork/population-gx.json`,
  `population-gx-formed.json` — population + priors.
- Stage raws: `results-gx-probe*.json`,
  `adjudication-gx-raw-{0,1,2}.json`, `gx-formed-{0,1,2}.json`,
  `gx-fragment.json`, `gx-dive-parsed.json` +
  `gx-dive-out.txt`, `gx-declared-all.json`.
- Tools: `tools/gx_population.py`, `gx_probe_each.py`,
  `gx_priors.py`, `gx_run.py`, `gx_fragment.py`,
  `gx_features.py`, `gx_dive.py`, `gx_declared.py`,
  `gx_assemble.py`, `gx_gates.py`.
- 72 staged sources under `decomp/src/app/<band>/`.
