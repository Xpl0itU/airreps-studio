# Task JV4 — STATE (coordinator's cold-pickup file)

Branch `jv4`, worktree `~/workspace/airreps/jv4-wt`, base origin/main
`2e444ad9a` (post-OH). Goal: build .CUSTOM v7 candidate(s) from the
fully validated set; publish nothing; flash nothing.

## Populations (derived in Phase 0, `populations.json` is the record)

- In-span S_in = **172** = JV3's placed 189 − 17 out + 59 fixed-back-in
  (the arithmetic: NX classes on the 189 = 85 VALIDATED + 28
  VALIDATED-WITH-RESIDUE + 76 FAILED; of the 76 FAILED, 59 are in the
  NX-2/OE-CHECK placeable 60 and return with FIXED sources; the other
  17 = OC's 16 PULLED + blocker 0x082d4b00, all out).
- The 60th placeable record, 0x0822f010, was never in JV3's in-span
  set and is in no relocation list: NOT placed in JV4 (named
  non-placement; port-level clearance only, no validated placement
  route).
- Relocation: **44** in-segment at `oa-rescue-tier1-44.json` caves
  (NXOI joint segment sha 0360c19f…) = NXOA's 39 + OI's 5 fixed
  (0x0821283c, 0x08298d18, 0x082d49f8, 0x082b3e56, 0x0825644c at
  NXOI's re-packed caves).
- Tier-2: 0x082a13e4 at cave 0x08367000, extension 132 B (artefact B
  only).
- Artefact A placed total = 172 + 44 = **216**; B = 217.
- NR fix: units 0x081fa540 (span 136 B) + 0x081fab14 (span 756 B) in
  `decomp/src/app/cluster_081f8000.S`, byte-form realisation; C
  sources on jv3 commits 4b1988b82 + 715ff43bd are the semantic
  record. Scenario differential: nr-fix branch
  `decomp/cwork/nr/nr_scenario_diff.py` (refresh 192 cases: in-class
  5/5 diverge, out 187/187 identical; handler 212: in-class 20/20,
  out 192/192; control legs 192/192 + 212/212 clean).

## Tree assembly plan (Phase 1)

1. Cherry-pick batch fix commits: oc-p1a aaa2ddaa8, oc-p1b
   0408de318, oc-p1c 016c32f38, oc-p1d 0c7993e9e.
2. OE incremental fix for 0x082d4e24: diff 016c32f38..2136c08d1 on
   its two twin files, applied over step 1's oc-p1c state.
3. OI sources: decomp/src paths of oi-fix eaa49492e (8 records;
   only the 5 fixed are placed, via the rescue list).
4. build_segment.py: JV3's 3 changes (boot-convict refusal,
   MP_RUST wiring, twin strip) + OA's --oa-rescue + new
   --rust-allowlist (JV4: refuse-by-name outside the cleared set).
   Config JSONs live under decomp/tools/jv4/ so the witness's
   generation extraction (decomp/tools, decomp/src, ledger,
   census) carries them.
5. Builder scripts/build_custom_firmware.py: JV3 diff adapted
   (tag .CUSTOM.v7, ROFS parse-convention counts, boot-profile
   branch for v7 measured later, CHANGES text after build,
   run_segment_build passes --rust-allowlist + --oa-rescue for
   the 865 rust build, manifest records the oaRescue block).
6. NR C sources cherry-picked (semantic record only — build does
   not consume them; JV3 §5 control).
7. GATE: flag-off segment build on the assembled tree (pre-.S-fix)
   reproduces 3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148.

## Phase 2 — NR .S realisation

- Edit cluster_081f8000.S within the two units' sections; section
  sizes stay exactly 136 / 756 B.
- New baseline: flag-off segment differs from 3996c307… only inside
  the two units' spans; confinement PASS.
- Scenario differential re-run against the built segment bytes:
  in-class divergences exactly the finalising writes (refresh:
  r0 0xF8300002 vs 0, [ctx+7], [ctx+0x2C]; handler: [ctx+7]);
  out-of-class identical; control (stock segment) clean.

## Recipes — ADOPTED (maintainer instruction change, 2026-12-31
## 12:59: "Since you did an optimization run for both c and rust,
## adopt those changes into the custom firmware, all of them")

NY snapshot-6 policy is adopted in full; the original
standing-recipes-only paragraph is reversed.

- Rust: per-record best gated recipe from snapshot6.csv —
  `json` (custom target JSON, "frame-pointer": "may-omit",
  RUSTC_BOOTSTRAP=1 + -Z build-std + -Z json-target-spec on
  pinned rustc 1.100.1) or `o3` (-C opt-level=3); standing where
  neither beat it gated.
- C: per-record best of -O2 / -O3 over the standing -Os-class,
  adopted as the generation's per-record twin recipe config (the
  JV4 gate/count compiles use it). Shipped C forms are byte-PASS
  promotions whose recipe is fixed by the byte-identity gate, so
  the C policy's shipped-byte effect is nil by construction —
  proven by the flag-off control and byte-compare gates, and
  stated exactly so in RESULTS-JV4.
- Strip: NY measured it a no-op; noted, no machinery.
- Gate discipline: a record ships its recipe build ONLY if that
  build passes the full gate + LZ fn_diff IDENTICAL in JV4's
  population. Records with no NY after-measurement (the OC-77
  exclusions incl. the 59 fixed-back-in, plus any other gaps)
  derive their recipe by NY's methodology (measure both, pick
  the best gated; else standing, fallback named). NY's
  recipe-rejected records keep standing bytes unless JV4's own
  gating proves otherwise (live case: 0x082c0948 RS, in S_in via
  its OC fix; 0x0822f010 is not placed in JV4 at all).
- Toolchain pin of record: rustc 1.100.1 (~/.cargo rustup),
  RUSTC_BOOTSTRAP=1, -Z build-std (NY's set), -Z
  json-target-spec, target JSON under decomp/tools/jv4/.

## Phase 3a — recipe machinery + derivation + re-gating

1. decomp/tools/jv4/recipes.json for the 217-record population:
   rs_recipe + c_recipe per record (snapshot6 where valid;
   NY-method derivation otherwise; NY's drivers in
   decomp/cwork/ny/ are the method of record).
2. build_segment.py --jv4-recipes <file> (default off): per-record
   recipe compile in rust_port_entries AND oa_rescue_entries;
   builder passes it for the 865 rust build.
3. Per-record re-gate at the shipped recipe (full gate + fn_diff
   IDENTICAL) for the whole placed population; fallbacks named.
4. Counting leg: placed-set aggregate counts standing vs
   adopted, both languages, seconds-estimate format.

## Phase 3b — segment A

`build_segment.py --model 865 --baseline custom --rust-ports
--rust-allowlist <S_in> --oa-rescue <44> --jv4-recipes <recipes>`
(+ MP_RUST via wiring).
Gates: placed records == S_in exactly (JV3 report semantics: spans +
3 contained alternates accounted as in on-report-2.json);
oa_rescue 44 placed / 0 refused; confinement PASS (incl. the
source-nr-divergent declaration); segment sha recorded; boot
trace measured for the builder profile (attribution boots if
the delta needs it, JV3 §6 method).

## Phase 4 — package A + acceptance

Builder `--model 865 --rust-ports` with FOTA keys sourced from
~/workspace/airreps/work/fota-keys.env (never printed). Tag
V310.1.865.10.CUSTOM.v7. Acceptance on shipped bytes: presence
(packaged segment == Phase-3 segment), confinement, boot (builder
audit + independent trace), smoke flash (builder boot audit on the
packaged image), full bindiff vs stock .10 (NS method, 0
unattributed), install-over stock→A and v5→A (NX S1/S2 method:
flashTwsFota + RaceClient + VirtualTbDevice), MP harness 93/93
(builder audit). Manifest merged to publication form on the
branch (865 entry = v7; 705/605 entries + packages untouched),
both manifest copies. GENERATION_TREES["865"] pinned to the
candidate-landing commit in the follow-up commit.

## Phase 5 — artefact B (extended variant)

Wrapper (OA tier2-probe pattern, generalised): segment build with
MODELS["865"]["seg_len"] += 132 and rescue JSON = 44 + Tier-2
record; package by inserting the extended segment into A's raw
image and repacking with extended bounds + TLV 0x0012 rewrite
(CM4 length 0x19D000 → 0x19D084). Full acceptance suite on B's own
bytes. B is a branch artefact + cwork audit record; it does NOT
enter manifest.json (keeps the witness's comparison set = A).

## Phase 6 — witness

`build_custom_firmware.py --check` (all models) on the branch
until the full "check OK: rebuild matches the committed packages
+ manifest" line lands; log committed. Timeout-class failures:
solo re-runs with raised timeout, never a second full run as
classification. (CI's firmware-custom job runs this on main
pushes; JV4 is branch-only by charter, so the witness is the
local --check, as JV3's was.)

## Provisioning notes

- node_modules: jv4-wt has none; symlink to jv3-wt's (same repo)
  for the vite-node boot trace. Gitignored, uncommitted.
- Daemons: production ae2run is now the Blood port (Task OH);
  segment builds don't use it. NR differential uses the harness
  daemon per nr-fix artefacts.
- Scratch on workspace disk only, never /tmp.
- Name scrub: "the maintainer" in all artefacts.

## Phase log

- P0 DONE 2026-12-31: populations derived + reconciled
  (derive_populations.py, populations.json). Base 2e444ad9a.
- P2 DONE 2026-12-31: NR fix realised in cluster_081f8000.S
  byte form (commit 3a22d4470; sections exactly 136 / 756 B).
  Gate 2 PASS vs built segment (refresh 192: control 192/192,
  in 5/5, out 187/187; handler 212: control 212/212, in
  20/20, out 192/192; daemon 39cea41c…). Gate 3 PASS: boot
  JSON identical in full vs stock and Phase-1 (24,002,595
  insns). Gate 1 PARTIAL: segment diff vs Phase-1 = 702 B,
  0 outside the two spans (new segment sha f920b27b…), but
  build exits 1 / confinement_pass false — the builder's
  declared change set has no class for a divergent promoted
  .S section; declaring the two spans in build_segment.py
  is owed before Phase 3's build can pass confinement.
  Record: decomp/cwork/jv4/nr/RESULTS-NR-JV4.md.
- P2 DONE 2026-12-31: NR fix realised in cluster_081f8000.S
  (commit 3a22d4470; section sizes exact 136/756). Differential
  vs the built segment: refresh 192 (control clean, in-class
  5/5 diverge exactly {r0, [ctx+7], [ctx+0x2C]}, out 187/187
  identical); handler 212 (in-class 20/20 exactly {[ctx+7]},
  out 192/192). Boot: flag-off-with-fix image identical in
  full to stock (24,002,595 insns) — the fix contributes no
  boot delta. New JV4 flag-off baseline sha:
  f920b27bdd8e0cc145253fe722cff72fb917abe042ad99e55c62de328bcdf1af
  (diff vs 3996c307… = 702 B, 41 ranges, all inside the two
  spans; RESULTS-NR-JV4.md). Named residual from the .S
  re-encoding: one never-read stack-slot store dropped in the
  refresh epilogue — if a variadic log stack arg exists it
  would print differently; no functional state affected (the
  differential's full-diff footprint shows exactly NR's set).
  Coordinator follow-up LANDED: build_segment declares the two
  spans via decomp/tools/jv4/nr-divergent-spans.json (class
  source-nr-divergent); flag-off rebuild verified by the
  coordinator: sha f920b27b… reproduced, confinement PASS
  (8,714 B total = 8,012 standing + 702 NR, 0 outside).
- P3a DONE 2026-12-31: recipes.json FINAL for the 217 population
  (rs snapshot6 152 / derived 63 / fallback 2; c snapshot6 141 /
  derived 42 / fallback 41). Six shard-tree driver errors root-caused
  (missing cwork/include shim + bogus pool-sel c_symbol in the shard
  trees) and re-gated in this tree: decisions + counts reproduced
  bit-exactly. 0x082eb4f2 charter fallback to standing (formed gate
  vacuous, 0 comparable on all legs; fn_diff IDENTICAL; NX-2
  directed-leg residue noted). Counting (MZ basis, 216 measured):
  rs standing 5,410,869 → adopted 2,975,412 insns (0.02601 s →
  0.01430 s); c 16,001,625 → 9,426,360 (0.07693 s → 0.04531 s);
  adopted fewer in every population/language. Daemon: NX-OA
  composed ae2run md5 44506103…; control 0x0834615c IDENTICAL
  [a:35 b:62] fresh on it. Flag-off proof of 875b11ad7 stands
  (no build_segment change). Record:
  decomp/cwork/jv4/RESULTS-RECIPES-JV4.md.
- P3b DONE-WITH-FINDING 2026-12-31: artefact-A segment built
  (recipe sha 8ba85548…, standing control 2477edf4…, flag-off
  f920b27b… reproduced). Gate 2 PASS via the authorized
  recipes-3b.json fallback (4 rescue records pinned standing:
  0x0821a27a, 0x082431ae, 0x081fcb3c, 0x08244bec; rescue
  44/0). Gate 3 PASS (recipe confinement 21,393 B / 213
  regions, 0 outside; recipe-vs-standing diff 815 ranges /
  15,394 B, 0 unclassified). Gate 4: recipe boot 24,002,686
  insns (+91 vs stock), fully attributed to the ring-buffer
  trio 0x083439e0 / 0x083445d8 / 0x0834460e at rs json (joint
  revert = stock exactly; audio-class revert = no change).
  GATE 1 FAIL (finding): placed in-span = 106 of 172 at
  recipes, 131 of 172 standing — the tree's MS-F generalised
  contained-entry guard (post-JV3, from main) refuses 41
  allowlist records even at standing and 66 at recipes (62
  contained-entry + 4 displacement; per-record sizes/reasons
  in RESULTS-SEGMENT-JV4 §1). Placed total as built = 150,
  not 216. Phase 4 must not pin this population without a
  coordinator decision on the 66. Record:
  decomp/cwork/jv4/RESULTS-SEGMENT-JV4.md, artefacts in
  decomp/cwork/jv4/segment/.
- P1 DONE 2026-12-31: tree assembled (imports: 4 OC batch patches
  restricted to decomp/src + cwork/lz; OE twin blobs from 93f87788b;
  OI's 16 src files from eaa49492e; NR C sources from jv3;
  build_segment = main + JV3 changes + OA --oa-rescue (one union
  conflict) + JV4 --rust-allowlist; builder = JV3 diff adapted to
  v7 + JV4 segment-flag wiring + oaRescue manifest block).
  GATE PASS: flag-off build on the assembled tree reproduces
  3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148,
  confinement 8,012 B inside / 0 outside.
- P3c DONE-WITH-REFUSALS 2026-12-31: relocation leg for the 66
  guard-refused. Cave pool after rescue-44 exclusion: 6,815 B /
  181 fragments, largest 118 B. 24 assigned (14 recipe, 10
  standing), 0 thunk exclusions; relocated gate cleared 20
  (comparable == Phase 3a in-span, 0 failures, LZ IDENTICAL).
  Route split at joint build: 10 of the 20 place in-span at
  standing (pins), 9 relocated, 0x0828be94 refused (C-twin
  duplication at link). Refused remainder 47 of 66: 42 no-cave,
  4 blob-overflow, 1 twin. Artefact A final: in-span 116 +
  relocated 53 = 169 (chartered 216, shortfall 47 named).
  Segment sha 8b69f550…, confinement PASS 22,228 B / 0 outside;
  diff vs standing 815 ranges / 15,283 B, 0 unclassified;
  thunk confinement 53/53; reference audit 0 violations.
  Boot 24,002,696 insns (+101 = trio +91 + new-19 +10;
  revert-all = stock exactly) — Phase 4 pin supersedes 3b's.
  Inputs: oa-rescue-jv4.json (53), oa-rescue-jv4-ext.json (54),
  recipes-final.json (11 pins). Record:
  RESULTS-RELOCATION-JV4.md, artefacts in decomp/cwork/jv4/reloc/.
- P3d DONE 2026-12-31: build_segment twin strip extended to OA
  rescue entries (+ twin supersede + thunk-vs-census-span
  exemption, both OA-scoped and found necessary; flag-off
  f920b27b… reproduced exactly with final code). 0x0828be94
  placed at cave 0x8340ab2/70: rescue files 54 / 55 rows.
  Artefact A final: in-span 116 + relocated 54 = 170. New
  joint segment sha 815cd3b5…; confinement PASS 22,300 B / 0
  outside; diff vs 3c joint = 72 B, all inside be94 span+cave;
  recipe-vs-standing 818 ranges / 15,355 B, 0 unclassified;
  thunk confinement 54/54; reference audit 0 violations.
  Boot 24,002,696 insns (+101, unchanged vs 3c; be94
  contributes 0; revert-all = stock exactly) — Phase 4 pin
  stands, artefact superseded by this segment. Record:
  RESULTS-RELOCATION-JV4-ADDENDUM.md, artefacts in
  decomp/cwork/jv4/reloc3d/.
- P4 DONE 2026-12-31: artefact A packaged as
  V310.1.865.10.CUSTOM.v7, sha256 ceb2786692f056df…,
  1,621,504 B. Builder wired to final inputs under
  decomp/tools/jv4/ (oa-rescue-jv4.json 54 rows +
  recipes-final.json byte-identical copy); direct
  build_segment reproduced segment 815cd3b5… before
  packaging. v7 boot branch pinned (PC 0x4000920, +101
  insns / −1 cycle, Phase 3d attribution in comment);
  CHANGES Rust items rewritten with v7 numbers (170
  placed, recipe effect over 169 measured placed).
  Acceptance on shipped bytes, all legs run: presence
  (packaged CM4 == 815cd3b5…), confinement (22,300 B /
  0 outside), boot (builder audit + independent cli
  trace, both 24,002,696 / 50,000,000 / 0x4000920,
  fault cycle 6,938,003), bindiff vs stock .10 (NS
  method, 0 unattributed; NVDM changed exactly
  {3901,F202,F203,FC06}; ROFS sha f4cca883…, 34 files
  = 26 ULTRA / 7 stock / 1 ours), install-over
  stock→A and v5→A PASS (FC06 read-back = v7),
  MagicPairing harness 93/93. Manifest merged to
  publication form (S865 = v7; S705 v3 / S605 v2
  entries + packages byte-untouched; both copies
  identical). Record: RESULTS-PACKAGE-JV4.md, artefacts
  in decomp/cwork/jv4/package/. GENERATION_TREES["865"]
  pin to the candidate-landing commit follows in the
  pin commit (named in the commit after it lands).
- P5 DONE 2026-12-31: artefact B (extended variant of v7)
  built + full acceptance on its own bytes. Extended
  segment sha 28310fdb… (1,691,780 B = 0x19D000 + 132;
  oa-rescue-jv4-ext 55 placed / 0 refused; placed total
  171 = 116 in-span + 55 relocated). Finding: Tier-2
  record's snapshot6 rs o3 layout needs 140 B > cave
  132 B — pinned standing in extended/recipes-ext.json
  (Phase 3b mechanism; OA's validated 132 B layout at
  0x8367000). Package B:
  decomp/cwork/jv4/extended/V310.1.865.10_custom_fota_v7-extended.bin,
  sha256 7cc5594498354df9…, 1,621,504 B; TLV 0x0012 CM4
  mover length 0x19D000 → 0x19D084. Acceptance all PASS:
  presence (packaged CM4 == 28310fdb…), round-trip exact
  under extended bounds, confinement 0 outside (22,304 B
  common-length + 132 B Tier-2 tail; B vs A = thunk 4 B +
  extension only), boot identical in full to A
  (24,002,696 / 50,000,000 / 0x4000920, fault cycle
  6,938,003), bindiff vs stock .10 0 unattributed (TLV
  0x0012 3 B classified explicitly; NVDM/ROFS/DSP0
  segments byte-identical to A's), install-over stock→B
  and v5→B PASS (FC06 = v7), MP harness standalone on
  B's module 93/93. B NOT in manifest.json (both copies
  byte-identical to Phase 4's); A byte-untouched; ledger
  untouched. Record: RESULTS-EXTENDED-JV4.md, artefacts
  in decomp/cwork/jv4/extended/.
- P6 DONE 2026-12-31: witness landed first run —
  `build_custom_firmware.py --check` (all models) on branch
  jv4 at tip aa0ea4849, exit 0, full line "check OK: rebuild
  matches the committed packages + manifest" (JV3 never
  obtained its branch's full line). No timeout-class failure,
  no solo re-run needed. Log: decomp/cwork/jv4/witness/
  witness.log (commit 8367333db). Machine-readable placed
  lists committed with it: placed-a.json (170),
  placed-b.json (171).
- P7 DONE 2026-12-31: closing record at
  decomp/cwork/RESULTS-JV4.md — placed populations with
  authority trail (A 170 = 116 in-span [106 at adopted
  recipes + 10 standing-pinned] + 54 relocated [44 rescue +
  9 guard-pool + 0x0828be94]; B 171 = A + Tier-2
  0x082a13e4 at standing), reconciliation 216 = 170 + 46
  (42 no-cave + 4 cave-too-small, named in
  RESULTS-RELOCATION-JV4.md), acceptance legs per artefact,
  recipe reporting (A aggregates RS 3,902,701 → 2,887,769
  −26.0%, C 12,506,549 → 7,616,912 −39.1%), the NR
  divergence as the sole deliberate divergence (bindiff
  source-nr-divergent 702 B the only such class), both
  package + segment shas recomputed in the closing run,
  witness identity + line, publish-readiness residuals
  restated. **Charter complete.** Nothing published to
  main; nothing flashed.
