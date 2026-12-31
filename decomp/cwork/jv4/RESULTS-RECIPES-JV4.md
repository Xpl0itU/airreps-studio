# RESULTS-RECIPES-JV4 — Task JV4 Phase 3a: recipe adoption, re-gating, counting

Completion pass 2026-12-31 (continuation after the first worker was
killed by a VM restart drain; all checkpointed work reused, the six
driver-error records re-gated fresh — see §2).

## 0. Verdict

recipes.json is FINAL for the 217-record JV4 population (in-span 172,
rescue 44, Tier-2 1 = 0x082a13e4). Every shipped recipe is the recipe
its passing legs ran at (recipes.json == progress.json decisions,
checked record-by-record, 217/217). One charter correction applied
in this pass: 0x082eb4f2 moved from derived json/o2 to standing
fallback (§2). No build_segment.py change in this pass, so the
flag-off proof of commit 875b11ad7 stands (flag-off rebuild on the
modified tree reproduced segment sha256
f920b27bdd8e0cc145253fe722cff72fb917abe042ad99e55c62de328bcdf1af,
confinement PASS 8,714 B). Machinery sanity for the one recipe
change: build_segment's own loader (_jv4_rs_recipe) resolves all 217
entries of the final recipes.json; 0x082eb4f2 resolves to "standing",
the untouched-command path.

## 1. Provenance summary (shipped recipe counts)

| pop | lang | recipe | snapshot6 | derived | fallback |
|---|---|---|---|---|---|
| inspan | rs | json | 88 | 50 | – |
| inspan | rs | o3 | 24 | 8 | – |
| inspan | rs | standing | – | – | 2 |
| inspan | c | o2 | 92 | 38 | – |
| inspan | c | o3 | 6 | 0 | – |
| inspan | c | standing | – | – | 36 |
| rescue | rs | json | 34 | 5 | – |
| rescue | rs | o3 | 5 | 0 | – |
| rescue | c | o2 | 32 | 2 | – |
| rescue | c | o3 | 5 | 0 | – |
| rescue | c | standing | – | – | 5 |
| tier2 | rs | o3 | 1 | 0 | – |
| tier2 | c | o2 | 1 | 0 | – |

Totals per language: rs snapshot6 152, derived 63, fallback 2;
c snapshot6 141, derived 42, fallback 41 (43 fallback language
entries in §3 incl. 0x082eb4f2 in both languages; the second rs
fallback entry is 0x0835b94c).

## 2. The seven error records — resolved

Root cause (all six driver errors): the parallel shard trees
(jv4-g1/jv4-g2) lacked two things this tree has — the
decomp/cwork/include/sh_helpers.h shim (csrc copies include
"../../include/sh_helpers.h"; missing header = "compilation
terminated" on 0x081cc494) and the c_symbol corrections for NV
records whose pool-sel.json symbol is bogus ("__attribute__" /
addr-suffixed names; cprobe died with "section .text.<wrong symbol>
empty/not found"). The corrections are the gate_run.py block
committed with this report, plus the include shim, committed as
load-bearing machinery (not scratch).

Re-run in this tree with the committed orchestrator (gate_run.py,
log rerun6.log): all six produced real formed-gate + fn_diff
results, and every decision and count reproduced the checkpointed
values EXACTLY (determinism evidence, §5):

| record | rs | c | rs after | c after | lz |
|---|---|---|---|---|---|
| 0x081cc494 | json (snapshot6) | o2 (snapshot6) | 390 | 111,302 | IDENTICAL / IDENTICAL |
| 0x081cc568 | json (snapshot6) | o2 (snapshot6) | 287 | 123,514 | IDENTICAL / IDENTICAL |
| 0x081cc874 | o3 (snapshot6) | o2 (snapshot6) | 3,228 | 323,665 | IDENTICAL / IDENTICAL |
| 0x081cc9d4 | json (snapshot6) | o2 (snapshot6) | 870 | 108,660 | IDENTICAL / IDENTICAL |
| 0x081cd3d0 | json (snapshot6) | o2 (derived) | 168 | 140 | IDENTICAL / IDENTICAL |
| 0x081cee8c | json (snapshot6) | o2 (derived) | 301 | 302 | IDENTICAL / IDENTICAL |

0x082eb4f2 (corpus-a comparable 0): the formed chain yields 0
comparable cases on EVERY leg including standing, so the population
gate is vacuous (keep=null) and cannot observe the record; fn_diff
is IDENTICAL at rs json/o3/standing and c o2/o3/standing. Charter
rule applied: a recipe ships only if the gate + fn_diff legs pass —
legs that cannot observe do not pass — so the record FALLS BACK TO
STANDING for both languages (recipes.json corrected in this pass;
the earlier derived json/o2 entry is superseded). NX-2 residue
noted: NX-2 settled this record via a directed leg; that residue
stands as its only non-vacuous evidence. Counts unmeasured
(excluded from §4 aggregates; standing = pre-JV4 build, delta 0 by
construction).

## 3. Fallback list (standing ships; failing numbers at candidate recipes)

Candidate gate failures below are properties of the record at every
non-standing recipe (in most C cases the identical failure count at
o2 and o3, i.e. a formed-gate failure of the current source, not an
optimisation effect); standing is the pre-JV4 build path, unchanged.

| record | detail |
|---|---|
| 0x081f8a20 | inspan c | standing_lz=IDENTICAL | o2: gate_keep=False reasons=['failures 1 != 0'] lz=IDENTICAL after=261 before=261 ; o3: gate_keep=False reasons=['failures 1 != 0'] lz=IDENTICAL after=261 before=261 |
| 0x08218c38 | inspan c | standing_lz=DIVERGENT (12 case(s), e.g. all-one) | o2: gate_keep=True reasons=[] lz=DIVERGENT (12 case(s), e.g. all-one) after=1760 before=1705 |
| 0x08245604 | inspan c | standing_lz=IDENTICAL | o2: gate_keep=False reasons=['failures 28 != 0'] lz=IDENTICAL after=504 before=504 ; o3: gate_keep=False reasons=['failures 28 != 0'] lz=IDENTICAL after=504 before=504 |
| 0x0825644c | rescue c | standing_lz=IDENTICAL | o2: gate_keep=False reasons=['failures 103 != 0'] lz=IDENTICAL after=1144 before=1144 ; o3: gate_keep=False reasons=['failures 103 != 0'] lz=IDENTICAL after=1144 before=1144 |
| 0x0825b18a | inspan c | standing_lz=IDENTICAL | o2: gate_keep=False reasons=['failures 2 != 0'] lz=IDENTICAL after=446 before=446 ; o3: gate_keep=False reasons=['failures 2 != 0'] lz=IDENTICAL after=446 before=446 |
| 0x0828662c | inspan c | standing_lz=IDENTICAL | o2: gate_keep=False reasons=['failures 103 != 0'] lz=IDENTICAL after=1339 before=1339 ; o3: gate_keep=False reasons=['failures 103 != 0'] lz=IDENTICAL after=1339 before=1339 |
| 0x08298d18 | rescue c | standing_lz=IDENTICAL | o2: gate_keep=False reasons=['failures 18 != 0'] lz=IDENTICAL after=306 before=306 ; o3: gate_keep=False reasons=['failures 18 != 0'] lz=IDENTICAL after=306 before=306 |
| 0x082b08f8 | inspan c | standing_lz=IDENTICAL | o2: gate_keep=False reasons=['failures 28 != 0'] lz=IDENTICAL after=700 before=700 ; o3: gate_keep=False reasons=['failures 28 != 0'] lz=IDENTICAL after=700 before=700 |
| 0x082b3e56 | rescue c | standing_lz=IDENTICAL | o2: gate_keep=False reasons=['failures 21 != 0'] lz=IDENTICAL after=504 before=504 ; o3: gate_keep=False reasons=['failures 21 != 0'] lz=IDENTICAL after=504 before=504 |
| 0x082b99c8 | inspan c | standing_lz=IDENTICAL | o2: gate_keep=False reasons=['failures 21 != 0'] lz=IDENTICAL after=1302 before=1260 ; o3: gate_keep=False reasons=['failures 21 != 0'] lz=IDENTICAL after=1302 before=1260 |
| 0x082bd16c | inspan c | standing_lz=IDENTICAL | o2: gate_keep=False reasons=['failures 28 != 0'] lz=IDENTICAL after=224 before=308 ; o3: gate_keep=False reasons=['failures 28 != 0'] lz=IDENTICAL after=224 before=308 |
| 0x082cab84 | inspan c | standing_lz=IDENTICAL | o2: gate_keep=False reasons=['failures 29 != 0'] lz=IDENTICAL after=493 before=493 ; o3: gate_keep=False reasons=['failures 29 != 0'] lz=IDENTICAL after=493 before=493 |
| 0x082d4994 | inspan c | standing_lz=IDENTICAL | o2: gate_keep=False reasons=['failures 22 != 0'] lz=IDENTICAL after=990 before=990 ; o3: gate_keep=False reasons=['failures 22 != 0'] lz=IDENTICAL after=990 before=990 |
| 0x082ec204 | inspan c | standing_lz=IDENTICAL | o2: gate_keep=False reasons=['failures 7 != 0'] lz=IDENTICAL after=189 before=189 ; o3: gate_keep=False reasons=['failures 7 != 0'] lz=IDENTICAL after=189 before=189 |
| 0x0835b94c | inspan rs | standing_lz=IDENTICAL | json: gate_keep=False reasons=['failures 1 != 0'] lz=IDENTICAL after=366 before=423 |
| 0x0835b94c | inspan c | standing_lz=IDENTICAL | o2: gate_keep=False reasons=['failures 1 != 0'] lz=IDENTICAL after=257 before=366 |
| 0x081e31bc | inspan c | standing_lz=DIVERGENT (7 case(s), e.g. all-one) | o2: gate_keep=False reasons=['failures 21 != 0'] lz=DIVERGENT (7 case(s), e.g. all-one) after=328 before=307 ; o3: gate_keep=False reasons=['failures 21 != 0'] lz=DIVERGENT (7 case(s), e.g. all-one) after=328 before=307 |
| 0x081f41bc | inspan c | standing_lz=IDENTICAL | o2: gate_keep=False reasons=['failures 1 != 0'] lz=IDENTICAL after=1263 before=1451 ; o3: gate_keep=False reasons=['failures 1 != 0'] lz=IDENTICAL after=1263 before=1451 |
| 0x0821283c | rescue c | standing_lz=IDENTICAL | o2: gate_keep=False reasons=['failures 24 != 0'] lz=IDENTICAL after=1411 before=1411 ; o3: gate_keep=False reasons=['failures 24 != 0'] lz=IDENTICAL after=1411 before=1411 |
| 0x08240a0c | inspan c | standing_lz=IDENTICAL | o2: gate_keep=False reasons=['failures 34 != 0'] lz=IDENTICAL after=306 before=306 ; o3: gate_keep=False reasons=['failures 34 != 0'] lz=IDENTICAL after=306 before=306 |
| 0x082511b4 | inspan c | standing_lz=DIVERGENT (65 case(s), e.g. all-one) | o2: gate_keep=True reasons=[] lz=DIVERGENT (65 case(s), e.g. all-one) after=2754 before=3438 |
| 0x082551bc | inspan c | standing_lz=IDENTICAL | o2: gate_keep=False reasons=['failures 1 != 0'] lz=IDENTICAL after=1255 before=1255 ; o3: gate_keep=False reasons=['failures 1 != 0'] lz=IDENTICAL after=1255 before=1255 |
| 0x08267e78 | inspan c | standing_lz=IDENTICAL | o2: gate_keep=False reasons=['failures 2 != 0'] lz=IDENTICAL after=1414 before=1414 ; o3: gate_keep=False reasons=['failures 2 != 0'] lz=IDENTICAL after=1414 before=1414 |
| 0x082b54c4 | inspan c | standing_lz=IDENTICAL | o2: gate_keep=False reasons=['failures 28 != 0'] lz=IDENTICAL after=868 before=868 ; o3: gate_keep=False reasons=['failures 28 != 0'] lz=IDENTICAL after=868 before=868 |
| 0x082b8f64 | inspan c | standing_lz=IDENTICAL | o2: gate_keep=False reasons=['failures 21 != 0'] lz=IDENTICAL after=630 before=630 ; o3: gate_keep=False reasons=['failures 21 != 0'] lz=IDENTICAL after=630 before=630 |
| 0x082d4914 | inspan c | standing_lz=IDENTICAL | o2: gate_keep=False reasons=['failures 22 != 0'] lz=IDENTICAL after=1364 before=1364 ; o3: gate_keep=False reasons=['failures 22 != 0'] lz=IDENTICAL after=1364 before=1364 |
| 0x082eb60e | inspan c | standing_lz=IDENTICAL | o2: gate_keep=False reasons=['failures 3 != 0'] lz=IDENTICAL after=57 before=57 ; o3: gate_keep=False reasons=['failures 3 != 0'] lz=IDENTICAL after=57 before=57 |
| 0x0833fa28 | inspan c | standing_lz=IDENTICAL | o2: gate_keep=False reasons=['failures 11 != 0'] lz=IDENTICAL after=170 before=170 ; o3: gate_keep=False reasons=['failures 11 != 0'] lz=IDENTICAL after=170 before=170 |
| 0x08357fac | inspan c | standing_lz=IDENTICAL | o2: gate_keep=False reasons=['failures 22 != 0'] lz=IDENTICAL after=792 before=814 ; o3: gate_keep=False reasons=['failures 22 != 0'] lz=IDENTICAL after=792 before=814 |
| 0x0836248c | inspan c | standing_lz=IDENTICAL | o2: gate_keep=False reasons=['failures 28 != 0'] lz=IDENTICAL after=392 before=392 ; o3: gate_keep=False reasons=['failures 28 != 0'] lz=IDENTICAL after=392 before=392 |
| 0x081dbf6c | inspan c | standing_lz=IDENTICAL | o2: gate_keep=False reasons=['failures 1 != 0'] lz=IDENTICAL after=3508 before=3508 ; o3: gate_keep=False reasons=['failures 1 != 0'] lz=IDENTICAL after=3508 before=3508 |
| 0x081f2e9c | inspan c | standing_lz=IDENTICAL | o2: gate_keep=False reasons=['failures 103 != 0'] lz=IDENTICAL after=2987 before=2987 ; o3: gate_keep=False reasons=['failures 103 != 0'] lz=IDENTICAL after=2987 before=2987 |
| 0x081f4838 | inspan c | standing_lz=IDENTICAL | o2: gate_keep=False reasons=['failures 103 != 0'] lz=IDENTICAL after=2060 before=2060 ; o3: gate_keep=False reasons=['failures 103 != 0'] lz=IDENTICAL after=2060 before=2060 |
| 0x0826378c | inspan c | standing_lz=IDENTICAL | o2: gate_keep=False reasons=['failures 1 != 0'] lz=IDENTICAL after=2101 before=2101 ; o3: gate_keep=False reasons=['failures 1 != 0'] lz=IDENTICAL after=2101 before=2101 |
| 0x082821ec | inspan c | standing_lz=IDENTICAL | o2: gate_keep=False reasons=['failures 1 != 0'] lz=IDENTICAL after=802 before=856 ; o3: gate_keep=False reasons=['failures 1 != 0'] lz=IDENTICAL after=802 before=856 |
| 0x0829d42c | inspan c | standing_lz=IDENTICAL | o2: gate_keep=False reasons=['failures 35 != 0'] lz=IDENTICAL after=1254 before=1219 ; o3: gate_keep=False reasons=['failures 35 != 0'] lz=IDENTICAL after=1254 before=1219 |
| 0x082ac034 | inspan c | standing_lz=IDENTICAL | o2: gate_keep=False reasons=['failures 4 != 0'] lz=IDENTICAL after=68 before=72 ; o3: gate_keep=False reasons=['failures 4 != 0'] lz=IDENTICAL after=68 before=72 |
| 0x082b09b8 | inspan c | standing_lz=IDENTICAL | o2: gate_keep=False reasons=['failures 28 != 0'] lz=IDENTICAL after=476 before=476 ; o3: gate_keep=False reasons=['failures 28 != 0'] lz=IDENTICAL after=476 before=476 |
| 0x082bb9d0 | inspan c | standing_lz=IDENTICAL | o2: gate_keep=False reasons=['failures 1 != 0'] lz=IDENTICAL after=537 before=537 ; o3: gate_keep=False reasons=['failures 1 != 0'] lz=IDENTICAL after=537 before=537 |
| 0x082d49f8 | rescue c | standing_lz=IDENTICAL | o2: gate_keep=False reasons=['failures 21 != 0'] lz=IDENTICAL after=462 before=462 ; o3: gate_keep=False reasons=['failures 21 != 0'] lz=IDENTICAL after=462 before=462 |
| 0x08361df4 | inspan c | standing_lz=IDENTICAL | o2: gate_keep=False reasons=['failures 103 != 0'] lz=IDENTICAL after=1545 before=1545 ; o3: gate_keep=False reasons=['failures 103 != 0'] lz=IDENTICAL after=1545 before=1545 || 0x082eb4f2 | inspan rs+c — see §2 (gate vacuous, 0 comparable) |

Weaker-than-charter evidence, named:

- 0x082eb4f2 — gate vacuous; ships standing on fn_diff IDENTICAL
  alone plus NX-2's directed-leg residue (§2).
- 0x08218c38 (c), 0x081e31bc (c), 0x082511b4 (c) — fn_diff at
  STANDING itself is DIVERGENT (12 / 7 / 65 cases, e.g. all-one):
  a pre-existing standing property of the current source, not a
  recipe effect; they ship standing, unchanged from the pre-JV4
  build, and no recipe was adopted on the strength of it.
- All other fallback records: candidate legs ran and failed the
  relaxed keep rule (failures != 0 in the table above); standing
  fn_diff IDENTICAL except the three named.

## 4. Counting leg (MZ basis)

Executed-instruction counts on the leg-intersection case sets
(ny_run before/after), standing vs adopted, per population and
language. Seconds = insns / 208 MHz, CPI 1.0 — a lower-bound
estimate. Direction: adopted executes FEWER instructions than
standing in every population and both languages (faster on this
basis). 0x082eb4f2 excluded (unmeasured; standing, delta 0).

| pop | lang | standing insns | adopted insns | delta | standing s | adopted s |
|---|---|---|---|---|---|---|
| inspan (171 measured) | rs | 4,847,382 | 2,420,277 | −2,427,105 (−50.1%) | 0.02330 | 0.01164 |
| inspan (171 measured) | c | 15,371,212 | 8,811,954 | −6,559,258 (−42.7%) | 0.07389 | 0.04236 |
| rescue (44) | rs | 562,447 | 554,313 | −8,134 (−1.4%) | 0.00270 | 0.00266 |
| rescue (44) | c | 629,622 | 613,644 | −15,978 (−2.5%) | 0.00303 | 0.00295 |
| tier2 (1) | rs | 1,040 | 822 | −218 (−21.0%) | 0.0000050 | 0.0000040 |
| tier2 (1) | c | 791 | 762 | −29 (−3.7%) | 0.0000038 | 0.0000037 |
| TOTAL (216 measured) | rs | 5,410,869 | 2,975,412 | −2,435,457 (−45.0%) | 0.02601 | 0.01430 |
| TOTAL (216 measured) | c | 16,001,625 | 9,426,360 | −6,575,265 (−41.1%) | 0.07693 | 0.04531 |

Sample audit of classify.json before/after against NY snapshot6
rows (decomp/cwork/ny/p2a-runA.jsonl / p2a-runB.jsonl) and the JV4
fresh rows, before aggregating: 0x081cc568 c 246,549 / 123,514,
rs 292 / 287 — exact match to snapshot6. 0x081cc23c c 172,481 /
86,325 — exact. 0x081cb26c c 645,164, rs 435,969 — exact.
0x081cc090 c 111, rs 129 — exact. 0x081cf064 c-before 215,460 vs
snapshot6 215,425 (+35, 0.016%, one case-set difference; the JV4
fresh-run value is the one aggregated). The large C counts on
~30 records (up to ~880x orig_insns) are NY's own measured
property (before-nv.json "nvb-counts"): candidate legs execute
polling loops the original exits early; they reproduce exactly
across independent NY and JV4 runs, so they are aggregated as
measured, not discarded.

## 5. Machinery, determinism, daemon

- Orchestrator: decomp/cwork/jv4/recipes/gate_run.py (NY method;
  relaxed keep rule = ny_run.gate vs the c-before baseline:
  comparable >= baseline, failures == 0, blocks >= baseline,
  tier >= baseline; fn_diff IDENTICAL required; rescue/Tier-2 rs
  legs additionally through the relocated OA gate vs their own
  standing relocated run).
- Determinism: the §2 re-run reproduced all six records' decisions
  and executed-insns counts bit-exactly vs the checkpointed runs
  made in other trees; progress.json now holds 217/217 decisions
  and zero error entries. progress-merged.json regenerated as the
  final progress (identical content).
- Daemon that served the gates: the NX-OA composed ae2run
  (cand_addr support) at
  ~/workspace/airreps/nxoa-daemon-src/target-v2/release/ae2run,
  md5 44506103fee29d3fa5b60304ab0f8e9c, pinned via AE2RUN_BIN /
  NY_DAEMON in gate_run.py.
- Control on that daemon, run fresh in this pass: fn_diff
  0x0834615c IDENTICAL [a:35 b:62] (control-0834615c.json) —
  matches NX's a:35 control result for the same record.
- Toolchain: rustc 1.100.1 (20ddd0171 2026-11-25), RUSTC_BOOTSTRAP=1,
  -Z build-std, -Z json-target-spec. Target JSONs:
  decomp/tools/jv4/jv4-eabi.json sha256
  c81abe319c78c686c8592f96b8b9f5d285def56a5d15fa59835645b9295e4ed4;
  jv4-eabihf.json sha256
  c544703ed515c70111e23a18c834236e6e5a925f44f09957380a9861c4cc74db.
  The gate shim copies (~/workspace/airreps/jv4-json-shim/ny-*.json)
  are byte-identical (same sha256).
- Python was glue only (orchestration, JSON, aggregation); every
  verdict came from the daemon-backed gates and fn_diff.
