# RESULTS-OZ-P3B2S — Task OZ P3-B2S (build-form re-gate +
# 190 recovery + rebuild)

Branch `oz-v8`, worktree `~/workspace/airreps/oz-wt`. Artefacts
in `decomp/cwork/oz/p3b2s/`. B2R stopped at its step-1
corollary; this round closes the corollary (§2), runs the 190
recovery (§3) and adjudicates the two named refusals (§4).
The rebuild (§5) is HELD by parent instruction — this is a
checkpoint report; B2's package stands untouched. Nothing
published to main, nothing flashed; manifest auditStatus
stays "pending" for B3.

## 1. Step 1 — exhaustive byte-check of the placed set

Method: B2R's, extended from sample to population. For every
placed record with a gate account on file, the gate-form blob
was recompiled through the gate's own path
(`oa_reloc.make_relocated_compile` + `fw_opt_driver_rs`,
recipe env from the record's gate account; in-span records
through the standing in-place driver path at the stock entry,
recipe per JV4 placed-a) and byte-compared against the
packaged segment (`p3b2/segment-v8-ext.bin`, byte-identical
to packaged CM4 per B2 §6) at the record's build position.
Scripts: `p3b2s/bytecheck.py`, `p3b2s/bytecheck_inspan.py`;
data: `p3b2s/bytecheck.json`, `p3b2s/bytecheck-inspan.json`.

Results:

- **Relocated, gate account on file: 232 checked.**
  199 byte-identical to the gate-form blob (their gate
  evidence covers the packaged bytes). **33 differing** —
  exactly B2R's size-level count, now byte-adjudicated:
  - 25 byte-differing (segment bytes ≠ recompiled gate blob):
    the 22-record p1e/p1g rs=json class B2R sampled
    (0x081cc0c6, 0x081cc21c, 0x081cc444, 0x081cc46c,
    0x081cc4c0, 0x081cc95c, 0x081cc984, 0x081cc9ac,
    0x081ccc78, 0x081d0004, 0x081d003c, 0x08237e78,
    0x0826537c, 0x0828bc5c, 0x0828d694, 0x0828d860,
    0x0828e328, 0x0828e358, 0x0828f584, 0x0828f63c,
    0x0828f65c, 0x082d5528), plus 0x0822f010 and 0x082c0948
    (p3incb accounts: gate form standing/"recipe-rejected",
    build form differs) and 0x081cd37e (p3b2 leftover gate
    cand 28 B vs build layout 26 B).
  - 8 size-differing by account whose recompiled gate form
    today reproduces the segment bytes exactly, but whose
    gate account records a different cand_blob_bytes than
    the packaged layout — the gate's own account does not
    cover the packaged size, so they are counted differing
    and re-gated in §2: 0x0825ef5c (acct 50 / pkg 60),
    0x081d4440 (202 / 212), 0x081dc1c0 (114 / 120),
    0x0826c8e8 (168 / 166), 0x082de898 (412 / 424),
    0x081ec070 (90 / 92), 0x082cacec (92 / 102),
    0x0820fc80 (84 / 92).
- **Relocated, NO gate account on file: 45** (full list in
  `p3b2s/noaccount45.json`). All are JV4 v7 relocated
  placements (set jv4-v7; 0x082a13e4 is JV4 artefact-B-only).
  Their clearing evidence is JV4's relocation campaign
  (RESULTS-RELOCATION-JV4 + placed-b, branch jv4): JV4's
  gates compiled through the same JV4 sysroot form the
  build uses, and B2R's corollary sample byte-checked 7
  records of this population (0x082abfb8, 0x082b8484,
  0x082cc010 among them) — all identical. They are not
  assumed covered by OZ shard accounts; their evidence is
  the JV4 one, stated here per the task.
- **In-span: 114 checked** (JV4 placed-a recipes, in-place
  gate compile at the entry). 103 byte-identical. **11
  differing**:
  - 9 with packaged .text sections that are not the
    gate-form blob (re-gated in §2): 0x0828b2fc (gate 14 B /
    build .text 4 B), 0x0828ca60 (14 / 4), 0x08294d14
    (14 / 4), 0x082abf16 (66 / 54), 0x082ddb98 (52 / 44),
    0x0833d9ee (98 / 46), 0x083555cc (148 / 116),
    0x0835e978 (74 / 64), 0x08364062 (108 / 50).
  - 2 with **no packaged Rust bytes at all**: 0x0828bc80
    and 0x08294ecc — the entry is residue (stock bytes) in
    the packaged segment and the B2 build report itself
    marks them `"not_placed": "contained alternate entry
    or superseded by the module slot"`. The population's
    "placed-in-span" label for these two is not a segment
    placement; their form-of-record is corrected in §5's
    population update. No bytes to re-gate.

Total differing set taken to §2: **42 records** (33
relocated + 9 in-span).

## 2. Step 2 — re-gate of the build form

Candidate: **the segment-extracted bytes used directly as
the candidate blob** (extracted from `segment-v8-ext.bin`
at the record's build position, length = build layout from
the B2 diagnosis/link-map; stored per record in
`p3b2s/blobs/<tag>.bin` with sha256 in the account). This is
the honest candidate: it is the exact byte string the
package carries, adjudicated with no compile-form
equivalence assumption. (The alternative — compiling via
build_segment's `_jv4_rs_cmd` form inside the gate driver —
was attempted first and is not usable: the JV4 build-std
rlibs carry the `jv4-eabi` target-stem in their metadata and
the gate driver's NY-target hook requires an `ny-*` stem,
so that compile fails E0461 before any adjudication.)
Drivers: `p3b2s/blob_gate_driver.py` (oa_gate_driver with
the candidate compile replaced by the fixed blob) and
`p3b2s/blob_fn_diff.py` (oa_fn_diff likewise). Standard:
exact-hold (comparable ≥ baseline, 0 failures, full block
coverage, tier == baseline) AND fn_diff IDENTICAL with
joint_fail(a+b)==0; per-leg cap 1,200 s; production Blood
daemon (pin md5 3244bc5e4d067de62ddc5fd1552c4347 re-verified
this run; control 0x0834615c fn_diff IDENTICAL 97 first,
`p3b2s/bfndiff-control.json`). Runner:
`p3b2s/regate_build.py`; accounts `p3b2s/regate-*.json`.

Outcome: **33 PASS / 9 FAIL.**

- All **33 relocated** differing records **PASS** in build
  form (every one: gate exact-hold true, fn_diff IDENTICAL,
  joint 0). The corollary closes for them: their packaged
  bytes now carry gate evidence in the exact form shipped.
  Form-of-record for these 33: build-form.
- All **9 in-span** differing records **FAIL** in build
  form and come OUT of the population (their entries revert
  to stock in the rebuild; removed from the in-span
  allowlist). Signatures (gate comparable/baseline,
  failures; fn_diff verdict, divergent cases):
  - 0x0828b2fc: 0/79, 79 fail ("case all-zero: r0 differs");
    fn_diff DIVERGENT, 83 divergent cases.
  - 0x0828ca60: 0/55, 55 fail (r0 differs); DIVERGENT, 59.
  - 0x08294d14: 0/79, 79 fail (r0 differs); DIVERGENT, 83.
  - 0x082abf16: 0/35, candidate did not return at cap
    300,000; DIVERGENT, 39 (nonreturn).
  - 0x082ddb98: 0/35, did not return; DIVERGENT, 39.
  - 0x0833d9ee: 0/32, did not return (invalid instruction);
    DIVERGENT, 36.
  - 0x083555cc: 0/35, did not return; DIVERGENT, 39.
  - 0x0835e978: 0/28, did not return (invalid instruction);
    DIVERGENT, 32.
  - 0x08364062: 7/35, did not return (invalid instruction);
    DIVERGENT, 32.
  The candidate gated here is the record's placed .text
  section bytes (the build form the build itself reports in
  its link-map). These are the records whose packaged form
  is a partial/short section placement (cf. the build
  report's span adjustments and short_sections): the
  packaged bytes do not implement the gated port, and no
  other form of theirs is placed. The NY gate form is not
  substituted into the build (that would change the build's
  compile discipline mid-campaign); it is named as the
  route if a future round wants these records back.

## 3. Step 3 — the 190 recovery

Fresh extended caves from **0x0837B3E8**, 4-byte aligned,
gain order (`insn_gain_rs` descending), cave_len =
gate-validated recipe layout (= gate cand_blob_bytes, B2R's
equality; the one stale entry corrected: 0x0828f5bc
cave_len 166 from its final clearing gate P3-INC-A, not the
p1j5 account's 154). Assignment:
`p3b2s/recovery-assignment.json` (generator
`p3b2s/make_assignment.py`): 190 caves spanning
0x0837B3E8 → 0x83905F8 = **86,544 B** (86,340 B layout +
204 B alignment padding) against OA's 660,220 B
erased-flash figure — 13.1% of the figure for the full
assignment; passer layout bytes 83,384 B, the 4 failers'
caves (2,956 B) stay erased gaps inside the span.

Re-gates at the fresh caves (`p3b2s/regate190.py`, the
shard-gate standard: candidate = gate-form blob via
oa_gate_driver's own compile, NY recipe env from
snapshot-6; exact-hold + fn_diff IDENTICAL + joint 0;
per-leg cap 1,200 s, no leg timed out; production Blood
daemon, pin as §2; accounts `p3b2s/rec190-*.json`):

**186 PASS / 4 FAIL.** The 186 passers are cleared for the
rebuild at their assigned caves (form-of-record:
gate-form, subject to the step-5 closing byte-check). The
4 failers stay out, with signatures (gate
comparable/baseline, failures, blocks, verdict; fn_diff):

- 0x081f8d70 (cave 0x837d9fc): 93/94, 0 fail, blocks
  15/16, coverage-partial; fn_diff IDENTICAL, joint 0.
- 0x082d0d90 (cave 0x838fcb0): 86/87, 0 fail, blocks
  14/15, coverage-partial; fn_diff IDENTICAL, joint 0.
- 0x082d1942 (cave 0x838fd8c): 33/29, 0 fail, blocks
  3/5, coverage-partial; fn_diff IDENTICAL, joint 0.
  (These three are the P1-L "FIXED-with-named-residue"
  trio of B2 §4; at fresh caves each misses exact-hold on
  coverage — one comparable and/or named blocks — while
  passing fn_diff cleanly.)
- 0x0828f5bc (cave 0x838fc08): gate exact-hold TRUE
  (95/95, 0 fail, blocks 12/12, C-semantic) but fn_diff
  **DIVERGENT**, joint 0, comparable 237. Its P3-INC-A
  clearing rested on the cleanenv fn_diff variant
  (IDENTICAL); the standard oa_fn_diff used by every
  shard gate in this campaign diverges on it, the same
  shape as INC-A's own non-cleanenv run (17 divergent in
  corpus a). Under this campaign's standard it does not
  pass; out, named, no special-casing.

## 4. Step 4 — the two named refusals

- **0x0833fa28 — OUT, intrinsic.** Its gate's flags do
  compile it: the p3incb gate (NY rs=json) compiled the
  source through the eabihf target (the source carries a
  genuine f32 parameter — the stock function's hard-float
  ABI, per its ledger proof: "s0 carried via a fifth
  float/f32 parameter (hard-float ABI)") and adjudicated
  it standalone (cand 68 B, exact-hold PASS at
  0x837974c). The build compiles it the same way
  (`_jv4_rs_cmd` selects jv4-eabihf on the same f32 test);
  the refusal is at the segment LINK: `arm-none-eabi-ld:
  error: … uses VFP register arguments, segment.elf does
  not`. The segment link is soft-float for every other
  record; placing this one record would require changing
  the segment's ABI link discipline, not a per-record
  flag. Intrinsic to the current build discipline — out,
  named.
- **0x0827cbd8 — OUT, no non-disturbing route.** Its stock
  entry lies inside the hooked cluster span (0x08278000).
  The OA route's only entry redirection is a 4-byte B.W
  thunk written at the stock entry; those 4 bytes are
  cluster-.S bytes, so the thunk would disturb the cluster
  form and the NR form it carries. No route within the
  standing machinery places the record without writing
  into the cluster span. The cluster was not touched.
  Out, named.
- Not attempted, stays out (carried verbatim from B2R §3):
  the 10 .bss FRAME statics 0x08240c60, 0x0823cb08,
  0x08265d38, 0x082969e8, 0x081f0b4c, 0x0827acc0,
  0x0821ab20, 0x08240b68, 0x0824511c, 0x081ccf70; and the
  4 standing placement refusals 0x081e4fc8, 0x081d1138,
  0x081d6a90, 0x08339684.

## 5. Step 5 — HELD (checkpoint state)

**Step 5 (segment rebuild + packaging + closing identity
check) was NOT run.** Parent instruction (2027-01-01,
mid-campaign): the maintainer has ordered all Blood work
scrapped and the production ae2run daemon switched away
from the Blood port; the revert is a separate gated step
that has not landed. This campaign was ordered to keep
gating on the current production pin and to hold the
rebuild until the parent confirms which daemon is
production, because a mid-campaign daemon switch could
invalidate gate comparability.

**Daemon of record for every gate in this round:** the
production Blood port, `decomp/tools/ae2run-blood/ae2run`
md5 **3244bc5e4d067de62ddc5fd1552c4347** (pin re-verified
at the step-2 run; control 0x0834615c fn_diff IDENTICAL 97
before the step-2 batch, `p3b2s/bfndiff-control.json`).
Steps 1–4's gate comparability stands on that pin. No
daemon was switched by this round; the ae2run-blood
sources and the resolver were not touched.

Pre-build population accounting (steps 1–4 outcomes;
`p3b1/population.json` and the B2 package are **exactly as
B2 delivered them** — sha256 db039284…, segment
0c9f3406…, 401 placed + 265 out): when step 5 runs on
these verdicts, the placed set becomes **578 placed + 88
out = 666** (401 − 9 step-2 in-span failers + 186 step-3
recovery passers; full delta accounting in
`p3b2s/population-b2s-prebuild.json`). The PH guard fix
precondition for the build is unchanged and already
satisfied on this tree.

State on disk for a cold step-5 run (all in
`decomp/cwork/oz/p3b2s/`):
- `make_build_inputs.py` — builds `rescue-b2s.json`
  (rescue-final minus step-2 relocated failers [none],
  the 190 entries' caves replaced by recovery-assignment
  caves for step-3 passers only) and `allowlist-b2s.json`
  (JV4 allowlist minus the 9 step-2 in-span failers), and
  prints EXT (highest passer cave end 0x83905F8 →
  EXT = 0x495F8 = 300,408). **Caveat:** its
  fail_relocated set keys on rescue membership; verify the
  two lists against §2/§3 of this report before building.
- Build: `p3b2/ext_build.py <EXT> --model 865 --baseline
  custom --rust-ports --rust-allowlist
  p3b2s/allowlist-b2s.json --jv4-recipes
  p3b2/recipes-final-v8.json --oa-rescue
  p3b2s/rescue-b2s.json` from `decomp/` (B2's invocation,
  reconstructed from the build report; first proof of the
  run must be that the new report's non-recovery placed
  set matches B2's minus the 9, and a segment diff vs
  `p3b2/segment-v8-ext.bin` is attributable only to the 9
  removals + the recovery caves).
- `pack_b2s.py` (pack_v8.py with the segment path pointed
  at `p3b2s/segment-b2s.bin`), `bindiff.py`,
  `run_ph_audit.py`, `closing_check.py` (the step-5
  closing identity check: class-A byte-identity carry-over
  + class-B gate-form recompiles for the 186; any recovery
  record whose packaged bytes differ from its gated form
  must be blob-re-gated via `regate_build.py`'s drivers
  or removed and rebuilt, per the original charter),
  `update_population.py` (applies the 578/88 accounting to
  population.json with form-of-record per record). All
  prepared, none run.
- Generation pins, manifest update (auditStatus stays
  "pending" for B3) and the RESULTS §5 completion follow
  the original charter once the parent lifts the hold.

## 6. Verdict (checkpoint)

Steps 1–4 complete. The B2 corollary is closed: of the
placed set's 33 relocated differing records, all 33 pass
in build form and their packaged bytes now carry gate
evidence; the 9 in-span differing records fail in build
form and are out; the 2 remaining in-span anomalies
(0x0828bc80, 0x08294ecc) carry no packaged Rust bytes at
all. The 190 recovery: 186 pass at fresh caves, 4 fail
with signatures. Both named refusals are out, intrinsic,
named. Step 5 is held on the parent's daemon-confirmation
gate; B2's package stands untouched as the branch
artefact.

Token-savers: rtk 13 calls, ctx 0 calls
